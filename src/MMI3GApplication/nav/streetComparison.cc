/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SStreetName {
    char m_text[224];
};

struct SCrossingStreet {
    int m_name;
    int m_4[3];
    unsigned int m_flags;
};

struct SCrossingData {
    int m_0[149];
    SCrossingStreet m_street;
};

struct SCrossingState {
    char m_0[40];
    char m_isIgnored;
};

extern const char s_street[] __asm__("s_0945bf34");

int streetNumber(int name, int *number, const char *kind) __asm__("FUN_0829b974");
void clearName(SStreetName *name) __asm__("FUN_0828a580");
int readName(int name, SStreetName *text) __asm__("FUN_0829b92c");
int isSameName(const SStreetName *first, const SStreetName *second) __asm__("FUN_08290944");
int compareStreets(const SCrossingData *crossing, const SCrossingState *state, const SCrossingStreet *from, const SCrossingStreet *to, int count) __asm__("FUN_08290980");

static inline int isEither(int first, int second)
{
    return first | second;
}

int compareStreets(const SCrossingData *crossing, const SCrossingState *state, const SCrossingStreet *from, const SCrossingStreet *to, int count)
{
    int numbers[20];
    SStreetName fromName;
    SStreetName toName;
    int fromNumber;
    int toNumber;
    int i;
    if (state->m_isIgnored)
        return 0;
    if (count <= 0)
        return 0;
    int toKind = to->m_flags & 7;
    int kind = from->m_flags & 7;
    if (isEither(count <= 0, kind != toKind) || isEither(kind < 2, kind > 4))
        return 0;
    int isKindEqual = 1;
    for (i = 0; i < count; i++) {
        if ((int)(crossing->m_street.m_flags & 7) != kind) {
            isKindEqual = 0;
            break;
        }
    }
    if (!isKindEqual) {
        for (i = 0; i < count; i++) {
            int crossingKind = crossing->m_street.m_flags & 7;
            if (isEither(crossingKind != 3 && crossingKind != 4, kind > crossingKind))
                return 0;
        }
    }
    if (streetNumber(from->m_name, &fromNumber, s_street))
        return 0;
    if (streetNumber(to->m_name, &toNumber, s_street))
        return 0;
    if (((from->m_flags >> 5) & 7) != ((to->m_flags >> 5) & 7))
        return 1;
    for (i = 0; i < count; i++) {
        if (streetNumber(crossing->m_street.m_name, &numbers[i], s_street))
            numbers[i] = 0x3ffff;
    }
    if (fromNumber == toNumber) {
        for (i = 0; i < count; i++) {
            if (numbers[i] == fromNumber)
                return 1;
        }
        return 2;
    }
    clearName(&fromName);
    if (!readName(fromNumber, &fromName))
        return 0;
    clearName(&toName);
    if (!readName(toNumber, &toName))
        return 0;
    if (isSameName(&fromName, &toName)) {
        for (i = 0; i < count; i++) {
            if (readName(numbers[i], &toName) && isSameName(&fromName, &toName))
                return 1;
        }
        return 2;
    }
    return 1;
}
