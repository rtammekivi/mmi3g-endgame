/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CSwdlIntMapD1Ev=0x0865d840 _ZN12CSwdlCharMapD1Ev=0x0865db10 _ZN12CSwdlFileMapD1Ev=0x0865da20 _ZN12CSwdlFlagMapD1Ev=0x0865d8d0 _ZN12CSwdlModeMapD1Ev=0x0865da50 _ZN13CSwdlEventMapD1Ev=0x0865db40 _ZN13CSwdlSpeedMapD1Ev=0x0865dab0 _ZN13CSwdlStateMapD1Ev=0x0865db70 _ZN13CSwdlTimerMapD1Ev=0x0865d990 _ZN14CSwdlBufferMapD1Ev=0x0865d8a0 _ZN14CSwdlResultMapD1Ev=0x0865d900 _ZN14CSwdlStringMapD1Ev=0x0865d870 _ZN15CSwdlRequestMapD1Ev=0x0865d960 _ZN16CSwdlProgressMapD1Ev=0x0865da80 _ZN16CSwdlTransferMapD1Ev=0x0865d9c0 _ZN19CSwdlOpenRequestMapD1Ev=0x0865d9f0 _ZN19CSwdlInflateDataMapD1Ev=0x0865d930 _ZN20CASWDLCurrentDevicesD0Ev=0x086677c0 _ZN20CASWDLCurrentDevicesD1Ev=0x08667bb4 _ZN21CSwdlCurrentDeviceMapD1Ev=0x0865dae0 _ZTV20CASWDLCurrentDevices=0x095b322c _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 */
#include "CASWDLCurrentDevices.h"


CASWDLCurrentDevices::~CASWDLCurrentDevices()
{
    int i;
    for (i = 0; i < m_transfers.count(); i++) {
        if (m_transfers.valueAt(i)) {
            delete m_transfers.valueAt(i);
            m_transfers.valueAt(i) = 0;
        }
    }
    m_transfers.clear();
    for (i = 0; i < m_buffers.count(); i++) {
        if (m_buffers.valueAt(i)) {
            delete[] m_buffers.valueAt(i);
            m_buffers.valueAt(i) = 0;
        }
    }
    m_buffers.clear();
    for (i = 0; i < m_openRequests.count(); i++) {
        if (m_openRequests.valueAt(i)) {
            ::operator delete(m_openRequests.valueAt(i));
            m_openRequests.valueAt(i) = 0;
        }
    }
    m_openRequests.clear();
    for (i = 0; i < m_uploadBuffers.count(); i++) {
        if (m_uploadBuffers.valueAt(i)) {
            ::operator delete(m_uploadBuffers.valueAt(i));
            m_uploadBuffers.valueAt(i) = 0;
        }
    }
    m_uploadBuffers.clear();
}
