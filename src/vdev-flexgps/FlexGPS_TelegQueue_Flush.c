#include "flexgps.h"

extern const char s_FreeErr[] __asm__("s_0808371c");
extern struct FlexGPS_QElem *FlexGPS_QueueReadElem __asm__("d_0808e614");

int FlexGPS_TelegQueue_Aeltestes_read(struct FlexGPS_QElem **e, int peek) __asm__("FUN_08049ac0");

static int ElementFree(struct FlexGPS_QElem *e)
{
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_FreeErr);
        return -1;
    }
    e->flags &= ~0x20;
    e->len = 1234;
    e->flags &= ~0x10;
    FlexGPS_QueueReadElem = 0;
    return 0;
}

int FlexGPS_TelegQueue_Flush(void)
{
    int n = 0;
    struct FlexGPS_QElem *e;

    do {
        FlexGPS_TelegQueue_Aeltestes_read(&e, 0);
        if (e != NULL) {
            ElementFree(e);
            n++;
        }
    } while (e != NULL);
    return n;
}
