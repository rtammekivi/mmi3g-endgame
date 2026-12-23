/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
struct CGIZSegmentFlags {
    int direction() const __asm__("FUN_08d57d84");

    unsigned int kind() const { return (m_flags >> 4) & 15; }
    unsigned int roadClass() const { return (m_flags >> 8) & 7; }
    int isRestricted() const { return m_flags & 12; }

    unsigned int m_flags;
};

int CGIZSegmentFlags::direction() const
{
    int direction = 1;
    switch (kind()) {
    case 1:
    case 2:
        direction = 4;
        if (isRestricted())
            direction = 2;
        break;
    case 3:
    case 4:
        if (!isRestricted() && roadClass() <= 5)
            direction = 2;
        break;
    }
    return direction;
}
