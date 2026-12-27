#ifndef CNAVLOCATION_H
#define CNAVLOCATION_H

#pragma interface
#include "CHBString.h"

void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

class CNavGeoPos {
public:
    CNavGeoPos();
    CNavGeoPos(const int &longitude, const int &latitude);
#ifdef CNAVGEOPOS_COPY
    CNavGeoPos(const CNavGeoPos &other);
#endif
    ~CNavGeoPos();
    bool operator==(const CNavGeoPos &other) const __asm__("FUN_08340448");
    CNavGeoPos &assign(const CNavGeoPos &other) __asm__("FUN_08340678");
    int getLongitude() const __asm__("FUN_080c0766");
    int getLatitude() const __asm__("FUN_080c0776");
    void setLongitude(const int &longitude) __asm__("FUN_08560078");
    CHBString toString() const __asm__("FUN_08340560");
    void setLatitude(const int &latitude) __asm__("FUN_0856008a");
    int isValid() const __asm__("FUN_08340494");

private:
    int m_longitude;
    int m_latitude;
};

class CNavVehiclePosition;

class CNavPosition {
public:
    CNavPosition();
    CNavPosition &operator=(const CNavPosition &other) __asm__("FUN_0833c9e0");
    const CNavGeoPos &getCoordinates() const __asm__("FUN_080f905e");
    void getVehiclePosition(CNavVehiclePosition &position) const __asm__("FUN_085ccdbc");
    void setHeading(int heading) __asm__("FUN_085cccc0");
    void setSpeed(int speed) __asm__("FUN_085cccd0");
    void setRadius(int radius) __asm__("FUN_085ccce0");
    void setCoordinates(const CNavGeoPos &coordinates) __asm__("FUN_085cccac");

private:
    CNavGeoPos m_coordinates;
    int m_data[3];
};

class CNavLocationEntry {
public:
    CNavLocationEntry();
    ~CNavLocationEntry();
    int getCriterion() const __asm__("FUN_0811e4a8");
    void setText(const CHBString &text) __asm__("FUN_0813ecc4");
    int getFormat() const __asm__("FUN_0811e4b8");
    CHBString getValue() const __asm__("FUN_0811e4c8");
    void setCriterion(int criterion) __asm__("FUN_081270de");
    CNavGeoPos getPosition() const __asm__("FUN_0811e4ec");
    int getSubtype() const __asm__("FUN_0811e4b8");
    void setName(const CHBString &name) __asm__("FUN_0813ecc4");
    void setSubtype(int subtype) __asm__("FUN_081517a8");
    void setPosition(const CNavGeoPos &position) __asm__("FUN_081517b8");

private:
    int m_data[5];
};

class CNavLocationEntryList;

struct SNavLDElement {
    void clear() { hbMemset(this, 0, sizeof(*this)); }

    int m_criterion;
    int m_4;
    int m_longitude;
    int m_latitude;
};

class CNavLocation {
public:
    CNavLocation();
    CNavLocation(const SNavLDElement *elements);
    CNavLocation(const CNavLocation &other);
    ~CNavLocation();
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_0834498c");
    bool operator==(const CNavLocation &other) const __asm__("FUN_0834483c");
    CHBString toString() const __asm__("FUN_083431e0");
    bool isEmpty() const __asm__("FUN_0811e510");
    void clear() __asm__("FUN_08343ec4");
    int size() const __asm__("FUN_083417e8");
    const CNavLocationEntry &at(int index) const __asm__("FUN_08343598");
    bool containsId(int criterion) const __asm__("FUN_08343500");
    bool contains(int criterion) const __asm__("FUN_0834351c");
    CNavLocationEntry &entry(int index) __asm__("FUN_08343ba4");
    int indexOf(int criterion) const __asm__("FUN_083434e8");
    int indexOf(int start, int criterion) const __asm__("FUN_0834348c");
    bool get(int criterion, CNavLocationEntry &entry) const __asm__("FUN_083438d0");
    bool get(int criterion, CNavGeoPos &position) const __asm__("FUN_0834393c");
    void set(const CNavLocationEntry &entry) __asm__("FUN_083440fc");
    CNavLocationEntryList &entries() __asm__("FUN_083417d8");
    void set(int criterion, const CNavGeoPos &position) __asm__("FUN_083441a0");
    void set(int criterion, const CHBString &value) __asm__("FUN_08344208");
    int append(const CNavLocation &location) __asm__("FUN_083440b0");
    void addSegment(const CHBString &segment) __asm__("FUN_08344270");
    bool getHouseNumber(CHBString &houseNumber) const __asm__("FUN_08343af8");
    bool getStreet(CHBString &street) const __asm__("FUN_08343b10");
    bool getHouseNumberRange(CHBString &range) const __asm__("FUN_08343b58");
    bool getCrossing(CHBString &crossing) const __asm__("FUN_08343b28");
    bool getPostalCode(CHBString &postalCode) const __asm__("FUN_08343abc");
    bool getCountryAbbreviation(CHBString &country) const __asm__("FUN_08343838");
    bool getCountrySetAbbreviation(CHBString &countrySet) const __asm__("FUN_083437a0");
    int extract(int criterion, CNavLocation &location) __asm__("FUN_08344110");
    CNavLocation withoutPercent() const __asm__("FUN_08343bb8");
    bool getTown(CHBString &town) const __asm__("FUN_08343b40");
    bool getCountry(CHBString &country) const __asm__("FUN_08343b70");
    void setTown(const CHBString &town) __asm__("FUN_0834430c");
    void setStreet(const CHBString &street) __asm__("FUN_083442f4");
    void setCountry(const CHBString &country) __asm__("FUN_08344324");
    void addValue(const CHBString &value) __asm__("FUN_0834428c");
    void addCriterion(const CHBString &criterion) __asm__("FUN_083442a8");
    void addDetail(const CHBString &detail) __asm__("FUN_083442dc");
    void insert(int index, int criterion, const CNavGeoPos &position) __asm__("FUN_08344408");
    void append(int index, const CNavLocationEntry &entry) __asm__("FUN_083443f0");
    void insert(int index, int criterion, const CHBString &value) __asm__("FUN_08344478");
    void removeFirst(int criterion) __asm__("FUN_083445d0");
    void removeDetails(int criterion) __asm__("FUN_083446a8");
    bool hasDetail(int criterion) const __asm__("FUN_08343748");
    bool getDetail(int criterion, CHBString &detail) const __asm__("FUN_083436bc");
    bool getText(int criterion, CHBString &text) const __asm__("FUN_08343a40");
    void setText(int criterion, const CHBString &text) __asm__("FUN_08343cbc");
    void removeField(int criterion) __asm__("FUN_0834462c");
    CHBString &readText(int criterion, CHBString &text) const __asm__("FUN_083439b8");
    void removeAt(int index) __asm__("FUN_083445a8");
    void removeLast(int criterion) __asm__("FUN_0834462c");
    void remove(int criterion) __asm__("FUN_08344734");

private:
    int m_data[8];
};

enum {
    NAV_LD_TOWN = 2,
    NAV_LD_STREET = 3,
    NAV_LD_CROSSING = 5,
    NAV_LD_NAV_ID = 121,
    NAV_LD_RADIUS = 123,
    NAV_LD_GEO_POS = 124,
    NAV_LD_DETAIL = 127,
    NAV_LD_POI_GEO_POS = 383,
    NAV_LD_TOWN_CHARACTERS = 518,
    NAV_LD_CRITERION = 4096,
    NAV_LD_VALUE = 4097
};

enum { NAV_STATE_VALID = 2 };

class CNavAttributeState {
public:
    operator int() const { return m_state; }

private:
    int m_state;
};

#endif
