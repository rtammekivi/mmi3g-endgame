/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: abs=0x0804cdac */
extern "C" int abs(int value);

struct SHeading {
    char m_0[8];
    short m_angle;
    char m_10[2];
    int m_kind;
};

struct SLaneMatch {
    char m_0[20];
    short m_deviation;
    short m_offset;
    char m_24[8];
    int m_count;
};

int isLaneUsable(const SHeading *heading, const SLaneMatch *lane) __asm__("FUN_08294ae8");

int isLaneUsable(const SHeading *heading, const SLaneMatch *lane)
{
    int usable = lane->m_count > 0;
    if (usable && heading->m_kind != 3 && abs(heading->m_angle) > 45 && abs(lane->m_deviation) <= 14
        && abs(lane->m_offset) > 45)
        usable = 0;
    return usable;
}
