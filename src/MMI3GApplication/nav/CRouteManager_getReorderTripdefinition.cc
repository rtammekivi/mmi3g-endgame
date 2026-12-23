/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "CRouteManager.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const char textStart[] __asm__("s_09419820");
extern const char textDefinition[] __asm__("s_09419860");
extern const char textCancel[] __asm__("s_094198e4");
extern const char textNoReorderResult[] __asm__("s_09419930");
extern const char textEnd[] __asm__("s_0941997c");

class CReorderFlags {
public:
    void set(unsigned char flags) __asm__("FUN_081fe5e4");
    int isSet(int flag) const __asm__("FUN_081fe5f4");

private:
    unsigned char m_flags;
};

class CReorderResult {
public:
    virtual ~CReorderResult();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void reset();
    void setClient(CNavRequester *client, const SNavOrderKey *order, const SNavOrderKey *key, int isCancelled) __asm__("FUN_08207320");
};

class CReorderResultPool {
public:
    CReorderResult *acquire() __asm__("FUN_081fe60c");
};

class CReorderEngine {
public:
    virtual ~CReorderEngine();
    virtual void start(SReorderRequest *request, CReorderResult *result, int priority);
    virtual void v3();
    virtual void cancel();
};

CReorderEngine *reorderEngine() __asm__("FUN_0821a064");
CReorderResultPool *reorderResultPool() __asm__("FUN_08203a00");

enum { REORDER_CANCEL = 8 };

int CRouteManager::getReorderTripdefinition(CNavRequester *client, const SNavOrderKey *order, const SReorderDefinition &definition)
{
    int isStarted = 1;
    navMarkLog->mark(textStart);
    logMessage(routeLogInfo, textDefinition, definition.m_handle, definition.m_count, definition.m_mode, definition.m_criterion,
               definition.m_deviation, definition.m_flags, definition.m_jobId);
    CReorderFlags flags;
    flags.set(definition.m_flags);
    int isCancelled = flags.isSet(REORDER_CANCEL);
    if (isCancelled) {
        logMessage(routeLogInfo, textCancel, definition.m_jobId);
        reorderEngine()->cancel();
    } else {
        CReorderResult *result = reorderResultPool()->acquire();
        if (result) {
            memcpy(&m_reorder, &definition, sizeof(m_reorder));
            result->setClient(client, order, &definition.m_key, isCancelled);
            result->reset();
            reorderEngine()->start(&m_reorder, result, 0);
        } else {
            isStarted = 0;
            logMessage(routeLogError, textNoReorderResult);
        }
    }
    navMarkLog->mark(textEnd);
    return isStarted;
}
