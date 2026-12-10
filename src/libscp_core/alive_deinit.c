#include "scp.h"

typedef struct AliveDe {
    void *disp;
    int a4[3];
    void *timer;
    int timing;
} AliveDe;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_PAL_TimerDeInit(void *timer);
int StarRec_PAL_TimerUninitializeTiming(void);
int sAlive_FreeEventList(AliveDe *s) __asm__("FUN_0002bd0c");

int Alive_DeInit(AliveDe **pp)
{
    int ret = 0;
    AliveDe *s;

    if (pp == NULL || *pp == NULL) {
        ret = 1;
    } else {
        s = *pp;
        if (sAlive_FreeEventList(s) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(s->disp, "Alive_DeInit(): sAlive_FreeEventList() failed.");
        }
        if (ret == 0 && s->timer != NULL) {
            if (StarRec_PAL_TimerDeInit(&s->timer) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(s->disp, "Alive_DeInit(): StarRec_PAL_TimerDeInit() failed.");
            }
        }
        if (ret == 0 && s->timing == 1) {
            if (StarRec_PAL_TimerUninitializeTiming() != 0) {
                ret = 1;
                CDispatcher_SendError2Router(s->disp, "Alive_DeInit(): StarRec_PAL_TimerUninitializeTiming() failed.");
            }
        }
        if (ret == 0) {
            internStarRec_PAL_free(*pp);
            *pp = NULL;
        }
    }
    return ret;
}
