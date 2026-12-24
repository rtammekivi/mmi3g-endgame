/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 strlen=0x0804cc08 strcmp=0x0804bcd4 */

typedef struct {
    int m_x;
    int m_y;
    int m_z;
} SNavPoint;

typedef struct {
    int m_0[17];
} SLinkSearch;

typedef struct {
    int m_0[3];
    int m_identifier;
} SNearLink;

typedef struct {
    int m_0[13];
} SLinkShape;

typedef int (*FindLinkFunction)(SLinkSearch *search, SNearLink *link, SNavPoint *first, SNavPoint *last);

enum { NameAmount = 32, NameSize = 224, NoLength = -1, CountryLevel = 8, NameKind = 3 };

extern const char g_caller[] __asm__("s_09a1e65c");

unsigned strlen(const char *text);
int strcmp(const char *left, const char *right);
void movePosition(SNavPoint *position, int x, int y) __asm__("FUN_0827c5a4");
int findNextLink(SLinkSearch *search, SNearLink *link) __asm__("FUN_08271dbc");
unsigned getLinkDistance(const SNearLink *link, SLinkShape *shape, const SNavPoint *position, int mode) __asm__("FUN_08ed8e64");
int readLinkNames(int link, const char *caller, int *names) __asm__("FUN_08ed9084");
int readWayNames(int way, int kind, int size, short *count, int *names, int *kinds) __asm__("FUN_08274558");
int isNamePrefix(int name, const char *text, int length) __asm__("FUN_0938c324");
int getParentName(int name, int level, int language, int isExact) __asm__("FUN_08eda128");
int isNameId(int name) __asm__("FUN_08282790");
int readFullName(int name, char *text) __asm__("FUN_08279de8");

int findNamedLink(const SNavPoint *position, int range, const char *name, const char *parent, int *link, int *names,
                  int size, FindLinkFunction find) __asm__("FUN_0938c3ac");
int findNamedWay(const SNavPoint *position, int range, const char *name, const char *parent, int *way, int *names,
                 int size, FindLinkFunction find) __asm__("FUN_0938c5d4");

int findNamedLink(const SNavPoint *position, int range, const char *name, const char *parent, int *link, int *names,
                  int size, FindLinkFunction find)
{
    SLinkSearch search;
    SNearLink found;
    SLinkShape shape;
    int linkNames[NameAmount];
    char text[NameSize];
    unsigned distance;
    unsigned nearest = -1;
    int identifier;
    int count;
    int result = 0;
    SNavPoint first = *position;
    SNavPoint last = *position;
    int length = name ? strlen(name) : NoLength;
    int parentLength = parent ? strlen(parent) : NoLength;
    int state;
    movePosition(&first, -range, -range);
    movePosition(&last, range, range);
    state = find(&search, &found, &first, &last);
    while (!state) {
        identifier = found.m_identifier;
        distance = getLinkDistance(&found, &shape, position, 0);
        if (distance < nearest) {
            int amount = 0;
            short i;
            count = readLinkNames(identifier, g_caller, linkNames);
            for (i = 0; i < count; i++) {
                if (length > 0 && isNamePrefix(linkNames[i], name, length)) {
                    int parentName = getParentName(linkNames[i], CountryLevel, -1, 1);
                    if (parentLength > 0 && isNameId(parentName)) {
                        if (readFullName(parentName, text) == 0 && strcmp(text, parent) != 0)
                            continue;
                    }
                    nearest = distance;
                    if (link)
                        *link = identifier;
                    if (names && amount < size) {
                        names[amount++] = linkNames[i];
                    }
                }
            }
            if (amount > 0)
                result = amount;
        }
        state = findNextLink(&search, &found);
    }
    return result;
}

int findNamedWay(const SNavPoint *position, int range, const char *name, const char *parent, int *way, int *names,
                 int size, FindLinkFunction find)
{
    SLinkSearch search;
    SNearLink found;
    SLinkShape shape;
    int wayNames[NameAmount];
    int kinds[NameAmount];
    short count;
    unsigned distance;
    unsigned nearest = -1;
    int identifier;
    int result = 0;
    SNavPoint first = *position;
    SNavPoint last = *position;
    int length = name ? strlen(name) : NoLength;
    int state;
    movePosition(&first, -range, -range);
    movePosition(&last, range, range);
    state = find(&search, &found, &first, &last);
    while (!state) {
        identifier = found.m_identifier;
        distance = getLinkDistance(&found, &shape, position, 0);
        if (distance < nearest) {
            int amount = 0;
            short i;
            if (readWayNames(identifier, NameKind, NameAmount, &count, wayNames, kinds))
                count = 0;
            for (i = 0; i < count; i++) {
                if (length > 0) {
                    if (*name != '!') {
                        if (!isNamePrefix(wayNames[i], name, length))
                            continue;
                    } else if (length > 1 && isNamePrefix(wayNames[i], name + 1, length - 1)) {
                        continue;
                    }
                }
                nearest = distance;
                if (way)
                    *way = identifier;
                if (names && amount < size) {
                    names[amount++] = wayNames[i];
                }
            }
            if (amount > 0)
                result = amount;
        }
        state = findNextLink(&search, &found);
    }
    return result;
}
