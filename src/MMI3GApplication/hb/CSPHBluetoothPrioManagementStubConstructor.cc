/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZN31CSPHBluetoothPrioManagementStubC1Ev=0x0913b360 _ZTV31CSPHBluetoothPrioManagementStub=0x099d3008 _ZN14SBTPrioDevicesC1Ev=0x0913b1a4 */
#include "CHBString.h"

extern const char s_bluetoothPrioManagement[] __asm__("s_099d3044");

class CHBStubBase {
public:
    CHBStubBase(const char *name, int version);
    virtual void v0();
    char m_4[104];
};

struct SBTPrioDevices {
    SBTPrioDevices();
    int m_0[5];
};

struct BluetoothPrioManagementAttributes {
    int m_0;
    CHBString m_4;
    int m_8;
    SBTPrioDevices m_12;
};

class CSPHBluetoothPrioManagementStub : public CHBStubBase {
public:
    CSPHBluetoothPrioManagementStub();
    virtual void v0();

private:
    BluetoothPrioManagementAttributes m_attributes;
    int m_states[5];
};

CSPHBluetoothPrioManagementStub::CSPHBluetoothPrioManagementStub() : CHBStubBase(s_bluetoothPrioManagement, 7)
{
    m_states[0] = 0;
    m_states[1] = 0;
    m_states[2] = 0;
    m_states[3] = 0;
    m_states[4] = 0;
}
