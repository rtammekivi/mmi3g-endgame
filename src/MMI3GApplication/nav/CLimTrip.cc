/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CLimLocationC1Ev=0x08f09bd8 _ZN12CLimIteratorD1Ev=0x0820ed16 __movstrSI12_i4=0x0804d180 */
#include "CLimLocationTargets.h"

enum { NoHandle = 0xff, NoList = -1, Failed = -1 };

struct SKdvTarget {
    int m_0[30];
};

struct SViaPoint {
    int m_0[7];
    short m_28;
};

struct SViaPointSearch {
    enum { NameSize = 50 };

    int m_0[12];
    char m_point[30];
    char m_name[NameSize];
};

bool fillLinkTarget(const CLimLocation *location, SKdvTarget *target) __asm__("FUN_08f0aa88");

class CTargetNumbers {
public:
    int allocate(const CLimList *list, int *isKnown) __asm__("FUN_09389908");
    void release(int target) __asm__("FUN_09389c20");
};

class CLimTrip {
public:
    enum State { Closed, Open, Restarted };

    int start(const CLimList *list, int handle, const int *options, int amount) __asm__("FUN_08f0b064");
    void close() __asm__("FUN_08f09da0");

private:
    int m_state;
    int m_trip;
    int m_viaList;
};

CTargetNumbers *getTargetNumbers() __asm__("FUN_09389890");
int acquireTrip() __asm__("FUN_08ed0b48");
void invalidateTrip(int trip) __asm__("FUN_08ed11ac");
int segmentCount(int trip) __asm__("FUN_08ed1098");
int insertSegment(int trip, int position, int target, int viaList, int navOption, int value) __asm__("FUN_08ed1cdc");
int findFreeViaList() __asm__("FUN_08ed1860");
int findFreeOption() __asm__("FUN_08ed1954");
int openViaList(int list) __asm__("FUN_08ed087c");
int addViaPoint(int list, const char *point) __asm__("FUN_08ed089c");
int closeViaList(int list) __asm__("FUN_08ed08ac");
int findFirstViaPoint(SViaPointSearch *search, const SNavPoint *first, const SNavPoint *last) __asm__("FUN_08f47b5c");
int findNextViaPoint(SViaPointSearch *search) __asm__("FUN_08f47dc8");
int compareNames(const char *first, const char *second) __asm__("FUN_08277cd4");
int deleteNameTarget(int number) __asm__("FUN_08ecbf08");
int deleteTarget(int number) __asm__("FUN_08ecb8b0");
int readTarget(int number, SKdvTarget *target) __asm__("FUN_08ecb728");
int writeTarget(int number, const SKdvTarget *target) __asm__("FUN_08ecb604");
void clearNameTarget(SLimNameTarget *target) __asm__("FUN_08ecbe94");
int writeNameTarget(int number, const SLimNameTarget *target) __asm__("FUN_08ecbca8");
int twidsOfNames(int targetNumber, int number, const SNavPoint *position) __asm__("FUN_08ed4bfc");
int writeNavOption(int number, const SRouteOption *option) __asm__("FUN_08ed35b8");

int CLimTrip::start(const CLimList *const list, int handle, const int *options, int amount)
{
    int isValid = 1;
    CLimLocation location;
    for (CLimIterator i = list->begin(); i != list->end(); ++i)
        location.read(*i);
    if (m_state == Restarted)
        close();
    if (m_state == Closed) {
        if ((handle != 0 && handle != NoHandle) != 0)
            return Failed;
        m_trip = acquireTrip();
        invalidateTrip(m_trip);
        m_state = Open;
    }
    if (location.isDestination()) {
        if (m_viaList == NoList) {
            m_viaList = findFreeViaList();
            if (m_viaList == NoList || openViaList(m_viaList) < 0) {
                m_viaList = NoList;
                return Failed;
            }
        }
        SNavPoint position = noPoint;
        SViaPointSearch search;
        int result;
        if (findFirstViaPoint(&search, &position, &position))
            goto fail;
            do {
                result = compareNames(search.m_name, location.getName());
                if (!result)
                    break;
                if (findNextViaPoint(&search))
                    goto fail;
            } while (true);
        if (result >= addViaPoint(m_viaList, search.m_point))
            return (unsigned char)(m_trip + 1);
fail:
        return Failed;
    }
    CTargetNumbers *numbers = getTargetNumbers();
    int isKnown = 0;
    int target = numbers->allocate(list, &isKnown);
    if (handle == NoHandle)
        m_state = Restarted;
    if (!isKnown) {
        deleteNameTarget(target);
        deleteTarget(target);
        if (location.isPosition()) {
            SKdvTarget link;
            readTarget(target, &link);
            isValid = isValid && fillLinkTarget(&location, &link);
            isValid = isValid && writeTarget(target, &link) >= 0;
        } else {
            SLimNameTarget name;
            clearNameTarget(&name);
            if (location.isPoi())
                isValid = isValid && fillPoiTarget(&location, &name);
            else if (location.isPlace())
                isValid = isValid && fillPlaceTarget(&location, &name);
            else if (location.hasStreet())
                isValid = isValid && fillStreetTarget(&location, &name);
            else
                isValid = 0;
            isValid = isValid && writeNameTarget(target, &name) >= 0;
            isValid = isValid && twidsOfNames(target, target, 0) >= 0;
        }
    }
    int option = findFreeOption();
    if (isValid) {
        SRouteOption routeOption;
        readRouteOptions(options, amount, &routeOption);
        isValid = writeNavOption(option, &routeOption) >= 0;
    }
    int isInserted = 0;
    if (isValid) {
        if (insertSegment(m_trip, segmentCount(m_trip), target, m_viaList == NoList ? 0 : m_viaList, option, 0) >= 0)
            isInserted = 1;
    }
    if (m_viaList != NoList) {
        closeViaList(m_viaList);
        m_viaList = NoList;
    }
    if (!isInserted) {
        numbers->release(target);
        return Failed;
    }
    return (unsigned char)(m_trip + 1);
}
