// Nintendo Switch 48 kHz stereo SDL2 audio ring buffer with adaptive rate nudge & soft-knee tanh limiter.
#include "switch_audio.h"

#include <SDL2/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include <vector>

struct SwitchAudio::Impl {
	static constexpr int kOutRate = 48000;
	static constexpr size_t kRingFrames = 16384; // ~341 ms stereo float ring
	static constexpr size_t kRingMask = kRingFrames - 1;

	SDL_AudioDeviceID dev = 0;
	bool sdl_inited = false;
	std::mutex mx;
	std::vector<float> ring;
	size_t rpos = 0, wpos = 0;
	double frac = 0.0;
	float last_l = 0.0f, last_r = 0.0f;
	float prev_l = 0.0f, prev_r = 0.0f;
	std::atomic<float> vol{1.0f};
	std::atomic<float> measured_ms{0.0f};

	Impl() : ring(kRingFrames * 2, 0.0f) {}

	static void SDLCALL cb(void* userdata, Uint8* stream, int len) {
		auto* self = static_cast<Impl*>(userdata);
		auto* out = reinterpret_cast<int16_t*>(stream);
		const int frames = len / (2 * (int)sizeof(int16_t));
		const float v = self->vol.load(std::memory_order_relaxed);

		std::lock_guard<std::mutex> lk(self->mx);
		size_t avail = self->wpos - self->rpos;
		self->measured_ms.store((float)avail * 1000.0f / (float)kOutRate, std::memory_order_relaxed);

		for (int i = 0; i < frames; ++i) {
			float l = 0.0f, r = 0.0f;
			if (self->rpos != self->wpos) {
				const size_t idx = (self->rpos & kRingMask) * 2;
				l = self->ring[idx];
				r = self->ring[idx + 1];
				self->rpos++;
				self->prev_l = l;
				self->prev_r = r;
			} else {
				self->prev_l *= 0.96f;
				self->prev_r *= 0.96f;
				l = self->prev_l;
				r = self->prev_r;
			}
			// Transparent linear gain below 0.90; gentle soft-knee ceiling only for extreme peaks
			auto limit = [](float x) -> float {
				constexpr float kKnee = 0.90f;
				constexpr float kHead = 0.09f;
				const float ax = std::fabs(x);
				if (ax <= kKnee) return x;
				const float y = kKnee + kHead * std::tanh((ax - kKnee) / kHead);
				return x >= 0.0f ? y : -y;
			};
			const float sl = limit(l * v);
			const float sr = limit(r * v);
			out[i * 2 + 0] = (int16_t)std::clamp(sl * 32767.0f, -32768.0f, 32767.0f);
			out[i * 2 + 1] = (int16_t)std::clamp(sr * 32767.0f, -32768.0f, 32767.0f);
		}
	}
};

bool SwitchAudio::init(int sampleRate) {
	(void)sampleRate;
	shutdown();
	m_impl = new Impl();
	if (!(SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO)) {
		if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
			delete m_impl;
			m_impl = nullptr;
			return false;
		}
		m_impl->sdl_inited = true;
	}
	SDL_AudioSpec want{}, have{};
	want.freq = Impl::kOutRate;
	want.format = AUDIO_S16LSB;
	want.channels = 2;
	want.samples = 1024;
	want.callback = Impl::cb;
	want.userdata = m_impl;

	m_impl->dev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
	if (!m_impl->dev) {
		shutdown();
		return false;
	}
	SDL_PauseAudioDevice(m_impl->dev, 0);
	return true;
}

void SwitchAudio::shutdown() {
	if (!m_impl) return;
	if (m_impl->dev) {
		SDL_CloseAudioDevice(m_impl->dev);
		m_impl->dev = 0;
	}
	if (m_impl->sdl_inited) {
		SDL_QuitSubSystem(SDL_INIT_AUDIO);
	}
	delete m_impl;
	m_impl = nullptr;
}

void SwitchAudio::push(const int16_t* stereoPcm, int frames, double srcRate) {
	if (!m_impl || !m_impl->dev || !stereoPcm || frames <= 0 || srcRate <= 100.0) return;

	std::lock_guard<std::mutex> lk(m_impl->mx);
	const size_t avail = m_impl->wpos - m_impl->rpos;
	const size_t target = (size_t)Impl::kOutRate * 75 / 1000; // 75 ms crisp fighting-game latency
	const size_t max_q = std::min(Impl::kRingFrames - 1024, target * 2 + 2048);

	double nudge = 1.0;
	if (avail > target + 900) nudge = 1.012;
	else if (avail + 900 < target) nudge = 0.988;

	const double step = (srcRate * nudge) / (double)Impl::kOutRate;
	const float inv32768 = 1.0f / 32768.0f;

	if (avail > max_q)
		m_impl->rpos = m_impl->wpos - target;

	double pos = m_impl->frac;
	while (pos < (double)frames) {
		const int i0 = (int)std::floor(pos);
		const float t = (float)(pos - (double)i0);
		float l0, r0;
		if (i0 < 0) {
			l0 = m_impl->last_l; r0 = m_impl->last_r;
		} else {
			l0 = stereoPcm[i0 * 2 + 0] * inv32768;
			r0 = stereoPcm[i0 * 2 + 1] * inv32768;
		}
		const int i1 = std::min(i0 + 1, frames - 1);
		const float l1 = stereoPcm[i1 * 2 + 0] * inv32768;
		const float r1 = stereoPcm[i1 * 2 + 1] * inv32768;

		const size_t idx = (m_impl->wpos & Impl::kRingMask) * 2;
		m_impl->ring[idx + 0] = l0 + (l1 - l0) * t;
		m_impl->ring[idx + 1] = r0 + (r1 - r0) * t;
		m_impl->wpos++;
		pos += step;
	}
	m_impl->frac = pos - (double)frames;
	m_impl->last_l = stereoPcm[(frames - 1) * 2 + 0] * inv32768;
	m_impl->last_r = stereoPcm[(frames - 1) * 2 + 1] * inv32768;
}

void SwitchAudio::setVolume(float vol) {
	if (m_impl) m_impl->vol.store(std::clamp(vol, 0.0f, 1.5f), std::memory_order_relaxed);
}
float SwitchAudio::volume() const {
	return m_impl ? m_impl->vol.load(std::memory_order_relaxed) : 1.0f;
}
void SwitchAudio::setPaused(bool paused) {
	if (m_impl && m_impl->dev) SDL_PauseAudioDevice(m_impl->dev, paused ? 1 : 0);
}
float SwitchAudio::latencyMs() const {
	return m_impl ? m_impl->measured_ms.load(std::memory_order_relaxed) : 0.0f;
}
