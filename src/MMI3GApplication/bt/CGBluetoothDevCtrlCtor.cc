/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CGBluetoothDevCtrlBaseC2Ev=0x08075388 _ZN22CGBluetoothDevCtrlBaseD2Ev=0x080753b4 _ZN27CGBluetoothDevCtrlProxyBaseC2Ev=0x08fb08d0 _ZN27CGBluetoothDevCtrlProxyBaseD2Ev=0x08fb0828 _ZN26CGBluetoothDevCtrlSinkBaseC2Ev=0x08f8cfa0 _ZN26CGBluetoothDevCtrlSinkBaseD2Ev=0x08f8cfb8 _ZN23CGBluetoothDevCtrlValueC1Ev=0x08f6e750 _ZN23CGBluetoothDevCtrlValueD1Ev=0x08f6e730 _ZN22CGBluetoothDevCtrlImplC2Ei=0x08f855c4 _ZN22CGBluetoothDevCtrlImplD2Ev=0x08f85688 _ZThn340_N22CGBluetoothDevCtrlImplD1Ev=0x08f85724 _ZThn20_N22CGBluetoothDevCtrlImplD1Ev=0x08f85734 _ZN22CGBluetoothDevCtrlImplD1Ev=0x08f85740 _ZThn340_N22CGBluetoothDevCtrlImplD0Ev=0x08f857dc _ZThn20_N22CGBluetoothDevCtrlImplD0Ev=0x08f857ec _ZN22CGBluetoothDevCtrlImplD0Ev=0x08f857f8 _ZTV22CGBluetoothDevCtrlImpl=0x09938b2c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CGBluetoothDevCtrlClass.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09d76b84");
extern int devCtrlInstances __asm__("d_09d76b90");
extern const char msgDevCtrlCtor[] __asm__("s_09938e30");
extern const char msgDevCtrlDtor[] __asm__("s_09938e5c");

CGBluetoothDevCtrlImpl::CGBluetoothDevCtrlImpl(int a)
    : m_158(a), m_15c(0), m_160(0), m_164(0), m_168(0), m_16c(0), m_170(0), m_174(0), m_178(0), m_17c(0)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrlCtor);
    devCtrlInstances = 42;
}

CGBluetoothDevCtrlImpl::~CGBluetoothDevCtrlImpl()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrlDtor);
}
