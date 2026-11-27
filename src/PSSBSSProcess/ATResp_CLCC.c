/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
int GRemoteCtrl_GetFd40(struct GRemoteCtrl *grc) __asm__("FUN_081077a0");
int GRemoteCtrl_GetFd54(struct GRemoteCtrl *grc) __asm__("FUN_081076e6");
extern const char str_cncc[] __asm__("s_08307c94");
extern const char str_clccName[] __asm__("s_08307ca8");
extern const char str_clccNoName[] __asm__("s_08307cd0");
extern const char str_clccEmpty[] __asm__("s_08307cf4");

int ATResp_CLCC(struct GRemoteCtrl *grc) __asm__("FUN_0811b1b4");

int ATResp_CLCC(struct GRemoteCtrl *grc)
{
    unsigned int n;
    int hf;
    char *buf;
    int empty;
    unsigned int i;
    int len;
    int fd54;

    if (GRemoteCtrl_GetFd40(grc) == 1) {
        n = 0;
        hf = 0;
        empty = 1;
        for (i = 0; i < 7; i++)
            if (grc->data.call[i].used != 0)
                n++;
        buf = internStarRec_PAL_calloc(n + 1, 381);
        if (buf == 0)
            return 0;
        fd54 = GRemoteCtrl_GetFd54(grc);
        switch (grc->data.handsFree == 1) {
        case 0:
            hf = 1;
            break;
        case 1:
        case 2:
            hf = 0;
            break;
        }
        len = StarRec_PAL_sprintf(buf, str_cncc, n, fd54, hf);
        for (i = 0; i < 7; i++) {
            if (grc->data.call[i].used != 0) {
                if (StarRec_PAL_strlen(grc->data.call[i].name) != 0)
                    len += StarRec_PAL_sprintf(buf + len, str_clccName, i + 1, grc->data.call[i].dir,
                                               grc->data.call[i].state, grc->data.call[i].mode,
                                               grc->data.call[i].mpty, grc->data.call[i].number,
                                               grc->data.call[i].type, grc->data.call[i].name,
                                               grc->data.call[i].prio);
                else
                    len += StarRec_PAL_sprintf(buf + len, str_clccNoName, i + 1, grc->data.call[i].dir,
                                               grc->data.call[i].state, grc->data.call[i].mode,
                                               grc->data.call[i].mpty, grc->data.call[i].number,
                                               grc->data.call[i].type, grc->data.call[i].prio);
                empty = 0;
            }
        }
        if (empty == 1)
            len += StarRec_PAL_sprintf(buf + len, str_clccEmpty);
        GRemoteCtrl_ATSend(grc, buf, len);
        internStarRec_PAL_free(buf);
    }
    return 0;
}
