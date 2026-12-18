/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:                 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace08129498 __asm__("d_09a6cf1c");
extern const char dbg08129498[] __asm__("s_093ed6fc");
extern const char w108129498[] __asm__("s_093ed710");
extern const char w208129498[] __asm__("s_093ed72c");
void h08129498(char *, int) __asm__("FUN_0816e074");
void f08129498(char *self) __asm__("FUN_08129498");
void f08129498(char *self)
{
    CHBTrace trace(&trace08129498);
    if (trace.isEnabled(64))
        trace.debug(dbg08129498);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4772);
        (*(void (**)(char *))(*(char **)q + 4))(q);
    } else {
        trace.warning(w108129498);
        trace.warning(w208129498);
        h08129498(self + 20, 19);
    }
}

extern const CHBTraceInfo trace081299fc __asm__("d_09a6ceec");
extern const char dbg081299fc[] __asm__("s_093ed96c");
extern const char w1081299fc[] __asm__("s_093ed994");
extern const char w2081299fc[] __asm__("s_093ed9c4");
void h081299fc(char *, int) __asm__("FUN_0816e074");
void f081299fc(char *self) __asm__("FUN_081299fc");
void f081299fc(char *self)
{
    CHBTrace trace(&trace081299fc);
    if (trace.isEnabled(64))
        trace.debug(dbg081299fc);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4776);
        (*(void (**)(char *))(*(char **)q + 24))(q);
    } else {
        trace.warning(w1081299fc);
        trace.warning(w2081299fc);
        h081299fc(self + 20, 30);
    }
}

extern const CHBTraceInfo trace08129b64 __asm__("d_09a6ceec");
extern const char dbg08129b64[] __asm__("s_093eda70");
extern const char w108129b64[] __asm__("s_093eda94");
extern const char w208129b64[] __asm__("s_093edac0");
void h08129b64(char *, int) __asm__("FUN_0816e074");
void f08129b64(char *self) __asm__("FUN_08129b64");
void f08129b64(char *self)
{
    CHBTrace trace(&trace08129b64);
    if (trace.isEnabled(64))
        trace.debug(dbg08129b64);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4776);
        (*(void (**)(char *))(*(char **)q + 8))(q);
    } else {
        trace.warning(w108129b64);
        trace.warning(w208129b64);
        h08129b64(self + 20, 79);
    }
}

extern const CHBTraceInfo trace08129e80 __asm__("d_09a6ceec");
extern const char dbg08129e80[] __asm__("s_093edc50");
extern const char w108129e80[] __asm__("s_093edc74");
extern const char w208129e80[] __asm__("s_093edca0");
void h08129e80(char *, int) __asm__("FUN_0816e074");
void f08129e80(char *self) __asm__("FUN_08129e80");
void f08129e80(char *self)
{
    CHBTrace trace(&trace08129e80);
    if (trace.isEnabled(64))
        trace.debug(dbg08129e80);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4748);
        (*(void (**)(char *))(*(char **)q + 16))(q);
    } else {
        trace.warning(w108129e80);
        trace.warning(w208129e80);
        h08129e80(self + 20, 5);
    }
}

extern const CHBTraceInfo trace08129fe8 __asm__("d_09a6ceec");
extern const char dbg08129fe8[] __asm__("s_093edd3c");
extern const char w108129fe8[] __asm__("s_093edd5c");
extern const char w208129fe8[] __asm__("s_093edd84");
void h08129fe8(char *, int) __asm__("FUN_0816e074");
void f08129fe8(char *self) __asm__("FUN_08129fe8");
void f08129fe8(char *self)
{
    CHBTrace trace(&trace08129fe8);
    if (trace.isEnabled(64))
        trace.debug(dbg08129fe8);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4748);
        (*(void (**)(char *))(*(char **)q + 20))(q);
    } else {
        trace.warning(w108129fe8);
        trace.warning(w208129fe8);
        h08129fe8(self + 20, 81);
    }
}

extern const CHBTraceInfo trace0812b00c __asm__("d_09a6cebc");
extern const char dbg0812b00c[] __asm__("s_093ee56c");
extern const char w10812b00c[] __asm__("s_093ee58c");
extern const char w20812b00c[] __asm__("s_093ee5b4");
void h0812b00c(char *, int) __asm__("FUN_0816e074");
void f0812b00c(char *self) __asm__("FUN_0812b00c");
void f0812b00c(char *self)
{
    CHBTrace trace(&trace0812b00c);
    if (trace.isEnabled(64))
        trace.debug(dbg0812b00c);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4760);
        (*(void (**)(char *))(*(char **)q + 28))(q);
    } else {
        trace.warning(w10812b00c);
        trace.warning(w20812b00c);
        h0812b00c(self + 20, 11);
    }
}

extern const CHBTraceInfo trace0812b0bc __asm__("d_09a6cebc");
extern const char dbg0812b0bc[] __asm__("s_093ee5d8");
extern const char w10812b0bc[] __asm__("s_093ee5fc");
extern const char w20812b0bc[] __asm__("s_093ee628");
void h0812b0bc(char *, int) __asm__("FUN_0816e074");
void f0812b0bc(char *self) __asm__("FUN_0812b0bc");
void f0812b0bc(char *self)
{
    CHBTrace trace(&trace0812b0bc);
    if (trace.isEnabled(64))
        trace.debug(dbg0812b0bc);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4760);
        (*(void (**)(char *))(*(char **)q + 32))(q);
    } else {
        trace.warning(w10812b0bc);
        trace.warning(w20812b0bc);
        h0812b0bc(self + 20, 13);
    }
}

extern const CHBTraceInfo trace0812b16c __asm__("d_09a6cebc");
extern const char dbg0812b16c[] __asm__("s_093ee650");
extern const char w10812b16c[] __asm__("s_093ee670");
extern const char w20812b16c[] __asm__("s_093ee698");
void h0812b16c(char *, int) __asm__("FUN_0816e074");
void f0812b16c(char *self) __asm__("FUN_0812b16c");
void f0812b16c(char *self)
{
    CHBTrace trace(&trace0812b16c);
    if (trace.isEnabled(64))
        trace.debug(dbg0812b16c);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4760);
        (*(void (**)(char *))(*(char **)q + 36))(q);
    } else {
        trace.warning(w10812b16c);
        trace.warning(w20812b16c);
        h0812b16c(self + 20, 12);
    }
}

extern const CHBTraceInfo trace0812b21c __asm__("d_09a6cebc");
extern const char dbg0812b21c[] __asm__("s_093ee6bc");
extern const char w10812b21c[] __asm__("s_093ee6d8");
extern const char w20812b21c[] __asm__("s_093ee6fc");
void h0812b21c(char *, int) __asm__("FUN_0816e074");
void f0812b21c(char *self) __asm__("FUN_0812b21c");
void f0812b21c(char *self)
{
    CHBTrace trace(&trace0812b21c);
    if (trace.isEnabled(64))
        trace.debug(dbg0812b21c);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4760);
        (*(void (**)(char *))(*(char **)q + 40))(q);
    } else {
        trace.warning(w10812b21c);
        trace.warning(w20812b21c);
        h0812b21c(self + 20, 10);
    }
}

extern const CHBTraceInfo trace0812c648 __asm__("d_09a6ce8c");
extern const char dbg0812c648[] __asm__("s_093eef4c");
extern const char w10812c648[] __asm__("s_093eef70");
extern const char w20812c648[] __asm__("s_093eef9c");
void h0812c648(char *, int) __asm__("FUN_0816e074");
void f0812c648(char *self) __asm__("FUN_0812c648");
void f0812c648(char *self)
{
    CHBTrace trace(&trace0812c648);
    if (trace.isEnabled(64))
        trace.debug(dbg0812c648);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4764);
        (*(void (**)(char *))(*(char **)q + 48))(q);
    } else {
        trace.warning(w10812c648);
        trace.warning(w20812c648);
        h0812c648(self + 20, 42);
    }
}

extern const CHBTraceInfo trace0812c6f8 __asm__("d_09a6ce8c");
extern const char dbg0812c6f8[] __asm__("s_093eefc4");
extern const char w10812c6f8[] __asm__("s_093eefe0");
extern const char w20812c6f8[] __asm__("s_093ef004");
void h0812c6f8(char *, int) __asm__("FUN_0816e074");
void f0812c6f8(char *self) __asm__("FUN_0812c6f8");
void f0812c6f8(char *self)
{
    CHBTrace trace(&trace0812c6f8);
    if (trace.isEnabled(64))
        trace.debug(dbg0812c6f8);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4764);
        (*(void (**)(char *))(*(char **)q + 52))(q);
    } else {
        trace.warning(w10812c6f8);
        trace.warning(w20812c6f8);
        h0812c6f8(self + 20, 43);
    }
}

extern const CHBTraceInfo trace0812dd00 __asm__("d_09a6ce44");
extern const char dbg0812dd00[] __asm__("s_093efa3c");
extern const char w10812dd00[] __asm__("s_093efa58");
extern const char w20812dd00[] __asm__("s_093efa84");
void h0812dd00(char *, int) __asm__("FUN_0816e074");
void f0812dd00(char *self) __asm__("FUN_0812dd00");
void f0812dd00(char *self)
{
    CHBTrace trace(&trace0812dd00);
    if (trace.isEnabled(64))
        trace.debug(dbg0812dd00);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4752);
        (*(void (**)(char *))(*(char **)q + 36))(q);
    } else {
        trace.warning(w10812dd00);
        trace.warning(w20812dd00);
        h0812dd00(self + 20, 59);
    }
}

extern const CHBTraceInfo trace0812ddb0 __asm__("d_09a6ce44");
extern const char dbg0812ddb0[] __asm__("s_093efaa4");
extern const char w10812ddb0[] __asm__("s_093efab8");
extern const char w20812ddb0[] __asm__("s_093efae4");
void h0812ddb0(char *, int) __asm__("FUN_0816e074");
void f0812ddb0(char *self) __asm__("FUN_0812ddb0");
void f0812ddb0(char *self)
{
    CHBTrace trace(&trace0812ddb0);
    if (trace.isEnabled(64))
        trace.debug(dbg0812ddb0);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4752);
        (*(void (**)(char *))(*(char **)q + 20))(q);
    } else {
        trace.warning(w10812ddb0);
        trace.warning(w20812ddb0);
        h0812ddb0(self + 20, 0);
    }
}

extern const CHBTraceInfo trace0812edc0 __asm__("d_09a6ce74");
extern const char dbg0812edc0[] __asm__("s_093f0120");
extern const char w10812edc0[] __asm__("s_093f013c");
extern const char w20812edc0[] __asm__("s_093f0168");
void h0812edc0(char *, int) __asm__("FUN_0816e074");
void f0812edc0(char *self) __asm__("FUN_0812edc0");
void f0812edc0(char *self)
{
    CHBTrace trace(&trace0812edc0);
    if (trace.isEnabled(64))
        trace.debug(dbg0812edc0);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *))(*(char **)q + 24))(q);
    } else {
        trace.warning(w10812edc0);
        trace.warning(w20812edc0);
        h0812edc0(self + 20, 53);
    }
}

extern const CHBTraceInfo trace0812f21c __asm__("d_09a6ce5c");
extern const char dbg0812f21c[] __asm__("s_093f029c");
extern const char w10812f21c[] __asm__("s_093f02c0");
extern const char w20812f21c[] __asm__("s_093f02f0");
void h0812f21c(char *, int) __asm__("FUN_0816e074");
void f0812f21c(char *self) __asm__("FUN_0812f21c");
void f0812f21c(char *self)
{
    CHBTrace trace(&trace0812f21c);
    if (trace.isEnabled(64))
        trace.debug(dbg0812f21c);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *))(*(char **)q + 40))(q);
    } else {
        trace.warning(w10812f21c);
        trace.warning(w20812f21c);
        h0812f21c(self + 20, 72);
    }
}

extern const CHBTraceInfo trace0812f474 __asm__("d_09a6ce5c");
extern const char dbg0812f474[] __asm__("s_093f03f4");
extern const char w10812f474[] __asm__("s_093f040c");
extern const char w20812f474[] __asm__("s_093f0434");
void h0812f474(char *, int) __asm__("FUN_0816e074");
void f0812f474(char *self) __asm__("FUN_0812f474");
void f0812f474(char *self)
{
    CHBTrace trace(&trace0812f474);
    if (trace.isEnabled(64))
        trace.debug(dbg0812f474);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *))(*(char **)q + 52))(q);
    } else {
        trace.warning(w10812f474);
        trace.warning(w20812f474);
        h0812f474(self + 20, 69);
    }
}
