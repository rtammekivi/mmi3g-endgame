/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN12CSearchFlagsC1Ev=0x0820f25c _ZN16CDirectionSearchC1EiiiRK12CSearchFlags=0x0820e910 _ZN11CNameResultD1Ev=0x08226760 _ZN12CAddressNameC1Ev=0x08227294 _ZN12CNodeAddressC1Ev=0x0820e17c _ZN9CRoadListC1Ei=0x0822a618 _ZN9CRoadListD1Ev=0x0822a574 _ZN10CTextValueC1EPKc=0x08e9d280 _ZN14CPositionValueC1Eii=0x08e9d2a8 _ZN12CNumberValueC1ERKi=0x082109b0 _ZN10CSideValueC1ERKc=0x08210a20 _ZN14CNavCoordinateC1Ev=0x0820827c _ZN13CSignPostTextC1Ev=0x0821127c _ZN13CSignPostTextD1Ev=0x082112d4 */
#include "CWhereAmI.h"
#include "navTrace.h"

extern const char s_nameFailed[] __asm__("s_0941e404");
extern const char s_countryFailed[] __asm__("s_0941e44c");
extern const char s_positionFailed[] __asm__("s_0941e48c");
extern const char s_distanceFailed[] __asm__("s_0941e4b4");
extern const char s_drivingSideFailed[] __asm__("s_0941e4d8");

int readAddressName(const CAddressName *address, char *text, int option) __asm__("FUN_08223e38");
const char *countryName(int country, int language) __asm__("FUN_08281d90");
int addLimits(int *speed, int countryId, CSignPostText *text) __asm__("FUN_08289cdc");

static inline int addNumberValue(CSelectionCriteria &criteria, int criterion, int number)
{
    CNumberValue value(number);
    return criteria.add(criterion, value);
}

static inline int addSideValue(CSelectionCriteria &criteria, int criterion, int side)
{
    CSideValue value(side);
    return criteria.add(criterion, value);
}

void CWhereAmI::addName(const CAddressName *address, const int &criterion, CSelectionCriteria &criteria)
{
    char name[224];
    int added = 0;
    if (readAddressName(address, name, 1))
        added = criteria.add(criterion, CTextValue(name)) >= 0;
    else
        name[0] = 0;
    if (!added)
        navTrace(whereAmITrace, s_nameFailed, criterion, address->cityId(), address->streetId(), name);
}

void CWhereAmI::addAddress(const CAddressName *address, int isLast, CSelectionCriteria &criteria, CSignPostText &text)
{
    if (isOptionSet(0x1000)) {
        if (address->isCity()) {
            addText(address, isLast, 8203, text);
        } else if (address->isDistrict()) {
            addText(address, isLast, 8204, text);
        } else {
            if (address->isRoad()) {
                CRoadList roads(address->positionId());
                addRoads(roads, isLast, text);
            } else if (address->isJunction()) {
                addText(address, isLast, 8200, text);
            }
            if (address->isNamed()) {
                CAddressName name;
                name.set(CNodeAddress(), address->cityType(), address->streetType(), address->nameId(),
                         address->countryId(), address->positionId());
                addText(&name, isLast, 8202, text);
            }
            if (!address->isNamed() && !address->isEmpty())
                addText(address, isLast, 8193, text);
        }
    } else if (address->isCity()) {
        addName(address, 17, criteria);
    } else if (address->isDistrict()) {
        addName(address, 19, criteria);
    } else if (isLast) {
        addName(address, 3, criteria);
    } else {
        addName(address, 4, criteria);
    }
}

void CWhereAmI::addDirection(const SPositionBlock *block, int isLast, CDirectionSearch *direction,
                             CSelectionCriteria &criteria, CSignPostText &text)
{
    if (search(&block->m_candidate, direction)) {
        CAddressName address;
        find(direction->candidate(), &address);
        addAddress(&address, isLast, criteria, text);
    }
}

void CWhereAmI::addJunction(const CVicinityDescription &vicinity, CSelectionCriteria &criteria, CSignPostText &text)
{
    const SPositionBlock *block = vicinity.block();
    CSearchFlags flags;
    flags.set(1);
    flags.set(4);
    flags.set(8);
    flags.set(16);
    CDirectionSearch ahead(3, 0, -1, flags);
    addDirection(block, 0, &ahead, criteria, text);
    CDirectionSearch behind(12, 0, -1, flags);
    addDirection(block, 0, &behind, criteria, text);
}

void CWhereAmI::addAddresses(const CVicinityDescription &vicinity, int direction, CSelectionCriteria &criteria,
                             CSignPostText &text, int *isRoadAdded)
{
    if (vicinity.isValid()) {
        const CAddressList *addresses = vicinity.addresses();
        for (unsigned i = 0; i < addresses->size(); i++) {
            const CAddressName *address = addresses->at(i);
            if (address->isCountry())
                addCountryText(address, criteria, text);
            if (address->isResolved() && !*isRoadAdded) {
                addEntry(6, address->nameId(), criteria, text);
                *isRoadAdded = 1;
            }
            if (!address->positionId())
                break;
        }
    }
}

void CWhereAmI::addCountry(const int &country, CSelectionCriteria &criteria)
{
    int added = 0;
    int language = 1;
    if (country) {
        language = guidanceLanguage();
        const char *name = countryName(country, language);
        if (name)
            added = criteria.add(1, CTextValue(name)) >= 0;
    }
    if (!added)
        navTrace(whereAmITrace, s_countryFailed, country, language);
}

void CWhereAmI::addPosition(const SSearchPoint *position, CSelectionCriteria &criteria)
{
    CNavCoordinate coordinate;
    toNavigation(*(const SNavPoint *)position, &coordinate);
    CPositionValue value(coordinate.m_longitude, coordinate.m_latitude);
    if (criteria.add(124, value) < 0)
        navTrace(whereAmITrace, s_positionFailed, coordinate.m_longitude, coordinate.m_latitude);
}

void CWhereAmI::addDistance(int distance, CSelectionCriteria &criteria)
{
    if (addNumberValue(criteria, 122, distance) < 0)
        navTrace(whereAmITrace, s_distanceFailed, distance);
}

void CWhereAmI::addDrivingSide(const SPositionBlock *block, CSelectionCriteria &criteria)
{
    int side = ((const SRoadSegment *)block)->isSet(0x100) ? 1 : 2;
    if (addSideValue(criteria, 276, side) < 0)
        navTrace(whereAmITrace, s_drivingSideFailed, side);
}

void CWhereAmI::addVicinity(const CVicinityDescription &vicinity, CSelectionCriteria &criteria, CSignPostText &text)
{
    if (vicinity.isValid()) {
        addCities(vicinity, criteria, text);
        const CAddressName *address = vicinity.address();
        addAddress(address, 1, criteria, text);
        addPosition(vicinity.position(), criteria);
        addDistance(vicinity.distance(), criteria);
        addDrivingSide(vicinity.block(), criteria);
    }
}

void outputText(CWhereAmI *whereAmI, CSignPostText *text, CSelectionCriteria *criteria) __asm__("FUN_0820f0d4");

void CWhereAmI::addCurrent(const CVicinityDescription &vicinity, CSelectionCriteria &criteria)
{
    if (vicinity.isValid()) {
        CSignPostText text;
        addVicinity(vicinity, criteria, text);
        if (vicinity.isRoadKnown()) {
            if (vicinity.isComplete()) {
                addExit(vicinity, 2, criteria, text);
            } else {
                int isJunction = vicinity.isJunction();
                if (isJunction) {
                    addJunction(vicinity, criteria, text);
                    addRoad(vicinity, 0, criteria, text);
                    addExit(vicinity, 2, criteria, text);
                } else {
                    addJunction(vicinity, criteria, text);
                    int isRoadAdded = isJunction;
                    addAddresses(vicinity, 0, criteria, text, &isRoadAdded);
                }
            }
        } else {
            int isRamp = vicinity.isRamp();
            if (isRamp) {
                addExit(vicinity, 2, criteria, text);
            } else if (vicinity.isSquare()) {
                int isRoadAdded = isRamp;
                addAddresses(vicinity, 0, criteria, text, &isRoadAdded);
            }
        }
        outputText(this, &text, &criteria);
    }
}

void CWhereAmI::addAll(const CVicinityDescription &current, const CVicinityDescription &ahead,
                       const CVicinityDescription &behind, SVicinityTexts *texts, int mode)
{
    if (!isOptionSet(0x8000))
        addCurrent(current, *(CSelectionCriteria *)&texts->m_texts[0]);
    if (!isOptionSet(0x4000)) {
        switch (mode) {
        case 2:
            addSide(ahead, 2, *(CSelectionCriteria *)&texts->m_texts[1]);
            break;
        case 1:
            addCurrent(current, *(CSelectionCriteria *)&texts->m_texts[1]);
            break;
        default:
            addSide(ahead, 2, *(CSelectionCriteria *)&texts->m_texts[1]);
            break;
        }
    }
    if (!isOptionSet(0x2000))
        addSide(behind, 1, *(CSelectionCriteria *)&texts->m_texts[2]);
}
