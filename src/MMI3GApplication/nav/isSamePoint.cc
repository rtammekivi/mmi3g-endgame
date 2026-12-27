/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */

struct SMapPoint {
    int m_x;
    int m_y;
    union {
        int m_place;
        struct {
            unsigned short m_scale;
            unsigned short m_heading;
        };
    };
};

int isSamePoint(const SMapPoint *first, const SMapPoint *second) __asm__("FUN_082c3078");

int isSamePoint(const SMapPoint *first, const SMapPoint *second)
{
    return first->m_heading == second->m_heading && first->m_x == second->m_x && first->m_y == second->m_y
        && (first->m_place & 0xffff) == (second->m_place & 0xffff);
}
