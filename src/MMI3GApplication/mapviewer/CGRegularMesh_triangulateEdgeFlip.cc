/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c sqrtf=0x08049788 fabsf=0x08049f68 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGRegularMesh.h"
#include "CHBTrace.h"

extern "C" float sqrtf(float value);
extern "C" float fabsf(float value);

#define HEIGHT_AT(x, y) m_heights[((x) & m_columnMask) + ((y) & m_rowMask) * columns]

extern const CHBTraceInfo traceTriangulateEdgeFlip __asm__("d_09d8adb8");

int CGMeshIndexCache::triangulateEdgeFlip(float *out, const CGMeshCells &cells, CGMeshArea area, const CGMeshArea &texture,
        float edgeY, float edgeX) const
{
    CHBTrace trace(&traceTriangulateEdgeFlip);
    if (out) {
        float **rows = new float *[cells.m_size.x() + 1];
        out--;
        float *const first = out;
        const int columns = m_size.x();
        const int left = cells.m_position.x();
        const int top = cells.m_position.y();
        const int columnCount = cells.m_size.x();
        const int rowCount = cells.m_size.y();
        const int right = left + columnCount;
        const int bottom = top + rowCount;
        const float stepS = texture.m_width;
        const float rewindS = -stepS * (columnCount + 1);
        const float stepT = texture.m_height;
        const float slope = area.m_width * 2.0f * 4.0f * m_scale;
        const float stepX = area.m_width;
        const float rewindX = -stepX * (columnCount + 1);
        const float stepY = area.m_height;
        float s = texture.m_x;
        float t = texture.m_y;
        int row = top + 1;
        float normalX = (HEIGHT_AT(left - 1, top) - HEIGHT_AT(left + 1, top)) * 2.0f + HEIGHT_AT(left - 1, top - 1) - HEIGHT_AT(left + 1, top - 1) + HEIGHT_AT(left - 1, top + 1) - HEIGHT_AT(left + 1, top + 1);
        float normalY = (HEIGHT_AT(left, top - 1) - HEIGHT_AT(left, top + 1)) * 2.0f + HEIGHT_AT(left - 1, top - 1) - HEIGHT_AT(left - 1, top + 1) + HEIGHT_AT(left + 1, top - 1) - HEIGHT_AT(left + 1, top + 1);
        const float cornerScale = 1.0f / sqrtf(normalX * normalX + normalY * normalY + slope * slope);
        normalX *= cornerScale;
        normalY *= cornerScale;
        float normalZ = slope * cornerScale;
        const float x = area.m_x;
        const float y = area.m_y;
        float offsetX = 0;
        float offsetY = 0;
        float height = HEIGHT_AT(left, top);
        float nextS = s;
        float nextT = t + stepT;
        float nextX = (HEIGHT_AT(left - 1, row) - HEIGHT_AT(left + 1, row)) * 2.0f + HEIGHT_AT(left - 1, row - 1) - HEIGHT_AT(left + 1, row - 1) + HEIGHT_AT(left - 1, row + 1) - HEIGHT_AT(left + 1, row + 1);
        float nextY = (HEIGHT_AT(left, row - 1) - HEIGHT_AT(left, row + 1)) * 2.0f + HEIGHT_AT(left - 1, row - 1) - HEIGHT_AT(left - 1, row + 1) + HEIGHT_AT(left + 1, row - 1) - HEIGHT_AT(left + 1, row + 1);
        float nextZ = slope;
        float nextOffsetX = 0;
        float nextOffsetY = offsetY + stepY;
        float nextHeight = HEIGHT_AT(left, row);
        offsetY = edgeY + stepY * rowCount;
        const float leftX = edgeX + columnCount * stepX;
        int wasFlipped = 1;
        *++out = s;
        *++out = t;
        *++out = normalX;
        *++out = normalY;
        *++out = normalZ;
        *++out = leftX;
        *++out = offsetY;
        *++out = height;
        *++out = s;
        *++out = t;
        *++out = normalX;
        *++out = normalY;
        *++out = normalZ;
        *++out = leftX;
        *++out = offsetY;
        *++out = height;
        rows[0] = out;
        *++out = s;
        *++out = nextT;
        *++out = nextX;
        *++out = nextY;
        *++out = slope;
        *++out = leftX;
        *++out = y + nextOffsetY;
        *++out = nextHeight;
        int isFlipped = 1;
        int column;
        for (column = left + 1; column <= right; column++) {
            float sum = normalX + normalY;
            float difference = nextX - nextY;
            s += stepS;
            normalX = (HEIGHT_AT(column - 1, top) - HEIGHT_AT(column + 1, top)) * 2.0f + HEIGHT_AT(column - 1, top - 1) - HEIGHT_AT(column + 1, top - 1) + HEIGHT_AT(column - 1, top + 1) - HEIGHT_AT(column + 1, top + 1);
            normalY = (HEIGHT_AT(column, top - 1) - HEIGHT_AT(column, top + 1)) * 2.0f + HEIGHT_AT(column - 1, top - 1) - HEIGHT_AT(column - 1, top + 1) + HEIGHT_AT(column + 1, top - 1) - HEIGHT_AT(column + 1, top + 1);
            const float scale = 1.0f / sqrtf(normalX * normalX + normalY * normalY + slope * slope);
            normalX *= scale;
            normalY *= scale;
            normalZ = slope * scale;
            offsetX += stepX;
            height = HEIGHT_AT(column, top);
            nextS += stepS;
            nextX = (HEIGHT_AT(column - 1, row) - HEIGHT_AT(column + 1, row)) * 2.0f + HEIGHT_AT(column - 1, row - 1) - HEIGHT_AT(column + 1, row - 1) + HEIGHT_AT(column - 1, row + 1) - HEIGHT_AT(column + 1, row + 1);
            nextY = (HEIGHT_AT(column, row - 1) - HEIGHT_AT(column, row + 1)) * 2.0f + HEIGHT_AT(column - 1, row - 1) - HEIGHT_AT(column - 1, row + 1) + HEIGHT_AT(column + 1, row - 1) - HEIGHT_AT(column + 1, row + 1);
            const float nextScale = 1.0f / sqrtf(nextX * nextX + nextY * nextY + slope * slope);
            nextX *= nextScale;
            nextY *= nextScale;
            nextZ = slope * nextScale;
            nextOffsetX += stepX;
            nextHeight = HEIGHT_AT(column, row);
            sum -= nextX + nextY;
            difference -= normalX - normalY;
            isFlipped = fabsf(sum) > fabsf(difference);
            if (isFlipped != wasFlipped) {
                wasFlipped = isFlipped;
                const float *last = out - 16;
                *++out = *++last;
                *++out = *++last;
                *++out = *++last;
                *++out = *++last;
                *++out = *++last;
                *++out = *++last;
                *++out = *++last;
                *++out = *++last;
            }
            if (isFlipped) {
                *++out = s;
                *++out = t;
                *++out = normalX;
                *++out = normalY;
                *++out = normalZ;
                *++out = x + offsetX;
                *++out = offsetY;
                *++out = height;
                rows[column - left] = out;
                *++out = nextS;
                *++out = nextT;
                *++out = nextX;
                *++out = nextY;
                *++out = nextZ;
                *++out = x + nextOffsetX;
                *++out = y + nextOffsetY;
                *++out = nextHeight;
            } else {
                rows[column - left] = out;
                *++out = nextS;
                *++out = nextT;
                *++out = nextX;
                *++out = nextY;
                *++out = nextZ;
                *++out = x + nextOffsetX;
                *++out = y + nextOffsetY;
                *++out = nextHeight;
                *++out = s;
                *++out = t;
                *++out = normalX;
                *++out = normalY;
                *++out = normalZ;
                *++out = x + offsetX;
                *++out = offsetY;
                *++out = height;
            }
        }
        if (!isFlipped) {
            isFlipped = 1;
            wasFlipped = isFlipped;
            *++out = nextS;
            *++out = nextT;
            *++out = nextX;
            *++out = nextY;
            *++out = nextZ;
            *++out = x + nextOffsetX;
            *++out = y + nextOffsetY;
            *++out = nextHeight;
        }
        *++out = nextS;
        *++out = nextT;
        *++out = nextX;
        *++out = nextY;
        *++out = nextZ;
        *++out = x + nextOffsetX;
        *++out = y + nextOffsetY;
        *++out = nextHeight;
        for (row = top + 2; row <= bottom; row++) {
            nextS += rewindS;
            nextT += stepT;
            nextOffsetX += rewindX;
            nextOffsetY += stepY;
            const float *above = rows[0];
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            above = rows[0];
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            *++out = *++above;
            nextS += stepS;
            nextX = (HEIGHT_AT(left - 1, row) - HEIGHT_AT(left + 1, row)) * 2.0f + HEIGHT_AT(left - 1, row - 1) - HEIGHT_AT(left + 1, row - 1) + HEIGHT_AT(left - 1, row + 1) - HEIGHT_AT(left + 1, row + 1);
            nextY = (HEIGHT_AT(left, row - 1) - HEIGHT_AT(left, row + 1)) * 2.0f + HEIGHT_AT(left - 1, row - 1) - HEIGHT_AT(left - 1, row + 1) + HEIGHT_AT(left + 1, row - 1) - HEIGHT_AT(left + 1, row + 1);
            const float leftScale = 1.0f / sqrtf(nextX * nextX + nextY * nextY + slope * slope);
            nextX *= leftScale;
            nextY *= leftScale;
            nextZ = slope * leftScale;
            nextOffsetX += stepX;
            nextHeight = HEIGHT_AT(left, row);
            const float *previous = rows[0];
            rows[0] = out;
            *++out = nextS;
            *++out = nextT;
            *++out = nextX;
            *++out = nextY;
            *++out = nextZ;
            *++out = leftX;
            *++out = y + nextOffsetY;
            *++out = nextHeight;
            for (column = left + 1; column <= right; column++) {
                float sum = previous[3] + previous[4];
                float difference = nextX - nextY;
                nextS += stepS;
                nextX = (HEIGHT_AT(column - 1, row) - HEIGHT_AT(column + 1, row)) * 2.0f + HEIGHT_AT(column - 1, row - 1) - HEIGHT_AT(column + 1, row - 1) + HEIGHT_AT(column - 1, row + 1) - HEIGHT_AT(column + 1, row + 1);
                nextY = (HEIGHT_AT(column, row - 1) - HEIGHT_AT(column, row + 1)) * 2.0f + HEIGHT_AT(column - 1, row - 1) - HEIGHT_AT(column - 1, row + 1) + HEIGHT_AT(column + 1, row - 1) - HEIGHT_AT(column + 1, row + 1);
                const float scale = 1.0f / sqrtf(nextX * nextX + nextY * nextY + slope * slope);
                nextX *= scale;
                nextY *= scale;
                nextZ = slope * scale;
                nextOffsetX += stepX;
                nextHeight = HEIGHT_AT(column, row);
                previous = rows[column - left];
                sum -= nextX + nextY;
                difference -= previous[3] - previous[4];
                isFlipped = fabsf(sum) > fabsf(difference);
                if (isFlipped != wasFlipped) {
                    wasFlipped = isFlipped;
                    const float *last = out - 16;
                    *++out = *++last;
                    *++out = *++last;
                    *++out = *++last;
                    *++out = *++last;
                    *++out = *++last;
                    *++out = *++last;
                    *++out = *++last;
                    *++out = *++last;
                }
                if (isFlipped) {
                    const float *upper = previous;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    rows[column - left] = out;
                    *++out = nextS;
                    *++out = nextT;
                    *++out = nextX;
                    *++out = nextY;
                    *++out = nextZ;
                    *++out = x + nextOffsetX;
                    *++out = y + nextOffsetY;
                    *++out = nextHeight;
                } else {
                    rows[column - left] = out;
                    *++out = nextS;
                    *++out = nextT;
                    *++out = nextX;
                    *++out = nextY;
                    *++out = nextZ;
                    *++out = x + nextOffsetX;
                    *++out = y + nextOffsetY;
                    *++out = nextHeight;
                    const float *upper = previous;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                    *++out = *++upper;
                }
            }
            if (!isFlipped) {
                isFlipped = 1;
                wasFlipped = isFlipped;
                *++out = nextS;
                *++out = nextT;
                *++out = nextX;
                *++out = nextY;
                *++out = nextZ;
                *++out = x + nextOffsetX;
                *++out = y + nextOffsetY;
                *++out = nextHeight;
            }
            *++out = nextS;
            *++out = nextT;
            *++out = nextX;
            *++out = nextY;
            *++out = nextZ;
            *++out = x + nextOffsetX;
            *++out = y + nextOffsetY;
            *++out = nextHeight;
        }
        delete[] rows;
        return (out - first) / 8;
    }
    return 0;
}
