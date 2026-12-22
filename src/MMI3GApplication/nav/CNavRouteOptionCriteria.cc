/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavRouteOptionCriteria.h"
#include "CGNavDevUtil.h"

extern const char s_cGNavDevUtilCpp[] __asm__("s_098474a0");

int *navRouteCriteria(int *criteria, int &count, const CNavRouteOptionCriteria &options)
{
    int index = 0;
    if (count > 32)
        hbAssertFailed(1128, s_cGNavDevUtilCpp);
    if (options.isFast() && index < count)
        criteria[index++] = 0x1;
    if (options.isShort() && index < count)
        criteria[index++] = 0x2;
    if (options.isScenic() && index < count)
        criteria[index++] = 0x3;
    if (options.isWaypoint() && index < count)
        criteria[index++] = 0x81;
    if (options.isDynamic() && index < count)
        criteria[index++] = 0x80;
    if (options.avoidsMotorways() && index < count)
        criteria[index++] = 0x4;
    if (options.excludesMotorways() && index < count)
        criteria[index++] = 0xa;
    if (options.avoidsFerries() && index < count)
        criteria[index++] = 0x5;
    if (options.excludesFerries() && index < count)
        criteria[index++] = 0xb;
    if (options.avoidsTollRoads() && index < count)
        criteria[index++] = 0x6;
    if (options.excludesTollRoads() && index < count)
        criteria[index++] = 0xc;
    if (options.avoidsTunnels() && index < count)
        criteria[index++] = 0x7;
    if (options.excludesTunnels() && index < count)
        criteria[index++] = 0xd;
    if (options.avoidsLrt() && index < count)
        criteria[index++] = 0x8;
    if (options.excludesLrt() && index < count)
        criteria[index++] = 0xe;
    if (options.avoidsSlo() && index < count)
        criteria[index++] = 0x9;
    if (options.excludesSlo() && index < count)
        criteria[index++] = 0xf;
    if (options.avoidsVignettes() && index < count)
        criteria[index++] = 0x82;
    if (options.excludesVignettes() && index < count)
        criteria[index++] = 0x92;
    if (options.avoidsCt() && index < count)
        criteria[index++] = 0x83;
    if (options.excludesCt() && index < count)
        criteria[index++] = 0x93;
    if (options.avoidsTd() && index < count)
        criteria[index++] = 0x84;
    if (options.excludesTd() && index < count)
        criteria[index++] = 0x94;
    if (options.avoidsUnpavedRoads() && index < count)
        criteria[index++] = 0x85;
    if (options.excludesUnpavedRoads() && index < count)
        criteria[index++] = 0x95;
    if (options.avoidsBorders() && index < count)
        criteria[index++] = 0x86;
    if (options.excludesBorders() && index < count)
        criteria[index++] = 0x96;
    if (options.avoidsIpd() && index < count)
        criteria[index++] = 0x87;
    if (options.excludesIpd() && index < count)
        criteria[index++] = 0x97;
    if (options.isEta() && index < count)
        criteria[index++] = 0xf0;
    if (options.isDestinationCa() && index < count)
        criteria[index++] = 0xa2;
    if (options.prefersMotorways() && index < count)
        criteria[index++] = 0xb0;
    if (options.prefersFerries() && index < count)
        criteria[index++] = 0xb1;
    if (options.prefersTollRoads() && index < count)
        criteria[index++] = 0xb2;
    if (options.prefersTunnels() && index < count)
        criteria[index++] = 0xb3;
    if (options.prefersLrt() && index < count)
        criteria[index++] = 0xb4;
    if (options.prefersSlo() && index < count)
        criteria[index++] = 0xb5;
    if (options.prefersVignettes() && index < count)
        criteria[index++] = 0xb6;
    if (options.prefersCt() && index < count)
        criteria[index++] = 0xb7;
    if (options.prefersTd() && index < count)
        criteria[index++] = 0xb8;
    if (options.prefersUnpavedRoads() && index < count)
        criteria[index++] = 0xb9;
    if (options.prefersBorders() && index < count)
        criteria[index++] = 0xba;
    if (options.prefersIpd() && index < count)
        criteria[index++] = 0xbb;
    if (options.isFirstAlternative() && index < count)
        criteria[index++] = 0xf1;
    if (options.isSecondAlternative() && index < count)
        criteria[index++] = 0xf2;
    if (options.isThirdAlternative() && index < count)
        criteria[index++] = 0xf3;
    if (options.isFourthAlternative() && index < count)
        criteria[index++] = 0xf4;
    if (options.isTrailNp() && index < count)
        criteria[index++] = 0xf5;
    if (options.isTrailReverse() && index < count)
        criteria[index++] = 0xf6;
    if (options.isOptimal() && index < count)
        criteria[index++] = 0xf7;
    count = index;
    return criteria;
}

CNavRouteOptionCriteria &navRouteOption(CNavRouteOptionCriteria &options, const int *criteria, const int &count)
{
    options.setPreference(0);
    for (int i = 0; i < count; i++) {
        switch (criteria[i]) {
        case 0x1:
            options.setFast(1);
            break;
        case 0x2:
            options.setShort(1);
            break;
        case 0x3:
            options.setScenic(1);
            break;
        case 0x81:
            options.setWaypoint(1);
            break;
        case 0x80:
            options.setDynamic(1);
            break;
        case 0x4:
            options.setAvoidMotorways(1);
            break;
        case 0xa:
            options.setExcludeMotorways(1);
            break;
        case 0x5:
            options.setAvoidFerries(1);
            break;
        case 0xb:
            options.setExcludeFerries(1);
            break;
        case 0x6:
            options.setAvoidTollRoads(1);
            break;
        case 0xc:
            options.setExcludeTollRoads(1);
            break;
        case 0x7:
            options.setAvoidTunnels(1);
            break;
        case 0xd:
            options.setExcludeTunnels(1);
            break;
        case 0x8:
            options.setAvoidLrt(1);
            break;
        case 0xe:
            options.setExcludeLrt(1);
            break;
        case 0x9:
            options.setAvoidSlo(1);
            break;
        case 0xf:
            options.setExcludeSlo(1);
            break;
        case 0x82:
            options.setAvoidVignettes(1);
            break;
        case 0x92:
            options.setExcludeVignettes(1);
            break;
        case 0x83:
            options.setAvoidCt(1);
            break;
        case 0x93:
            options.setExcludeCt(1);
            break;
        case 0x84:
            options.setAvoidTd(1);
            break;
        case 0x94:
            options.setExcludeTd(1);
            break;
        case 0x85:
            options.setAvoidUnpavedRoads(1);
            break;
        case 0x95:
            options.setExcludeUnpavedRoads(1);
            break;
        case 0x86:
            options.setAvoidBorders(1);
            break;
        case 0x96:
            options.setExcludeBorders(1);
            break;
        case 0x87:
            options.setAvoidIpd(1);
            break;
        case 0x97:
            options.setExcludeIpd(1);
            break;
        case 0xf0:
            options.setEta(1);
            break;
        case 0xa2:
            options.setDestinationCa(1);
            break;
        case 0xb0:
            options.setPreferMotorways(1);
            break;
        case 0xb1:
            options.setPreferFerries(1);
            break;
        case 0xb2:
            options.setPreferTollRoads(1);
            break;
        case 0xb3:
            options.setPreferTunnels(1);
            break;
        case 0xb4:
            options.setPreferLrt(1);
            break;
        case 0xb5:
            options.setPreferSlo(1);
            break;
        case 0xb6:
            options.setPreferVignettes(1);
            break;
        case 0xb7:
            options.setPreferCt(1);
            break;
        case 0xb8:
            options.setPreferTd(1);
            break;
        case 0xb9:
            options.setPreferUnpavedRoads(1);
            break;
        case 0xba:
            options.setPreferBorders(1);
            break;
        case 0xbb:
            options.setPreferIpd(1);
            break;
        case 0xf1:
            options.setFirstAlternative(1);
            break;
        case 0xf2:
            options.setSecondAlternative(1);
            break;
        case 0xf3:
            options.setThirdAlternative(1);
            break;
        case 0xf4:
            options.setFourthAlternative(1);
            break;
        case 0xf5:
            options.setTrailNp(1);
            break;
        case 0xf6:
            options.setTrailReverse(1);
            break;
        case 0xf7:
            options.setOptimal(1);
            break;
        }
    }
    return options;
}
