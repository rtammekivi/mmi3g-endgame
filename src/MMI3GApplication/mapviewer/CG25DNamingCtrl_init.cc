/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fcheck-new -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CGNamingTransformC1Ev=0x08d59844 _ZN14CGNamingMatrixC1Ev=0x093c6644 _ZTV14CGNamingCamera=0x09a0ea84 _ZTV18CGNamingFlatCamera=0x09a0eaa0 _ZTV25CGNamingPerspectiveCamera=0x09a0eabc s_namingFlags=0x09a5f700 */
#include "CG25DNamingCtrl.h"

extern int s_namingFlags __asm__("s_namingFlags");

void CG25DNamingCtrl::init(CGNamingRenderer *renderer, CGNamingContext &context)
{
    m_renderer = renderer;
    if ((s_namingFlags & 2) > 0)
        m_isPerspective = 1;
    else if ((s_namingFlags & 1) > 0)
        m_isPerspective = 0;
    m_context = &context;
    switch (m_isPerspective) {
    case 0:
        m_camera = new CGNamingFlatCamera;
        break;
    case 1:
        m_camera = new CGNamingPerspectiveCamera;
        int modes[13];
        for (int i = 0; i < 13; i++)
            modes[i] = 1;
        modes[3] = 0;
        modes[7] = 0;
        m_renderer->setModes(modes);
        m_renderer->setContext(&context);
        break;
    }
    resetArea();
}
