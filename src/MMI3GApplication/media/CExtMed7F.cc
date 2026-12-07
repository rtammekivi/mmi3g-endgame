/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"

extern "C" void *memset(void *, int, unsigned);

struct ExtMed7Sink {
    virtual void v0(int *msg, int status);
    virtual void v1(int *msg, int status);
    virtual void v2(int *msg, int status);
    virtual void v3(int *msg, int status);
    virtual void v4(int *msg, int status);
    virtual void v5(int *msg, int status);
    virtual void v6(int *msg, int status);
    virtual void v7(int *msg, int status);
    virtual void v8(int *msg, int status);
    virtual void v9(int *msg, int status);
    virtual void v10(int *msg, int status);
    virtual void v11(int *msg, int status);
    virtual void v12(int *msg, int status);
    virtual void v13(int *msg, int status);
    virtual void v14(int *msg, int status);
    virtual void v15(int *msg, int status);
    virtual void v16(int *msg, int status);
    virtual void v17(int *msg, int status);
    virtual void v18(int *msg, int status);
    virtual void v19(int *msg, int status);
    virtual void v20(int *msg, int status);
};

extern const char textB085d8600[] __asm__("s_0958e934");
int find085d8600(void *list, int *key) __asm__("FUN_085d7ddc");
int *sub085d8600(void *list, int i) __asm__("FUN_085d6158");
int *item085d8600(int *list, int i) __asm__("FUN_085d58c0");
void copy085d8600(void *self, void *src, int *dst, int n) __asm__("FUN_085d453c");
int len085d8600(int *s) __asm__("FUN_0804cc08");

class ExtMed7Ev {
public:
    void f085d84a0(const unsigned *ev) __asm__("FUN_085d84a0");
    void f085d874c(const unsigned *ev) __asm__("FUN_085d874c");
    void f085d8600(const unsigned *ev) __asm__("FUN_085d8600");
    void f085d887c(const unsigned *ev) __asm__("FUN_085d887c");
    void f085d89c8(const unsigned *ev) __asm__("FUN_085d89c8");
    void f085d8b14(const unsigned *ev) __asm__("FUN_085d8b14");
    void f085d8c60(const unsigned *ev) __asm__("FUN_085d8c60");
    void f085d8dac(const unsigned *ev) __asm__("FUN_085d8dac");

private:
    int m_0;
    int m_4;
    ExtMed7Sink *m_8;
    char m_12[144];
    char m_156[1];
};

extern const CHBTraceInfo trace085d8600 __asm__("d_09ce1abc");
extern const char textA085d8600[] __asm__("s_0958e974");

void ExtMed7Ev::f085d8600(const unsigned *ev)
{
    CHBTrace trace(&trace085d8600);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d8600, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 9, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v19(msg, status);
}

extern const CHBTraceInfo trace085d887c __asm__("d_09ce1ad4");
extern const char textA085d887c[] __asm__("s_0958ea18");

void ExtMed7Ev::f085d887c(const unsigned *ev)
{
    CHBTrace trace(&trace085d887c);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d887c, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 7, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v17(msg, status);
}

extern const CHBTraceInfo trace085d89c8 __asm__("d_09ce1ae0");
extern const char textA085d89c8[] __asm__("s_0958ea68");

void ExtMed7Ev::f085d89c8(const unsigned *ev)
{
    CHBTrace trace(&trace085d89c8);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d89c8, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 6, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v16(msg, status);
}

extern const CHBTraceInfo trace085d8b14 __asm__("d_09ce1aec");
extern const char textA085d8b14[] __asm__("s_0958eab4");

void ExtMed7Ev::f085d8b14(const unsigned *ev)
{
    CHBTrace trace(&trace085d8b14);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d8b14, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 5, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v15(msg, status);
}

extern const CHBTraceInfo trace085d8c60 __asm__("d_09ce1af8");
extern const char textA085d8c60[] __asm__("s_0958eb04");

void ExtMed7Ev::f085d8c60(const unsigned *ev)
{
    CHBTrace trace(&trace085d8c60);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d8c60, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 4, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v14(msg, status);
}

extern const CHBTraceInfo trace085d8dac __asm__("d_09ce1b04");
extern const char textA085d8dac[] __asm__("s_0958eb50");

void ExtMed7Ev::f085d8dac(const unsigned *ev)
{
    CHBTrace trace(&trace085d8dac);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d8dac, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 2, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v13(msg, status);
}

extern const CHBTraceInfo trace085d84a0 __asm__("d_09ce1ab0");
extern const char textA085d84a0[] __asm__("s_0958e8d0");
extern const char textC085d84a0[] __asm__("s_0958e920");

void ExtMed7Ev::f085d84a0(const unsigned *ev)
{
    CHBTrace trace(&trace085d84a0);
    int msg[154];
    int hi;
    int status = 2;
    memset(msg, 0, 616);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d84a0, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 10, msg + 3, 601);
        msg[2] = len085d8600(msg + 3);
        trace.info(textC085d84a0, msg + 3);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v20(msg, status);
}

extern const CHBTraceInfo trace085d874c __asm__("d_09ce1ac8");
extern const char textA085d874c[] __asm__("s_0958e9c4");

void ExtMed7Ev::f085d874c(const unsigned *ev)
{
    CHBTrace trace(&trace085d874c);
    int msg[14];
    int hi;
    int status = 2;
    memset(msg, 0, 56);
    hi = (*ev >> 16) << 16;
    msg[0] = *ev;
    if (trace.isEnabled(64))
        trace.debug(textA085d874c, hi, *ev & 0xffff, *ev);
    if ((msg[0] & 0xffff) != 0) {
        int idx = find085d8600(m_156, &hi);
        int i;
        int *list;
        if (idx != -1) {
            list = sub085d8600(m_156, idx);
            for (i = 0; i < *list; i++) {
                if (msg[0] == item085d8600(list, i)[1])
                    goto found;
            }
        }
        goto warn;
    found:
        copy085d8600(this, item085d8600(list, i) + 8, msg + 3, 41);
        status = 0;
        goto done;
    }
    status = 0;
    goto done;
warn:
    trace.warning(textB085d8600);
done:
    m_8->v18(msg, status);
}
