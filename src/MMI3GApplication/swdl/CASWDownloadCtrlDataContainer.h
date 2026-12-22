#ifndef CASWDOWNLOADCTRLDATACONTAINER_H
#define CASWDOWNLOADCTRLDATACONTAINER_H

#include "CSwdlTypes.h"

class CASWDLDeviceEntry {
public:
    CSwdlString displayName() const __asm__("FUN_08659c30");
    CSwdlString name() const __asm__("FUN_08609eac");
};

class CASWDLDeviceTable {
public:
    int count() const __asm__("FUN_0860ead8");
    CASWDLDeviceEntry &at(int i) __asm__("FUN_0860fea4");
};

struct CASWDLModuleEntry {
    int m_0;
    CHBString m_device;
    CHBString m_module;
    unsigned char m_instance;
    char m_10[308];
    int m_version;
};

class CASWDLModuleTable {
public:
    int count() const __asm__("FUN_0860ebe4");
    const CASWDLModuleEntry &at(int i) const __asm__("FUN_086107b4");
};

struct CASWDLMetaInfoData {
    int m_0[6];
    CASWDLModuleTable *m_modules;
};

class CASWDLMetaInfo {
public:
    CASWDLModuleTable *modules() { return m_data.m_modules; }

private:
    int m_0[16];
    CASWDLMetaInfoData m_data;
};

class CASWDownloadCtrlDataContainer {
public:
    CASWDLDeviceTable *deviceTable() __asm__("FUN_08676c88");
    CASWDLMetaInfo *metaInfo() __asm__("FUN_08676d34");
    int installedVersion(signed char device, signed char module) __asm__("FUN_0867eca8");
    int availableVersion(signed char device, signed char module) __asm__("FUN_0867eb7c");

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int moduleCount(signed char device);
    virtual void v7();
    virtual void v8();
    virtual CSwdlString moduleName(signed char module, signed char device);
    virtual unsigned char moduleInstance(signed char module, signed char device);
};

extern CASWDownloadCtrlDataContainer *dataContainer __asm__("d_09a3843c");

#endif
