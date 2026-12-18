/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

struct CConsoleCommand;
struct CConsoleArg;
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");

extern const CHBTraceInfo ti0842261c __asm__("d_09cdb660");
extern char *g0842261c __asm__("d_09a37790");
extern char *h0842261c __asm__("d_09cdb66c");
extern const char m1_0842261c[] __asm__("s_0950df68");
extern const char m2_0842261c[] __asm__("s_0950df9c");
int set0842261c(char *h, char *g, const CHBString &s) __asm__("FUN_0846fc74");

int f0842261c() __asm__("FUN_0842261c");
int f0842261c()
{
    CHBTrace trace(&ti0842261c);
    CHBString s;
    getArgString((CConsoleCommand *)0x09cdb608, (CConsoleArg *)0x09cdb5f8, &s);
    if (g0842261c) {
        trace.info(m1_0842261c, s.c_str());
        set0842261c(h0842261c, g0842261c, s);
    } else
        trace.info(m2_0842261c);
    return 0;
}

extern const CHBTraceInfo ti084226c0 __asm__("d_09cdb660");
extern char *g084226c0 __asm__("d_09a37790");
extern char *h084226c0 __asm__("d_09cdb66c");
extern const char m1_084226c0[] __asm__("s_0950dfd8");
extern const char m2_084226c0[] __asm__("s_0950e00c");
void set084226c0(char *h, const CHBString &s) __asm__("FUN_0846fcd8");

int f084226c0() __asm__("FUN_084226c0");
int f084226c0()
{
    CHBTrace trace(&ti084226c0);
    CHBString s;
    getArgString((CConsoleCommand *)0x09cdb5dc, (CConsoleArg *)0x09cdb5cc, &s);
    if (g084226c0) {
        trace.info(m1_084226c0, s.c_str());
        set084226c0(h084226c0, s);
    } else
        trace.info(m2_084226c0);
    return 0;
}

void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
extern const CHBTraceInfo ti08422760 __asm__("d_09cdb660");
extern char *g08422760 __asm__("d_09a37790");
extern char *h08422760 __asm__("d_09cdb66c");
extern const char m1_08422760[] __asm__("s_0950e070");
extern const char m2_08422760[] __asm__("s_0950e0b0");
extern const char n0_08422760[] __asm__("s_0950e048");
extern const char n1_08422760[] __asm__("s_0950e05c");
extern const char n2_08422760[] __asm__("s_0950d76c");
enum E08422760 { E08422760_0, E08422760_1 };
void set08422760(char *h, const E08422760 &e) __asm__("FUN_0846fbac");

int f08422760() __asm__("FUN_08422760");
int f08422760()
{
    CHBTrace trace(&ti08422760);
    int v;
    getArgInt((CConsoleCommand *)0x09cdb5b0, (CConsoleArg *)0x09cdb5a0, &v);
    if (g08422760) {
        E08422760 e = (E08422760)v;
        trace.info(m1_08422760, e == E08422760_0 ? n0_08422760 : e == E08422760_1 ? n1_08422760 : n2_08422760);
        set08422760(h08422760, e);
    } else
        trace.info(m2_08422760);
    return 0;
}

extern const CHBTraceInfo ti08422940 __asm__("d_09cdb660");
extern char *g08422940 __asm__("d_09a37790");
extern char *h08422940 __asm__("d_09cdb66c");
extern const char m1_08422940[] __asm__("s_0950e264");
extern const char m2_08422940[] __asm__("s_0950e2a4");
extern const char n0_08422940[] __asm__("s_0950e200");
extern const char n1_08422940[] __asm__("s_0950e210");
extern const char n2_08422940[] __asm__("s_0950e22c");
extern const char n3_08422940[] __asm__("s_0950e24c");
extern const char nd_08422940[] __asm__("s_0950d76c");
enum E08422940 { E08422940_0, E08422940_1, E08422940_2, E08422940_3 };
int set08422940(char *h, char *g, const E08422940 &e) __asm__("FUN_0846fc1c");

int f08422940() __asm__("FUN_08422940");
int f08422940()
{
    CHBTrace trace(&ti08422940);
    int v;
    getArgInt((CConsoleCommand *)0x09cdb548, (CConsoleArg *)0x09cdb538, &v);
    if (g08422940) {
        E08422940 e = (E08422940)v;
        const char *n;
        switch (e) {
        case E08422940_0:
            n = n0_08422940;
            break;
        case E08422940_1:
            n = n1_08422940;
            break;
        case E08422940_2:
            n = n2_08422940;
            break;
        case E08422940_3:
            n = n3_08422940;
            break;
        default:
            n = nd_08422940;
            break;
        }
        trace.info(m1_08422940, n);
        set08422940(h08422940, g08422940, e);
    } else
        trace.info(m2_08422940);
    return 0;
}

extern const CHBTraceInfo ti08422804 __asm__("d_09cdb660");
extern char *g08422804 __asm__("d_09a37790");
extern char *h08422804 __asm__("d_09cdb66c");
extern const char m1_08422804[] __asm__("s_0950e170");
extern const char m2_08422804[] __asm__("s_0950e1c0");
extern const char n0_08422804[] __asm__("s_0950e0f8");
extern const char n1_08422804[] __asm__("s_0950e104");
extern const char n2_08422804[] __asm__("s_0950e10c");
extern const char n3_08422804[] __asm__("s_0950e118");
extern const char n4_08422804[] __asm__("s_0950e120");
extern const char n5_08422804[] __asm__("s_0950e12c");
extern const char n6_08422804[] __asm__("s_0950e13c");
extern const char n7_08422804[] __asm__("s_0950e150");
extern const char n8_08422804[] __asm__("s_0950e168");
extern const char nd_08422804[] __asm__("s_0950d76c");
enum E08422804 { E08422804_0, E08422804_1, E08422804_2, E08422804_3, E08422804_4, E08422804_5, E08422804_6, E08422804_7, E08422804_8 };
int set08422804(char *h, char *g, const E08422804 &e, const CHBString &s) __asm__("FUN_0846fa94");

int f08422804() __asm__("FUN_08422804");
int f08422804()
{
    CHBTrace trace(&ti08422804);
    CHBString s;
    int v;
    getArgInt((CConsoleCommand *)0x09cdb584, (CConsoleArg *)0x09cdb574, &v);
    getArgString((CConsoleCommand *)0x09cdb584, (CConsoleArg *)0x09cdb564, &s);
    if (g08422804) {
        E08422804 e = (E08422804)v;
        const char *n;
        switch (e) {
        case E08422804_0:
            n = n0_08422804;
            break;
        case E08422804_1:
            n = n1_08422804;
            break;
        case E08422804_2:
            n = n2_08422804;
            break;
        case E08422804_3:
            n = n3_08422804;
            break;
        case E08422804_4:
            n = n4_08422804;
            break;
        case E08422804_5:
            n = n5_08422804;
            break;
        case E08422804_6:
            n = n6_08422804;
            break;
        case E08422804_7:
            n = n7_08422804;
            break;
        case E08422804_8:
            n = n8_08422804;
            break;
        default:
            n = nd_08422804;
            break;
        }
        trace.info(m1_08422804, n, s.c_str());
        set08422804(h08422804, g08422804, e, s);
    } else
        trace.info(m2_08422804);
    return 0;
}
