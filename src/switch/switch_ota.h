// Atualizador OTA em português para Street Fighter II' CE HD — Nintendo Switch (por Breno)
//
// Lê versions.ini no GitHub (ou URL customizada em sdmc:/switch/sf2hd/update_url.txt):
//   [sf2hd_switch]
//   version = 1.0.7
//   url     = https://github.com/Breno-F76/sf2hd-switch/releases/download/v1.0.7/sf2hd.nro
//   notes   = Melhorias de desempenho e novos recursos
//
// Suporta atualizações tanto via .nro direto quanto via pacote .zip (Stored ou Deflate, ex. overrides/assets).
// Roda 100% assíncrono em std::thread joinable no Core 2 (NUNCA detach!) sem travar a interface ImGui.
#pragma once

#ifdef __SWITCH__
#include <switch.h>
#include <curl/curl.h>
#endif
#include <zlib.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <thread>

namespace sf2ota {

constexpr const char* kAppVersion      = "1.0.7";
constexpr const char* kAppSection      = "sf2hd_switch";
constexpr const char* kDefaultManifest =
    "https://raw.githubusercontent.com/Breno-F76/sf2hd-nx/main/versions.ini";
constexpr const char* kDefaultNroPath  = "sdmc:/switch/sf2hd/sf2hd.nro";
constexpr const char* kBaseDir         = "sdmc:/switch/sf2hd";

enum class State {
	Idle,
	Checking,
	UpToDate,
	Available,
	Downloading,
	Installing,
	Done,
	Error,
};

struct Snapshot {
	State state = State::Idle;
	std::string installed_ver;
	std::string remote_ver;
	std::string remote_url;
	std::string remote_notes;
	std::string status_msg;
	double dl_now = 0.0;
	double dl_total = 0.0;
	int extracted_files = 0;
};

namespace detail {

inline void trim_str(std::string& s) {
	size_t a = 0;
	while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
	size_t b = s.size();
	while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
	s = s.substr(a, b - a);
}

inline int cmp_semver(const std::string& sa, const std::string& sb) {
	const char* a = sa.c_str();
	const char* b = sb.c_str();
	if (*a == 'v' || *a == 'V') a++;
	if (*b == 'v' || *b == 'V') b++;
	while (*a || *b) {
		long x = strtol(a, nullptr, 10);
		long y = strtol(b, nullptr, 10);
		if (x != y) return x < y ? -1 : 1;
		while (*a && *a != '.') a++;
		while (*b && *b != '.') b++;
		if (*a == '.') a++;
		if (*b == '.') b++;
	}
	return 0;
}

inline bool parse_manifest(const std::string& body, const char* section,
                           std::string& ver, std::string& url, std::string& notes) {
	ver.clear(); url.clear(); notes.clear();
	std::string cur_sec;
	size_t pos = 0;
	while (pos < body.size()) {
		size_t nl = body.find('\n', pos);
		std::string line = (nl == std::string::npos) ? body.substr(pos) : body.substr(pos, nl - pos);
		pos = (nl == std::string::npos) ? body.size() : nl + 1;
		trim_str(line);
		if (line.empty() || line[0] == ';' || line[0] == '#') continue;
		if (line.front() == '[' && line.back() == ']') {
			cur_sec = line.substr(1, line.size() - 2);
			trim_str(cur_sec);
			continue;
		}
		if (strcasecmp(cur_sec.c_str(), section) != 0) continue;
		size_t eq = line.find('=');
		if (eq == std::string::npos) continue;
		std::string k = line.substr(0, eq);
		std::string v = line.substr(eq + 1);
		trim_str(k); trim_str(v);
		if (strcasecmp(k.c_str(), "version") == 0) ver = v;
		else if (strcasecmp(k.c_str(), "url") == 0) url = v;
		else if (strcasecmp(k.c_str(), "notes") == 0) notes = v;
	}
	return !ver.empty() && !url.empty();
}

inline std::string get_manifest_url() {
	std::string cfg = std::string(kBaseDir) + "/update_url.txt";
	if (FILE* f = std::fopen(cfg.c_str(), "r")) {
		char buf[512];
		if (std::fgets(buf, sizeof(buf), f)) {
			std::string u(buf);
			trim_str(u);
			if (u.rfind("http://", 0) == 0 || u.rfind("https://", 0) == 0) {
				std::fclose(f);
				return u;
			}
		}
		std::fclose(f);
	}
	return kDefaultManifest;
}

inline std::string read_installed_version() {
	std::string vf = std::string(kBaseDir) + "/version.txt";
	if (FILE* f = std::fopen(vf.c_str(), "r")) {
		char buf[64];
		if (std::fgets(buf, sizeof(buf), f)) {
			std::string v(buf);
			trim_str(v);
			std::fclose(f);
			if (!v.empty()) {
				return (cmp_semver(kAppVersion, v) > 0) ? std::string(kAppVersion) : v;
			}
		} else {
			std::fclose(f);
		}
	}
	return kAppVersion;
}

inline void write_installed_version(const std::string& ver) {
	std::string vf = std::string(kBaseDir) + "/version.txt";
	if (FILE* f = std::fopen(vf.c_str(), "w")) {
		std::fprintf(f, "%s\n", ver.c_str());
		std::fclose(f);
	}
}

inline void mkdirs_for_file(const std::string& filepath) {
	std::string tmp = filepath;
	for (size_t i = 1; i < tmp.size(); i++) {
		if (tmp[i] == '/') {
			tmp[i] = 0;
			if (tmp[i - 1] != ':') mkdir(tmp.c_str(), 0777);
			tmp[i] = '/';
		}
	}
}

inline bool nro_valid(const std::string& path) {
	FILE* f = std::fopen(path.c_str(), "rb");
	if (!f) return false;
	std::fseek(f, 0, SEEK_END);
	long sz = std::ftell(f);
	unsigned char magic[4] = {};
	bool ok = sz > 65536 && std::fseek(f, 0x10, SEEK_SET) == 0 &&
	          std::fread(magic, 1, 4, f) == 4 && std::memcmp(magic, "NRO0", 4) == 0;
	std::fclose(f);
	return ok;
}

inline uint16_t rd16(const uint8_t* p) { return uint16_t(p[0]) | (uint16_t(p[1]) << 8); }
inline uint32_t rd32(const uint8_t* p) {
	return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

inline bool extract_zip(const std::string& zip_path, const std::string& game_dir, int& out_files) {
	out_files = 0;
	FILE* zf = std::fopen(zip_path.c_str(), "rb");
	if (!zf) return false;
	std::fseek(zf, 0, SEEK_END);
	long fsize = std::ftell(zf);
	if (fsize < 22) { std::fclose(zf); return false; }

	long scan = fsize < 65557 ? fsize : 65557;
	std::string tail(size_t(scan), '\0');
	std::fseek(zf, fsize - scan, SEEK_SET);
	if (std::fread(tail.data(), 1, size_t(scan), zf) != size_t(scan)) { std::fclose(zf); return false; }

	const uint8_t* tb = reinterpret_cast<const uint8_t*>(tail.data());
	long eocd = -1;
	for (long i = scan - 22; i >= 0; i--) {
		if (rd32(tb + i) == 0x06054b50u) { eocd = i; break; }
	}
	if (eocd < 0) { std::fclose(zf); return false; }

	uint16_t num_entries = rd16(tb + eocd + 10);
	uint32_t cd_size     = rd32(tb + eocd + 12);
	uint32_t cd_off      = rd32(tb + eocd + 16);

	std::string cd_buf(cd_size, '\0');
	if (std::fseek(zf, long(cd_off), SEEK_SET) != 0 || std::fread(cd_buf.data(), 1, cd_size, zf) != cd_size) {
		std::fclose(zf); return false;
	}
	const uint8_t* cd = reinterpret_cast<const uint8_t*>(cd_buf.data());

	std::string inbuf(64 * 1024, '\0');
	std::string outbuf(64 * 1024, '\0');
	uint32_t pos = 0;
	bool ok = true;

	for (uint16_t idx = 0; idx < num_entries && pos + 46 <= cd_size; idx++) {
		if (rd32(cd + pos) != 0x02014b50u) { ok = false; break; }
		uint16_t method    = rd16(cd + pos + 10);
		uint32_t comp_sz   = rd32(cd + pos + 20);
		uint16_t name_len  = rd16(cd + pos + 28);
		uint16_t extra_len = rd16(cd + pos + 30);
		uint16_t cmt_len   = rd16(cd + pos + 32);
		uint32_t lfh_off   = rd32(cd + pos + 42);
		if (pos + 46 + name_len + extra_len + cmt_len > cd_size) { ok = false; break; }

		std::string name(reinterpret_cast<const char*>(cd + pos + 46), name_len);
		pos += 46 + name_len + extra_len + cmt_len;
		for (char& ch : name) if (ch == '\\') ch = '/';
		if (name.empty() || name.back() == '/' || name.find("..") != std::string::npos) continue;

		uint8_t lfh[30];
		if (std::fseek(zf, long(lfh_off), SEEK_SET) != 0 || std::fread(lfh, 1, 30, zf) != 30 ||
		    rd32(lfh) != 0x04034b50u) { ok = false; break; }
		long data_off = long(lfh_off) + 30 + rd16(lfh + 26) + rd16(lfh + 28);
		if (std::fseek(zf, data_off, SEEK_SET) != 0) { ok = false; break; }

		std::string dst;
		if (name.rfind("switch/", 0) == 0) dst = "sdmc:/" + name;
		else if (name.rfind("sdmc:/", 0) == 0) dst = name;
		else dst = game_dir + "/" + name;

		mkdirs_for_file(dst);
		std::string tmp_dst = dst + ".tmp";
		FILE* of = std::fopen(tmp_dst.c_str(), "wb");
		if (!of) { ok = false; break; }

		bool entry_ok = true;
		if (method == 0) {
			uint32_t rem = comp_sz;
			while (rem > 0) {
				size_t chunk = rem < inbuf.size() ? rem : inbuf.size();
				if (std::fread(inbuf.data(), 1, chunk, zf) != chunk ||
				    std::fwrite(inbuf.data(), 1, chunk, of) != chunk) { entry_ok = false; break; }
				rem -= uint32_t(chunk);
			}
		} else if (method == 8) {
			z_stream zs{};
			if (inflateInit2(&zs, -MAX_WBITS) != Z_OK) {
				entry_ok = false;
			} else {
				uint32_t rem = comp_sz;
				int zret = Z_OK;
				while (rem > 0 && zret != Z_STREAM_END) {
					size_t chunk = rem < inbuf.size() ? rem : inbuf.size();
					if (std::fread(inbuf.data(), 1, chunk, zf) != chunk) { entry_ok = false; break; }
					rem -= uint32_t(chunk);
					zs.next_in = reinterpret_cast<Bytef*>(inbuf.data());
					zs.avail_in = uInt(chunk);
					do {
						zs.next_out = reinterpret_cast<Bytef*>(outbuf.data());
						zs.avail_out = uInt(outbuf.size());
						zret = inflate(&zs, Z_NO_FLUSH);
						if (zret != Z_OK && zret != Z_STREAM_END && zret != Z_BUF_ERROR) { entry_ok = false; break; }
						size_t have = outbuf.size() - zs.avail_out;
						if (have > 0 && std::fwrite(outbuf.data(), 1, have, of) != have) { entry_ok = false; break; }
					} while (zs.avail_out == 0 && entry_ok);
				}
				inflateEnd(&zs);
			}
		} else {
			entry_ok = false;
		}

		if (std::fclose(of) != 0) entry_ok = false;
		if (!entry_ok) { std::remove(tmp_dst.c_str()); ok = false; break; }
		std::remove(dst.c_str());
		if (std::rename(tmp_dst.c_str(), dst.c_str()) != 0) { std::remove(tmp_dst.c_str()); ok = false; break; }
		out_files++;
	}

	std::fclose(zf);
	return ok && out_files > 0;
}

inline size_t curl_str_cb(char* ptr, size_t sz, size_t nmemb, void* ud) {
	auto* out = static_cast<std::string*>(ud);
	const size_t n = sz * nmemb;
	if (out->size() + n > 65536) return 0;
	out->append(ptr, n);
	return n;
}

inline size_t curl_file_cb(char* ptr, size_t sz, size_t nmemb, void* ud) {
	return std::fwrite(ptr, sz, nmemb, static_cast<FILE*>(ud));
}

} // namespace detail

class Updater {
public:
	Updater() {
		m_snap.installed_ver = detail::read_installed_version();
		m_snap.status_msg = "Clique em Verificar para buscar novas versões no GitHub.";
	}

	~Updater() {
		m_cancel.store(true);
		if (m_thr.joinable()) m_thr.join();
	}

	void set_self_nro(const char* argv0) {
		if (argv0 && argv0[0]) {
			std::string p(argv0);
			if (p.rfind("sdmc:/", 0) == 0 && p.size() > 4 && p.substr(p.size() - 4) == ".nro")
				m_self_nro = p;
		}
	}

	Snapshot snapshot() const {
		std::lock_guard<std::mutex> lk(m_mx);
		return m_snap;
	}

	bool is_busy() const {
		std::lock_guard<std::mutex> lk(m_mx);
		return m_snap.state == State::Checking ||
		       m_snap.state == State::Downloading ||
		       m_snap.state == State::Installing;
	}

	void start_check(bool silent = false) {
		if (is_busy()) return;
		join_prev();
		m_cancel.store(false);
		{
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.installed_ver = detail::read_installed_version();
			m_snap.state = State::Checking;
			m_snap.status_msg = "Conectando ao GitHub...";
			m_snap.dl_now = m_snap.dl_total = 0.0;
		}
		m_thr = std::thread([this, silent]() {
#ifdef __SWITCH__
			svcSetThreadCoreMask(CUR_THREAD_HANDLE, 2, 1u << 2);
#endif
			run_check(silent);
		});
	}

	void start_download() {
		std::string url, ver;
		{
			std::lock_guard<std::mutex> lk(m_mx);
			if (m_snap.state != State::Available || m_snap.remote_url.empty()) return;
			url = m_snap.remote_url;
			ver = m_snap.remote_ver;
			m_snap.state = State::Downloading;
			m_snap.status_msg = "Baixando atualização v" + ver + "...";
			m_snap.dl_now = m_snap.dl_total = 0.0;
		}
		join_prev();
		m_cancel.store(false);
		m_thr = std::thread([this, url, ver]() {
#ifdef __SWITCH__
			svcSetThreadCoreMask(CUR_THREAD_HANDLE, 2, 1u << 2);
#endif
			run_download(url, ver);
		});
	}

	void cancel() { m_cancel.store(true); }

private:
	void join_prev() { if (m_thr.joinable()) m_thr.join(); }

	void run_check(bool silent) {
#ifndef __SWITCH__
		(void)silent;
		std::lock_guard<std::mutex> lk(m_mx);
		m_snap.state = State::Error;
		m_snap.status_msg = "OTA disponível apenas no Nintendo Switch.";
		return;
#else
		std::string manifest_url = detail::get_manifest_url();
		std::string body;
		CURL* c = curl_easy_init();
		if (!c) {
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.state = silent ? State::Idle : State::Error;
			m_snap.status_msg = "Falha ao inicializar rede (libcurl).";
			return;
		}
		curl_easy_setopt(c, CURLOPT_URL, manifest_url.c_str());
		curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
		curl_easy_setopt(c, CURLOPT_USERAGENT, "SF2HDSwitch-OTA/1.0");
		curl_easy_setopt(c, CURLOPT_CONNECTTIMEOUT, 6L);
		curl_easy_setopt(c, CURLOPT_TIMEOUT, 12L);
		curl_easy_setopt(c, CURLOPT_FAILONERROR, 1L);
		curl_easy_setopt(c, CURLOPT_SSL_VERIFYPEER, 0L);
		curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, detail::curl_str_cb);
		curl_easy_setopt(c, CURLOPT_WRITEDATA, &body);
		CURLcode rc = curl_easy_perform(c);
		curl_easy_cleanup(c);

		if (rc != CURLE_OK || body.empty()) {
			std::lock_guard<std::mutex> lk(m_mx);
			if (silent) {
				m_snap.state = State::Idle;
				m_snap.status_msg = "Clique em Verificar para buscar novas versões no GitHub.";
			} else {
				m_snap.state = State::Error;
				m_snap.status_msg = "Sem conexão com o GitHub (verifique o Wi-Fi ou se o repositório já foi publicado).";
			}
			return;
		}

		std::string rver, rurl, rnotes;
		if (!detail::parse_manifest(body, kAppSection, rver, rurl, rnotes)) {
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.state = silent ? State::Idle : State::Error;
			m_snap.status_msg = "Manifesto versions.ini inválido ou seção [sf2hd_switch] ausente.";
			return;
		}

		std::lock_guard<std::mutex> lk(m_mx);
		m_snap.remote_ver = rver;
		m_snap.remote_url = rurl;
		m_snap.remote_notes = rnotes;
		if (detail::cmp_semver(m_snap.installed_ver, rver) < 0) {
			m_snap.state = State::Available;
			m_snap.status_msg = "Nova versão disponível: v" + rver + "!";
		} else {
			m_snap.state = State::UpToDate;
			m_snap.status_msg = "Você já está na versão mais recente (v" + m_snap.installed_ver + ").";
		}
#endif
	}

#ifdef __SWITCH__
	static int xfer_cb(void* ud, curl_off_t dltotal, curl_off_t dlnow, curl_off_t, curl_off_t) {
		auto* self = static_cast<Updater*>(ud);
		if (self->m_cancel.load(std::memory_order_relaxed)) return 1;
		std::lock_guard<std::mutex> lk(self->m_mx);
		self->m_snap.dl_now = double(dlnow);
		self->m_snap.dl_total = double(dltotal);
		return 0;
	}
#endif

	void run_download(const std::string& url, const std::string& ver) {
#ifndef __SWITCH__
		(void)url; (void)ver;
		return;
#else
		const bool is_zip = url.size() >= 4 && strcasecmp(url.c_str() + url.size() - 4, ".zip") == 0;
		std::string dl_path = std::string(kBaseDir) + (is_zip ? "/_update_pkg.zip" : "/_update_pkg.nro");
		std::remove(dl_path.c_str());

		FILE* fp = std::fopen(dl_path.c_str(), "wb");
		if (!fp) {
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.state = State::Error;
			m_snap.status_msg = "Não foi possível gravar arquivo temporário no cartão SD.";
			return;
		}

		CURL* c = curl_easy_init();
		if (!c) {
			std::fclose(fp); std::remove(dl_path.c_str());
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.state = State::Error;
			m_snap.status_msg = "Falha ao inicializar download (libcurl).";
			return;
		}
		curl_easy_setopt(c, CURLOPT_URL, url.c_str());
		curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
		curl_easy_setopt(c, CURLOPT_USERAGENT, "SF2HDSwitch-OTA/1.0");
		curl_easy_setopt(c, CURLOPT_CONNECTTIMEOUT, 10L);
		curl_easy_setopt(c, CURLOPT_FAILONERROR, 1L);
		curl_easy_setopt(c, CURLOPT_SSL_VERIFYPEER, 0L);
		curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, detail::curl_file_cb);
		curl_easy_setopt(c, CURLOPT_WRITEDATA, fp);
		curl_easy_setopt(c, CURLOPT_NOPROGRESS, 0L);
		curl_easy_setopt(c, CURLOPT_XFERINFOFUNCTION, xfer_cb);
		curl_easy_setopt(c, CURLOPT_XFERINFODATA, this);
		curl_easy_setopt(c, CURLOPT_BUFFERSIZE, 256L * 1024L);
		CURLcode rc = curl_easy_perform(c);
		curl_easy_cleanup(c);
		bool ok = (std::fclose(fp) == 0) && (rc == CURLE_OK);

		if (!ok) {
			std::remove(dl_path.c_str());
			std::lock_guard<std::mutex> lk(m_mx);
			if (m_cancel.load()) {
				m_snap.state = State::Available;
				m_snap.status_msg = "Download cancelado.";
			} else {
				m_snap.state = State::Error;
				m_snap.status_msg = "Falha durante o download. Verifique sua conexão e tente novamente.";
			}
			return;
		}

		{
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.state = State::Installing;
			m_snap.status_msg = is_zip ? "Extraindo pacote de atualização no cartão SD..."
			                           : "Validando e instalando novo executável (.nro)...";
		}

		bool installed = false;
		int extracted = 0;
		if (is_zip) {
			installed = detail::extract_zip(dl_path, kBaseDir, extracted);
			std::remove(dl_path.c_str());
		} else {
			if (detail::nro_valid(dl_path)) {
				std::string old_path = m_self_nro + ".old";
				std::remove(old_path.c_str());
				std::rename(m_self_nro.c_str(), old_path.c_str());
				if (std::rename(dl_path.c_str(), m_self_nro.c_str()) == 0) {
					std::remove(old_path.c_str());
					installed = true;
					extracted = 1;
				} else {
					std::rename(old_path.c_str(), m_self_nro.c_str());
					std::remove(dl_path.c_str());
				}
			} else {
				std::remove(dl_path.c_str());
			}
		}

		if (installed) {
			detail::write_installed_version(ver);
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.installed_ver = ver;
			m_snap.extracted_files = extracted;
			m_snap.state = State::Done;
			m_snap.status_msg = "Atualização v" + ver + " instalada com sucesso! Reinicie o jogo.";
		} else {
			std::lock_guard<std::mutex> lk(m_mx);
			m_snap.state = State::Error;
			m_snap.status_msg = "Falha ao validar ou instalar o pacote baixado (arquivo corrompido).";
		}
#endif
	}

	mutable std::mutex m_mx;
	Snapshot m_snap;
	std::string m_self_nro = kDefaultNroPath;
	std::atomic<bool> m_cancel{false};
	std::thread m_thr;
};

} // namespace sf2ota
