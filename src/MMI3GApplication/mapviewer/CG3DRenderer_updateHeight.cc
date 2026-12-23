/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

void CG3DRenderer::updateHeight(const CGGlobeCamera &camera, float scale)
{
    const double *matrix = camera.viewMatrix();
    double factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    if (m_styles && m_styles->m_isLightVisible) {
        SGGlobePosition position = m_styles->m_lightPosition;
        camera.toMap(position, m_isPerspective);
        SGGlobeVector point(position.x(), position.y());
        m_light.place(point, -camera.pose().heading(), factor, this);
        m_height = m_light.height() / heightScale();
    } else {
        SGGlobePosition center = camera.pose().center();
        SGGlobeVector position(center.x(), center.y());
        float height;
        if (heightAt(height, position))
            m_height = height;
    }
    m_scaledHeight = m_height * factor;
    m_mapScale = scale / factor;
}
