/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
};

struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void AT_SendResult(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_08119438");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
struct tm *StarRec_PAL_localtime(const long *t) __asm__("FUN_08048ec4");
int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");

extern const char fmt_cpbrCat[] __asm__("s_08307688");
extern const char fmt_cpbrNoCat[] __asm__("s_083076a8");
extern const char fmt_cpbr[] __asm__("s_083076c8");
extern const char fmt_cpbrTime[] __asm__("s_083076e4");

void ATResp_CPBRSet(struct GRemoteCtrl *grc) __asm__("FUN_08119b28");

void ATResp_CPBRSet(struct GRemoteCtrl *grc)
{
    char buf[300];
    char name[160];
    unsigned int i = 0;
    long t = 0;
    struct GRemoteCtrl_Elem *e = GRemoteCtrl_Elem(grc, grc->cfg.f5c);
    int len;
    struct tm *tm;

    StarRec_PAL_memset(buf, 0, sizeof(buf));
    if (e == 0) {
        AT_SendResult(grc, 0x100);
        return;
    }
    for (; i < e->pb.entry[0].motherId; ({ i++; __asm__ volatile (""); })) {
        if (grc->data.rec[i].index == 0)
            break;
        AT_HexEncode(name, grc->data.rec[i].name);
        if (e->id == 3) {
            if ((unsigned int)grc->data.rec[i].category <= 9)
                len = StarRec_PAL_sprintf(buf, fmt_cpbrCat, grc->data.rec[i].index, grc->data.rec[i].number,
                                          grc->data.rec[i].numType, name, grc->data.rec[i].category,
                                          grc->data.rec[i].entryId);
            else
                len = StarRec_PAL_sprintf(buf, fmt_cpbrNoCat, grc->data.rec[i].index, grc->data.rec[i].number,
                                          grc->data.rec[i].numType, name, grc->data.rec[i].entryId);
        } else if (StarRec_PAL_strlen(grc->data.rec[i].timestamp) == 0)
            len = StarRec_PAL_sprintf(buf, fmt_cpbr, grc->data.rec[i].index, grc->data.rec[i].number,
                                      grc->data.rec[i].numType, name);
        else {
            t = StarRec_PAL_atoi32(grc->data.rec[i].timestamp);
            tm = StarRec_PAL_localtime(&t);
            len = StarRec_PAL_sprintf(buf, fmt_cpbrTime, grc->data.rec[i].index, grc->data.rec[i].number,
                                      grc->data.rec[i].numType, name, tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
                                      tm->tm_hour, tm->tm_min, tm->tm_sec);
        }
        GRemoteCtrl_Write(grc, buf, len, 1);
        { register char z __asm__ ("r0") = 0; buf[0] = z; }
    }
}
