/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CInterfaceVersionC1Ess=0x08084d62 */
class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);

    short major;
    short minor;
    short patch;
};

class CSPHBluetoothStubVersion {
public:
    CInterfaceVersion getInterfaceVersion() __asm__("FUN_09133f8c");
};

class CSPHBtPresCtrlStubVersion {
public:
    CInterfaceVersion getInterfaceVersion() __asm__("FUN_09138a30");
};

class CSPHBluetoothPrioManagementStubVersion {
public:
    CInterfaceVersion getInterfaceVersion() __asm__("FUN_0913b1bc");
};

class CSGBluetoothStubVersion {
public:
    CInterfaceVersion getInterfaceVersion() __asm__("FUN_08fb0174");
};

class C0897a938 {
public:
    CInterfaceVersion getInterfaceVersion() __asm__("FUN_0897a938");
};

CInterfaceVersion C0897a938::getInterfaceVersion()
{
    return CInterfaceVersion(6, 2);
}

CInterfaceVersion CSPHBluetoothStubVersion::getInterfaceVersion()
{
    return CInterfaceVersion(0, 1);
}

CInterfaceVersion CSPHBtPresCtrlStubVersion::getInterfaceVersion()
{
    return CInterfaceVersion(0, 1);
}

CInterfaceVersion CSPHBluetoothPrioManagementStubVersion::getInterfaceVersion()
{
    return CInterfaceVersion(0, 1);
}

CInterfaceVersion CSGBluetoothStubVersion::getInterfaceVersion()
{
    return CInterfaceVersion(0, 1);
}
