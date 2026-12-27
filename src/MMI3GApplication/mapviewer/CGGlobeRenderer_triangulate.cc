/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _FSin=0x0804a10c sqrtf=0x08049788 __fpscr_values=0x09a61230 */
#include "CGGlobeRenderer.h"

extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" float sqrtf(float value);

inline void toSphere(float &normalX, float &normalY, float &normalZ, float &pointX, float &pointY, float &pointZ, float x, float y, float curvature)
{
    if (curvature < 0 || curvature > 1)
        hbAssertFailed(225, fileCGGlobeRenderer);
    float stretch = (1 - curvature) * 4125296.0f / 6366197.5f + curvature;
    if (curvature > 0) {
        float bend = sqrtf(curvature);
        float latitude = y * bend;
        float longitude = x * bend;
        float width = _FSin(latitude, 1);
        normalX = _FSin(longitude, 0) * width;
        normalZ = _FSin(longitude, 1) * width;
        normalY = _FSin(latitude, 0);
        pointX = normalX * 6366197.5f / bend * stretch;
        pointY = normalY * 6366197.5f / bend;
        pointZ = normalZ * 6366197.5f / bend * stretch;
    } else {
        normalX = 0;
        normalY = 0;
        normalZ = 1;
        pointX = x * 6366197.5f * stretch;
        pointY = y * 6366197.5f;
        pointZ = 0;
    }
}

int CGGlobeRenderer::triangulate(SGGlobeTile *tile)
{
    if (!m_hasBuffer && m_vertexCount > m_vertexData.count() - 32) {
        m_redrawDelay = 10;
        return 0;
    }
    if (m_hasBuffer)
        m_vertexCount = tile->m_vertexOffset;
    int cells = m_7656 == 0 ? 1 : 4;
    float left = tile->m_position.x() / 4125296.0f;
    float top = (tile->m_position.y() + m_tileHeight) / 6366197.5f;
    float width = m_tileWidth / 4125296.0f / cells;
    float stepY = m_tileHeight / -6366197.5 / cells;
    const CScreenPoint &cell = tile->m_40;
    int textureColumn = wrap(cell.m_x, 8);
    int textureRow = wrap(cell.m_y, 8);
    float stepV;
    int count;
    float x;
    float y;
    float stepX;
    float u;
    float v;
    float stepU;
    float extent = 0.125f;
    u = textureColumn;
    v = textureRow;
    v *= extent;
    float divisor = cells;
    stepV = -extent / divisor;
    count = 0;
    x = left;
    y = top;
    stepX = width;
    u *= extent;
    v += extent;
    stepU = 0.125f / cells;
    int isShared = 0;
    m_vertexCount--;
    for (int row = 0; row < cells; row++) {
        for (int column = 0; column <= cells; column++) {
            float vertex[6];
            if (!isShared) {
                toSphere(vertex[0], vertex[1], vertex[2], vertex[3], vertex[4], vertex[5], x, y, m_7656);
                m_vertexData[++m_vertexCount] = u;
                m_vertexData[++m_vertexCount] = v;
                m_vertexData[++m_vertexCount] = vertex[0];
                m_vertexData[++m_vertexCount] = vertex[1];
                m_vertexData[++m_vertexCount] = vertex[2];
                m_vertexData[++m_vertexCount] = vertex[3];
                m_vertexData[++m_vertexCount] = vertex[4];
                m_vertexData[++m_vertexCount] = vertex[5];
            } else {
                count--;
            }
            toSphere(vertex[0], vertex[1], vertex[2], vertex[3], vertex[4], vertex[5], x, y + stepY, m_7656);
            m_vertexData[++m_vertexCount] = u;
            m_vertexData[++m_vertexCount] = v + stepV;
            m_vertexData[++m_vertexCount] = vertex[0];
            m_vertexData[++m_vertexCount] = vertex[1];
            m_vertexData[++m_vertexCount] = vertex[2];
            m_vertexData[++m_vertexCount] = vertex[3];
            m_vertexData[++m_vertexCount] = vertex[4];
            m_vertexData[++m_vertexCount] = vertex[5];
            x += stepX;
            u += stepU;
            count += 2;
            isShared = 0;
        }
        isShared = 1;
        y += stepY;
        v += stepV;
        stepX = -stepX;
        stepU = -stepU;
        x += stepX;
        u += stepU;
    }
    tile->m_vertexCount = count;
    m_vertexCount++;
    return count;
}
