/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CDiagnoseSpeechServiceImplD1Ev=0x08607394 _ZN26CDiagnoseSpeechServiceImplD0Ev=0x086071c0 _ZThn20_N26CDiagnoseSpeechServiceImplD1Ev=0x08607388 _ZThn20_N26CDiagnoseSpeechServiceImplD0Ev=0x086071b4 _ZThn128_N26CDiagnoseSpeechServiceImplD1Ev=0x0860737c _ZThn128_N26CDiagnoseSpeechServiceImplD0Ev=0x086071a8 _ZThn144_N26CDiagnoseSpeechServiceImplD1Ev=0x0860736c _ZThn144_N26CDiagnoseSpeechServiceImplD0Ev=0x08607198 _ZThn156_N26CDiagnoseSpeechServiceImplD1Ev=0x0860735c _ZThn156_N26CDiagnoseSpeechServiceImplD0Ev=0x08607188 _ZThn264_N26CDiagnoseSpeechServiceImplD1Ev=0x0860734c _ZThn264_N26CDiagnoseSpeechServiceImplD0Ev=0x08607178 _ZTV26CDiagnoseSpeechServiceImpl=0x095a32c4 _ZN10C_093d5154D2Ev=0x080753b4 _ZN26CDiagnoseSpeechServiceStubD2Ev=0x09086dc4 _ZN25CDiagnoseSpeechClientBaseD2Ev=0x09082ff0 _ZN10C_0954edf8D2Ev=0x08527160 _ZN14C_095a32cc_264D2Ev=0x08529e04 _ZN4M124D1Ev=0x0804d4b0 _ZN4M134D1Ev=0x08605a30 _ZdlPv=0x0807e414 */
#include "CDiagnoseSpeechServiceImpl.h"

void ctorL(int *l, int v) __asm__("FUN_08078040");
void useL(int o, int *l) __asm__("FUN_085296cc");
void dtorL(int *l) __asm__("FUN_08077774");
void drop(int o) __asm__("FUN_085295a8");
extern int g9a38408 __asm__("d_09a38408");

CDiagnoseSpeechServiceImpl::~CDiagnoseSpeechServiceImpl()
{
    request(0xc0000000, 0);
    request(0xc0000001, 0);
    request(0xc0000002, 0);
    request(0xc0000003, 0);
    request(0xc0000004, 0);
    request(0xc000000c, 0);
    request(0xc0000005, 0);
    request(0xc0000006, 0);
    request(0xc0000007, 0);
    request(0xc0000008, 0);
    int l;
    int o = *(int *)((char *)this + 0x118);
    ctorL(&l, *(int *)((char *)this + 0x11c));
    useL(o, &l);
    dtorL(&l);
    drop(g9a38408);
}
