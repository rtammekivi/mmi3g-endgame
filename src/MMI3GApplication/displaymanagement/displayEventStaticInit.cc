/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CHBEvent;
class CHBEventKey;
class CHBEventCreator;
typedef CHBEvent *(*CreateEvent)(int);

void eventKeyInit(CHBEventKey *key, const char *name) __asm__("FUN_08084e20");
void eventKeyFini(CHBEventKey *key) __asm__("FUN_08084e30");
void eventCreatorInit(CHBEventCreator *creator, const char *name, CreateEvent create) __asm__("FUN_0807c900");
void eventCreatorFini(CHBEventCreator *creator) __asm__("FUN_0807c94c");

extern CHBEventKey keyCSPHDisplayMgmtInternalCtrlResponseEvent __asm__("d_09d0186c");
extern CHBEventCreator creatorCSPHDisplayMgmtInternalCtrlResponseEvent __asm__("d_09d01860");
extern const char nameCSPHDisplayMgmtInternalCtrlResponseEvent[] __asm__("s_096a5624");
CHBEvent *createCSPHDisplayMgmtInternalCtrlResponseEvent(int) __asm__("FUN_088d32a8");

void staticInitCSPHDisplayMgmtInternalCtrlResponseEvent(int initialize, int priority) __asm__("FUN_088d3320");

void staticInitCSPHDisplayMgmtInternalCtrlResponseEvent(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        eventKeyInit(&keyCSPHDisplayMgmtInternalCtrlResponseEvent, nameCSPHDisplayMgmtInternalCtrlResponseEvent);
    if (int c = g)
        eventCreatorInit(&creatorCSPHDisplayMgmtInternalCtrlResponseEvent, nameCSPHDisplayMgmtInternalCtrlResponseEvent, createCSPHDisplayMgmtInternalCtrlResponseEvent);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        eventCreatorFini(&creatorCSPHDisplayMgmtInternalCtrlResponseEvent);
    if (int c = g)
        eventKeyFini(&keyCSPHDisplayMgmtInternalCtrlResponseEvent);
}

extern CHBEventKey keyCSPHDisplayMgmtInternalCtrlRequestEvent __asm__("d_09d0187c");
extern CHBEventCreator creatorCSPHDisplayMgmtInternalCtrlRequestEvent __asm__("d_09d01870");
extern const char nameCSPHDisplayMgmtInternalCtrlRequestEvent[] __asm__("s_096a567c");
CHBEvent *createCSPHDisplayMgmtInternalCtrlRequestEvent(int) __asm__("FUN_088d35fc");

void staticInitCSPHDisplayMgmtInternalCtrlRequestEvent(int initialize, int priority) __asm__("FUN_088d3634");

void staticInitCSPHDisplayMgmtInternalCtrlRequestEvent(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        eventKeyInit(&keyCSPHDisplayMgmtInternalCtrlRequestEvent, nameCSPHDisplayMgmtInternalCtrlRequestEvent);
    if (int c = g)
        eventCreatorInit(&creatorCSPHDisplayMgmtInternalCtrlRequestEvent, nameCSPHDisplayMgmtInternalCtrlRequestEvent, createCSPHDisplayMgmtInternalCtrlRequestEvent);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        eventCreatorFini(&creatorCSPHDisplayMgmtInternalCtrlRequestEvent);
    if (int c = g)
        eventKeyFini(&keyCSPHDisplayMgmtInternalCtrlRequestEvent);
}

extern CHBEventKey keyCSPHSplashscreenCtrlRequestEvent __asm__("d_09d018cc");
extern CHBEventCreator creatorCSPHSplashscreenCtrlRequestEvent __asm__("d_09d018c0");
extern const char nameCSPHSplashscreenCtrlRequestEvent[] __asm__("s_096a5860");
CHBEvent *createCSPHSplashscreenCtrlRequestEvent(int) __asm__("FUN_088d47c8");

void staticInitCSPHSplashscreenCtrlRequestEvent(int initialize, int priority) __asm__("FUN_088d4800");

void staticInitCSPHSplashscreenCtrlRequestEvent(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        eventKeyInit(&keyCSPHSplashscreenCtrlRequestEvent, nameCSPHSplashscreenCtrlRequestEvent);
    if (int c = g)
        eventCreatorInit(&creatorCSPHSplashscreenCtrlRequestEvent, nameCSPHSplashscreenCtrlRequestEvent, createCSPHSplashscreenCtrlRequestEvent);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        eventCreatorFini(&creatorCSPHSplashscreenCtrlRequestEvent);
    if (int c = g)
        eventKeyFini(&keyCSPHSplashscreenCtrlRequestEvent);
}
