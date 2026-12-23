/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrSrec {
    int f0[65];
    void *udp;
    int f264[84];
    int f600;
    int f604[120];
    void *lexicon;
};

extern char s_0815ea78[], s_0815f680[], s_08160dc0[], s_08160dd0[], s_08160de4[], s_08160df8[];
extern char s_08160e08[], s_08160e14[], s_08160e44[], s_08160e5c[], s_08160e68[], s_08160e78[];

int LexFind_Open(void *find, void *config, char *message, int size, int a, int count, char *names, int width, int *active) __asm__("FUN_081067b8");
char *UdpList_GetNames(void *udp, int width) __asm__("FUN_0810a148");
int UdpList_GetCount(void *udp) __asm__("FUN_0810a1d4");
int Udp_TraceActivated(void *srec, int count) __asm__("FUN_0810a1e4");
void Udp_FreeNames(void *names) __asm__("FUN_0810a218");
int DsrF_OpenLexicon(int handle) __asm__("FUN_080b1b94");

int DsrF_OpenLexicon(int handle)
{
    int active;
    char *names;
    void *udp;
    int err;
    int ret = DsrF_CheckState(handle, 3, 4, 11, 13, 14, DSR_END_STATES);

    if (ret != 0)
        goto done;
    udp = ((struct DsrSrec *)DSR_handles[handle]->srec)->udp;
    names = UdpList_GetNames(udp, 10);
    if (names == 0)
        return 9;
    err = LexFind_Open(((struct DsrSrec *)DSR_handles[handle]->srec)->lexicon, DSR_handles[handle]->config, DSR_handles[handle]->message, 257,
                       ((struct DsrSrec *)DSR_handles[handle]->srec)->f600, UdpList_GetCount(udp), names, 10, &active);
    Udp_FreeNames(names);
    if (err == 0)
        err = Udp_TraceActivated(DSR_handles[handle]->srec, active);
    switch (err) {
    case 0:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815ea78);
        break;
    case 0x5110:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
        ret = 9;
        break;
    case 0x510a:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160dc0);
        ret = 45;
        break;
    case 0x510d:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160dd0);
        ret = 47;
        break;
    case 0x5106:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160de4);
        ret = 8;
        break;
    case 0x5184:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160df8);
        ret = 47;
        break;
    case 0x5105:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160e08);
        ret = 8;
        break;
    case 0x5101:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160e14);
        ret = 21;
        break;
    case 0x5185:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160e44);
        ret = 46;
        break;
    case 0x5188:
        StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160e5c);
        ret = 10;
        break;
    case 0xd186:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160e68);
        ret = 21;
        break;
    default:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160e78);
        ret = 69;
        break;
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);

done:
    return ret;
}
