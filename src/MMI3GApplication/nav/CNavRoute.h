#ifndef CNAVROUTE_H
#define CNAVROUTE_H

#pragma interface
#include "CNavLocation.h"

class CNavStringList;

class CNavLocationDetails {
public:
    CNavLocationDetails();
    CNavLocationDetails(const CNavLocationDetails &other);
    CNavLocationDetails(const CNavLocation &location, const CHBString &description);
    ~CNavLocationDetails();
    CNavLocationDetails &operator=(const CNavLocationDetails &other) __asm__("FUN_08344ee0");
    void setLocation(const CNavLocation &location) __asm__("FUN_08344ad4");
    void setDescription(const CNavLocation &description) __asm__("FUN_0810f570");
    void setDetails(const CNavLocation &details) __asm__("FUN_0810f558");
    const CNavLocation &getLocation() const __asm__("FUN_0811e53c");
    const CNavLocation &getDescription() const __asm__("FUN_0811e52c");
    const CNavLocation &getDetails() const __asm__("FUN_081270ee");
    CHBString toString() const __asm__("FUN_08344cbc");
    CHBString getName() const __asm__("FUN_08344b70");

    int m_0;
    CNavLocation m_location;

private:
    int m_data[16];
};

class CNavRouteOption {
public:
    CNavRouteOption();
    explicit CNavRouteOption(int preference);
    ~CNavRouteOption();
    CNavRouteOption &operator=(const CNavRouteOption &other) __asm__("FUN_0833e998");
    CHBString toString() const __asm__("FUN_0833e0d8");

private:
    int m_data[3];
};

class CNavRoutePoint {
public:
    CNavRoutePoint();
    ~CNavRoutePoint();
    CHBString toString() const __asm__("FUN_0833f418");
    CHBString getName() const __asm__("FUN_08127100");

    CNavLocationDetails m_details;
    CNavRouteOption m_option;
    int m_active;
};

class CNavRoute {
public:
    CNavRoute();
    CNavRoute(const CNavRoute &other);
    explicit CNavRoute(const CNavRoutePoint &point);
    CNavRoute(const CNavLocationDetails &location, const CNavRouteOption &option);
    ~CNavRoute();
    CNavRoute &operator=(const CNavRoute &other) __asm__("FUN_0833f170");
    CHBString toString() const __asm__("FUN_0833eb14");
    int getDescription(CNavStringList &lines) const __asm__("FUN_0833f304");
    void appendPoint(const CNavRoutePoint &point) __asm__("FUN_0813d140");
    void setId(int id) __asm__("FUN_0833eab6");
    void setName(const CHBString &name) __asm__("FUN_0833ea88");
    int size() const __asm__("FUN_08127124");
    const CNavRoutePoint &at(int index) const __asm__("FUN_0812fcb0");
    const CNavLocationDetails &getDestination(int index) const __asm__("FUN_08135994");

private:
    int m_data[34];
};

class CNavRouteRecord {
public:
    CNavRouteRecord();
    CNavRouteRecord(const CNavRouteRecord &other);
    ~CNavRouteRecord();
    CNavRouteRecord &operator=(const CNavRouteRecord &other) __asm__("FUN_0856acd0");
    void setRoute(const CNavRoute &route) __asm__("FUN_085cf6d4");
    void getRoute(CNavRoute &route) const __asm__("FUN_085cf08c");

private:
    int m_data[34];

public:
    int m_status;
};

#endif
