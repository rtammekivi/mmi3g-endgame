/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV21CSGTextToSpeechDevice=0x09521b94 _ZN13CHBDeviceBaseC2Ev=0x08075388 _ZN25CSGTextToSpeechDeviceStubC2Ev=0x0848dae8 _ZN18CSGTextToSpeechApiC2EP10CBSSClientRK9CHBStringi=0x08487810 _ZN21CSGTextToSpeechDeviceC1Ev=0x08486588 _ZN10CBSSClientC1ERK9CHBStringS2_S2_i=0x08f70834 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo textToSpeechDeviceTrace __asm__("d_09cdcea8");
extern const char nameThread[] __asm__("s_09521cfc");
extern const char nameTextToSpeech[] __asm__("s_09521d20");
extern const char nameApi[] __asm__("s_09521d30");
const char *textToSpeechHost() __asm__("FUN_0897a878");
int textToSpeechPort() __asm__("FUN_0897a88c");

class CBSSClient {
public:
    CBSSClient(const CHBString &thread, const CHBString &name, const CHBString &host, int port);
    void *operator new(unsigned n) throw() __asm__("FUN_0807e738");

private:
    char m_0[0xb8];
};

class CHBDeviceBase {
public:
    CHBDeviceBase();
    virtual ~CHBDeviceBase();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();

private:
    int m_4[4];
};

class CSGTextToSpeechDeviceStub {
public:
    CSGTextToSpeechDeviceStub();
    virtual ~CSGTextToSpeechDeviceStub();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();

    void setSpeaking(const int &value) __asm__("FUN_0848e568");
    void setAvailable(const int &value) __asm__("FUN_0848e530");

private:
    int m_4[30];
};

class CSGTextToSpeechApi {
public:
    CSGTextToSpeechApi(CBSSClient *client, const CHBString &name, int flag);
    virtual ~CSGTextToSpeechApi();

private:
    int m_4[38];
};

class CSGTextToSpeechDevice : public CHBDeviceBase, public CSGTextToSpeechDeviceStub, public CSGTextToSpeechApi {
public:
    CSGTextToSpeechDevice();
    virtual ~CSGTextToSpeechDevice();

private:
    int m_session;
};

CSGTextToSpeechDevice::CSGTextToSpeechDevice()
    : CSGTextToSpeechApi(new CBSSClient(CHBString(nameThread), CHBString(nameTextToSpeech),
                                        CHBString(textToSpeechHost()), textToSpeechPort()),
                         CHBString(nameApi), 1),
      m_session(0)
{
    CHBTrace trace(&textToSpeechDeviceTrace);
    setSpeaking(0);
    setAvailable(0);
    setSpeaking(1);
}
