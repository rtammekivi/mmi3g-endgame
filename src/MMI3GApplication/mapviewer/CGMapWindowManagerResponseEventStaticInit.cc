/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGStaticPoints.h"

class CHBEventCreator;
class CHBEventName;
typedef void *(*CreateEvent)();

void eventNameInit(CHBEventName *event, const char *name) __asm__("FUN_08084e20");
void eventCreatorInit(CHBEventCreator *creator, const char *name, CreateEvent create) __asm__("FUN_0807c900");
void eventCreatorFini(CHBEventCreator *creator) __asm__("FUN_0807c94c");
void eventNameFini(CHBEventName *event) __asm__("FUN_08084e30");

extern CHBEventName eventNameCGMapWindowManagerResponseEvent __asm__("d_09a6c770");
extern const char textCGMapWindowManagerResponseEvent[] __asm__("s_093e2304");
extern CHBEventCreator eventCreatorCGMapWindowManagerResponseEvent __asm__("d_09a6c764");
void *createCGMapWindowManagerResponseEvent() __asm__("FUN_080d2654");

void staticInitGMapWindowManagerResponseEvent(int initialize, int priority) __asm__("FUN_080d26cc");

void staticInitGMapWindowManagerResponseEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        eventNameInit(&eventNameCGMapWindowManagerResponseEvent, textCGMapWindowManagerResponseEvent);
    if (int now = priority == 0xffff && initialize == 1)
        eventCreatorInit(&eventCreatorCGMapWindowManagerResponseEvent, textCGMapWindowManagerResponseEvent, createCGMapWindowManagerResponseEvent);
    if (int now = priority == 0xffff && initialize == 0)
        eventCreatorFini(&eventCreatorCGMapWindowManagerResponseEvent);
    if (int now = priority == 0xffff && initialize == 0)
        eventNameFini(&eventNameCGMapWindowManagerResponseEvent);
}
