/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CHBParameterRecordC1Ev=0x080a17bc _ZN18CHBParameterRecordD1Ev=0x080a17d8 */
#include "../most/CHBLogFuncPropDynamicArrayOfRecord.h"

class CDABAttributeParameter : public CHBParameter {
public:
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual int bit(int position);
    virtual void vf68();
    virtual int byteValue();
};

class CDABAudioComponentAttribute : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABAudioComponentAttribute();
    int isPrimary(int index) __asm__("FUN_091fb1e0");
};

class CDABCurrentComponentAttribute : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABCurrentComponentAttribute();
    int isPrimary(unsigned short tag) __asm__("FUN_091f9e18");
};

class CDABUserApplicationAttribute : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABUserApplicationAttribute();
    int dataMode(int index) __asm__("FUN_091fd6f0");
};

class CDABAnnouncementAttribute : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABAnnouncementAttribute();
    int isActive(unsigned short tag) __asm__("FUN_091fda8c");
};

int CDABAudioComponentAttribute::isPrimary(int index)
{
    int primary = 0;
    CDABAttributeParameter *flags = static_cast<CDABAttributeParameter *>(parameterAt(index, 9));
    if (flags)
        primary = flags->bit(0);
    return primary;
}

int CDABCurrentComponentAttribute::isPrimary(unsigned short tag)
{
    int primary = 0;
    CDABAttributeParameter *flags = static_cast<CDABAttributeParameter *>(parameter(tag, 9));
    if (flags)
        primary = flags->bit(0);
    return primary;
}

int CDABUserApplicationAttribute::dataMode(int index)
{
    int mode = 0;
    CHBParameterRecord record;
    CDABAttributeParameter *value = static_cast<CDABAttributeParameter *>(parameterAt(index, 14));
    if (value)
        mode = value->byteValue();
    return mode;
}

int CDABAnnouncementAttribute::isActive(unsigned short tag)
{
    int active = 0;
    CHBParameterRecord record;
    CDABAttributeParameter *value = static_cast<CDABAttributeParameter *>(parameter(tag, 3));
    if (value)
        active = value->byteValue();
    return active;
}
