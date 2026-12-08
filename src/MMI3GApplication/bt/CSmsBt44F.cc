/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0897ced0 __asm__("d_09d06290");
extern const char s1_0897ced0[] __asm__("s_096f49fc");
extern const char s2_0897ced0[] __asm__("s_096f4a3c");
extern const char s3_0897ced0[] __asm__("s_096f4a70");
extern const char s4_0897ced0[] __asm__("s_096f4a90");
extern const char s5_0897ced0[] __asm__("s_096f4ab4");
extern const char s6_0897ced0[] __asm__("s_096f4ae0");

typedef void (*Vc44F)(void *, int *);

int req44F(void *o, int *v, const CHBString *s) __asm__("FUN_0897bb88");
void init44F(void *s) __asm__("FUN_0922912c");
int post44F(void *o, void *s) __asm__("FUN_09229154");
void done44F(void *s) __asm__("FUN_0897ce8c");

void f0897ced0(char *self, unsigned *kind, CHBString *a, CHBString *b) __asm__("FUN_0897ced0");
void f0897ced0(char *self, unsigned *kind, CHBString *a, CHBString *b)
{
    CHBTrace trace(&trace0897ced0);
    if (trace.isEnabled(64))
        trace.debug(s1_0897ced0, *kind, *(char **)a + 17, *(char **)b + 17);
    int l36;
    int l40;
    int l44;
    int l48;
    int l52;
    int l56;
    int l60 = 0;
    int e = *(int *)(*(char **)b + 12) == 0;
    if (!e) {
        switch (*kind) {
        case 0:
        case 1:
        case 4:
            l36 = 7;
            ((Vc44F) * (int *)(*(char **)self + 0xf4))(self, &l36);
            trace.error(s2_0897ced0);
            break;
        case 2:
            l40 = 3;
            req44F(*(void **)(self + 0x420), &l40, a);
            trace.info(s3_0897ced0);
            break;
        case 3:
            l44 = 4;
            req44F(*(void **)(self + 0x420), &l44, a);
            trace.info(s4_0897ced0);
            break;
        default:
            l48 = 7;
            ((Vc44F) * (int *)(*(char **)self + 0xf4))(self, &l48);
            trace.error(s5_0897ced0, *kind);
            break;
        }
    } else {
        switch (*kind) {
        case 0:
            l60 = 1;
            break;
        case 1:
            l60 = 2;
            break;
        case 2:
        case 3:
            l52 = 7;
            ((Vc44F) * (int *)(*(char **)self + 0xf4))(self, &l52);
            trace.error(s6_0897ced0);
            return;
        case 4:
            l60 = 5;
            break;
        default:
            l56 = 7;
            ((Vc44F) * (int *)(*(char **)self + 0xf4))(self, &l56);
            trace.error(s5_0897ced0, *kind);
            return;
        }
        req44F(*(void **)(self + 0x420), &l60, a);
    }
    char buf[32];
    init44F(buf);
    *(CHBString *)buf = *a;
    *(CHBString *)(buf + 4) = *b;
    *(int *)(buf + 8) = l60;
    CHBString *src = (CHBString *)(self + 0xb4);
    *(CHBString *)(buf + 12) = src[0];
    *(CHBString *)(buf + 16) = src[1];
    *(CHBString *)(buf + 20) = src[2];
    *(CHBString *)(buf + 24) = src[3];
    *(CHBString *)(buf + 28) = src[4];
    post44F(*(char **)(self + 0x4f4) + 0x1f8, buf);
    done44F(buf);
}
