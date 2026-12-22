/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
struct SPositionMessage;
struct SMatchMessage;

int sendPort(int port, const void *data, int size) __asm__("FUN_08e82bdc");
int localeId() __asm__("FUN_08e8be80");

int sendPosition(const SPositionMessage *position, const SMatchMessage *match) __asm__("FUN_082ace18");
int isDefaultLocale() __asm__("FUN_082ad0b0");

static inline int isMissing(const void *first, const void *second)
{
    return !first || !second;
}

static inline int areBoth(int first, int second)
{
    return first && second;
}

int sendPosition(const SPositionMessage *position, const SMatchMessage *match)
{
    if (isMissing(position, match))
        return -1;
    int isPositionSent = (unsigned short)sendPort(3, position, 484) == 484;
    int isMatchSent = (unsigned short)sendPort(4, match, 92) == 92;
    if (areBoth(isPositionSent, isMatchSent))
        return 0;
    return -1;
}

int isDefaultLocale()
{
    if (localeId() == 10)
        return 0;
    return 1;
}
