/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08858a50 __asm__("d_09cfe2b4");
extern const char m08858a50[] __asm__("s_0966fec4");
extern const char a08858a50[] __asm__("s_0966feac");
extern const char b08858a50[] __asm__("s_0966feb8");
char *ga08858a50(int) __asm__("FUN_091e46b0");
int st08858a50(char *, int) __asm__("FUN_088586e0");
int up08858a50(char *, int, int) __asm__("FUN_08c5c738");
void f08858a50(char *self, int v) __asm__("FUN_08858a50");
void f08858a50(char *self, int v)
{
    CHBTrace t(&ti08858a50);
    t.info(m08858a50, *(int *)(self + 20) ? a08858a50 + 8 : a08858a50, *(int *)(self + 32) ? b08858a50 + 8 : b08858a50);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        st08858a50(ga08858a50(*(int *)(self + 24)), !v);
        up08858a50(ga08858a50(*(int *)(self + 24)), 0, 1);
    }
}

extern const CHBTraceInfo ti08858c60 __asm__("d_09cfe290");
extern const char m08858c60[] __asm__("s_0966ffb0");
extern const char a08858c60[] __asm__("s_0966feac");
extern const char b08858c60[] __asm__("s_0966feb8");
char *ga08858c60(int) __asm__("FUN_091e46e0");
int st08858c60(char *, int) __asm__("FUN_088587e8");
int up08858c60(char *, int, int) __asm__("FUN_08c5c738");
void f08858c60(char *self, int v) __asm__("FUN_08858c60");
void f08858c60(char *self, int v)
{
    CHBTrace t(&ti08858c60);
    t.info(m08858c60, *(int *)(self + 20) ? a08858c60 + 8 : a08858c60, *(int *)(self + 36) ? b08858c60 + 8 : b08858c60);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 36) == 1) {
        st08858c60(ga08858c60(*(int *)(self + 24)), !v);
        up08858c60(ga08858c60(*(int *)(self + 24)), 0, 1);
    }
}

extern const CHBTraceInfo ti08859158 __asm__("d_09cfe23c");
extern const char m08859158[] __asm__("s_096701c0");
extern const char a08859158[] __asm__("s_0966feac");
extern const char b08859158[] __asm__("s_0966feb8");
char *ga08859158(int) __asm__("FUN_091e4710");
int st08859158(char *, int) __asm__("FUN_08858948");
int up08859158(char *, int, int) __asm__("FUN_08c5c738");
void f08859158(char *self, int v) __asm__("FUN_08859158");
void f08859158(char *self, int v)
{
    CHBTrace t(&ti08859158);
    t.info(m08859158, *(int *)(self + 20) ? a08859158 + 8 : a08859158, *(int *)(self + 40) ? b08859158 + 8 : b08859158);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 40) == 1) {
        st08859158(ga08859158(*(int *)(self + 24)), !v);
        up08859158(ga08859158(*(int *)(self + 24)), 0, 1);
    }
}

extern const CHBTraceInfo ti08859200 __asm__("d_09cfe230");
extern const char m08859200[] __asm__("s_09670208");
extern const char a08859200[] __asm__("s_0966feac");
extern const char b08859200[] __asm__("s_0966feb8");
char *ga08859200(int) __asm__("FUN_091e4710");
int st08859200(char *, int) __asm__("FUN_088589a0");
int up08859200(char *, int, int) __asm__("FUN_08c5c738");
void f08859200(char *self, int v) __asm__("FUN_08859200");
void f08859200(char *self, int v)
{
    CHBTrace t(&ti08859200);
    t.info(m08859200, *(int *)(self + 20) ? a08859200 + 8 : a08859200, *(int *)(self + 40) ? b08859200 + 8 : b08859200);
    if (*(int *)(self + 20) == 1 && *(int *)(self + 40) == 1) {
        st08859200(ga08859200(*(int *)(self + 24)), !v);
        up08859200(ga08859200(*(int *)(self + 24)), 0, 4);
    }
}
