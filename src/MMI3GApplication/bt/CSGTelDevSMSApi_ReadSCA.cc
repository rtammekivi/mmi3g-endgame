/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10CGcfResultC1Ev=0x084a19f8 _ZN10CGcfResultD1Ev=0x084a1a20 */
#include "CHBString.h"
#include "CHBTrace.h"

class CGcfEnum {
public:
    virtual ~CGcfEnum();

private:
    int m_4[2];
};

class CGcfResult : public CGcfEnum {
public:
    CGcfResult();
    ~CGcfResult();
    int value() const __asm__("FUN_084a1a40");
};

class CGcfMessage {
public:
    int getInt(const char *name, int *value) const __asm__("FUN_08f71190");
    int getString(const char *name, CHBString *value) const __asm__("FUN_08f711dc");
    int getEnum(const char *name, CGcfEnum *value) const __asm__("FUN_08f71230");
};

class CSGTelDevSMSApi {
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
    virtual void Resp_ReadSCA(const CHBString &number, const int &numberType, const int &result, int gcfResult,
                              void *context);

    void HandleResp_ReadSCA(const CGcfMessage *message, int gcfResult, void *context) __asm__("FUN_084a1eec");
};

extern const CHBTraceInfo traceReadSCA __asm__("d_09cddb6c");
extern const char s_0952cf10[] __asm__("s_0952cf10");
extern const char s_0952cf48[] __asm__("s_0952cf48");
extern const char s_0952cf50[] __asm__("s_0952cf50");
extern const char s_0952ce00[] __asm__("s_0952ce00");

void CSGTelDevSMSApi::HandleResp_ReadSCA(const CGcfMessage *message, int gcfResult, void *context)
{
    CHBTrace trace(&traceReadSCA);
    trace.info(s_0952cf10, gcfResult);
    CHBString number;
    int numberType = 0;
    CGcfResult result;
    if (gcfResult == 0) {
        bool ok = true;
        ok = ok && message->getString(s_0952cf48, &number);
        ok = ok && message->getInt(s_0952cf50, &numberType);
        ok = ok && message->getEnum(s_0952ce00, &result);
        if (!ok)
            gcfResult = 1;
    }
    Resp_ReadSCA(number, numberType, result.value(), gcfResult, context);
}
