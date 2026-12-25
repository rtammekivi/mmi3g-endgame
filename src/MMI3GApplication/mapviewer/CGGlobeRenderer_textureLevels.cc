/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGlobeRenderer.h"
#include "CGFaceRenderer.h"

extern int renderOptions __asm__("d_09a5f64c");
extern float globeMipmapOffset __asm__("d_09a5f640");

double computeLog(double value, int isDecimal) __asm__("FUN_0804b858");
double squareRoot(double value) __asm__("FUN_08048dcc");
double absolute(double value) __asm__("FUN_08048d78");
double tangent(double angle) __asm__("FUN_0804bd44");
double arcTangent(double value) __asm__("FUN_0804bee8");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

const double Pi = 3.14159265358979323846;
const double PixelAngle = 0.0001;

static inline double log(double value)
{
    return computeLog(value, 0);
}

static inline double binaryLog(double value)
{
    return log(value) / log(2.0);
}

void CGGlobeRenderer::updateTextureLevels(const CGGlobeCamera &camera, double scale)
{
    enum { UseMipmapOffset = 4096 };

    SGGlobePosition half(m_tileWidth * 0.5, m_tileHeight * 0.5);
    double distance = camera.window().size().m_y / (2 * tangent(camera.angle() * Pi / 360)) / scale;
    SGFacePosition direction = camera.direction();
    const SGGlobePosition &center = camera.pose().center();
    SGFacePosition eye(center.x() - direction.x() * distance, center.y() - direction.y() * distance, -direction.z() * distance);
    double directionX = direction.x();
    double directionY = direction.y();
    double eyeDepth = directionX * eye.x() + directionY * eye.y() + direction.z() * eye.z();
    double centerDepth = directionX * center.x() + directionY * center.y();
    double angle = tilt(&camera) * Pi / 180;
    double depth = centerDepth - eyeDepth;
    double pixelSize = depth * PixelAngle;
    for (int i = 0; i < TileCount; i++) {
        SGGlobeTile &tile = m_tiles[i];
        if (tile.isVisible()) {
            SGGlobePosition position(tile.m_position.x() + half.x(), tile.m_position.y() + half.y());
            double tileDepth = directionX * position.x() + directionY * position.y() - eyeDepth;
            double height = depth - tileDepth;
            double length = height / tangent(angle);
            double ray = squareRoot(length * length + height * height);
            double tileAngle = absolute(arcTangent(length / tileDepth));
            ray += pixelSize;
            double nextLength = ray * _Sin(angle, 1);
            double nextHeight = squareRoot(ray * ray - nextLength * nextLength);
            if (height < 0)
                nextHeight = -nextHeight;
            double nextAngle = arcTangent(nextLength / (depth - nextHeight));
            double tileOffset = tangent(tileAngle) * depth;
            double nextOffset = tangent(nextAngle) * depth;
            double pixels = pixelSize / (nextOffset - tileOffset);
            float viewHeight = m_viewHeight;
            if (viewHeight < 2 * camera.height()) {
                viewHeight = m_viewHeight;
                pixels *= viewHeight / (2 * camera.height());
            }
            float offset = -2.0f;
            if ((renderOptions & UseMipmapOffset) > 0)
                offset = globeMipmapOffset;
            tile.m_textureLevel = (int)(binaryLog(pixels) + offset);
            if (tile.m_textureLevel < 0)
                tile.m_textureLevel = 0;
            else if (tile.m_textureLevel > m_lastLevel)
                tile.m_textureLevel = m_lastLevel;
        }
    }
}
