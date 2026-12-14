/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09d834e4");
extern const char *const stateNames[] __asm__("d_099e5928");

struct FSMSub {
    char m_0[40];
    int m_state;
    int m_inAction;
};

typedef void (*VFn)(char *);
typedef void (*VFnA)(char *, int);

class FSMBase {
public:
    void trigger0921ddfc(int a) __asm__("FUN_0921ddfc");
    int isInState(int s) __asm__("FUN_0921d560");

private:
    char m_0[32];
    char *m_32;
    char m_36[124 - 36];
    FSMSub m_sub;
};

extern const char fmt0921ddfc[] __asm__("d_099e5400");
extern const char nameA0921ddfc[] __asm__("d_099e5430");
extern const char nameB0921ddfc[] __asm__("d_099e5430");
extern const char file0921ddfc[] __asm__("d_099e5248");
extern const char ifmt0921ddfc[] __asm__("d_099e52d4");
extern const char cls0921ddfc[] __asm__("d_099e5308");
extern const char notp0921ddfc[] __asm__("d_099e5324");
extern const char fm00921ddfc[] __asm__("d_099e5380");
extern const char nm00921ddfc[] __asm__("d_099e5084");
extern const char stack00921ddfc[] __asm__("d_099e4fb8");
extern const char fm10921ddfc[] __asm__("d_099e5380");
extern const char nm10921ddfc[] __asm__("d_099e4fb8");
extern const char stack10921ddfc[] __asm__("d_099e4fa0");

void FSMBase::trigger0921ddfc(int a)
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0921ddfc, nameA0921ddfc);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1558, file0921ddfc);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0921ddfc, cls0921ddfc, nameB0921ddfc);
        hbErrorMsg(1561, file0921ddfc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(fm00921ddfc, nm00921ddfc, nm00921ddfc, stack00921ddfc);
                (*(VFnA *)(*(char **)m_32 + 64 + 60))(m_32, a);
            } else if (isInState(1)) {
                trace.info(fm10921ddfc, nm10921ddfc, nm10921ddfc, stack10921ddfc);
                (*(VFnA *)(*(char **)m_32 + 64 + 36))(m_32, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0921ddfc, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

