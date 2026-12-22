/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CSegmentKindC1EPKv=0x082c2ecc */
struct SManeuverState {
    char m_0[1504];
    int m_kind;
    int m_1508;
    int m_side;
    int m_1516[437];
    int m_segment[1];
};

class CSegmentKind {
public:
    CSegmentKind(const void *segment);
    int isMotorway() const __asm__("FUN_082943fc");

    const void *m_segment;
};

class CManPointFinder {
public:
    void setSide() __asm__("FUN_08294d58");

    int m_0;
    const SManeuverState *m_state;
    short m_heading;
    int m_side;
    int m_16[134];
    int m_isBehind;
};

int isTargetKind(const SManeuverState *state) __asm__("FUN_0828b558");

void CManPointFinder::setSide()
{
    switch (m_state->m_kind) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 17:
        m_side = m_state->m_side;
        break;
    case 9:
    case 10:
        m_side = CSegmentKind(m_state->m_segment).isMotorway() ? 1 : 2;
        break;
    default:
        m_side = 0;
        break;
    }
    if (!isTargetKind(m_state)) {
        switch (m_side) {
        case 1:
            if (m_heading > 0)
                m_isBehind = 1;
            break;
        case 2:
            if (m_heading < 0)
                m_isBehind = 1;
            break;
        default:
            m_isBehind = 1;
            break;
        }
    }
}
