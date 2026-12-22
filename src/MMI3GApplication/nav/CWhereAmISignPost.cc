/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN12CSearchFlagsC1Ev=0x0820f25c _ZN16CDirectionSearchC1EiiiRK12CSearchFlags=0x0820e910 _ZN11CNameResultD1Ev=0x08226760 */
#include "navTrace.h"

extern char whereAmITrace[] __asm__("d_09b9e70c");
extern const char s_signPostFailed[] __asm__("s_0941e32c");
extern const char s_nameFailed[] __asm__("s_0941e3b8");

enum { eNameLength = 224 };

int readName(int nameId, char *text, unsigned size) __asm__("FUN_08279acc");

class CSignPostText {
public:
    int add(int id, const char *text) __asm__("FUN_08e9e688");
    int addFlag(int id) __asm__("FUN_08e9e750");
};

class CSelectionCriteria;

class CNameList {
public:
    unsigned size() const __asm__("FUN_08226658");
    int nameId(unsigned index) const __asm__("FUN_082266f8");
    int type(unsigned index) const __asm__("FUN_08226710");
};

class CNameResult {
public:
    ~CNameResult();

private:
    int m_data[70];
};

class CSearchFlags {
public:
    CSearchFlags();
    void set(int flag) __asm__("FUN_0820f26e");

private:
    short m_flags;
};

class CDirectionSearch {
public:
    CDirectionSearch(int type, int direction, int limit, const CSearchFlags &flags);

    const CNameList *names() const __asm__("FUN_0820e240");
    int type() const __asm__("FUN_0820e27c");
    int isDone() const __asm__("FUN_0820e290");
    void select(const void *candidate) __asm__("FUN_0820e9d4");
    int isWanted(const void *from, const void *to) __asm__("FUN_0820f938");
    int check(const void *from, const void *to) __asm__("FUN_0820fa98");

private:
    int m_0[200];
    CNameResult m_result;
    int m_1080[18];
};

class CVicinity;

class CAddressName {
public:
    int isResolved() const __asm__("FUN_08227698");
    int nameId() const __asm__("FUN_08227470");
    int cityId() const __asm__("FUN_082273dc");
    int streetId() const __asm__("FUN_082273ec");
};

const CAddressName *vicinityAddress(const CVicinity *vicinity) __asm__("FUN_0820e208");
const char *vicinityPosition(const CVicinity *vicinity) __asm__("FUN_0820e1e6");
int readAddressName(const CAddressName *address, char *text, int option) __asm__("FUN_08223e38");

class CWhereAmI {
public:
    int isOptionSet(int option) const __asm__("FUN_0820ecfe");
    int search(const char *position, CDirectionSearch *search) __asm__("FUN_0820f2e8");
    int criterionOf(int type) const __asm__("FUN_0820fb78");
    int signPostOf(int type) const __asm__("FUN_0820fbbc");
    void addEntryWithNid(int signPostId, int nameId, CSignPostText &text) __asm__("FUN_0820fbd4");
    void addCriterionWithNid(int criterion, int nameId, CSelectionCriteria &criteria) __asm__("FUN_0820fc4c");
    void addEntry(int type, int nameId, CSelectionCriteria &criteria, CSignPostText &text) __asm__("FUN_0820fce0");
    void addDirection(const char *position, CDirectionSearch *search, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_0820fd60");
    void addRoad(const CVicinity *vicinity, int direction, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_0820fe08");
    void addExit(const CVicinity *vicinity, int direction, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_0820fefc");
    void addName(const CAddressName *address, int signPostId, CSignPostText &text) __asm__("FUN_0820ffac");
};

int CDirectionSearch::check(const void *from, const void *to)
{
    int result = 3;
    if (isWanted(from, to)) {
        select(to);
        if (isDone())
            result = 1;
    } else {
        result = 2;
    }
    return result;
}

int CWhereAmI::criterionOf(int type) const
{
    switch (type) {
    case 6:
        return 274;
    case 3:
        return 19;
    case 12:
        return 17;
    case 5:
        return 275;
    default:
        return 0;
    }
}

void CWhereAmI::addEntryWithNid(int signPostId, int nameId, CSignPostText &text)
{
    char name[eNameLength];
    int added = 0;
    if (readName(nameId, name, sizeof name) != 0)
        name[0] = 0;
    else
        added = text.add(signPostId, name);
    if (!added)
        navTrace(whereAmITrace, s_signPostFailed, signPostId, nameId, name);
}

void CWhereAmI::addEntry(int type, int nameId, CSelectionCriteria &criteria, CSignPostText &text)
{
    if (isOptionSet(0x1000))
        addEntryWithNid(signPostOf(type), nameId, text);
    else
        addCriterionWithNid(criterionOf(type), nameId, criteria);
}

void CWhereAmI::addDirection(const char *position, CDirectionSearch *direction, CSelectionCriteria &criteria,
                             CSignPostText &text)
{
    if (search(position + 12, direction)) {
        const CNameList *names = direction->names();
        for (unsigned i = 0; i < names->size(); i++) {
            if (names->type(i) == direction->type())
                addEntry(direction->type(), names->nameId(i), criteria, text);
        }
    }
}

void CWhereAmI::addRoad(const CVicinity *vicinity, int direction, CSelectionCriteria &criteria, CSignPostText &text)
{
    if (vicinityAddress(vicinity)->isResolved()) {
        addEntry(6, vicinityAddress(vicinity)->nameId(), criteria, text);
    } else {
        CSearchFlags flags;
        flags.set(1);
        flags.set(4);
        CDirectionSearch search(6, direction, -1, flags);
        addDirection(vicinityPosition(vicinity), &search, criteria, text);
    }
}

void CWhereAmI::addExit(const CVicinity *vicinity, int direction, CSelectionCriteria &criteria, CSignPostText &text)
{
    CSearchFlags flags;
    flags.set(4);
    flags.set(8);
    flags.set(16);
    flags.set(32);
    CDirectionSearch search(5, direction, -1, flags);
    addDirection(vicinityPosition(vicinity), &search, criteria, text);
}

void CWhereAmI::addName(const CAddressName *address, int signPostId, CSignPostText &text)
{
    char name[eNameLength];
    int added = 0;
    if (readAddressName(address, name, 0)) {
        added = text.add(signPostId, name);
    } else {
        name[0] = 0;
        added = text.addFlag(signPostId);
    }
    if (!added)
        navTrace(whereAmITrace, s_nameFailed, signPostId, address->cityId(), address->streetId(), name);
}
