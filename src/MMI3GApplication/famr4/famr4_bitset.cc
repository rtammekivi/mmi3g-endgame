/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08853adc __asm__("d_09cfe098");
extern const char m08853adc[] __asm__("s_0966d804");
void tr08853adc(char *, int, const char *, int) __asm__("FUN_0885777c");
char *ga08853adc(int) __asm__("FUN_091e45ba");
int rd08853adc(char *) __asm__("FUN_0809d03c");
char *gb08853adc(int) __asm__("FUN_091e45ce");
int wr08853adc(char *, int) __asm__("FUN_088538cc");
int up08853adc(char *, int, int) __asm__("FUN_08c5c738");
void f08853adc(char *self, const int &on) __asm__("FUN_08853adc");
void f08853adc(char *self, const int &on)
{
    CHBTrace t(&ti08853adc);
    tr08853adc(self, 0, m08853adc, *(int *)(self + 60));
    if (*(int *)(self + 36) == 1 && *(int *)(self + 60) == 1) {
        int b = (unsigned char)rd08853adc(ga08853adc(*(int *)(self + 44)) + 712);
        if (!on)
            b &= 251;
        else
            b |= 4;
        wr08853adc(gb08853adc(*(int *)(self + 44)), b);
        up08853adc(gb08853adc(*(int *)(self + 44)), 0, 3);
    }
}

extern const CHBTraceInfo ti08853b90 __asm__("d_09cfe08c");
extern const char m08853b90[] __asm__("s_0966d82c");
void tr08853b90(char *, int, const char *, int) __asm__("FUN_0885777c");
char *ga08853b90(int) __asm__("FUN_091e45ba");
int rd08853b90(char *) __asm__("FUN_0809d03c");
char *gb08853b90(int) __asm__("FUN_091e45ce");
int wr08853b90(char *, int) __asm__("FUN_088538cc");
int up08853b90(char *, int, int) __asm__("FUN_08c5c738");
void f08853b90(char *self, const int &on) __asm__("FUN_08853b90");
void f08853b90(char *self, const int &on)
{
    CHBTrace t(&ti08853b90);
    tr08853b90(self, 0, m08853b90, *(int *)(self + 60));
    if (*(int *)(self + 36) == 1 && *(int *)(self + 60) == 1) {
        int b = (unsigned char)rd08853b90(ga08853b90(*(int *)(self + 44)) + 712);
        if (!on)
            b &= 254;
        else
            b |= 1;
        wr08853b90(gb08853b90(*(int *)(self + 44)), b);
        up08853b90(gb08853b90(*(int *)(self + 44)), 0, 3);
    }
}

extern const CHBTraceInfo ti08853c44 __asm__("d_09cfe080");
extern const char m08853c44[] __asm__("s_0966d850");
void tr08853c44(char *, int, const char *, int) __asm__("FUN_0885777c");
char *ga08853c44(int) __asm__("FUN_091e45ba");
int rd08853c44(char *) __asm__("FUN_0809d03c");
char *gb08853c44(int) __asm__("FUN_091e45ce");
int wr08853c44(char *, int) __asm__("FUN_088538cc");
int up08853c44(char *, int, int) __asm__("FUN_08c5c738");
void f08853c44(char *self, const int &on) __asm__("FUN_08853c44");
void f08853c44(char *self, const int &on)
{
    CHBTrace t(&ti08853c44);
    tr08853c44(self, 0, m08853c44, *(int *)(self + 60));
    if (*(int *)(self + 36) == 1 && *(int *)(self + 60) == 1) {
        int b = (unsigned char)rd08853c44(ga08853c44(*(int *)(self + 44)) + 712);
        if (!on)
            b &= 253;
        else
            b |= 2;
        wr08853c44(gb08853c44(*(int *)(self + 44)), b);
        up08853c44(gb08853c44(*(int *)(self + 44)), 0, 3);
    }
}

extern const CHBTraceInfo ti08854148 __asm__("d_09cfe008");
extern const char m08854148[] __asm__("s_0966d9f4");
void tr08854148(char *, int, const char *, int) __asm__("FUN_0885777c");
char *ga08854148(int) __asm__("FUN_091e4556");
int rd08854148(char *) __asm__("FUN_0809d03c");
char *gb08854148(int) __asm__("FUN_091e456a");
int wr08854148(char *, int) __asm__("FUN_08853664");
int up08854148(char *, int, int) __asm__("FUN_08c5c738");
void f08854148(char *self, const int &on) __asm__("FUN_08854148");
void f08854148(char *self, const int &on)
{
    CHBTrace t(&ti08854148);
    tr08854148(self, 0, m08854148, *(int *)(self + 56));
    if (*(int *)(self + 36) == 1 && *(int *)(self + 56) == 1) {
        int b = (unsigned char)rd08854148(ga08854148(*(int *)(self + 44)) + 664);
        if (!on)
            b &= 223;
        else
            b |= 32;
        wr08854148(gb08854148(*(int *)(self + 44)), b);
        up08854148(gb08854148(*(int *)(self + 44)), 0, 4);
    }
}

extern const CHBTraceInfo ti08854370 __asm__("d_09cfdfe4");
extern const char m08854370[] __asm__("s_0966da4c");
void tr08854370(char *, int, const char *, int) __asm__("FUN_0885777c");
char *ga08854370(int) __asm__("FUN_091e4556");
int rd08854370(char *) __asm__("FUN_0809d03c");
char *gb08854370(int) __asm__("FUN_091e456a");
int wr08854370(char *, int) __asm__("FUN_08853714");
int up08854370(char *, int, int) __asm__("FUN_08c5c738");
void f08854370(char *self, const int &on) __asm__("FUN_08854370");
void f08854370(char *self, const int &on)
{
    CHBTrace t(&ti08854370);
    tr08854370(self, 0, m08854370, *(int *)(self + 56));
    if (*(int *)(self + 36) == 1 && *(int *)(self + 56) == 1) {
        int b = (unsigned char)rd08854370(ga08854370(*(int *)(self + 44)) + 760);
        if (!on)
            b &= 251;
        else
            b |= 4;
        wr08854370(gb08854370(*(int *)(self + 44)), b);
        up08854370(gb08854370(*(int *)(self + 44)), 0, 8);
    }
}

extern const CHBTraceInfo ti08854424 __asm__("d_09cfdfd8");
extern const char m08854424[] __asm__("s_0966da68");
void tr08854424(char *, int, const char *, int) __asm__("FUN_0885777c");
char *ga08854424(int) __asm__("FUN_091e4556");
int rd08854424(char *) __asm__("FUN_0809d03c");
char *gb08854424(int) __asm__("FUN_091e456a");
int wr08854424(char *, int) __asm__("FUN_088535b4");
int up08854424(char *, int, int) __asm__("FUN_08c5c738");
void f08854424(char *self, const int &on) __asm__("FUN_08854424");
void f08854424(char *self, const int &on)
{
    CHBTrace t(&ti08854424);
    tr08854424(self, 0, m08854424, *(int *)(self + 56));
    if (*(int *)(self + 36) == 1 && *(int *)(self + 56) == 1) {
        int b = (unsigned char)rd08854424(ga08854424(*(int *)(self + 44)) + 616);
        if (!on)
            b &= 239;
        else
            b |= 16;
        wr08854424(gb08854424(*(int *)(self + 44)), b);
        up08854424(gb08854424(*(int *)(self + 44)), 0, 2);
    }
}
