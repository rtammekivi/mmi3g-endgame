#include "flexgps.h"
#include <string.h>

extern const char s_BruttoLenErr[] __asm__("s_08083754");
extern const char s_FreeErr[] __asm__("s_0808371c");
extern struct FlexGPS_QElem *FlexGPS_QueueReadElem __asm__("d_0808e614");

int FlexGPS_TelegrammQueue_getAeltestes(struct FlexGPS_QElem **e, int peek) __asm__("FUN_08049ac0");

static int TelegBruttoLen_get(struct FlexGPS_QElem *e)
{
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_BruttoLenErr);
        return -1;
    }
    return (int)e->buf + 16;
}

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

int FlexGPS_TelegQueue_Aeltestes_read(void *buf, int max)
{
    struct FlexGPS_QElem *e;
    int ret;
    int len;

    if (buf == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegQueue_Aeltestes_read $ERR NULL-Ptr call\n");
        return -1;
    }
    ret = FlexGPS_TelegrammQueue_getAeltestes(&e, 1);
    if (e == NULL) {
        if (ret != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_Teleg_Aeltestes_read -> $ERR Kann Listenelement nicht bestimmen.\n");
            return -1;
        }
        return 0;
    }
    len = TelegBruttoLen_get((struct FlexGPS_QElem *)&e->len);
    if (len > max)
        len = max;
    memcpy(buf, &e->len, len);
    ret = ElementFree(e);
    if (ret != 0)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegQueue_Aeltestes_read -> $ERR TQE_free returns %d\n", ret);
    return len;
}
