#ifndef CNAVEXDEVICE_H
#define CNAVEXDEVICE_H

#pragma interface

#include "../most/CMostProperty.h"
#include "CNavDataBuffer.h"

class CMostHandle {
public:
    CMostHandle();
    ~CMostHandle();
    int target() const { return m_target; }
    int session() const { return m_session; }
    int isAcknowledged() const
    {
        int acknowledged = 0;
        if (m_session != 0xffff)
            acknowledged = 1;
        return acknowledged;
    }
    int hasTarget() const { return m_target != 0 && m_target != 0x7fff; }
    long long key() const { return ((unsigned long long)(unsigned)m_target << 32) | (unsigned)m_session; }

private:
    int m_target;
    int m_device;
    int m_session;
};

class CNavByteList {
public:
    int size() const { return m_size; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    void resize(int size, const unsigned char &fill) __asm__("FUN_08066840");
    void reserve(int size) __asm__("FUN_080667d0");

private:
    int m_size;
    int m_4[3];
};

class CNavTextList {
public:
    int size() const { return m_size; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void clear() __asm__("FUN_0806e1c4");
    void resize(int size, const CHBString &fill) __asm__("FUN_0806e14c");

private:
    int m_size;
    int m_4[3];
};

class CNavByteReader {
public:
    CNavByteReader(const CMostPayload &payload);
    ~CNavByteReader();
    void readInt(int &value) __asm__("FUN_08df0f34");
    void readUnsigned(unsigned &value) __asm__("FUN_08df0f34");
    void readLong(int &value) __asm__("FUN_08df0e8c");
    void readShort(unsigned short &value) __asm__("FUN_08df0dec");
    void readMode(int &value) __asm__("FUN_08df0db8");
    void readByte(unsigned char &value) __asm__("FUN_08df0d28");
    void readText(int maxLength, CHBString &text) __asm__("FUN_08df14e4");
    int hasError() const { return m_error; }

private:
    int m_0[2];
    int m_error;
};

class CNavSegmentId {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_081b04b4");
    int write(CNavDataBuffer &buffer) const __asm__("FUN_081b05d4");
    int assign(int value) __asm__("FUN_081b03e4");
    int isEqual(int value) const __asm__("FUN_081b040c");
};

class CNavWaypointFilter {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e30dcc");
};

class CNavWaypointList {
public:
    virtual ~CNavWaypointList();
    virtual void v2();
    virtual int parse(const CMostPayload &payload);
    virtual int write(CNavDataBuffer &buffer) const;
    int read(const CMostPayload &payload) __asm__("FUN_08e30968");
    void clear() __asm__("FUN_08e305c0");
};

class CNavWaypointDescription {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e313d4");
    void clear() __asm__("FUN_08e31074");
};

class CNavLocationCriteria {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3b020");
    int parseSelection(const CMostPayload &payload) __asm__("FUN_08e3b3a4");
    void clear() __asm__("FUN_08e3a9d8");
};

class CNavTrailName {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3efec");
};

class CNavLanguage {
public:
    void split(unsigned char &language, unsigned char &region, unsigned short &variant) const __asm__("FUN_08e3c038");
    void set(unsigned char language, unsigned char region, unsigned short variant) __asm__("FUN_08e3c05c");
};

class CNavSoftwareVersion {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e31614");
};

class CNavVersionText {
public:
    int write(CNavDataBuffer &buffer) const __asm__("FUN_08e319c0");

private:
    int m_0[5];
};

class CNavVersionSet {
public:
    virtual ~CNavVersionSet();

private:
    int m_4[5];

public:
    CNavVersionText m_software;
    CNavVersionText m_database;
};

class CNavSpeakers {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e32f50");
};

class CNavDisk {
public:
    int id() const __asm__("FUN_08e3d718");
    void describe(unsigned char &state, CNavDataBuffer &text) const __asm__("FUN_08e3d72c");
};

class CNavDiskList {
public:
    int size() const __asm__("FUN_08e3d26c");
    const CNavDisk &at(int index) const __asm__("FUN_08e3d2b4");
    int update(unsigned char id, const CNavDataBuffer &text) __asm__("FUN_08e3d51c");
};

class CNavTrip {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3247c");
    void clear() __asm__("FUN_08e32248");
};

class CNavDeviation {
public:
    void clear() __asm__("FUN_08e3e0bc");
    int count() const __asm__("FUN_08e3e0ac");
    int parse(const CMostPayload &payload) __asm__("FUN_08e3e21c");
};

class CNavDeviationSegments {
public:
    virtual ~CNavDeviationSegments();
    virtual void v2();
    virtual int write(CNavDataBuffer &buffer) const;
    int length() const __asm__("FUN_08e3dac4");
};

class CNavRouteOptions {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3cfb8");
    void clear() __asm__("FUN_08e3cf7c");
};

class CNavWritable {
public:
    virtual ~CNavWritable();
    virtual void v2();
    virtual int write(CNavDataBuffer &buffer) const;
};

class CNavMatchedLocation {
public:
    virtual ~CNavMatchedLocation();
    virtual void v2();
    virtual int write(CNavDataBuffer &buffer) const;
    int parse(const CMostPayload &payload) __asm__("FUN_08e3b020");
    void clear() __asm__("FUN_08e3a9d8");
    int count() const { return m_count; }

private:
    int m_4;
    int m_count;
};

class CNavEntryList {
public:
    void clear() __asm__("FUN_08e2b5e4");
};

class CNavLaneList {
public:
    void clear() __asm__("FUN_08e2b830");
};

class CNavSignPost {
public:
    virtual ~CNavSignPost();
    int parse(const CMostPayload &payload) __asm__("FUN_08e3445c");

private:
    int m_4[3];

public:
    CNavEntryList m_entries;
};

class CNavLanes {
public:
    virtual ~CNavLanes();
    int parse(const CMostPayload &payload) __asm__("FUN_08e3c8c4");

    CNavLaneList m_entries;
};

class CNavRouteSections {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e377fc");
};

class CNavMapSegments {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e39118");
    void clear() __asm__("FUN_08e39100");
};

class CNavManeuverDescriptor {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e383d4");

private:
    int m_0[4];

public:
    unsigned char m_state;
    unsigned char m_count;
};

class CNavTripDefinition {
public:
    int parse(const CMostPayload &payload, int offset) __asm__("FUN_08e34b28");
};

class CNavMatchList {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3a42c");
    void clear() __asm__("FUN_08e3a2d4");
};

class CNavIntList {
public:
    int size() const { return m_size; }
    const int &at(int index) const __asm__("FUN_080d3950");

private:
    int m_size;
    int m_4[3];
};

class CNavSegmentIdValue : public CNavSegmentId {
public:
    CNavSegmentIdValue();
    ~CNavSegmentIdValue();

private:
    int m_0[5];
};

class CNavDeviationRequest {
public:
    CNavDeviationRequest();
    ~CNavDeviationRequest();
    void setUnblockAll() __asm__("FUN_08e3de44");
    void setJamAhead(int length) __asm__("FUN_08e3de18");
    int write(CNavDataBuffer &buffer) const __asm__("FUN_08e3df20");

private:
    int m_0[3];
};

class CNavDeviationList : public CNavDataObject {
public:
    CNavDeviationList();
    ~CNavDeviationList();
    CNavDataBuffer &append(int capacity) __asm__("FUN_08e3ee64");

private:
    int m_4;
};

class CNavPositionInfo {
public:
    virtual ~CNavPositionInfo();

    int m_4;
    int m_longitude;
    int m_latitude;
    int m_10;
    int m_state;
    unsigned char m_direction;
    unsigned char m_quality;
    short m_height;
    unsigned char m_satellites;
    signed char m_slope;
    int m_20;
    unsigned short m_speed;
    unsigned char m_zone;
    unsigned char m_zoneLetter;
    int m_28;
    unsigned char m_fix;
    unsigned char m_source;
    unsigned char m_accuracy;
};

class CNavDateTime {
public:
    virtual ~CNavDateTime();

    unsigned short m_mask;
    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
    signed char m_zoneHours;
    signed char m_zoneMinutes;
    signed char m_dstHours;
    signed char m_dstMinutes;
    signed char m_offsetHours;
    signed char m_offsetMinutes;
    unsigned char m_source;
};

class CNavPosition {
public:
    virtual ~CNavPosition();

    unsigned short m_mask;
    int m_8;
    int m_longitude;
    int m_latitude;
    unsigned char m_direction;
    unsigned short m_height;
};

class CNavExFunction {
public:
    int send() __asm__("FUN_08099b1a");
    void setTarget(int target) __asm__("FUN_08099c64");
    void setErrorCode(int code) __asm__("FUN_08099b74");
    void setErrorPosition(int position) __asm__("FUN_08099b90");
    void setBuffered(int isBuffered) __asm__("FUN_08099cbe");
    int endSession(long long key) __asm__("FUN_080ae940");
    void unregisterClient(void *client) __asm__("FUN_0809a75c");
};

#endif
