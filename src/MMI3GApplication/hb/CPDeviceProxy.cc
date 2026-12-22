/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CPDeviceProxyC1Eii=0x08732740 _ZTV13CPDeviceProxy=0x095d9b2c _ZN12DeviceFieldAC1Ev=0x08736698 _ZN12DeviceFieldBC1Ev=0x08736778 _ZN12DeviceFieldCC1Ev=0x087367f4 _ZN12DeviceFieldDC1Ev=0x08736b54 _ZN12DeviceFieldEC1Ev=0x08736870 _ZN12DeviceFieldFC1Ev=0x08736958 _ZN12DeviceFieldGC1Ev=0x08732240 _ZN12DeviceFieldHC1Ev=0x08732330 _ZN12DeviceFieldIC1Ev=0x087370b8 _ZN12DeviceFieldJC1Ev=0x08736aec _ZN11CHBPairListC1Ev=0x080642b0 _ZN12DeviceFieldKC1Ev=0x087323d0 _ZN12DeviceFieldLC1Ev=0x087323f0 _ZN12DeviceFieldMC1Ev=0x08732700 _ZN12DeviceFieldNC1Ev=0x08732720 _ZN9CHBClientC2EiiiPKvPiS2_=0x080936c8 */

class DeviceFieldA {
public:
    DeviceFieldA();

private:
    int m_0[5];
};

class DeviceFieldB {
public:
    DeviceFieldB();

private:
    int m_0[2];
};

class DeviceFieldC {
public:
    DeviceFieldC();

private:
    int m_0[3];
};

class DeviceFieldD {
public:
    DeviceFieldD();

private:
    int m_0[4];
};

class DeviceFieldE {
public:
    DeviceFieldE();

private:
    int m_0[4];
};

class DeviceFieldF {
public:
    DeviceFieldF();

private:
    int m_0[10];
};

class DeviceFieldG {
public:
    DeviceFieldG();

private:
    int m_0[11];
};

class DeviceFieldH {
public:
    DeviceFieldH();

private:
    int m_0[9];
};

class DeviceFieldI {
public:
    DeviceFieldI();

private:
    int m_0[22];
};

class DeviceFieldJ {
public:
    DeviceFieldJ();

private:
    int m_0[5];
};

class CHBPairList {
public:
    CHBPairList();

private:
    int m_0[4];
};

class DeviceFieldK {
public:
    DeviceFieldK();

private:
    int m_0[6];
};

class DeviceFieldL {
public:
    DeviceFieldL();

private:
    int m_0[5];
};

class DeviceFieldM {
public:
    DeviceFieldM();

private:
    int m_0[7];
};

class DeviceFieldN {
public:
    DeviceFieldN();

private:
    int m_0[8];
};

class CHBClient {
public:
    CHBClient(int address, int context, int count, const void *names, int *first, int *second);
    virtual void v0();

private:
    int m_4[24];
};

class CPDeviceProxy : public CHBClient {
public:
    CPDeviceProxy(int address, int context);
    virtual void v0();

private:
    static const void *names() __asm__("FUN_08732160");

    DeviceFieldA m_100;
    DeviceFieldB m_120;
    DeviceFieldC m_128;
    DeviceFieldD m_140;
    DeviceFieldE m_156;
    DeviceFieldF m_172;
    DeviceFieldG m_212;
    DeviceFieldH m_256;
    DeviceFieldI m_292;
    DeviceFieldJ m_380;
    CHBPairList m_400;
    char m_416[4];
    int m_420;
    char m_424[80];
    int m_504;
    char m_508[40];
    DeviceFieldK m_548;
    DeviceFieldI m_572;
    char m_660[4];
    DeviceFieldL m_664;
    DeviceFieldM m_684;
    DeviceFieldN m_712;
    CHBPairList m_744;
};

CPDeviceProxy::CPDeviceProxy(int address, int context)
    : CHBClient(address, context, 67, names(), &m_420, &m_504)
{
}
