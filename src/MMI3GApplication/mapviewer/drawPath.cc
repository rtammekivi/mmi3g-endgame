/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapStyleOutline.h"
#include "CHBList.h"

extern template struct CHBList<CScreenPoint>;

extern "C" int abs(int value);

class CGMapPathBrush {
public:
    virtual ~CGMapPathBrush();
    virtual void draw(const CScreenPoint &position, int index);
};

unsigned short angleOf(int x, int y) __asm__("FUN_08cf965c");
float getCosine(short angle) __asm__("FUN_08cf950c");
float getSine(short angle) __asm__("FUN_08cf94bc");
void drawPath(unsigned short frameCount, unsigned short distance, const CHBList<CScreenPoint> &points, CGMapPathBrush &brush) __asm__("FUN_0935ab58");

void drawPath(unsigned short frameCount, unsigned short distance, const CHBList<CScreenPoint> &points, CGMapPathBrush &brush)
{
    unsigned step = 1;
    if (frameCount)
        step = 360 / frameCount;
    const int isUsable = step && frameCount;
    if (isUsable) {
        unsigned short frame;
        int i = 0;
        int remaining = 0;
        while (i < points.count() - 1) {
            int x = points[i].m_x;
            int y = points[i].m_y;
            int next = i + 1;
            int width = points[next].m_x;
            int height = points[next].m_y;
            width -= x;
            height -= y;
            if (width || height) {
                int absoluteWidth = abs(width);
                int absoluteHeight = abs(height);
                int angle = (angleOf(width, -height) + 270) % 360;
                frame = angle / step;
                frame %= frameCount;
                if (i == 0) {
                    const CScreenPoint &first = points[0];
                    brush.draw(first, frame);
                }
                int length = absoluteHeight >= absoluteWidth ? absoluteHeight : absoluteWidth;
                if (remaining >= length) {
                    if (remaining == length) {
                        const CScreenPoint &last = points[next];
                        brush.draw(last, frame);
                    }
                    remaining -= length;
                } else {
                    if (absoluteWidth > absoluteHeight) {
                        float factor = getSine(angle);
                        if (factor < 0)
                            factor = -factor;
                        unsigned short gap = (int)(distance * factor);
                        float slope = 1;
                        if (width)
                            slope = (float)height / width;
                        int position = x;
                        if (remaining) {
                            length -= remaining;
                            if (width > 0)
                                position += remaining;
                            else
                                position -= remaining;
                            CScreenPoint point(position, y + (int)((position - x) * slope));
                            brush.draw(point, frame);
                            remaining = 0;
                        }
                        while (length > 0) {
                            if (length >= gap) {
                                length -= gap;
                                if (width > 0)
                                    position += gap;
                                else
                                    position -= gap;
                                CScreenPoint point(position, y + (int)((position - x) * slope));
                                brush.draw(point, frame);
                            } else {
                                remaining = gap - length;
                                break;
                            }
                        }
                    } else {
                        float factor = getCosine(angle);
                        if (factor < 0)
                            factor = -factor;
                        unsigned short gap = (int)(distance * factor);
                        float slope = (float)width / height;
                        int position = y;
                        if (remaining) {
                            length -= remaining;
                            if (height > 0)
                                position += remaining;
                            else
                                position -= remaining;
                            CScreenPoint point(x + (int)((position - y) * slope), position);
                            brush.draw(point, frame);
                            remaining = 0;
                        }
                        while (length > 0) {
                            if (length >= gap) {
                                length -= gap;
                                if (height > 0)
                                    position += gap;
                                else
                                    position -= gap;
                                CScreenPoint point(x + (int)((position - y) * slope), position);
                                brush.draw(point, frame);
                            } else {
                                remaining = gap - length;
                                break;
                            }
                        }
                    }
                }
            }
            i = next;
        }
    }
}
