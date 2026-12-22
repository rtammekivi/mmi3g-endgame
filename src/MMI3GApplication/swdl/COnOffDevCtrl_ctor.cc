/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13COnOffDevCtrlC1EPvS0_S0_=0x086d0000 _ZTV13COnOffDevCtrl=0x095c91f4 _ZN13COnOffServiceC2Ev=0x080b44a4 _ZN14COnOffListenerC2Ev=0x086daab0 _ZN12COnOffClientC2Ev=0x0808adb8 _ZN13COnOffAdapterC2EPKc=0x08769b10 _ZN12CMostAdapterC2EPKc=0x08dd3444 */
#pragma interface

extern const char s_onOff[] __asm__("s_095c950c");
extern const char s_mostSubSystem[] __asm__("s_095c951c");
class COnOffService;
void *createOnOffTimer(void *factory, COnOffService *service, int) __asm__("FUN_086cfef4");

class COnOffService {
public:
    COnOffService();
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    int m_4[3];
};

class COnOffListener {
public:
    COnOffListener();
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void l22();
    virtual void l23();
    virtual void l24();
    virtual void l25();
    virtual void l26();
    virtual void l27();
    virtual void l28();
    virtual void l29();
};

class COnOffClient {
public:
    COnOffClient();
    virtual void c0();
    virtual void c1();
    virtual void c2();
    int m_4[3];
};

class COnOffRequester {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual void r10();
    virtual void r11();
    virtual void r12();
    virtual void r13();
    virtual void r14();
    virtual void r15();
    virtual void r16();
    virtual void r17();
    virtual void r18();
    virtual void r19();
    virtual void r20();
    virtual void r21();
    virtual void r22();
    virtual void r23();
    virtual void r24();
    virtual void r25();
    virtual void r26();
    virtual void r27();
    virtual void r28();
    virtual void r29();
    virtual void r30();
    virtual void r31();
    virtual void r32();
    virtual void r33();
    virtual void r34();
    virtual void r35();
    virtual void r36();
    virtual void r37();
    virtual void r38();
    virtual void r39();
    virtual void r40();
    virtual void r41();
    virtual void r42();
    virtual void r43();
    virtual void r44();
    virtual void r45();
    virtual void r46();
    virtual void r47();
    virtual void r48();
    int m_4[3];
};

class COnOffAnswers {
public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    int m_4[2];
};

class COnOffAdapter : public COnOffRequester, public COnOffAnswers {
public:
    COnOffAdapter(const char *name);
    void setNotification(unsigned mask, int isSet) __asm__("FUN_08769cf8");
};

class CMostRequester {
public:
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    int m_4[3];
};

class CMostAnswers {
public:
    virtual void n0();
    virtual void n1();
    virtual void n2();
    virtual void n3();
    int m_4[2];
};

class CMostAdapter : public CMostRequester, public CMostAnswers {
public:
    CMostAdapter(const char *name);
    void setNotification(unsigned mask, int isSet) __asm__("FUN_08dd362c");
};

class COnOffDevCtrl : public COnOffService, public COnOffListener, public COnOffClient, public COnOffAdapter, public CMostAdapter {
public:
    COnOffDevCtrl(void *device, void *factory, void *persistence);
    virtual void v0();
    virtual void l0();
    virtual void c0();
    virtual void r0();
    virtual void a0();
    virtual void q0();
    virtual void n0();
    void *m_timer;
    int m_60;
    void *m_device;
    void *m_persistence;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
};

COnOffDevCtrl::COnOffDevCtrl(void *device, void *factory, void *persistence)
    : COnOffAdapter(s_onOff), CMostAdapter(s_mostSubSystem), m_timer(createOnOffTimer(factory, this, 0)), m_60(0),
      m_device(device), m_persistence(persistence), m_6c(0), m_70(0), m_74(1), m_78(0)
{
    COnOffAdapter::setNotification(0xc0000008, 1);
    CMostAdapter::setNotification(0xc0000000, 1);
}
