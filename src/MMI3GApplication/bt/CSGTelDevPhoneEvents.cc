/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10CGcfStatusC1Ev=0x084af72c _ZN10CGcfStatusD1Ev=0x084af754 _ZN13CGcfCallClassC1Ev=0x084af774 _ZN13CGcfCallClassD1Ev=0x084af79c _ZN12CGcfClirModeC1Ev=0x084af8cc _ZN12CGcfClirModeD1Ev=0x084ad51c _ZN16CGcfServiceStateC1Ev=0x084affe4 _ZN16CGcfServiceStateD1Ev=0x084b000c _ZN17CGcfServiceActionC1Ev=0x084b002c _ZN17CGcfServiceActionD1Ev=0x084ad450 _ZN17CGcfForwardReasonC1Ev=0x084afb6c _ZN17CGcfForwardReasonD1Ev=0x084ad6b4 */
#include "CHBString.h"
#include "CHBTrace.h"

class CGcfEnum {
public:
    virtual ~CGcfEnum();

private:
    int m_4[2];
};

class CGcfStatus : public CGcfEnum {
public:
    CGcfStatus();
    ~CGcfStatus();
    int value() const __asm__("FUN_084af7bc");
};

class CGcfCallClass : public CGcfEnum {
public:
    CGcfCallClass();
    ~CGcfCallClass();
    int value() const __asm__("FUN_084af7cc");
};

class CGcfClirMode : public CGcfEnum {
public:
    CGcfClirMode();
    ~CGcfClirMode();
    int value() const __asm__("FUN_084af8f4");
};

class CGcfServiceState : public CGcfEnum {
public:
    CGcfServiceState();
    ~CGcfServiceState();
    int value() const __asm__("FUN_084b0054");
};

class CGcfServiceAction : public CGcfEnum {
public:
    CGcfServiceAction();
    ~CGcfServiceAction();
    int value() const __asm__("FUN_084b0064");
};

class CGcfForwardReason : public CGcfEnum {
public:
    CGcfForwardReason();
    ~CGcfForwardReason();
    int value() const __asm__("FUN_084afb94");
};

class CGcfMessage {
public:
    int getInt(const char *name, int *value) const __asm__("FUN_08f71190");
    int getString(const char *name, CHBString *value) const __asm__("FUN_08f711dc");
    int getEnum(const char *name, CGcfEnum *value) const __asm__("FUN_08f71230");
};

class CSGTelDevPhoneApi {
public:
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
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void Evnt_Callwaiting(const int &status, const int &callClass, int error);
    virtual void Evnt_Clir(const int &status, const int &mode, int error);
    virtual void v63();
    virtual void Evnt_Callforward(const int &status, const int &reason, const CHBString &number, const int &type,
                                  const int &callClass, const int &time, int error);
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void Evnt_Suppservice(const int &state, const int &action, int error);

    void HandleEvnt_PhoneEvCallwaiting(const CGcfMessage *message) __asm__("FUN_084af7dc");
    void HandleEvnt_PhoneEvClir(const CGcfMessage *message) __asm__("FUN_084af904");
    void HandleEvnt_PhoneEvCallforward(const CGcfMessage *message) __asm__("FUN_084afba4");
    void HandleEvnt_PhoneEvSuppservice(const CGcfMessage *message) __asm__("FUN_084b0074");
};

extern const CHBTraceInfo traceCallwaiting __asm__("d_09cddd58");
extern const CHBTraceInfo traceClir __asm__("d_09cddd4c");
extern const CHBTraceInfo traceSuppservice __asm__("d_09cddcf8");
extern const CHBTraceInfo traceCallforward __asm__("d_09cddd34");
extern const char s_09533054[] __asm__("s_09533054");
extern const char s_0953244c[] __asm__("s_0953244c");
extern const char s_09533088[] __asm__("s_09533088");
extern const char s_09533090[] __asm__("s_09533090");
extern const char s_09532500[] __asm__("s_09532500");
extern const char s_095331f8[] __asm__("s_095331f8");
extern const char s_0953322c[] __asm__("s_0953322c");
extern const char s_09533234[] __asm__("s_09533234");
extern const char s_09533104[] __asm__("s_09533104");
extern const char s_0953259c[] __asm__("s_0953259c");
extern const char s_09533138[] __asm__("s_09533138");
extern const char s_095330fc[] __asm__("s_095330fc");
extern const char s_09533140[] __asm__("s_09533140");

void CSGTelDevPhoneApi::HandleEvnt_PhoneEvCallwaiting(const CGcfMessage *message)
{
    CHBTrace trace(&traceCallwaiting);
    trace.info(s_09533054);
    int error = 0;
    CGcfStatus first;
    CGcfCallClass second;
    bool ok = true;
    ok = ok && message->getEnum(s_0953244c, &first);
    ok = ok && message->getEnum(s_09533088, &second);
    if (!ok)
        error = 1;
    Evnt_Callwaiting(first.value(), second.value(), error);
}

void CSGTelDevPhoneApi::HandleEvnt_PhoneEvClir(const CGcfMessage *message)
{
    CHBTrace trace(&traceClir);
    trace.info(s_09533090);
    int error = 0;
    CGcfStatus first;
    CGcfClirMode second;
    bool ok = true;
    ok = ok && message->getEnum(s_0953244c, &first);
    ok = ok && message->getEnum(s_09532500, &second);
    if (!ok)
        error = 1;
    Evnt_Clir(first.value(), second.value(), error);
}

void CSGTelDevPhoneApi::HandleEvnt_PhoneEvSuppservice(const CGcfMessage *message)
{
    CHBTrace trace(&traceSuppservice);
    trace.info(s_095331f8);
    int error = 0;
    CGcfServiceState first;
    CGcfServiceAction second;
    bool ok = true;
    ok = ok && message->getEnum(s_0953322c, &first);
    ok = ok && message->getEnum(s_09533234, &second);
    if (!ok)
        error = 1;
    Evnt_Suppservice(first.value(), second.value(), error);
}

void CSGTelDevPhoneApi::HandleEvnt_PhoneEvCallforward(const CGcfMessage *message)
{
    CHBTrace trace(&traceCallforward);
    trace.info(s_09533104);
    int error = 0;
    CGcfStatus status;
    CGcfForwardReason reason;
    CHBString number;
    int type = 0;
    CGcfCallClass callClass;
    int time = 0;
    bool ok = true;
    ok = ok && message->getEnum(s_0953244c, &status);
    ok = ok && message->getEnum(s_0953259c, &reason);
    ok = ok && message->getString(s_09533138, &number);
    ok = ok && message->getInt(s_095330fc, &type);
    ok = ok && message->getEnum(s_09533088, &callClass);
    ok = ok && message->getInt(s_09533140, &time);
    if (!ok)
        error = 1;
    Evnt_Callforward(status.value(), reason.value(), number, type, callClass.value(), time, error);
}
