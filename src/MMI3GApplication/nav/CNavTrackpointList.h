#ifndef CNAVTRACKPOINTLIST_H
#define CNAVTRACKPOINTLIST_H

#include "CHBList.h"
#include "navStreamObject.h"

#pragma interface

class CNavLocationDescription;
class CNavLocationDescriptor;

class CNavTrackpoint : public CNavStreamObject {
public:
    CNavTrackpoint();
    virtual ~CNavTrackpoint();
    virtual bool read(CNavDataBuffer &buffer) __asm__("FUN_08e31470");
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e31484");
    void clear() __asm__("FUN_08e31074");
    void set(int longitude, int latitude, int altitude, int timeHigh, int timeLow, unsigned short flags, int speed) __asm__("FUN_08e31048");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e313d4");
    bool setLocation(const CNavLocationDescription &location) __asm__("FUN_08e311fc");
    void getLocation(CNavLocationDescription &location) const __asm__("FUN_08e312c4");

private:
    bool setDetails(int longitude, int latitude, const CNavLocationDescriptor &descriptor) __asm__("FUN_08e31110");

    int m_longitude;
    int m_latitude;
    int m_altitude;
    int m_timeHigh;
    int m_timeLow;
    unsigned short m_flags;
    int m_speed;
};

class CNavTrackpointList {
public:
    enum { FIXED = 32 };

    CNavTrackpointList();
    CNavTrackpointList(int capacity);
    virtual ~CNavTrackpointList();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool read(int count, CNavDataBuffer &buffer) __asm__("FUN_08e308f0");
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e303b4");
    virtual bool write(int count, CNavDataBuffer &buffer) const __asm__("FUN_08e30364");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e30968");
    int count() const __asm__("FUN_08e300c8");
    void clear() __asm__("FUN_08e305c0");
    const CNavTrackpoint &at(int index) const __asm__("FUN_08e30304");
    CNavTrackpoint &operator[](int index) __asm__("FUN_08e30858");

private:
    CNavTrackpoint m_default;
    int m_count;
    CNavTrackpoint m_fixed[FIXED];
    CHBList<CNavTrackpoint> m_more;
};

#endif
