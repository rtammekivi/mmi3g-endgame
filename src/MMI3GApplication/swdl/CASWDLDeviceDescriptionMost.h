#ifndef CASWDLDEVICEDESCRIPTIONMOST_H
#define CASWDLDEVICEDESCRIPTIONMOST_H

#pragma interface

#include "CSWDeviceList.h"
#include "CSWString.h"

class CSWDataBuffer;

class CSWDataList {
public:
    int count() const __asm__("FUN_0866c7fc");
    CSWDataList &operator=(const CSWDataList &other) __asm__("FUN_086484b8");

private:
    void *m_vtable;
    int m_4[4];
};

class CASWDLModuleInfo {
public:
    CASWDLModuleInfo();
    virtual ~CASWDLModuleInfo();
    CASWDLModuleInfo &operator=(const CASWDLModuleInfo &other) __asm__("FUN_08648190");
    CSWString name() const __asm__("FUN_08609e88");
    bool readInstalled(CSWDataBuffer &buffer) __asm__("FUN_086dabf0");
    int isNamed(const CSWString &other) const { return name() == other; }
    int installedVersion() const { return m_installedVersion; }
    int availableVersion() const { return m_availableVersion; }

    CSWString m_name;
    unsigned char m_number;
    int m_installedVersion;
    int m_availableVersion;
    int m_28[11];
    int m_isChecked;
};

class CASWDLModuleInfoMost : public CASWDLModuleInfo {
public:
    CASWDLModuleInfoMost(CSWDataBuffer &buffer);
    virtual ~CASWDLModuleInfoMost();

    int m_isValid;
};

class CASWDLModuleInfoList {
public:
    CASWDLModuleInfoList(int size, int grow);
    ~CASWDLModuleInfoList();
    int count() const __asm__("FUN_0860eae8");
    CASWDLModuleInfo &at(int index) __asm__("FUN_08644e04");
    void append(const CASWDLModuleInfo &module) __asm__("FUN_0864840c");
    void removeAll() __asm__("FUN_086806ec");

private:
    void *m_vtable;
    int m_count;
    char m_8[88];
};

class CASWDLDeviceDescription {
public:
    CASWDLDeviceDescription(const CSWString &name, unsigned char number, int id, int blockSize, int hardware,
                            int software, unsigned char count);
    CASWDLDeviceDescription(const CASWDLDeviceDescription &other);
    virtual ~CASWDLDeviceDescription();
    CSWString name() const __asm__("FUN_08609eac");
    unsigned char number() const { return m_number; }
    int id() const { return m_id; }
    int blockSize() const { return m_blockSize; }
    int hardware() const { return m_hardware; }
    int software() const { return m_software; }
    int state() const { return m_state; }
    int moduleCount() const { return m_moduleCount; }
    void setUpdated(int isUpdated) { m_isUpdated = isUpdated; }
    CASWDLModuleInfo &module(int index) { return m_modules.at(index); }
    void setId(int id)
    {
        m_id = id;
        m_currentId = id;
    }
    void setBlockSize(int blockSize)
    {
        m_blockSize = blockSize;
        if (!m_hasBlockSize) {
            m_hasBlockSize = 1;
            m_firstBlockSize = blockSize;
        }
    }
    void setHardware(int hardware) { m_hardware = hardware; }
    void setSoftware(int software) { m_software = software; }
    void setState(int state) { m_state = state; }
    void setSelected(bool selected) __asm__("FUN_0865b250");
    void addModule(const CASWDLModuleInfo &module) __asm__("FUN_0865ba3c");
    void removeModule(int index) __asm__("FUN_0865b754");
    void checkModule(CASWDLModuleInfo &module, int isSelectable, int installed, int available)
        __asm__("FUN_08659958");

protected:
    CSWString m_name;
    unsigned char m_number;
    int m_id;
    int m_currentId;
    int m_error;
    int m_type;
    int m_blockSize;
    int m_firstBlockSize;
    int m_hardware;
    int m_software;
    unsigned char m_moduleCount;
    CSWDataList m_data;
    CASWDLModuleInfoList m_modules;
    int m_state;
    int m_hasBlockSize;
    int m_180;
    int m_184;
    int m_188;
    short m_192;
    int m_isUpdated;
    CSWString m_200;
    CSWString m_212;
};

class CASWDLDeviceDescriptionMost : public CASWDLDeviceDescription {
public:
    CASWDLDeviceDescriptionMost(const CSWString &name, unsigned char number, int id, int blockSize, int hardware,
                                int software, unsigned char count);
    CASWDLDeviceDescriptionMost(const CASWDLDeviceDescriptionMost &other);
    virtual ~CASWDLDeviceDescriptionMost();
    bool setModules(const CSWDataList &data) __asm__("FUN_086cbae0");
    bool update(int id, int blockSize, int hardware, int software, int count, const CSWDataList &data)
        __asm__("FUN_086cc1d0");

private:
    bool hasOtherModules(CASWDLDeviceDescriptionMost *other) __asm__("FUN_086cb978");
    bool readModules(const CSWDataList &data, int count, int isSelectable) __asm__("FUN_086cba10");
    bool update(int id, int blockSize, int hardware, int software, int count, const CSWDataList &data,
                CASWDLDeviceDescriptionMost *other) __asm__("FUN_086cbbf8");
};

#endif
