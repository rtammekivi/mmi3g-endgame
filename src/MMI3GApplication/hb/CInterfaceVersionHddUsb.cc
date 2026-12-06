/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionC1Ess=0x08084d62 */

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);

    short major;
    short minor;
    short patch;
};

class C08531ed8 {
public:
    CInterfaceVersion getInterfaceVersion08531ed8() __asm__("FUN_08531ed8");
};

class C08533460 {
public:
    CInterfaceVersion getInterfaceVersion08533460() __asm__("FUN_08533460");
};

class C08533698 {
public:
    CInterfaceVersion getInterfaceVersion08533698() __asm__("FUN_08533698");
};

class C08537528 {
public:
    CInterfaceVersion getInterfaceVersion08537528() __asm__("FUN_08537528");
};

class C0853a56c {
public:
    CInterfaceVersion getInterfaceVersion0853a56c() __asm__("FUN_0853a56c");
};

class C0853c948 {
public:
    CInterfaceVersion getInterfaceVersion0853c948() __asm__("FUN_0853c948");
};

class CSISAccessPresCtrl {
public:
    CInterfaceVersion getInterfaceVersion0853efa0() __asm__("FUN_0853efa0");
};

class C085dfaac {
public:
    CInterfaceVersion getInterfaceVersion085dfaac() __asm__("FUN_085dfaac");
};

class CSPUSBSDCStub {
public:
    CInterfaceVersion getInterfaceVersion089c2050() __asm__("FUN_089c2050");
};

CInterfaceVersion C08531ed8::getInterfaceVersion08531ed8()
{
    return CInterfaceVersion(1, 5);
}

CInterfaceVersion C08533460::getInterfaceVersion08533460()
{
    return CInterfaceVersion(1, 2);
}

CInterfaceVersion C08533698::getInterfaceVersion08533698()
{
    return CInterfaceVersion(1, 2);
}

CInterfaceVersion C08537528::getInterfaceVersion08537528()
{
    return CInterfaceVersion(0, 1);
}

CInterfaceVersion C0853a56c::getInterfaceVersion0853a56c()
{
    return CInterfaceVersion(0, 1);
}

CInterfaceVersion C0853c948::getInterfaceVersion0853c948()
{
    return CInterfaceVersion(1, 2);
}

CInterfaceVersion CSISAccessPresCtrl::getInterfaceVersion0853efa0()
{
    return CInterfaceVersion(0, 1);
}

CInterfaceVersion C085dfaac::getInterfaceVersion085dfaac()
{
    return CInterfaceVersion(1, 0);
}

CInterfaceVersion CSPUSBSDCStub::getInterfaceVersion089c2050()
{
    return CInterfaceVersion(0, 1);
}
