/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strcmp=0x0804bcd4 */
extern "C" int strcmp(const char *a, const char *b);

struct SRange {
    int m_from;
    int m_to;
};

class CRouteIdList {
public:
    int at(unsigned int index) __asm__("FUN_082908de");

    int m_0;
    int m_ids[32];
    unsigned int m_count;
};

class CDistanceList {
public:
    int at(unsigned int index) __asm__("FUN_08290c1c");
    SRange range(int index) __asm__("FUN_08290c40");

    int m_0;
    int m_distances[30];
    unsigned int m_count;
    int m_start;
};

struct SStreet;

const char *streetName(const SStreet *street) __asm__("FUN_0828a778");

int isSameStreet(const SStreet *first, const SStreet *second) __asm__("FUN_08290944");

int CRouteIdList::at(unsigned int index)
{
    if (index >= m_count)
        return 0;
    return m_ids[index];
}

int isSameStreet(const SStreet *first, const SStreet *second)
{
    return strcmp(streetName(first), streetName(second)) == 0;
}

int CDistanceList::at(unsigned int index)
{
    if (index >= m_count)
        return 0;
    return m_distances[index];
}

SRange CDistanceList::range(int index)
{
    SRange range;
    range.m_to = at(index);
    range.m_from = index ? at(index - 1) : m_start;
    return range;
}
