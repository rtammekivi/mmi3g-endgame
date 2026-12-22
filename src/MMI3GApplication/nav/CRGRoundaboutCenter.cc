/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
struct SPoint {
    int m_x;
    int m_y;
    int m_8;
};
struct CRGRoundabout {
    int m_0;
    char m_points[1220];
};

void averagePoint(CRGRoundabout *self, SPoint *point) __asm__("FUN_082ee484");
int isPointEmpty(const SPoint *point) __asm__("FUN_082990e0");
unsigned int pointCount(const CRGRoundabout *self) __asm__("FUN_082edeb4");
void closePolygon(CRGRoundabout *self) __asm__("FUN_082ee060");
const SPoint *pointAt(void *points, unsigned int index) __asm__("FUN_082edf5c");
void openPolygon(CRGRoundabout *self) __asm__("FUN_082ee5b0");

void centerPoint(CRGRoundabout *const self, SPoint *point) __asm__("FUN_082ee5f4");

void centerPoint(CRGRoundabout *const self, SPoint *point)
{
    averagePoint(self, point);
    if (!isPointEmpty(point) && pointCount(self) > 3) {
        int area;
        int x;
        int y;
        area = x = y = 0;
        closePolygon(self);
        for (unsigned int i = 0; i < pointCount(self) - 1; i++) {
            int x0 = pointAt(self->m_points, i)->m_x - point->m_x;
            int y0 = pointAt(self->m_points, i)->m_y - point->m_y;
            int x1 = pointAt(self->m_points, i + 1)->m_x - point->m_x;
            int y1 = pointAt(self->m_points, i + 1)->m_y - point->m_y;
            int cross = x0 * y1 - x1 * y0;
            x += (x0 + x1) * cross;
            y += (y0 + y1) * cross;
            area += cross;
        }
        openPolygon(self);
        area *= 3;
        x = (x + area - 1) / area;
        y = (y + area - 1) / area;
        point->m_x += x;
        point->m_y += y;
    }
}
