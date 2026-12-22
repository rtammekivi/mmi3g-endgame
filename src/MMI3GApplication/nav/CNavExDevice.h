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
};

class CNavLocationCriteria {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3b020");
    void clear() __asm__("FUN_08e3a9d8");
};

class CNavTrailName {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e3efec");
};

class CNavLanguage {
public:
    void split(unsigned char &language, unsigned char &region, unsigned short &variant) const __asm__("FUN_08e3c038");
};

class CNavSoftwareVersion {
public:
    int parse(const CMostPayload &payload) __asm__("FUN_08e31614");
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
    int count() const { return m_count; }

private:
    int m_4;
    int m_count;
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
