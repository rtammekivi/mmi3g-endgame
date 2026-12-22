#ifndef NAVSTREAMRECORDS_H
#define NAVSTREAMRECORDS_H

#include "CHBList.h"
#include "CHBTrace.h"
#include "navStreamObject.h"

#pragma interface

class CNavLanguageCode : public CNavStreamObject {
public:
    CNavLanguageCode();
    CNavLanguageCode(unsigned char first, unsigned char second, unsigned short country);
    virtual ~CNavLanguageCode();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3c130");
    void get(unsigned char &first, unsigned char &second, unsigned short &country) const __asm__("FUN_08e3c038");
    void set(unsigned char first, unsigned char second, unsigned short country) __asm__("FUN_08e3c05c");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3c078");
    void assign(const CNavLanguageCode &other)
    {
        m_first = other.m_first;
        m_second = other.m_second;
        m_country = other.m_country;
    }

private:
    unsigned char m_first;
    unsigned char m_second;
    unsigned short m_country;
};

class CNavLanguage : public CNavStreamObject {
public:
    CNavLanguage();
    virtual ~CNavLanguage();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3c44c");
    void get(unsigned char &first, unsigned char &second, unsigned short &country, CHBString &name) const __asm__("FUN_08e3c31c");
    void set(unsigned char first, unsigned char second, unsigned short country, const CHBString &name) __asm__("FUN_08e3c34c");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3c37c");

private:
    unsigned char m_first;
    unsigned char m_second;
    unsigned short m_country;
    int m_8;
    CHBString m_name;
};

class CNavLanguageList : public CNavStreamObject {
public:
    CNavLanguageList(int capacity);
    virtual ~CNavLanguageList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3b95c");
    int count() const __asm__("FUN_08e3b7b8");
    const CNavLanguage &at(int index) const __asm__("FUN_08e3b9d0");
    void clear() __asm__("FUN_08e3bb88");
    bool append(const CNavLanguage &language) __asm__("FUN_08e3bde0");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3bdfc");

private:
    CNavLanguage m_default;
    CHBList<CNavLanguage> m_languages;
};

class CNavSpeaker : public CNavStreamObject {
public:
    CNavSpeaker();
    CNavSpeaker(int gender, unsigned char first, unsigned char second, unsigned short country, const CHBString &name);
    CNavSpeaker(const CNavSpeaker &other);
    virtual ~CNavSpeaker();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e33448");
    CNavSpeaker &operator=(const CNavSpeaker &other) __asm__("FUN_08e332b8");
    int gender() const { return m_gender; }
    const CHBString &name() const { return m_name; }
    void language(unsigned char &first, unsigned char &second, unsigned short &country) const __asm__("FUN_08e33304");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e333b4");

private:
    int m_gender;
    CNavLanguageCode m_language;
    CHBString m_name;
};

class CNavSpeakerList : public CNavStreamObject {
public:
    CNavSpeakerList(int capacity);
    virtual ~CNavSpeakerList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e32c6c");
    CNavSpeakerList &operator=(const CNavSpeakerList &other) __asm__("FUN_08e32958");
    int count() const __asm__("FUN_08e325fc");
    const CNavSpeaker &at(int index) const __asm__("FUN_08e32d80");
    void clear() __asm__("FUN_08e32b3c");
    bool append(const CNavSpeaker &speaker) __asm__("FUN_08e32f34");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e32f50");

private:
    CNavSpeaker m_default;
    CNavLanguageCode m_language;
    CHBList<CNavSpeaker> m_speakers;
};

class CNavLinkKey {
public:
    CNavLinkKey();
    virtual void dump();
    unsigned short kind() const __asm__("FUN_08e37bc8");
    void setCountry(unsigned short country) __asm__("FUN_08e37c12");
    void assign(const CNavLinkKey &other)
    {
        m_tile = other.m_tile;
        m_link = other.m_link;
        m_country = other.m_country;
        m_first = other.m_first;
        m_second = other.m_second;
    }

private:
    int m_tile;
    int m_link;
    int m_country;
    signed char m_first;
    signed char m_second;
};

class CNavSignPost : public CNavStreamObject {
public:
    CNavSignPost();
    CNavSignPost(const CNavSignPost &other);
    virtual ~CNavSignPost();
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e33f00");

private:
    int m_type;
    unsigned short m_direction;
    CNavLinkKey m_link;
    CHBString m_text;
};

class CNavSignPostList : public CNavStreamObject {
public:
    CNavSignPostList(int capacity);
    virtual ~CNavSignPostList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e336cc");
    int count() const __asm__("FUN_08e33564");
    void clear() __asm__("FUN_08e338c8");
    bool addElement(const CNavSignPost &signPost) __asm__("FUN_08e33b60");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e33b7c");

private:
    CNavSignPost m_default;
    CHBList<CNavSignPost> m_signPosts;
};

class CNavRGManeuverElement : public CNavStreamObject {
public:
    CNavRGManeuverElement();
    virtual ~CNavRGManeuverElement();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e386c4");
    void set(int type, unsigned char direction, unsigned char distance) __asm__("FUN_08e385f8");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e38614");

private:
    int m_type;
    unsigned char m_direction;
    unsigned char m_distance;
};

class CNavRGManeuverElementList : public CNavStreamObject {
public:
    CNavRGManeuverElementList();
    virtual ~CNavRGManeuverElementList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e37ed8");
    int count() const __asm__("FUN_08e37d7c");
    const CNavRGManeuverElement &at(int index) const __asm__("FUN_08e37f6c");
    void clear() __asm__("FUN_08e38190");
    bool addElement(const CNavRGManeuverElement &element) __asm__("FUN_08e383b8");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e383d4");

private:
    CNavRGManeuverElement m_default;
    unsigned char m_kind;
    unsigned char m_size;
    CHBList<CNavRGManeuverElement> m_elements;
};

class CNavLinkNumber : public CNavStreamObject {
public:
    CNavLinkNumber();
    virtual ~CNavLinkNumber();
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e34688");

private:
    int m_4[2];
};

class CNavLinkNumberList : public CNavStreamObject {
public:
    CNavLinkNumberList();
    virtual ~CNavLinkNumberList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3418c");
    const CNavLinkNumber &at(int index) const __asm__("FUN_08e34218");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3445c");

private:
    CNavLinkNumber m_default;
    CHBList<CNavLinkNumber> m_numbers;
};

class CNavRISegmentDescription : public CNavStreamObject {
public:
    CNavRISegmentDescription();
    virtual ~CNavRISegmentDescription();
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e37b1c");

private:
    int m_4[25];
};

class CNavRISegmentDescriptionList : public CNavStreamObject {
public:
    CNavRISegmentDescriptionList();
    virtual ~CNavRISegmentDescriptionList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e37550");
    int count() const __asm__("FUN_08e371b4");
    void clear() __asm__("FUN_08e377e4");
    const CNavRISegmentDescription &at(int index) const __asm__("FUN_08e3751c");
    void addElement(const CNavRISegmentDescription &description) __asm__("FUN_08e374cc");
    CNavRISegmentDescription &operator[](int index) __asm__("FUN_08e375f4");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e377fc");

private:
    CNavRISegmentDescription m_default;
    CHBList<CNavRISegmentDescription> m_descriptions;
};

class CNavMapRouteDisplayInfo : public CNavStreamObject {
public:
    CNavMapRouteDisplayInfo();
    virtual ~CNavMapRouteDisplayInfo();
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e39320");

private:
    int m_4[20];
};

class CNavMapRouteDisplayInfoList : public CNavStreamObject {
public:
    CNavMapRouteDisplayInfoList();
    virtual ~CNavMapRouteDisplayInfoList();
    int count() const __asm__("FUN_08e38c98");
    void clear() __asm__("FUN_08e39100");
    void addElement(const CNavMapRouteDisplayInfo &info) __asm__("FUN_08e38ed4");
    CNavMapRouteDisplayInfo &operator[](int index) __asm__("FUN_08e38f24");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e39118");

private:
    CNavMapRouteDisplayInfo m_default;
    CHBList<CNavMapRouteDisplayInfo> m_infos;
};

class CNavMetricSystemList : public CNavStreamObject {
public:
    CNavMetricSystemList();
    virtual ~CNavMetricSystemList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e38b4c");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e38ba8");

private:
    int m_current;
    CHBList<unsigned char> m_systems;
};

class CNavCharacterSetList : public CNavStreamObject {
public:
    CNavCharacterSetList();
    virtual ~CNavCharacterSetList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3f4d0");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3f52c");

private:
    int m_current;
    CHBList<unsigned char> m_sets;
};

class CNavLISelectionOption : public CNavStreamObject {
public:
    CNavLISelectionOption();
    virtual ~CNavLISelectionOption();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3b76c");
    int type() const { return m_type; }
    int isValid() const { return m_isValid; }
    int isMandatory() const { return m_isMandatory; }
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3b6d4");

private:
    int m_type;
    int m_isValid;
    int m_isMandatory;
};

class CNavLISelectionOptionVector : public CNavStreamObject {
public:
    enum { MAXIMUM = 2048 };

    CNavLISelectionOptionVector(int capacity);
    virtual ~CNavLISelectionOptionVector();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3b4e8");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3b3a4");

private:
    void dump(const char *caller) const __asm__("FUN_08e3b238");

    CHBList<CNavLISelectionOption> m_options;
};

class CNavTripOrder : public CNavStreamObject {
public:
    enum { MAXIMUM = 255 };

    CNavTripOrder(int capacity);
    virtual ~CNavTripOrder();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e348c4");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e34944");

private:
    CHBList<unsigned short> m_order;
};

#endif
