/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CSectionTypesC1EPKii=0x08207834 _ZN13CHRISegmentIdC1Eisiicii=0x08213d6c strncpy=0x0804b1ac strncmp=0x0804b0cc */
#include "CGrmCommunication.h"
#include "CHRISegmentId.h"

extern const char s_noCommand[] __asm__("s_0941c1a0");
extern const char s_grm[] __asm__("s_0941c1bc");
extern const char s_otherCommand[] __asm__("s_0941c1c0");
extern const char s_scout[] __asm__("s_0941c1d8");
extern const char s_scoutFormat[] __asm__("s_0941c1e0");
extern const char s_scoutUnchanged[] __asm__("s_0941c1ec");
extern const char s_scout509[] __asm__("s_0941c214");
extern const char s_scoutUnknown[] __asm__("s_0941c22c");
extern const char s_scoutHermes[] __asm__("s_0941c250");
extern const char s_preferred[] __asm__("s_0941c264");
extern const char s_preferredFormat[] __asm__("s_0941c26c");
extern const char s_preferredFailed[] __asm__("s_0941c274");
extern const char s_preferredOff[] __asm__("s_0941c29c");
extern const char s_preferredOn[] __asm__("s_0941c2c4");
extern const char s_trailShow[] __asm__("s_0941c2e8");
extern const char s_trailShowFormat[] __asm__("s_0941c2f0");
extern const char s_trailShowSuccess[] __asm__("s_0941c2fc");
extern const char s_trailShowFailed[] __asm__("s_0941c310");
extern const char s_trailHide[] __asm__("s_0941c324");
extern const char s_trailHideFormat[] __asm__("s_0941c32c");
extern const char s_trailHideSuccess[] __asm__("s_0941c338");
extern const char s_trailHideFailed[] __asm__("s_0941c34c");
extern const char s_trailDelete[] __asm__("s_0941c360");
extern const char s_trailDeleteFormat[] __asm__("s_0941c368");
extern const char s_trailDeleteSuccess[] __asm__("s_0941c374");
extern const char s_trailDeleteFailed[] __asm__("s_0941c38c");
extern const char s_tourShow[] __asm__("s_0941c3a0");
extern const char s_tourShowFormat[] __asm__("s_0941c3a8");
extern const char s_tourShowSuccess[] __asm__("s_0941c3b4");
extern const char s_tourShowFailed[] __asm__("s_0941c3d0");
extern const char s_routeList[] __asm__("s_0941c3e8");
extern const char s_routeListFormat[] __asm__("s_0941c3f0");
extern const char s_routeListSuccess[] __asm__("s_0941c3fc");
extern const char s_routeListFailed[] __asm__("s_0941c414");
extern const char s_unknownCommand[] __asm__("s_0941c42c");

extern "C" char *strncpy(char *to, const char *from, unsigned size);
extern "C" int strncmp(const char *left, const char *right, unsigned size);
int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
void *hbMemset(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");
extern const short *lowerCase __asm__("d_09a610ec");

void selectScout(int implementation) __asm__("FUN_0821e4d4");
void notifyPreferredRoute(int isOn) __asm__("FUN_08216ad8");
int anyRoute() __asm__("FUN_08207824");

class CSectionTypes {
public:
    CSectionTypes(const int *types, int count);

private:
    const int *m_types;
    int m_count;
};

class CRouteManager {
public:
    int getHierarchicalRouteSections(int orderNumber, int orderType, const SGrmSender &sender, int route,
                                     const SPackedSegmentId *segment, char level, int getOption, int count, int skip,
                                     const volatile CSectionTypes &types, const SPackedSegmentId *scope, int isMapDisplay)
        __asm__("FUN_082011b8");
    int setTrailVisibility(int *visibility, const SPackedSegmentId *trail) __asm__("FUN_081feb04");
    int deleteTrail(int *visibility, const SPackedSegmentId *trail) __asm__("FUN_081feb6c");
};

class CGuidedTourSource {
public:
    virtual int isAvailable();
    virtual void pad1();
    virtual void pad2();
    virtual int setVisibility(const SPackedSegmentId *tour, int *visibility);
};

CGuidedTourSource *guidedTourSource() __asm__("FUN_08230edc");

struct SGrmSectionsMessage {
    enum { eTypes = 40 };

    int m_orderNumber;
    int m_orderType;
    int m_route;
    SGrmSender m_sender;
    int m_20;
    int m_count;
    int m_level;
    int m_getOption;
    SPackedSegmentId m_segment;
    int m_types[eTypes];
    int m_typeCount;
    SPackedSegmentId m_scope;
    int m_232[222];
};

class CGrmConsole {
public:
    const char *execute(const char *command) __asm__("FUN_08207848");

private:
    int m_0;
    CRouteManager *m_manager;
};

const char *CGrmConsole::execute(const char *command)
{
    if (!command)
        return s_noCommand;
    char name[9];
    hbMemset(name, 0, 8);
    strncpy(name, command, 9);
    for (int i = 0; i <= 6; i++)
        name[i] = lowerCase[name[i]];
    if (strncmp(name, s_grm, 3))
        return s_otherCommand;
    if (!strncmp(name, s_scout, 6)) {
        int implementation = 0;
        if (scanText(name, s_scoutFormat, &implementation) != 1)
            return s_scoutUnchanged;
        if (implementation == 0) {
            selectScout(0);
            return s_scout509;
        }
        if (implementation == 1) {
            selectScout(1);
            return s_scoutHermes;
        }
        return s_scoutUnknown;
    }
    if (!strncmp(name, s_preferred, 5)) {
        int isOn = 0;
        if (scanText(name, s_preferredFormat, &isOn) != 1)
            return s_preferredFailed;
        notifyPreferredRoute(isOn);
        if (!isOn)
            return s_preferredOff;
        return s_preferredOn;
    }
    if (!strncmp(name, s_trailShow, 6)) {
        int number;
        if (scanText(name, s_trailShowFormat, &number) == 1) {
            CHRISegmentId id(0, number, -1, -1, 1, 3, 0);
            SPackedSegmentId packed;
            id.pack(&packed);
            int visibility[5];
            visibility[0] = 1;
            if (m_manager->setTrailVisibility(visibility + 1, &packed))
                return s_trailShowSuccess;
            return s_trailShowFailed;
        }
    } else if (!strncmp(name, s_trailHide, 6)) {
        int number;
        if (scanText(name, s_trailHideFormat, &number) == 1) {
            CHRISegmentId id(0, number, -1, -1, 1, 3, 0);
            SPackedSegmentId packed;
            id.pack(&packed);
            int visibility[5];
            visibility[0] = 2;
            if (m_manager->setTrailVisibility(visibility + 1, &packed))
                return s_trailHideSuccess;
            return s_trailHideFailed;
        }
    } else if (!strncmp(name, s_trailDelete, 6)) {
        int number;
        if (scanText(name, s_trailDeleteFormat, &number) == 1) {
            CHRISegmentId id(0, number, -1, -1, 1, 3, 0);
            SPackedSegmentId packed;
            id.pack(&packed);
            int visibility[5];
            if (m_manager->deleteTrail(visibility, &packed))
                return s_trailDeleteSuccess;
            return s_trailDeleteFailed;
        }
    } else if (!strncmp(name, s_tourShow, 6)) {
        int number;
        if (scanText(name, s_tourShowFormat, &number) == 1) {
            CHRISegmentId id(0, number, -1, -1, 1, 8, 0);
            SPackedSegmentId packed;
            int visibility[5];
            visibility[0] = 1;
            id.pack(&packed);
            if (guidedTourSource()->setVisibility(&packed, visibility + 1))
                return s_tourShowSuccess;
            return s_tourShowFailed;
        }
    } else if (!strncmp(name, s_routeList, 6)) {
        int kind;
        if (scanText(name, s_routeListFormat, &kind) == 1) {
            SGrmSectionsMessage request;
            request.m_orderType = CGrmCommunication::GetRouteSectionsStart;
            request.m_20 = 1;
            if (kind <= 15)
                request.m_level = kind - 1;
            else
                request.m_level = kind;
            request.m_getOption = 160;
            request.m_count = 500;
            CHRISegmentId id(0, 0, -1, -1, 1, 1, 0);
            id.pack(&request.m_segment);
            int count = 0;
            request.m_types[count++] = 1;
            request.m_types[count++] = 2;
            request.m_types[count++] = 15;
            if (kind == 69) {
                request.m_types[count++] = 43;
            } else if (kind == 68) {
                request.m_types[count++] = 27;
                request.m_types[count++] = 28;
                request.m_types[count++] = 130;
                request.m_types[count++] = 135;
                request.m_types[count++] = 137;
                request.m_types[count++] = 138;
                request.m_types[count++] = 139;
                request.m_types[count++] = 141;
                request.m_types[count++] = 142;
                request.m_types[count++] = 143;
                request.m_getOption = 16;
                request.m_count = 50000;
            } else if (kind == 71) {
                request.m_types[count++] = 6;
                request.m_types[count++] = 9;
                request.m_types[count++] = 10;
                request.m_types[count++] = 13;
                request.m_types[count++] = 16;
                request.m_types[count++] = 20;
                request.m_types[count++] = 21;
                request.m_types[count++] = 25;
                request.m_types[count++] = 32;
                request.m_types[count++] = 33;
                request.m_types[count++] = 45;
                request.m_types[count++] = 128;
                request.m_types[count++] = 140;
                request.m_types[count++] = 142;
                request.m_types[count++] = 150;
                request.m_types[count++] = 151;
                request.m_types[count++] = 152;
                request.m_types[count++] = 153;
            } else {
                request.m_types[count++] = 3;
                request.m_types[count++] = 4;
                request.m_types[count++] = 9;
                request.m_types[count++] = 11;
                request.m_types[count++] = 14;
                request.m_types[count++] = 18;
                request.m_types[count++] = 46;
            }
            request.m_typeCount = count;
            volatile CSectionTypes types(request.m_types, request.m_typeCount);
            request.m_route = (int)anyRoute;
            if (m_manager->getHierarchicalRouteSections(0, 0, request.m_sender, request.m_route, &request.m_segment,
                                                        request.m_level, request.m_getOption, request.m_count, 0, types,
                                                        &request.m_scope, 0))
                return s_routeListSuccess;
            return s_routeListFailed;
        }
    }
    return s_unknownCommand;
}
