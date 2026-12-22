/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CDeviceStateC1ERKS_=0x087354f0 _ZN7CFieldAC1Ev=0x08736698 _ZN7CFieldBC1Ev=0x08736778 _ZN7CFieldCC1Ev=0x087367f4 _ZN7CFieldDC1Ev=0x08736b54 _ZN7CFieldEC1Ev=0x08736870 _ZN7CFieldFC1Ev=0x08736958 _ZN7CFieldGC1Ev=0x08732240 _ZN7CFieldHC1Ev=0x08732330 _ZN7CFieldIC1Ev=0x087370b8 _ZN7CFieldJC1Ev=0x08736aec _ZN9CHBBufferC1Ev=0x080642b0 _ZN7CFieldKC1Ev=0x087323d0 _ZN7CFieldLC1Ev=0x087323f0 _ZN7CFieldMC1Ev=0x08732700 _ZN7CFieldNC1Ev=0x08732720 */

class CFieldA {
public:
    CFieldA();
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_087366bc");

private:
    int m_0[4];
};

class CFieldB {
public:
    CFieldB();
    CFieldB &operator=(const CFieldB &other) __asm__("FUN_0873678e");

private:
    int m_0[2];
};

class CFieldC {
public:
    CFieldC();
    CFieldC &operator=(const CFieldC &other) __asm__("FUN_0873680a");

private:
    int m_0[2];
};

class CFieldD {
public:
    CFieldD();
    CFieldD &operator=(const CFieldD &other) __asm__("FUN_08736b74");

private:
    int m_0[4];
};

class CFieldE {
public:
    CFieldE();
    CFieldE &operator=(const CFieldE &other) __asm__("FUN_0873688c");

private:
    int m_0[3];
};

class CFieldF {
public:
    CFieldF();
    CFieldF &operator=(const CFieldF &other) __asm__("FUN_08736984");

private:
    int m_0[10];
};

class CFieldG {
public:
    CFieldG();
    CFieldG &operator=(const CFieldG &other) __asm__("FUN_08732f30");

private:
    int m_0[11];
};

class CFieldH {
public:
    CFieldH();
    CFieldH &operator=(const CFieldH &other) __asm__("FUN_0873307c");

private:
    int m_0[5];
};

class CFieldI {
public:
    CFieldI();
    CFieldI &operator=(const CFieldI &other) __asm__("FUN_087371fc");

private:
    int m_0[22];
};

class CFieldJ {
public:
    CFieldJ();
    CFieldJ &operator=(const CFieldJ &other) __asm__("FUN_08736b08");

private:
    int m_0[3];
};

class CHBBuffer {
public:
    CHBBuffer();
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CFieldK {
public:
    CFieldK();
    CFieldK &operator=(const CFieldK &other) __asm__("FUN_087331cc");

private:
    int m_0[6];
};

class CFieldL {
public:
    CFieldL();
    CFieldL &operator=(const CFieldL &other) __asm__("FUN_08733318");

private:
    int m_0[5];
};

class CFieldM {
public:
    CFieldM();
    CFieldM &operator=(const CFieldM &other) __asm__("FUN_08733468");

private:
    int m_0[7];
};

class CFieldN {
public:
    CFieldN();
    CFieldN &operator=(const CFieldN &other) __asm__("FUN_087335b0");

private:
    int m_0[6];
};

class CDeviceState {
public:
    CDeviceState(const CDeviceState &other);

private:
    CFieldA m_0;
    int m_16;
    CFieldB m_20;
    CFieldC m_28;
    int m_36;
    CFieldD m_40;
    CFieldE m_56;
    int m_68;
    CFieldF m_72;
    CFieldG m_112;
    CFieldH m_156;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    CFieldI m_192;
    CFieldJ m_280;
    int m_292;
    int m_296;
    CHBBuffer m_300;
    int m_316;
    int m_320;
    CFieldK m_324;
    CFieldI m_348;
    int m_436;
    CFieldL m_440;
    CFieldM m_460;
    CFieldN m_488;
    int m_512;
    int m_516;
    CHBBuffer m_520;
};

CDeviceState::CDeviceState(const CDeviceState &other)
{
    *this = other;
}
