/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 __movstrSI12_i4=0x0804d180 _ZN11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEC1ERKS0_RKS2_=0x09361638 _ZN11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboED1Ev=0x09361654 _ZN11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEaSERKS3_=0x0936167c _ZN7CHBListI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEEixEi=0x09361adc _ZNK7CHBListI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEEixEi=0x09361778 _ZN7CHBListI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEE6insertEiiPKS4_=0x0936231c _ZN11CGCityTilesD1Ev=0x09361b2c _ZN11CGCityTilesC1Ev=0x09361e28 _ZN19CGCityVertexBuffersC1Eiii=0x093c4088 _ZN19CGCityVertexBuffersD1Ev=0x093c4ff4 _ZN23CGCityModelRendererBaseD2Ev=0x09364a30 _ZN23CGCityModelRendererBaseC2Eii=0x09364b1c _ZN22CGCityModelRendererVboC1Eii=0x09361e40 _ZN22CGCityModelRendererVbo27setTextureCoordinatePointerEii=0x093617b0 _ZN22CGCityModelRendererVbo16setNormalPointerEii=0x09361820 _ZN22CGCityModelRendererVbo16setVertexPointerEii=0x09361890 _ZN22CGCityModelRendererVbo10bindBufferEi=0x09361a1c _ZN22CGCityModelRendererVboD0Ev=0x09361b44 _ZN22CGCityModelRendererVboD1Ev=0x09361c50 _ZN22CGCityModelRendererVbo14releaseNewTileERK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE=0x09361d50 _ZN11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEC1Ev=0x09361dc8 _Z16hbListLowerBoundI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboE17CHBCompareEntriesIS4_16CGCompareTileIdsEEiPKT_iRS9_T0_=0x09361f04 _ZNK13CHBSortedListI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboE17CHBCompareEntriesIS4_16CGCompareTileIdsEE4findERKS4_=0x09361fac _Z10hbListCopyI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboEEvPT_PKS5_i=0x093622a0 _ZN13CHBSortedListI11CHBMapEntryI13CGHydraTileIdP16CGSceneryTileVboE17CHBCompareEntriesIS4_16CGCompareTileIdsEE12insertSortedERKS4_=0x09362484 _ZN22CGCityModelRendererVbo14processNewTileEv=0x09362544 _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZTV22CGCityModelRendererVbo=0x09a175ac _ZN22CGCityModelRendererVbo7newTileERK25CGSceneryContainerPointerI18CGSceneryContainerE=0x0936204c _Znwj=0x0807e738 _ZN16CGSceneryTileVboC1Ev=0x0936a5b4 */
#include "CGGMemTracker.h"
#include "CGCityModelRendererVbo.h"

void glVertexPointer(int size, int type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glNormalPointer(int type, int stride, const void *pointer) __asm__("FUN_0804c9a0");
void glTexCoordPointer(int size, int type, int stride, const void *pointer) __asm__("FUN_08048c44");

enum { GL_FLOAT = 0x1406 };

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBString cityModelRenderer __asm__("d_09d8c34c");
extern const CHBTraceInfo traceSetVertexPointer __asm__("d_09d8be90");
extern const CHBTraceInfo traceBindBuffer __asm__("d_09d8bea8");
extern const CHBTraceInfo traceNewTile __asm__("d_09d8be9c");
extern const char textAlreadyLoaded[] __asm__("s_09a17690");
extern const char textNoAccessor[] __asm__("s_09a176ac");
extern const char rendererFile[] __asm__("s_09a17634");
extern const char textOffset[] __asm__("s_09a17650");
extern const char textBuffer[] __asm__("s_09a1767c");

class CGGMemConsumer {
public:
    CGGMemConsumer(const CHBString &consumer) { memTracker.pushConsumer(consumer); }
    ~CGGMemConsumer() { memTracker.popConsumer(); }
};

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, rendererFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template <> int CGHydraTileIdList::find(const CGHydraTileId &value) const;

template CGCityTileEntry::CHBMapEntry();
template void hbListCopy(CGCityTileEntry *to, const CGCityTileEntry *from, int count);
template int hbListLowerBound(const CGCityTileEntry *values, int count, const CGCityTileEntry &value,
                              CHBCompareEntries<CGCityTileEntry, CGCompareTileIds> compare);
template int CGCityTileMap::find(const CGCityTileEntry &value) const;
template int CGCityTileMap::insertSorted(const CGCityTileEntry &value);

CGCityModelRendererVbo::CGCityModelRendererVbo(int bufferSize, int flags)
    : CGCityModelRendererBase(bufferSize, flags), m_newTile(CGHydraTileId(), 0), m_buffers(bufferSize, 0, bufferSize), m_isLoaded(0)
{
}

CGCityModelRendererVbo::~CGCityModelRendererVbo()
{
    CGGMemConsumer consumer(cityModelRenderer);
    if (m_newTile.value()) {
        m_newTile.value()->release(reinterpret_cast<CGVertexBufferManager *>(&m_buffers));
        delete m_newTile.value();
    }
    for (int i = 0; i < m_tiles.count(); i++) {
        m_tiles.at(i).value()->release(reinterpret_cast<CGVertexBufferManager *>(&m_buffers));
        delete m_tiles.at(i).value();
    }
    m_buffers.releaseAll();
}


void CGCityModelRendererVbo::processNewTile()
{
    if (m_newTile.value()) {
        m_isLoaded = m_newTile.value()->load(reinterpret_cast<CGVertexBufferManager *>(&m_buffers));
        if (m_isLoaded) {
            m_newTile.value()->setScale(m_scale);
            if (!m_tiles.add(m_newTile.key(), m_newTile.value())) {
                hbAssertFailed(146, rendererFile);
                m_newTile.value()->release(reinterpret_cast<CGVertexBufferManager *>(&m_buffers));
                delete m_newTile.value();
            }
            m_newTile = CGCityTileEntry(CGHydraTileId(), 0);
        }
    }
}

void CGCityModelRendererVbo::releaseNewTile(const CGHydraTileIdList &ids)
{
    if (m_newTile.value() && ids.find(m_newTile.key()) < 0) {
        delete m_newTile.value();
        m_newTile = CGCityTileEntry(CGHydraTileId(), 0);
    }
}

void CGCityModelRendererVbo::bindBuffer(int index)
{
    CHBTrace trace(&traceBindBuffer);
    const CGSceneryTileVbo *tile = m_tiles.at(index).value();
    if (!tile) {
        hbAssertFailed(193, rendererFile);
    } else {
        trace.info(textBuffer, tile->buffer());
        m_buffers.bind(tile->buffer());
    }
}

void CGCityModelRendererVbo::setVertexPointer(int index, int array)
{
    CHBTrace trace(&traceSetVertexPointer);
    const CGSceneryTileVbo *tile = m_tiles.at(index).value();
    if (!tile) {
        hbAssertFailed(244, rendererFile);
    } else {
        int offset = tile->vertexOffset(array);
        trace.info(textOffset, index, array, offset);
        glVertexPointer(3, GL_FLOAT, 0, m_buffers.data(offset));
    }
}

void CGCityModelRendererVbo::setNormalPointer(int index, int array)
{
    const CGSceneryTileVbo *tile = m_tiles.at(index).value();
    if (!tile)
        hbAssertFailed(256, rendererFile);
    else
        glNormalPointer(GL_FLOAT, 0, m_buffers.data(tile->normalOffset(array)));
}

void CGCityModelRendererVbo::setTextureCoordinatePointer(int index, int array)
{
    const CGSceneryTileVbo *tile = m_tiles.at(index).value();
    if (!tile)
        hbAssertFailed(266, rendererFile);
    else
        glTexCoordPointer(2, GL_FLOAT, 0, m_buffers.data(tile->textureCoordinateOffset(array)));
}

static inline int isPresent(const void *object)
{
    return object != 0;
}

void CGCityModelRendererVbo::newTile(const CGSceneryTilePointer &container)
{
    CHBTrace trace(&traceNewTile);
    void *accessor = container.m_container->m_accessor;
    if (accessor) {
        int isMissing = !isPresent(accessor);
        if (m_tiles.findKey(container.m_container->id()) < 0 && !isMissing) {
            CGSceneryTileVbo *tile = new CGSceneryTileVbo;
            tile->read(accessor, m_style ? m_style->landUseHeight() : 0.0f);
            CGCityModelLock lock(&m_semaphore);
            CGCityTileEntry &entry = m_newTile;
            if (!entry.value()) {
                entry.m_key = container.m_container->id();
                entry.m_value = tile;
            } else {
                hbAssertFailed(113, rendererFile);
                delete tile;
            }
        } else {
            trace.warning(textAlreadyLoaded, container.m_container->id().m_layer, container.m_container->id().m_tile);
        }
    } else {
        hbAssertFailed(103, rendererFile);
        trace.error(textNoAccessor, container.m_container->id().m_tile, container.m_container->id().m_layer);
    }
}
