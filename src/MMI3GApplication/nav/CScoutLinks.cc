/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

extern const char s_linkFile[] __asm__("s_094271a4");

struct CScoutLinkEntry {
    int m_header[16];
    unsigned int m_type;
};

class CScoutLinks {
public:
    int getNext(int isLast) __asm__("FUN_0823cb78");
    void setType(const CScoutLinkEntry *link) __asm__("FUN_0823c904");

private:
    int m_count;
    int m_value;
    int m_type;
    int m_values[21];
    int m_next;
};

int CScoutLinks::getNext(int isLast)
{
    if (m_count != 1)
        assertFailed(0, s_linkFile, 297);
    return isLast ? 0 : m_next;
}

void CScoutLinks::setType(const CScoutLinkEntry *link)
{
    if (link) {
        switch (link->m_type) {
        case 5:
            m_type = 2;
            break;
        case 0:
        case 2:
        case 3:
        case 4:
            m_type = 1;
            break;
        case 1:
            m_type = 3;
            break;
        default:
            assertFailed(0, s_linkFile, 56);
            m_type = 3;
            break;
        }
    } else {
        m_type = 3;
    }
}

int interpolateLength(int length, int step, const int *table) __asm__("FUN_0823d558");
int scaleLength(int length) __asm__("FUN_0823f514");

extern const int *lengthTable __asm__("d_09c43f64");

inline int correctLength(int length, int step)
{
    const int *table = lengthTable;
    if (table)
        return interpolateLength(length, step, table);
    return length;
}

int scaleLength(int length)
{
    int full = length * 707;
    if (full <= 0xffffff)
        return correctLength(full, length * 2828 / 10);
    return scaleLength(length >> 4) << 4;
}

struct CScoutWayInfo {
    int m_values[7];
    int m_flags;
    int m_values2[9];
};

struct CScoutNeighbours {
    short m_count;
    int m_first;
    int m_second;
    int m_values[34];
};

int readScoutWay(int way, int segment, CScoutWayInfo *info) __asm__("FUN_082731a4");
int readNeighbours(int way, int segment, CScoutNeighbours *neighbours, int type) __asm__("FUN_0823c1bc");
int getOtherNeighbour(int way, int segment) __asm__("FUN_0823c7d0");

int getOtherNeighbour(int way, int segment)
{
    CScoutNeighbours neighbours;
    CScoutWayInfo info;
    int other;
    if (readScoutWay(way, segment, &info) == -1 || readNeighbours(way, segment, &neighbours, info.m_flags & 7) == -1)
        other = 0;
    else if (neighbours.m_count == 2)
        other = neighbours.m_first == way    ? neighbours.m_second
                : neighbours.m_second == way ? neighbours.m_first
                                             : 0;
    else
        other = 0;
    return other;
}

class IScoutListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void notify(int event);
};

struct CScoutListenerEntry {
    IScoutListener *m_listener;
    int m_values[3];
};

class CScoutListeners {
public:
    void notify(int event) __asm__("FUN_0823b3bc");

private:
    int m_header[3];
    CScoutListenerEntry m_entries[15];
    int m_values[3];
    int m_count;
    int m_values2[2];
    short m_mask;
};

void CScoutListeners::notify(int event)
{
    short mask = 1;
    for (int i = 0; i < m_count; i++) {
        if (m_mask & mask)
            m_entries[i].m_listener->notify(event);
        mask += mask;
    }
}
