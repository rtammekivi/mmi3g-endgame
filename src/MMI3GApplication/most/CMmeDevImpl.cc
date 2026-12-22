/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV11CMmeDevImpl=0x095da838 _ZN11CMmeDevImplC1Ei=0x0873aec0 _ZN11CMmeDevBaseC2Ei=0x08fe63d0 _ZN14CMmeDevBase364C2Ev=0x08fd1e08 _ZN14CMmeDevBase472C2Ev=0x0907f85c _ZN18CDTCPCommunicationC1EP11CMmeDevImplP12CAudioDevice=0x0873dd98 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 */

class CMostProperty {
public:
    int send() __asm__("FUN_08099b1a");
};

class CMuteProperty : public CMostProperty {
public:
    int setDelay(int delay) __asm__("FUN_08756128");
};

class CSourceProperty : public CMostProperty {
public:
    int setSource(int source) __asm__("FUN_08755eec");
    int setActive(int active) __asm__("FUN_08755f44");
    int setState(int state) __asm__("FUN_08755f9c");
};

class CListProperty : public CMostProperty {
public:
    void resize(int count) __asm__("FUN_08c736dc");
};

class CSinkListProperty : public CListProperty {
public:
    int setAt(int index, int value) __asm__("FUN_08758468");
};

class CSourceListProperty : public CListProperty {
public:
    int setAt(int index, int value) __asm__("FUN_08758398");
};

struct CAudioDevice {
    char m_0[9164];
    CSourceProperty m_9164;
    char m_9165[403];
    CMuteProperty m_9568;
    char m_9569[5555];
    CSinkListProperty m_15124;
    char m_15125[603];
    CSourceListProperty m_15728;
};

class CMmeDevRoot0 {
public:
    virtual ~CMmeDevRoot0();
    virtual void r0_0();
    virtual void r0_1();
    virtual void r0_2();
    virtual void r0_3();
    virtual void r0_4();
    virtual void r0_5();
    virtual void r0_6();
    virtual void r0_7();

private:
    int m_4[4];
};

class CMmeDevRoot20 {
public:
    virtual void r20_0();
    virtual void r20_1();
    virtual void r20_2();
    virtual void r20_3();
    virtual void r20_4();
    virtual void r20_5();

private:
    int m_4[26];
};

class CMmeDevRoot128 {
public:
    virtual void r128_0();
    virtual void r128_1();
    virtual void r128_2();
    virtual void r128_3();
    virtual void r128_4();
    virtual void r128_5();
    virtual void r128_6();
    virtual void r128_7();
    virtual void r128_8();
    virtual void r128_9();
    virtual void r128_10();
    virtual void r128_11();
    virtual void r128_12();
    virtual void r128_13();
    virtual void r128_14();
    virtual void r128_15();
    virtual void r128_16();
    virtual void r128_17();
    virtual void r128_18();
    virtual void r128_19();
    virtual void r128_20();
    virtual void r128_21();
    virtual void r128_22();
    virtual void r128_23();
    virtual void r128_24();
    virtual void r128_25();
    virtual void r128_26();

protected:
    int m_4[4];
    CAudioDevice *m_20;
};

class CMmeDevRoot152 {
public:
    virtual void r152_0();
    virtual void r152_1();
    virtual void r152_2();
    virtual void r152_3();
    virtual void r152_4();
    virtual void r152_5();
    virtual void r152_6();
    virtual void r152_7();
    virtual void r152_8();
    virtual void r152_9();
    virtual void r152_10();
    virtual void r152_11();
    virtual void r152_12();
    virtual void r152_13();
    virtual void r152_14();
    virtual void r152_15();

private:
    int m_4[3];
};

class CMmeDevRoot168 {
public:
    virtual void r168_0();
    virtual void r168_1();
    virtual void r168_2();
    virtual void r168_3();

private:
    int m_4[48];
};

class CMmeDevBase : public CMmeDevRoot0, public CMmeDevRoot20, public CMmeDevRoot128, public CMmeDevRoot152, public CMmeDevRoot168 {
public:
    CMmeDevBase(int instance);
    virtual ~CMmeDevBase();
};

class CMmeDevRoot364 {
public:
    virtual void r364_0();
    virtual void r364_1();
    virtual void r364_2();
    virtual void r364_3();
    virtual void r364_4();
    virtual void r364_5();
    virtual void r364_6();
    virtual void r364_7();
    virtual void r364_8();
    virtual void r364_9();
    virtual void r364_10();
    virtual void r364_11();
    virtual void r364_12();
    virtual void r364_13();
    virtual void r364_14();
    virtual void r364_15();

private:
    int m_4[26];
};

class CMmeDevBase364 : public CMmeDevRoot364 {
public:
    CMmeDevBase364();
    ~CMmeDevBase364();
};

class CMmeDevRoot472 {
public:
    virtual void r472_0();
    virtual void r472_1();
    virtual void r472_2();
    virtual void r472_3();
    virtual void r472_4();
    virtual void r472_5();
    virtual void r472_6();
    virtual void r472_7();

private:
    int m_4[28];
};

class CMmeDevBase472 : public CMmeDevRoot472 {
public:
    CMmeDevBase472();
    ~CMmeDevBase472();
};

class CSinkNames {
public:
    CSinkNames(const CSinkNames &other);

private:
    int m_0[8];
};

class CMmeDevImpl;

class CDTCPCommunication {
public:
    CDTCPCommunication(CMmeDevImpl *owner, CAudioDevice *device);

private:
    int m_0[42];
};

class CHBMemoryStream {
public:
    CHBMemoryStream();

private:
    int m_0[6];
};

CSinkNames createSinkNames(int instance) __asm__("FUN_0873bff8");

class CMmeDevImpl : public CMmeDevBase, public CMmeDevBase364, public CMmeDevBase472 {
public:
    CMmeDevImpl(int instance);
    virtual void c_0();
    virtual ~CMmeDevImpl();

private:
    unsigned char m_588;
    unsigned char m_589;
    int m_592;
    CAudioDevice *m_596;
    CSinkNames m_600;
    CDTCPCommunication m_632;
    CHBMemoryStream m_800;
    CHBMemoryStream m_824;
};

CMmeDevImpl::CMmeDevImpl(int instance)
    : CMmeDevBase(instance), m_588(0), m_589(0), m_592(0), m_596(CMmeDevRoot128::m_20), m_600(createSinkNames(instance)), m_632(this, m_596)
{
    CMuteProperty &mute = m_596->m_9568;
    mute.setDelay(70);
    mute.send();
    CSourceProperty &source = m_596->m_9164;
    source.setSource(0);
    source.setActive(1);
    source.setState(0);
    source.send();
    CSinkListProperty &sinks = m_596->m_15124;
    sinks.resize(4);
    sinks.setAt(0, 0);
    sinks.setAt(1, 0);
    sinks.setAt(2, 1);
    sinks.setAt(3, 1);
    sinks.send();
    CSourceListProperty &sources = m_596->m_15728;
    sources.resize(6);
    sources.setAt(0, 0);
    sources.setAt(1, 0);
    sources.setAt(2, 0);
    sources.setAt(3, 0);
    sources.setAt(4, 0);
    sources.setAt(5, 0);
    sources.send();
}
