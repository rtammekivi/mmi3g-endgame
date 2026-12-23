/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __fpscr_values=0x09a61230 */

double sqrt(double value) __asm__("FUN_08048dcc");

struct CGMapVector {
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

unsigned distanceToSegment(int startX, int startY, int endX, int endY, int x, int y) __asm__("FUN_08d20d60");
int isLeftOf(const CGMapVector &start, const CGMapVector &direction, const CGMapVector &point) __asm__("FUN_08d20ed4");

static inline double distanceBetween(float firstX, float firstY, float secondX, float secondY)
{
    float width = firstX - secondX;
    float height = firstY - secondY;
    return sqrt(width * width + height * height);
}

unsigned distanceToSegment(int startX, int startY, int endX, int endY, int x, int y)
{
    double distance = 0;
    float width = endX - startX;
    float height = endY - startY;
    double along = (x - startX) * width + (y - startY) * height;
    if (along <= distance)
        distance = distanceBetween(x, y, startX, startY);
    else {
        double length = width * width + height * height;
        if (length <= along)
            distance = distanceBetween(x, y, endX, endY);
        else {
            double part = along / length;
            float nearestX = startX + (float)(part * width);
            float nearestY = startY + (float)(part * height);
            distance = distanceBetween(x, y, nearestX, nearestY);
        }
    }
    return (unsigned)distance;
}

int isLeftOf(const CGMapVector &start, const CGMapVector &direction, const CGMapVector &point)
{
    return direction.x() * (point.y() - start.y()) >= direction.y() * (point.x() - start.x());
}
