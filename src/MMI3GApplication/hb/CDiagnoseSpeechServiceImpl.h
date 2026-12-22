#pragma interface

#include "CDiagnoseSpeechClientBase.h"

class CHBString;

class C_093d5154 {
public:
    C_093d5154();
    virtual ~C_093d5154();

protected:
    int m_data[4];
};

class CDiagnoseSpeechServiceStub {
public:
    CDiagnoseSpeechServiceStub();
    virtual ~CDiagnoseSpeechServiceStub();
    virtual void vf2_iagnoseSpeechServiceStub() __asm__("FUN_09087768");
    virtual void vf3_iagnoseSpeechServiceStub() __asm__("FUN_09086e30");
    virtual void vf4_iagnoseSpeechServiceStub() = 0;
    virtual void vf5_iagnoseSpeechServiceStub() = 0;
    virtual void vf6_iagnoseSpeechServiceStub() = 0;
    virtual void vf7_iagnoseSpeechServiceStub() = 0;
    virtual void vf8_iagnoseSpeechServiceStub() = 0;
    virtual void vf9_iagnoseSpeechServiceStub() = 0;
    virtual void vf10_iagnoseSpeechServiceStub() = 0;
    virtual void vf11_iagnoseSpeechServiceStub() = 0;
    virtual void vf12_iagnoseSpeechServiceStub() __asm__("FUN_09087538");
    virtual void vf13_iagnoseSpeechServiceStub() __asm__("FUN_090874a4");
    virtual void vf14_iagnoseSpeechServiceStub() __asm__("FUN_090873ec");
    virtual void vf15_iagnoseSpeechServiceStub() __asm__("FUN_09087340");
    virtual void vf16_iagnoseSpeechServiceStub() __asm__("FUN_090872a4");
    virtual void vf17_iagnoseSpeechServiceStub() __asm__("FUN_0908720c");
    virtual void vf18_iagnoseSpeechServiceStub() __asm__("FUN_09087160");
    virtual void vf19_iagnoseSpeechServiceStub() __asm__("FUN_090870c4");
    virtual void vf20_iagnoseSpeechServiceStub() __asm__("FUN_08605984");
    virtual void vf21_iagnoseSpeechServiceStub() __asm__("FUN_08605992");

protected:
    int m_data[26];
};

class C_0954edf8 {
public:
    C_0954edf8();
    virtual ~C_0954edf8();
    virtual void vf2_0954edf8() __asm__("FUN_0852768c");
    virtual void vf3_iagnoseSpeechServiceStub() __asm__("FUN_085271cc");
    virtual void vf4_0954edf8() __asm__("FUN_085240b4");
    virtual void vf5_0954edf8() __asm__("FUN_0852413c");
    virtual void vf6_0954edf8() __asm__("FUN_085241c4");
    virtual void vf7_0954edf8() __asm__("FUN_0852422c");
    virtual void vf8_0954edf8(CHBString &s) __asm__("FUN_08527458");
    virtual void vf9_0954edf8() __asm__("FUN_085273bc");
    virtual void vf10_0954edf8() __asm__("FUN_08158a90");
    virtual void vf11_0954edf8() __asm__("FUN_08158a9e");

protected:
    int m_data[26];
};

class C_095a32cc_264 {
public:
    C_095a32cc_264();
    virtual ~C_095a32cc_264();
    virtual void vf2_095a32cc_264() = 0;

protected:
    int m_data[3];
};

struct M124 {
    M124();
    ~M124();
    int m_d[4];
};

struct M134 {
    M134();
    ~M134();
    char m_d[312];
};

class CDiagnoseSpeechServiceImpl : public C_093d5154, public CDiagnoseSpeechServiceStub, public CDiagnoseSpeechClientBase, public C_0954edf8, public C_095a32cc_264 {
public:
    CDiagnoseSpeechServiceImpl();
    virtual ~CDiagnoseSpeechServiceImpl();
    virtual void vf3_iagnoseSpeechServiceStub() __asm__("FUN_08605adc");
    virtual void vf_08605bac() __asm__("FUN_08605bac");
    virtual void vf4_iagnoseSpeechServiceStub() __asm__("FUN_08605bc8");
    virtual void vf5_iagnoseSpeechServiceStub() __asm__("FUN_08605be4");
    virtual void vf6_iagnoseSpeechServiceStub() __asm__("FUN_08605c00");
    virtual void vf7_iagnoseSpeechServiceStub() __asm__("FUN_08605c1c");
    virtual void vf8_iagnoseSpeechServiceStub() __asm__("FUN_08605c38");
    virtual void vf9_iagnoseSpeechServiceStub() __asm__("FUN_08605c54");
    virtual void vf10_iagnoseSpeechServiceStub() __asm__("FUN_08605c70");
    virtual void vf11_iagnoseSpeechServiceStub() __asm__("FUN_08605c8c");
    virtual int vf3() __asm__("FUN_08606154");
    virtual int vf4() __asm__("FUN_086060a0");
    virtual int vf5() __asm__("FUN_08606000");
    virtual int vf6() __asm__("FUN_086076ec");
    virtual int vf8() __asm__("FUN_08605f48");
    virtual int vf7() __asm__("FUN_08605d1c");
    virtual int vf9() __asm__("FUN_08605da4");
    virtual int vf10() __asm__("FUN_08605dc0");
    virtual int vf11() __asm__("FUN_08605ddc");
    virtual int vf12() __asm__("FUN_08605df8");
    virtual void vf2_095a32cc_264() __asm__("FUN_08605b10");
    virtual void vf4_0954edf8() __asm__("FUN_08605cac");
    virtual void vf5_0954edf8() __asm__("FUN_08606c90");
    virtual void vf6_0954edf8() __asm__("FUN_0860620c");
    virtual void vf7_0954edf8() __asm__("FUN_08605ccc");

private:
    int m_session;
    const char *m_threadName;
    int m_120;
    M124 m_124;
    M134 m_134;
};
