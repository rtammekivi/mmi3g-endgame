/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN22CISLitDatabaseIteratorC1EP14CISLitDatabase=0x08ccea40 _ZN22CISLitDatabaseIteratorD1Ev=0x0822c41c _ZN20CLitPoiTileDbPointerC1Ev=0x08cdd3f4 _Znaj=0x0807e760 _ZdaPv=0x0807e79c strlen=0x0804cc08 _ZN13CLitPoiTileDbC1ER22CISLitDatabaseIteratorjjjjPKcjRK14CISLitLocation=0x08cddfec */
#include "CLitPoiTileDb.h"
#include "CGnTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" unsigned strlen(const char *text);

extern const CGnTraceContext traceCreateDatabase __asm__("d_09828410");
extern const char s_createLitDatabase[] __asm__("s_09828278");
extern const char s_canNotGetStyles[] __asm__("s_0982829c");
extern const char s_remain50000[] __asm__("s_098282b0");

static inline int isUnset(CISLitLocation location) { return location.m_block < 0; }
static inline int isSet(const void *data) { return data != 0; }
static inline int isBelow(unsigned first, unsigned second) { return first < second; }

CLitPoiTileDbPointer CLitPoiTileDb::create(CISLitDatabase *database, CHeapManagement *const management)
{
    CGnTraceScope trace(&traceCreateDatabase);
    CLitPoiTileDbPointer tileDatabase;
    CISLitDatabaseIterator iterator(database);
    const CISLitBlockInfo *info = database->getInfo();
    if (info && info->m_type > 0 && iterator.seek(0, 0, 0, 0) && iterator.m_recordType == 1 && isUnset(iterator.getCountry()) != 1) {
        int id = iterator.m_poiKey;
        GN_TRACE(&traceCreateDatabase, GnInfo, (s_createLitDatabase, id));
        int isEncoded = (unsigned)iterator.m_lowestValue >> 28 & 1;
        CISLitLocation location = iterator.getCountry();
        int firstTile = location.m_block + 1;
        int tileAmount = info->m_type - firstTile;
        if (tileAmount > 0 && iterator.position(&location, 0, 0) && iterator.m_recordType == CISLitIterator::RecordCategories) {
            int typeAmount = iterator.m_poiAmount;
            if (typeAmount > 0) {
                int layerAmount = iterator.m_priority;
                if (layerAmount > 0) {
                    unsigned subDirectoryAmount = (unsigned)(tileAmount + 255) / 256;
                    for (int type = typeAmount; type > 0; type--) {
                        if (!iterator.parseNext(0, 1))
                            break;
                    }
                    unsigned textSize = 5000;
                    unsigned length = 0;
                    char *text = new char[textSize];
                    for (unsigned layer = 0; layer < layerAmount && iterator.parseNext(0, 0); layer++) {
                        if (iterator.hasRawText() && iterator.m_rawText) {
                            if (text) {
                                unsigned remaining = textSize - length;
                                char *target = text + length;
                                int isRead;
                                while (!(isRead = iterator.getRawText(remaining, target))) {
                                    if (remaining > 50000) {
                                        GN_ASSERT(&traceCreateDatabase, GnError, 84, s_remain50000, (s_canNotGetStyles));
                                        isRead = 0;
                                        break;
                                    }
                                    char *previous = text;
                                    textSize *= 2;
                                    text = new char[textSize];
                                    if (!text) {
                                        isRead = 0;
                                        break;
                                    }
                                    memcpy(text, previous, length);
                                    remaining = textSize - length;
                                    target = text + length;
                                }
                                if (isRead)
                                    length += strlen(target) + 1;
                                else if (isBelow(length, textSize) & isSet(text))
                                    text[length++] = 0;
                            }
                        }
                    }
                    CLitPoiTileDb *object = new (management, subDirectoryAmount * sizeof(CHeapObjectBasePointer) +
                        layerAmount * sizeof(CLitPoiLayer) + typeAmount * sizeof(CLitPoiType) + length)
                        CLitPoiTileDb(iterator, tileAmount, subDirectoryAmount, layerAmount, typeAmount, text, length, location);
                    if (object) {
                        object->m_isEncoded = isEncoded;
                        object->m_id = id;
                        if (object->getNumberOfLayers() > 0)
                            tileDatabase.set(object);
                        else
                            object->m_time = getHeapTime();
                    }
                    delete[] text;
                }
            }
        }
    }
    return tileDatabase;
}
