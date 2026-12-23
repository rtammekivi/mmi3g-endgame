/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin */
/* asmtree-syms: abs=0x0804cdac __sdivsi3_i4=0x08048e3c */
extern "C" int abs(int value);

int snapToSegment(int x1, int y1, int x2, int y2, int *x, int *y) __asm__("FUN_08ca8e58");

inline int isSame(int x1, int y1, int x2, int y2)
{
    return x1 == x2 & y1 == y2;
}

int snapToSegment(int x1, int y1, int x2, int y2, int *x, int *y)
{
    int pointX = *x;
    int pointY = *y;
    if (isSame(x1, y1, x2, y2)) {
        *x = x1;
        *y = y1;
        return abs(pointX - x1) + abs(pointY - y1);
    }
    if (abs(x1 - x2) > abs(y1 - y2)) {
        int minX = x1;
        int minY = y1;
        int maxX = x2;
        int maxY = y2;
        if (x1 > x2) {
            minX = x2;
            minY = y2;
            maxX = x1;
            maxY = y1;
        }
        if (pointX <= minX) {
            *x = minX;
            *y = minY;
            return abs(pointX - minX) + abs(pointY - minY);
        }
        if (pointX >= maxX) {
            *x = maxX;
            *y = maxY;
            return abs(pointX - maxX) + abs(pointY - maxY);
        }
        int projected;
        if (maxX - minX <= 32767)
            projected = y1 + (y2 - y1) * (pointX - x1) / (x2 - x1);
        else
            projected = y1 + (int)((double)(y2 - y1) * (double)(pointX - x1) / (double)(x2 - x1));
        *x = pointX;
        *y = projected;
        return abs(projected - pointY);
    } else {
        int minX = x1;
        int minY = y1;
        int maxX = x2;
        int maxY = y2;
        if (y1 > y2) {
            minX = x2;
            minY = y2;
            maxX = x1;
            maxY = y1;
        }
        if (pointY <= minY) {
            *x = minX;
            *y = minY;
            return abs(pointX - minX) + abs(pointY - minY);
        }
        if (pointY >= maxY) {
            *x = maxX;
            *y = maxY;
            return abs(pointX - maxX) + abs(pointY - maxY);
        }
        int projected;
        if (maxY - minY <= 32767)
            projected = x1 + (x2 - x1) * (pointY - y1) / (y2 - y1);
        else
            projected = x1 + (int)((double)(x2 - x1) * (double)(pointY - y1) / (double)(y2 - y1));
        *x = projected;
        *y = pointY;
        return abs(projected - pointX);
    }
}
