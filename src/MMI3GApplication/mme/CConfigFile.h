#ifndef CCONFIGFILE_H
#define CCONFIGFILE_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

struct FILE;

typedef CHBList<CHBString> CConfigValueList;

struct CConfigKey {
    CConfigKey();
    ~CConfigKey();

    CHBString m_name;
    CConfigValueList m_values;
};

typedef CHBList<CConfigKey> CConfigKeyList;

struct CConfigSection {
    CConfigSection();
    ~CConfigSection();

    CHBString m_name;
    CConfigKeyList m_keys;
};

class CConfigSectionList {
public:
    int count() const { return m_count; }
    const CConfigSection &operator[](int index) const __asm__("FUN_083eb788");
    void append(const CConfigSection &section) __asm__("FUN_083ec1d8");
    CConfigSection &last() __asm__("FUN_083eba20");

private:
    int m_count;
    int m_capacity;
    CConfigSection *m_data;
    CConfigSection m_default;
};

template <> CHBList<CHBString>::CHBList(const CHBList<CHBString> &other);
template <> const CHBString &CHBList<CHBString>::operator[](int index) const __asm__("FUN_0806c590");
template <> void CHBList<CHBString>::append(const CHBString &value) __asm__("FUN_08064d54");
template <> CConfigKey &CHBList<CConfigKey>::operator[](int index) __asm__("FUN_083eb9b0");
template <> const CConfigKey &CHBList<CConfigKey>::operator[](int index) const __asm__("FUN_083eb6f4");
template <> void CHBList<CConfigKey>::append(const CConfigKey &key) __asm__("FUN_083ebc54");

class CConfigFile {
public:
    CConfigFile(const char *fileName) __asm__("FUN_083eb6c4");
    virtual ~CConfigFile();

    const char *fileName() const { return m_fileName; }
    int load() __asm__("FUN_083ec1f4");
    const CConfigValueList *getKeyValues(const char *section, const char *key) const __asm__("FUN_083eb7c0");
    int keyHasValue(const char *section, const char *key, const char *value) const __asm__("FUN_083eb8c8");

private:
    void readLine(FILE *file) __asm__("FUN_083eb408");
    void readSection(FILE *file, CConfigSection &section) __asm__("FUN_083ebc70");
    unsigned lineCapacity() const { return *(unsigned *)(*(char **)&m_line + 4); }
    int indexOf(const CConfigSection &section, const char *key) const __asm__("FUN_083eb72c");

    const char *m_fileName;
    CHBString m_line;
    char *m_buffer;
    CConfigSectionList m_sections;
};

#endif
