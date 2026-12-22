#ifndef TMCEVENTS_H
#define TMCEVENTS_H

#pragma interface
#include "CHBString.h"

class CTmcStringList {
public:
    CTmcStringList();
    CTmcStringList(const CTmcStringList &other);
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
    CTmcCodeList(const CTmcCodeList &other);
    ~CTmcCodeList();
    CTmcCodeList &operator=(const CTmcCodeList &other) __asm__("FUN_0832d5f8");
    int &operator[](int index) __asm__("FUN_085b0544");
    const int &operator[](int index) const __asm__("FUN_085b0480");
    void append(const int &code) __asm__("FUN_085bbf8c");

    int m_count;

private:
    int m_data[3];
};

class CTmcIconIdList {
public:
    CTmcIconIdList();
    ~CTmcIconIdList();
    CTmcIconIdList &operator=(const CTmcIconIdList &other) __asm__("FUN_0832d5f8");
    int &operator[](int index) __asm__("FUN_08073230");
    void append(const int &icon) __asm__("FUN_0806dfe8");

    int m_count;

private:
    int m_data[3];
};

class CTmcIdList {
public:
    CTmcIdList();
    ~CTmcIdList();
    CTmcIdList &operator=(const CTmcIdList &other) __asm__("FUN_080d6bd4");
    void append(const int &id) __asm__("FUN_0806bec8");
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

class CTmcStretch {
public:
    int m_begin;
    int m_end;
    int m_8;
};

class CTmcStretchList {
public:
    const CTmcStretch &operator[](int index) const __asm__("FUN_080f492c");

    int m_count;
};

class CTmcQuantifierList {
public:
    const unsigned short &operator[](int index) const __asm__("FUN_080f4854");

    int m_count;
};

class CTmcProvider {
public:
    int m_country;
    int m_id;
};

class CTmcEvent {
public:
    int id() const __asm__("FUN_080f58ec");
    int isOnRoute() const __asm__("FUN_080f4464");
    int isOppositeDirection() const __asm__("FUN_080f4476");
    int isUrgent() const __asm__("FUN_080f4488");
    int hasLocationText() const __asm__("FUN_080f44f4");
    unsigned roadClass() const __asm__("FUN_080f4a98");
    unsigned short countryCode() const __asm__("FUN_080d42a0");
    unsigned short length() const __asm__("FUN_080f590e");
    unsigned short averageSpeed() const __asm__("FUN_080f5922");
    int distance() const __asm__("FUN_080f5936");
    int distanceToEnd() const __asm__("FUN_080f5948");
    CHBString beginLocation() const __asm__("FUN_080f4c3c");
    CHBString endLocation() const __asm__("FUN_080f4bbc");
    CHBString firstDirection() const __asm__("FUN_080f4e1c");
    CHBString secondDirection() const __asm__("FUN_080f4d7c");
    CHBString roadNumber() const __asm__("FUN_080f4ebc");
    CHBString roadName() const __asm__("FUN_080f4f44");
    CHBString areaName() const __asm__("FUN_080f5014");
    CHBString locationText() const __asm__("FUN_080f51f4");
    CHBString providerName() const __asm__("FUN_080f596c");
    const CTmcProvider &provider() const __asm__("FUN_080f5990");
    const CTmcQuantifierList &quantifiers() const __asm__("FUN_080f59c6");
    const CTmcStretchList &stretches() const __asm__("FUN_080f59d8");
    const CTmcEventPhraseList &phrases() const __asm__("FUN_080f59b4");
    void dump(CTmcStringList &lines) const __asm__("FUN_080f54c4");
    CHBString toString() const __asm__("FUN_080f50a0");
};

class CTmcEventList {
public:
    CTmcEventList();
    ~CTmcEventList();
    const CTmcEvent &operator[](int index) const __asm__("FUN_080d39a4");
    int size() const { return m_count; }

    int m_count;

private:
    int m_data[48];
};

class CTmcEventText {
public:
    CTmcEventText();
    CTmcEventText(int minCode, int maxCode, int icon, int priority);
    virtual ~CTmcEventText();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    virtual int precedes(const CTmcEventText &other) const;
    CTmcEventText &operator=(const CTmcEventText &other) __asm__("FUN_085b060c");
    CTmcStringList lines() const __asm__("FUN_085bc2b0");
    CTmcCodeList icons() const __asm__("FUN_085bc2d4");
    int priority() const __asm__("FUN_085b0130");
    int icon() const __asm__("FUN_085b0140");
    int iconId(const unsigned &index) const __asm__("FUN_085b04b4");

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

class CPMsgShmElement {
public:
    CPMsgShmElement();
    virtual ~CPMsgShmElement();

    int m_4;
    int m_8;
    CHBString m_12;
    CHBString m_16;
    CTmcStringList m_20;
    CTmcIconIdList m_36;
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

class CTmcEventDetails : public CPMsgShmElement {
public:
    CTmcEventDetails();
    CTmcEventDetails(const CTmcEvent &event, const CTmcEventText &text, int flags, int navValid, unsigned char variant);
    virtual ~CTmcEventDetails();
    CTmcEventDetails &operator=(const CTmcEventDetails &other) __asm__("FUN_085aeff8");
};

class CTmcEventDetailsList {
public:
    CTmcEventDetailsList();
    ~CTmcEventDetailsList();
    CTmcEventDetails &operator[](int index) __asm__("FUN_085ad9d0");
    void append(const CTmcEventDetails &details) __asm__("FUN_085af318");
    CTmcEventDetails &at(int index) { return (*this)[index]; }
    int size() const { return m_count; }

    int m_count;

private:
    int m_capacity;
    CTmcEventDetails *m_data;
    CTmcEventDetails m_default;
};

#endif
