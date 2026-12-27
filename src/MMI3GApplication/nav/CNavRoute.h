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
#ifdef CNAVLOCATIONDETAILS_INLINE_DTOR
    ~CNavLocationDetails() {}
#else
    ~CNavLocationDetails();
#endif
    CNavLocationDetails &operator=(const CNavLocationDetails &other) __asm__("FUN_08344ee0");
    bool operator==(const CNavLocationDetails &other) const __asm__("FUN_08344e74");
    CHBString getTitle() const __asm__("FUN_08127100");
    void setTitle(const CHBString &title) __asm__("FUN_081358dc");
    void setLocation(const CNavLocation &location) __asm__("FUN_08344ad4");
    void setDescription(const CNavLocation &description) __asm__("FUN_0810f570");
    void setDetails(const CNavLocation &details) __asm__("FUN_0810f558");
    const CNavLocation &getLocation() const __asm__("FUN_0811e53c");
    const CNavLocation &getDescription() const __asm__("FUN_0811e52c");
    const CNavLocation &getDisplayLocation() const __asm__("FUN_0855e064");
    const CNavLocation &getDetails() const __asm__("FUN_081270ee");
    CHBString toString() const __asm__("FUN_08344cbc");
    CHBString getName() const __asm__("FUN_08344b70");

    CNavStringList &dump(CNavStringList &lines) const __asm__("FUN_08345450");
    int isSamePlace(const CNavLocationDetails &other) const __asm__("FUN_083450f0");
    int hasDisplayText() const __asm__("FUN_08344b08");
    int isFromMemory() const __asm__("FUN_08344bb4");

#ifdef CNAVLOCATIONDETAILS_INLINE_DTOR
    CNavLocation m_description;
    CNavLocation m_location;
    CNavLocation m_details;
    CHBString m_title;
#else
    int m_0;
    CNavLocation m_location;

private:
    int m_data[16];
#endif
};

class CNavRouteOptionFlags {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual int isFast();
    virtual int isShort();
    virtual int isEconomic();
    virtual int isDynamic();
};

class CNavRouteOption {
public:
    CNavRouteOption();
    explicit CNavRouteOption(int preference);
    explicit CNavRouteOption(short options);
    ~CNavRouteOption();
    CNavRouteOption &operator=(const CNavRouteOption &other) __asm__("FUN_0833e998");
    CNavRouteOption(const CNavRouteOption &other);
    CHBString toString() const __asm__("FUN_0833e0d8");
    CNavRouteOptionFlags &flags() { return *reinterpret_cast<CNavRouteOptionFlags *>(this); }
    int isFast() const __asm__("FUN_0833dee8");
    int isShort() const __asm__("FUN_0833df34");
    int isEconomic() const __asm__("FUN_0833df84");
    int isDynamic() const __asm__("FUN_0833dfd4");
    void setCriterion(int criterion) __asm__("FUN_0833d0d8");
    void setFast(int isOn) __asm__("FUN_0833deb4");
    void setShort(int isOn) __asm__("FUN_0833df00");
    void setEconomic(int isOn) __asm__("FUN_0833df4c");
    void setDynamic(int isOn) __asm__("FUN_0833df9c");
    bool operator!=(const CNavRouteOption &other) const __asm__("FUN_0833e9d8");

private:
    int m_data[3];
};

class CNavRoutePoint {
public:
    CNavRoutePoint();
    CNavRoutePoint(const CNavLocationDetails &details, const CNavRouteOption &option, int isActive);
    CNavRoutePoint &operator=(const CNavRoutePoint &other) __asm__("FUN_0833f540");
    ~CNavRoutePoint();
    CHBString toString() const __asm__("FUN_0833f418");
    CHBString getName() const __asm__("FUN_08127100");
    CNavStringList &describe(CNavStringList &lines) const __asm__("FUN_0833f6f0");
    const CNavLocation &getPosition() const __asm__("FUN_0855e064");
    void setPosition(const CNavLocation &position) __asm__("FUN_08d96388");
    void setDetails(const CNavLocation &details) __asm__("FUN_08d96374");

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
    bool operator!=(const CNavRoute &other) const __asm__("FUN_0833f0ec");
    bool operator==(const CNavRoute &other) const __asm__("FUN_0833f060");
    int isWaypointRoute() const __asm__("FUN_0833eac8");
    CNavStringList &describe(CNavStringList &lines) const __asm__("FUN_0833f304");
    CHBString toString() const __asm__("FUN_0833eb14");
    int getDescription(CNavStringList &lines) const __asm__("FUN_0833f304");
    void insertPoint(int index, const CNavRoutePoint &point) __asm__("FUN_0813d10c");
    void removePoint(int index) __asm__("FUN_0813a540");
    CNavRoutePoint &getPoint(int index) __asm__("FUN_08135994");
    void setOption(const CNavRouteOption &option) __asm__("FUN_0833ed14");
    void setType(int type) __asm__("FUN_0833ecd4");
    void appendPoint(const CNavRoutePoint &point) __asm__("FUN_0813d140");
    void prepareRestart() __asm__("FUN_081359a8");
    void removePoints() __asm__("FUN_08153734");
    void insertDestination(int index, const CNavLocationDetails &details) __asm__("FUN_0813d10c");
    unsigned getId() const __asm__("FUN_0833eaa4");
    CHBString getName() const __asm__("FUN_0833ea60");
    void setId(int id) __asm__("FUN_0833eab6");
    void setName(const CHBString &name) __asm__("FUN_0833ea88");
    int size() const __asm__("FUN_08127124");
    const CNavLocationDetails &getDetails(int index) const __asm__("FUN_0812fcb0");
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
