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
    int count() const { return m_count; }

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
    int &operator[](int index) __asm__("FUN_0806baf8");
    const int &operator[](int index) const __asm__("FUN_080d3950");
    int count() const { return m_count; }

    int m_count;

private:
    int m_data[3];
};

class CTmcEventPart {
public:
    enum { GENERAL, BEGIN, END, OTHER };

    CTmcEventPart();

    unsigned char m_group;
    signed char m_kind;
    CHBString m_text;
};

class CTmcEventPartList {
public:
    CTmcEventPartList();
    CTmcEventPartList(const CTmcEventPartList &other);
    ~CTmcEventPartList();
    CTmcEventPartList &operator=(const CTmcEventPartList &other) __asm__("FUN_080d6a64");
    const CTmcEventPart &operator[](int index) const __asm__("FUN_080f4a00");
    int count() const { return m_count; }

    int m_count;

private:
    int m_capacity;
    CTmcEventPart *m_data;
    CTmcEventPart m_default;
};

class CTmcEventPhrase {
public:
    CTmcEventPhrase();

    unsigned short m_code;
    signed char m_kind;
    CHBString m_text;
};

class CTmcEventPhraseList {
public:
    CTmcEventPhraseList();
    CTmcEventPhraseList(const CTmcEventPhraseList &other);
    ~CTmcEventPhraseList();
    CTmcEventPhraseList &operator=(const CTmcEventPhraseList &other) __asm__("FUN_080d7410");
    const CTmcEventPhrase &operator[](int index) const __asm__("FUN_080f471c");
    void append(const CTmcEventPhrase &phrase) __asm__("FUN_080d76d8");
    int count() const { return m_count; }

    int m_count;

private:
    int m_capacity;
    CTmcEventPhrase *m_data;
    CTmcEventPhrase m_default;
};

class CTmcQuantifier {
public:
    CTmcQuantifier();

    unsigned short m_code;
    unsigned short m_value;
};

class CTmcQuantifierList {
public:
    CTmcQuantifierList();
    CTmcQuantifierList(const CTmcQuantifierList &other);
    ~CTmcQuantifierList();
    CTmcQuantifierList &operator=(const CTmcQuantifierList &other) __asm__("FUN_080d6afc");
    const CTmcQuantifier &operator[](int index) const __asm__("FUN_080f4854");
    void append(const CTmcQuantifier &quantifier) __asm__("FUN_080d6784");
    int count() const { return m_count; }

    int m_count;

private:
    int m_capacity;
    CTmcQuantifier *m_data;
    CTmcQuantifier m_default;
};

class CTmcStretch {
public:
    CTmcStretch();
    CTmcStretch(int begin, int end, int code);

    int m_begin;
    int m_end;
    int m_8;
};

class CTmcStretchList {
public:
    CTmcStretchList();
    CTmcStretchList(const CTmcStretchList &other);
    ~CTmcStretchList();
    CTmcStretchList &operator=(const CTmcStretchList &other) __asm__("FUN_080d6b68");
    const CTmcStretch &operator[](int index) const __asm__("FUN_080f492c");
    void append(const CTmcStretch &stretch) __asm__("FUN_080d68dc");
    int count() const { return m_count; }

    int m_count;

private:
    int m_capacity;
    CTmcStretch *m_data;
    CTmcStretch m_default;
};

class CTmcReceptionInfo {
public:
    CTmcReceptionInfo();

    int m_firstReceived;
    int m_lastReceived;
    int m_expires;
    int m_localTimeOffset;
};

class CTmcEventData {
public:
    CTmcEventData();
    CTmcEventData(const CTmcEventData &other);
    virtual ~CTmcEventData();

    int id() const __asm__("FUN_080f58ec");
    CTmcEventData &operator=(const CTmcEventData &other) __asm__("FUN_080d7450");

    friend class CTmcDetailsQueue;

protected:
    int m_id;
    CTmcEventPartList m_parts;
    CTmcEventPhraseList m_phrases;
    CTmcQuantifierList m_quantifiers;
    CTmcStretchList m_stretches;
    CTmcReceptionInfo m_receptionInfo;
    int m_routeId;
    unsigned short m_length;
    unsigned short m_averageSpeed;
    int m_distance;
    int m_distanceToEnd;
    int m_lastExit;
    CHBString m_providerName;
};

class CTmcSharedMemory;
class CTmcEventResolver;

class CTmcEvent : public CTmcEventData {
public:
    CTmcEvent();
    CTmcEvent(const CTmcEventData &data, CTmcSharedMemory *memory, unsigned offset, CTmcEventResolver *resolver,
              int context);
    virtual ~CTmcEvent();
    CTmcEvent &operator=(const CTmcEvent &other) __asm__("FUN_080d7500");
    int id() const __asm__("FUN_080f58ec");
    int routeId() const __asm__("FUN_080f58fc");
    bool isOnRoute() const __asm__("FUN_080f4464");
    bool isOppositeDirection() const __asm__("FUN_080f4476");
    bool isUrgent() const __asm__("FUN_080f4488");
    bool isWarning() const __asm__("FUN_080f449a");
    bool isExtremelyUrgent() const __asm__("FUN_080f44ac");
    int areaDistance() const __asm__("FUN_080f44be");
    int areaDirection() const __asm__("FUN_080f44d0");
    bool isTmcDirection() const __asm__("FUN_080f44e2");
    bool hasLocationText() const __asm__("FUN_080f44f4") __attribute__((pure));
    unsigned roadClass() const __asm__("FUN_080f4a98");
    unsigned short countryCode() const __asm__("FUN_080d42a0");
    void setCountryCode(unsigned short country) __asm__("FUN_080dfec0");
    unsigned short length() const __asm__("FUN_080f590e");
    unsigned short averageSpeed() const __asm__("FUN_080f5922");
    int distance() const __asm__("FUN_080f5936");
    int distanceToEnd() const __asm__("FUN_080f5948");
    int lastExit() const __asm__("FUN_080f595a");
    CHBString roadCode() const __asm__("FUN_080f4a38");
    CHBString beginLocation() const __asm__("FUN_080f4c3c");
    CHBString endLocation() const __asm__("FUN_080f4bbc");
    CHBString otherLocation() const __asm__("FUN_080f4b3c");
    CHBString firstDirection() const __asm__("FUN_080f4e1c");
    CHBString secondDirection() const __asm__("FUN_080f4d7c");
    CHBString furtherDirections() const __asm__("FUN_080f4cbc");
    CHBString roadNumber() const __asm__("FUN_080f4ebc");
    CHBString roadName() const __asm__("FUN_080f4f44");
    CHBString areaName() const __asm__("FUN_080f5014");
    const CTmcEventPartList &parts() const __asm__("FUN_080f59a2");
    CHBString locationText() const __asm__("FUN_080f51f4");
    CHBString providerName() const __asm__("FUN_080f596c");
    CHBString phraseTexts() const __asm__("FUN_080f47e8");
    CHBString phraseCodes() const __asm__("FUN_080f4754");
    CHBString stretchesToString() const __asm__("FUN_080f4964");
    CHBString quantifiersToString() const __asm__("FUN_080f4888");
    CHBString receptionInfoToString() const __asm__("FUN_080f4508");
    CHBString unmappedCodesToString() const __asm__("FUN_080f4660");
    const CTmcReceptionInfo &receptionInfo() const __asm__("FUN_080f5990");
    const CTmcQuantifierList &quantifiers() const __asm__("FUN_080f59c6");
    const CTmcStretchList &stretches() const __asm__("FUN_080f59d8");
    const CTmcEventPhraseList &phrases() const __asm__("FUN_080f59b4");
    void dump(CTmcStringList &lines) const __asm__("FUN_080f54c4");
    CHBString toString() const __asm__("FUN_080f50a0");

private:
    void readQuantifiers(CTmcSharedMemory *memory, unsigned offset) __asm__("FUN_080f62b0");
    void readStretches(CTmcSharedMemory *memory, unsigned offset) __asm__("FUN_080f6354");

    int m_isOnRoute;
    int m_isWarning;
    int m_hasLocationText;
    int m_isUrgent;
    int m_isExtremelyUrgent;
    int m_isOppositeDirection;
    int m_isTmcDirection;
    unsigned short m_countryCode;
    int m_areaDistance;
    int m_areaDirection;
    CTmcIdList m_unmappedCodes;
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
