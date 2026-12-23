/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGGlobeRenderer.h"

void postStatus(const int &status) __asm__("FUN_08d17b34");

enum { DataMissing = 4 };

void CGGlobeRendererBase::checkTiles()
{
    if (m_loader->hasPendingTiles() || m_loader->hasMissingTiles())
        postStatus(DataMissing);
}
