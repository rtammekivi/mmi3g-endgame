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
    CNavLocationDetails(const CNavLocation &description, const CNavLocation &location, const CNavLocation &details, const CHBString &title);
    ~CNavLocationDetails();
    CNavLocationDetails &operator=(const CNavLocationDetails &other) __asm__("FUN_08344ee0");
    bool operator==(const CNavLocationDetails &other) const __asm__("FUN_08344e74");
    void setLocation(const CNavLocation &location) __asm__("FUN_08344ad4");
    void setDescription(const CNavLocation &description) __asm__("FUN_0810f570");
    void setDetails(const CNavLocation &details) __asm__("FUN_0810f558");
    const CNavLocation &getLocation() const __asm__("FUN_0811e53c");
    const CNavLocation &getDescription() const __asm__("FUN_0811e52c");
    const CNavLocation &getDetails() const __asm__("FUN_081270ee");

    CHBString toString() const __asm__("FUN_08344cbc");
    CNavStringList &dump(CNavStringList &lines) const __asm__("FUN_08345450");
    CHBString getTitle() const __asm__("FUN_08127100");
    void setTitle(const CHBString &title) __asm__("FUN_081358dc");
    int isSamePlace(const CNavLocationDetails &other) const __asm__("FUN_083450f0");
    int hasDisplayText() const __asm__("FUN_08344b08");
    int isFromMemory() const __asm__("FUN_08344bb4");

    int m_0;
    CNavLocation m_location;

private:
    int m_data[16];
};

class CNavRouteOption {
public:
    CNavRouteOption();
    ~CNavRouteOption();
    CNavRouteOption &operator=(const CNavRouteOption &other) __asm__("FUN_0833e998");
    CHBString toString() const __asm__("FUN_0833e0d8");
    bool operator!=(const CNavRouteOption &other) const __asm__("FUN_0833e9d8");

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
    CNavRoute(const CNavRoute &other);
    explicit CNavRoute(const CNavRoutePoint &point);
    ~CNavRoute();
    CNavRoute &operator=(const CNavRoute &other) __asm__("FUN_0833f170");
    CHBString toString() const __asm__("FUN_0833eb14");
    void appendPoint(const CNavRoutePoint &point) __asm__("FUN_0813d140");
    void prepareRestart() __asm__("FUN_081359a8");
    void removePoints() __asm__("FUN_08153734");
    void insertDestination(int index, const CNavLocationDetails &details) __asm__("FUN_0813d10c");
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
