#ifndef CNAVROUTE_H
#define CNAVROUTE_H

#pragma interface
#include "CNavLocation.h"

class CNavLocationDetails {
public:
    CNavLocationDetails();
    CNavLocationDetails(const CNavLocationDetails &other);
    ~CNavLocationDetails();
    CNavLocationDetails &operator=(const CNavLocationDetails &other) __asm__("FUN_08344ee0");
    void setLocation(const CNavLocation &location) __asm__("FUN_08344ad4");
    const CNavLocation &getLocation() const __asm__("FUN_0811e53c");

private:
    int m_data[25];
};

class CNavRouteOption {
public:
    CNavRouteOption();
    ~CNavRouteOption();
    CNavRouteOption &operator=(const CNavRouteOption &other) __asm__("FUN_0833e998");

private:
    int m_data[3];
};

class CNavRoutePoint {
public:
    CNavRoutePoint();
    ~CNavRoutePoint();
    CHBString toString() const __asm__("FUN_0833f418");

    CNavLocationDetails m_details;
    CNavRouteOption m_option;
    int m_active;
};

class CNavRoute {
public:
    CNavRoute();
    explicit CNavRoute(const CNavRoutePoint &point);
    ~CNavRoute();
    CNavRoute &operator=(const CNavRoute &other) __asm__("FUN_0833f170");
    CHBString toString() const __asm__("FUN_0833eb14");
    int size() const __asm__("FUN_08127124");
    const CNavRoutePoint &at(int index) const __asm__("FUN_0812fcb0");

private:
    int m_data[34];
};

class CNavRouteRecord {
public:
    CNavRouteRecord();
    ~CNavRouteRecord();
    void setRoute(const CNavRoute &route) __asm__("FUN_085cf6d4");

private:
    int m_data[34];

public:
    int m_status;
};

#endif
