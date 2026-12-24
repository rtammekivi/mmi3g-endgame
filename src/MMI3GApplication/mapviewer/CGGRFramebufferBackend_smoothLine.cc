/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __divdi3_i4=0x0804ab70 */
#include "CGGRSmoothLine.h"

static inline int outcode(int x, int y, const CGGRClipRect &clip)
{
    int code = (x <= clip.m_left ? 1 : 0) | (x >= clip.m_right ? 2 : 0) | (y <= clip.m_top ? 4 : 0) | (y >= clip.m_bottom ? 8 : 0);
    return code;
}

static inline void drawClipped(CGGRRaster &raster, const CGGRClipRect &clip, CGGRSmoothLine &line)
{
    if (line.isHorizontal()) {
        while (line.m_remaining--) {
            if (line.x() >= clip.m_left && line.x() <= clip.m_right) {
                unsigned coverage = line.firstRowCoverage();
                if (line.y() >= clip.m_top && line.y() <= clip.m_bottom)
                    raster.blend(line.x(), line.y(), coverage);
                coverage = line.secondRowCoverage();
                int y = line.y() + 1;
                if (y >= clip.m_top && y <= clip.m_bottom)
                    raster.blend(line.x(), y, coverage);
            }
            line.stepHorizontally();
        }
    } else {
        while (line.m_remaining--) {
            if (line.y() >= clip.m_top && line.y() <= clip.m_bottom) {
                unsigned coverage = line.firstColumnCoverage();
                if (line.x() >= clip.m_left && line.x() <= clip.m_right)
                    raster.blend(line.x(), line.y(), coverage);
                coverage = line.secondColumnCoverage();
                int x = line.x() + 1;
                if (x >= clip.m_left && x <= clip.m_right)
                    raster.blend(x, line.y(), coverage);
            }
            line.stepVertically();
        }
    }
}

static inline void drawUnclipped(CGGRRaster &raster, CGGRSmoothLine &line)
{
    if (line.isHorizontal()) {
        while (line.m_remaining--) {
            unsigned coverage = line.firstRowCoverage();
            raster.blend(line.x(), line.y(), coverage);
            coverage = line.secondRowCoverage();
            raster.blendNeighbour(line.x(), line.y() + 1, coverage);
            line.stepHorizontally();
        }
    } else {
        while (line.m_remaining--) {
            unsigned coverage = line.firstColumnCoverage();
            raster.blend(line.x(), line.y(), coverage);
            coverage = line.secondColumnCoverage();
            raster.blendNeighbour(line.x() + 1, line.y(), coverage);
            line.stepVertically();
        }
    }
}

static inline void drawRasterLine(CGGRRaster &raster, const CGGRClipRect &clip, const CGGRPoint &from, const CGGRPoint &to)
{
    int first = outcode(fixedToInt(from.m_x), fixedToInt(from.m_y), clip);
    int last = outcode(fixedToInt(to.m_x), fixedToInt(to.m_y), clip);
    if (first & last)
        return;
    CGGRSmoothLine line;
    if (!line.start(from, to))
        return;
    if (first | last) {
        drawClipped(raster, clip, line);
    } else {
        drawUnclipped(raster, line);
    }
}

void CGGRFramebufferBackend::drawSmoothLine(const CGGRPoint &from, const CGGRPoint &to)
{
    drawRasterLine(m_raster, m_clip, from, to);
}
