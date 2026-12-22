/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SLogged {
    int f[32];
};

void logState(SLogged *self, int kind, const char *msg, int v) __asm__("FUN_0885777c");
int propValue(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");
int propChar(const void *element) __asm__("FUN_0809d178");
int commitState(int target, int a) __asm__("FUN_08c5ae20");
extern const CHBTraceInfo traceChain_0884ff20 __asm__("d_09cfded0");
extern const char sChain_0884ff20[] __asm__("s_0966c0e0");
extern const CHBTraceInfo traceChain_0884ffd8 __asm__("d_09cfdec4");
extern const char sChain_0884ffd8[] __asm__("s_0966c108");
extern const CHBTraceInfo traceChain_08850090 __asm__("d_09cfdeb8");
extern const char sChain_08850090[] __asm__("s_0966c12c");
extern const CHBTraceInfo traceChain_08850148 __asm__("d_09cfdeac");
extern const char sChain_08850148[] __asm__("s_0966c150");
extern const CHBTraceInfo traceChain_0885021c __asm__("d_09cfdea0");
extern const char sChain_0885021c[] __asm__("s_0966c170");
extern const CHBTraceInfo traceChain_088502f0 __asm__("d_09cfde94");
extern const char sChain_088502f0[] __asm__("s_0966c190");
extern const CHBTraceInfo traceChain_088503c4 __asm__("d_09cfde88");
extern const char sChain_088503c4[] __asm__("s_0966c190");
extern const CHBTraceInfo traceChain_08850660 __asm__("d_09cfde58");
extern const char sChain_08850660[] __asm__("s_0966c1e0");
extern const CHBTraceInfo traceChain_0885072c __asm__("d_09cfde4c");
extern const char sChain_0885072c[] __asm__("s_0966c1fc");

int resolveState_091f3a02(int) __asm__("FUN_091f3a02");
int copyState_0884f9d4(int target, int v) __asm__("FUN_0884f9d4");
int copyState_0884f954(int target, int v) __asm__("FUN_0884f954");
int copyState_0884f994(int target, int v) __asm__("FUN_0884f994");
void chain_0884ff20(SLogged *self, const int &v) __asm__("FUN_0884ff20");
void chain_0884ffd8(SLogged *self, const int &v) __asm__("FUN_0884ffd8");
void chain_08850090(SLogged *self, const int &v) __asm__("FUN_08850090");
int resolveState_091f39da(int) __asm__("FUN_091f39da");
int copyState_0884f914(int target, int v) __asm__("FUN_0884f914");
int copyState_0884f8d4(int target, int v) __asm__("FUN_0884f8d4");
int copyState_0884f84c(int target, int v) __asm__("FUN_0884f84c");
int copyState_0884f890(int target, int v) __asm__("FUN_0884f890");
void chain_08850148(SLogged *self, const int &v) __asm__("FUN_08850148");
void chain_0885021c(SLogged *self, const int &v) __asm__("FUN_0885021c");
void chain_088502f0(SLogged *self, const int &v) __asm__("FUN_088502f0");
void chain_088503c4(SLogged *self, const int &v) __asm__("FUN_088503c4");
int resolveState_091f3796(int) __asm__("FUN_091f3796");
int copyState_0884f48c(int target, int v) __asm__("FUN_0884f48c");
int resolveState_091f38c2(int) __asm__("FUN_091f38c2");
int copyState_0884f5cc(int target, int v) __asm__("FUN_0884f5cc");
int copyState_0884f68c(int target, int v) __asm__("FUN_0884f68c");
int copyState_0884f60c(int target, int v) __asm__("FUN_0884f60c");
int copyState_0884f64c(int target, int v) __asm__("FUN_0884f64c");
void chain_08850660(SLogged *self, const int &v) __asm__("FUN_08850660");
int resolveState_091f38d6(int) __asm__("FUN_091f38d6");
int copyState_0884f6cc(int target, int v) __asm__("FUN_0884f6cc");
int copyState_0884f74c(int target, int v) __asm__("FUN_0884f74c");
int copyState_0884f70c(int target, int v) __asm__("FUN_0884f70c");
int copyState_0884f78c(int target, int v) __asm__("FUN_0884f78c");
int copyState_0884f7cc(int target, int v) __asm__("FUN_0884f7cc");
void chain_0885072c(SLogged *self, const int &v) __asm__("FUN_0885072c");
int resolveState_08079ddc(int) __asm__("FUN_08079ddc");
int resolveState_091e45ce(int) __asm__("FUN_091e45ce");
int copyState_08853874(int target, unsigned char v) __asm__("FUN_08853874");
int resolveState_091e456a(int) __asm__("FUN_091e456a");
int copyState_0885360c(int target, int v) __asm__("FUN_0885360c");
int resolveState_091e4556(int) __asm__("FUN_091e4556");
struct SQuad {
    int a0;
    int a1;
    int a2;
    int a3;
};

extern const CHBTraceInfo traceChain_08850498 __asm__("d_09cfde7c");
extern const char sChain_08850498[] __asm__("s_0966c1b0");
int resolveState_091f3796(int) __asm__("FUN_091f3796");
int copyState_0884f48c(int target, int v) __asm__("FUN_0884f48c");
int copyState_0884f4cc(int target, int v) __asm__("FUN_0884f4cc");
void chain_08850498(SLogged *self, const int &v) __asm__("FUN_08850498");
extern const CHBTraceInfo traceChain_08850810 __asm__("d_09cfde40");
extern const char sChain_08850810[] __asm__("s_0966c218");
extern const char sChainFmt_08850810[] __asm__("s_0966c238");
int resolveState_091f38c2(int) __asm__("FUN_091f38c2");
int copyState_0884f5cc(int target, int v) __asm__("FUN_0884f5cc");
int copyState_0884f68c(int target, int v) __asm__("FUN_0884f68c");
int copyState_0884f60c(int target, int v) __asm__("FUN_0884f60c");
int copyState_0884f64c(int target, int v) __asm__("FUN_0884f64c");
void chain_08850810(SLogged *self, const SQuad &v) __asm__("FUN_08850810");
extern const CHBTraceInfo traceChain_08853d40 __asm__("d_09cfe068");
extern const char sChain_08853d40[] __asm__("s_0966d894");
int resolveState_091e45ce(int) __asm__("FUN_091e45ce");
int setStateBits_08853874(int target, unsigned char v) __asm__("FUN_08853874");
int commitState3(int target, int a, int b) __asm__("FUN_08c5c738");
void chain_08853d40(SLogged *self, const int &v) __asm__("FUN_08853d40");
extern const CHBTraceInfo traceChain_08850970 __asm__("d_09cfde28");
extern const char sChain_08850970[] __asm__("s_0966c298");
extern const char sChainFmt_08850970[] __asm__("s_0966c2b4");
int resolveState_091f38d6(int) __asm__("FUN_091f38d6");
int copyState_0884f6cc(int target, int v) __asm__("FUN_0884f6cc");
int copyState_0884f74c(int target, int v) __asm__("FUN_0884f74c");
int copyState_0884f70c(int target, int v) __asm__("FUN_0884f70c");
int copyState_0884f78c(int target, int v) __asm__("FUN_0884f78c");
int copyState_0884f7cc(int target, int v) __asm__("FUN_0884f7cc");
void chain_08850970(SLogged *self, const int &v) __asm__("FUN_08850970");
extern const CHBTraceInfo traceChain_08850a64 __asm__("d_09cfde1c");
extern const char sChain_08850a64[] __asm__("s_0966c2dc");
extern const char sChainFmt_08850a64[] __asm__("s_0966c2f8");
void chain_08850a64(SLogged *self, const SQuad &v) __asm__("FUN_08850a64");
extern const CHBTraceInfo traceChain_088541fc __asm__("d_09cfdffc");
extern const char sChain_088541fc[] __asm__("s_0966da10");
int resolveState_091e456a(int) __asm__("FUN_091e456a");
int setState_0885360c(int target, int v) __asm__("FUN_0885360c");
void chain_088541fc(SLogged *self, const int &v) __asm__("FUN_088541fc");
extern const CHBTraceInfo traceChain_08854288 __asm__("d_09cfdff0");
extern const char sChain_08854288[] __asm__("s_0966da2c");
int resolveState_091e4556(int) __asm__("FUN_091e4556");
int setStateBits_08853664(int target, unsigned char v) __asm__("FUN_08853664");
void chain_08854288(SLogged *self, const SQuad &v) __asm__("FUN_08854288");
extern const CHBTraceInfo traceChain_088544d8 __asm__("d_09cfdfcc");
extern const char sChain_088544d8[] __asm__("s_0966da84");
int setStateBits_088535b4(int target, unsigned char v) __asm__("FUN_088535b4");
void chain_088544d8(SLogged *self, const SQuad &v) __asm__("FUN_088544d8");
extern const CHBTraceInfo traceChain_08854858 __asm__("d_09cfdf84");
extern const char sChain_08854858[] __asm__("s_0966db20");
int resolveState_091e4542(int) __asm__("FUN_091e4542");
int setState_0885355c(int target, int v) __asm__("FUN_0885355c");
void chain_08854858(SLogged *self, const int &v) __asm__("FUN_08854858");
extern const CHBTraceInfo traceChain_08854f24 __asm__("d_09cfe0a4");
extern const char sChain_08854f24[] __asm__("s_0966dbc4");
extern int lastChainMode __asm__("d_09a3bb04");
extern char chainPhase __asm__("d_09a3bb08");
void nextChainSequence(SLogged *self) __asm__("FUN_08854d58");
void startChain(SLogged *self, int kind) __asm__("FUN_08854e30");
void armChainTimer(SLogged *self, int ms) __asm__("FUN_08857574");
void chain_08854f24(SLogged *self, const int &v) __asm__("FUN_08854f24");
void finishChain(SLogged *self) __asm__("FUN_088575c0");
void stepChain(SLogged *self) __asm__("FUN_08854fdc");
int resetState_08853a2c(int target, unsigned char v) __asm__("FUN_08853a2c");
int resetState_088538cc(int target, int v) __asm__("FUN_088538cc");
int resetState_0885381c(int target, int v) __asm__("FUN_0885381c");
int resetState_08853924(int target, int v) __asm__("FUN_08853924");
int resetState_0885397c(int target, int v) __asm__("FUN_0885397c");
int resetState_088539d4(int target, int v) __asm__("FUN_088539d4");
int resetState_08853a84(int target, int v) __asm__("FUN_08853a84");
int resetStates(SLogged *self) __asm__("FUN_08854d9c");
extern const CHBTraceInfo traceStartChain __asm__("d_09cfdf24");
extern const unsigned char sequenceCounter __asm__("d_09a3bb00");
void setChainFlag(SLogged *self, int bit) __asm__("FUN_08854cf0");
int testChainFlag(SLogged *self, int bit) __asm__("FUN_08854d1c");
int copyChainState(int target, int *v) __asm__("FUN_088537c4");
void clearChainFlags(SLogged *self) __asm__("FUN_08854cd0");
int chainLevel(SLogged *self, int kind) __asm__("FUN_08854d80");
int setChainSequence(int target, unsigned char v) __asm__("FUN_088539d4");


void chain_0884ff20(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_0884ff20);
    logState(self, 1, sChain_0884ff20, self->f[27]);
    if (self->f[9] == 1 && self->f[27] == 1) {
        int state = resolveState_091f3a02(self->f[15]);
        char *p = (char *)state;
        copyState_0884f9d4(state, v);
        copyState_0884f954(state, propValue(p + 0x1d0));
        copyState_0884f994(state, propValue(p + 0x1e4));
        commitState(state, 0);
    }
}

void chain_0884ffd8(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_0884ffd8);
    logState(self, 1, sChain_0884ffd8, self->f[27]);
    if (self->f[9] == 1 && self->f[27] == 1) {
        int state = resolveState_091f3a02(self->f[15]);
        char *p = (char *)state;
        copyState_0884f9d4(state, propValue(p + 0x1f8));
        copyState_0884f954(state, v);
        copyState_0884f994(state, propValue(p + 0x1e4));
        commitState(state, 0);
    }
}

void chain_08850090(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08850090);
    logState(self, 1, sChain_08850090, self->f[27]);
    if (self->f[9] == 1 && self->f[27] == 1) {
        int state = resolveState_091f3a02(self->f[15]);
        char *p = (char *)state;
        copyState_0884f9d4(state, propValue(p + 0x1f8));
        copyState_0884f954(state, propValue(p + 0x1d0));
        copyState_0884f994(state, v);
        commitState(state, 0);
    }
}

void chain_08850148(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08850148);
    logState(self, 1, sChain_08850148, self->f[27]);
    if (self->f[9] == 1 && self->f[25] == 1) {
        int state = resolveState_091f39da(self->f[15]);
        char *p = (char *)state;
        copyState_0884f914(state, propValue(p + 0x1ec));
        copyState_0884f8d4(state, propValue(p + 0x1d8));
        copyState_0884f84c(state, v);
        copyState_0884f890(state, propByte(p + 0x1c0));
        commitState(state, 0);
    }
}

void chain_0885021c(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_0885021c);
    logState(self, 1, sChain_0885021c, self->f[25]);
    if (self->f[9] == 1 && self->f[25] == 1) {
        int state = resolveState_091f39da(self->f[15]);
        char *p = (char *)state;
        copyState_0884f914(state, propValue(p + 0x1ec));
        copyState_0884f8d4(state, propValue(p + 0x1d8));
        copyState_0884f84c(state, propByte(p + 0x1a8));
        copyState_0884f890(state, v);
        commitState(state, 0);
    }
}

void chain_088502f0(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_088502f0);
    logState(self, 1, sChain_088502f0, self->f[25]);
    if (self->f[9] == 1 && self->f[25] == 1) {
        int state = resolveState_091f39da(self->f[15]);
        char *p = (char *)state;
        copyState_0884f914(state, propValue(p + 0x1ec));
        copyState_0884f8d4(state, v);
        copyState_0884f84c(state, propByte(p + 0x1a8));
        copyState_0884f890(state, propByte(p + 0x1c0));
        commitState(state, 0);
    }
}

void chain_088503c4(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_088503c4);
    logState(self, 1, sChain_088503c4, self->f[25]);
    if (self->f[9] == 1 && self->f[25] == 1) {
        int state = resolveState_091f39da(self->f[15]);
        char *p = (char *)state;
        copyState_0884f914(state, v);
        copyState_0884f8d4(state, propValue(p + 0x1d8));
        copyState_0884f84c(state, propByte(p + 0x1a8));
        copyState_0884f890(state, propByte(p + 0x1c0));
        commitState(state, 0);
    }
}

void chain_08850660(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08850660);
    logState(self, 1, sChain_08850660, self->f[22]);
    if (self->f[9] == 1 && self->f[22] == 1) {
        int state = resolveState_091f38c2(self->f[15]);
        char *p = (char *)state;
        copyState_0884f5cc(state, propValue(p + 0x1a8));
        copyState_0884f68c(state, v);
        copyState_0884f60c(state, propValue(p + 0x1bc));
        copyState_0884f64c(state, propValue(p + 0x1d0));
        commitState(state, 0);
    }
}

void chain_0885072c(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_0885072c);
    logState(self, 1, sChain_0885072c, self->f[23]);
    if (self->f[9] == 1 && self->f[23] == 1) {
        int state = resolveState_091f38d6(self->f[15]);
        char *p = (char *)state;
        copyState_0884f6cc(state, v);
        copyState_0884f74c(state, propValue(p + 0x1d0));
        copyState_0884f70c(state, propValue(p + 0x1bc));
        copyState_0884f78c(state, propValue(p + 0x1e4));
        copyState_0884f7cc(state, propValue(p + 0x248));
        commitState(state, 0);
    }
}

void chain_08850498(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08850498);
    logState(self, 1, sChain_08850498, self->f[17]);
    if (self->f[9] == 1 && self->f[17] == 1) {
        copyState_0884f48c(resolveState_091f3796(self->f[15]), v);
        int value = propValue((char *)resolveState_091f3796(self->f[15]) + 0x234);
        copyState_0884f4cc(resolveState_091f3796(self->f[15]), value);
        commitState(resolveState_091f3796(self->f[15]), 0);
    }
}

void chain_08850810(SLogged *self, const SQuad &v)
{
    CHBTrace trace(&traceChain_08850810);
    logState(self, 1, sChain_08850810, self->f[22]);
    if (self->f[9] == 1 && self->f[22] == 1) {
        trace.info(sChainFmt_08850810, v.a0, v.a1, v.a2, v.a3);
        int state = resolveState_091f38c2(self->f[15]);
        char *p = (char *)state;
        copyState_0884f5cc(state, v.a0);
        copyState_0884f68c(state, propValue(p + 0x1e4));
        copyState_0884f60c(state, v.a1);
        copyState_0884f64c(state, v.a2);
        commitState(state, 0);
    }
}

void chain_08853d40(SLogged *self, const int &v)
{
    unsigned char bits = 0;
    CHBTrace trace(&traceChain_08853d40);
    logState(self, 0, sChain_08853d40, self->f[15]);
    if (self->f[9] == 1 && self->f[15] == 1) {
        if (v != 0)
            bits = 1 << ((unsigned char)v - 1);
        setStateBits_08853874(resolveState_091e45ce(self->f[11]), bits);
        commitState3(resolveState_091e45ce(self->f[11]), 0, 2);
    }
}

void chain_08850970(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08850970);
    logState(self, 1, sChain_08850970, self->f[23]);
    if (self->f[9] == 1 && self->f[23] == 1) {
        trace.info(sChainFmt_08850970, v);
        int state = resolveState_091f38d6(self->f[15]);
        char *p = (char *)state;
        copyState_0884f6cc(state, propValue(p + 0x1a8));
        copyState_0884f74c(state, propValue(p + 0x1d0));
        copyState_0884f70c(state, propValue(p + 0x1bc));
        copyState_0884f78c(state, v);
        copyState_0884f7cc(state, propValue(p + 0x248));
        commitState(state, 0);
    }
}

void chain_08850a64(SLogged *self, const SQuad &v)
{
    CHBTrace trace(&traceChain_08850a64);
    logState(self, 1, sChain_08850a64, self->f[23]);
    if (self->f[9] == 1 && self->f[23] == 1) {
        trace.info(sChainFmt_08850a64, v.a0, v.a1);
        int state = resolveState_091f38d6(self->f[15]);
        char *p = (char *)state;
        copyState_0884f6cc(state, propValue(p + 0x1a8));
        copyState_0884f74c(state, v.a1);
        copyState_0884f70c(state, v.a0);
        copyState_0884f78c(state, propValue(p + 0x1e4));
        copyState_0884f7cc(state, propValue(p + 0x248));
        commitState(state, 0);
    }
}

void chain_088541fc(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_088541fc);
    logState(self, 0, sChain_088541fc, self->f[14]);
    if (self->f[9] == 1 && self->f[14] == 1) {
        setState_0885360c(resolveState_091e456a(self->f[11]), v ? 2 : 0);
        commitState3(resolveState_091e456a(self->f[11]), 0, 3);
    }
}

void chain_08854288(SLogged *self, const SQuad &v)
{
    CHBTrace trace(&traceChain_08854288);
    logState(self, 0, sChain_08854288, self->f[14]);
    if (self->f[9] == 1 && self->f[14] == 1) {
        unsigned char bits = propByte((char *)resolveState_091e4556(self->f[11]) + 0x298);
        if (v.a0 == 0)
            bits &= 0xfe;
        else
            bits |= 1;
        if (v.a1 == 0)
            bits &= 0xfd;
        else
            bits |= 2;
        if (v.a2 == 0)
            bits &= 0xfb;
        else
            bits |= 4;
        if (v.a3 == 0)
            bits &= 0xef;
        else
            bits |= 16;
        setStateBits_08853664(resolveState_091e456a(self->f[11]), bits);
        commitState3(resolveState_091e456a(self->f[11]), 0, 4);
    }
}

void chain_088544d8(SLogged *self, const SQuad &v)
{
    CHBTrace trace(&traceChain_088544d8);
    logState(self, 0, sChain_088544d8, self->f[14]);
    if (self->f[9] == 1 && self->f[14] == 1) {
        unsigned char bits = propByte((char *)resolveState_091e4556(self->f[11]) + 0x268);
        if (v.a0 == 0)
            bits &= 0xfc;
        else
            bits |= 3;
        if (v.a1 == 0)
            bits &= 0xf3;
        else
            bits |= 12;
        setStateBits_088535b4(resolveState_091e456a(self->f[11]), bits);
        commitState3(resolveState_091e456a(self->f[11]), 0, 2);
    }
}

void chain_08854858(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08854858);
    logState(self, 0, sChain_08854858, self->f[13]);
    if (self->f[9] == 1 && self->f[13] == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        }
        setState_0885355c(resolveState_091e4542(self->f[11]), value);
        commitState3(resolveState_091e4542(self->f[11]), 0, 7);
    }
}

void chain_08854f24(SLogged *self, const int &v)
{
    CHBTrace trace(&traceChain_08854f24);
    logState(self, 0, sChain_08854f24, self->f[15]);
    int mode = v;
    lastChainMode = mode;
    if (self->f[9] == 1 && self->f[15] == 1) {
        switch (mode) {
        case 3:
            nextChainSequence(self);
            startChain(self, 1);
            armChainTimer(self, 150);
            chainPhase = 2;
            break;
        case 1:
            nextChainSequence(self);
            startChain(self, 2);
            armChainTimer(self, 150);
            chainPhase = 2;
            break;
        }
    }
}

int resetStates(SLogged *self)
{
    if (!self->f[9] || !self->f[15])
        return 0;
    int state = resolveState_091e45ce(self->f[11]);
    resetState_08853a2c(state, 0xff);
    resetState_088538cc(state, 0);
    setStateBits_08853874(state, 0);
    resetState_0885381c(state, 0);
    resetState_08853924(state, 0);
    resetState_0885397c(state, 0);
    resetState_088539d4(state, 0);
    resetState_08853a84(state, 0);
    return 1;
}

void startChain(SLogged *self, int kind)
{
    CHBTrace trace(&traceStartChain);
    if (resetStates(self) == 1) {
        setChainFlag(self, 11);
        setChainFlag(self, 12);
        setChainFlag(self, 13);
        if (testChainFlag(self, 4) == 1) {
            copyChainState(resolveState_091e45ce(self->f[11]), &self->f[19]);
            clearChainFlags(self);
        }
        resetState_08853924(resolveState_091e45ce(self->f[11]), chainLevel(self, kind));
        setChainSequence(resolveState_091e45ce(self->f[11]), sequenceCounter);
        resetState_0885397c(resolveState_091e45ce(self->f[11]), kind);
        commitState3(resolveState_091e45ce(self->f[11]), 0, -1);
    }
}

void stepChain(SLogged *self)
{
    if (self->f[9] == 1 && self->f[15] == 1) {
        switch (lastChainMode) {
        case 0:
            if (!chainPhase) {
                nextChainSequence(self);
                finishChain(self);
                startChain(self, 0);
            } else {
                chainPhase--;
            }
            break;
        case 3:
            nextChainSequence(self);
            startChain(self, 1);
            break;
        case 1:
            nextChainSequence(self);
            startChain(self, 2);
            break;
        }
    }
}

extern const CHBTraceInfo traceLogState __asm__("d_09cfe0d4");
extern const char sLogState[] __asm__("s_0966f34c");
extern const char sLogKind0[] __asm__("s_0966f328");
extern const char sLogKind1[] __asm__("s_0966f32c");
extern const char sLogReady0[] __asm__("s_0966f334");
extern const char sLogReady1[] __asm__("s_0966f33c");
extern const char sLogValue0[] __asm__("s_0966f340");
extern const char sLogValue1[] __asm__("s_0966f348");

void logState(SLogged *self, int kind, const char *msg, int v)
{
    CHBTrace trace(&traceLogState);
    trace.info(sLogState, !kind ? sLogKind0 : sLogKind1, msg, !self->f[9] ? sLogReady0 : sLogReady1,
               !v ? sLogValue0 : sLogValue1);
}

extern const CHBTraceInfo traceSeatPosition __asm__("d_09cfdef4");
extern unsigned seatPosMode __asm__("d_09a3bafc");
extern int seatPosTime __asm__("d_09a3baf8");
int resolveSeatPos(int handle) __asm__("FUN_091f3a16");
int setSeatPosA(int target, unsigned char v) __asm__("FUN_0884fa14");
int setSeatPosB(int target, unsigned char v) __asm__("FUN_0884fa54");
int setSeatPos1(int target, int v) __asm__("FUN_0884fa94");
int setSeatPos2(int target, int v) __asm__("FUN_0884fad4");
int setSeatPos3(int target, int v) __asm__("FUN_0884fb14");
int seatPosTicks() __asm__("FUN_080807ac");
void stepSeatPosition(SLogged *self) __asm__("FUN_0884fd5c");

void stepSeatPosition(SLogged *self)
{
    CHBTrace trace(&traceSeatPosition);
    if (self->f[9] == 1 && self->f[28] == 1) {
        int obj = resolveSeatPos(self->f[15]);
        setSeatPosA(obj, propByte((char *)obj + 0x1a8));
        setSeatPosB(obj, propByte((char *)obj + 0x1c0));
        switch (seatPosMode) {
        case 1:
            setSeatPos1(obj, propValue((char *)obj + 0x1d8));
            setSeatPos2(obj, propValue((char *)obj + 0x1ec));
            setSeatPos3(obj, 1);
            commitState(obj, 0);
            seatPosTime = seatPosTicks();
            break;
        case 2:
            setSeatPos1(obj, propValue((char *)obj + 0x1d8));
            setSeatPos2(obj, 1);
            setSeatPos3(obj, propValue((char *)obj + 0x1ec));
            commitState(obj, 0);
            seatPosTime = seatPosTicks();
            break;
        case 3:
            setSeatPos1(obj, 1);
            setSeatPos2(obj, propValue((char *)obj + 0x1ec));
            setSeatPos3(obj, propValue((char *)obj + 0x200));
            commitState(obj, 0);
            seatPosTime = seatPosTicks();
            break;
        case 0:
            if (!chainPhase) {
                finishChain(self);
                setSeatPos1(obj, 0);
                setSeatPos2(obj, 0);
                setSeatPos3(obj, 0);
                commitState(obj, 0);
            } else {
                chainPhase--;
            }
            break;
        }
    }
}

extern const CHBTraceInfo traceSeatStart __asm__("d_09cfdee8");
void startSeatPosition(SLogged *self, const unsigned &mode) __asm__("FUN_0884fb54");

void startSeatPosition(SLogged *self, const unsigned &mode)
{
    CHBTrace trace(&traceSeatStart);
    if (self->f[9] == 1 && self->f[28] == 1) {
        int obj = resolveSeatPos(self->f[15]);
        setSeatPosA(obj, propByte((char *)obj + 0x1a8));
        setSeatPosB(obj, propByte((char *)obj + 0x1c0));
        seatPosMode = mode;
        switch (mode) {
        case 1:
            setSeatPos1(obj, propValue((char *)obj + 0x1d8));
            setSeatPos2(obj, propValue((char *)obj + 0x1ec));
            setSeatPos3(obj, 1);
            armChainTimer(self, 100);
            chainPhase = 0;
            seatPosTime = seatPosTicks();
            commitState(obj, 0);
            seatPosTime = seatPosTicks();
            break;
        case 2:
            setSeatPos1(obj, propValue((char *)obj + 0x1d8));
            setSeatPos2(obj, 1);
            setSeatPos3(obj, propValue((char *)obj + 0x1ec));
            commitState(obj, 0);
            armChainTimer(self, 100);
            chainPhase = 0;
            seatPosTime = seatPosTicks();
            break;
        case 3:
            setSeatPos1(obj, 1);
            setSeatPos2(obj, propValue((char *)obj + 0x1ec));
            setSeatPos3(obj, propValue((char *)obj + 0x200));
            commitState(obj, 0);
            armChainTimer(self, 100);
            chainPhase = 0;
            seatPosTime = seatPosTicks();
            break;
        case 0:
            if ((unsigned)(seatPosTicks() - seatPosTime) <= 49) {
                finishChain(self);
                armChainTimer(self, 50);
            } else {
                finishChain(self);
                setSeatPos1(obj, 0);
                setSeatPos2(obj, 0);
                setSeatPos3(obj, 0);
                commitState(obj, 0);
            }
            break;
        }
    }
}
