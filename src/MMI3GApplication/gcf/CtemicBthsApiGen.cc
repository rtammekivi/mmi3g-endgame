/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN9M08fbf2e8C1Ei=0x08fd14c4 _ZN9M08fbf51cC1Ei=0x08fd14c4 _ZN9M08fc0fe0C1Ei=0x08fd14c4 _ZN9M08fc10b4C1Ei=0x08fd14c4 _ZN9M08fc1134C1Ei=0x08fd14c4 _ZN9M08fc129cC1Ei=0x08fd14c4 _ZN9M08fc166cC1Ei=0x08fd14c4 _ZN9M08fc16ecC1Ei=0x08fd14c4 _ZN9M08fc176cC1Ei=0x08fd14c4 _ZN9M08fc17ecC1Ei=0x08fd14c4 _ZN9M08fc186cC1Ei=0x08fd14c4 _ZN9M08fc18f0C1Ei=0x08fd14c4 _ZN9M08fc1974C1Ei=0x08fd14c4 _ZN9M08fc1ac4C1Ei=0x08fd14c4 _ZN9M08fc1b48C1Ei=0x08fd14c4 _ZN9M08fc9ffcC1Ei=0x08fd14c4 _ZN9M08fca76cC1Ei=0x08fd14c4 */
#include "CHBTrace.h"
#define S(x) ((const char *)(x))
extern const CHBTraceInfo tr08fbf2e8 __asm__("d_09d78c6c");
struct M08fbf2e8 {
    char m_0[8];
    M08fbf2e8(int);
};
void FUN_08fbf2e8(void *self, void *p, int a) __asm__("FUN_08fbf2e8");
void FUN_08fbf2e8(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fbf2e8);
    if (p) {
        if ((*(int (**)(void *, M08fbf2e8 *))(*(char **)p + 160))(p, new M08fbf2e8(a)) != 1)
            trace.error(S(0x9962b24));
    }
}

extern const CHBTraceInfo tr08fbf51c __asm__("d_09d78858");
struct M08fbf51c {
    char m_0[8];
    M08fbf51c(int);
};
void FUN_08fbf51c(void *self, void *p, int a) __asm__("FUN_08fbf51c");
void FUN_08fbf51c(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fbf51c);
    if (p) {
        if ((*(int (**)(void *, M08fbf51c *))(*(char **)p + 104))(p, new M08fbf51c(a)) != 1)
            trace.error(S(0x9962c88));
    }
}

extern const CHBTraceInfo tr08fbfb24 __asm__("d_09d78810");
int FUN_08fbfb24(void *self, int a1, int a2) __asm__("FUN_08fbfb24");
int FUN_08fbfb24(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fbfb24);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fbfc0c __asm__("d_09d788e8");
int FUN_08fbfc0c(void *self, int a1, int a2) __asm__("FUN_08fbfc0c");
int FUN_08fbfc0c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fbfc0c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fbfcf4 __asm__("d_09d788dc");
int FUN_08fbfcf4(void *self, int a1, int a2) __asm__("FUN_08fbfcf4");
int FUN_08fbfcf4(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fbfcf4);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fbfe0c __asm__("d_09d788c4");
int FUN_08fbfe0c(void *self, int a1, int a2) __asm__("FUN_08fbfe0c");
int FUN_08fbfe0c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fbfe0c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc04d8 __asm__("d_09d78864");
int FUN_08fc04d8(void *self, int a1, int a2) __asm__("FUN_08fc04d8");
int FUN_08fc04d8(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc04d8);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc0a10 __asm__("d_09d785ac");
int FUN_08fc0a10(void *self, int a1, int a2) __asm__("FUN_08fc0a10");
int FUN_08fc0a10(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc0a10);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc0fe0 __asm__("d_09d78d08");
struct M08fc0fe0 {
    char m_0[8];
    M08fc0fe0(int);
};
void FUN_08fc0fe0(void *self, void *p, int a) __asm__("FUN_08fc0fe0");
void FUN_08fc0fe0(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc0fe0);
    if (p) {
        if ((*(int (**)(void *, M08fc0fe0 *))(*(char **)p + 68))(p, new M08fc0fe0(a)) != 1)
            trace.error(S(0x996412c));
    }
}

extern const CHBTraceInfo tr08fc1060 __asm__("d_09d78ba0");
int FUN_08fc1060(void *self, int a1, int a2) __asm__("FUN_08fc1060");
int FUN_08fc1060(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc1060);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc10b4 __asm__("d_09d78c60");
struct M08fc10b4 {
    char m_0[8];
    M08fc10b4(int);
};
void FUN_08fc10b4(void *self, void *p, int a) __asm__("FUN_08fc10b4");
void FUN_08fc10b4(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc10b4);
    if (p) {
        if ((*(int (**)(void *, M08fc10b4 *))(*(char **)p + 144))(p, new M08fc10b4(a)) != 1)
            trace.error(S(0x996416c));
    }
}

extern const CHBTraceInfo tr08fc1134 __asm__("d_09d78c48");
struct M08fc1134 {
    char m_0[8];
    M08fc1134(int);
};
void FUN_08fc1134(void *self, void *p, int a) __asm__("FUN_08fc1134");
void FUN_08fc1134(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc1134);
    if (p) {
        if ((*(int (**)(void *, M08fc1134 *))(*(char **)p + 148))(p, new M08fc1134(a)) != 1)
            trace.error(S(0x99641b0));
    }
}

extern const CHBTraceInfo tr08fc129c __asm__("d_09d78c30");
struct M08fc129c {
    char m_0[8];
    M08fc129c(int);
};
void FUN_08fc129c(void *self, void *p, int a) __asm__("FUN_08fc129c");
void FUN_08fc129c(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc129c);
    if (p) {
        if ((*(int (**)(void *, M08fc129c *))(*(char **)p + 152))(p, new M08fc129c(a)) != 1)
            trace.error(S(0x99642a8));
    }
}

extern const CHBTraceInfo tr08fc166c __asm__("d_09d78c54");
struct M08fc166c {
    char m_0[8];
    M08fc166c(int);
};
void FUN_08fc166c(void *self, void *p, int a) __asm__("FUN_08fc166c");
void FUN_08fc166c(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc166c);
    if (p) {
        if ((*(int (**)(void *, M08fc166c *))(*(char **)p + 156))(p, new M08fc166c(a)) != 1)
            trace.error(S(0x99644dc));
    }
}

extern const CHBTraceInfo tr08fc16ec __asm__("d_09d78c3c");
struct M08fc16ec {
    char m_0[8];
    M08fc16ec(int);
};
void FUN_08fc16ec(void *self, void *p, int a) __asm__("FUN_08fc16ec");
void FUN_08fc16ec(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc16ec);
    if (p) {
        if ((*(int (**)(void *, M08fc16ec *))(*(char **)p + 172))(p, new M08fc16ec(a)) != 1)
            trace.error(S(0x9964520));
    }
}

extern const CHBTraceInfo tr08fc176c __asm__("d_09d78c18");
struct M08fc176c {
    char m_0[8];
    M08fc176c(int);
};
void FUN_08fc176c(void *self, void *p, int a) __asm__("FUN_08fc176c");
void FUN_08fc176c(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc176c);
    if (p) {
        if ((*(int (**)(void *, M08fc176c *))(*(char **)p + 164))(p, new M08fc176c(a)) != 1)
            trace.error(S(0x9964564));
    }
}

extern const CHBTraceInfo tr08fc17ec __asm__("d_09d78ce4");
struct M08fc17ec {
    char m_0[8];
    M08fc17ec(int);
};
void FUN_08fc17ec(void *self, void *p, int a) __asm__("FUN_08fc17ec");
void FUN_08fc17ec(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc17ec);
    if (p) {
        if ((*(int (**)(void *, M08fc17ec *))(*(char **)p + 180))(p, new M08fc17ec(a)) != 1)
            trace.error(S(0x99645ac));
    }
}

extern const CHBTraceInfo tr08fc186c __asm__("d_09d78c9c");
struct M08fc186c {
    char m_0[8];
    M08fc186c(int);
};
void FUN_08fc186c(void *self, void *p, int a) __asm__("FUN_08fc186c");
void FUN_08fc186c(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc186c);
    if (p) {
        if ((*(int (**)(void *, M08fc186c *))(*(char **)p + 196))(p, new M08fc186c(a)) != 1)
            trace.error(S(0x99645ec));
    }
}

extern const CHBTraceInfo tr08fc18f0 __asm__("d_09d78c90");
struct M08fc18f0 {
    char m_0[8];
    M08fc18f0(int);
};
void FUN_08fc18f0(void *self, void *p, int a) __asm__("FUN_08fc18f0");
void FUN_08fc18f0(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc18f0);
    if (p) {
        if ((*(int (**)(void *, M08fc18f0 *))(*(char **)p + 200))(p, new M08fc18f0(a)) != 1)
            trace.error(S(0x996462c));
    }
}

extern const CHBTraceInfo tr08fc1974 __asm__("d_09d78c84");
struct M08fc1974 {
    char m_0[8];
    M08fc1974(int);
};
void FUN_08fc1974(void *self, void *p, int a) __asm__("FUN_08fc1974");
void FUN_08fc1974(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc1974);
    if (p) {
        if ((*(int (**)(void *, M08fc1974 *))(*(char **)p + 204))(p, new M08fc1974(a)) != 1)
            trace.error(S(0x996466c));
    }
}

extern const CHBTraceInfo tr08fc1ac4 __asm__("d_09d78ccc");
struct M08fc1ac4 {
    char m_0[8];
    M08fc1ac4(int);
};
void FUN_08fc1ac4(void *self, void *p, int a) __asm__("FUN_08fc1ac4");
void FUN_08fc1ac4(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc1ac4);
    if (p) {
        if ((*(int (**)(void *, M08fc1ac4 *))(*(char **)p + 188))(p, new M08fc1ac4(a)) != 1)
            trace.error(S(0x9964768));
    }
}

extern const CHBTraceInfo tr08fc1b48 __asm__("d_09d78cc0");
struct M08fc1b48 {
    char m_0[8];
    M08fc1b48(int);
};
void FUN_08fc1b48(void *self, void *p, int a) __asm__("FUN_08fc1b48");
void FUN_08fc1b48(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc1b48);
    if (p) {
        if ((*(int (**)(void *, M08fc1b48 *))(*(char **)p + 192))(p, new M08fc1b48(a)) != 1)
            trace.error(S(0x99647a4));
    }
}

extern const CHBTraceInfo tr08fc1da8 __asm__("d_09d78bc4");
int FUN_08fc1da8(void *self, int a1, int a2) __asm__("FUN_08fc1da8");
int FUN_08fc1da8(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc1da8);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc1fd8 __asm__("d_09d78834");
int FUN_08fc1fd8(void *self, int a1, int a2) __asm__("FUN_08fc1fd8");
int FUN_08fc1fd8(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc1fd8);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc202c __asm__("d_09d78b64");
int FUN_08fc202c(void *self, int a1, int a2) __asm__("FUN_08fc202c");
int FUN_08fc202c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc202c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc2080 __asm__("d_09d78918");
int FUN_08fc2080(void *self, int a1, int a2) __asm__("FUN_08fc2080");
int FUN_08fc2080(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc2080);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc20d4 __asm__("d_09d78bb8");
int FUN_08fc20d4(void *self, int a1, int a2) __asm__("FUN_08fc20d4");
int FUN_08fc20d4(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc20d4);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc235c __asm__("d_09d78b70");
int FUN_08fc235c(void *self, int a1, int a2) __asm__("FUN_08fc235c");
int FUN_08fc235c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc235c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc25e4 __asm__("d_09d78b58");
int FUN_08fc25e4(void *self, int a1, int a2) __asm__("FUN_08fc25e4");
int FUN_08fc25e4(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc25e4);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc2754 __asm__("d_09d78b1c");
int FUN_08fc2754(void *self, int a1, int a2) __asm__("FUN_08fc2754");
int FUN_08fc2754(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc2754);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc27a8 __asm__("d_09d78aec");
int FUN_08fc27a8(void *self, int a1, int a2) __asm__("FUN_08fc27a8");
int FUN_08fc27a8(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc27a8);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc27fc __asm__("d_09d78ae0");
int FUN_08fc27fc(void *self, int a1, int a2) __asm__("FUN_08fc27fc");
int FUN_08fc27fc(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc27fc);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc2850 __asm__("d_09d78ad4");
int FUN_08fc2850(void *self, int a1, int a2) __asm__("FUN_08fc2850");
int FUN_08fc2850(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc2850);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc297c __asm__("d_09d78b04");
int FUN_08fc297c(void *self, int a1, int a2) __asm__("FUN_08fc297c");
int FUN_08fc297c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc297c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc29d0 __asm__("d_09d78af8");
int FUN_08fc29d0(void *self, int a1, int a2) __asm__("FUN_08fc29d0");
int FUN_08fc29d0(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc29d0);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc3514 __asm__("d_09d789cc");
int FUN_08fc3514(void *self, int a1, int a2) __asm__("FUN_08fc3514");
int FUN_08fc3514(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc3514);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc3b4c __asm__("d_09d78774");
int FUN_08fc3b4c(void *self, int a1, int a2) __asm__("FUN_08fc3b4c");
int FUN_08fc3b4c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc3b4c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc3e8c __asm__("d_09d78744");
int FUN_08fc3e8c(void *self, int a1, int a2) __asm__("FUN_08fc3e8c");
int FUN_08fc3e8c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc3e8c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc402c __asm__("d_09d7872c");
int FUN_08fc402c(void *self, int a1, int a2) __asm__("FUN_08fc402c");
int FUN_08fc402c(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc402c);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc47fc __asm__("d_09d78714");
int FUN_08fc47fc(void *self, int a1, int a2) __asm__("FUN_08fc47fc");
int FUN_08fc47fc(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc47fc);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc55b4 __asm__("d_09d786a8");
int FUN_08fc55b4(void *self, int a1, int a2) __asm__("FUN_08fc55b4");
int FUN_08fc55b4(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc55b4);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc59e0 __asm__("d_09d78678");
int FUN_08fc59e0(void *self, int a1, int a2) __asm__("FUN_08fc59e0");
int FUN_08fc59e0(void *self, int a1, int a2)
{
    CHBTrace trace(&tr08fc59e0);
    return (*(int (**)(void *, int, int))(*(char **)self + 728))(self, a1, a2);
}

extern const CHBTraceInfo tr08fc7c88 __asm__("d_09d78570");
int FUN_08fc7c88(void *self, int a, int b) __asm__("FUN_08fc7c88");
int FUN_08fc7c88(void *self, int a, int b)
{
    CHBTrace trace(&tr08fc7c88);
    void *msg = 0;
    if (!b) {
        trace.error(S(0x99671f4));
        return 0;
    }
    msg = (*(void *(**)(void *, int))(*(char **)self + 708))(self, b);
    if (msg)
        return (*(int (**)(void *, int, void **))(*(char **)self + 724))(self, a, &msg);
    return 0;
}

extern const CHBTraceInfo tr08fc80d8 __asm__("d_09d78540");
int FUN_08fc80d8(void *self, int a, int b) __asm__("FUN_08fc80d8");
int FUN_08fc80d8(void *self, int a, int b)
{
    CHBTrace trace(&tr08fc80d8);
    void *msg = 0;
    if (!b) {
        trace.error(S(0x9967338));
        return 0;
    }
    msg = (*(void *(**)(void *, int))(*(char **)self + 708))(self, b);
    if (msg)
        return (*(int (**)(void *, int, void **))(*(char **)self + 724))(self, a, &msg);
    return 0;
}

extern const CHBTraceInfo tr08fc8238 __asm__("d_09d78528");
int FUN_08fc8238(void *self, int a, int b) __asm__("FUN_08fc8238");
int FUN_08fc8238(void *self, int a, int b)
{
    CHBTrace trace(&tr08fc8238);
    void *msg = 0;
    if (!b) {
        trace.error(S(0x996744c));
        return 0;
    }
    msg = (*(void *(**)(void *, int))(*(char **)self + 708))(self, b);
    if (msg)
        return (*(int (**)(void *, int, void **))(*(char **)self + 724))(self, a, &msg);
    return 0;
}

extern const CHBTraceInfo tr08fc85b0 __asm__("d_09d784ec");
int FUN_08fc85b0(void *self, int a, int b) __asm__("FUN_08fc85b0");
int FUN_08fc85b0(void *self, int a, int b)
{
    CHBTrace trace(&tr08fc85b0);
    void *msg = 0;
    if (!b) {
        trace.error(S(0x996773c));
        return 0;
    }
    msg = (*(void *(**)(void *, int))(*(char **)self + 708))(self, b);
    if (msg)
        return (*(int (**)(void *, int, void **))(*(char **)self + 724))(self, a, &msg);
    return 0;
}

extern const CHBTraceInfo tr08fc8720 __asm__("d_09d784bc");
int FUN_08fc8720(void *self, int a, int b) __asm__("FUN_08fc8720");
int FUN_08fc8720(void *self, int a, int b)
{
    CHBTrace trace(&tr08fc8720);
    void *msg = 0;
    if (!b) {
        trace.error(S(0x9967780));
        return 0;
    }
    msg = (*(void *(**)(void *, int))(*(char **)self + 708))(self, b);
    if (msg)
        return (*(int (**)(void *, int, void **))(*(char **)self + 724))(self, a, &msg);
    return 0;
}

extern const CHBTraceInfo tr08fc9ffc __asm__("d_09d78a44");
struct M08fc9ffc {
    char m_0[8];
    M08fc9ffc(int);
};
void FUN_08fc9ffc(void *self, void *p, int a) __asm__("FUN_08fc9ffc");
void FUN_08fc9ffc(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fc9ffc);
    if (p) {
        if ((*(int (**)(void *, M08fc9ffc *))(*(char **)p + 124))(p, new M08fc9ffc(a)) != 1)
            trace.error(S(0x9968694));
    }
}

extern const CHBTraceInfo tr08fca76c __asm__("d_09d783d8");
struct M08fca76c {
    char m_0[8];
    M08fca76c(int);
};
void FUN_08fca76c(void *self, void *p, int a) __asm__("FUN_08fca76c");
void FUN_08fca76c(void *self, void *p, int a)
{
    CHBTrace trace(&tr08fca76c);
    if (p) {
        if ((*(int (**)(void *, M08fca76c *))(*(char **)p + 132))(p, new M08fca76c(a)) != 1)
            trace.error(S(0x9968a98));
    }
}

extern const CHBTraceInfo tr08fd4e6c __asm__("d_09d78f38");
extern unsigned char g1_08fd4e6c __asm__("d_09a5cbba");
extern unsigned char g2_08fd4e6c __asm__("d_09a5cb7a");
void FUN_08fd4e6c() __asm__("FUN_08fd4e6c");
void FUN_08fd4e6c()
{
    CHBTrace trace(&tr08fd4e6c);
    if (trace.isEnabled(8)) {
        g1_08fd4e6c = 1;
        g2_08fd4e6c = 1;
    }
}

extern const CHBTraceInfo tr08fd4f10 __asm__("d_09d78f20");
extern unsigned char g1_08fd4f10 __asm__("d_09a5cbbc");
extern unsigned char g2_08fd4f10 __asm__("d_09a5cb7c");
void FUN_08fd4f10() __asm__("FUN_08fd4f10");
void FUN_08fd4f10()
{
    CHBTrace trace(&tr08fd4f10);
    if (trace.isEnabled(8)) {
        g1_08fd4f10 = 1;
        g2_08fd4f10 = 1;
    }
}

extern const CHBTraceInfo tr08fd4f60 __asm__("d_09d78f14");
extern unsigned char g1_08fd4f60 __asm__("d_09a5cbbb");
extern unsigned char g2_08fd4f60 __asm__("d_09a5cb7b");
void FUN_08fd4f60() __asm__("FUN_08fd4f60");
void FUN_08fd4f60()
{
    CHBTrace trace(&tr08fd4f60);
    if (trace.isEnabled(8)) {
        g1_08fd4f60 = 1;
        g2_08fd4f60 = 1;
    }
}

extern const CHBTraceInfo tr08fd5058 __asm__("d_09d78ef0");
extern unsigned char g1_08fd5058 __asm__("d_09a5cbbd");
extern unsigned char g2_08fd5058 __asm__("d_09a5cb7d");
void FUN_08fd5058() __asm__("FUN_08fd5058");
void FUN_08fd5058()
{
    CHBTrace trace(&tr08fd5058);
    if (trace.isEnabled(8)) {
        g1_08fd5058 = 1;
        g2_08fd5058 = 1;
    }
}

int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");
int FUN_08fd88b8(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fd88b8");
int FUN_08fd88b8(void **self, int a, int b, int c, int s0, int s1)
{
    if (s1 && !check08fd87d4(self, a, b, c, 21, s1, 1))
        return 0;
    if (*self)
        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, 21, a, b, (short)c, s0, -2);
    return 1;
}

int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");
int FUN_08fd893c(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fd893c");
int FUN_08fd893c(void **self, int a, int b, int c, int s0, int s1)
{
    if (s1 && !check08fd87d4(self, a, b, c, 22, s1, 1))
        return 0;
    if (*self)
        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, 22, a, b, (short)c, s0, -2);
    return 1;
}

int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");
int FUN_08fd8a54(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fd8a54");
int FUN_08fd8a54(void **self, int a, int b, int c, int s0, int s1)
{
    if (s1 && !check08fd87d4(self, a, b, c, 20, s1, 1))
        return 0;
    if (*self)
        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, 20, a, b, (short)c, s0, -2);
    return 1;
}

int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");
int FUN_08fd8ad8(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fd8ad8");
int FUN_08fd8ad8(void **self, int a, int b, int c, int s0, int s1)
{
    if (s1 && !check08fd87d4(self, a, b, c, 19, s1, 1))
        return 0;
    if (*self)
        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, 19, a, b, (short)c, s0, -2);
    return 1;
}

int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");
int FUN_08fd8b5c(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fd8b5c");
int FUN_08fd8b5c(void **self, int a, int b, int c, int s0, int s1)
{
    if (s1 && !check08fd87d4(self, a, b, c, 9, s1, 1))
        return 0;
    if (*self)
        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, 9, a, b, (short)c, s0, -2);
    return 1;
}

int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");
int FUN_08fd8c64(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fd8c64");
int FUN_08fd8c64(void **self, int a, int b, int c, int s0, int s1)
{
    if (s1 && !check08fd87d4(self, a, b, c, 7, s1, 1))
        return 0;
    if (*self)
        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, 7, a, b, (short)c, s0, -2);
    return 1;
}
