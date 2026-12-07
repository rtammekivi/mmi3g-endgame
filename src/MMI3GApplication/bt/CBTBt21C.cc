/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CBSSMessageC1EP15CSGBluetoothApi13CBSSMessageId=0x0848227c _ZN13CArg_08483174C1ERKi=0x08483174 _ZN13CArg_08483174D1Ev=0x084828e0 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGBluetoothApi.h"

class CArg_08483174 {
public:
    CArg_08483174(const int &v);
    ~CArg_08483174();

private:
    int m_0[11];
};

extern const CHBTraceInfo traceEnabledServicesSet __asm__("d_09cdca10");
extern const char msgEnabledServicesSet[] __asm__("s_0951fc10");
extern const CBSSMessageId idEnabledServicesSet __asm__("d_0951fc44");
extern const char nameEnabledServicesSet[] __asm__("s_0951fc4c");
extern const char argEnableList[] __asm__("s_0951fc04");
extern const char argServiceList[] __asm__("s_0951f820");

int CSGBluetoothApi::Call_BSS_GAP_EnabledServicesSet(const int &a, const int &b, int c)
{
    CHBTrace trace(&traceEnabledServicesSet);
    trace.info(msgEnabledServicesSet);
    CBSSMessage msg(this, idEnabledServicesSet);
    CBSSHandle *handle = lookup(nameEnabledServicesSet);
    if (handle != 0) {
        CArg_08483174 arg(a);
        int ok = 0;
        if (handle->checkObjB(argEnableList, &arg))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkObjC(argServiceList, &b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}
