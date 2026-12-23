#ifndef CNAVNUMBEREDLISTS_H
#define CNAVNUMBEREDLISTS_H

#pragma interface
#include "CNavRoute.h"

class CNavNumberedDestination {
public:
    CNavNumberedDestination(const int &id, const CNavLocationDetails &destination);
    ~CNavNumberedDestination();
    const int &id() const { return m_id; }
    const CNavLocationDetails &destination() const { return m_destination; }

private:
    int m_id;
    CNavLocationDetails m_destination;
};

class CNavNumberedDestinations {
public:
    CNavNumberedDestinations();
    ~CNavNumberedDestinations();
    void append(const CNavNumberedDestination &destination) __asm__("FUN_08133150");
    const CNavNumberedDestination &at(int index) const __asm__("FUN_0813136c");
    const int &count() const { return m_count; }

private:
    int m_count;
    int m_4[28];
};

class CNavNumberedRoute {
public:
    CNavNumberedRoute(const int &id, const CNavRoute &route);
    ~CNavNumberedRoute();
    CNavNumberedRoute &operator=(const CNavNumberedRoute &other) __asm__("FUN_08133520");
    const int &id() const { return m_id; }
    const CNavRoute &route() const { return m_route; }

private:
    int m_id;
    CNavRoute m_route;
};

class CNavNumberedRoutes {
public:
    CNavNumberedRoutes();
    CNavNumberedRoutes(const CNavNumberedRoutes &other);
    ~CNavNumberedRoutes();
    void append(const CNavNumberedRoute &route) __asm__("FUN_0813372c");
    CNavNumberedRoute &entry(int index) __asm__("FUN_08daa550");
    const CNavNumberedRoute &at(int index) const __asm__("FUN_08131f20");
    const int &count() const { return m_count; }

private:
    int m_count;
    int m_4[37];
};

#endif
