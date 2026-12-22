/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -finline-limit=20000 -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN13CStatusValuesC1ERKS_=0x0871d1b8 _ZN12StatusValueAC1Ev=0x0907abe4 _ZN12StatusValueBC1Ev=0x0907ac46 _ZN12StatusValueCC1Ev=0x0907acbc _ZN12StatusValueDC1Ev=0x0907ad3c _ZN12StatusValueEC1Ev=0x0907a5d0 _ZN12StatusValueFC1Ev=0x0871b9f4 _ZN12StatusValueGC1Ev=0x0871bcb0 _ZN12StatusValueHC1Ev=0x0907a9a8 */

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    char *m_0;
};

class StatusValueA {
public:
    StatusValueA();

private:
    int m_0[5];
};

class StatusValueB {
public:
    StatusValueB();

private:
    int m_0[7];
};

class StatusValueC {
public:
    StatusValueC();

private:
    int m_0[8];
};

class StatusValueD {
public:
    StatusValueD();

private:
    int m_0[3];
};

class StatusValueE {
public:
    StatusValueE();
    StatusValueE &operator=(const StatusValueE &other) __asm__("FUN_0907a6d8");

private:
    int m_0[5];
};

class StatusValueF {
public:
    StatusValueF();
    StatusValueF &operator=(const StatusValueF &other) __asm__("FUN_0871bf3c");

private:
    int m_0[8];
};

class StatusValueG {
public:
    StatusValueG();
    StatusValueG &operator=(const StatusValueG &other) __asm__("FUN_0871c0b8");

private:
    int m_0[6];
};

class StatusValueH {
public:
    StatusValueH();
    StatusValueH &operator=(const StatusValueH &other) __asm__("FUN_0907aaa4");

private:
    int m_0[8];
};

class CStatusValues {
public:
    CStatusValues(const CStatusValues &other);

private:
    int m_0;
    CHBString m_4;
    CHBString m_8;
    StatusValueA m_12;
    StatusValueB m_32;
    StatusValueC m_60;
    StatusValueD m_92;
    StatusValueE m_104;
    StatusValueF m_124;
    StatusValueG m_156;
    StatusValueH m_180;
    int m_212;
    int m_216;
};

CStatusValues::CStatusValues(const CStatusValues &other)
{
    *this = other;
}
