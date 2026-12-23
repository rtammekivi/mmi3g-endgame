/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-guess-branch-probability */
#define MAPNAME_FILE "s_09a00c24"
#include "CGMapNameIcon.h"

int CGMapNameIcon::releaseImages(CGMapNameContext *view, const SGMapNamePoint &, CGMapNameDrawContext *context, void *, int mode)
{
    int isKept = 0;
    m_drawMode = mode;
    if (mode == CGMapNameTarget::KindImage) {
        if (m_target.image()) {
            isKept = 1;
            if (context->isImageUnused(m_target.image())) {
                m_target.release(context);
                isKept = 0;
            }
        }
    } else if (mode == CGMapNameTarget::KindFace) {
        if (m_target.image() && m_style) {
            if (view->bufferRect().contains(m_geoPosition)) {
                isKept = 1;
            } else {
                m_target.release(context);
                m_style->releaseTexture(context, container() != 0);
            }
        }
    }
    return isKept;
}
