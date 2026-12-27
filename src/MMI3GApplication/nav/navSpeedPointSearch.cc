/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SSpeedPoint {
    int m_way;
    char m_direction;
    signed char m_mode;
    char m_6[14];
    int m_distance;
    char m_24[12];
};

extern int s_searchTrace[] __asm__("d_09cb7b54");
extern const char s_unknownMode[] __asm__("s_0946ac50");
void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");

struct SVectorInfo {
    char m_0[12];
    int m_way;
    char m_10[12];
    int m_level;
    char m_20[34];
    char m_direction;
    char m_43[1];
};

struct SVectorList {
    SVectorInfo m_first;
    short m_count;
    char m_46[674];
};

inline int wayOf(const SVectorInfo *info)
{
    return info->m_way | (info->m_direction == 1);
}

struct SSearch {
    SVectorList m_list;
    SVectorInfo m_info;
};

int readVector(int way, SVectorInfo *info) __asm__("FUN_0829bdb0");
int speechMode(const SSpeedPoint *point, int index, int way, int distance) __asm__("FUN_082d3214");
int readFollowers(SVectorInfo *info, SVectorList *list, int level, int kind) __asm__("FUN_0829bddc");
int takeFollower(SVectorList *list, int index, SVectorInfo *info) __asm__("FUN_0829be18");

int findSpeechMode(const SSpeedPoint *points, int count, int way, short limit, short *error) __asm__("FUN_082d328c");

int speechMode(const SSpeedPoint *point, int index, int way, int distance)
{
    if ((point->m_direction == 1 ? way == (point->m_way | 1) : way == point->m_way) && point->m_distance <= distance) {
        switch (point->m_mode) {
        case 0:
            return 4;
        case 1:
            return 0;
        case 3:
            return index ? 4 : 0;
        }
        rgTrace(s_searchTrace, s_unknownMode);
    }
    return 2;
}

int findSpeechMode(const SSpeedPoint *points, int count, int way, short limit, short *error)
{
    *error = 0;
    if (!count)
        return 2;
    SSearch search;
    if (readVector(way, &search.m_info)) {
        *error = 1;
        return 2;
    }
    int level = search.m_info.m_level & 7;
    for (;;) {
        for (short i = 0; i < count; i++) {
            int mode = speechMode(&points[i], i, wayOf(&search.m_info), 128);
            if (mode != 2)
                return mode;
        }
        if (--limit <= 0)
            break;
        if (readFollowers(&search.m_info, &search.m_list, level, 3)) {
            *error = 2;
            return 2;
        }
        if (search.m_list.m_count != 1) {
            *error = 3;
            return 2;
        }
        if (!takeFollower(&search.m_list, 0, &search.m_info)) {
            *error = 4;
            return 2;
        }
    }
    *error = 5;
    return 2;
}
