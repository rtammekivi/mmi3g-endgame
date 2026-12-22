/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceServiceInterval __asm__("d_09cfe8b0");
extern const CHBTraceInfo traceServiceOil __asm__("d_09cfe8a4");
extern const CHBTraceInfo traceKombi898 __asm__("d_09cfe898");
extern const CHBTraceInfo traceClockTime __asm__("d_09cfe880");
extern const CHBTraceInfo traceKombi874 __asm__("d_09cfe874");
extern const CHBTraceInfo traceKombi85c __asm__("d_09cfe85c");
extern const char s_09674f70[];
extern const char s_09674e10[];
extern const char s_09674e68[];
extern const CHBTraceInfo traceKombi82c __asm__("d_09cfe82c");
extern const char s_09675094[];
extern const char s_096750b0[];
extern const char s_0967510c[];
extern const char s_0967514c[];
extern const CHBTraceInfo traceKombi868 __asm__("d_09cfe868");
extern const char s_09674df0[];
extern const char s_09674ec0[];
extern const char s_09674ef0[];
extern const char s_09674f20[];
extern const CHBTraceInfo traceKombi850 __asm__("d_09cfe850");
extern const CHBTraceInfo traceKombi844 __asm__("d_09cfe844");
extern const CHBTraceInfo traceKombi838 __asm__("d_09cfe838");
extern const CHBTraceInfo traceInfoKombiSwitch __asm__("d_09cfe820");
extern const char sKombiOff1[] __asm__("s_09675184");
extern const char sKombiOn1[] __asm__("d_0967518c");
extern const char sKombiOff2[] __asm__("s_09675190");
extern const char sKombiOn2[] __asm__("d_09675198");
extern const char sKombiSwitchFmt[] __asm__("s_0967519c");
extern const char s_09674d54[];
extern const char s_09674d68[];
extern const char s_09674d90[];
extern const char s_09674f84[];
extern const char s_09674f9c[];
extern const char s_09674fc4[];
extern const char s_09674fdc[];
extern const char s_09675024[];
extern const char s_0967503c[];
extern const char s_09674be0[];
extern const char s_09674bfc[];
extern const char s_09674c24[];
extern const char s_09674c40[];
extern const char s_09674c68[];
extern const char s_09674c80[];
extern const char s_09674cfc[];
extern const char s_09674d0c[];

const char *typeName(int v) __asm__("FUN_08864e90") __attribute__((const));
const char *unitName(int v) __asm__("FUN_08864ee0") __attribute__((const));
const char *stateName(int v) __asm__("FUN_08865220");
const char *modeName(int v) __asm__("FUN_08864f0c");
const char *levelName(int v) __asm__("FUN_08865068");
const char *optionName(int v) __asm__("FUN_088651dc");
const char *switchName(int v) __asm__("FUN_08865240");

struct SServiceIntervalData {
    int oilChangeType;
    int oilChangeUnit;
    int distance;
    int inspectionType;
    int days;
};

struct SKombi4 {
    int a0;
    int a1;
    int a2;
    int a3;
};

struct SClockTime {
    unsigned char hours;
    unsigned char minutes;
    unsigned char seconds;
    unsigned char format;
    int source;
};

struct SKombi7 {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
};

struct SKombi8 {
    int h0;
    int h1;
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
    int a7;
};

struct SOptions12 {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
    int a7;
    int a8;
    int a9;
    int a10;
    int a11;
};

struct SKombi16 {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
    int a7;
    int a8;
    int a9;
    int a10;
    int a11;
    int a12;
    int a13;
    int a14;
    int a15;
};

struct SServiceIntervalOil {
    int type;
    int days;
    int unit;
    int distance;
    int flag;
};

struct SKombi3 {
    int a0;
    int a1;
    unsigned char b8;
};

struct SKombi5 {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
};

void dumpServiceInterval(const char *where, const SServiceIntervalData &d) __asm__("FUN_08865260");
void dumpServiceOil(const char *where, const SServiceIntervalOil &d) __asm__("FUN_08865300");
void dumpKombi7(const char *where, const SKombi7 &d) __asm__("FUN_08865548");
void dumpKombi16(const char *where, const SKombi16 &d) __asm__("FUN_08865620");
void dumpKombi8(const char *where, const SKombi8 &d) __asm__("FUN_08865780");
void dumpKombi3(const char *where, const SKombi3 &d) __asm__("FUN_08865858");
void dumpOptions4(const char *where, const SKombi4 &d) __asm__("FUN_088658ec");
void dumpOptions5(const char *where, const SKombi5 &d) __asm__("FUN_08865984");
void dumpKombi4(const char *where, const SKombi4 &d) __asm__("FUN_088653a0");
void dumpClockTime(const char *where, const SClockTime &d) __asm__("FUN_088654a8");
void dumpOptions12(const char *where, const SOptions12 &d) __asm__("FUN_08865a24");
void traceKombiSwitch(char *self, int state, const char *where, int value) __asm__("FUN_08865b34");

void dumpServiceInterval(const char *where, const SServiceIntervalData &d)
{
    CHBTrace trace(&traceServiceInterval);
    trace.info(s_09674be0, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674bfc, typeName(d.oilChangeType), unitName(d.oilChangeUnit), d.distance,
                    typeName(d.inspectionType), d.days);
}

void dumpServiceOil(const char *where, const SServiceIntervalOil &d)
{
    CHBTrace trace(&traceServiceOil);
    trace.info(s_09674c24, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674c40, typeName(d.type), d.days, typeName(d.unit), d.distance, unitName(d.flag));
}

void dumpKombi4(const char *where, const SKombi4 &d)
{
    CHBTrace trace(&traceKombi898);
    trace.info(s_09674c68, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674c80, stateName(d.a0), stateName(d.a1), stateName(d.a2), stateName(d.a3));
}

void dumpClockTime(const char *where, const SClockTime &d)
{
    CHBTrace trace(&traceClockTime);
    trace.info(s_09674cfc, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674d0c, d.hours, d.minutes, d.seconds, d.format, stateName(d.source));
}

void dumpKombi7(const char *where, const SKombi7 &d)
{
    CHBTrace trace(&traceKombi874);
    trace.info(s_09674d54, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674d68, modeName(d.a0), stateName(d.a1), stateName(d.a2));
    if (trace.isEnabled(64))
        trace.debug(s_09674d90, stateName(d.a3), stateName(d.a4), stateName(d.a5), stateName(d.a6));
}

void dumpKombi16(const char *where, const SKombi16 &d)
{
    CHBTrace trace(&traceKombi868);
    trace.info(s_09674df0, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674e10, stateName(d.a0), stateName(d.a1), stateName(d.a2), stateName(d.a3));
    if (trace.isEnabled(64))
        trace.debug(s_09674e68, stateName(d.a4), stateName(d.a5), stateName(d.a6), stateName(d.a7));
    if (trace.isEnabled(64))
        trace.debug(s_09674ec0, stateName(d.a8), stateName(d.a9));
    if (trace.isEnabled(64))
        trace.debug(s_09674ef0, stateName(d.a10), stateName(d.a11));
    if (trace.isEnabled(64))
        trace.debug(s_09674f20, stateName(d.a12), stateName(d.a13), stateName(d.a14), stateName(d.a15));
}

void dumpKombi8(const char *where, const SKombi8 &d)
{
    CHBTrace trace(&traceKombi85c);
    trace.info(s_09674f70, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674e10, stateName(d.a0), stateName(d.a1), stateName(d.a2), stateName(d.a3));
    if (trace.isEnabled(64))
        trace.debug(s_09674e68, stateName(d.a4), stateName(d.a5), stateName(d.a6), stateName(d.a7));
}

void dumpKombi3(const char *where, const SKombi3 &d)
{
    CHBTrace trace(&traceKombi850);
    trace.info(s_09674f84, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674f9c, stateName(d.a0), levelName(d.a1), d.b8);
}

void dumpOptions4(const char *where, const SKombi4 &d)
{
    CHBTrace trace(&traceKombi844);
    trace.info(s_09674fc4, where);
    if (trace.isEnabled(64))
        trace.debug(s_09674fdc, optionName(d.a0), optionName(d.a1), optionName(d.a2), optionName(d.a3));
}

void dumpOptions5(const char *where, const SKombi5 &d)
{
    CHBTrace trace(&traceKombi838);
    trace.info(s_09675024, where);
    if (trace.isEnabled(64))
        trace.debug(s_0967503c, optionName(d.a0), optionName(d.a1), optionName(d.a2), optionName(d.a3),
                    optionName(d.a4));
}

void dumpOptions12(const char *where, const SOptions12 &d)
{
    CHBTrace trace(&traceKombi82c);
    trace.info(s_09675094, where);
    if (trace.isEnabled(64))
        trace.debug(s_096750b0, optionName(d.a0), optionName(d.a1), optionName(d.a2), optionName(d.a3),
                    optionName(d.a4), optionName(d.a5));
    if (trace.isEnabled(64))
        trace.debug(s_0967510c, optionName(d.a6), optionName(d.a7), optionName(d.a8));
    if (trace.isEnabled(64))
        trace.debug(s_0967514c, optionName(d.a9), optionName(d.a10), optionName(d.a11));
}

void traceKombiSwitch(char *self, int state, const char *where, int value)
{
    CHBTrace trace(&traceInfoKombiSwitch);
    if (trace.isEnabled(64))
        trace.debug(sKombiSwitchFmt, switchName(state), where, !*(int *)(self + 20) ? sKombiOff1 : sKombiOn1, !value ? sKombiOff2 : sKombiOn2);
}
