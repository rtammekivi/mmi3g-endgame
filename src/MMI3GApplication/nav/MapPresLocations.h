#ifndef MAPPRESLOCATIONS_H
#define MAPPRESLOCATIONS_H

#pragma interface

class CMapLocationsPresenter;
class CMapLocationsAppListener;
class CMapLocationsNavigationListener;

class CMapLocationsAppCtrl {
public:
    static CMapLocationsAppCtrl *getInstance(const char *name) __asm__("FUN_0817550c");
    void request(unsigned int id, CMapLocationsAppListener *listener) __asm__("FUN_08175598");
};

class CMapLocationsDeviceCtrl {
public:
    static CMapLocationsDeviceCtrl *getInstance(const char *name) __asm__("FUN_08105b50");
};

class CMapLocationsNavigationCtrl {
public:
    static CMapLocationsNavigationCtrl *getInstance(const char *name) __asm__("FUN_08711068");
    void request(unsigned int id, CMapLocationsNavigationListener *listener) __asm__("FUN_087110f4");
};

struct CMapLocationsCoordinate {
    CMapLocationsCoordinate() : m_latitude(0.0), m_longitude(0.0) {}

    double m_latitude;
    double m_longitude;
};

class CMapLocationsAppListener {
public:
    CMapLocationsAppListener();
    ~CMapLocationsAppListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapLocationsDeviceListener {
public:
    CMapLocationsDeviceListener();
    ~CMapLocationsDeviceListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapLocationsNavigationListener {
public:
    CMapLocationsNavigationListener();
    ~CMapLocationsNavigationListener();
    virtual void slot0();

protected:
    int m_4[3];
};

class CMapLocationsRoute {
public:
    CMapLocationsRoute();
    ~CMapLocationsRoute();

private:
    int m_0[34];
};

class CMapLocationsDestinations {
public:
    CMapLocationsDestinations();
    ~CMapLocationsDestinations();

private:
    int m_0[8];
};

class CMapLocationsWaypointSet {
public:
    CMapLocationsWaypointSet();
    ~CMapLocationsWaypointSet();

private:
    int m_0[41];
};

class CMapLocationsPosition {
public:
    CMapLocationsPosition();
    ~CMapLocationsPosition();

private:
    int m_0[6];
};

class CMapLocationsReader {
public:
    CMapLocationsReader();
    ~CMapLocationsReader();

private:
    int m_0[8];
};

class MapPresLocations : public CMapLocationsAppListener,
        public CMapLocationsDeviceListener,
        public CMapLocationsNavigationListener {
public:
    MapPresLocations(CMapLocationsPresenter *presenter);
    virtual ~MapPresLocations();

private:
    CMapLocationsPresenter * m_presenter;
    CMapLocationsAppCtrl * m_appCtrl;
    CMapLocationsDeviceCtrl * m_deviceCtrl;
    CMapLocationsNavigationCtrl * m_navigationCtrl;
    int m_waypointCount;
    CMapLocationsRoute m_route;
    int m_destinationCount;
    CMapLocationsDestinations m_destinations;
    CMapLocationsWaypointSet m_waypoints;
    CMapLocationsPosition m_position;
    CMapLocationsReader m_reader;
    CMapLocationsCoordinate m_coordinate;
    int m_isLocationPending;
};

#endif
