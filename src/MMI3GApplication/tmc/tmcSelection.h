#ifndef TMCSELECTION_H
#define TMCSELECTION_H

struct STmcSelection {
    int countryCode() const { return m_countryCode; }
    int locationTable() const { return m_locationTable; }
    int encryption() const { return m_encryption; }

    unsigned char m_country;
    unsigned char m_extendedCountry;
    unsigned char m_service;
    unsigned char m_countryCode;
    unsigned char m_locationTable;
    unsigned char m_encryption;
    int m_table;
    int m_events;
};

struct STmcTableInfo {
    int m_0[2];
    unsigned m_flags;
    int m_12;
    unsigned char m_16[3];
    unsigned char m_mask;
    unsigned char m_match;
    unsigned short m_code;
    int m_valid;
};

class CTmcSelectionList {
public:
    int add(const STmcSelection *selection) __asm__("FUN_08260d54");
    int first(STmcSelection *selection, int *index) __asm__("FUN_08260f98");
    int next(STmcSelection *selection, int *index) __asm__("FUN_08260fd8");

private:
    int m_matchEncryption;
    int m_count;
    STmcSelection m_entries[32];
};

int tmcFirstSelection(STmcSelection *selection, int *index) __asm__("FUN_08260c74");
int tmcNextSelection(STmcSelection *selection, int *index) __asm__("FUN_08260ca4");
int tmcSelectedEvents() __asm__("FUN_08260334");

#endif
