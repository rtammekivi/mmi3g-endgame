/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN15SGVisibleCornerC1Ev=0x08d35fc8 _ZN15SGVisibleCornerC1ERK12CScreenPointRKf=0x092e1f8e _ZN15SGVisibleCornerD1Ev=0x08d35c90 _ZN7CHBListI15SGVisibleCornerE6resizeEiRKS0_=0x092e6cf0 _ZN7CHBListI15SGVisibleCornerE7reserveEi=0x092e6c20 _ZN7CHBListI15SGVisibleCornerE6insertEiiPKS0_=0x092e6d70 */
#include "CGVisibleCorner.h"

struct SGScreenCorner : SGGlobePosition {
    SGScreenCorner() : SGGlobePosition(0, 0) {}
    SGScreenCorner(double x, double y) : SGGlobePosition(x, y) {}
    ~SGScreenCorner() {}
};

void CGGlobeRenderer::visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera) const
{
    enum { CornerCount = 4 };

    SGFacePosition eye = camera.eye();
    SGFacePosition direction = camera.direction();
    corners.resize(0, SGVisibleCorner());
    corners.reserve(CornerCount);
    SGScreenCorner positions[CornerCount];
    positions[3] = SGScreenCorner(m_visibleRect.m_origin.x(), m_visibleRect.bottom());
    positions[2] = SGScreenCorner(m_visibleRect.right(), m_visibleRect.bottom());
    positions[1] = SGScreenCorner(m_visibleRect.right(), m_visibleRect.m_origin.y());
    positions[0] = SGScreenCorner(m_visibleRect.m_origin.x(), m_visibleRect.m_origin.y());
    const double *matrix = camera.viewMatrix();
    float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    float distance = (SGFacePosition(camera.pose().position().x(), camera.pose().position().y(), 0) - eye) * direction;
    for (int i = 0; i < CornerCount; i++) {
        camera.fromMap(positions[i]);
        float depth = (SGFacePosition(positions[i].x(), positions[i].y(), 0) - eye) * direction;
        float cornerScale = distance / depth * factor;
        append(corners, SGVisibleCorner(CScreenPoint((int)positions[i].x(), (int)positions[i].y()), cornerScale));
    }
    scale = (int)camera.pose().zoom();
}
