/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CTmcCountryNameC1ERKS_=0x080d5b80 _ZN16CTmcCountryTableC1ERKS_=0x080d5bc4 _ZN17CTmcLocationTableC1ERKS_=0x080ed70c */
#include "CHBString.h"

#pragma interface

extern const char s_storageKeyFormat[] __asm__("s_093e7b24");
extern const char s_locationTableFormat[] __asm__("s_093e7098");

class CTmcCountryName {
public:
    CTmcCountryName(const CTmcCountryName &other);
    bool operator==(const CTmcCountryName &other) const __asm__("FUN_080f16bc");

private:
    unsigned short m_code;
    char m_isSelected;
    CHBString m_name;
};

CTmcCountryName::CTmcCountryName(const CTmcCountryName &other)
    : m_code(other.m_code), m_isSelected(other.m_isSelected), m_name(other.m_name)
{
}

bool CTmcCountryName::operator==(const CTmcCountryName &other) const
{
    if (this == &other)
        return true;
    bool isEqual = m_code == other.m_code;
    if (isEqual)
        isEqual = m_name == other.m_name;
    return isEqual;
}

class CTmcCountryTable {
public:
    CTmcCountryTable(const CTmcCountryTable &other);

private:
    char m_country;
    char m_table;
    CHBString m_name;
};

CTmcCountryTable::CTmcCountryTable(const CTmcCountryTable &other)
    : m_country(other.m_country), m_table(other.m_table), m_name(other.m_name)
{
}

class CTmcCountryCode {
public:
    CHBString toString() const __asm__("FUN_080d2ecc");

private:
    unsigned short m_code;
};

class CTmcLocationTable {
public:
    CTmcLocationTable(const CTmcLocationTable &other);
    CTmcLocationTable &operator=(const CTmcLocationTable &other) __asm__("FUN_080f67c4");
    CHBString toString() const __asm__("FUN_080f6690");

private:
    signed char m_country;
    signed char m_table;
    CTmcCountryCode m_countryCode;
    CHBString m_countryName;
};

CTmcLocationTable::CTmcLocationTable(const CTmcLocationTable &other)
    : m_country(other.m_country), m_table(other.m_table), m_countryCode(other.m_countryCode), m_countryName(other.m_countryName)
{
}

CTmcLocationTable &CTmcLocationTable::operator=(const CTmcLocationTable &other)
{
    if (this != &other) {
        m_country = other.m_country;
        m_table = other.m_table;
        m_countryCode = other.m_countryCode;
        m_countryName = other.m_countryName;
    }
    return *this;
}

CHBString CTmcLocationTable::toString() const
{
    CHBString text;
    text.format(s_locationTableFormat, m_country, m_table, m_countryCode.toString().c_str(), m_countryName.c_str());
    return text;
}

class CTmcStorageKey {
public:
    CHBString toString() const __asm__("FUN_080fa5c0");

private:
    int m_0;
    int m_storageId;
    int m_messageId;
    int m_key;
};

CHBString CTmcStorageKey::toString() const
{
    CHBString text;
    text.format(s_storageKeyFormat, m_storageId, m_key, m_messageId);
    return text;
}

class CTmcSourceId {
public:
    bool operator==(const CTmcSourceId &other) const __asm__("FUN_080fe394");

private:
    unsigned short m_country;
    unsigned short m_provider;
};

bool CTmcSourceId::operator==(const CTmcSourceId &other) const
{
    return m_country == other.m_country && m_provider == other.m_provider;
}

class CTmcServiceName {
public:
    bool operator==(const CTmcServiceName &other) const __asm__("FUN_080fe3c0");

private:
    unsigned char m_kind;
    CHBString m_name;
    int m_value;
};

bool CTmcServiceName::operator==(const CTmcServiceName &other) const
{
    return m_kind == other.m_kind && m_name == other.m_name && m_value == other.m_value;
}

class CTmcServiceList {
public:
    bool operator==(const CTmcServiceList &other) const __asm__("FUN_080fe4c4");

private:
    int m_count;
    int m_capacity;
    const char *m_items;
};

class CTmcSource {
public:
    bool operator==(const CTmcSource &other) const __asm__("FUN_080fe4f0");

private:
    CTmcSourceId m_id;
    CHBString m_name;
    CTmcServiceList m_services;
};

bool CTmcSource::operator==(const CTmcSource &other) const
{
    return m_id == other.m_id && m_name == other.m_name && m_services == other.m_services;
}

extern const char s_messageFilterFormat[] __asm__("s_093e7034");

class CTmcMessageFilter {
public:
    CHBString toString() const __asm__("FUN_080f64fc");

private:
    unsigned m_selectionMask;
    unsigned m_sourceMask;
    unsigned char m_isUnicode;
    int : 0;
    unsigned char m_sourceCountry;
    unsigned char m_sourceTable;
    unsigned char m_sourceProvider;
    unsigned char m_decoderCountry;
    unsigned char m_decoderTable;
    unsigned char m_decoderProvider;
    CHBString m_parameter;
};

CHBString CTmcMessageFilter::toString() const
{
    CHBString text;
    text.format(s_messageFilterFormat, m_selectionMask, m_sourceMask, m_isUnicode, m_sourceCountry, m_sourceTable, m_sourceProvider,
        m_decoderCountry, m_decoderTable, m_decoderProvider, m_parameter.c_str());
    return text;
}

extern const char s_sourceFilterFormat[] __asm__("s_093e70c4");

class CTmcSourceFilter {
public:
    CHBString toString() const __asm__("FUN_080f6804");

private:
    unsigned m_selectionMask;
    unsigned m_sourceMask;
    unsigned char m_isUnicode;
    unsigned char m_sourceCountry;
    unsigned char m_sourceTable;
    unsigned char m_sourceProvider;
    unsigned char m_decoderCountry;
    unsigned char m_decoderTable;
    unsigned char m_decoderProvider;
    CHBString m_parameter;
};

CHBString CTmcSourceFilter::toString() const
{
    CHBString text;
    text.format(s_sourceFilterFormat, m_selectionMask, m_sourceMask, m_isUnicode, m_sourceCountry, m_sourceTable, m_sourceProvider,
        m_decoderCountry, m_decoderTable, m_decoderProvider, m_parameter.c_str());
    return text;
}
