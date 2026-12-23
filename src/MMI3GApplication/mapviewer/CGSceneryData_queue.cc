/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN13CGSceneryData12hasNewImagesEv=0x08d12a68 _ZN13CGSceneryData13takeContainerEv=0x08d13b80 _ZN13CGSceneryData14hasRoomEi=0x08d13424 _ZN13CGSceneryData16hasNewContainersEv=0x08d12a28 _ZN13CGSceneryData9setCentreERK12CScreenPoint=0x08d12ac8 _ZN13CGSceneryData9takeImageEv=0x08d13ff8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6removeEii=0x08d136e8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6resizeEiRKS2_=0x08d13a90 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEixEi=0x08d13534 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6removeEii=0x08d137cc _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6resizeEiRKS2_=0x08d13f08 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d13568 _ZN7CHBListIP23CGSceneryImageContainerEixEi=0x08d13644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGSceneryData7hasRoomEi=0x08d13424 */
#include "CGSceneryData.h"

extern const CHBTraceInfo d_takeContainer __asm__("d_09d0cc98");
extern const CHBTraceInfo d_takeImage __asm__("d_09d0cc8c");
extern const CHBTraceInfo d_hasRoom __asm__("d_09d0cc44");
extern const char s_containerLimit[] __asm__("s_09830bc4");
extern const char s_imageLimit[] __asm__("s_09830bf4");
extern const char s_imageReferences[] __asm__("s_09830c24");

int CGSceneryData::hasNewContainers()
{
    CGSceneryLock lock(&m_mutex);
    bool isEmpty = m_newContainers.count() == 0;
    return !isEmpty;
}

int CGSceneryData::hasNewImages()
{
    CGSceneryLock lock(&m_mutex);
    bool isEmpty = m_newImages.count() == 0;
    return !isEmpty;
}

void CGSceneryData::setCentre(const CScreenPoint &centre)
{
    CGSceneryLock lock(&m_mutex);
    m_centre = centre;
}

bool CGSceneryData::hasRoom(int type)
{
    CHBTrace trace(&d_hasRoom);
    bool hasRoom = false;
    switch (type) {
    case 0:
        hasRoom = m_containerLimit > (unsigned)m_containers.count();
        trace.info(s_containerLimit, m_containerLimit, m_containers.count(), !hasRoom);
        break;
    case 1:
        hasRoom = m_imageLimit > (unsigned)m_imageContainers.count();
        trace.info(s_imageLimit, m_imageLimit, m_imageContainers.count(), !hasRoom);
        if (trace.isEnabled(8)) {
            for (int i = 0; i < m_imageContainers.count(); i++)
                trace.info(s_imageReferences, m_imageContainers[i]->id().m_layer, m_imageContainers[i]->id().m_tile,
                           m_imageContainers[i]->references());
        }
        break;
    }
    return hasRoom;
}

CGSceneryContainerRef CGSceneryData::takeContainer()
{
    CHBTrace trace(&d_takeContainer);
    CGSceneryContainerRef container;
    CGSceneryLock lock(&m_mutex);
    if (m_newContainers.count() != 0) {
        container = m_newContainers[0];
        m_newContainers.remove(0, 0);
        m_newContainers.resize(m_newContainers.count() + 1, CGSceneryContainerRef());
        m_newContainers.resize(m_newContainers.count() - 1, CGSceneryContainerRef());
    }
    return container;
}

CGSceneryImageContainerRef CGSceneryData::takeImage()
{
    CHBTrace trace(&d_takeImage);
    CGSceneryImageContainerRef container;
    CGSceneryLock lock(&m_mutex);
    if (m_newImages.count() != 0) {
        container = m_newImages[0];
        m_newImages.remove(0, 0);
        m_newImages.resize(m_newImages.count() + 1, CGSceneryImageContainerRef());
        m_newImages.resize(m_newImages.count() - 1, CGSceneryImageContainerRef());
    }
    return container;
}
