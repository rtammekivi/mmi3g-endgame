/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Ret {
    int m_w[3];
};

struct RetObj {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual Ret s3();
};

RetObj *at8483714(int, int) __asm__("FUN_08483714");
Ret get0848374c(int self, int i) __asm__("FUN_0848374c");
Ret get0848374c(int self, int i)
{
    return at8483714(self + 4, i)->s3();
}

const Ret *at8482ab8(int, int) __asm__("FUN_08482ab8");
void cp8482a5c(Ret *, const Ret *) __asm__("FUN_08482a5c");
Ret get08483864(int self, int i) __asm__("FUN_08483864");
Ret get08483864(int self, int i)
{
    Ret r;
    cp8482a5c(&r, at8482ab8(self + 4, i));
    return r;
}

RetObj *at84a4f48(int, int) __asm__("FUN_084a4f48");
Ret get084a4f80(int self, int i) __asm__("FUN_084a4f80");
Ret get084a4f80(int self, int i)
{
    return at84a4f48(self + 4, i)->s3();
}

const Ret *at84a331c(int, int) __asm__("FUN_084a331c");
void cp84a32ec(Ret *, const Ret *) __asm__("FUN_084a32ec");
Ret get084a504c(int self, int i) __asm__("FUN_084a504c");
Ret get084a504c(int self, int i)
{
    Ret r;
    cp84a32ec(&r, at84a331c(self + 4, i));
    return r;
}

RetObj *at84a5090(int, int) __asm__("FUN_084a5090");
Ret get084a50c8(int self, int i) __asm__("FUN_084a50c8");
Ret get084a50c8(int self, int i)
{
    return at84a5090(self + 4, i)->s3();
}

const Ret *at84a3124(int, int) __asm__("FUN_084a3124");
void cp84a30f4(Ret *, const Ret *) __asm__("FUN_084a30f4");
Ret get084a5194(int self, int i) __asm__("FUN_084a5194");
Ret get084a5194(int self, int i)
{
    Ret r;
    cp84a30f4(&r, at84a3124(self + 4, i));
    return r;
}

RetObj *at84a51d8(int, int) __asm__("FUN_084a51d8");
Ret get084a5210(int self, int i) __asm__("FUN_084a5210");
Ret get084a5210(int self, int i)
{
    return at84a51d8(self + 4, i)->s3();
}

const Ret *at84a2f08(int, int) __asm__("FUN_084a2f08");
void cp84a2ed8(Ret *, const Ret *) __asm__("FUN_084a2ed8");
Ret get084a5328(int self, int i) __asm__("FUN_084a5328");
Ret get084a5328(int self, int i)
{
    Ret r;
    cp84a2ed8(&r, at84a2f08(self + 4, i));
    return r;
}

RetObj *at84b7b14(int, int) __asm__("FUN_084b7b14");
Ret get084b7b4c(int self, int i) __asm__("FUN_084b7b4c");
Ret get084b7b4c(int self, int i)
{
    return at84b7b14(self + 4, i)->s3();
}

const Ret *at84b7c64(int, int) __asm__("FUN_084b7c64");
void cp84b3ea8(Ret *, const Ret *) __asm__("FUN_084b3ea8");
Ret get084b7c9c(int self, int i) __asm__("FUN_084b7c9c");
Ret get084b7c9c(int self, int i)
{
    Ret r;
    cp84b3ea8(&r, at84b7c64(self + 4, i));
    return r;
}

RetObj *at84b7ce0(int, int) __asm__("FUN_084b7ce0");
Ret get084b7d18(int self, int i) __asm__("FUN_084b7d18");
Ret get084b7d18(int self, int i)
{
    return at84b7ce0(self + 4, i)->s3();
}

const Ret *at84b3ed8(int, int) __asm__("FUN_084b3ed8");
void cp84b3e68(Ret *, const Ret *) __asm__("FUN_084b3e68");
Ret get084b7de4(int self, int i) __asm__("FUN_084b7de4");
Ret get084b7de4(int self, int i)
{
    Ret r;
    cp84b3e68(&r, at84b3ed8(self + 4, i));
    return r;
}

RetObj *at84b7e28(int, int) __asm__("FUN_084b7e28");
Ret get084b7e60(int self, int i) __asm__("FUN_084b7e60");
Ret get084b7e60(int self, int i)
{
    return at84b7e28(self + 4, i)->s3();
}

const Ret *at84b3ff0(int, int) __asm__("FUN_084b3ff0");
void cp84b3c68(Ret *, const Ret *) __asm__("FUN_084b3c68");
Ret get084b7f2c(int self, int i) __asm__("FUN_084b7f2c");
Ret get084b7f2c(int self, int i)
{
    Ret r;
    cp84b3c68(&r, at84b3ff0(self + 4, i));
    return r;
}

RetObj *at84b7f70(int, int) __asm__("FUN_084b7f70");
Ret get084b7fa8(int self, int i) __asm__("FUN_084b7fa8");
Ret get084b7fa8(int self, int i)
{
    return at84b7f70(self + 4, i)->s3();
}

const Ret *at84b3fb8(int, int) __asm__("FUN_084b3fb8");
void cp84b3ab8(Ret *, const Ret *) __asm__("FUN_084b3ab8");
Ret get084b8074(int self, int i) __asm__("FUN_084b8074");
Ret get084b8074(int self, int i)
{
    Ret r;
    cp84b3ab8(&r, at84b3fb8(self + 4, i));
    return r;
}

RetObj *at84b80b8(int, int) __asm__("FUN_084b80b8");
Ret get084b80f0(int self, int i) __asm__("FUN_084b80f0");
Ret get084b80f0(int self, int i)
{
    return at84b80b8(self + 4, i)->s3();
}

const Ret *at84b3f80(int, int) __asm__("FUN_084b3f80");
void cp84b3908(Ret *, const Ret *) __asm__("FUN_084b3908");
Ret get084b81bc(int self, int i) __asm__("FUN_084b81bc");
Ret get084b81bc(int self, int i)
{
    Ret r;
    cp84b3908(&r, at84b3f80(self + 4, i));
    return r;
}

RetObj *at84b8200(int, int) __asm__("FUN_084b8200");
Ret get084b8238(int self, int i) __asm__("FUN_084b8238");
Ret get084b8238(int self, int i)
{
    return at84b8200(self + 4, i)->s3();
}

const Ret *at84b3f48(int, int) __asm__("FUN_084b3f48");
void cp84b3758(Ret *, const Ret *) __asm__("FUN_084b3758");
Ret get084b8304(int self, int i) __asm__("FUN_084b8304");
Ret get084b8304(int self, int i)
{
    Ret r;
    cp84b3758(&r, at84b3f48(self + 4, i));
    return r;
}

RetObj *at84b8348(int, int) __asm__("FUN_084b8348");
Ret get084b8380(int self, int i) __asm__("FUN_084b8380");
Ret get084b8380(int self, int i)
{
    return at84b8348(self + 4, i)->s3();
}

const Ret *at84b3f10(int, int) __asm__("FUN_084b3f10");
void cp84b35a8(Ret *, const Ret *) __asm__("FUN_084b35a8");
Ret get084b844c(int self, int i) __asm__("FUN_084b844c");
Ret get084b844c(int self, int i)
{
    Ret r;
    cp84b35a8(&r, at84b3f10(self + 4, i));
    return r;
}

RetObj *at84b8490(int, int) __asm__("FUN_084b8490");
Ret get084b84c8(int self, int i) __asm__("FUN_084b84c8");
Ret get084b84c8(int self, int i)
{
    return at84b8490(self + 4, i)->s3();
}

const Ret *at84b405c(int, int) __asm__("FUN_084b405c");
void cp84b33e8(Ret *, const Ret *) __asm__("FUN_084b33e8");
Ret get084b8594(int self, int i) __asm__("FUN_084b8594");
Ret get084b8594(int self, int i)
{
    Ret r;
    cp84b33e8(&r, at84b405c(self + 4, i));
    return r;
}

RetObj *at84c0bb0(int, int) __asm__("FUN_084c0bb0");
Ret get084c0be8(int self, int i) __asm__("FUN_084c0be8");
Ret get084c0be8(int self, int i)
{
    return at84c0bb0(self + 4, i)->s3();
}

const Ret *at84bf104(int, int) __asm__("FUN_084bf104");
void cp84bf08c(Ret *, const Ret *) __asm__("FUN_084bf08c");
Ret get084c0cb4(int self, int i) __asm__("FUN_084c0cb4");
Ret get084c0cb4(int self, int i)
{
    Ret r;
    cp84bf08c(&r, at84bf104(self + 4, i));
    return r;
}

RetObj *at84c0cf8(int, int) __asm__("FUN_084c0cf8");
Ret get084c0d30(int self, int i) __asm__("FUN_084c0d30");
Ret get084c0d30(int self, int i)
{
    return at84c0cf8(self + 4, i)->s3();
}

const Ret *at84bf0bc(int, int) __asm__("FUN_084bf0bc");
void cp84bf05c(Ret *, const Ret *) __asm__("FUN_084bf05c");
Ret get084c0dfc(int self, int i) __asm__("FUN_084c0dfc");
Ret get084c0dfc(int self, int i)
{
    Ret r;
    cp84bf05c(&r, at84bf0bc(self + 4, i));
    return r;
}

RetObj *at84c0e40(int, int) __asm__("FUN_084c0e40");
Ret get084c0e78(int self, int i) __asm__("FUN_084c0e78");
Ret get084c0e78(int self, int i)
{
    return at84c0e40(self + 4, i)->s3();
}

const Ret *at84bee70(int, int) __asm__("FUN_084bee70");
void cp84bee40(Ret *, const Ret *) __asm__("FUN_084bee40");
Ret get084c0f90(int self, int i) __asm__("FUN_084c0f90");
Ret get084c0f90(int self, int i)
{
    Ret r;
    cp84bee40(&r, at84bee70(self + 4, i));
    return r;
}
