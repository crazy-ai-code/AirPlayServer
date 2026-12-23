#include "Airplay2Head.h"
#include "FgAirplayServer.h"
#include <new>

void* fgServerStart(const char serverName[AIRPLAY_NAME_LEN], 
	unsigned int raopPort, unsigned int airplayPort,
	IAirServerCallback* callback) 
{
	FgAirplayServer* pServer = new FgAirplayServer();
	pServer->start(serverName, raopPort, airplayPort, callback);
	return pServer;
}

void fgServerStop(void* handle) 
{
	if (handle != NULL) {
		FgAirplayServer* pServer = (FgAirplayServer*)handle;
		pServer->stop();

		delete pServer;
		pServer = NULL;
	}
}

float fgServerScale(void* handle, float fRatio)
{
	if (handle != NULL) {
		FgAirplayServer* pServer = (FgAirplayServer*)handle;
		return pServer->setScale(fRatio);
	}

	return 1.0f;
}

// IPHONE_MIRROR_RUST_BRIDGE_EXPORT
void* fgServerStartChecked(const char serverName[AIRPLAY_NAME_LEN],
    unsigned int raopPort, unsigned int airplayPort,
    IAirServerCallback* callback, int* startResult)
{
    if (startResult != NULL) *startResult = -1;
    FgAirplayServer* server = new (std::nothrow) FgAirplayServer();
    if (server == NULL) return NULL;
    const int result = server->start(serverName, raopPort, airplayPort, callback);
    if (startResult != NULL) *startResult = result;
    if (result != 0) {
        delete server;
        return NULL;
    }
    return server;
}