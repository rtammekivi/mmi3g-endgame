/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08862a78 __asm__("d_09cfe63c");
extern const char m08862a78[] __asm__("s_09673c94");
extern const char m208862a78[] __asm__("s_09673cac");
void tr08862a78(char *, int, const char *, int) __asm__("FUN_08865b34");
char *ga08862a78(int) __asm__("FUN_091e465a");
void st08862a78(char *, int) __asm__("FUN_08861968");
const char *nm08862a78(int) __asm__("FUN_0886503c");
int up08862a78(char *, int, int) __asm__("FUN_08c5c738");
void f08862a78(char *self, const int &v) __asm__("FUN_08862a78");
void f08862a78(char *self, const int &v)
{
    CHBTrace t(&ti08862a78);
    tr08862a78(self, 0, m08862a78, *(int *)(self + 40));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 40) == 1) {
        if (v == 1)
            st08862a78(ga08862a78(*(int *)(self + 24)), 1);
        else
            st08862a78(ga08862a78(*(int *)(self + 24)), 0);
        t.info(m208862a78, nm08862a78(v));
        up08862a78(ga08862a78(*(int *)(self + 24)), 0, 3);
    }
}

extern const CHBTraceInfo ti08862b30 __asm__("d_09cfe630");
extern const char m08862b30[] __asm__("s_09673cd0");
extern const char m208862b30[] __asm__("s_09673ce4");
void tr08862b30(char *, int, const char *, int) __asm__("FUN_08865b34");
char *ga08862b30(int) __asm__("FUN_091e465a");
void st08862b30(char *, int) __asm__("FUN_088619c0");
const char *nm08862b30(int) __asm__("FUN_08864ee0");
int up08862b30(char *, int, int) __asm__("FUN_08c5c738");
void f08862b30(char *self, const int &v) __asm__("FUN_08862b30");
void f08862b30(char *self, const int &v)
{
    CHBTrace t(&ti08862b30);
    tr08862b30(self, 0, m08862b30, *(int *)(self + 40));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 40) == 1) {
        if (v == 1)
            st08862b30(ga08862b30(*(int *)(self + 24)), 1);
        else
            st08862b30(ga08862b30(*(int *)(self + 24)), 0);
        t.info(m208862b30, nm08862b30(v));
        up08862b30(ga08862b30(*(int *)(self + 24)), 0, 4);
    }
}

extern const CHBTraceInfo ti08862be8 __asm__("d_09cfe624");
extern const char m08862be8[] __asm__("s_09673d04");
extern const char m208862be8[] __asm__("s_09673d20");
void tr08862be8(char *, int, const char *, int) __asm__("FUN_08865b34");
char *ga08862be8(int) __asm__("FUN_091e465a");
void st08862be8(char *, int) __asm__("FUN_08861a18");
const char *nm08862be8(int) __asm__("FUN_08865068");
int up08862be8(char *, int, int) __asm__("FUN_08c5c738");
void f08862be8(char *self, const int &v) __asm__("FUN_08862be8");
void f08862be8(char *self, const int &v)
{
    CHBTrace t(&ti08862be8);
    tr08862be8(self, 0, m08862be8, *(int *)(self + 40));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 40) == 1) {
        if (v == 1)
            st08862be8(ga08862be8(*(int *)(self + 24)), 1);
        else
            st08862be8(ga08862be8(*(int *)(self + 24)), 0);
        t.info(m208862be8, nm08862be8(v));
        up08862be8(ga08862be8(*(int *)(self + 24)), 0, 5);
    }
}

extern const CHBTraceInfo ti08862d6c __asm__("d_09cfe60c");
extern const char m08862d6c[] __asm__("s_09673d80");
extern const char m208862d6c[] __asm__("s_09673d94");
void tr08862d6c(char *, int, const char *, int) __asm__("FUN_08865b34");
char *ga08862d6c(int) __asm__("FUN_091e465a");
void st08862d6c(char *, int) __asm__("FUN_08861b78");
const char *nm08862d6c(int) __asm__("FUN_08865160");
int up08862d6c(char *, int, int) __asm__("FUN_08c5c738");
void f08862d6c(char *self, const int &v) __asm__("FUN_08862d6c");
void f08862d6c(char *self, const int &v)
{
    CHBTrace t(&ti08862d6c);
    tr08862d6c(self, 0, m08862d6c, *(int *)(self + 40));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 40) == 1) {
        if (v == 1)
            st08862d6c(ga08862d6c(*(int *)(self + 24)), 1);
        else
            st08862d6c(ga08862d6c(*(int *)(self + 24)), 0);
        t.info(m208862d6c, nm08862d6c(v));
        up08862d6c(ga08862d6c(*(int *)(self + 24)), 0, 9);
    }
}
