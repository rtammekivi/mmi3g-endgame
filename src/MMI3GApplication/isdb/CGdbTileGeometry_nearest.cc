/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/lwt */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "CGdbTileElement.h"
#include "CGnTrace.h"

struct SMercatorPosition {
    SMercatorPosition(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
    int m_scale;
};

int calculateScale(SMercatorPosition *position) __asm__("FUN_08ca82f0");
void measure(const SMercatorPosition &from, const SMercatorPosition &to, int &distance, short &angle) __asm__("FUN_08ca8194");
int rotate(int angle, int rotation) __asm__("FUN_093c3130");
int reverse(int angle) __asm__("FUN_093c3118");
int angleDifference(int first, int second) __asm__("FUN_093c30f0");

extern const CGnTraceContext traceFindNearestNode __asm__("d_099f54d4");
extern const char s_false[] __asm__("s_099f5008");
extern const char s_emptyLine[] __asm__("s_099f5190");

static inline int minimum(int a, int b)
{
    return b < a ? b : a;
}

static inline int maximum(int a, int b)
{
    return a >= b ? a : b;
}

static inline int clamp(int value, int first, int second)
{
    int low = maximum(minimum(first, second), value);
    return minimum(maximum(first, second), low);
}

static inline int distanceOf(int x, int y, int targetX, int targetY)
{
    return __builtin_abs(x - targetX) + __builtin_abs(y - targetY);
}

int CGdbTileGeometry::findNearestNode(int firstPoint, int lastPoint, int &x, int &y, short &direction, int &nodeIndex)
{
    CGnTraceScope scope(&traceFindNearestNode);
    restart();
    nodeIndex = -1;
    int best = -1;
    int targetX = x;
    int targetY = y;
    short angle = direction;
    int last = lastPoint;
    if (lastPoint < 0)
        last = m_pointAmount - 1;
    int nextX = 0;
    int nextY = 0;
    while (m_pointIndex < firstPoint) {
        if (!getNextPoint(nextX, nextY)) {
            GN_ASSERT(&traceFindNearestNode, GnWarning, 1325, s_false, (s_emptyLine));
            return -1;
        }
    }
    int previousX = nextX;
    int previousY = nextY;
    if (m_pointIndex == last) {
        x = targetX;
        y = targetY;
        direction = angle;
        nodeIndex = m_pointIndex;
        return distanceOf(previousX, previousY, targetX, targetY);
    }
    int startX = 0;
    int startY = 0;
    int endX = 0;
    int endY = 0;
    while (m_pointIndex < last && getNextPoint(nextX, nextY)) {
        int currentX = nextX;
        int currentY = nextY;
        int index = m_pointIndex - 1;
        int isSame = previousX == currentX && previousY == currentY;
        if (isSame) {
            int distance = distanceOf(previousX, previousY, targetX, targetY);
            int isNearer = distance < best || best == -1;
            if (isNearer) {
                startY = previousY;
                best = distance;
                startX = previousX;
                endX = currentX;
                endY = currentY;
                x = previousX;
                y = previousY;
                nodeIndex = index;
            }
        } else {
            int dx = currentX - previousX;
            int dy = currentY - previousY;
            if (__builtin_abs(dx) < __builtin_abs(dy)) {
                int footY = clamp(targetY, currentY, previousY);
                int footX = (footY - previousY) * dx / dy + previousX;
                int distance = distanceOf(footX, footY, targetX, targetY);
                int isNearer = distance < best || best == -1;
                if (isNearer) {
                    best = distance;
                    startX = previousX;
                    startY = previousY;
                    endX = currentX;
                    endY = currentY;
                    x = footX;
                    y = footY;
                    nodeIndex = index;
                }
            } else {
                int footX = clamp(targetX, currentX, previousX);
                int footY = (footX - previousX) * dy / dx + previousY;
                int distance = distanceOf(footX, footY, targetX, targetY);
                int isNearer = distance < best || best == -1;
                if (isNearer) {
                    best = distance;
                    startX = previousX;
                    startY = previousY;
                    endX = currentX;
                    endY = currentY;
                    x = footX;
                    y = footY;
                    nodeIndex = index;
                }
            }
        }
        previousX = currentX;
        previousY = currentY;
    }
    int length = 0;
    short lineAngle = 0;
    int isPoint = startX == endX && startY == endY;
    if (isPoint) {
        direction = angle;
    } else {
        SMercatorPosition from(startX, startY);
        SMercatorPosition to(endX, endY);
        calculateScale(&from);
        calculateScale(&to);
        measure(from, to, length, lineAngle);
        lineAngle = 360 - rotate(lineAngle, -90);
        int opposite = reverse(lineAngle);
        if (angleDifference(angle, lineAngle) < angleDifference(angle, opposite))
            direction = lineAngle;
        else
            direction = opposite;
    }
    return best;
}
