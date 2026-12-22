#ifndef CASWDLDEVICEINFOCONDITION_H
#define CASWDLDEVICEINFOCONDITION_H

#pragma interface

#include "IASWDLDeviceInfo.h"

class CASWDLPreConditionVersions {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual int installedState();
    virtual void slot5();
    virtual void slot6();
    virtual int availableState();
    virtual int isNoExclusiveBoloUpdate(const CSwdlString &module);
};

class CASWDLPreConditionModules {
public:
    virtual void slot0();
    virtual void slot1();
    virtual int moduleCount(int device);
    virtual void slot3();
    virtual void slot4();
    virtual CSwdlString moduleName(signed char module, int device);
    virtual unsigned char moduleHardware(signed char module, int device);
    virtual void slot7();
    virtual int moduleState(signed char module, int device);
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void load();
    virtual int deviceCount();
    virtual void slot17();
    virtual CSwdlString deviceName(signed char device);
    virtual int deviceNumber(signed char device);
    virtual int deviceState(signed char device);
    virtual CSwdlString currentLanguage(int device);
    virtual CSwdlString targetLanguage(int device);

private:
    int m_4[2];
};

class CASWDLPreCondition : public CASWDLPreConditionModules, public CASWDLPreConditionVersions {
public:
    static CASWDLPreCondition *open(const CSwdlString &file) __asm__("FUN_0868d124");
};

class CASWDLPostCondition {
public:
    static CASWDLPostCondition *open(const CSwdlString &file) __asm__("FUN_0868d1f0");
    virtual void slot0();
    virtual void slot1();
    virtual int moduleCount(int device);
    virtual void slot3();
    virtual void slot4();
    virtual CSwdlString moduleName(signed char module, int device);
    virtual unsigned char moduleHardware(signed char module, int device);
    virtual int moduleState(signed char module, int device);
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void load(const CSwdlString &file);
    virtual int deviceCount();
    virtual void slot18();
    virtual void selectDetails(int isFirst);
    virtual CSwdlString deviceName(signed char device);
    virtual int deviceNumber(signed char device);
    virtual int deviceState(signed char device);
    virtual void fileDetails(int &result, unsigned &installed, unsigned &available, unsigned &target, int &updated,
                             int &languageError, CHBString &file, CHBString &path);
    virtual CSwdlString currentLanguage(int device);
    virtual CSwdlString targetLanguage(int device);
    virtual CSwdlString availableLanguage(int device);
    virtual void slot27();
    virtual void slot28();
    virtual int installedState(int module, int device);
    virtual void slot30();
    virtual void slot31();
    virtual int availableState(int module, int device);
};

class CASWDLErrorFile {
public:
    CASWDLErrorFile();
    void load() __asm__("FUN_0868ce74");
    int count() const __asm__("FUN_0868cb88");
    const CSwdlString &device(unsigned char i) const __asm__("FUN_0868cd9c");
    int error(unsigned char i) const __asm__("FUN_0868cc64");

private:
    int m_0[9];
};

class CASWDLDeviceInfoPreCondition : public IASWDLDeviceInfo {
public:
    CASWDLDeviceInfoPreCondition(CASWDLDeviceInfo *info);
    virtual ~CASWDLDeviceInfoPreCondition();
    virtual void requestGetDevices() __asm__("FUN_08654640");
    virtual void requestSetDevice(const unsigned char &index) __asm__("FUN_086540b4");
    virtual void requestGetModules() __asm__("FUN_08654510");
    virtual void requestGetLanguages() __asm__("FUN_08654448");
    virtual void requestGetErrors() __asm__("FUN_086540d0");
    virtual void requestSetModule(const unsigned char &index) __asm__("FUN_08654114");
    virtual void requestIsDataModule() __asm__("FUN_08654130");
    virtual void requestIsNoExclusiveBoloUpdate() __asm__("FUN_08654154");
    virtual void requestGetVersions() __asm__("FUN_086543dc");
    virtual void requestGetTargetVersions() __asm__("FUN_08654370");
    virtual void requestGetAdditionalInfo() __asm__("FUN_086542f0");
    virtual void requestToggleSelection(const unsigned char &mode) __asm__("FUN_086541b0");
    virtual void requestGetFileNames() __asm__("FUN_086542b4");
    virtual void requestGetFileDetails(const unsigned short &file) __asm__("FUN_086541c8");
    virtual void requestGetInfoFilePath() __asm__("FUN_08654254");

private:
    CASWDLPreCondition *m_file;
};

class CASWDLDeviceInfoPostCondition : public IASWDLDeviceInfo {
public:
    CASWDLDeviceInfoPostCondition(CASWDLDeviceInfo *info);
    virtual ~CASWDLDeviceInfoPostCondition();
    virtual void requestGetDevices() __asm__("FUN_08654f60");
    virtual void requestSetDevice(const unsigned char &index) __asm__("FUN_0865487c");
    virtual void requestGetModules() __asm__("FUN_08654e30");
    virtual void requestGetLanguages() __asm__("FUN_08654d40");
    virtual void requestGetErrors() __asm__("FUN_08654bc0");
    virtual void requestSetModule(const unsigned char &index) __asm__("FUN_08654898");
    virtual void requestIsDataModule() __asm__("FUN_086548b4");
    virtual void requestIsNoExclusiveBoloUpdate() __asm__("FUN_086548d8");
    virtual void requestGetVersions() __asm__("FUN_08654b4c");
    virtual void requestGetTargetVersions() __asm__("FUN_08654ad8");
    virtual void requestGetAdditionalInfo() __asm__("FUN_08654a4c");
    virtual void requestToggleSelection(const unsigned char &mode) __asm__("FUN_086548e6");
    virtual void requestGetFileNames() __asm__("FUN_08654a10");
    virtual void requestGetFileDetails(const unsigned short &file) __asm__("FUN_086548fc");
    virtual void requestGetInfoFilePath() __asm__("FUN_086549b0");

private:
    CASWDLPostCondition *m_file;
    CASWDLErrorFile *m_errors;
};

#endif
