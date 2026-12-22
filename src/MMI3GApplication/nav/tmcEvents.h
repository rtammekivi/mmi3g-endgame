#ifndef TMCEVENTS_H
#define TMCEVENTS_H

#pragma interface
#include "CHBString.h"

class CTmcStringList {
public:
    CTmcStringList();
    ~CTmcStringList();
    CTmcStringList &operator=(const CTmcStringList &other) __asm__("FUN_080b1208");
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    void append(const CHBString &line) __asm__("FUN_08064d54");

    int m_count;

private:
    int m_data[3];
};

class CTmcCodeList {
public:
    CTmcCodeList();
    ~CTmcCodeList();
    CTmcCodeList &operator=(const CTmcCodeList &other) __asm__("FUN_0832d5f8");
    int &operator[](int index) __asm__("FUN_085b0544");
    const int &operator[](int index) const __asm__("FUN_085b0480");
    void append(const int &code) __asm__("FUN_085bbf8c");

    int m_count;

private:
    int m_data[3];
};

class CTmcIdList {
public:
    CTmcIdList();
    ~CTmcIdList();
    CTmcIdList &operator=(const CTmcIdList &other) __asm__("FUN_080d6bd4");
    const int &operator[](int index) const __asm__("FUN_080d3950");

    int m_count;

private:
    int m_data[3];
};

class CTmcEventPhrase {
public:
    unsigned short m_code;
    CHBString m_text;
};

class CTmcEventPhraseList {
public:
    const CTmcEventPhrase &operator[](int index) const __asm__("FUN_080f471c");

    int m_count;
};

class CTmcEvent {
public:
    const CTmcEventPhraseList &phrases() const __asm__("FUN_080f59b4");
    void dump(CTmcStringList &lines) const __asm__("FUN_080f54c4");
    CHBString toString() const __asm__("FUN_080f50a0");
};

class CTmcEventList {
public:
    CTmcEventList();
    ~CTmcEventList();
    const CTmcEvent &operator[](int index) const __asm__("FUN_080d39a4");

    int m_count;

private:
    int m_data[48];
};

class CTmcEventText {
public:
    CTmcEventText();
    CTmcEventText(int minCode, int maxCode, int icon, int priority);
    virtual ~CTmcEventText();
    virtual int precedes(const CTmcEventText &other) const;
    CTmcEventText &operator=(const CTmcEventText &other) __asm__("FUN_085b060c");
    int priority() const __asm__("FUN_085b0130");
    int icon() const __asm__("FUN_085b0140");
    int iconId(const int &index) const __asm__("FUN_085b04b4");

    void addLine(const CHBString &line) { m_lines.append(line); }
    void addIcon(const int &icon) { m_icons.append(icon); }

    CTmcStringList m_lines;
    CTmcCodeList m_icons;
    int m_selected;

private:
    int m_minCode;
    int m_maxCode;
    int m_icon;
    int m_priority;
};

class CTmcEventDetails {
public:
    CTmcEventDetails();
    CTmcEventDetails(const CTmcEvent &event, const CTmcEventText &text, int flags, int navValid, unsigned char variant);
    virtual ~CTmcEventDetails();
    CTmcEventDetails &operator=(const CTmcEventDetails &other) __asm__("FUN_085aeff8");

private:
    int m_4;
    int m_8;
    CHBString m_12;
    CHBString m_16;
    CTmcStringList m_20;
    CTmcCodeList m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    CHBString m_84;
    CHBString m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    CHBString m_112;
    int m_116;
    CHBString m_120;
    int m_124;
    int m_128;
    CHBString m_132;
    int m_136;
    int m_140;
    int m_144;
    CHBString m_148;
    unsigned char m_152;
    CHBString m_156;
    CTmcIdList m_160;
    CHBString m_176;
    int m_180;
};

#endif
