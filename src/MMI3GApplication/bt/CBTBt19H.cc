/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t09cdd180 __asm__("d_09cdd180");

typedef void (*FnCb)(void *, const int *);

class CRespObj {
public:
    void resp08491ccc(const int *val, int err) __asm__("FUN_08491ccc");

private:
    char *callbacks() { return (char *)this + 20; }
    char m_0[20];
};

void CRespObj::resp08491ccc(const int *val, int err)
{
    CHBTrace trace(&t09cdd180);
    int code;
    (*(FnCb *)(*(char **)callbacks() + 0x1bc + 12))(callbacks(), &(code = err ? 5 : *val));
}
