/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12CMapPositionC1Ev=0x08d6633c _Z10hbListCopyI14CCenterRequestEvPT_PKS1_i=0x0855dcb8 _ZN7CHBListI14CCenterRequestE6insertEiiPKS0_=0x0855dd34 _ZN7CHBListIfE7reserveEi=0x0816950c _ZN7CHBListIfE6resizeEiRKf=0x0855f058 */
#include "CHBList.h"
#include "CMapPresCtrlHelper.h"

CDestinationRequest &CDestinationRequest::operator=(const CDestinationRequest &other)
{
    m_token = other.m_token;
    m_command = other.m_command;
    m_flags = other.m_flags;
    m_destinationType = other.m_destinationType;
    return *this;
}

CCenterRequest &CCenterRequest::operator=(const CCenterRequest &other)
{
    m_token = other.m_token;
    m_zoomType = other.m_zoomType;
    m_position = other.m_position;
    m_animated = other.m_animated;
    return *this;
}

template void CHBList<CCenterRequest>::insert(int index, int n, const CCenterRequest *values);

template <> void CHBList<float>::reserve(int n);
template void CHBList<float>::resize(int n, const float &fill);
