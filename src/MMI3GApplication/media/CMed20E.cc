/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo t087a3304 __asm__("d_09cf953c");
extern const char ma087a3304[] __asm__("s_09602c7c");
extern const char mb087a3304[] __asm__("s_09602cb4");

class Peer087a3304 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(CPFolderPath *path);
};

struct Sub087a3304 {
    int update(CPFolderPath *path) __asm__("FUN_08780c34");
};

struct Cls087a3304 {
    void f(CPFolderPath *path) __asm__("FUN_087a3304");
    int check(CPFolderPath *path) __asm__("FUN_087d4db8");
    char m_pad[0x34];
    Peer087a3304 *m_34;
    char m_pad38[0x1e0 - 0x38];
    Sub087a3304 m_1e0;
};

void Cls087a3304::f(CPFolderPath *path)
{
    CHBTrace trace(&t087a3304);
    if (trace.isEnabled(64))
        trace.debug(ma087a3304, path->count(), path->last().m_id);
    m_1e0.update(path);
    if (path->count() == 0 || path->last().m_contentType == 4 || path->last().m_contentType == 6 ||
        path->last().m_contentType == 7 || path->last().m_contentType == 8 || path->last().m_contentType == 9 ||
        path->last().m_contentType == 11) {
        if (check(path))
            trace.info(mb087a3304);
    }
    m_34->v6(path);
}
