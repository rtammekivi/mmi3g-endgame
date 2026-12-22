#ifndef CNAVNUMBEREDLISTS_H
#define CNAVNUMBEREDLISTS_H

#pragma interface
#include "CNavRoute.h"

class CNavNumberedDestination {
public:
    CNavNumberedDestination(const int &id, const CNavLocationDetails &destination);
    ~CNavNumberedDestination();

    int m_id;
    CNavLocationDetails m_destination;
};

class CNavNumberedDestinations {
public:
    CNavNumberedDestinations();
    ~CNavNumberedDestinations();
    void append(const CNavNumberedDestination &destination) __asm__("FUN_08133150");
    const int &count() const { return m_count; }

private:
    int m_count;
    int m_4[28];
};

class CNavNumberedRoute {
public:
    CNavNumberedRoute(const int &id, const CNavRoute &route);
    ~CNavNumberedRoute();

    int m_id;
    CNavRoute m_route;
};

class CNavNumberedRoutes {
public:
    CNavNumberedRoutes();
    ~CNavNumberedRoutes();
    void append(const CNavNumberedRoute &route) __asm__("FUN_0813372c");
    const int &count() const { return m_count; }

private:
    int m_count;
    int m_4[37];
};

#endif
