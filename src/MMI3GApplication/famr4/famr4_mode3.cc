/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08858af8 __asm__("d_09cfe2a8");
extern const char m08858af8[] __asm__("s_0966ff0c");
extern const char a08858af8[] __asm__("s_0966feac");
extern const char b08858af8[] __asm__("s_0966feb8");
char *ga08858af8(int) __asm__("FUN_091e46b0");
int st08858af8(char *, int) __asm__("FUN_08858790");
int up08858af8(char *, int, int) __asm__("FUN_08c5c738");
void f08858af8(char *self, int v) __asm__("FUN_08858af8");
void f08858af8(char *self, int v)
{
    CHBTrace t(&ti08858af8);
    t.info(m08858af8, *(int *)(self + 20) ? a08858af8 + 8 : a08858af8, *(int *)(self + 32) ? b08858af8 + 8 : b08858af8);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        int mode;
        switch (v) {
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        default:
            mode = 0;
            break;
        }
        st08858af8(ga08858af8(*(int *)(self + 24)), mode);
        up08858af8(ga08858af8(*(int *)(self + 24)), 0, 3);
    }
}

extern const CHBTraceInfo ti08858bac __asm__("d_09cfe29c");
extern const char m08858bac[] __asm__("s_0966ff58");
extern const char a08858bac[] __asm__("s_0966feac");
extern const char b08858bac[] __asm__("s_0966feb8");
char *ga08858bac(int) __asm__("FUN_091e46b0");
int st08858bac(char *, int) __asm__("FUN_08858738");
int up08858bac(char *, int, int) __asm__("FUN_08c5c738");
void f08858bac(char *self, int v) __asm__("FUN_08858bac");
void f08858bac(char *self, int v)
{
    CHBTrace t(&ti08858bac);
    t.info(m08858bac, *(int *)(self + 20) ? a08858bac + 8 : a08858bac, *(int *)(self + 32) ? b08858bac + 8 : b08858bac);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        int mode;
        switch (v) {
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        default:
            mode = 0;
            break;
        }
        st08858bac(ga08858bac(*(int *)(self + 24)), mode);
        up08858bac(ga08858bac(*(int *)(self + 24)), 0, 2);
    }
}

extern const CHBTraceInfo ti08858dd4 __asm__("d_09cfe278");
extern const char m08858dd4[] __asm__("s_09670044");
extern const char a08858dd4[] __asm__("s_0966feac");
extern const char b08858dd4[] __asm__("s_0966feb8");
char *ga08858dd4(int) __asm__("FUN_091e46e0");
int st08858dd4(char *, int) __asm__("FUN_088588f0");
int up08858dd4(char *, int, int) __asm__("FUN_08c5c738");
void f08858dd4(char *self, int v) __asm__("FUN_08858dd4");
void f08858dd4(char *self, int v)
{
    CHBTrace t(&ti08858dd4);
    t.info(m08858dd4, *(int *)(self + 20) ? a08858dd4 + 8 : a08858dd4, *(int *)(self + 36) ? b08858dd4 + 8 : b08858dd4);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 36) == 1) {
        int mode;
        switch (v) {
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        default:
            mode = 0;
            break;
        }
        st08858dd4(ga08858dd4(*(int *)(self + 24)), mode);
        up08858dd4(ga08858dd4(*(int *)(self + 24)), 0, 4);
    }
}

extern const CHBTraceInfo ti088590a4 __asm__("d_09cfe248");
extern const char m088590a4[] __asm__("s_09670170");
extern const char a088590a4[] __asm__("s_0966feac");
extern const char b088590a4[] __asm__("s_0966feb8");
char *ga088590a4(int) __asm__("FUN_091e4416");
int st088590a4(char *, int) __asm__("FUN_08858688");
int up088590a4(char *, int, int) __asm__("FUN_08c5c738");
void f088590a4(char *self, int v) __asm__("FUN_088590a4");
void f088590a4(char *self, int v)
{
    CHBTrace t(&ti088590a4);
    t.info(m088590a4, *(int *)(self + 20) ? a088590a4 + 8 : a088590a4, *(int *)(self + 28) ? b088590a4 + 8 : b088590a4);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 28) == 1) {
        int mode;
        switch (v) {
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        default:
            mode = 0;
            break;
        }
        st088590a4(ga088590a4(*(int *)(self + 24)), mode);
        up088590a4(ga088590a4(*(int *)(self + 24)), 0, 5);
    }
}
