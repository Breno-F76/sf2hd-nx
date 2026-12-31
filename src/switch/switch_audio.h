#pragma once
#include <cstdint>

class SwitchAudio {
public:
	bool init(int sampleRate = 48000);
	void shutdown();
	void push(const int16_t* stereoPcm, int frames, double srcRate = 48000.0);
	void setVolume(float vol);
	float volume() const;
	void setPaused(bool paused);
	float latencyMs() const;

private:
	struct Impl;
	Impl* m_impl = nullptr;
};
