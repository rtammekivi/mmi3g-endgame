/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZTV11CLitPoiTile=0x09828428 _ZN17CLitPoiTileHeaderC1Eji=0x08cdeedc _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CLitPoiTileC1ER22CISLitDatabaseIteratorjRK13CLitPoiTileDb=0x08cdeee4 */
#include "CLitPoiTileDb.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceCreateTile __asm__("d_098285d8");
extern const char s_poiNotFound[] __asm__("s_098284bc");
extern const char s_elementIsNotAPoi[] __asm__("s_098284d4");

CLitPoiTile::CLitPoiTile(CISLitDatabaseIterator &parser, unsigned poiAmount, const CLitPoiTileDb &database)
    : CHeapObject(19, 0), m_userLockCounter(0), m_header(poiAmount, parser.m_blockIndex)
{
    CGnTraceScope trace(&traceCreateTile);
    CLitPoiTileEntry *pois = getPois();
    if (!pois)
        return;
    CISLitFeature features[20];
    parser.setFeatures(features, 20);
    for (unsigned index = 0; index < poiAmount; index++) {
        CLitPoiTileEntry *poi = &pois[index];
        do {
            if (!parser.parse()) {
                GN_TRACE(&traceCreateTile, GnError, (s_poiNotFound, index, parser.m_recordNumber));
                m_header.m_poiAmount = index;
                parser.setFeatures(0, 0);
                return;
            }
        } while (parser.hasIndex() && parser.m_recordType != CISLitIterator::RecordCrossingEnd);
        if (parser.m_recordType != CISLitIterator::RecordFirstText) {
            GN_TRACE(&traceCreateTile, GnError, (s_elementIsNotAPoi, parser.m_recordNumber, index, parser.m_recordType));
            m_header.m_poiAmount = index;
            break;
        }
        unsigned short value = parser.m_lastTile;
        unsigned short multiple = 0;
        if (parser.m_lastTile > 65535 && parser.m_firstTile > 1023) {
            value = parser.m_lastTile % 10000;
            multiple = parser.m_lastTile / 10000;
        }
        poi->m_x = parser.getTileArea()->m_position.m_x;
        poi->m_y = parser.getTileArea()->m_position.m_y;
        poi->m_type = parser.m_firstTile;
        poi->m_value = value;
        poi->m_multiple = multiple;
        poi->m_flags = 0;
        poi->m_amount = parser.m_tileAmount;
        poi->m_kind = parser.m_tileKind;
        poi->m_priority = database.getPriorityOfType(poi->m_type);
        poi->m_scale = database.getMaxScaleOfType(poi->m_type) / 1000;
        poi->m_recordNumber = parser.m_recordNumber;
        poi->m_brand = 0;
        poi->m_address = 0;
        int featureAmount = parser.m_featureAmount;
        for (int feature = 0; feature < featureAmount; feature++) {
            switch (features[feature].m_type) {
            case CISLitFeature::TypeBrand:
                poi->m_brand = features[feature].m_value;
                if (poi->m_brand)
                    poi->m_flags |= CLitPoiTileEntry::FlagBrand;
                break;
            case CISLitFeature::TypeAddress:
                poi->m_address = features[feature].m_value;
                if (poi->m_address)
                    poi->m_flags |= CLitPoiTileEntry::FlagAddress;
                break;
            case CISLitFeature::TypePhone:
                if (features[feature].m_value)
                    poi->m_flags |= CLitPoiTileEntry::FlagPhone;
                break;
            }
        }
    }
    parser.setFeatures(0, 0);
}
