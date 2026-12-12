#include "flexgps.h"

extern const char s_BruttoLenErr[] __asm__("s_08083754");

int FlexGPS_TelegQueue_Aeltestes_read(struct FlexGPS_QElem **e, int peek) __asm__("FUN_08049ac0");

static int TelegBruttoLen_get(struct FlexGPS_QElem *e)
{
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_BruttoLenErr);
        return -1;
    }
    return (int)e->buf + 16;
}

int FlexGPS_TelegLen_Aeltestes_get(void)
{
    struct FlexGPS_QElem *e;
    int ret;

    ret = FlexGPS_TelegQueue_Aeltestes_read(&e, 1);
    if (e == NULL) {
        if (ret != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_TelegLen_Aeltestes_get -> $ERR Kann Listenelement nicht bestimmen.\n");
            return -1;
        }
        return 0;
    }
    return TelegBruttoLen_get((struct FlexGPS_QElem *)&e->len);
}
