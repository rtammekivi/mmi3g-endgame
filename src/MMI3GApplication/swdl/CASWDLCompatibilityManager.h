#ifndef CASWDLCOMPATIBILITYMANAGER_H
#define CASWDLCOMPATIBILITYMANAGER_H

#pragma interface

#include "CHBString.h"

class CSWModule;
class CSWModuleVersion;

class CSWVersion {
public:
    CSWVersion(unsigned major, unsigned minor, unsigned patch);

    unsigned m_major;
    unsigned m_minor;
    unsigned m_patch;
};

class CSWNamedVersion {
public:
    CSWNamedVersion(const CHBString &name, const CSWVersion &version);
    ~CSWNamedVersion();

    CHBString m_name;
    CSWVersion m_version;
};

class CSWStringList {
public:
    CSWStringList();
    ~CSWStringList();
    int count() const { return m_count; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    int find(const CHBString &text) const __asm__("FUN_080af8b8");
    void append(const CHBString &text) __asm__("FUN_08064d54");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CSWVersionMap {
public:
    int count() const { return m_count; }
    CSWNamedVersion &at(int index) __asm__("FUN_0868a854");
    int find(const CHBString &name) const __asm__("FUN_08613e98");
    void removeAt(int index) __asm__("FUN_0868b2a0");
    int insert(const CHBString &name, const CSWVersion &version) __asm__("FUN_0868b2b8");
    void clear() __asm__("FUN_0868b630");

private:
    int m_count;
    char m_4[32];
};

class CSWReleaseEntry {
public:
    CHBString m_name;
    CSWNamedVersion m_version;
};

class CSWReleaseMap {
public:
    int count() const { return m_count; }
    CSWReleaseEntry &at(int index) __asm__("FUN_0868a8a0");
    const CHBString &nameAt(int index) const __asm__("FUN_0868a8b4");
    const CHBString &versionNameAt(int index) const __asm__("FUN_0868a8c8");
    void removeAt(int index) __asm__("FUN_0868b8a4");
    int insert(const CHBString &name, const CSWNamedVersion &version) __asm__("FUN_0868bd14");
    void clear() __asm__("FUN_0868ba88");

private:
    int m_count;
    char m_4[36];
};

class CSWAliasMap {
public:
    int find(const CHBString &name) const __asm__("FUN_0868b0b0");
    const CHBString &at(int index) const __asm__("FUN_0868acb4");

private:
    char m_0[28];
};

class CSWComponent {
public:
    int m_0;
    CHBString m_module;
    CHBString m_version;
};

class CASWDLCompatibilityManager {
public:
    bool isCompatible(const CSWVersion &installed, CSWVersion required) __asm__("FUN_0868a418");
    CHBString versionText(const CSWVersion &version) __asm__("FUN_0868a48c");
    bool parseVersion(const CHBString &text, CSWVersion &version) __asm__("FUN_0868a544");
    int checkIgnored(const CSWComponent &component, int result) __asm__("FUN_0868a8e0");
    int checkIgnored(const CSWModule &module, const CSWModuleVersion &version, int application, int result)
        __asm__("FUN_0868a9e8");
    int checkIgnored(CSWModule &module, const CSWModuleVersion &version, int result) __asm__("FUN_0868ab04");
    int checkIgnored(CSWModule &module, int result) __asm__("FUN_0868abb8");
    CHBString componentName(const CHBString &name) __asm__("FUN_0868b108");
    void addReleaseInstalledVersions(const CHBString &name, const CHBString &version) __asm__("FUN_0868b2f4");
    void collectInstalledAfterUpdate(CSWVersionMap &versions) __asm__("FUN_0868b66c");
    void collectRequired(CSWReleaseMap &versions) __asm__("FUN_0868bd50");
    void addReleaseRequired(const CHBString &name, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868be30");
    void addInstalledRequired(const CHBString &name, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868bf50");

private:
    int m_0;
    CSWVersionMap m_installed;
    CSWVersionMap m_released;
    CSWReleaseMap m_installedRequired;
    CSWReleaseMap m_releaseRequired;
    CSWAliasMap m_aliases;
    CSWStringList m_ignored;
};

#endif
