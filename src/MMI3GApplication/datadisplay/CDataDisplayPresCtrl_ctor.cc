/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDFrameInfoC1Ev=0x09170f58 _ZN12CDDFrameInfoD1Ev=0x09171050 _ZN8CDDRangeC1Ev=0x0917112c _ZN8CDDRangeD1Ev=0x0917115c _ZN20CDataDisplayPresCtrlC1Ev=0x088bf16c _ZTV20CDataDisplayPresCtrl=0x09698e30 _ZN8CDDBase0C2Ev=0x08075388 _ZN9CDDBase20C2Ev=0x09171340 _ZN9CDDBaseDCC2Ev=0x09173904 _ZN10CDDBase148C2Ev=0x0808581c _ZN10CDDBase158C2Ev=0x080b44a4 _ZN10CDDBase168C2Ev=0x0919d900 _ZN10CDDBase178C2Ev=0x09162c38 _ZN10CDDBase188C2Ev=0x0876c280 _ZN13CDDNamedValueC1Ev=0x088bc64c _ZN7CDDCellC1Ev=0x088bc664 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListI8CDDOrderEC1Ev=0x088bc9f4 memset=0x0804b7cc _Znwj=0x0807e738 _ZN8CDDTimerC1EP10CDDBase148=0x08094968 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

struct CDDOrder {
    CDDOrder();
    ~CDDOrder() {}
    int m_param;
    int m_order;
};

template <> CHBList<CDDOrder>::CHBList();
template <> CHBList<CDDOrder>::~CHBList();
template <> void CHBList<CDDOrder>::clear() __asm__("FUN_088bfcfc");
template <> CHBList<unsigned char>::CHBList();
template <> CHBList<unsigned char>::~CHBList();
template <> void CHBList<unsigned char>::resize(int n, const unsigned char &fill) __asm__("FUN_08066840");

struct CDDFrameInfo {
    CDDFrameInfo();
    ~CDDFrameInfo();
    char m_pad[32];
};

struct CDDRange {
    CDDRange();
    ~CDDRange();
    int m_a;
    int m_b;
};

class CDDAttribute {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void reset();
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
};

struct CDDNamedValue {
    CDDNamedValue();
    CHBString m_name;
    int m_value;
};

struct CDDCell {
    CDDCell();
    CHBString m_text;
    int m_flag;
};

class CDDBase0 {
public:
    CDDBase0();
    virtual ~CDDBase0();
    char m_pad[16];
};
class CDDBase20 {
public:
    CDDBase20();
    virtual ~CDDBase20();
    virtual void v0();
    virtual void v1();
    virtual void slot4(const int &v) __asm__("FUN_09171b8c");
    virtual void slot5(const CDDFrameInfo &v) __asm__("FUN_09171b30");
    virtual void slot6(int v) __asm__("FUN_09171af4");
    virtual void slot7(int v) __asm__("FUN_09171ab8");
    virtual void slot8(const CDDRange &v) __asm__("FUN_09171a58");
    virtual void slot9(const CDDRange &v) __asm__("FUN_091719f8");
    virtual void slot10(const CDDRange &v) __asm__("FUN_09171998");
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
    CDDBaseDC();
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
    CDDBase148();
    virtual ~CDDBase148();
    virtual void v0();
    char m_pad[12];
};
class CDDBase158 {
public:
    CDDBase158();
    virtual ~CDDBase158();
    virtual void v0();
    char m_pad[12];
};
class CDDBase168 {
public:
    CDDBase168();
    virtual ~CDDBase168();
    virtual void v0();
    char m_pad[12];
};
class CDDBase178 {
public:
    CDDBase178();
    virtual ~CDDBase178();
    virtual void v0();
    char m_pad[12];
};
class CDDBase188 {
public:
    CDDBase188();
    virtual ~CDDBase188();
    virtual void v0();
    char m_pad[12];
};

void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CDDTimer {
public:
    CDDTimer(CDDBase148 *listener);
    char m_pad[16];
};

class CDDOnOffBroker {
public:
    static CDDOnOffBroker *get(const char *name) __asm__("FUN_0919d270");
    void request(int id, CDDBase168 *client) __asm__("FUN_0919d344");
};

class CDDCarServiceBroker {
public:
    static CDDCarServiceBroker *get(const char *name) __asm__("FUN_0916228c");
    void request(int id, CDDBase178 *client) __asm__("FUN_09162360");
};

class CDDOnOffDevBroker {
public:
    static CDDOnOffDevBroker *get(const char *name) __asm__("FUN_0876b654");
    void request(int id, CDDBase188 *client) __asm__("FUN_0876b728");
};

CDDModel *ddCreateModel(int a, CDDBase158 *listener, int b) __asm__("FUN_088bf060");

class CDataDisplayPresCtrl : public CDDBase0, public CDDBase20, public CDDBaseDC, public CDDBase148, public CDDBase158,
                             public CDDBase168, public CDDBase178, public CDDBase188 {
public:
    CDataDisplayPresCtrl();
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
    void processResetMembers() __asm__("FUN_088bfd2c");
    void stopAllTimers() __asm__("FUN_088bd834");

    CDDModel *m_model;
    CDDOnOffBroker *m_onOff;
    CDDCarServiceBroker *m_carService;
    CDDOnOffDevBroker *m_onOffDev;
    int m_1a8;
    int m_fieldStrengthSet;
    int m_1b0;
    CDDNamedValue m_1b4;
    CHBString m_1bc;
    CDDCell m_cells[4];
    CHBString m_fieldStrength;
    int m_1e4;
    CHBList<unsigned char> m_1e8;
    signed char m_1f8;
    CHBString m_1fc;
    CHBString m_200;
    CHBString m_204;
    CHBString m_208;
    int m_20c[4];
    int m_mainState;
    int m_initState;
    char m_224;
    CHBList<CDDOrder> m_queue;
    int m_pending[28];
    CDDTimer *m_timers[4];
    int m_power;
    int m_2c0[4];
    char m_2d0;
    int m_2d4;
    char m_2d8;
    char m_2d9;
    char m_2da;
    char m_2db;
    int m_2dc;
    int m_2e0;
};

extern const CHBTraceInfo traceConstructor __asm__("d_09d0113c");
extern const char s_empty[] __asm__("d_096997b8");
extern const char s_onOffPresCtrl[] __asm__("s_09699aa8");
extern const char s_carServicePresCtrl[] __asm__("s_09699ab8");
extern const char s_onOffDevCtrl[] __asm__("s_09699acc");
extern const char s_sourceFile[] __asm__("s_09698fcc");
extern const char s_ctorFormat[] __asm__("s_09699adc");
extern const char s_buildTime[] __asm__("s_09699b10");
extern const char s_buildDate[] __asm__("s_09699b1c");
extern CHBString g_ddVersion __asm__("d_09d00d30");
extern const CHBTraceInfo traceProcessResetMembers __asm__("d_09d00ec0");
extern const char s_09699c68[] __asm__("s_09699c68");

CDataDisplayPresCtrl::CDataDisplayPresCtrl()
    : m_model(ddCreateModel(1, this, 0)),
      m_onOff(CDDOnOffBroker::get(s_onOffPresCtrl)),
      m_carService(CDDCarServiceBroker::get(s_carServicePresCtrl)),
      m_onOffDev(CDDOnOffDevBroker::get(s_onOffDevCtrl)),
      m_1a8(0),
      m_fieldStrengthSet(0),
      m_1b0(0),
      m_1bc(s_empty),
      m_fieldStrength(s_empty),
      m_1e4(0),
      m_1f8(-1),
      m_1fc(s_empty),
      m_200(s_empty),
      m_204(s_empty),
      m_208(s_empty),
      m_20c(),
      m_mainState(0),
      m_initState(0),
      m_224(0),
      m_pending(),
      m_power(0),
      m_2c0(),
      m_2d0(0),
      m_2d4(1),
      m_2d8(0),
      m_2d9(0),
      m_2da(0),
      m_2db(0),
      m_2dc(0),
      m_2e0(0)
{
    CHBTrace trace(&traceConstructor);
    unsigned char i;
    if (m_onOff == 0)
        hbAssertFailed(280, s_sourceFile);
    if (m_carService == 0)
        hbAssertFailed(281, s_sourceFile);
    if (m_onOffDev == 0)
        hbAssertFailed(282, s_sourceFile);
    m_onOff->request(0xc0000000, this);
    m_carService->request(0xc0000003, this);
    m_onOffDev->request(0xc0000005, this);
    m_1b4.m_name = s_empty;
    m_1b4.m_value = 0;
    m_20c[0] = 0;
    m_20c[1] = 0;
    m_20c[2] = 0;
    m_20c[3] = 0;
    for (i = 0; i < 4; i++)
        m_2c0[i] = 0;
    for (i = 0; i < 4; i++)
        m_timers[i] = new CDDTimer(this);
    for (i = 0; i < 28; i++)
        m_pending[i] = 0;
    slot4(0);
    CDDFrameInfo frame;
    slot5(frame);
    slot6(-1);
    slot7(-1);
    CDDRange range;
    range.m_a = 0;
    range.m_b = 0;
    slot8(range);
    slot9(range);
    slot10(range);
    if (trace.isEnabled(64))
        trace.debug(s_ctorFormat, g_ddVersion.c_str(), s_buildDate, s_buildTime);
}

void CDataDisplayPresCtrl::processResetMembers()
{
    CHBTrace trace(&traceProcessResetMembers);
    unsigned char i;
    trace.warning(s_09699c68);
    slot4(1);
    CDDFrameInfo frame;
    slot5(frame);
    slot6(-1);
    slot7(-1);
    CDDRange range;
    range.m_a = 1;
    range.m_b = 0;
    slot8(range);
    slot9(range);
    slot10(range);
    m_model->attr3e70()->reset();
    m_model->attr3e82()->reset();
    m_model->attr3e96()->reset();
    m_model->attr3eaa()->reset();
    m_model->activeFrame()->reset();
    m_model->attr3ed2()->reset();
    m_model->attr3ee6()->reset();
    m_model->attr3efa()->reset();
    m_model->attr3f0e()->reset();
    m_model->attr3f22()->reset();
    m_model->attr3f36()->reset();
    m_model->attr3f4a()->reset();
    m_model->attr3f5e()->reset();
    m_fieldStrengthSet = 1;
    m_1b0 = 1;
    m_1a8 = 0;
    m_1b4.m_name = s_empty;
    m_1b4.m_value = 0;
    m_1bc = s_empty;
    for (i = 0; i < 4; i++) {
        m_cells[i].m_text = s_empty;
        m_cells[i].m_flag = 0;
    }
    m_fieldStrength = s_empty;
    m_1e4 = 0;
    m_1e8.resize(0, 0);
    m_1f8 = -1;
    m_1fc = s_empty;
    m_200 = s_empty;
    m_204 = s_empty;
    m_208 = s_empty;
    m_20c[0] = 0;
    m_20c[1] = 0;
    m_20c[2] = 0;
    m_20c[3] = 0;
    if (m_mainState > 1)
        m_mainState = 2;
    m_initState = 0;
    m_224 = 0;
    m_queue.clear();
    for (i = 0; i < 28; i++)
        m_pending[i] = 0;
    stopAllTimers();
    m_power = 2;
    m_2d0 = 0;
    m_2d4 = 1;
    m_2d8 = 0;
    m_2d9 = 0;
    m_2dc = 0;
    m_2e0 = 0;
    m_2db = 0;
}
