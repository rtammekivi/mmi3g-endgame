/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0950e948");
extern const char msgFail[] __asm__("s_0950e95c");
extern const CHBTraceInfo traceCreate __asm__("d_09cdb670");

struct Obj;

struct Owner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int m_4;
    Obj *m_8;
    Obj *m_12;
    Obj *m_16;
    Obj *m_20;
    Obj *m_24;
};

Obj *create08423274(Owner *self, int a, int b) __asm__("FUN_08423274");
Obj *create084232b4(Owner *self, int c) __asm__("FUN_084232b4");
Obj *create08423314(Owner *self, int c) __asm__("FUN_08423314");
Obj *create08423374(Owner *self, int c) __asm__("FUN_08423374");
Obj *create084233d4(Owner *self, int c) __asm__("FUN_084233d4");

int createAll08423434(Owner *self, int a, int b, int c) __asm__("FUN_08423434");

int createAll08423434(Owner *self, int a, int b, int c)
{
    int result = 0;
    CHBTrace trace(&traceCreate);
    if ((self->m_8 = create08423274(self, a, b)) == 0) {
        hbAssertFailed(64, sourceFile);
        goto fail;
    }
    if ((self->m_12 = create084232b4(self, c)) == 0) {
        hbAssertFailed(67, sourceFile);
        goto fail;
    }
    if ((self->m_16 = create08423314(self, c)) == 0) {
        hbAssertFailed(70, sourceFile);
        goto fail;
    }
    if ((self->m_20 = create08423374(self, c)) == 0) {
        hbAssertFailed(73, sourceFile);
        goto fail;
    }
    if ((self->m_24 = create084233d4(self, c)) == 0) {
        hbAssertFailed(76, sourceFile);
        goto fail;
    }
    result = 1;
    goto done;
fail:
    trace.error(msgFail);
    self->v4();
done:
    return result;
}
