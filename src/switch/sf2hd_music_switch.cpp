// SF2CE HD streamed MP3 music replacement for Nintendo Switch.
// Preserves 100% of Alex Cruz's Z80 observer, continuity, fade, loop.txt, and deciding-round speed-up logic,
// replacing Windows Media Foundation (IMFSourceReader) with dr_mp3 + linear resampling to nBurnSoundRate.
#define DR_MP3_IMPLEMENTATION
#include "dr_mp3.h"
#include "switch_vfs.h"

#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <atomic>
#include <fstream>
#include <string>
#include <cmath>
#include <algorithm>
#include <map>
#include <deque>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "burnint.h"
#include "z80_intf.h"
#include "sf2hd_music.h"

unsigned int sf2music_fm_mute = 0, sf2music_oki_mute = 0;

// Runtime Switch UI controls
extern "C" {
void Sf2MusicSetRuntimeEnabled(int on);
int  Sf2MusicGetRuntimeEnabled(void);
void Sf2MusicSetRuntimeVolume(float vol);
float Sf2MusicGetRuntimeVolume(void);
}

namespace {
struct Track { int id, header; const char* file; bool loop; };
const Track tracks[] = {
#include "sf2hd_music_tracks.inc"
};

const unsigned char *zrom = nullptr, *zram = nullptr;
bool enabled = false, permitted = true, uncertain = false;
std::atomic<bool> g_runtime_enabled{true};
std::atomic<float> g_runtime_volume{1.0f};

bool onlineAllowed = false, online = false, resim = false, managedLoad = false, onlineFault = false;
int commitFrames = 12, nextFrame = 0, activeFrame = -1, frontier = -1, committed = -1;
int observedMain = -1, observedAux = -1;
int mainID = -1, auxID = -1, mainOwner = -1, auxOwner = -1;
int fmOwner[8] = {-1,-1,-1,-1,-1,-1,-1,-1}, okiOwner[4] = {-1,-1,-1,-1};
int preparedID = -1, preparedSamples = 0;

struct Event { int type, a, b, c; };
struct FrameEvents { int frame; std::vector<Event> events; };
struct ObserverSnapshot { int frame, main, aux, mainTag, auxTag, fm[8], oki[4]; };
std::deque<FrameEvents> pendingEvents;
std::map<const void*, ObserverSnapshot> snapshots;
unsigned long long rollbackLoads = 0, cancelledEvents = 0, committedEvents = 0;

void applyAccepted(int id, int ix);
void applyContext(bool region, bool last, int p, int round);

void queueEvent(int type, int a, int b = 0, int c = 0) {
	if (!pendingEvents.empty() && pendingEvents.back().frame == activeFrame)
		pendingEvents.back().events.push_back({type, a, b, c});
}
void commitEvents() {
	while (!pendingEvents.empty() && pendingEvents.front().frame <= frontier - commitFrames) {
		FrameEvents f = std::move(pendingEvents.front());
		pendingEvents.pop_front();
		for (const auto& e : f.events) {
			if (e.type == 0) applyAccepted(e.a, e.b);
			else if (e.type == 1) applyContext((e.a & 1) != 0, (e.a & 2) != 0, e.b, e.c);
			else { mainID = e.a; auxID = e.b; }
			++committedEvents;
		}
		committed = f.frame;
	}
}

double volume = 1.0, fade = 0;
std::string root;
std::mutex mutex;
std::condition_variable wake;
std::thread worker;
bool quit = false;
int rate = 0;

struct Stream {
	int wanted = -1, id = -1, status = 0;
	unsigned long generation = 0;
	std::vector<short> ring = std::vector<short>(524288);
	size_t readAt = 0, writeAt = 0, available = 0;
	unsigned long long cursor = 0;
};
Stream streams[3]; // generic, retained normal, critical

bool continuity = true, criticalContinue = true, combatWindow = false, normalEngaged = false;
bool ending = false, criticalWanted = false;
int battleNormal = -1, lastPhase = -1, lastRound = -1;
int endedBattle = -1;
double gains[3] = {0,0,0}, fromGains[3] = {0,0,0}, toGains[3] = {0,0,0};
int rampLeft = 0, rampTotal = 1;
bool retainedBlock = false;
std::vector<short> prepared;

int normalOf(int id) {
	static const int map[] = {1,2,3,5,4,6,7,8,9,10,11,12};
	if (id >= 1 && id <= 12) return id;
	if (id >= 0x79 && id <= 0x84) return map[id - 0x79];
	return -1;
}
bool criticalOf(int id) { return id >= 0x79 && id <= 0x84; }
int criticalFor(int normal) {
	for (int id = 0x79; id <= 0x84; id++)
		if (normalOf(id) == normal) return id;
	return -1;
}

unsigned long long underruns = 0, blocks = 0, starts = 0, clipped = 0;
const Track* find(int id) {
	for (const auto& t : tracks) if (t.id == id) return &t;
	return nullptr;
}
bool isMusic(int id) { return find(id) != nullptr; }
int word(int a) { return zram[a & 0x7ff] | (zram[(a + 1) & 0x7ff] << 8); }
bool live(int bank) {
	if (!zram) return false;
	for (int c = 0; c < 8; c++) if (word(bank + 32 * c)) return true;
	for (int c = 0; c < 4; c++) if (word((bank == 0x300 ? 0x480 : 0x400) + 16 * c)) return true;
	return false;
}

void request(int slot, int id, bool restart = false) {
	std::lock_guard<std::mutex> guard(mutex);
	auto& q = streams[slot];
	if (restart || q.wanted != id) {
		q.wanted = id;
		++q.generation;
		q.available = q.readAt = q.writeAt = 0;
		q.status = 0;
		q.id = -1;
		q.cursor = 0;
		gains[slot] = fromGains[slot] = toGains[slot] = 0;
		wake.notify_one();
	}
}

struct Decoder {
	unsigned long generation = ~0UL;
	int id = -1, emptyEnds = 0;
	double loopStart = 0;
	const Track* track = nullptr;
	bool open = false;
	drmp3 mp3 = {};
	std::vector<uint8_t> fileBytes;
	std::vector<short> rawBuf;
	std::vector<short> pending;
	size_t pos = 0;
	double frac = 0.0;
	short lastL = 0, lastR = 0;

	void close() {
		if (open) { drmp3_uninit(&mp3); open = false; }
		fileBytes.clear();
		fileBytes.shrink_to_fit();
		pending.clear();
		pos = 0;
		frac = 0.0;
		lastL = lastR = 0;
	}
};

bool readWhole(const std::string& file, std::vector<uint8_t>& out) {
	std::string rp = Sf2hdResolvePath(file);
	FILE* f = fopen(rp.c_str(), "rb");
	if (!f) return false;
	fseek(f, 0, SEEK_END);
	long sz = ftell(f);
	if (sz <= 0 || sz >= (64L << 20)) { fclose(f); return false; }
	fseek(f, 0, SEEK_SET);
	out.resize((size_t)sz);
	size_t got = fread(out.data(), 1, (size_t)sz, f);
	fclose(f);
	return got == (size_t)sz;
}

void decodeChunk(Decoder& d) {
	d.pending.clear();
	d.pos = 0;
	constexpr drmp3_uint64 kChunkFrames = 2048;
	const drmp3_uint32 ch = d.mp3.channels ? d.mp3.channels : 2;
	d.rawBuf.resize((size_t)(kChunkFrames * ch));
	drmp3_uint64 got = drmp3_read_pcm_frames_s16(&d.mp3, kChunkFrames, d.rawBuf.data());
	if (got == 0) {
		if (d.track->loop) {
			if (++d.emptyEnds > 2) {
				d.close();
				return;
			}
			drmp3_uint64 seekFrame = (drmp3_uint64)(d.loopStart * (double)d.mp3.sampleRate);
			if (!drmp3_seek_to_pcm_frame(&d.mp3, seekFrame)) {
				drmp3_seek_to_pcm_frame(&d.mp3, 0);
			}
			d.frac = 0.0;
			got = drmp3_read_pcm_frames_s16(&d.mp3, kChunkFrames, d.rawBuf.data());
			if (got == 0) {
				d.close();
				return;
			}
		} else {
			d.pending.assign((size_t)rate, 0);
			return;
		}
	} else {
		d.emptyEnds = 0;
	}

	const uint32_t srcRate = d.mp3.sampleRate ? d.mp3.sampleRate : (uint32_t)rate;
	if (srcRate == (uint32_t)rate && ch == 2) {
		d.pending.assign(d.rawBuf.data(), d.rawBuf.data() + got * 2);
		d.lastL = d.pending[d.pending.size() - 2];
		d.lastR = d.pending[d.pending.size() - 1];
		return;
	}

	// Linear stereo resampler from srcRate -> rate
	const double step = (double)srcRate / (double)rate;
	const size_t estOut = (size_t)((double)got / step) + 8;
	d.pending.reserve(estOut * 2);
	double p = d.frac;
	while (p < (double)got) {
		int i0 = (int)std::floor(p);
		float t = (float)(p - (double)i0);
		float l0, r0, l1, r1;
		if (i0 < 0) {
			l0 = d.lastL; r0 = d.lastR;
		} else if (ch == 2) {
			l0 = d.rawBuf[(size_t)i0 * 2];
			r0 = d.rawBuf[(size_t)i0 * 2 + 1];
		} else {
			l0 = r0 = d.rawBuf[(size_t)i0];
		}
		int i1 = std::min(i0 + 1, (int)got - 1);
		if (i1 < 0) {
			l1 = l0; r1 = r0;
		} else if (ch == 2) {
			l1 = d.rawBuf[(size_t)i1 * 2];
			r1 = d.rawBuf[(size_t)i1 * 2 + 1];
		} else {
			l1 = r1 = d.rawBuf[(size_t)i1];
		}
		d.pending.push_back((short)(l0 + (l1 - l0) * t));
		d.pending.push_back((short)(r0 + (r1 - r0) * t));
		p += step;
	}
	d.frac = p - (double)got;
	if (ch == 2) {
		d.lastL = d.rawBuf[(size_t)(got - 1) * 2];
		d.lastR = d.rawBuf[(size_t)(got - 1) * 2 + 1];
	} else {
		d.lastL = d.lastR = d.rawBuf[(size_t)(got - 1)];
	}
}

void decodeWorker() {
	Decoder dec[3];
	int turn = 0;
	while (true) {
		int slot = -1;
		{
			std::unique_lock<std::mutex> lock(mutex);
			wake.wait(lock, [&] {
				if (quit) return true;
				for (int k = 0; k < 3; k++)
					if (streams[k].generation != dec[k].generation ||
						(dec[k].open && streams[k].available < streams[k].ring.size() / 2))
						return true;
				return false;
			});
			if (quit) break;
			for (int k = 0; k < 3; k++) {
				int j = (turn + k) % 3;
				if (streams[j].generation != dec[j].generation ||
					(dec[j].open && streams[j].available < streams[j].ring.size() / 2)) {
					slot = j;
					turn = (j + 1) % 3;
					break;
				}
			}
		}
		if (slot < 0) continue;
		auto& d = dec[slot];
		auto& q = streams[slot];
		unsigned long gen;
		int id;
		{
			std::lock_guard<std::mutex> lock(mutex);
			gen = q.generation;
			id = q.wanted;
		}
		if (gen != d.generation) {
			d.generation = gen;
			d.id = id;
			d.close();
			d.track = find(id);
			d.loopStart = 0;
			d.emptyEnds = 0;
			if (d.track) {
				std::string file = root + d.track->file;
				std::ifstream side((file + ".loop.txt").c_str());
				bool valid = true;
				if (side.is_open() && (!(side >> d.loopStart) || !std::isfinite(d.loopStart) || d.loopStart < 0))
					valid = false;
				if (valid && readWhole(file, d.fileBytes)) {
					if (drmp3_init_memory(&d.mp3, d.fileBytes.data(), d.fileBytes.size(), nullptr)) {
						d.open = true;
					} else {
						d.fileBytes.clear();
					}
				}
			}
			{
				std::lock_guard<std::mutex> lock(mutex);
				if (q.generation == gen) {
					q.status = d.open ? 0 : -1;
					q.id = id;
				}
			}
		}
		if (!d.open) continue;
		if (d.pos >= d.pending.size()) {
			decodeChunk(d);
			if (!d.open) {
				std::lock_guard<std::mutex> lock(mutex);
				if (q.generation == gen) q.status = -1;
				continue;
			}
		}
		{
			std::lock_guard<std::mutex> lock(mutex);
			if (q.generation != gen) continue;
			size_t n = std::min(d.pending.size() - d.pos, q.ring.size() - q.available);
			for (size_t i = 0; i < n; i++) {
				q.ring[q.writeAt] = d.pending[d.pos++];
				q.writeAt = (q.writeAt + 1) % q.ring.size();
			}
			q.available += n;
			if (q.available >= (size_t)rate / 4) q.status = 1;
		}
	}
	for (auto& d : dec) d.close();
}

void target(int slot, double seconds) {
	double next[3] = {0,0,0};
	if (slot >= 0) next[slot] = 1;
	if (std::equal(next, next + 3, toGains)) return;
	std::copy(gains, gains + 3, fromGains);
	if (slot == 2 && toGains[2] <= 0 && gains[2] <= 0) {
		fromGains[2] = gains[2] = 1;
		seconds = 0.10;
	}
	std::copy(next, next + 3, toGains);
	rampTotal = std::max(1, int(rate * seconds));
	rampLeft = rampTotal;
}

void endBattle() {
	if (battleNormal >= 0) {
		ending = true;
		criticalWanted = false;
	}
}
} // namespace

extern "C" {
void Sf2MusicSetRuntimeEnabled(int on) {
	g_runtime_enabled.store(on != 0, std::memory_order_relaxed);
	if (!on) sf2music_fm_mute = sf2music_oki_mute = 0;
}
int Sf2MusicGetRuntimeEnabled(void) {
	return g_runtime_enabled.load(std::memory_order_relaxed) ? 1 : 0;
}
void Sf2MusicSetRuntimeVolume(float vol) {
	if (vol < 0.0f) vol = 0.0f;
	if (vol > 2.0f) vol = 2.0f;
	g_runtime_volume.store(vol, std::memory_order_relaxed);
}
float Sf2MusicGetRuntimeVolume(void) {
	return g_runtime_volume.load(std::memory_order_relaxed);
}
}

void Sf2MusicInit(const unsigned char* rom, int len, const unsigned char* ram, const char* driver) {
	Sf2MusicExit();
	zrom = rom;
	zram = ram;
	rate = nBurnSoundRate;
	volume = 1.0;
	continuity = criticalContinue = true;
	blocks = underruns = starts = clipped = 0;
	onlineAllowed = false;
	commitFrames = 12;
	onlineFault = false;
	rollbackLoads = cancelledEvents = committedEvents = 0;

	unsigned int crc = ~0U;
	if (len == 65536) {
		for (int i = 0; i < len; i++) {
			crc ^= rom[i];
			for (int b = 0; b < 8; b++)
				crc = (crc >> 1) ^ ((0U - (crc & 1U)) & 0xedb88320U);
		}
	}
	enabled = driver && strcmp(driver, "sf2ce") == 0 && len == 65536 && (~crc) == 0x08f6b60eU && rate > 0;

	std::ifstream ini(Sf2hdResolvePath("sf2hd/sf2hd.ini"));
	std::string line;
	while (std::getline(ini, line)) {
		size_t p = line.find('=');
		if (p == std::string::npos) continue;
		std::string key = line.substr(0, p);
		key.erase(std::remove_if(key.begin(), key.end(), [](char c) { return c == ' ' || c == '\t' || c == '\r'; }), key.end());
		if (key == "music_volume") {
			std::string t = line.substr(p + 1);
			std::replace(t.begin(), t.end(), ',', '.');
			char* end = nullptr;
			double v = strtod(t.c_str(), &end);
			if (end != t.c_str() && std::isfinite(v))
				volume = std::max(0.0, std::min(2.0, v));
		}
		if (key == "music_continuity") continuity = atoi(line.c_str() + p + 1) != 0;
		if (key == "music_critical_policy") {
			std::string value = line.substr(p + 1);
			value.erase(std::remove_if(value.begin(), value.end(), [](char c) { return c == ' ' || c == '\t' || c == '\r'; }), value.end());
			criticalContinue = value != "original";
		}
		if (key == "music_enabled" && atoi(line.c_str() + p + 1) == 0)
			g_runtime_enabled.store(false, std::memory_order_relaxed);
	}
	g_runtime_volume.store((float)volume, std::memory_order_relaxed);
	root = "sf2hd/musica/";
	Sf2MusicReset();
	if (enabled) {
		quit = false;
		worker = std::thread(decodeWorker);
	}
}

void Sf2MusicExit() {
	{
		std::lock_guard<std::mutex> guard(mutex);
		quit = true;
		wake.notify_all();
	}
	if (worker.joinable()) worker.join();
	enabled = false;
	zram = zrom = nullptr;
	sf2music_fm_mute = sf2music_oki_mute = 0;
}

void Sf2MusicReset() {
	pendingEvents.clear();
	snapshots.clear();
	nextFrame = 0;
	activeFrame = frontier = committed = -1;
	observedMain = observedAux = -1;
	mainID = auxID = mainOwner = auxOwner = -1;
	uncertain = false;
	fade = 0;
	preparedID = -1;
	std::fill(fmOwner, fmOwner + 8, -1);
	std::fill(okiOwner, okiOwner + 4, -1);
	sf2music_fm_mute = sf2music_oki_mute = 0;
	for (int i = 0; i < 3; i++) {
		request(i, -1, true);
		gains[i] = fromGains[i] = toGains[i] = 0;
	}
	rampLeft = 0;
	combatWindow = normalEngaged = ending = criticalWanted = false;
	battleNormal = lastPhase = lastRound = endedBattle = -1;
}

void Sf2MusicRestore() {
	if (managedLoad) return;
	if (enabled) {
		Sf2MusicReset();
		uncertain = true;
	}
}

int Sf2MusicDelivery(void) {
	return (enabled && permitted && g_runtime_enabled.load(std::memory_order_relaxed)) ? 1 : 0;
}
void Sf2MusicPermit(int permit) {
	permitted = permit != 0;
	if (!permitted) sf2music_fm_mute = sf2music_oki_mute = 0;
}

void Sf2MusicStore(unsigned short address, unsigned char data) {
	(void)data;
	if (!enabled || !permitted || address != 0xd020 || ActiveZ80GetPC() != 0x02b1) return;
	int header = ActiveZ80GetHL() - 1, id = -1;
	for (const auto& t : tracks) if (t.header == header) { id = t.id; break; }
	if (id < 0) {
		for (int i = 0x20; i <= 0x24; i++) {
			int p = 0x1106 + 2 * i;
			if (((zrom[p] << 8) | zrom[p + 1]) == header) { id = i; break; }
		}
	}
	int ix = ActiveZ80GetIX();
	if (ix == 0xd300) mainOwner = observedMain = id;
	else if (ix == 0xd200) auxOwner = observedAux = id;
	if (online) { queueEvent(0, id, ix); return; }
	applyAccepted(id, ix);
}

namespace {
void applyAccepted(int id, int ix) {
	if (ix == 0xd300) {
		mainID = id;
		uncertain = false;
		endedBattle = -1;
		int normal = normalOf(id);
		if (normal >= 0 && combatWindow && !ending && (continuity || criticalContinue)) {
			if (battleNormal != normal) {
				battleNormal = normal;
				normalEngaged = false;
				request(1, normal, true);
				request(2, -1, true);
			}
			if (!criticalContinue) {
				criticalWanted = criticalOf(id);
				if (criticalWanted) request(2, id);
			}
		} else if (normal < 0 && isMusic(id)) {
			endBattle();
		}
	} else if (ix == 0xd200) {
		auxID = id;
	}
	++starts;
}
} // namespace

void Sf2MusicYM(int reg, int data) {
	if (!enabled || !permitted || reg != 8 || !(data & 0x78)) return;
	int sp = ActiveZ80GetSP();
	int ret = ZetReadByte(sp) | (ZetReadByte(sp + 1) << 8);
	if (ret == 0x067b) return;
	int ix = ActiveZ80GetIX();
	int c = data & 7;
	if (ix >= 0xd300 && ix < 0xd400) fmOwner[c] = mainOwner;
	else if (ix >= 0xd200 && ix < 0xd300) fmOwner[c] = auxOwner;
	else fmOwner[c] = -1;
}

void Sf2MusicOKIStart(int chip, int voice) {
	if (!enabled || !permitted || chip != 0) return;
	int iy = ActiveZ80GetIY();
	if (iy >= 0xd480 && iy < 0xd4c0) okiOwner[voice] = mainOwner;
	else if (iy >= 0xd400 && iy < 0xd440) okiOwner[voice] = auxOwner;
	else okiOwner[voice] = -1;
}

void Sf2MusicContext(const unsigned char* ram) {
	if (!enabled || !permitted || !ram) return;
	auto b = [&](int a) -> int {
#ifdef LSB_FIRST
		return ram[(a & 0xffff) ^ 1];
#else
		return ram[a & 0xffff];
#endif
	};
	auto w = [&](int a) { return (b(a) << 8) | b(a + 1); };
	int p = w(0x8008), round = b(0x8a40);
	bool region = b(0x82d6) == 0 && b(0x80) != 0 && w(0x8000) == 2 && w(0x8004) == 4 && p >= 6 && p <= 16 && b(0x89d4) == 0;
	int h1 = w(0x83e8), h2 = w(0x86e8);
	bool last = region && p == 0x0a && b(0x8ac2) == 0 && h1 < 0x8000 && h2 < 0x8000 &&
	            ((h1 <= 0x30 && b(0x894e) == 1) || (h2 <= 0x30 && b(0x864e) == 1));
	if (online) { queueEvent(1, (region ? 1 : 0) | (last ? 2 : 0), p, round); return; }
	applyContext(region, last, p, round);
}

namespace {
void applyContext(bool region, bool last, int p, int round) {
	if (combatWindow && !region) endBattle();
	if (region && !combatWindow) {
		if (ending || battleNormal >= 0) {
			request(1, -1, true);
			request(2, -1, true);
			gains[1] = gains[2] = toGains[1] = toGains[2] = 0;
		}
		battleNormal = -1;
		normalEngaged = ending = criticalWanted = false;
	}
	if (region && (p != lastPhase || round != lastRound)) {
		if (p == 6 && lastPhase != 6 && battleNormal >= 0) criticalWanted = false;
	}
	if (last && criticalContinue && !criticalWanted && !ending && battleNormal >= 0) {
		int id = criticalFor(battleNormal);
		criticalWanted = true;
		request(2, id, true);
	}
	combatWindow = region;
	lastPhase = p;
	lastRound = round;
}
} // namespace

void Sf2MusicPrepare(int samples) {
	sf2music_fm_mute = sf2music_oki_mute = 0;
	preparedID = -1;
	preparedSamples = 0;
	retainedBlock = false;
	if (!enabled || !permitted || !g_runtime_enabled.load(std::memory_order_relaxed) || resim || onlineFault) return;
	commitEvents();
	if (uncertain) return;
	if (!online) {
		if (!live(0x300)) mainID = -1;
		if (!live(0x200)) auxID = -1;
	}
	int id = isMusic(auxID) ? auxID : mainID;
	if (endedBattle >= 0 && battleNormal < 0 && id == endedBattle) {
		request(0, -1);
		for (int c = 0; c < 8; c++) if (isMusic(fmOwner[c])) sf2music_fm_mute |= 1U << c;
		for (int c = 0; c < 4; c++) if (isMusic(okiOwner[c])) sf2music_oki_mute |= 1U << c;
		return;
	}
	bool retain = battleNormal >= 0 && (continuity || criticalContinue);
	if (retain && !continuity && (online ? mainID < 0 : !live(0x300)) && lastPhase != 0x0a) {
		request(1, -1); request(2, -1);
		battleNormal = -1;
		normalEngaged = ending = criticalWanted = false;
		retain = false;
	}
	request(0, retain && (!ending || normalOf(id) >= 0) ? -1 : id);
	std::unique_lock<std::mutex> lock(mutex);
	auto ready = [&](int k) { return streams[k].id >= 0 && streams[k].status == 1 && streams[k].available >= (size_t)samples * 2; };
	int selected = -1;
	if (retain && !ending) {
		if (ready(1)) { normalEngaged = true; selected = 1; }
		if (criticalWanted && normalEngaged) {
			if (ready(2)) selected = 2;
			else if (!criticalContinue) selected = -1;
		}
	} else if (ready(0) && !(isMusic(auxID) && mainID >= 0 && mainID != auxID)) {
		selected = 0;
	}
	if (retain && ending) target(selected, 0.65);
	else target(selected, (selected == 1 || selected == 2) && (gains[1] > 0 || gains[2] > 0) ? 0.65 : 0.015);

	auto hold = [&]() {
		for (int c = 0; c < 8; c++) if (isMusic(fmOwner[c])) sf2music_fm_mute |= 1U << c;
		for (int c = 0; c < 4; c++) if (isMusic(okiOwner[c])) sf2music_oki_mute |= 1U << c;
	};
	bool loading = false;
	for (int k = 0; k < 3; k++) {
		auto& q = streams[k];
		if (q.wanted >= 0 && isMusic(q.wanted) && q.status == 0 && (k != 0 || !retain)) loading = true;
	}
	bool active = false;
	for (int k = 0; k < 3; k++) {
		if (gains[k] > 0 || toGains[k] > 0) {
			if (!ready(k)) {
				++underruns;
				if (streams[k].status != -1) { lock.unlock(); hold(); }
				return;
			}
			active = true;
		}
	}
	if (!active) { if (loading) { lock.unlock(); hold(); } return; }

	prepared.assign(samples * 2, 0);
	std::vector<double> mixed(samples * 2, 0);
	for (int k = 0; k < 3; k++) {
		auto& q = streams[k];
		if (gains[k] <= 0 && toGains[k] <= 0) continue;
		double last = gains[k];
		for (int i = 0; i < samples; i++) {
			double t = rampLeft > 0 ? std::min(1.0, double(rampTotal - rampLeft + i + 1) / rampTotal) : 1.0;
			double gain = rampLeft > 0 ? fromGains[k] + (toGains[k] - fromGains[k]) * t : toGains[k];
			last = gain;
			if (gain <= 0) continue;
			for (int ch = 0; ch < 2; ch++) {
				mixed[i * 2 + ch] += q.ring[q.readAt] * gain;
				q.readAt = (q.readAt + 1) % q.ring.size();
				q.available--;
			}
			q.cursor++;
		}
		gains[k] = last;
	}
	rampLeft = std::max(0, rampLeft - samples);
	for (int i = 0; i < samples * 2; i++)
		prepared[i] = (short)std::max(-32768.0, std::min(32767.0, mixed[i]));
	wake.notify_one();
	preparedID = selected >= 0 ? streams[selected].id : battleNormal;
	preparedSamples = samples;
	retainedBlock = retain && continuity;
	bool clearCritical = !criticalWanted && gains[2] == 0 && toGains[2] == 0 && streams[2].wanted >= 0;
	bool clearBattle = ending && gains[1] == 0 && gains[2] == 0;
	lock.unlock();
	if (clearCritical) request(2, -1);
	if (clearBattle) {
		request(1, -1); request(2, -1);
		endedBattle = normalOf(mainID) >= 0 ? mainID : -1;
		battleNormal = -1;
		normalEngaged = ending = criticalWanted = false;
	}
	for (int c = 0; c < 8; c++) if (isMusic(fmOwner[c])) sf2music_fm_mute |= 1U << c;
	for (int c = 0; c < 4; c++) if (isMusic(okiOwner[c])) sf2music_oki_mute |= 1U << c;
}

static inline float softLimitAudio(float x) {
	// 100% transparent linear 1:1 below 0.88; gentle asymptotic knee above 0.88 (zero hard clipping, zero fuzz)
	constexpr float kKnee = 0.88f;
	constexpr float kHead = 0.11f;
	const float ax = std::fabs(x);
	if (ax <= kKnee) return x;
	const float y = kKnee + kHead * std::tanh((ax - kKnee) / kHead);
	return x >= 0.0f ? y : -y;
}

void Sf2MusicMix(short* pcm, int samples) {
	if (resim) return;
	++blocks;
	if (preparedID >= 0 && samples == preparedSamples && g_runtime_enabled.load(std::memory_order_relaxed)) {
		const float curVol = g_runtime_volume.load(std::memory_order_relaxed);
		const float driverGain = !retainedBlock && (preparedID == mainID || normalOf(preparedID) >= 0)
			? (float)pow(10.0, -(double)zram[0x3e] * 0.75 / 20.0) : 1.0f;
		// Broadcast headroom: keep CPS1 SFX crisp and MP3 music balanced without hard-clipping sum
		const float musicGain = (0.70f / 32768.0f) * curVol * driverGain;
		constexpr float sfxGain = 0.78f / 32768.0f;
		fade = 1.0;
		for (int i = 0; i < samples; i++) {
			for (int ch = 0; ch < 2; ch++) {
				float s = (float)pcm[2 * i + ch] * sfxGain + (float)prepared[2 * i + ch] * musicGain;
				if (std::fabs(s) > 0.99f) ++clipped;
				float out = softLimitAudio(s) * 32767.0f;
				pcm[2 * i + ch] = (short)std::max(-32768.0f, std::min(32767.0f, out));
			}
		}
	} else {
		fade = 0;
		// Keep SFX headroom consistent when MP3 music is off/transitioning
		for (int i = 0; i < samples * 2; i++) {
			float s = (float)pcm[i] * (0.85f / 32768.0f);
			pcm[i] = (short)std::max(-32768.0f, std::min(32767.0f, softLimitAudio(s) * 32767.0f));
		}
	}
}

void Sf2MusicConfigure(int net, int runahead) {
	online = net != 0;
	Sf2MusicPermit(!runahead && (!online || onlineAllowed) && !onlineFault);
}
void Sf2MusicBeginFrame() {}
void Sf2MusicEndFrame() {}
void Sf2MusicResim(int value) { resim = value != 0; }
void Sf2MusicNetSave(const void*, int, int) {}
void Sf2MusicNetLoadBegin(const void*) {}
void Sf2MusicNetLoadEnd() { managedLoad = false; }
void Sf2MusicNetFree(const void*) {}

// v1.0.7 3D stage ambient rain / sign sound hooks (Wave 2 OpenGL 3D stages)
void Sf2hdRainSoundFrame(bool, float) {}
void Sf2hdSignSound(int, float) {}
