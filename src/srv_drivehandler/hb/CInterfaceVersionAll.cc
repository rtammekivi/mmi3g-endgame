/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN17CInterfaceVersionC1Ess=0x0805b33e */

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);

    short major;
    short minor;
    short patch;
};


class C08062a2c {
public:
    CInterfaceVersion getInterfaceVersion08062a2c() __asm__("FUN_08062a2c");
};

CInterfaceVersion C08062a2c::getInterfaceVersion08062a2c()
{
    return CInterfaceVersion(0, 1);
}

class C0806786c {
public:
    CInterfaceVersion getInterfaceVersion0806786c() __asm__("FUN_0806786c");
};

CInterfaceVersion C0806786c::getInterfaceVersion0806786c()
{
    return CInterfaceVersion(1, 0);
}

class C080687d8 {
public:
    CInterfaceVersion getInterfaceVersion080687d8() __asm__("FUN_080687d8");
};

CInterfaceVersion C080687d8::getInterfaceVersion080687d8()
{
    return CInterfaceVersion(0, 1);
}
