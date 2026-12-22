/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN26CEngineeringReturnCallbackC1EP30CEngineeringAccessPresCtrlBaseMS0_FvRKxR9CHBStringRKiE=0x08943e8c */
#include "CMUSparePartNumber.h"

extern const char sCpp[] __asm__("s_096e032c");
extern const char sReturnObjectForThisClassIsNot[] __asm__("s_096e0ab4");

void hbAssertFailed(int line, const char *file, const char *message) __asm__("FUN_0807eea8");

struct CHBStringData {
    int refs;
    int capacity;
    int size;
    int length;
};

struct MethodParts {
    int code;
    int delta;
};

typedef void (*Function)(char *object, const EngKey &key, CHBString &value, const int &status);

CEngineeringReturnCallback *createReturnCallback(CEngineeringAccessPresCtrlBase *object, CEngineeringReturnCallback::Method method)
{
    return new CEngineeringReturnCallback(object, method);
}

void CEngineeringReturnCallback::operator()(const EngKey &key, CHBString &value, const int &status)
{
    int code = ((MethodParts *)&m_method)->code;
    Function function;
    if (code & 1)
        function = *(Function *)(*(char **)((char *)m_object + ((MethodParts *)&m_method)->delta) + code - 1);
    else
        function = (Function)code;
    function((char *)m_object + ((MethodParts *)&m_method)->delta, key, value, status);
}

void CEngineeringReturnValue::request()
{
    if (m_callback == 0)
        hbAssertFailed(133, sCpp, sReturnObjectForThisClassIsNot);
    if ((*(CHBStringData **)&m_partNumber)->length && (*(CHBStringData **)&m_hardwareNumber)->length)
        (*m_callback)(0x5002e, m_partNumber, ENG_OK);
    else
        static_cast<CMUSparePartNumber &>(*this).requestNumbers();
}
