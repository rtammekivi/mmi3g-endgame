/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRouteManager.h"

extern const char textNoRequest[] __asm__("s_094199ac");
extern const char textNoResult[] __asm__("s_09419a04");
extern const char textNoLocation[] __asm__("s_09419a5c");

class CVicinityRequest {
public:
    int deserialize(const char *data, int size) __asm__("FUN_0820ea38");
};

class CVicinityResult {
public:
    void setClient(CNavRequester *client, const SNavOrderKey *order, const SNavOrderKey *key) __asm__("FUN_0820d70c");
    void setRequest(CVicinityRequest *request) __asm__("FUN_0820d8f4");
};

class CVicinityEngine {
public:
    virtual ~CVicinityEngine();
    virtual void start(CVicinityRequest *request, CVicinityResult *result, int priority);
};

class CVicinityRequestPool {
public:
    CVicinityRequest *acquire() __asm__("FUN_081fe7a8");
    void release(CVicinityRequest *request) __asm__("FUN_081fe878");
};

class CVicinityResultPool {
public:
    CVicinityResult *acquire() __asm__("FUN_081fe810");
    void release(CVicinityResult *result) __asm__("FUN_081fe8e4");
};

class CHriSectionListPool {
public:
    SRouteSectionList *acquire() __asm__("FUN_081ff1ec");
};

class CMrdSectionListPool {
public:
    SRouteSectionList *acquire() __asm__("FUN_081ff254");
};

CVicinityEngine *vicinityEngine() __asm__("FUN_0820db20");
CVicinityRequestPool *vicinityRequestPool() __asm__("FUN_0820341c");
CVicinityResultPool *vicinityResultPool() __asm__("FUN_08203934");
CHriSectionListPool *hriSectionListPool() __asm__("FUN_0820370c");
CMrdSectionListPool *mrdSectionListPool() __asm__("FUN_08203658");

int CRouteManager::getVicinityDescription(const SVicinityInput *input)
{
    CVicinityRequest *request = vicinityRequestPool()->acquire();
    if (!request) {
        logMessage(routeLogError, textNoRequest);
        return 0;
    }
    CVicinityResult *result = vicinityResultPool()->acquire();
    if (!result) {
        vicinityRequestPool()->release(request);
        logMessage(routeLogError, textNoResult);
        return 0;
    }
    result->setClient(input->m_client, input->m_order, &input->m_key);
    if (!request->deserialize(input->m_data, input->m_size)) {
        vicinityRequestPool()->release(request);
        vicinityResultPool()->release(result);
        logMessage(routeLogError, textNoLocation);
        return 0;
    }
    result->setRequest(request);
    vicinityEngine()->start(request, result, 0);
    return 1;
}

SRouteSectionList *CRouteManager::acquireSectionList(int kind)
{
    if (!kind)
        return hriSectionListPool()->acquire();
    return mrdSectionListPool()->acquire();
}
