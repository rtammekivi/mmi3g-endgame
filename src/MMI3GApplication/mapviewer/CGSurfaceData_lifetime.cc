/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CGSurfaceDataD1Ev=0x093473ec _ZN13CGSurfaceDataD0Ev=0x093472a0 _ZThn4_N13CGSurfaceDataD1Ev=0x09346df8 _ZThn8_N13CGSurfaceDataD1Ev=0x093473e0 _ZThn8_N13CGSurfaceDataD0Ev=0x09347294 _ZTV13CGSurfaceData=0x09a12ad8 _ZN14CHBTimerClientD2Ev=0x080857fc _ZN8CHBMutexD1Ev=0x080847ec _ZN20CGSurfaceRequestListD1Ev=0x08d1325c _ZN17CGSurfaceTileListD1Ev=0x08c89970 _ZN14CGSurfaceTimerD1Ev=0x08094ab4 _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN25CGSurfaceTextureContainerD1Ev=0x09348c48 _ZN24CGSurfaceTextureIteratorD1Ev=0x09348b02 _ZdlPv=0x0807e414 */
#include "CGSurfaceData.h"

enum { Listener_All = 0xc0000000 };

CGSurfaceData::~CGSurfaceData()
{
    if (m_hydra) {
        CGSurfaceTextureIterator textures = m_tiles.textures(WithAccessor);
        while (textures.next()) {
            CGSurfaceTexture *texture = textures.current();
            m_hydra->release(texture->m_accessor);
        }
        m_hydra->removeListener(Listener_All, this);
        m_hydra = 0;
        for (int i = 0; i < m_handlers.count(); i++) {
            delete m_handlers.at(m_handlers.count() - 1);
            m_handlers.removeLast();
        }
    }
}
