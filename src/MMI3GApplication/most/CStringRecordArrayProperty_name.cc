/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

class CHBStringParameter {
public:
    virtual ~CHBStringParameter();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual const CHBString &value();
};

class CHBParameterList {
public:
    CHBStringParameter *at(int index) __asm__("FUN_0809e138");

private:
    int m_0[5];
};

struct CHBFunctionRecord {
    int m_0[11];
    CHBParameterList m_statusParameters;
};

class CStringRecordArray {
public:
    CHBString name(long long handle) __asm__("FUN_0923b1c8");

private:
    CHBFunctionRecord *find(long long handle) __asm__("FUN_080ad560");
};

CHBString CStringRecordArray::name(long long handle)
{
    CHBString result(0);
    CHBFunctionRecord *record = find(handle);
    if (record)
        result = record->m_statusParameters.at(2)->value();
    return result;
}
