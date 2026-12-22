#ifndef CNAVCOORDINATE_H
#define CNAVCOORDINATE_H

#pragma interface

struct SNavPoint {
    int m_longitude;
    int m_latitude;
};

struct SNavPosition {
    int m_longitude;
    int m_latitude;
    int m_height;
};

class CNavCoordinate {
public:
    CNavCoordinate();
    CNavCoordinate(const CNavCoordinate &other);
    CNavCoordinate(const SNavPoint &point);

    void reset() __asm__("FUN_08208248");

    int longitude() const { return m_longitude; }
    int latitude() const { return m_latitude; }
    void setLongitude(int longitude) { m_longitude = longitude; }
    void setLatitude(int latitude) { m_latitude = latitude; }

    int m_longitude;
    int m_latitude;
    int m_height;
};

class CNavPointValue {
public:
    CNavPointValue(int longitude, int latitude);

    int m_longitude;
    int m_latitude;
};

class CNavPointPair {
public:
    CNavPointPair(int longitude, int latitude);

    int m_longitude;
    int m_latitude;
};

enum { eFormatNavigation = 3, eFormatWgs84 = 5 };

extern "C" int convertCoordinates(int from, int longitude, int latitude, int to, int *targetLongitude, int *targetLatitude);

void toNavigation(const SNavPoint &point, CNavCoordinate *target) __asm__("FUN_082082cc");
CNavPointValue toNavigationPoint(const SNavPoint &point) __asm__("FUN_08208320");
CNavPointPair pointPair(const SNavPoint &point) __asm__("FUN_08208364");

#endif
