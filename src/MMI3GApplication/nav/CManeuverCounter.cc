/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
struct CManeuverTime {
    int m_values[7];
};

class CManeuverState {
public:
    int isUsable() const { return ((unsigned int)m_flags >> 11 ^ 1) & 1; }

    CManeuverTime m_time;

private:
    char m_values[3824];
    unsigned short m_flags;
};

class CManeuverCounter {
public:
    int update(const CManeuverState &state) __asm__("FUN_08222c1c");

private:
    int m_values[6];
    int m_count;
    int m_mode;
    CManeuverTime m_time;
};

int CManeuverCounter::update(const CManeuverState &state)
{
    int result = -1;
    switch (m_mode) {
    case 0:
        if (!m_count)
            m_time = state.m_time;
        m_count++;
        result = 0;
        break;
    case 1:
        if (state.isUsable()) {
            m_time = state.m_time;
        } else {
            m_count++;
            result = 0;
        }
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
