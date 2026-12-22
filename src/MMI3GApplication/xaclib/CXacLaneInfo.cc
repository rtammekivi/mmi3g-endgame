/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN8CXacLaneC1Ei=0x08286f40 memset=0x0804b7cc _ZN12CXacWayFlagsC1Ev=0x08289b7c */

extern "C" void *memset(void *destination, int value, unsigned size);

struct CXacLane {
    CXacLane(int flags);

    unsigned int has(unsigned int mask) const { return m_flags & mask; }

    unsigned int m_flags;
    int m_kind;
    int m_8;
};

typedef int (*FXacLaneCheck)(const CXacLane *lane);

class CXacLanes {
public:
    unsigned int size() const __asm__("FUN_08286a0c");
    void add(const CXacLane &lane) __asm__("FUN_082868c4");
    const CXacLane *lane(unsigned int index) const __asm__("FUN_0828672a");
    CXacLane *lane(unsigned int index) __asm__("FUN_08286712");
    int count(FXacLaneCheck check, unsigned int start) const __asm__("FUN_08286b80");

    int m_count;
    CXacLane m_lanes[1];
};

struct SXacLaneRecord {
    short m_id;
    int m_length;
    unsigned char m_count;
    unsigned int m_lanes[16];
    int m_total;
    short m_side;
    int m_offset;
};

class CXacLaneInfo {
public:
    void clear() __asm__("FUN_08286868");
    int load(int segment) __asm__("FUN_08286900");
    void store(SXacLaneRecord *record) __asm__("FUN_08286a20");
    void classify() __asm__("FUN_08286abc");
    int total() __asm__("FUN_082866f2");
    int length() __asm__("FUN_08286702");

    int m_0;
    int m_length;
    int m_segment;
    CXacLanes m_lanes;
    char m_pad28[230 - 28];
    short m_id;
    short m_side;
    int m_offset;
};

int xacReadLanes(int segment, SXacLaneRecord *record) __asm__("FUN_0829b848");
extern char g_laneTrace[] __asm__("d_09cb7b44");
void xacTraceTo(char *trace, const char *format, ...) __asm__("FUN_08e832b0");
extern const char s_busLane[] __asm__("s_0945b804");

int CXacLaneInfo::load(int segment)
{
    SXacLaneRecord record;

    clear();
    m_segment = segment;
    if (xacReadLanes(segment, &record))
        return 0;
    for (int i = 0; i < record.m_count; i++)
        m_lanes.add(CXacLane(record.m_lanes[i]));
    m_length = record.m_length;
    m_side = record.m_side;
    m_offset = record.m_offset;
    m_id = record.m_id;
    return 1;
}

void CXacLaneInfo::store(SXacLaneRecord *record)
{
    memset(record, 0, sizeof(*record));
    record->m_count = m_lanes.size();
    record->m_total = total();
    record->m_length = length();
    record->m_side = m_side;
    record->m_offset = m_offset;
    record->m_id = m_id;
    for (unsigned int i = 0; i < m_lanes.size(); i++)
        record->m_lanes[i] = ((const CXacLanes &)m_lanes).lane(i)->m_flags;
}

void CXacLaneInfo::classify()
{
    for (unsigned int i = 0; i < m_lanes.size(); i++) {
        if (m_lanes.lane(i)->has(0xf00000)) {
            m_lanes.lane(i)->m_kind = 0;
        } else if (m_lanes.lane(i)->has(0x8000)) {
            m_lanes.lane(i)->m_kind = 1;
            xacTraceTo(g_laneTrace, s_busLane, i);
        } else {
            switch (m_lanes.lane(i)->m_flags >> 18 & 3) {
            case 1:
                m_lanes.lane(i)->m_kind = 3;
                break;
            case 0:
                m_lanes.lane(i)->m_kind = 2;
                break;
            default:
                m_lanes.lane(i)->m_kind = 1;
                break;
            }
        }
    }
}

int CXacLanes::count(FXacLaneCheck check, unsigned int start) const
{
    int result = 0;

    if (check)
        for (unsigned int i = start; i < size(); i++)
            if (check(&m_lanes[i]))
                result++;
    return result;
}

struct CXacWayFlags {
    CXacWayFlags();
    void set(const unsigned short &flags) __asm__("FUN_08289b8e");
    bool has(int mask) const __asm__("FUN_08289ba0");

    unsigned short m_flags;
};

unsigned short xacWayFlagsOf(int kind) __asm__("FUN_08edb928");
int xacWayMessage(int kind) __asm__("FUN_08289bb8");

int xacWayMessage(int kind)
{
    CXacWayFlags flags;

    flags.set(xacWayFlagsOf(kind));
    if (flags.has(0x800))
        return 0x2008;
    if (flags.has(1) || flags.has(0x100))
        return 0x2002;
    if (flags.has(2))
        return 0x2006;
    if (flags.has(4) || flags.has(0x200))
        return 0x2004;
    if (flags.has(0x400))
        return 0x2080;
    if (flags.has(16))
        return 0x2000;
    if (flags.has(8))
        return 0x2081;
    return 0x2000;
}
