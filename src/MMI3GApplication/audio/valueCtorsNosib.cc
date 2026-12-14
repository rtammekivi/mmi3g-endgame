/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN12CValueRecordC2Ev=0x091ba4f0 _ZN16CValueRecordReadC1ER12CValueStream=0x091bb818 _ZTV10CValueBase=0x09a31388 _ZN10CValueHeadC1Ev=0x0919edf4 _ZN13CValueMessageC1EPc=0x091a1420 _ZN9CStubBaseC2Ev=0x08075b40 _ZTV9CStubKeyA=0x099a404c _ZN9CStubKeyAC1ERK4Key3=0x090b9940 _ZTV9CStubKeyB=0x099cd238 _ZN9CStubKeyBC1ERK4Key3=0x091181e8 __movstrSI12_i4=0x0804d180 */

struct CValueRecord {
    CValueRecord();
    char m_0[56];
};

struct CValueRecordRead;

struct CValueStream {
    CValueStream &read(CValueRecordRead &r) __asm__("FUN_091bb7ac");
};

struct CValueRecordRead : CValueRecord {
    CValueRecordRead(CValueStream &s);
};

CValueRecordRead::CValueRecordRead(CValueStream &s)
{
    s.read(*this);
}

struct CValueBase {
    CValueBase() {}
    virtual ~CValueBase();
};

struct CValueHead {
    CValueHead();
    char m_0[68];
};

int init091a1308(char *b, void *self) __asm__("FUN_091a1308");

struct CValueMessage {
    CValueMessage(char *b);
    char m_0[8];
    CValueHead m_8;
    CValueBase m_76;
};

CValueMessage::CValueMessage(char *b)
{
    init091a1308(b, this);
}

struct Key3 {
    int a, b, c;
};

struct CStubBase {
    CStubBase();
    virtual ~CStubBase();
    char m_4[16];
};

struct CStubKeyA : CStubBase {
    CStubKeyA(const Key3 &key);
    virtual ~CStubKeyA();
    Key3 m_20;
};

CStubKeyA::CStubKeyA(const Key3 &key) : m_20(key)
{
}

struct CStubKeyB : CStubBase {
    CStubKeyB(const Key3 &key);
    virtual ~CStubKeyB();
    Key3 m_20;
};

CStubKeyB::CStubKeyB(const Key3 &key) : m_20(key)
{
}
