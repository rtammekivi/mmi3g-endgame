/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace08832e5c __asm__("d_09cfd274");
extern const char msg08832e5c[] __asm__("s_09661490");
extern const CHBTraceInfo trace08830c60 __asm__("d_09cfd0c4");
extern const char msgA08830c60[] __asm__("s_096603f4");
extern const char msgB08830c60[] __asm__("s_09660424");
void fn08830c60(void *o, int a, int b) __asm__("FUN_08094afc");
typedef void (*VFn)(void *);

struct Tail1fc {
    char m_0[48];
    int m_30;
    int m_34;
    int m_38;
};

class CBthsHmiCtrl {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class CBthsSMS18 {
public:
    int f08832e5c(const char *s) __asm__("FUN_08832e5c");
    void f08830c60(int a) __asm__("FUN_08830c60");

private:
    char m_0[20];
    char m_14[44];
    int m_64[3];
    CBthsHmiCtrl *m_hmi;
    char m_50[0x1b0 - 0x50];
    char m_1b0[0x4c];
    Tail1fc m_1fc;
};

int fwd3x(void *self, const CHBString &s) __asm__("FUN_0883222c");

int CBthsSMS18::f08832e5c(const char *s)
{
    CHBTrace trace(&trace08832e5c);
    if (trace.isEnabled(64))
        trace.debug(msg08832e5c, m_hmi->bthsId());
    CHBString copy(s);
    fwd3x(m_14, copy);
    return 1;
}

void CBthsSMS18::f08830c60(int a)
{
    CHBTrace trace(&trace08830c60);
    trace.info(msgA08830c60, a);
    m_1fc.m_30 = 1;
    if (a == 0 || m_1fc.m_38 != 0) {
        (*(VFn *)(*(char **)this + 124 + 20))(this);
    } else {
        trace.info(msgB08830c60);
        fn08830c60(m_1b0, 0x5dc, 1);
    }
}
