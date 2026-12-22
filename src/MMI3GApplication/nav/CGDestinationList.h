#ifndef CGDESTINATIONLIST_H
#define CGDESTINATIONLIST_H

#pragma interface

#include "CGRouteOptions.h"
#include "CHBList.h"

enum EDestinationType {
    DT_Hard = 1,
    DT_Soft = 2,
    DT_WayPoint = 128
};

class CGRouteOptionsValue : public CGRouteOptions {
public:
    CGRouteOptionsValue();
    ~CGRouteOptionsValue();
    bool operator==(const CGRouteOptionsValue &options) const __asm__("FUN_0833e9b4");
    CGRouteOptionsValue &operator=(const CGRouteOptionsValue &options) __asm__("FUN_0833e998");
};

class CGLocation {
public:
    CHBString toString() const __asm__("FUN_08344cbc");
    CHBList<CHBString> &dump(CHBList<CHBString> &lines) const __asm__("FUN_08345450");
    bool operator==(const CGLocation &location) const __asm__("FUN_08344e74");
    CGLocation &operator=(const CGLocation &location) __asm__("FUN_08344ee0");

private:
    int m_0[25];
};

class CGDestination : public CGLocation {
public:
    CGDestination(const CGLocation &location, const CGRouteOptionsValue &options, EDestinationType type);
    ~CGDestination();
    int type() const { return m_type; }
    void setOptions(const CGRouteOptionsValue &options) { m_options = options; }
    CHBString toString() const __asm__("FUN_0833f418");
    bool operator==(const CGDestination &destination) const __asm__("FUN_0833f4e8");
    CGDestination &operator=(const CGDestination &destination) __asm__("FUN_0833f540");
    CHBList<CHBString> &dump(CHBList<CHBString> &lines) const __asm__("FUN_0833f6f0");

private:
    CGRouteOptionsValue m_options;
    int m_type;
};

class CGDestinationEntries {
public:
    CGDestinationEntries();
    ~CGDestinationEntries();
    int count() const { return m_count; }
    CGDestination &operator[](int i) __asm__("FUN_0813595c");
    const CGDestination &operator[](int i) const __asm__("FUN_0812fc78");
    void append(const CGDestination &destination) __asm__("FUN_0813d124");
    bool operator==(const CGDestinationEntries &entries) const __asm__("FUN_0833f034");
    CGDestinationEntries &operator=(const CGDestinationEntries &entries) __asm__("FUN_0833f130");

private:
    int m_count;
    int m_4[31];
};

class CGDestinationList : public CGDestinationEntries {
public:
    CGDestinationList(const CGLocation &location, const CGRouteOptionsValue &options);
    CGDestinationList(const CGDestination &destination);
    CGDestinationList(const CGDestinationList &list);
    ~CGDestinationList();
    CHBString name() const __asm__("FUN_0833ea60");
    int size() const __asm__("FUN_08127124");
    int waypointCount() const __asm__("FUN_0833eac8");
    CHBString toString() const __asm__("FUN_0833eb14");
    void setOptions(const CGRouteOptionsValue &options) __asm__("FUN_0833ed14");
    bool operator==(const CGDestinationList &list) const __asm__("FUN_0833f060");
    CGDestinationList &operator=(const CGDestinationList &list) __asm__("FUN_0833f170");
    CHBList<CHBString> &dump(CHBList<CHBString> &lines) const __asm__("FUN_0833f304");

private:
    CHBString m_name;
    int m_id;
};

#endif
