/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATSms {
    int f0;
    int index;
    int stat;
    char addr[41];
    char pdu[1];
};

int StarRec_PAL_sscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804920c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");
extern const char str_hex2[] __asm__("s_083074dc");
extern const char str_cmgr[] __asm__("s_083078fc");

void ATResp_CMGR(struct GRemoteCtrl *grc, struct ATSms *m) __asm__("FUN_0811a3b0");

void ATResp_CMGR(struct GRemoteCtrl *grc, struct ATSms *m)
{
    char buf[400];
    unsigned int sca;
    unsigned int len;

    if (m != 0) {
        buf[0] = m->pdu[0];
        buf[1] = m->pdu[1];
        buf[2] = 0;
        StarRec_PAL_sscanf(buf, str_hex2, &sca);
        len = StarRec_PAL_strlen(m->pdu) / 2 - sca - 1;
        GRemoteCtrl_Write(grc, buf, StarRec_PAL_sprintf(buf, str_cmgr, m->index, m->stat, len), 1);
        StarRec_PAL_strcpy(buf, m->pdu);
        GRemoteCtrl_Write(grc, buf, StarRec_PAL_strlen(buf), 1);
    }
}
