/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15SGVisibleCornerC1Ev=0x08d35fc8 _ZN15SGVisibleCornerC1ERK12CScreenPointRKf=0x092e1f8e _ZN15SGVisibleCornerD1Ev=0x08d35c90 _ZN7CHBListI15SGVisibleCornerE6resizeEiRKS0_=0x092e6cf0 _ZN7CHBListI15SGVisibleCornerE7reserveEi=0x092e6c20 _ZN7CHBListI15SGVisibleCornerE6insertEiiPKS0_=0x092e6d70 _ZN7CHBListI15SGVisibleCornerEixEi=0x08d356b0 */
#include "CG3DRenderer.h"
#include "CGVisibleCorner.h"

double scaleY(const double *matrix) __asm__("FUN_092cfc7c");

extern const CHBTraceInfo traceGetVisibleArea __asm__("d_09d8a01c");
extern const char textCurrentScale[] __asm__("s_09a0ae30");

void CG3DRenderer::visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CG3DCamera &camera, float stretch)
{
    enum { CornerCount = 4, LargestScale = 36437300 };

    CHBTrace trace(&traceGetVisibleArea);
    const CGGlobeCamera &view = reinterpret_cast<const CGGlobeCamera &>(camera);
    SGFacePosition eye = view.eye();
    SGFacePosition direction = view.direction();
    corners.resize(0, SGVisibleCorner());
    corners.reserve(CornerCount);
    float right;
    float bottom;
    float top;
    float near;
    float far;
    float distance;
    float left;
    calculateFrustum(camera, distance, left, right, bottom, top, near, far);
    updateTextureArea(camera, distance, bottom, top, near, far);
    const double *matrix = camera.viewMatrix();
    float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    float depth = (SGFacePosition(view.pose().position().x(), view.pose().position().y(), 0) - eye) * direction;
    SGPolygonVector positions[CornerCount];
    view.visibleCorners(positions, m_isPerspective);
    append(corners, SGVisibleCorner(rounded(positions[0]), 1.0f));
    append(corners, SGVisibleCorner(rounded(positions[1]), 1.0f));
    append(corners, SGVisibleCorner(rounded(positions[2]), 1.0f));
    append(corners, SGVisibleCorner(rounded(positions[3]), 1.0f));
    for (int i = 0; i < corners.count(); i++) {
        float cornerDepth = (SGFacePosition(corners[i].m_position.x(), corners[i].m_position.y(), 0) - eye) * direction;
        corners[i].m_scale = depth / cornerDepth * factor;
    }
    if (m_heightArea.width() != 0) {
        int level = levelFor(camera);
        double width;
        double height;
        tileSize(width, height, level);
        if (stretch != 0)
            scale = (int)(view.pose().zoom() * width / (m_stripeSize.x() / scaleY(camera.viewMatrix())) * stretch);
        else
            scale = (int)view.pose().zoom();
    } else {
        scale = (int)view.pose().zoom();
    }
    if (scale > LargestScale)
        scale = LargestScale;
    m_viewScale = scale;
    trace.info(textCurrentScale, m_viewScale);
}
