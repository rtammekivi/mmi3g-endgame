/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZTV13CLitPoiTileDb=0x09827c6c _ZN13CLitPoiTileDbC1ER22CISLitDatabaseIteratorjjjjPKcjRK14CISLitLocation=0x08cddfec */
#include "CLitPoiTileDb.h"
#include "CGnTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" unsigned strlen(const char *text);

extern const CGnTraceContext traceOpenDatabase __asm__("d_09828404");
extern const char s_iterGetRecordTypeISLitPOIMainHeader[] __asm__("s_09828180");
extern const char s_wrongRecordType[] __asm__("s_098281ac");
extern const char s_errorInReadingType[] __asm__("s_098281c0");
extern const char s_unknownLayer[] __asm__("s_098281e0");
extern const char s_poiTileExpected[] __asm__("s_09828034");
extern const char s_iterGetRecordTypeISLitPOITile[] __asm__("s_09828048");
extern const char s_didNotFindLayerHeader[] __asm__("s_0982821c");
extern const char s_canNotOpen[] __asm__("s_09828244");

inline void *operator new(unsigned, void *memory) { return memory; }

static inline int isSet(const void *data) { return data != 0; }
static inline int isSet(unsigned size) { return size != 0; }

static inline int isSame(int first, int second) { return second == first; }

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && isSame(first.m_index, second.m_index);
}

static inline int isMissing(CISLitLocation location) { return location.m_block < 0; }
static inline int isZero(const TLitPoint &point) { return !point.m_x && !point.m_y; }
static inline int isEmpty(const TLitRectangle &rect) { return isZero(rect.m_lower) && isZero(rect.m_upper); }

static inline void reset(TLitPoint &point)
{
    point.m_x = 0;
    point.m_y = 0;
}

static inline void reset(TLitRectangle &rect)
{
    reset(rect.m_lower);
    reset(rect.m_upper);
}

static inline int openTileStart(CISLitDatabaseIterator &iterator)
{
    if (isMissing(iterator.getTileStart()))
        return 0;
    CISLitLocation location = iterator.getTileStart();
    return iterator.position(&location, 0, 0);
}

CLitPoiTileDb::CLitPoiTileDb(CISLitDatabaseIterator &iterator, unsigned tileAmount, unsigned subDirectoryAmount, unsigned layerAmount,
                             unsigned typeAmount, const char *styles, unsigned stylesSize, const CISLitLocation &header)
    : CHeapObject(17, 0)
{
    CGnTraceScope trace(&traceOpenDatabase);
    m_header = header;
    m_firstTile = header.m_block + 1;
    m_tileAmount = tileAmount;
    m_isEncoded = 0;
    m_id = 0;
    m_subDirectoryAmount = subDirectoryAmount;
    mNumberOfLayers = layerAmount;
    m_numberOfTypes = typeAmount;
    reset(m_boundRect);
    m_nameLocation = iterator.getCity();
    m_nameLength = iterator.m_nameLength;
    unsigned index;
    m_subDirectories = (CHeapObjectBasePointer *)(this + 1);
    for (index = 0; index < subDirectoryAmount; index++)
        new (&m_subDirectories[index]) CHeapObjectBasePointer;
    mLayers = (CLitPoiLayer *)(m_subDirectories + subDirectoryAmount);
    for (index = 0; index < layerAmount; index++)
        new (&mLayers[index]) CLitPoiLayer;
    m_types = (CLitPoiType *)(mLayers + layerAmount);
    for (index = 0; index < typeAmount; index++)
        new (&m_types[index]) CLitPoiType;
    char *text = (char *)(m_types + typeAmount);
    if (isSet(styles) & isSet(stylesSize))
        memcpy(text, styles, stylesSize);
    if (iterator.m_recordType != CISLitIterator::RecordCategories)
        GN_ASSERT(&traceOpenDatabase, GnError, 183, s_iterGetRecordTypeISLitPOIMainHeader, (s_wrongRecordType));
    iterator.rewind();
    for (int type = typeAmount; type > 0; type--) {
        if (!iterator.parseNext(0, 1))
            break;
    }
    for (index = 0; index < layerAmount; index++) {
        if (!iterator.parseNext(0, 0)) {
            mNumberOfLayers = index;
            break;
        }
        mLayers[index].m_location = iterator.getElementStart();
        mLayers[index].m_maxScale = iterator.m_tileY / 1000;
        mLayers[index].m_typeAmount = 0;
        int noStyles = 0;
        if (iterator.hasRawText() && iterator.m_rawText) {
            mLayers[index].m_styleAmount = iterator.m_tileAmount;
            mLayers[index].m_styles = (const unsigned short *)text;
            text += strlen(text) + 1;
        } else {
            mLayers[index].m_styleAmount = noStyles;
            mLayers[index].m_styles = (const unsigned short *)noStyles;
        }
        const CISLitArea *area = iterator.getTileArea();
        mLayers[index].m_boundRect.m_lower.m_x = area->m_lower.m_x;
        mLayers[index].m_boundRect.m_lower.m_y = area->m_lower.m_y;
        mLayers[index].m_boundRect.m_upper.m_x = area->m_upper.m_x;
        mLayers[index].m_boundRect.m_upper.m_y = area->m_upper.m_y;
    }
    GN_DEBUG();
    iterator.rewind();
    int isSorted = 1;
    for (index = 0; index < typeAmount; index++) {
        if (!iterator.parseNext(0, 0)) {
            GN_TRACE(&traceOpenDatabase, GnError, (s_errorInReadingType, index));
            break;
        }
        m_types[index].m_type = iterator.m_elementIndex;
        m_types[index].m_iconAmount = iterator.m_tileAmount;
        if (isSorted) {
            if (index) {
                if (m_types[index].m_type < m_types[index - 1].m_type)
                    isSorted = 0;
            }
        }
        unsigned short maxScale = iterator.m_tileY / 1000;
        if (!maxScale) {
            switch (m_types[index].m_type) {
            case 1:
                maxScale = 200;
                break;
            case 2:
                maxScale = 500;
                break;
            case 18:
                maxScale = 1000;
                break;
            case 19:
            case 21:
            case 28:
            case 31:
            case 33:
            case 36:
            case 44:
            case 62:
            case 67:
            case 72:
            case 73:
            case 75:
            case 157:
            case 158:
            case 159:
                maxScale = 100;
                break;
            case 7:
            case 14:
            case 17:
            case 26:
            case 27:
            case 42:
            case 56:
                maxScale = 50;
                break;
            default:
                maxScale = 20;
                break;
            }
        }
        m_types[index].m_maxScale = maxScale;
        m_types[index].m_priority = iterator.m_isHidden;
        m_types[index].m_nameLocation = iterator.getCity();
        m_types[index].m_nameLength = iterator.m_nameLength;
        CISLitLocation location = iterator.getElementStart();
        unsigned short layer;
        for (layer = 0; layer < mNumberOfLayers && !isEqual(mLayers[layer].m_location, location); layer++)
            ;
        if (layer < mNumberOfLayers) {
            m_types[index].m_layer = layer;
            mLayers[layer].m_typeAmount++;
            if (mLayers[layer].m_maxScale < maxScale)
                mLayers[layer].m_maxScale = maxScale;
        } else {
            GN_TRACE(&traceOpenDatabase, GnError,
                     (s_unknownLayer, m_types[index].m_type, index, location.m_block, (unsigned short)location.m_index));
            m_types[index].m_layer = -1;
        }
    }
    GN_DEBUG();
    for (index = 0; index < layerAmount; index++) {
        if (mLayers[index].m_location.m_block < 0) {
            mLayers[index].m_maxScale = 0;
            mLayers[index].m_typeAmount = 0;
        int noStyles = 0;
            reset(mLayers[index].m_boundRect);
        } else if (isEmpty(mLayers[index].m_boundRect)) {
            if (iterator.position(&mLayers[index].m_location, 0, 0) && iterator.m_recordType == 33 &&
                openTileStart(iterator)) {
                if (iterator.m_recordType == 34) {
                    const CISLitArea &firstArea = iterator.m_tileArea;
                    const CISLitArea &lastArea = iterator.m_poiArea;
                    mLayers[index].m_boundRect.m_lower.m_x = firstArea.m_lower.m_x;
                    mLayers[index].m_boundRect.m_lower.m_y = firstArea.m_lower.m_y;
                    mLayers[index].m_boundRect.m_upper.m_x = lastArea.m_upper.m_x;
                    mLayers[index].m_boundRect.m_upper.m_y = lastArea.m_upper.m_y;
                } else {
                    if (iterator.m_recordType != CISLitIterator::RecordPoiTile)
                        GN_ASSERT(&traceOpenDatabase, GnError, 340, s_iterGetRecordTypeISLitPOITile, (s_poiTileExpected));
                    const CISLitCursor &cursor = iterator.m_cursor;
                    int size = 1 << (cursor.m_start + cursor.m_depth);
                    mLayers[index].m_boundRect.m_lower.m_x = cursor.m_first;
                    mLayers[index].m_boundRect.m_lower.m_y = cursor.m_last;
                    mLayers[index].m_boundRect.m_upper.m_x += size;
                    mLayers[index].m_boundRect.m_upper.m_y += size;
                }
            } else {
                GN_TRACE(&traceOpenDatabase, GnError,
                         (s_didNotFindLayerHeader, index, mLayers[index].m_location.getBlock(), mLayers[index].m_location.getIndex()));
            }
        }
    }
    if (getNumberOfLayers() > 0) {
        GN_DEBUG();
        for (unsigned index = 0; index < mNumberOfLayers; index++)
            GN_DEBUG();
    } else {
        GN_TRACE(&traceOpenDatabase, GnError, (s_canNotOpen));
    }
}
