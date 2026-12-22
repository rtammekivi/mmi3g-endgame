/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec memcpy=0x08049910 sprintf=0x0804bf58 __udivsi3_i4=0x0804a33c _ZN18CLitPoiTilePointerC1Ev=0x08cdeea8 _ZN20CLitPoiTileDbPointerC1ERKS_=0x08cdd418 _ZN13CLitPoiTileDbD1Ev=0x08cdd428 _ZN13CLitPoiTileDbD0Ev=0x08cdd484 _ZTV13CLitPoiTileDb=0x09827c6c */
#include "CLitPoiTileDb.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceGetMaxScaleOfLayer __asm__("d_098283bc");
extern const CGnTraceContext traceGetBoundRectOfLayer __asm__("d_098283c8");
extern const CGnTraceContext traceGetTypesOfLayer __asm__("d_098283d4");
extern const CGnTraceContext traceGetNumberOfStylesOfLayer __asm__("d_098283e0");
extern const CGnTraceContext traceGetStylesOfLayer __asm__("d_098283ec");
extern const char s_lITPOITileDBLayersTypes[] __asm__("s_09827d48");
extern const char s_mLayersLayerIndexMNumberOfLayers[] __asm__("s_09827e30");
extern const char s_invalidLayer[] __asm__("s_09827e58");
extern const char s_layerIndexMNumberOfLayersMLayers[] __asm__("s_09827f4c");

static inline int isBelow(unsigned first, unsigned second) { return first < second; }
static inline int isSet(const void *pointer) { return pointer != 0; }
static inline unsigned getSubDirectorySize() { return CLitPoiTileSubDirectory::SizeOfLitTileSubDirectory; }

CLitPoiTileDbPointer::CLitPoiTileDbPointer(const CLitPoiTileDbPointer &other) : CHeapObjectPointer(other)
{
}

CLitPoiTileDb::~CLitPoiTileDb()
{
    CGnTraceNull nullTrace;
    for (unsigned index = 0; index < m_subDirectoryAmount; index++)
        m_subDirectories[index].~CHeapObjectBasePointer();
}

void CLitPoiTileDb::getDescription(char *description)
{
    CGnTraceNull nullTrace;
    if (description)
        sprintf(description, s_lITPOITileDBLayersTypes, mNumberOfLayers, m_numberOfTypes, m_subDirectoryAmount);
}

int CLitPoiTileDb::getMaxScaleOfType(int type) const
{
    CGnTraceNull nullTrace;
    for (unsigned index = 0; index < m_numberOfTypes; index++) {
        if (m_types[index].m_type == type)
            return m_types[index].m_maxScale * 1000;
    }
    return -1;
}

int CLitPoiTileDb::findType(int type) const
{
    for (unsigned index = 0; index < m_numberOfTypes; index++) {
        if (m_types[index].m_type == type)
            return index;
    }
    return -1;
}

int CLitPoiTileDb::getPriorityOfType(int type) const
{
    CGnTraceNull nullTrace;
    int index = findType(type);
    if (index >= 0)
        return m_types[index].m_priority;
    return 0;
}

int CLitPoiTileDb::isEmptyLayer(unsigned layerIndex) const
{
    if (mLayers && layerIndex < mNumberOfLayers && mLayers[layerIndex].m_typeAmount)
        return 0;
    return 1;
}

int CLitPoiTileDb::getMaxScaleOfLayer(unsigned short layerIndex) const
{
    CGnTraceScope trace(&traceGetMaxScaleOfLayer);
    if (!(mLayers && layerIndex < mNumberOfLayers))
        GN_ASSERT(&traceGetMaxScaleOfLayer, GnError, 476, s_mLayersLayerIndexMNumberOfLayers, (s_invalidLayer));
    if (mLayers && layerIndex < mNumberOfLayers)
        return mLayers[layerIndex].m_maxScale * 1000;
    return -1;
}

void CLitPoiTileDb::getBoundRectOfLayer(unsigned short layerIndex, TLitRectangle &outBoundRect) const
{
    CGnTraceScope trace(&traceGetBoundRectOfLayer);
    if (!(mLayers && layerIndex < mNumberOfLayers))
        GN_ASSERT(&traceGetBoundRectOfLayer, GnError, 492, s_mLayersLayerIndexMNumberOfLayers, (s_invalidLayer));
    if (mLayers && layerIndex < mNumberOfLayers)
        outBoundRect = mLayers[layerIndex].m_boundRect;
}

int CLitPoiTileDb::getTypesOfLayer(unsigned short layerIndex, unsigned maxTypes, unsigned short *outTypes,
                                   unsigned short startAtIndex) const
{
    CGnTraceScope trace(&traceGetTypesOfLayer);
    unsigned short amount = 0;
    if (!(layerIndex < mNumberOfLayers && mLayers))
        GN_ASSERT(&traceGetTypesOfLayer, GnError, 509, s_layerIndexMNumberOfLayersMLayers, (s_invalidLayer));
    if (layerIndex < mNumberOfLayers && (isSet(mLayers) & isSet(outTypes))) {
        unsigned typesOfLayer = mLayers[layerIndex].m_typeAmount;
        for (unsigned index = 0; (isBelow(index, m_numberOfTypes) & isBelow(amount, maxTypes)) && amount < typesOfLayer;
             index++) {
            const CLitPoiType &type = m_types[index];
            if (type.m_layer == layerIndex) {
                if (startAtIndex)
                    startAtIndex--;
                else
                    outTypes[amount++] = type.m_type;
            }
        }
    }
    return amount;
}

int CLitPoiTileDb::getNumberOfStylesOfLayer(unsigned short layerIndex) const
{
    CGnTraceScope trace(&traceGetNumberOfStylesOfLayer);
    if (!(layerIndex < mNumberOfLayers && mLayers))
        GN_ASSERT(&traceGetNumberOfStylesOfLayer, GnError, 536, s_layerIndexMNumberOfLayersMLayers, (s_invalidLayer));
    if (layerIndex < mNumberOfLayers && mLayers)
        return mLayers[layerIndex].m_styleAmount;
    return 0;
}

const unsigned short *CLitPoiTileDb::getStylesOfLayer(unsigned short layerIndex) const
{
    CGnTraceScope trace(&traceGetStylesOfLayer);
    if (!(layerIndex < mNumberOfLayers && mLayers))
        GN_ASSERT(&traceGetStylesOfLayer, GnError, 552, s_layerIndexMNumberOfLayersMLayers, (s_invalidLayer));
    if (layerIndex < mNumberOfLayers && mLayers)
        return mLayers[layerIndex].m_styles;
    return 0;
}

CLitPoiTilePointer CLitPoiTileDb::getLoadedTile(unsigned tileNumber) const
{
    CGnTraceNull nullTrace;
    CLitPoiTilePointer tile;
    tileNumber -= m_firstTile;
    if (tileNumber < m_tileAmount) {
        unsigned directoryIndex = tileNumber / getSubDirectorySize();
        unsigned tileIndex = tileNumber - directoryIndex * getSubDirectorySize();
        if (directoryIndex < m_subDirectoryAmount && m_subDirectories) {
            CLitPoiTileSubDirectoryPointer directory(m_subDirectories[directoryIndex]);
            if (directory.isValid())
                tile = directory->getTile(tileIndex);
        }
    }
    return tile;
}
