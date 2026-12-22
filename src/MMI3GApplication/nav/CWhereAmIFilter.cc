/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CSegmentClassC1EPK10SCandidate=0x08229752 */
#include "CWhereAmICandidates.h"

class CSegmentClass {
public:
    CSegmentClass(const SCandidate *candidate);

    int isRamp() const __asm__("FUN_0822977c");
    int isHighway() const __asm__("FUN_08229794");
    int isMainRoad() const __asm__("FUN_082297b0");
    int isMinor() const __asm__("FUN_082298c2");
    int isNamed() const __asm__("FUN_08229910");

private:
    int m_class;
};

struct SRoadEntry {
    int isSet(int flag) const { return m_flags & flag; }

    int m_number;
    int m_flags;
    char m_name[1];
};

class CRoadList {
public:
    unsigned size() const __asm__("FUN_0822a5c0");
    const SRoadEntry *entry(unsigned index) const __asm__("FUN_0820f12c");
};

class CSignPostText {
public:
    int add(int id, const char *text) __asm__("FUN_08e9e688");
    int addFlag(int id) __asm__("FUN_08e9e750");
};

struct SHeading {
    unsigned char m_value;
};

struct SSegmentInfo {
    int m_0[3];
    SCandidate m_candidate;
};

int readSegmentInfo(unsigned segment, int direction, SSegmentInfo *info) __asm__("FUN_082731d4");
const unsigned char *headingValue(const unsigned char *heading) __asm__("FUN_0820e324");
short toDegrees(int heading) __asm__("FUN_08ed81d8");
int fixedDirection(const SCandidate *candidate, char *direction) __asm__("FUN_0820f284");
int directionOf(const SCandidate *candidate) __asm__("FUN_0820f298");
int oppositeDirection(int direction) __asm__("FUN_0820ed4a");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");

class CDirectionFilter {
public:
    int isWanted(const SCandidate *from, const SCandidate *to) __asm__("FUN_0820f938");
    int check(const SCandidate *from, const SCandidate *to) __asm__("FUN_0820fa98");
    void select(const SCandidate *candidate) __asm__("FUN_0820e9d4");
    int isDone() const __asm__("FUN_0820e290");
    int mode() const __asm__("FUN_0820e268");
    int limit() const __asm__("FUN_0820e2a4");

private:
    int m_0[270];
    int m_mode;
    int m_1084;
    char m_class;
    short m_flags;
};

int isFlagSet(const short *flags, int flag) __asm__("FUN_0820e990");
int isSameRoad(const SCandidate *from, const SCandidate *to) __asm__("FUN_0820e9a8");

typedef int (CDirectionFilter::*DirectionCheck)(const SCandidate *from, const SCandidate *to);

int searchSegments(unsigned segment, int direction, short maximum, int options, void *check, CDirectionFilter *first,
                   CDirectionFilter *second, int limit) __asm__("FUN_08270438");
extern "C" int checkDirection() __asm__("FUN_0820fa98");

class CWhereAmIFilter {
public:
    void addRoads(const CRoadList &roads, int isLast, CSignPostText &text) __asm__("FUN_0820f168");
    int search(const SCandidate *candidate, CDirectionFilter *filter) __asm__("FUN_0820f2e8");
    int drivingDirection(unsigned segment, SHeading heading) __asm__("FUN_0820fae8");
    void filter(int mode, SCandidateList *list) __asm__("FUN_0820f414");

private:
    void roadFlag(int number, int *flag) __asm__("FUN_0820f148");
    void remove(SCandidateList *list, int index) __asm__("FUN_0820edb8");

    int m_0[1562];
    short m_maximum;
    int m_6252[8];
    int m_speed;
};

extern const char s_speed[] __asm__("s_0941e14c");
int addSpeed(int *speed, const char *name, const SRoadEntry *entry, CSignPostText *text) __asm__("FUN_0828a114");

int isAgainstDirection(const SCandidate &candidate, int mode) __asm__("FUN_0820f3b4");

int isAgainstDirection(const SCandidate &candidate, int mode)
{
    int against = 0;
    char direction;
    if (fixedDirection(&candidate, &direction)) {
        if ((mode == 1 && direction != candidate.m_direction) || (mode == 2 && direction == candidate.m_direction))
            against = 1;
    }
    return against;
}

void CWhereAmIFilter::addRoads(const CRoadList &roads, int isLast, CSignPostText &text)
{
    for (unsigned i = 0; i < roads.size(); i++) {
        const SRoadEntry *entry = roads.entry(i);
        const char *name = (const char *)entry + 7;
        if (entry->isSet(0x80000)) {
            int flag;
            roadFlag(entry->m_number, &flag);
            text.add(1, name);
            text.addFlag(flag);
            addSpeed(&m_speed, s_speed, entry, &text);
        } else {
            text.add(1, name);
            text.addFlag(8202);
        }
        if (isLast)
            text.addFlag(12289);
    }
}

int CWhereAmIFilter::search(const SCandidate *candidate, CDirectionFilter *filter)
{
    int found = 0;
    filter->select(candidate);
    if (filter->isDone()) {
        found = 1;
    } else {
        int direction = directionOf(candidate);
        int wanted = -1;
        switch (filter->mode()) {
        case 0:
            wanted = -1;
            break;
        case 1:
            wanted = direction;
            break;
        case 2:
            wanted = oppositeDirection(direction);
            break;
        }
        if (searchSegments(candidate->m_segment, wanted, m_maximum, 7, (void *)checkDirection, filter, filter, filter->limit()) == 0
            && filter->isDone())
            found = 1;
    }
    return found;
}

int CWhereAmIFilter::drivingDirection(unsigned segment, SHeading heading)
{
    int result = 1;
    SSegmentInfo info;
    char direction;
    if (segment && readSegmentInfo(segment, 1, &info) == 0) {
        if (fixedDirection(&info.m_candidate, &direction))
            result = direction;
        else if (headingDifference(toDegrees(*headingValue(&heading.m_value)), info.m_candidate.m_heading) > 90)
            result = oppositeDirection(1);
    }
    return result;
}

void CWhereAmIFilter::filter(int mode, SCandidateList *list)
{
    int minorRoads = 0;
    for (int i = 0; i < list->m_count;) {
        CSegmentClass candidate(&list->m_candidates[i]);
        CSegmentClass current(&list->m_current);
        if ((!current.isRamp() && candidate.isRamp()) || (minorRoads && candidate.isMinor())
            || isAgainstDirection(list->m_candidates[i], mode)
            || !isConnected(&list->m_current, &list->m_candidates[i], mode)) {
            remove(list, i);
        } else {
            i++;
            if (candidate.isMinor())
                minorRoads++;
        }
    }
}

int CDirectionFilter::isWanted(const SCandidate *from, const SCandidate *to)
{
    CSegmentClass road(to);
    bool wanted = m_class == -1 || ((to->m_attributes >> 10) & 7) == m_class;
    bool onMainRoad = wanted && (!isFlagSet(&m_flags, 1) || road.isMainRoad());
    bool onHighway = onMainRoad && (!isFlagSet(&m_flags, 2) || road.isHighway());
    bool named = onHighway && (!isFlagSet(&m_flags, 4) || road.isNamed());
    bool allowed = named && (!isFlagSet(&m_flags, 8) || !isAgainstDirection(*to, m_mode));
    bool connected = allowed && (!isFlagSet(&m_flags, 16) || isConnected(from, to, m_mode));
    return connected && (!isFlagSet(&m_flags, 32) || !isSameRoad(from, to));
}
