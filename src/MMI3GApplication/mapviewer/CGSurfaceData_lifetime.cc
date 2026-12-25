/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN13CGSurfaceDataC1Ej=0x09347aa0 _ZN13CGSurfaceDataD1Ev=0x093473ec _ZN13CGSurfaceDataD0Ev=0x093472a0 _ZThn8_N13CGSurfaceDataD1Ev=0x093473e0 _ZThn8_N13CGSurfaceDataD0Ev=0x09347294 _ZTV13CGSurfaceData=0x09a12ad8 _ZTV20CGSurfaceHydraClient=0x0956e7e0 _ZTV22CGSurfaceHydraListener=0x09830b98 _ZN14CHBTimerClientC2Ev=0x0808581c _ZN14CHBTimerClientD2Ev=0x080857fc _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZN20CGSurfaceRequestListC1Ev=0x08d1323c _ZN20CGSurfaceRequestListD1Ev=0x08d1325c _ZN17CGSurfaceTileListC1Ev=0x08c8b564 _ZN17CGSurfaceTileListD1Ev=0x08c89970 _ZN14CGSurfaceTimerC1EP14CHBTimerClient=0x08094968 _ZN14CGSurfaceTimerD1Ev=0x08094ab4 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN25CGSurfaceTextureContainerC1Ev=0x09348c78 _ZN25CGSurfaceTextureContainerD1Ev=0x09348c48 _ZN24CGSurfaceTextureIteratorD1Ev=0x09348b02 _ZN28CGSurfaceDataResponseHandlerC1EP13CGSurfaceData=0x093483e8 memset=0x0804b7cc _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGSurfaceData.h"

extern "C" void *memset(void *dst, int value, unsigned size);

enum { Listener_All = 0xc0000000 };

CGSurfaceData::CGSurfaceData(unsigned tileLimit)
    : m_mutex(1, 0), m_hydra(0), m_state(0), m_tileLimit(tileLimit), m_timer(self())
{
    memset(m_layers, 0, sizeof(m_layers));
    for (unsigned i = 0; i < tileLimit; i++)
        m_handlers.append(new CGSurfaceDataResponseHandler(this));
}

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
