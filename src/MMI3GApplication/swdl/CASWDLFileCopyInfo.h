#ifndef CASWDLFILECOPYINFO_H
#define CASWDLFILECOPYINFO_H

#pragma interface

#include "CSwdlStringVector.h"

template <> CHBList<CHBString> &CHBList<CHBString>::operator=(const CHBList<CHBString> &other);
template <> CHBString &CHBList<CHBString>::operator[](int i);
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::~CHBList();
template <> void CHBList<CHBString>::clear();
template <> CHBList<int>::CHBList();
template <> CHBList<int> &CHBList<int>::operator=(const CHBList<int> &other);
template <> CHBList<int>::~CHBList();
template <> CHBList<unsigned char>::CHBList();
template <> CHBList<unsigned char> &CHBList<unsigned char>::operator=(const CHBList<unsigned char> &other);
template <> CHBList<unsigned char>::~CHBList();
template <> CHBList<unsigned long>::CHBList();
template <> CHBList<unsigned long> &CHBList<unsigned long>::operator=(const CHBList<unsigned long> &other);
template <> unsigned long &CHBList<unsigned long>::operator[](int i);
template <> CHBList<unsigned long>::~CHBList();

struct CASWDLFileCopyInfo {
    CASWDLFileCopyInfo();
    CASWDLFileCopyInfo(const CASWDLFileCopyInfo &other);
    ~CASWDLFileCopyInfo();
    CASWDLFileCopyInfo &operator=(const CASWDLFileCopyInfo &other) __asm__("FUN_0863d29c");
    CHBString targetPath() const __asm__("FUN_08640a08");
    void setTargetPath(const CHBString &path) __asm__("FUN_086409ec");
    bool isFinalizeTarget() const __asm__("FUN_08640b08");

    int m_isDirectory;
    CHBString m_device;
    CHBString m_module;
    unsigned char m_hardware;
    CHBString m_10;
    unsigned m_version;
    CHBString m_18;
    CHBString m_1c;
    CHBList<CHBString> m_dependsDevices;
    CHBList<CHBString> m_dependsVersions;
    CHBList<CHBString> m_40;
    CHBList<CHBString> m_50;
    CHBList<CHBString> m_60;
    CHBList<int> m_70;
    CHBList<int> m_80;
    CHBList<CHBString> m_90;
    CHBList<CHBString> m_a0;
    CHBList<CHBString> m_b0;
    CHBList<CHBString> m_c0;
    CHBList<CHBString> m_d0;
    CHBList<CHBString> m_installedVersions;
    CHBList<CHBString> m_installed;
    CHBList<CHBString> m_100;
    CHBList<CHBString> m_requiredComponents;
    CHBList<CHBString> m_requiredVersions;
    unsigned m_130;
    CHBString m_134;
    int m_138;
    int m_13c;
    int m_140;
    unsigned m_144;
    unsigned m_148;
    CHBString m_14c;
    CHBString m_150;
    long long m_154;
    int m_15c;
    int m_160;
    CHBList<CHBString> m_removeFiles;
    CHBList<CHBString> m_removeModules;
    int m_184;
    int m_188;
    int m_18c;
    int m_190;
    int m_checksumSize;
    CHBList<unsigned long> m_checksums;
    int m_checkMode;
    int m_1ac;
    int m_1b0;
    int m_1b4;
    CHBString m_target;
};

struct CASWDLInstalledModule {
    CASWDLInstalledModule(const CSwdlString &device, const CSwdlString &module, unsigned char hardware, const CSwdlString &version,
                          int isDirectory, const CSwdlString &path);
    ~CASWDLInstalledModule();
    CASWDLInstalledModule &operator=(const CASWDLInstalledModule &other) __asm__("FUN_0864b25c");

    CSwdlString m_device;
    CSwdlString m_module;
    unsigned char m_hardware;
    CSwdlString m_version;
    int m_isDirectory;
    CSwdlString m_path;
};

class CSwdlTextCrc;
class CAWriteFFSDataTarget;

class CASWDLInstalledModuleVector {
public:
    CASWDLInstalledModuleVector(int capacity, int increment);
    ~CASWDLInstalledModuleVector();
    CASWDLInstalledModule &operator[](int i) __asm__("FUN_0864b368");
    void clear() __asm__("FUN_0864b50c");
    void append(const CASWDLInstalledModule &module) __asm__("FUN_0864b6ac");
    int count() const __asm__("FUN_0863cb40");
    const CASWDLInstalledModule &operator[](int i) const __asm__("FUN_0863d80c");

private:
    void *m_vtable;
    int m_4[17];
};

class CASWDLFileCopyInfoContainer {
public:
    const CASWDLInstalledModuleVector &modules() const __asm__("FUN_0864c210");
    int remove(const CHBString &device, const CHBString &module) __asm__("FUN_0864ba78");
    int add(const CASWDLFileCopyInfo &info) __asm__("FUN_0864bd64");
    int writeModule(CAWriteFFSDataTarget &file, const CASWDLInstalledModule &module, CSwdlTextCrc &crc) __asm__("FUN_0864ad2c");
    int writeInfo(CAWriteFFSDataTarget &file, const CASWDLFileCopyInfo &info, CSwdlTextCrc &crc) __asm__("FUN_0864aea8");
    CASWDLInstalledModuleVector readFile(const CSwdlString &name) __asm__("FUN_0864b6c4");
    void load() __asm__("FUN_0864c09c");

private:
    int m_0;
    CASWDLInstalledModuleVector m_modules;
};

class CASWDLFileCopyInfoVector {
public:
    CASWDLFileCopyInfoVector();
    virtual ~CASWDLFileCopyInfoVector();
    int count() const __asm__("FUN_0860ebe4");
    CASWDLFileCopyInfo &operator[](int i) __asm__("FUN_0863d768");
    const CASWDLFileCopyInfo &operator[](int i) const __asm__("FUN_086107b4");
    CASWDLFileCopyInfoVector(const CASWDLFileCopyInfoVector &other);
    void clear() __asm__("FUN_08648178");
    void append(const CASWDLFileCopyInfo &info) __asm__("FUN_08648ea4");
    void squeeze() __asm__("FUN_08644d24");

private:
    int m_count;
    int m_capacity;
    CASWDLFileCopyInfo *m_data;
    CASWDLFileCopyInfo m_default;
};

#endif
