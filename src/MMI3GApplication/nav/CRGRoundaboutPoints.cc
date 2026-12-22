/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
struct SPoint {
    int m_x;
    int m_y;
    int m_8;
};

struct SRoundaboutPoints {
    int m_0;
    SPoint m_points[101];
    unsigned int m_count;
};


void addRoundaboutPoint(SRoundaboutPoints *points, const SPoint *point) __asm__("FUN_082eddec");
void removeRoundaboutPoint(SRoundaboutPoints *points, unsigned int index) __asm__("FUN_082ee558");

void addRoundaboutPoint(SRoundaboutPoints *points, const SPoint *point)
{
    if (points->m_count <= 100) {
        points->m_points[points->m_count] = *point;
        points->m_count++;
    }
}

void removeRoundaboutPoint(SRoundaboutPoints *points, unsigned int index)
{
    if (index < points->m_count) {
        for (unsigned int i = index; i + 1 <= 100; i++)
            points->m_points[i] = points->m_points[i + 1];
        points->m_count--;
    }
}
