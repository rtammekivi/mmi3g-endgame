/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBEventCreator;
class CHBEventName;
typedef void *(*CreateEvent)();

void eventNameInit(CHBEventName *event, const char *name) __asm__("FUN_08084e20");
void eventCreatorInit(CHBEventCreator *creator, const char *name, CreateEvent create) __asm__("FUN_0807c900");
void eventCreatorFini(CHBEventCreator *creator) __asm__("FUN_0807c94c");
void eventNameFini(CHBEventName *event) __asm__("FUN_08084e30");

extern CHBEventName eventNameCSPSwdlDevCtrlRequestEvent __asm__("d_09ce5200");
extern const char textCSPSwdlDevCtrlRequestEvent[] __asm__("s_095c6f20");
extern CHBEventCreator eventCreatorCSPSwdlDevCtrlRequestEvent __asm__("d_09ce51f4");
void *createCSPSwdlDevCtrlRequestEvent() __asm__("FUN_086c4b44");

void staticInitSPSwdlDevCtrlRequestEvent(int initialize, int priority) __asm__("FUN_086c4b7c");

void staticInitSPSwdlDevCtrlRequestEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        eventNameInit(&eventNameCSPSwdlDevCtrlRequestEvent, textCSPSwdlDevCtrlRequestEvent);
    if (int now = priority == 0xffff && initialize == 1)
        eventCreatorInit(&eventCreatorCSPSwdlDevCtrlRequestEvent, textCSPSwdlDevCtrlRequestEvent, createCSPSwdlDevCtrlRequestEvent);
    if (int now = priority == 0xffff && initialize == 0)
        eventCreatorFini(&eventCreatorCSPSwdlDevCtrlRequestEvent);
    if (int now = priority == 0xffff && initialize == 0)
        eventNameFini(&eventNameCSPSwdlDevCtrlRequestEvent);
}
