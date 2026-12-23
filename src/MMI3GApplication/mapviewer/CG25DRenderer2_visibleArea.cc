/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN15SGVisibleCornerC1Ev=0x08d35fc8 _ZN15SGVisibleCornerC1ERK12CScreenPointRKf=0x092e1f8e _ZN15SGVisibleCornerD1Ev=0x08d35c90 _ZN7CHBListI15SGVisibleCornerE6resizeEiRKS0_=0x092e6cf0 _ZN7CHBListI15SGVisibleCornerE7reserveEi=0x092e6c20 _ZN7CHBListI15SGVisibleCornerE6insertEiiPKS0_=0x092e6d70 _ZN7CHBListI15SGVisibleCornerEixEi=0x08d356b0 */
#include "CG25DRenderer2.h"
#include "CGVisibleCorner.h"

void CG25DRenderer2::visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera) const
{
    enum { CornerCount = 4 };

    SGFacePosition eye = camera.eye();
    SGFacePosition direction = camera.direction();
    corners.resize(0, SGVisibleCorner());
    corners.reserve(CornerCount);
    const double *matrix = camera.viewMatrix();
    float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    float distance = (SGFacePosition(camera.pose().position().x(), camera.pose().position().y(), 0) - eye) * direction;
    SGPolygonVector positions[CornerCount];
    camera.visibleCorners(positions, 0);
    append(corners, SGVisibleCorner(rounded(positions[0]), 1.0f));
    append(corners, SGVisibleCorner(rounded(positions[1]), 1.0f));
    append(corners, SGVisibleCorner(rounded(positions[2]), 1.0f));
    append(corners, SGVisibleCorner(rounded(positions[3]), 1.0f));
    for (int i = 0; i < corners.count(); i++) {
        float depth = (SGFacePosition(corners[i].m_position.x(), corners[i].m_position.y(), 0) - eye) * direction;
        corners[i].m_scale = distance / depth * factor;
    }
    scale = (int)camera.pose().zoom();
}
