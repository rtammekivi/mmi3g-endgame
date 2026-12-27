#ifndef CNAVRISEGMENTINFOLIST_H
#define CNAVRISEGMENTINFOLIST_H

#include "CHBList.h"
#include "CHBTrace.h"
#include "navStreamObject.h"

#pragma interface

inline int succeeded(int result)
{
    return result;
}

class CNavContainer {
public:
    CNavContainer();
    CNavContainer(const CNavContainer &other);
    virtual ~CNavContainer();
    virtual bool v2();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3efec");
    CNavContainer &operator=(const CNavContainer &other) __asm__("FUN_08e3f0fc");
    void clear() __asm__("FUN_08e3ed14");
    int size() const __asm__("FUN_08e3edd4");
    void get(unsigned short &size, CNavDataBuffer &buffer) const __asm__("FUN_08e3edec");
    CNavDataBuffer &buffer(int capacity = 2048) const __asm__("FUN_08e3ee64");
    CNavDataBuffer &resize(int capacity) __asm__("FUN_08e3102c");

private:
    CNavDataBuffer *m_buffer;
};

class CNavRGManeuverElementList;

class CNavLocationDescriptor {
public:
    CNavLocationDescriptor();
    CNavLocationDescriptor(const CNavLocationDescriptor &other);
    virtual ~CNavLocationDescriptor();
    virtual void clear();
    virtual void setValue(int type, int kind, int value);
    virtual void setText(int type, const CHBString &text);
    virtual void setPosition(int type, int kind, int longitude, int latitude);
    virtual void setUnsigned(int type, int kind, unsigned value);
    virtual void setContainer(int type, const CNavContainer &container);
    virtual int type() const;
    virtual int kind() const;
    virtual int value() const;
    virtual bool getPosition(int &longitude, int &latitude) const;
    virtual bool getValue(int &value) const;
    virtual bool getUnsigned(unsigned &value) const;
    virtual const CHBString &text() const;
    virtual const CNavContainer &container() const;
    virtual CNavContainer &container();
    virtual void v16();
    virtual void v17();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e39b10");
    bool read(const CMostPayload &payload) __asm__("FUN_08e39e94");
    CNavLocationDescriptor &operator=(const CNavLocationDescriptor &other) __asm__("FUN_08d8a17c");
    int convertToText(int isFinal) __asm__("FUN_08e39710");
    void convertToPosition() __asm__("FUN_08e39804");
    void dump() const __asm__("FUN_08e39fb0");

private:
    bool writeValue(CNavDataBuffer &buffer, int kind) const __asm__("FUN_08e39954");
    bool readValue(const CMostPayload &payload, int type, int kind) __asm__("FUN_08e39bf4");

    int m_type;
    int m_kind;
    CHBString m_text;
    CNavContainer m_container;
    int m_value;
    int m_second;
    unsigned m_unsigned;
};

class CNavLocationDescription {
public:
    CNavLocationDescription();
    virtual ~CNavLocationDescription();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3ad40");
    int count() const { return m_count; }
    const CNavLocationDescriptor &at(int index) const __asm__("FUN_08e3ac84");
    CNavLocationDescriptor &operator[](int index) __asm__("FUN_08e3af94");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3b020");
    CNavLocationDescription &operator=(const CNavLocationDescription &other) __asm__("FUN_08e3abb0");
    void clear() __asm__("FUN_08e3a9d8");
    bool append(const CNavLocationDescriptor &descriptor) __asm__("FUN_08e3af40");
    void dump(int count, const char *caller) const __asm__("FUN_08e3aca4");

private:
    int m_count;
    CHBList<CNavLocationDescriptor> m_descriptors;
};

class CNavRISegmentInfo {
public:
    CNavRISegmentInfo();
    virtual ~CNavRISegmentInfo();
    virtual bool v2();
    virtual int type() const;
    virtual bool getValue(int &value) const;
    virtual bool getSecondValue(int &value) const;
    virtual bool getPosition(int &longitude, int &latitude) const;
    virtual bool getText(CHBString &text) const;
    virtual bool v8();
    virtual bool getContainer(CNavContainer &container) const __asm__("FUN_08e362a8");
    virtual bool getLocation(CNavLocationDescription &location) const __asm__("FUN_08e362e8");
    virtual bool getInfo13(int &value) const;
    virtual bool getInfo14(int &value) const;
    virtual bool read(CNavDataBuffer &buffer);
    virtual int readFromStream(const CMostPayload &payload) __asm__("FUN_08e3694c");
    virtual int write2Stream(CNavDataBuffer &buffer) const __asm__("FUN_08e36d4c");
    static CNavRISegmentInfo *create() __asm__("FUN_08e37054");
    static void destroy(CNavRISegmentInfo *info) __asm__("FUN_08e37084");
    void clear() __asm__("FUN_08e3605c");
    const CNavLocationDescription *location() const { return m_location; }
    CNavRISegmentInfo &operator=(const CNavRISegmentInfo &other) __asm__("FUN_08e36368");
    int readNumberPair(const CMostPayload &payload) __asm__("FUN_08e36454");
    int readColors(const CMostPayload &payload) __asm__("FUN_08e36508");
    int writeColors(CNavDataBuffer &buffer) const __asm__("FUN_08e365f4");
    int writeNumberPair(CNavDataBuffer &buffer) const __asm__("FUN_08e366c8");
    bool readRoadSegment(const CMostPayload &payload) __asm__("FUN_08e3677c");
    bool writeRoadSegment(CNavDataBuffer &buffer) const __asm__("FUN_08e36830");
    bool writeLinkNumbers(CNavDataBuffer &buffer) const __asm__("FUN_08e36ce8");
    bool readLinkNumbers(const CMostPayload &payload) __asm__("FUN_08e36894");

private:
    void createContainer();
    void createLocation();

    int m_type;
    int m_value;
    int m_second;
    CHBString m_text;
    CNavLocationDescription *m_location;
    CNavContainer *m_container;
};

class CNavLocationDescriptionStream;

class CNavRISegmentInfoList {
public:
    enum { MAXIMUM = 4096 };

    CNavRISegmentInfoList(int capacity);
    virtual ~CNavRISegmentInfoList();
    virtual bool isListInfo(int type) const __asm__("FUN_08e34cc4");
    virtual int storeStandardInfoId(const CNavRISegmentInfo &info) __asm__("FUN_08e34e58");
    virtual bool read(CNavDataBuffer &buffer);
    virtual int write2Stream(CNavDataBuffer &buffer) const __asm__("FUN_08e35058");
    int readFromStream(const CMostPayload &payload) __asm__("FUN_08e35cf0");
    void removeAll() __asm__("FUN_08e351a0");
    void copy(const CNavRISegmentInfoList &other) __asm__("FUN_08e35c28");
    int count() const __asm__("FUN_08e34e00");
    int count(int type) const __asm__("FUN_08e35364");
    const CNavRISegmentInfo *find(int type, int index) const __asm__("FUN_08e35530");
    bool getContainer(int type, CNavContainer &container) const __asm__("FUN_08e355bc");
    bool getPosition(int type, int &longitude, int &latitude) const __asm__("FUN_08e3572c");
    bool getSecondValue(int type, int &value) const __asm__("FUN_08e35770");
    bool getValue(int type, int &value) const __asm__("FUN_08e357d4");
    bool getText(int type, CHBString &text) const __asm__("FUN_08e35870");
    bool getManeuverPosition(int type, int &longitude, int &latitude, int &first, int &second) const __asm__("FUN_08e35920");
    bool getLevels(int &first, int &second) const __asm__("FUN_08e35abc");
    int getManeuverElements(unsigned char &value, unsigned char &count, CNavRGManeuverElementList &elements) const __asm__("FUN_08e35984");
    bool getInfo14(int &value) const __asm__("FUN_08e35b2c");
    bool getInfo13(int &value) const __asm__("FUN_08e35b68");
    bool getLocation(CNavLocationDescription &location) const __asm__("FUN_08e35ba4");
    bool getName(CHBString &name, int index) const __asm__("FUN_08e35bf0");
    int getLocationList(int type, CNavLocationDescriptionStream &locations) const __asm__("FUN_08e353bc");

private:
    CNavRISegmentInfo *infoAt(int index) const __asm__("FUN_08e35028");
    const CNavLocationDescription *locationAt(int index) const;
    CNavRISegmentInfo *copyInfo(const CNavRISegmentInfo *info) __asm__("FUN_08e34f40");
    bool readManeuverPosition(const CNavRISegmentInfo *info, int &longitude, int &latitude, int &first, int &second) const __asm__("FUN_08e34d3c");
    unsigned isSet(int type) const { return (m_flags >> type) & 1; }

    CHBString m_text;
    int m_first;
    int m_second;
    int m_speedLimit;
    int m_isUrban;
    int m_roadClass;
    int m_hasExtended;
    unsigned m_flags;
    CHBList<CNavRISegmentInfo *> m_infos;
    CNavRISegmentInfo m_default;
};

#endif
