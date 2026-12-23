#pragma once
#include <cstdint>

#ifdef AIRPLAYSERVER_EXPORTS
#define AIRPLAYSERVER_API __declspec(dllexport)
#else
#define AIRPLAYSERVER_API __declspec(dllimport)
#pragma comment(lib, "airplay2dll.lib")
#endif

#include "Airplay2Def.h"

class IAirServerCallback {
public:
	virtual void connected(const char* remoteName, const char* remoteDeviceId, uint64_t generation) = 0;
	virtual void disconnected(const char* remoteName, const char* remoteDeviceId, uint64_t generation) = 0;
	virtual void outputAudio(SFgAudioFrame* data, const char* remoteName, const char* remoteDeviceId, uint64_t generation) = 0;
	virtual void outputVideo(SFgVideoFrame* data, const char* remoteName, const char* remoteDeviceId, uint64_t generation) = 0;

	virtual void videoPlay(char* url, double volume, double startPos) = 0;
	virtual void videoGetPlayInfo(double* duration, double* position, double* rate) = 0;

	// Audio volume control (volume in dB: 0.0 = max, -144.0 = mute)
	virtual void setVolume(float volume, const char* remoteName, const char* remoteDeviceId) = 0;

	virtual void log(int level, const char* msg) = 0;
};

// IPHONE_MIRROR_RUST_BRIDGE_API
AIRPLAYSERVER_API void* fgServerStartChecked(const char serverName[AIRPLAY_NAME_LEN],
    unsigned int raopPort, unsigned int airplayPort,
    IAirServerCallback* callback, int* startResult);
AIRPLAYSERVER_API void* fgServerStart(const char serverName[AIRPLAY_NAME_LEN], 
	unsigned int raopPort, unsigned int airplayPort,
	IAirServerCallback* callback);
AIRPLAYSERVER_API void fgServerStop(void* handle);

AIRPLAYSERVER_API float fgServerScale(void* handle, float fRatio);
