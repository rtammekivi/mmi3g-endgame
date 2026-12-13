/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CDDEntryListD1Ev=0x088be754 _ZN20CDataDisplayPresCtrlD1Ev=0x088bebe0 _ZN20CDataDisplayPresCtrlD0Ev=0x088be7fc _ZTV20CDataDisplayPresCtrl=0x09698e30 _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN8CDDTimerD1Ev=0x08094ab4 _ZN11CDDTextListD1Ev=0x0808588c _ZN8CDDBase0D2Ev=0x080753b4 _ZN9CDDBase20D2Ev=0x091713bc _ZN9CDDBaseDCD2Ev=0x09173930 _ZN10CDDBase148D2Ev=0x080857fc _ZN10CDDBase158D2Ev=0x080b43a4 _ZN10CDDBase168D2Ev=0x0919d924 _ZN10CDDBase178D2Ev=0x09162c5c _ZN10CDDBase188D2Ev=0x0876c2a4 */
#pragma interface
#include "CHBString.h"

struct CDDEntry {
    ~CDDEntry() {}
    int m_0;
    int m_4;
};

class CDDEntryList {
public:
    ~CDDEntryList();

    int m_0;
    int m_4;
    CDDEntry *m_entries;
    int m_12;
    int m_16;
};

CDDEntryList::~CDDEntryList()
{
    delete[] m_entries;
    m_entries = 0;
}

class CDDTimer {
public:
    ~CDDTimer();
};

class CDDTextList {
public:
    ~CDDTextList();

    char m_pad[16];
};

struct CDDNamedValue {
    CHBString m_name;
    int m_value;
};

class CDDBase0 {
public:
    virtual ~CDDBase0();

    char m_pad[16];
};
class CDDBase20 {
public:
    virtual ~CDDBase20();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    char m_pad[196];
};
class CDDBaseDC {
public:
    virtual ~CDDBaseDC();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char m_pad[104];
};
class CDDBase148 {
public:
    virtual ~CDDBase148();
    virtual void v0();
    char m_pad[12];
};
class CDDBase158 {
public:
    virtual ~CDDBase158();
    virtual void v0();
    char m_pad[12];
};
class CDDBase168 {
public:
    virtual ~CDDBase168();
    virtual void v0();
    char m_pad[12];
};
class CDDBase178 {
public:
    virtual ~CDDBase178();
    virtual void v0();
    char m_pad[12];
};
class CDDBase188 {
public:
    virtual ~CDDBase188();
    virtual void v0();
    char m_pad[12];
};

class CDDAttribute {
public:
    void removeAllListeners() __asm__("FUN_08c5d4d0");
    void removeListener(CDDBase158 *listener) __asm__("FUN_08c6e32c");
};

class CDDModel {
public:
    CDDAttribute *attr3e70() __asm__("FUN_09203e70");
    CDDAttribute *attr3e82() __asm__("FUN_09203e82");
    CDDAttribute *attr3e96() __asm__("FUN_09203e96");
    CDDAttribute *attr3eaa() __asm__("FUN_09203eaa");
    CDDAttribute *activeFrame() __asm__("FUN_09203ebe");
    CDDAttribute *attr3ed2() __asm__("FUN_09203ed2");
    CDDAttribute *attr3ee6() __asm__("FUN_09203ee6");
    CDDAttribute *attr3efa() __asm__("FUN_09203efa");
    CDDAttribute *attr3f0e() __asm__("FUN_09203f0e");
    CDDAttribute *attr3f22() __asm__("FUN_09203f22");
    CDDAttribute *attr3f36() __asm__("FUN_09203f36");
    CDDAttribute *attr3f4a() __asm__("FUN_09203f4a");
    CDDAttribute *attr3f5e() __asm__("FUN_09203f5e");
    CDDAttribute *txBufferFreeElements() __asm__("FUN_09203f72");
    void removeListener(CDDBase158 *listener) __asm__("FUN_08c6f068");
};

class CDDOnOffBroker {
public:
    void cancel(int id, CDDBase168 *client) __asm__("FUN_0919d358");
    static void release(const char *name) __asm__("FUN_0919d2cc");
};

class CDDCarServiceBroker {
public:
    void cancel(int id, CDDBase178 *client) __asm__("FUN_09162374");
    static void release(const char *name) __asm__("FUN_091622e8");
};

class CDDOnOffDevBroker {
public:
    void cancel(int id, CDDBase188 *client) __asm__("FUN_0876b73c");
    static void release(const char *name) __asm__("FUN_0876b6b0");
};

extern const char s_onOffPresCtrl[] __asm__("s_09699aa8");
extern const char s_carServicePresCtrl[] __asm__("s_09699ab8");
extern const char s_onOffDevCtrl[] __asm__("s_09699acc");

class CDataDisplayPresCtrl : public CDDBase0, public CDDBase20, public CDDBaseDC, public CDDBase148, public CDDBase158,
                             public CDDBase168, public CDDBase178, public CDDBase188 {
public:
    virtual ~CDataDisplayPresCtrl();
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    void stopTimer(int id) __asm__("FUN_088bd7cc");

    CDDModel *m_model;
    CDDOnOffBroker *m_onOff;
    CDDCarServiceBroker *m_carService;
    CDDOnOffDevBroker *m_onOffDev;
    char m_pad1a8[0x1b4 - 0x1a8];
    CDDNamedValue m_1b4;
    CHBString m_1bc;
    CDDNamedValue m_1c0[4];
    CHBString m_1e0;
    int m_1e4;
    CDDTextList m_1e8;
    char m_1f8;
    CHBString m_1fc;
    CHBString m_200;
    CHBString m_204;
    CHBString m_208;
    char m_pad20c[0x228 - 0x20c];
    CDDEntryList m_entries;
    char m_pad23c[0x2ac - 0x23c];
    CDDTimer *m_timers[4];
    char m_pad2bc[0x2e4 - 0x2bc];
};

CDataDisplayPresCtrl::~CDataDisplayPresCtrl()
{
    m_model->attr3e70()->removeAllListeners();
    m_model->attr3e82()->removeAllListeners();
    m_model->attr3e96()->removeAllListeners();
    m_model->attr3eaa()->removeAllListeners();
    m_model->attr3e70()->removeListener(this);
    m_model->attr3e82()->removeListener(this);
    m_model->attr3e96()->removeListener(this);
    m_model->attr3eaa()->removeListener(this);
    m_model->activeFrame()->removeListener(this);
    m_model->attr3ed2()->removeListener(this);
    m_model->attr3ee6()->removeListener(this);
    m_model->attr3efa()->removeListener(this);
    m_model->attr3f0e()->removeListener(this);
    m_model->attr3f22()->removeListener(this);
    m_model->attr3f36()->removeListener(this);
    m_model->attr3f4a()->removeListener(this);
    m_model->attr3f5e()->removeListener(this);
    m_model->txBufferFreeElements()->removeListener(this);
    m_model->removeListener(this);
    m_onOff->cancel(0xc0000000, this);
    m_carService->cancel(0xc0000003, this);
    m_onOffDev->cancel(0xc0000005, this);
    CDDOnOffBroker::release(s_onOffPresCtrl);
    CDDCarServiceBroker::release(s_carServicePresCtrl);
    CDDOnOffDevBroker::release(s_onOffDevCtrl);
    for (int i = 0; i < 4; i++) {
        if (m_timers[i] != 0) {
            stopTimer(i);
            delete m_timers[i];
        }
    }
}
