/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/browser */
/* asmtree-syms: _ZN14CSGMapWindowIdC1Ei=0x080d2bce _ZN14CGMapLayerAreaC1ERK12CSGMapExtentS2_=0x080bc2a0 _ZN16CGMapLayerWindowC1EiiiRK12CSGMapExtent=0x08d5d1d4 */
#include "CGMapLayerWindow.h"

extern long long initCount __asm__("d_09a61774");

void initializeInvalidExtent() __asm__("FUN_08d5d240");

CGMapLayerWindow::CGMapLayerWindow(int id, int displayable, int isTransparent, const CSGMapExtent &fixedSize)
    : m_area(CSGMapExtent(0, 0), CSGMapExtent(0, 0)), m_id(id), m_isVisible(0), m_displayable(displayable),
      m_isUpdating(0), m_isTransparent(isTransparent), m_isRegistered(0), m_fixedSize(fixedSize)
{
}

const CSGMapExtent &CGMapLayerWindow::size() const
{
    const CSGMapExtent *size = &m_fixedSize;
    if ((m_fixedSize == invalidExtent) > 0)
        size = &m_area.m_size;
    return *size;
}

void initializeInvalidExtent()
{
    if (++initCount == 1) {
        invalidExtent.m_width = 0;
        invalidExtent.m_height = 0;
    }
}
