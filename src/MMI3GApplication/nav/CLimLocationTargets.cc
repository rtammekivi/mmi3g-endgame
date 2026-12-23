/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CLimPoiCategoriesC1Ev=0x08f0ae44 _ZN17CLimPoiCategoriesD1Ev=0x08f09fbc _ZN8CLimAreaC1Ev=0x08301d74 __movstrSI12_i4=0x0804d180 _ZGVZ14fillLinkTargetPK12CLimLocationP10SKdvTargetE10linkLoader=0x09d5e6f8 _ZZ14fillLinkTargetPK12CLimLocationP10SKdvTargetE10linkLoader=0x09d5e708 */
#include "CLimLocationTargets.h"
#include "../navcore/kdv/kdvData.h"

enum { NoName = 0x3ffff, FlagsOfName = 0xc0000000 };

class CLimPoiCategories {
public:
    CLimPoiCategories();
    ~CLimPoiCategories();
    void add(int category) __asm__("FUN_08f09bb8");
    unsigned getAmount() const __asm__("FUN_08f0a008");
    const int *getCategory(int index) const __asm__("FUN_08f0a018");
    void clear() __asm__("FUN_08f0a3a0");

private:
    int m_0[10];
};

extern const char lwtTraceInfo[] __asm__("d_09d5e734");
extern const char s_option[] __asm__("s_0991e3d8");
extern const char s_unsupportedOption[] __asm__("s_0991e3ec");
extern const char s_reserved[] __asm__("s_0991e40c");
extern const char s_scenicRoute[] __asm__("s_0991e418");
extern const char s_unsupportedAvoiding[] __asm__("s_0991e424");
extern const char s_slopes[] __asm__("s_0991e44c");
extern const char s_leftRightTurn[] __asm__("s_0991e454");
extern const char s_unknownOption[] __asm__("s_0991e464");
extern const char s_unknownPoiType[] __asm__("s_0991e47c");
extern const char s_noPoiName[] __asm__("s_0991e4e8");
extern const SNavPoint noPoint __asm__("d_0943586c");
extern const SNdlPlace placePlace __asm__("d_0991e51c");
extern bool hasPlaceLoader __asm__("d_09d5e700");
extern CNdlSharedLoader *placeLoader __asm__("d_09d5e70c");
extern CNdlContext *placeContext __asm__("d_09a5c160");

void lwtTrace(const char *channel, const char *format, ...) __asm__("FUN_08f0c568");
void initNavOption(SRouteOption *option) __asm__("FUN_08ed34a8");
int isNameId(unsigned name) __asm__("FUN_08282790");
unsigned findNearestPlace(const SNavPoint *position, int distance, const char *name, int *nearestDistance) __asm__("FUN_08ed9bd0");
unsigned short getArea(int x, int y) __asm__("FUN_0827fe68");
int openShortNames(void *list, const unsigned short *names, int count) __asm__("FUN_08f480b0");
unsigned findNearestName(void *list, const SNavPoint *position, int distance, int kind, const char *text, int *nearestDistance) __asm__("FUN_08ed9e78");

void readPoiCategories(int type, CLimPoiCategories *categories) __asm__("FUN_08f0a3b4");

int fillStreetTarget(const CLimLocation *location, SLimNameTarget *target)
{
    target->m_names.m_count = collectStreets(location, target->m_names.m_names, SLimNames::MaximumNames, 0);
    int house = location->getHouse();
    if (house) {
        CLimArea area;
        int index = findHouse(target->m_names.m_names, target->m_names.m_count, location->getHouse(), &target->m_position, &area);
        if (index >= 0) {
            target->m_houseNumber = location->getHouse();
            target->m_names.m_count = 1;
            target->m_names.m_names[0] = target->m_names.m_names[index];
            target->m_kind = SLimNameTarget::House;
            return 1;
        }
    } else if (location->isDistrict()) {
        SNavPoint minimum = noPoint;
        SNavPoint maximum = noPoint;
        int index = findCrossing(target->m_names.m_names, target->m_names.m_count, location->getName(), location->getStreet(),
                                 minimum, maximum, target->m_position, target->m_crossings.m_names, 0);
        if (index >= 0) {
            target->m_crossings.m_count = 1;
            target->m_names.m_count = 1;
            target->m_names.m_names[0] = target->m_names.m_names[index];
            target->m_kind = SLimNameTarget::Crossing;
            return 1;
        }
    }
    return target->m_names.m_count > 0;
}

void readRouteOptions(const int *options, int amount, SRouteOption *result)
{
    initNavOption(result);
    result->m_flags = 0;
    for (int i = 0; i < amount; i++) {
        lwtTrace(lwtTraceInfo, s_option, i, options[i]);
        switch (options[i]) {
        case 0:
            lwtTrace(lwtTraceInfo, s_unsupportedOption, s_reserved, options[i]);
            break;
        case 3:
            lwtTrace(lwtTraceInfo, s_unsupportedOption, s_scenicRoute, options[i]);
            break;
        case 1:
            result->m_isShort = 0;
            break;
        case 2:
            result->m_isShort = 1;
            break;
        case 0x80:
            result->m_mode = 2;
            break;
        case 4:
            result->m_criteria[0] = 2;
            break;
        case 10:
            result->m_criteria[0] = 1;
            break;
        case 5:
            result->m_criteria[1] = 2;
            break;
        case 11:
            result->m_criteria[1] = 1;
            break;
        case 6:
            result->m_criteria[2] = 2;
            break;
        case 12:
            result->m_criteria[2] = 1;
            break;
        case 7:
            result->m_criteria[3] = 2;
            break;
        case 13:
            result->m_criteria[3] = 1;
            break;
        case 0x83:
            result->m_criteria[4] = 2;
            break;
        case 0x93:
            result->m_criteria[4] = 1;
            break;
        case 0x82:
            result->m_criteria[5] = 2;
            break;
        case 0x92:
            result->m_criteria[5] = 1;
            break;
        case 0x85:
            result->m_criteria[6] = 2;
            break;
        case 0x95:
            result->m_criteria[6] = 1;
            break;
        case 0x86:
            result->m_criteria[7] = 2;
            break;
        case 0x96:
            result->m_criteria[7] = 1;
            break;
        case 9:
        case 15:
            lwtTrace(lwtTraceInfo, s_unsupportedAvoiding, s_slopes, options[i]);
            break;
        case 8:
        case 14:
            lwtTrace(lwtTraceInfo, s_unsupportedAvoiding, s_leftRightTurn, options[i]);
            break;
        case 0xf0:
            result->m_flags |= 1;
            break;
        case 0xb0:
            result->m_criteria[0] = 3;
            break;
        case 0xb1:
            result->m_criteria[1] = 3;
            break;
        case 0xb2:
            result->m_criteria[2] = 3;
            break;
        case 0xb3:
            result->m_criteria[3] = 3;
            break;
        case 0xb7:
            result->m_criteria[4] = 3;
            break;
        case 0xb6:
            result->m_criteria[5] = 3;
            break;
        case 0xb9:
            result->m_criteria[6] = 3;
            break;
        case 0xba:
            result->m_criteria[7] = 3;
            break;
        case 0xb5:
            lwtTrace(lwtTraceInfo, s_unsupportedAvoiding, s_slopes, options[i]);
            break;
        case 0xb4:
            lwtTrace(lwtTraceInfo, s_unsupportedAvoiding, s_leftRightTurn, options[i]);
            break;
        default:
            lwtTrace(lwtTraceInfo, s_unknownOption, options[i]);
            break;
        }
    }
}

void readPoiCategories(int type, CLimPoiCategories *categories)
{
    categories->clear();
    if (type > 0x500 && type < 0x1000) {
        categories->add(type - 0x501);
        return;
    }
    if (type >= 0x400 && type < 0x500) {
        categories->add(type - 0x400);
        return;
    }
    switch (type) {
    case 18:
        categories->add(73);
        break;
    case 17:
        categories->add(1);
        break;
    case 19:
        categories->add(2);
        break;
    case 20:
        categories->add(72);
        break;
    case 21:
        categories->add(18);
        break;
    case 22:
        categories->add(29);
        break;
    case 23:
        categories->add(46);
        break;
    case 24:
        categories->add(31);
        break;
    case 25:
        categories->add(57);
        break;
    case 26:
        categories->add(33);
        break;
    case 27:
        categories->add(54);
        break;
    case 28:
        categories->add(45);
        break;
    case 30:
        categories->add(17);
        break;
    case 31:
        categories->add(7);
        break;
    case 32:
        categories->add(15);
        break;
    case 33:
        categories->add(74);
        categories->add(40);
        categories->add(39);
        categories->add(38);
        break;
    case 37:
        categories->add(21);
        break;
    case 38:
        categories->add(5);
        break;
    case 39:
        categories->add(56);
        break;
    case 40:
        categories->add(6);
        break;
    case 29:
        categories->add(10);
        break;
    case 36:
        categories->add(20);
        break;
    case 35:
        categories->add(91);
        break;
    case 41:
        categories->add(96);
        break;
    case 64:
        categories->add(110);
        break;
    case 65:
        categories->add(84);
        break;
    case 66:
        categories->add(144);
        break;
    case 67:
        categories->add(82);
        break;
    case 68:
        categories->add(153);
        break;
    case 69:
        categories->add(146);
        break;
    case 70:
        categories->add(80);
        break;
    case 71:
        categories->add(111);
        break;
    case 72:
        categories->add(131);
        break;
    case 73:
        categories->add(112);
        break;
    case 74:
        categories->add(81);
        break;
    case 75:
        categories->add(117);
        break;
    case 76:
        categories->add(77);
        break;
    case 77:
        categories->add(118);
        break;
    case 78:
        categories->add(119);
        break;
    case 79:
        categories->add(113);
        break;
    case 80:
        categories->add(133);
        break;
    case 81:
        categories->add(122);
        break;
    case 83:
        categories->add(69);
        break;
    case 84:
        categories->add(123);
        break;
    case 85:
        categories->add(124);
        break;
    case 86:
        categories->add(114);
        break;
    case 87:
        categories->add(125);
        break;
    case 88:
        categories->add(79);
        break;
    case 89:
        categories->add(126);
        break;
    case 90:
        categories->add(83);
        break;
    case 91:
        categories->add(78);
        break;
    case 92:
        categories->add(127);
        break;
    case 93:
        categories->add(115);
        break;
    case 94:
        categories->add(116);
        break;
    case 95:
        categories->add(129);
        break;
    case 96:
        categories->add(85);
        break;
    case 97:
        categories->add(130);
        break;
    case 0x500:
        categories->add(-1);
        break;
    case 0x501:
        categories->add(-1);
        break;
    default:
        lwtTrace(lwtTraceInfo, s_unknownPoiType);
        categories->add(-1);
        break;
    }
}

int fillPlaceTarget(const CLimLocation *location, SLimNameTarget *target)
{
    if (!hasPlaceLoader) {
        placeLoader = getNdlLoader();
        hasPlaceLoader = true;
    }
    if (!placeContext)
        placeContext = placeLoader->getContext();
    placeLoader->lock(&placePlace, placeContext);
    const SNavPoint *position = location->getPoint(0);
    target->m_names.m_names[0] = findNearestPlace(position, 2000, location->getName(), 0);
    placeLoader->unlock(&placePlace, 300, placeContext);
    if (isNameId(target->m_names.m_names[0])) {
        target->m_names.m_count = 1;
        target->m_kind = SLimNameTarget::Place;
        return 1;
    }
    return 0;
}

inline int getSearchDistance(int category)
{
    switch (category) {
    case 1:
        return 500;
    case 2:
        return 5000;
    case 40:
    case 44:
        return 300;
    case 73:
        return 500;
    default:
        return 200;
    }
}

int fillPoiTarget(const CLimLocation *location, SLimNameTarget *target)
{
    CLimPoiCategories categories;
    readPoiCategories(location->getPoiType(), &categories);
    if (!categories.getAmount())
        return 0;
    int distance = getSearchDistance(*categories.getCategory(0));
    unsigned short area = getArea(location->getPoint(0)->m_x, location->getPoint(0)->m_y);
    unsigned name = NoName;
    char list[3916];
    openShortNames(list, &area, 1);
    for (unsigned i = 0; i < categories.getAmount(); i++) {
        name = findNearestName(list, location->getPoint(0), distance, *categories.getCategory(i), location->getName(), 0);
        if (isNameId(name))
            break;
    }
    if (!isNameId(name) || (name & FlagsOfName) != FlagsOfName)
        name = findNearestName(list, location->getPoint(0), distance, *categories.getCategory(0), s_noPoiName, 0);
    if (isNameId(name) && (name & FlagsOfName) == FlagsOfName) {
        target->m_names.m_count = 1;
        target->m_names.m_names[0] = name;
        return 1;
    }
    return 0;
}

struct SNearLink : public SKdvPoint, public SKdvAttributes {
};

struct SNearestLink {
    unsigned m_distance;
    int m_link;
    unsigned m_directions;
};

struct SLimLinkSearch {
    int m_0[17];
};

extern const SNdlPlace linkPlace __asm__("d_0991e4fc");
extern CNdlContext *linkContext __asm__("d_09a5c15c");

int movePosition(SNavPoint *position, int x, int y) __asm__("FUN_0827c5a4");
int findFirstLink(SLimLinkSearch *search, SNearLink *link, const SNavPoint *minimum, const SNavPoint *maximum) __asm__("FUN_08272044");
int findNextLink(SLimLinkSearch *search, SNearLink *link) __asm__("FUN_08271dbc");
unsigned getLinkDistance(const SNearLink *link, const SNearLink *shape, const SNavPoint *position, int mode) __asm__("FUN_08ed8e64");
int addTwid(SKdvTarget *target, unsigned twid) __asm__("FUN_08ecb944");
bool fillLinkTarget(const CLimLocation *location, SKdvTarget *target) __asm__("FUN_08f0aa88");

bool fillLinkTarget(const CLimLocation *location, SKdvTarget *target)
{
    enum { MaximumDistance = 10000, Margin = 50, TargetKind = 10 };

    unsigned i = 0;
    SNearestLink nearest[CLimLocation::MaximumPoints];
    SNavPoint minimum = *location->getPoint(0);
    SNavPoint maximum = minimum;
    unsigned amount = location->getPointAmount();
    for (; i < amount; i++) {
        nearest[i].m_distance = MaximumDistance;
        nearest[i].m_link = 0;
        nearest[i].m_directions = 0;
        const SNavPoint *point = location->getPoint(i);
        if (minimum.m_x > point->m_x)
            minimum.m_x = point->m_x;
        if (minimum.m_y > point->m_y)
            minimum.m_y = point->m_y;
        if (maximum.m_x < point->m_x)
            maximum.m_x = point->m_x;
        if (maximum.m_y < point->m_y)
            maximum.m_y = point->m_y;
    }
    movePosition(&minimum, -Margin, -Margin);
    movePosition(&maximum, Margin, Margin);
    static CNdlSharedLoader *linkLoader = getNdlLoader();
    if (!linkContext)
        linkContext = linkLoader->getContext();
    linkLoader->lock(&linkPlace, linkContext);
    SLimLinkSearch search;
    SNearLink link;
    int error = findFirstLink(&search, &link, &minimum, &maximum);
    while (!error) {
        for (i = 0; i < amount; i++) {
            unsigned distance = getLinkDistance(&link, (const SNearLink *)link.m_unknown4, location->getPoint(i), 0);
            if (distance < nearest[i].m_distance) {
                const SKdvAttributes &attributes = link;
                nearest[i].m_distance = distance;
                nearest[i].m_link = attributes.m_twid;
                nearest[i].m_directions = 0;
                int direction = attributes.m_direction;
                if ((link.m_class >> 3 & 3) - link.m_direction != 1)
                    nearest[i].m_directions = 1 << direction;
                if (link.m_direction + (link.m_class >> 3 & 3) != 2) {
                    int opposite = direction == 0;
                    nearest[i].m_directions |= 1 << opposite;
                }
            }
        }
        error = findNextLink(&search, &link);
    }
    linkLoader->unlock(&linkPlace, 386, linkContext);
    for (i = 0; i < amount; i++) {
        if (nearest[i].m_directions) {
            for (unsigned k = i + 1; k < amount; k++) {
                if (nearest[i].m_link == nearest[k].m_link)
                    nearest[k].m_directions = 0;
            }
            if (nearest[i].m_directions & 1)
                addTwid(target, link.m_twid);
            if (nearest[i].m_directions >> 1 & 1)
                addTwid(target, link.m_twid | 1);
        }
    }
    target->m_kind = TargetKind;
    *(SNavPoint *)&target->m_position = *location->getPoint(0);
    return target->m_count > 0;
}
