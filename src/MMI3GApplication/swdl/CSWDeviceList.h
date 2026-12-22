#ifndef CSWDEVICELIST_H
#define CSWDEVICELIST_H

#pragma interface

#include "CSWString.h"

class CSWDevice;
class CSWModuleList;

class CSWDeviceList {
public:
    CSWDeviceList(int size, int grow);
    CSWDeviceList(const CSWDeviceList &other);
    ~CSWDeviceList();
    CSWDeviceList &operator=(const CSWDeviceList &other) __asm__("FUN_086c603c");
    int count() const __asm__("FUN_0860cfc8");
    CSWDevice &at(int index) __asm__("FUN_0860f880");
    CSWString &item(int index) __asm__("FUN_0860fb94");
    int find(const CSWString &name) const __asm__("FUN_0860eac0");
    void append(const CSWString &name) __asm__("FUN_08616010");
    void removeAt(int index) __asm__("FUN_08637890");
    void removeAll() __asm__("FUN_08622adc");
    void shrink() __asm__("FUN_0867da10");

private:
    void *m_vtable;
    int m_count;
    char m_8[20];
};

class CSWKeyList {
public:
    CSWKeyList(int size, int grow);
    CSWKeyList(const CSWKeyList &other);
    int count() const __asm__("FUN_08698360");
    char *data() __asm__("FUN_0860ab00");
    const char &at(int index) const __asm__("FUN_0869f558");
    ~CSWKeyList();
    void clear() __asm__("FUN_08682738");
    void append(const char &value) __asm__("FUN_0868275c");

private:
    void *m_vtable;
    int m_count;
    char m_8[12];
};

class CSWIndexList {
public:
    CSWIndexList(int size, int grow);
    ~CSWIndexList();
    int find(const CHBString &name) const __asm__("FUN_0867d874");
    void removeAt(int index) __asm__("FUN_0868054c");
    void append(const CHBString &name) __asm__("FUN_08681e60");

private:
    void *m_vtable;
    int m_count;
    char m_8[12];
};

class CSWHandleList {
public:
    CSWHandleList(int size, int grow);
    ~CSWHandleList();

private:
    void *m_vtable;
    int m_count;
    char m_8[12];
};

class CSWCopyState {
public:
    int m_isInstalled;
    int m_copied;
    int m_copiedSize;
    int m_validSize;
};

class CSWFileInfo {
public:
    int kind() const __asm__("FUN_0865143e");

    char m_0[4];
    CHBString m_name;
    CHBString m_path;
    unsigned char m_number;
    char m_13[11];
    CHBString m_oldVersion;
    CHBString m_error;
    char m_32[272];
    int m_isUpdate;
    CHBString m_newVersion;
    int m_isSelected;
    CSWCopyState m_copy;
    CHBString m_installedVersion;
    char m_336[60];
    int m_selected;
    char m_400[28];
    int m_state;
};

class CSWFileInfoList {
public:
    int count() const __asm__("FUN_0860ebe4");
    CSWFileInfo &at(int index) __asm__("FUN_086107b4");
};

class CSWCopyManager {
public:
    void selectAll(bool selected) __asm__("FUN_08645954");
    CSWModuleList modules() __asm__("FUN_08648854");

    char m_0[88];
    CSWFileInfoList *m_files;
};

class CSWModuleVersion {
public:
    CSWString name() const __asm__("FUN_08609e88");
    unsigned char number() const { return m_number; }

    char m_0[16];
    unsigned char m_number;
    int m_invalid;
    int m_valid;
    int m_28;
    int m_32;
    char m_36[24];
    int m_selected;
    int m_needed;
    int m_result;
};

class CSWModuleVersionList {
public:
    int count() const __asm__("FUN_0860eae8");
    CSWModuleVersion &at(int index) __asm__("FUN_08610208");
    CSWModuleVersion &version(int index) __asm__("FUN_08644e04");
    const CSWModuleVersion &at(int index) const __asm__("FUN_08610208");

private:
    void *m_vtable;
    int m_count;
};

class CSWModule {
public:
    CSWString name() const __asm__("FUN_08609eac");
    unsigned char number() const { return m_number; }
    int id() const { return m_id; }
    int state() const { return m_state; }
    int versionCount() const { return m_versions.count(); }
    CSWString displayName() const __asm__("FUN_08659c30");
    CSWString hardwareVersion() const __asm__("FUN_0868d2d0");
    CSWString softwareVersion() const __asm__("FUN_0868d2f8");
    void collectTransports(const CSWDeviceList &transports, int index) __asm__("FUN_0865b2e8");

    char m_0[16];
    unsigned char m_number;
    int m_id;
    int m_24;
    int m_error;
    int m_type;
    char m_36[16];
    unsigned char m_versionCount;
    char m_56[20];
    CSWModuleVersionList m_versions;
    char m_84[88];
    int m_state;
    char m_176[4];
    int m_updated;
};

class CSWModuleList {
public:
    virtual ~CSWModuleList();
    int count() const __asm__("FUN_0860ead8");
    CSWModule &at(int index) __asm__("FUN_0860fea4");
    CSWModule *findModule(const CSWString &name, int number) __asm__("FUN_08658474");
    CSWModule *findModule(const CSWString &id, const CSWString &name) __asm__("FUN_086583b0");
    const CSWModule &at(int index) const __asm__("FUN_08610820");

private:
    char m_4[240];
};

#endif
