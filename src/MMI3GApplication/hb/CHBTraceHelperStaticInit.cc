/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CEvTime;
class CRequestInfo;
typedef void (*RequestHandler)();

void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void constructVersion(CEvTime *version, int major, int minor, int patch) __asm__("FUN_08084d2c");
void evTimeFini(CEvTime *time) __asm__("FUN_08084da2");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");

extern CRequestInfo requestInfoCHBTraceHelperLoadPersistent __asm__("d_09a6b51c");
void handleCHBTraceHelperLoadPersistent() __asm__("FUN_0807ad54");
extern const char nameCHBTraceHelperLoadPersistent[] __asm__("s_093d568c");
extern const char helpCHBTraceHelperLoadPersistent[] __asm__("s_093d56ac");
extern CRequestInfo requestInfoCHBTraceHelperStorePersistent __asm__("d_09a6b500");
void handleCHBTraceHelperStorePersistent() __asm__("FUN_0807ad7c");
extern const char nameCHBTraceHelperStorePersistent[] __asm__("s_093d56d4");
extern const char helpCHBTraceHelperStorePersistent[] __asm__("s_093d56f4");
extern CRequestInfo requestInfoCHBTraceHelperKillPersistent __asm__("d_09a6b4e4");
void handleCHBTraceHelperKillPersistent() __asm__("FUN_0807ada4");
extern const char nameCHBTraceHelperKillPersistent[] __asm__("s_093d5718");
extern const char helpCHBTraceHelperKillPersistent[] __asm__("s_093d5738");
extern CEvTime evTime __asm__("d_09a6b4dc");

void staticInitHBTraceHelper(int initialize, int priority) __asm__("FUN_0807b500");

void staticInitHBTraceHelper(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoCHBTraceHelperLoadPersistent, handleCHBTraceHelperLoadPersistent, nameCHBTraceHelperLoadPersistent, helpCHBTraceHelperLoadPersistent);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoCHBTraceHelperStorePersistent, handleCHBTraceHelperStorePersistent, nameCHBTraceHelperStorePersistent, helpCHBTraceHelperStorePersistent);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoCHBTraceHelperKillPersistent, handleCHBTraceHelperKillPersistent, nameCHBTraceHelperKillPersistent, helpCHBTraceHelperKillPersistent);
    if (int now = priority == 0xffff && initialize == 1)
        constructVersion(&evTime, 1, 0, 0);
    if (int now = priority == 0xffff && initialize == 0)
        evTimeFini(&evTime);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoCHBTraceHelperKillPersistent);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoCHBTraceHelperStorePersistent);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoCHBTraceHelperLoadPersistent);
}
