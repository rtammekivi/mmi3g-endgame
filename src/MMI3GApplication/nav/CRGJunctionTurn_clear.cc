/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct SJunctionArm {
    short m_angle;
    char m_isRight;
    signed char m_position;
    int m_isClosed;
};

struct SJunctionTurn : SJunctionArm {
    int m_lanes;
    int m_kind;
};

void clearTurn(SJunctionTurn *turn) __asm__("FUN_0828b128");

void clearTurn(SJunctionTurn *turn)
{
    turn->m_lanes = 0;
    turn->m_angle = 0;
    turn->m_kind = 0;
    turn->m_isRight = 0;
    turn->m_position = 0;
    turn->m_isClosed = 0;
}
