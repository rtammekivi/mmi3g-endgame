/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern "C" double tan(double value) __asm__("FUN_0804bd44");

extern const CHBTraceInfo traceGetGrid __asm__("d_09d8a0a0");
extern const char textCell[] __asm__("s_09a0a64c");
extern const char fileCG3DRenderer[] __asm__("s_09a0a6d0");
extern const SGGlobePosition viewDistance __asm__("d_09d89d50");

void CG3DRenderer::tileSize(double &width, double &height, int level) const
{
    if (level >= 0) {
        width = (double)m_heightArea.width() / (1 << level);
        height = (double)m_heightArea.height() / (1 << level);
    } else {
        width = m_heightArea.width() * (1 << -level);
        height = m_heightArea.height() * (1 << -level);
    }
}

SGGlobeVector CG3DRenderer::toTile(const SGGlobeVector &position, const SG3DTilePosition &tile) const
{
    double width;
    double height;
    tileSize(width, height, tile.m_level);
    double x = tile.m_x * width + m_heightArea.x();
    double y = tile.m_y * height + m_heightArea.y();
    return SGGlobeVector((position.x() - x) / width, (position.y() - y) / height);
}

SG3DCell CG3DRenderer::cellAt(const SGGlobeVector &position, int level) const
{
    CHBTrace trace(&traceGetGrid);
    double width;
    double height;
    tileSize(width, height, level);
    if (width != 0 && height != 0) {
        float distanceX = position.x() - m_heightArea.x();
        float distanceY = position.y() - m_heightArea.y();
        int x = (int)(distanceX / width);
        int y = (int)(distanceY / height);
        if (distanceX < 0)
            x--;
        if (distanceY < 0)
            y--;
        trace.info(textCell, x, y, position.x(), position.y(), level, m_heightArea.x(), m_heightArea.y(), m_heightArea.width(), m_heightArea.height());
        return SG3DCell(x, y);
    }
    hbAssertFailed(942, fileCG3DRenderer);
    return SG3DCell(0, 0);
}

void CG3DRenderer::reset(SG3DTile &tile) const
{
    enum { Maximum = 0x7fffffff };
    tile.m_position = viewDistance;
    tile.m_flags = 0;
    tile.m_20 = 0;
    tile.m_vertices = 0;
    tile.m_28 = -1;
    tile.m_32 = -1;
    tile.m_cell = SG3DPoint(Maximum, Maximum);
    tile.m_level = Maximum;
    tile.m_60 = 0;
    tile.m_64 = 0;
}

int CG3DRenderer::wrap(int value, int count) const
{
    int result = value % count;
    if (result < 0)
        result += count;
    return result;
}

SG3DVertex CG3DRenderer::vertexAt(const SGGlobePoint &point, int step) const
{
    float height = m_heights.at(point.m_x * step, point.m_y * step);
    return SG3DVertex(point.m_x * m_tileWidth + m_heightArea.x(), point.m_y * m_tileHeight + m_heightArea.y(),
                      height * (m_scale * m_heightFactor * m_heightScale));
}

SG3DVertex SG3DVertex::operator-(const SG3DVertex &other) const
{
    return SG3DVertex(m_values[0] - other.m_values[0], m_values[1] - other.m_values[1], m_values[2] - other.m_values[2], 1);
}

float CG3DRenderer::cameraDistance(const CG3DCamera &camera) const
{
    float height = camera.window().m_height;
    float angle = camera.angle();
    return height / (2 * tan(angle / 114.59155902616465));
}

int CG3DRenderer::tileIndex(const SGGlobePoint &cell) const
{
    return wrap(cell.m_x, m_grid.columns()) + wrap(cell.m_y, m_grid.rows()) * m_grid.columns();
}
