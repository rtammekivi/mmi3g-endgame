/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CManeuverDisplayC1Ev=0x082be354 _ZN16CManeuverDisplayC1ERKS_=0x082ab8b8 _ZN16CManeuverDisplayD1Ev=0x082a7048 */
struct SManeuverState {
    char m_0[660];
    short m_number;
};

class CManeuverDisplay {
public:
    CManeuverDisplay();
    CManeuverDisplay(const CManeuverDisplay &other);
    ~CManeuverDisplay();

    CManeuverDisplay &operator=(const CManeuverDisplay &other) __asm__("FUN_082ab914");

    int m_0;
    short m_number;
    char m_6[1774];
    const SManeuverState *m_state;
    int m_distance;
    char m_1788[8];
};

class CManeuverDisplayList {
public:
    void swap(int first, int second) __asm__("FUN_082ab964");

    int m_count;
    CManeuverDisplay m_items[2];
};

class CManeuverQueue {
public:
    void append(const CManeuverDisplay &item) __asm__("FUN_082beb9c");
};

class CManeuverCollector {
public:
    void add(const SManeuverState *state, int distance) __asm__("FUN_082bebd8");

    int m_0;
    CManeuverQueue m_queue;
};

void CManeuverDisplayList::swap(int first, int second)
{
    if (first != second) {
        CManeuverDisplay saved(m_items[first]);
        m_items[first] = m_items[second];
        m_items[second] = saved;
    }
}

void CManeuverCollector::add(const SManeuverState *state, int distance)
{
    CManeuverDisplay item;
    item.m_number = state->m_number;
    item.m_state = state;
    item.m_distance = distance;
    m_queue.append(item);
}
