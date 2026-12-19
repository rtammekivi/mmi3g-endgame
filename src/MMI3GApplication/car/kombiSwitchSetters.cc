/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SKombiSwitch {
    int f[16];
};

void traceKombiSwitch(SKombiSwitch *self, int state, const char *where, int value) __asm__("FUN_08865b34");
int resolveKombi(int handle) __asm__("FUN_091e4592");
int resolveKombi2(int handle) __asm__("FUN_091e465a");
int commitKombi(int target, int a, int b) __asm__("FUN_08c5c738");
extern const CHBTraceInfo traceKombiSwitch1 __asm__("d_09cfe66c");
extern const char sKombiSwitch1[] __asm__("s_09673bc4");
extern const char sKombiSwitchFmt1[] __asm__("s_09673be0");
const char *kombiSwitchName1(int v) __asm__("FUN_08865220");
int setKombiSwitch1(int target, int v) __asm__("FUN_08860d08");
void applyKombiSwitch1(SKombiSwitch *self, const int &v) __asm__("FUN_088626c4");
extern const CHBTraceInfo traceKombiSwitch2 __asm__("d_09cfe654");
extern const char sKombiSwitch2[] __asm__("s_09673c30");
extern const char sKombiSwitchFmt2[] __asm__("s_09673c44");
const char *kombiSwitchName2(int v) __asm__("FUN_08865094");
int setKombiSwitch2(int target, int v) __asm__("FUN_08861a70");
void applyKombiSwitch2(SKombiSwitch *self, const int &v) __asm__("FUN_08862908");
extern const CHBTraceInfo traceKombiSwitch3 __asm__("d_09cfe648");
extern const char sKombiSwitch3[] __asm__("s_09673c64");
extern const char sKombiSwitchFmt3[] __asm__("s_09673c78");
const char *kombiSwitchName3(int v) __asm__("FUN_088650d8");
int setKombiSwitch3(int target, int v) __asm__("FUN_08861ac8");
void applyKombiSwitch3(SKombiSwitch *self, const int &v) __asm__("FUN_088629c0");
extern const CHBTraceInfo traceKombiSwitch4 __asm__("d_09cfe600");
extern const char sKombiSwitch4[] __asm__("s_09673db4");
extern const char sKombiSwitchFmt4[] __asm__("s_09673dc8");
const char *kombiSwitchName4(int v) __asm__("FUN_0886511c");
int setKombiSwitch4(int target, int v) __asm__("FUN_08861b20");
void applyKombiSwitch4(SKombiSwitch *self, const int &v) __asm__("FUN_08862e24");
extern const CHBTraceInfo traceKombiSwitch5 __asm__("d_09cfe63c");
extern const char sKombiSwitch5[] __asm__("s_09673c94");
extern const char sKombiSwitchFmt5[] __asm__("s_09673cac");
const char *kombiSwitchName5(int v) __asm__("FUN_0886503c");
int setKombiSwitch5(int target, int v) __asm__("FUN_08861968");
void applyKombiSwitch5(SKombiSwitch *self, const int &v) __asm__("FUN_08862a78");
extern const CHBTraceInfo traceKombiSwitch6 __asm__("d_09cfe630");
extern const char sKombiSwitch6[] __asm__("s_09673cd0");
extern const char sKombiSwitchFmt6[] __asm__("s_09673ce4");
const char *kombiSwitchName6(int v) __asm__("FUN_08864ee0");
int setKombiSwitch6(int target, int v) __asm__("FUN_088619c0");
void applyKombiSwitch6(SKombiSwitch *self, const int &v) __asm__("FUN_08862b30");
extern const CHBTraceInfo traceKombiSwitch7 __asm__("d_09cfe624");
extern const char sKombiSwitch7[] __asm__("s_09673d04");
extern const char sKombiSwitchFmt7[] __asm__("s_09673d20");
const char *kombiSwitchName7(int v) __asm__("FUN_08865068");
int setKombiSwitch7(int target, int v) __asm__("FUN_08861a18");
void applyKombiSwitch7(SKombiSwitch *self, const int &v) __asm__("FUN_08862be8");
extern const CHBTraceInfo traceKombiSwitch8 __asm__("d_09cfe60c");
extern const char sKombiSwitch8[] __asm__("s_09673d80");
extern const char sKombiSwitchFmt8[] __asm__("s_09673d94");
const char *kombiSwitchName8(int v) __asm__("FUN_08865160");
int setKombiSwitch8(int target, int v) __asm__("FUN_08861b78");
void applyKombiSwitch8(SKombiSwitch *self, const int &v) __asm__("FUN_08862d6c");
int isKombiReady(SKombiSwitch *self) __asm__("FUN_0885ea2c");
int resolveKombi3(int handle) __asm__("FUN_091f393a");
int commitKombi2(int target, int a) __asm__("FUN_08c5ae20");
extern const CHBTraceInfo traceKombiSwitch9 __asm__("d_09cfe4f4");
extern const char sKombiSwitch9[] __asm__("s_09672b88");
extern const char sKombiSwitchFmt9[] __asm__("s_09672b9c");
const char *kombiSwitchName9(int v) __asm__("FUN_08864ee0");
int setKombiSwitch9(int target, int v) __asm__("FUN_0885dfa4");
void applyKombiSwitch9(SKombiSwitch *self, const int &v) __asm__("FUN_0885eed8");
extern const CHBTraceInfo traceKombiSwitch10 __asm__("d_09cfe4e8");
extern const char sKombiSwitch10[] __asm__("s_09672bbc");
extern const char sKombiSwitchFmt10[] __asm__("s_09672bd8");
const char *kombiSwitchName10(int v) __asm__("FUN_08865068");
int setKombiSwitch10(int target, int v) __asm__("FUN_0885e0b4");
void applyKombiSwitch10(SKombiSwitch *self, const int &v) __asm__("FUN_0885ef90");
extern const CHBTraceInfo traceKombiSwitch11 __asm__("d_09cfe4d0");
extern const char sKombiSwitch11[] __asm__("s_09672c70");
extern const char sKombiSwitchFmt11[] __asm__("s_09672c84");
const char *kombiSwitchName11(int v) __asm__("FUN_08865160");
int setKombiSwitch11(int target, int v) __asm__("FUN_0885e02c");
void applyKombiSwitch11(SKombiSwitch *self, const int &v) __asm__("FUN_0885f0d0");
extern const CHBTraceInfo traceKombiSwitch12 __asm__("d_09cfe518");
extern const char sKombiSwitch12[] __asm__("s_09672ab0");
extern const char sKombiSwitchFmt12[] __asm__("s_09672ac4");
const char *kombiSwitchName12(int v) __asm__("FUN_08865094");
int setKombiSwitch12(int target, int v) __asm__("FUN_0885dfe8");
void applyKombiSwitch12(SKombiSwitch *self, const int &v) __asm__("FUN_0885ec18");
extern const CHBTraceInfo traceKombiSwitch13 __asm__("d_09cfe4c4");
extern const char sKombiSwitch13[] __asm__("s_09672ca4");
extern const char sKombiSwitchFmt13[] __asm__("s_09672cb8");
const char *kombiSwitchName13(int v) __asm__("FUN_0886511c");
int setKombiSwitch13(int target, int v) __asm__("FUN_0885e070");
void applyKombiSwitch13(SKombiSwitch *self, const int &v) __asm__("FUN_0885f188");
struct SKombi3 {
    int a0;
    int a1;
    unsigned char b8;
};

struct SKombi4 {
    int a0;
    int a1;
    int a2;
    int a3;
};

extern const CHBTraceInfo traceKombiSwitch14 __asm__("d_09cfe53c");
extern const char sKombiSwitch14[] __asm__("s_096729cc");
extern const char sKombiSwitchWhere14[] __asm__("s_096729e8");
void dumpKombi3(const char *where, const SKombi3 &d) __asm__("FUN_08865858");
int resolveKombi4(int handle) __asm__("FUN_091f3926");
int setKombi3Byte(int target, unsigned char v) __asm__("FUN_0885df20");
int setKombi3(int target, int v) __asm__("FUN_0885dee0");
void applyKombi3(SKombiSwitch *self, const SKombi3 &v) __asm__("FUN_0885e900");
extern const CHBTraceInfo traceKombiSwitch15 __asm__("d_09cfe560");
extern const char sKombiSwitch15[] __asm__("s_0967292c");
extern const char sKombiSwitchFmt15[] __asm__("s_09672940");
const char *kombiSwitchName15(int v) __asm__("FUN_08864f0c");
int resolveKombi5(int handle) __asm__("FUN_091f3976");
int setKombiSwitch15(int target, int v) __asm__("FUN_0885e33c");
void applyKombiSwitch15(SKombiSwitch *self, const int &v) __asm__("FUN_0885e5b8");
extern const CHBTraceInfo traceKombiSwitch16 __asm__("d_09cfe6c0");
extern const char sKombiSwitch16[] __asm__("s_096739bc");
extern const char sKombiSwitchWhere16[] __asm__("s_096739d0");
void dumpKombi4(const char *where, const SKombi4 &d) __asm__("FUN_088653a0");
int resolveKombi6(int handle) __asm__("FUN_091e4632");
int setKombi4(int target, int v) __asm__("FUN_088618b8");
int commitKombi3(int target, int a) __asm__("FUN_08c65774");
void applyKombi4(SKombiSwitch *self, const SKombi4 &v) __asm__("FUN_08861c28");
struct SKombiBytes {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
};

struct SKombiOwner {
    void (**vt)(SKombiOwner *, int);
};

extern int kombiBytesSent __asm__("d_09a3bb20");
extern const CHBTraceInfo traceKombiSwitch17 __asm__("d_09cfe578");
extern const char sKombiSwitch17[] __asm__("s_096728d4");
extern const char sKombiSwitchWhere17[] __asm__("s_096728e8");
int resolveKombi7(int handle) __asm__("FUN_091f394e");
void dumpKombiBytes(const char *where, const SKombiBytes &d) __asm__("FUN_08865438");
int setKombiByte0(int target, unsigned char v) __asm__("FUN_0885e13c");
int setKombiByte1(int target, unsigned char v) __asm__("FUN_0885e17c");
int setKombiByte2(int target, unsigned char v) __asm__("FUN_0885e1bc");
void applyKombiBytes(SKombiSwitch *self, const SKombiBytes &v) __asm__("FUN_0885e3fc");
extern const CHBTraceInfo traceKombiSwitch18 __asm__("d_09cfe69c");
extern const char sKombiSwitch18[] __asm__("s_096739ec");
extern const char sKombiSwitchFmt18[] __asm__("s_09673a00");
int resolveKombi8(int handle) __asm__("FUN_091e45f6");
int setKombiSwitch18(int target, int v) __asm__("FUN_08861128");
void applyKombiSwitch18(SKombiSwitch *self, const int &v) __asm__("FUN_08861d4c");
extern const CHBTraceInfo traceKombiSwitch19 __asm__("d_09cfe618");
extern const char sKombiSwitch19[] __asm__("s_09673d44");
extern const char sKombiSwitchFmt19[] __asm__("s_09673d5c");
const char *kombiSwitchName19(int v) __asm__("FUN_0886518c");
int setKombiSwitch19(int target, int v) __asm__("FUN_08861bd0");
void applyKombiSwitch19(SKombiSwitch *self, const int &v) __asm__("FUN_08862ca0");
struct SClockTime {
    unsigned char hours;
    unsigned char minutes;
    unsigned char seconds;
    char format;
    int source;
};

extern const CHBTraceInfo traceKombiSwitch20 __asm__("d_09cfe56c");
extern const char sKombiSwitch20[] __asm__("s_09672900");
extern const char sKombiSwitchWhere20[] __asm__("s_09672914");
int resolveKombi9(int handle) __asm__("FUN_091f3962");
void dumpClockTime(const char *where, const SClockTime &d) __asm__("FUN_088654a8");
int setClockHours(int target, unsigned char v) __asm__("FUN_0885e1fc");
int setClockMinutes(int target, unsigned char v) __asm__("FUN_0885e23c");
int setClockSeconds(int target, unsigned char v) __asm__("FUN_0885e27c");
int setClockFormat(int target, char v) __asm__("FUN_0885e2bc");
int setClockSource(int target, int v) __asm__("FUN_0885e2fc");
void applyClockTime(SKombiSwitch *self, const SClockTime &v) __asm__("FUN_0885e4cc");
extern const CHBTraceInfo traceKombiSwitch21 __asm__("d_09cfe524");
extern const char sKombiSwitch21[] __asm__("s_09672a84");
extern const char sKombiSwitchFmt21[] __asm__("s_09672a94");
const char *kombiSwitchName21(int v) __asm__("FUN_08864f5c");
int setKombiSwitch21(int target, int v) __asm__("FUN_0885e0f8");
void applyKombiSwitch21(SKombiSwitch *self, const int &v) __asm__("FUN_0885eb14");
extern const CHBTraceInfo traceKombiSwitch22 __asm__("d_09cfe660");
extern const char sKombiSwitch22[] __asm__("s_09673c04");
extern const char sKombiSwitchFmt22[] __asm__("s_09673c14");
int setKombiSwitch22(int target, int v) __asm__("FUN_08861910");
void applyKombiSwitch22(SKombiSwitch *self, const int &v) __asm__("FUN_0886277c");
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

extern const CHBTraceInfo traceKombiSwitch23 __asm__("d_09cfe684");
extern const char sKombiSwitch23[] __asm__("s_09673a20");
extern const char sKombiSwitchWhere23[] __asm__("s_09673a38");
int resolveKombi10(int handle) __asm__("FUN_091e45a6");
void dumpKombi8(const char *where, const SKombi8 &d) __asm__("FUN_08865780");
int setKombi8Low(int target, int v) __asm__("FUN_08860d60");
int setKombi8High(int target, int v) __asm__("FUN_08860db8");
void applyKombi8(SKombiSwitch *self, const SKombi8 &v) __asm__("FUN_08861e18");
extern int kombiBytesSent2 __asm__("d_09a3bb2c");
extern const CHBTraceInfo traceKombiSwitch24 __asm__("d_09cfe6b4");
extern const char sKombiSwitch24[] __asm__("s_09673b1c");
extern const char sKombiSwitchWhere24[] __asm__("s_09673b30");
int isKombiReady2(SKombiSwitch *self) __asm__("FUN_0886217c");
void setKombiFlag(SKombiSwitch *self, int n) __asm__("FUN_08861ce4");
int testKombiFlag(SKombiSwitch *self, int n) __asm__("FUN_08861d10");
int setKombiBlock(int target, const int *v) __asm__("FUN_08860e10");
int setKombiBytes0(int target, unsigned char v) __asm__("FUN_08860e68");
int setKombiBytes1(int target, unsigned char v) __asm__("FUN_08860ec0");
int setKombiBytes2(int target, unsigned char v) __asm__("FUN_08860f18");
void applyKombiBytes2(SKombiSwitch *self, const SKombiBytes &v) __asm__("FUN_08862490");
extern const CHBTraceInfo traceKombiSwitch25 __asm__("d_09cfe678");
extern const char sKombiSwitch25[] __asm__("s_09673b48");
extern const char sKombiSwitchWarn25[] __asm__("s_09673b64");
extern const char sKombiSwitchWhere25[] __asm__("s_09673ba0");
int isKombiReady3(SKombiSwitch *self) __asm__("FUN_08861f30");
int setKombiBlock2(int target, const int *v) __asm__("FUN_08860aa0");
void clearKombiFlags(SKombiSwitch *self) __asm__("FUN_08861f10");
int setKombi3Bits(int target, int v) __asm__("FUN_08860c58");
int setKombi3Byte2(int target, unsigned char v) __asm__("FUN_08860cb0");
void applyKombi3b(SKombiSwitch *self, const SKombi3 &v) __asm__("FUN_088625a8");
int clearKombi16(int target, int v) __asm__("FUN_08860af8");
struct SClockTime2 {
    unsigned char hours;
    unsigned char minutes;
    unsigned char seconds;
    unsigned char format;
    int source;
};

extern const CHBTraceInfo traceKombiSwitch26 __asm__("d_09cfe6a8");
extern const char sKombiSwitch26[] __asm__("s_09673ac0");
extern const char sKombiSwitchWarn26[] __asm__("s_09673ad4");
extern const char sKombiSwitchWhere26[] __asm__("s_09673b04");
void dumpClockTime2(const char *where, const SClockTime2 &d) __asm__("FUN_088654a8");
int setClock2Hours(int target, unsigned char v) __asm__("FUN_08860f70");
int setClock2Minutes(int target, unsigned char v) __asm__("FUN_08860fc8");
int setClock2Seconds(int target, unsigned char v) __asm__("FUN_08861020");
int setClock2Format(int target, unsigned char v) __asm__("FUN_08861078");
int setClock2Source(int target, bool v) __asm__("FUN_088610d0");
void applyClockTime2(SKombiSwitch *self, const SClockTime2 &v) __asm__("FUN_08862324");
extern const CHBTraceInfo traceKombiSwitch27 __asm__("d_09cfe500");
extern const char sKombiSwitch27[] __asm__("s_09672b4c");
extern const char sKombiSwitchFmt27[] __asm__("s_09672b64");
int resolveKombiState(int handle) __asm__("FUN_091f3642");
int propValue(const void *element) __asm__("FUN_0809e6ec");
int propChar(const void *element) __asm__("FUN_0809d178");
int propByte(const void *element) __asm__("FUN_0809d03c");
int copyState1a8(int target, int v) __asm__("FUN_0884236c");
int copyState22c(int target, int v) __asm__("FUN_088424f0");
int copyState200(int target, signed char v) __asm__("FUN_08842470");
int copyState1ec(int target, int v) __asm__("FUN_08842430");
int copyState1d4(int target, int v) __asm__("FUN_088423ec");
int copyState1bc(int target, unsigned char v) __asm__("FUN_088423ac");
int setStateFlag(int target, int v) __asm__("FUN_088424b0");
int setKombiSwitch27(int target, int v) __asm__("FUN_0885df60");
void applyKombiSwitch27(SKombiSwitch *self, const int &v) __asm__("FUN_0885ed58");
struct SKombi16 {
    int a[16];
};

extern const CHBTraceInfo traceKombiSwitch28 __asm__("d_09cfe554");
extern const char sKombiSwitch28[] __asm__("s_09672960");
extern const char sKombiSwitchWhere28[] __asm__("s_09672978");
int resolveKombi11(int handle) __asm__("FUN_091f38fe");
void dumpKombi16(const char *where, const SKombi16 &d) __asm__("FUN_08865620");
int setKombi16a0(int target, int v) __asm__("FUN_0885d7fc");
int setKombi16a1(int target, int v) __asm__("FUN_0885d83c");
int setKombi16a2(int target, int v) __asm__("FUN_0885d87c");
int setKombi16a3(int target, int v) __asm__("FUN_0885d8bc");
int setKombi16a4(int target, int v) __asm__("FUN_0885d8fc");
int setKombi16a5(int target, int v) __asm__("FUN_0885d93c");
int setKombi16a6(int target, int v) __asm__("FUN_0885d97c");
int setKombi16a7(int target, int v) __asm__("FUN_0885d9bc");
int setKombi16Lo(int target, int v) __asm__("FUN_0885d9fc");
int setKombi16Hi(int target, int v) __asm__("FUN_0885da3c");
int setKombi16Flag(int target, int v) __asm__("FUN_0885da7c");
void applyKombi16(SKombiSwitch *self, const SKombi16 &v) __asm__("FUN_0885e67c");
extern const CHBTraceInfo traceKombiSwitch29 __asm__("d_09cfe690");
extern const char sKombiSwitch29[] __asm__("s_09673a58");
extern const char sKombiSwitchWarn29[] __asm__("s_09673a70");
extern const char sKombiSwitchWhere29[] __asm__("s_09673aa4");
int setKombi16Bits1(int target, int v) __asm__("FUN_08860b50");
int setKombi16Bits2(int target, int v) __asm__("FUN_08860ba8");
int setKombi16Bits3(int target, int v) __asm__("FUN_08860c00");
void applyKombi16b(SKombiSwitch *self, const SKombi16 &v) __asm__("FUN_08861fc4");

void applyKombiSwitch1(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch1);
    traceKombiSwitch(self, 0, sKombiSwitch1, self->f[7]);
    if (self->f[5] == 1 && self->f[7] == 1) {
        if (v == 0)
            setKombiSwitch1(resolveKombi(self->f[6]), 0);
        else
            setKombiSwitch1(resolveKombi(self->f[6]), 1);
        trace.info(sKombiSwitchFmt1, kombiSwitchName1(v));
        commitKombi(resolveKombi(self->f[6]), 0, 7);
    }
}

void applyKombiSwitch2(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch2);
    traceKombiSwitch(self, 0, sKombiSwitch2, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        }
        trace.info(sKombiSwitchFmt2, kombiSwitchName2(v));
        setKombiSwitch2(resolveKombi2(self->f[6]), value);
        commitKombi(resolveKombi2(self->f[6]), 0, 6);
    }
}

void applyKombiSwitch3(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch3);
    traceKombiSwitch(self, 0, sKombiSwitch3, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        }
        trace.info(sKombiSwitchFmt3, kombiSwitchName3(v));
        setKombiSwitch3(resolveKombi2(self->f[6]), value);
        commitKombi(resolveKombi2(self->f[6]), 0, 7);
    }
}

void applyKombiSwitch4(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch4);
    traceKombiSwitch(self, 0, sKombiSwitch4, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        }
        trace.info(sKombiSwitchFmt4, kombiSwitchName4(v));
        setKombiSwitch4(resolveKombi2(self->f[6]), value);
        commitKombi(resolveKombi2(self->f[6]), 0, 8);
    }
}

void applyKombiSwitch5(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch5);
    traceKombiSwitch(self, 0, sKombiSwitch5, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        if (v == 1)
            setKombiSwitch5(resolveKombi2(self->f[6]), 1);
        else
            setKombiSwitch5(resolveKombi2(self->f[6]), 0);
        trace.info(sKombiSwitchFmt5, kombiSwitchName5(v));
        commitKombi(resolveKombi2(self->f[6]), 0, 3);
    }
}

void applyKombiSwitch6(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch6);
    traceKombiSwitch(self, 0, sKombiSwitch6, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        if (v == 1)
            setKombiSwitch6(resolveKombi2(self->f[6]), 1);
        else
            setKombiSwitch6(resolveKombi2(self->f[6]), 0);
        trace.info(sKombiSwitchFmt6, kombiSwitchName6(v));
        commitKombi(resolveKombi2(self->f[6]), 0, 4);
    }
}

void applyKombiSwitch7(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch7);
    traceKombiSwitch(self, 0, sKombiSwitch7, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        if (v == 1)
            setKombiSwitch7(resolveKombi2(self->f[6]), 1);
        else
            setKombiSwitch7(resolveKombi2(self->f[6]), 0);
        trace.info(sKombiSwitchFmt7, kombiSwitchName7(v));
        commitKombi(resolveKombi2(self->f[6]), 0, 5);
    }
}

void applyKombiSwitch8(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch8);
    traceKombiSwitch(self, 0, sKombiSwitch8, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        if (v == 1)
            setKombiSwitch8(resolveKombi2(self->f[6]), 1);
        else
            setKombiSwitch8(resolveKombi2(self->f[6]), 0);
        trace.info(sKombiSwitchFmt8, kombiSwitchName8(v));
        commitKombi(resolveKombi2(self->f[6]), 0, 9);
    }
}

void applyKombiSwitch9(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch9);
    traceKombiSwitch(self, 1, sKombiSwitch9, self->f[9]);
    if (isKombiReady(self) == 1) {
        if (v == 1)
            setKombiSwitch9(resolveKombi3(self->f[6]), 1);
        else
            setKombiSwitch9(resolveKombi3(self->f[6]), 0);
        trace.info(sKombiSwitchFmt9, kombiSwitchName9(v));
        commitKombi2(resolveKombi3(self->f[6]), 0);
    }
}

void applyKombiSwitch10(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch10);
    traceKombiSwitch(self, 1, sKombiSwitch10, self->f[9]);
    if (isKombiReady(self) == 1) {
        if (v == 1)
            setKombiSwitch10(resolveKombi3(self->f[6]), 1);
        else
            setKombiSwitch10(resolveKombi3(self->f[6]), 0);
        trace.info(sKombiSwitchFmt10, kombiSwitchName10(v));
        commitKombi2(resolveKombi3(self->f[6]), 0);
    }
}

void applyKombiSwitch11(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch11);
    traceKombiSwitch(self, 1, sKombiSwitch11, self->f[9]);
    if (isKombiReady(self) == 1) {
        if (v == 1)
            setKombiSwitch11(resolveKombi3(self->f[6]), 1);
        else
            setKombiSwitch11(resolveKombi3(self->f[6]), 0);
        trace.info(sKombiSwitchFmt11, kombiSwitchName11(v));
        commitKombi2(resolveKombi3(self->f[6]), 0);
    }
}

void applyKombiSwitch12(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch12);
    traceKombiSwitch(self, 1, sKombiSwitch12, self->f[9]);
    if (isKombiReady(self) == 1) {
        if (v == 1)
            setKombiSwitch12(resolveKombi3(self->f[6]), 1);
        else
            setKombiSwitch12(resolveKombi3(self->f[6]), 0);
        trace.info(sKombiSwitchFmt12, kombiSwitchName12(v));
        commitKombi2(resolveKombi3(self->f[6]), 0);
    }
}

void applyKombiSwitch13(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch13);
    traceKombiSwitch(self, 1, sKombiSwitch13, self->f[9]);
    if (isKombiReady(self) == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 1;
            break;
        }
        trace.info(sKombiSwitchFmt13, kombiSwitchName13(v));
        setKombiSwitch13(resolveKombi3(self->f[6]), value);
        commitKombi2(resolveKombi3(self->f[6]), 0);
    }
}

void applyKombi3(SKombiSwitch *self, const SKombi3 &v)
{
    CHBTrace trace(&traceKombiSwitch14);
    traceKombiSwitch(self, 1, sKombiSwitch14, self->f[8]);
    if (self->f[5] == 1 && self->f[8] == 1) {
        dumpKombi3(sKombiSwitchWhere14, v);
        setKombi3Byte(resolveKombi4(self->f[6]), v.b8);
        setKombi3(resolveKombi4(self->f[6]), v.a0);
        commitKombi2(resolveKombi4(self->f[6]), 0);
    }
}

void applyKombiSwitch15(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch15);
    traceKombiSwitch(self, 1, sKombiSwitch15, self->f[12]);
    if (self->f[5] == 1 && self->f[12] == 1) {
        int value = 0;
        switch (v) {
        case 0:
            value = 0;
            break;
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        case 3:
            value = 3;
            break;
        }
        trace.info(sKombiSwitchFmt15, kombiSwitchName15(v));
        setKombiSwitch15(resolveKombi5(self->f[6]), value);
        commitKombi2(resolveKombi5(self->f[6]), 0);
    }
}

void applyKombi4(SKombiSwitch *self, const SKombi4 &v)
{
    CHBTrace trace(&traceKombiSwitch16);
    traceKombiSwitch(self, 0, sKombiSwitch16, self->f[9]);
    if (self->f[5] == 1 && self->f[9] == 1) {
        int bits = 0;
        if (v.a0 == 1)
            bits = 1;
        if (v.a1 == 1)
            bits |= 2;
        if (v.a2 == 1)
            bits |= 4;
        if (v.a3 == 1)
            bits |= 8;
        dumpKombi4(sKombiSwitchWhere16, v);
        setKombi4(resolveKombi6(self->f[6]), bits);
        commitKombi3(resolveKombi6(self->f[6]), 2);
    }
}

void applyKombiBytes(SKombiSwitch *self, const SKombiBytes &v)
{
    CHBTrace trace(&traceKombiSwitch17);
    traceKombiSwitch(self, 1, sKombiSwitch17, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        int target = resolveKombi7(self->f[6]);
        kombiBytesSent = 1;
        dumpKombiBytes(sKombiSwitchWhere17, v);
        SKombiOwner *owner = (SKombiOwner *)self->f[4];
        owner->vt[26](owner, 1);
        setKombiByte0(target, v.b0);
        setKombiByte1(target, v.b1);
        setKombiByte2(target, v.b2);
        commitKombi2(target, 0);
    }
}

void applyKombiSwitch18(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch18);
    traceKombiSwitch(self, 0, sKombiSwitch18, self->f[8]);
    if (self->f[5] == 1 && self->f[8] == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        case 3:
            value = 4;
            break;
        }
        trace.info(sKombiSwitchFmt18, kombiSwitchName15(v));
        setKombiSwitch18(resolveKombi8(self->f[6]), value);
        commitKombi(resolveKombi8(self->f[6]), 0, 9);
    }
}

void applyKombiSwitch19(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch19);
    traceKombiSwitch(self, 0, sKombiSwitch19, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        int value = 2;
        switch (v) {
        case 0:
            value = 0;
            break;
        case 1:
            value = 1;
            break;
        case 3:
            value = 3;
            break;
        }
        trace.info(sKombiSwitchFmt19, kombiSwitchName19(v));
        setKombiSwitch19(resolveKombi2(self->f[6]), value);
        commitKombi(resolveKombi2(self->f[6]), 0, 10);
    }
}

void applyClockTime(SKombiSwitch *self, const SClockTime &v)
{
    CHBTrace trace(&traceKombiSwitch20);
    traceKombiSwitch(self, 1, sKombiSwitch20, self->f[11]);
    if (self->f[5] == 1 && self->f[11] == 1) {
        int target = resolveKombi9(self->f[6]);
        SKombiOwner *owner = (SKombiOwner *)self->f[4];
        owner->vt[26](owner, 1);
        kombiBytesSent = 1;
        dumpClockTime(sKombiSwitchWhere20, v);
        setClockHours(target, v.hours);
        setClockMinutes(target, v.minutes);
        setClockSeconds(target, v.seconds);
        setClockFormat(target, v.format);
        setClockSource(target, v.source);
        commitKombi2(target, 0);
    }
}

void applyKombiSwitch21(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch21);
    traceKombiSwitch(self, 1, sKombiSwitch21, self->f[9]);
    if (isKombiReady(self) == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        case 3:
            value = 3;
            break;
        case 4:
            value = 4;
            break;
        case 5:
            value = 5;
            break;
        case 6:
            value = 6;
            break;
        case 7:
            value = 7;
            break;
        case 8:
            value = 8;
            break;
        case 9:
            value = 9;
            break;
        case 10:
            value = 10;
            break;
        case 11:
            value = 11;
            break;
        case 12:
            value = 12;
            break;
        case 13:
            value = 13;
            break;
        case 14:
            value = 14;
            break;
        case 15:
            value = 15;
            break;
        case 16:
            value = 16;
            break;
        }
        trace.info(sKombiSwitchFmt21, kombiSwitchName21(v));
        setKombiSwitch21(resolveKombi3(self->f[6]), value);
        commitKombi2(resolveKombi3(self->f[6]), 0);
    }
}

void applyKombiSwitch22(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch22);
    traceKombiSwitch(self, 0, sKombiSwitch22, self->f[10]);
    if (self->f[5] == 1 && self->f[10] == 1) {
        int value = 0;
        switch (v) {
        case 1:
            value = 1;
            break;
        case 2:
            value = 2;
            break;
        case 3:
            value = 3;
            break;
        case 4:
            value = 4;
            break;
        case 5:
            value = 5;
            break;
        case 6:
            value = 6;
            break;
        case 7:
            value = 7;
            break;
        case 8:
            value = 16;
            break;
        case 9:
            value = 8;
            break;
        case 10:
            value = 9;
            break;
        case 11:
            value = 10;
            break;
        case 12:
            value = 11;
            break;
        case 13:
            value = 12;
            break;
        case 14:
            value = 13;
            break;
        case 15:
            value = 14;
            break;
        case 16:
            value = 15;
            break;
        }
        trace.info(sKombiSwitchFmt22, kombiSwitchName21(v));
        setKombiSwitch22(resolveKombi2(self->f[6]), value);
        commitKombi(resolveKombi2(self->f[6]), 0, 2);
    }
}

void applyKombi8(SKombiSwitch *self, const SKombi8 &v)
{
    CHBTrace trace(&traceKombiSwitch23);
    traceKombiSwitch(self, 0, sKombiSwitch23, self->f[7]);
    if (self->f[5] == 1 && self->f[7] == 1) {
        int bits = 0;
        if (v.a0 == 1)
            bits = 1;
        if (v.a1 == 1)
            bits |= 2;
        if (v.a2 == 1)
            bits |= 4;
        if (v.a3 == 1)
            bits |= 8;
        setKombi8Low(resolveKombi10(self->f[6]), bits);
        bits = 0;
        if (v.a4 == 1)
            bits = 1;
        if (v.a5 == 1)
            bits |= 2;
        if (v.a6 == 1)
            bits |= 4;
        if (v.a7 == 1)
            bits |= 8;
        dumpKombi8(sKombiSwitchWhere23, v);
        setKombi8High(resolveKombi10(self->f[6]), bits);
        commitKombi3(resolveKombi10(self->f[6]), 2);
    }
}

void applyKombiBytes2(SKombiSwitch *self, const SKombiBytes &v)
{
    CHBTrace trace(&traceKombiSwitch24);
    traceKombiSwitch(self, 0, sKombiSwitch24, self->f[8]);
    if (isKombiReady2(self) == 1) {
        SKombiOwner *owner = (SKombiOwner *)self->f[4];
        owner->vt[26](owner, 1);
        kombiBytesSent2 = 1;
        setKombiFlag(self, 8);
        setKombiFlag(self, 9);
        setKombiFlag(self, 10);
        if (testKombiFlag(self, 6) == 1)
            setKombiBlock(resolveKombi8(self->f[6]), &self->f[13]);
        dumpKombiBytes(sKombiSwitchWhere24, v);
        setKombiBytes0(resolveKombi8(self->f[6]), v.b0);
        setKombiBytes1(resolveKombi8(self->f[6]), v.b1);
        setKombiBytes2(resolveKombi8(self->f[6]), v.b2);
        commitKombi(resolveKombi8(self->f[6]), 0, -1);
    }
}

void applyKombi3b(SKombiSwitch *self, const SKombi3 &v)
{
    CHBTrace trace(&traceKombiSwitch25);
    traceKombiSwitch(self, 0, sKombiSwitch25, self->f[7]);
    if (isKombiReady3(self) == 1) {
        int bits = 0;
        setKombiFlag(self, 12);
        setKombiFlag(self, 13);
        if (testKombiFlag(self, 4) != 1) {
            trace.warning(sKombiSwitchWarn25);
            return;
        }
        setKombiBlock2(resolveKombi(self->f[6]), &self->f[13]);
        clearKombiFlags(self);
        if (v.a0 == 1)
            bits = 1;
        if (v.a1 == 0)
            bits |= 2;
        dumpKombi3(sKombiSwitchWhere25, v);
        setKombi3Bits(resolveKombi(self->f[6]), bits);
        setKombi3Byte2(resolveKombi(self->f[6]), v.b8);
        commitKombi(resolveKombi(self->f[6]), 0, -1);
    }
}

void applyClockTime2(SKombiSwitch *self, const SClockTime2 &v)
{
    CHBTrace trace(&traceKombiSwitch26);
    traceKombiSwitch(self, 0, sKombiSwitch26, self->f[8]);
    if (isKombiReady2(self) == 1) {
        SKombiOwner *owner = (SKombiOwner *)self->f[4];
        owner->vt[26](owner, 1);
        kombiBytesSent2 = 1;
        setKombiFlag(self, 11);
        setKombiFlag(self, 12);
        setKombiFlag(self, 13);
        setKombiFlag(self, 14);
        setKombiFlag(self, 15);
        if (testKombiFlag(self, 6) != 1) {
            trace.warning(sKombiSwitchWarn26);
            return;
        }
        setKombiBlock(resolveKombi8(self->f[6]), &self->f[13]);
        dumpClockTime2(sKombiSwitchWhere26, v);
        setClock2Hours(resolveKombi8(self->f[6]), v.hours);
        setClock2Minutes(resolveKombi8(self->f[6]), v.minutes);
        setClock2Seconds(resolveKombi8(self->f[6]), v.seconds);
        setClock2Format(resolveKombi8(self->f[6]), v.format);
        setClock2Source(resolveKombi8(self->f[6]), v.source != 0);
        commitKombi(resolveKombi8(self->f[6]), 0, -1);
    }
}

void applyKombiSwitch27(SKombiSwitch *self, const int &v)
{
    CHBTrace trace(&traceKombiSwitch27);
    traceKombiSwitch(self, 1, sKombiSwitch27, self->f[9]);
    if (isKombiReady(self) == 1) {
        int state = resolveKombiState(self->f[6]);
        char *p = (char *)state;
        copyState1a8(state, propValue(p + 0x1a8));
        copyState22c(state, propValue(p + 0x22c));
        copyState200(state, (signed char)propChar(p + 0x200));
        copyState1ec(state, propValue(p + 0x1ec));
        copyState1d4(state, propByte(p + 0x1d4));
        copyState1bc(state, (unsigned char)propByte(p + 0x1bc));
        if (v == 1) {
            setKombiSwitch27(resolveKombi3(self->f[6]), 1);
            setStateFlag(state, 1);
        } else {
            setKombiSwitch27(resolveKombi3(self->f[6]), 0);
            setStateFlag(state, 0);
        }
        trace.info(sKombiSwitchFmt27, kombiSwitchName5(v));
        commitKombi2(resolveKombi3(self->f[6]), 0);
        commitKombi2(state, 0);
    }
}

void applyKombi16(SKombiSwitch *self, const SKombi16 &v)
{
    CHBTrace trace(&traceKombiSwitch28);
    traceKombiSwitch(self, 1, sKombiSwitch28, self->f[7]);
    if (self->f[5] == 1 && self->f[7] == 1) {
        int target = resolveKombi11(self->f[6]);
        char *p = (char *)target;
        dumpKombi16(sKombiSwitchWhere28, v);
        setKombi16a0(target, v.a[0]);
        setKombi16a1(target, v.a[1]);
        setKombi16a2(target, v.a[2]);
        setKombi16a3(target, v.a[3]);
        setKombi16a4(target, v.a[4]);
        setKombi16a5(target, v.a[5]);
        setKombi16a6(target, v.a[6]);
        setKombi16a7(target, v.a[7]);
        if (propValue(p + 0x248) != v.a[8])
            setKombi16Lo(target, v.a[8]);
        else if (propValue(p + 0x248) != v.a[10])
            setKombi16Lo(target, v.a[10]);
        else
            setKombi16Lo(target, v.a[8]);
        if (propValue(p + 0x25c) != v.a[9])
            setKombi16Hi(target, v.a[9]);
        else if (propValue(p + 0x25c) != v.a[11])
            setKombi16Hi(target, v.a[11]);
        else
            setKombi16Hi(target, v.a[9]);
        int flag;
        if (v.a[12] != 0)
            flag = 1;
        else
            flag = 0;
        setKombi16Flag(target, flag);
        commitKombi2(target, 0);
    }
}

void applyKombi16b(SKombiSwitch *self, const SKombi16 &v)
{
    CHBTrace trace(&traceKombiSwitch29);
    traceKombiSwitch(self, 0, sKombiSwitch29, self->f[7]);
    if (isKombiReady3(self) == 1) {
        int bits = 0;
        setKombiFlag(self, 9);
        setKombiFlag(self, 10);
        if (testKombiFlag(self, 4) != 1) {
            trace.warning(sKombiSwitchWarn29);
            return;
        }
        setKombiBlock2(resolveKombi(self->f[6]), &self->f[13]);
        if (v.a[0] == 1)
            bits = 2;
        if (v.a[1] == 1)
            bits |= 4;
        if (v.a[2] == 1)
            bits |= 8;
        if (v.a[3] == 1)
            bits |= 16;
        if (v.a[8] == 1)
            bits |= 32;
        if (v.a[9] == 1)
            bits |= 64;
        if (bits != 0)
            bits |= 1;
        setKombi16Bits1(resolveKombi(self->f[6]), bits);
        bits = 0;
        if (v.a[4] == 1)
            bits = 2;
        if (v.a[5] == 1)
            bits |= 4;
        if (v.a[6] == 1)
            bits |= 8;
        if (v.a[7] == 1)
            bits |= 16;
        if (v.a[10] == 1)
            bits |= 32;
        if (v.a[11] == 1)
            bits |= 64;
        if (bits != 0)
            bits |= 1;
        setKombi16Bits2(resolveKombi(self->f[6]), bits);
        bits = 0;
        if (v.a[13] == 1)
            bits = 1;
        if (v.a[14] == 1)
            bits |= 2;
        if (v.a[15] == 1)
            bits |= 4;
        dumpKombi16(sKombiSwitchWhere29, v);
        setKombi16Bits3(resolveKombi(self->f[6]), bits);
        commitKombi(resolveKombi(self->f[6]), 0, -1);
    }
}

int isKombiReady3(SKombiSwitch *self)
{
    if (!self->f[5] || !self->f[7])
        return 0;
    int target = resolveKombi(self->f[6]);
    clearKombi16(target, 0);
    setKombi16Bits1(target, 0);
    setKombi16Bits2(target, 0);
    setKombi16Bits3(target, 0);
    setKombi3Bits(target, 0);
    setKombi3Byte2(target, 0);
    setKombiSwitch1(target, 0);
    clearKombiFlags(self);
    return 1;
}
