/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0898ee60 __asm__("d_09d06f18");
extern const char dat0898ee60[] __asm__("d_09d06054");
extern const char m096ff788[] __asm__("s_096ff788");
extern const char m097003cc[] __asm__("s_097003cc");
extern const char m0970041c[] __asm__("s_0970041c");
extern const char m0970045c[] __asm__("s_0970045c");
extern const char m09700464[] __asm__("s_09700464");
extern const char m097004b4[] __asm__("s_097004b4");
extern const char m097004f0[] __asm__("s_097004f0");
extern const char m09700500[] __asm__("s_09700500");
extern const char m09700544[] __asm__("s_09700544");
extern const char m09700554[] __asm__("s_09700554");
extern const char m09700598[] __asm__("s_09700598");
extern const char m097005a8[] __asm__("s_097005a8");
extern const char m097005ec[] __asm__("s_097005ec");
extern const char m0970064c[] __asm__("s_0970064c");
extern const char m097006a8[] __asm__("s_097006a8");
extern const char m09700704[] __asm__("s_09700704");
extern const char m09700764[] __asm__("s_09700764");
extern const char m097007c0[] __asm__("s_097007c0");
extern const char m09700818[] __asm__("s_09700818");
extern const char m09700870[] __asm__("s_09700870");
extern const char m097008c4[] __asm__("s_097008c4");

struct L44G {
    int a;
    int b;
    int c;
};

void lctor44G(L44G *l) __asm__("FUN_08736aec");
void ldtor44G(L44G *l) __asm__("FUN_08736b3c");
void cb44G(void *o, int a, int b) __asm__("FUN_08fe0e8c");
int post44G(void *o, unsigned a, unsigned b, CHBString *s) __asm__("FUN_089838c0");

typedef void (*Vc44G)(void *, void *);

void f0898ee60(char *self, unsigned *p, unsigned *q) __asm__("FUN_0898ee60");
void f0898ee60(char *self, unsigned *p, unsigned *q)
{
    CHBTrace trace(&trace0898ee60);
    L44G l;
    lctor44G(&l);
    ((CHBString *)&l.b)->operator=(m096ff788);
    switch (*p) {
    case 0:
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 12:
    case 13:
        l.a = 1;
        trace.info(m097003cc);
        trace.info(m0970041c);
        break;
    case 2:
        cb44G(self, 0x80000016, 1);
        l.a = 1;
        trace.info(m097003cc);
        trace.info(m0970041c);
        break;
    case 10:
        l.a = 2;
        ((CHBString *)&l.b)->operator=(m0970045c);
        trace.info(m09700464);
        trace.info(m097004b4);
        break;
    case 11:
        l.a = 2;
        ((CHBString *)&l.b)->operator=(m097004f0);
        trace.info(m09700464);
        trace.info(m09700500);
        break;
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        l.a = 2;
        ((CHBString *)&l.b)->operator=(m09700544);
        trace.info(m09700464);
        trace.info(m09700554);
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
        l.a = 2;
        ((CHBString *)&l.b)->operator=(m09700598);
        trace.info(m09700464);
        trace.info(m097005a8);
        break;
    case 3:
    case 4:
        l.a = 1;
        trace.info(m097005ec);
        break;
    }
    switch (*q) {
    case 0:
        l.c = 2;
        trace.info(m0970064c);
        break;
    case 1:
        l.c = 1;
        trace.info(m097006a8);
        break;
    case 2:
        l.c = 3;
        trace.info(m09700704);
        break;
    case 3:
        l.c = 4;
        trace.info(m09700764);
        break;
    case 4:
        l.c = 5;
        trace.info(m097007c0);
        break;
    case 7:
        l.c = 0;
        trace.info(m09700818);
        break;
    default:
        l.c = 0;
        trace.info(m09700818);
        break;
    }
    char *o = *(char **)(self + 44);
    if (*(int *)(o + 0xf64) == 0) {
        ((Vc44G) * (int *)(*(char **)o + 64 + 16))(o, &l.a);
        trace.info(m09700870);
    } else {
        trace.info(m097008c4);
    }
    char *r = *(char **)(self + 44) + 0x25c;
    {
        CHBString s(dat0898ee60);
        post44G(r, *p, *q, &s);
    }
    ldtor44G(&l);
}
