/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN7CHBListI13SGRouteChangeE6insertEiiPKS0_=0x08c9b4e4 */
#include "CGGdbMostRouteProvider.h"

template <> void CHBList<SGRouteChange>::insert(int index, int n, const SGRouteChange *values);

enum { GnChange = 64 };

struct SGRouteId {
    unsigned m_0;
    unsigned m_4;
    unsigned m_8;
    unsigned m_c;
};

extern const CGnTraceContext traceProcessSegment __asm__("d_09811a4c");
extern const CGnTraceContext traceSegmentChanged __asm__("d_09811b30");
extern const char textFalse[] __asm__("s_0981088c");
extern const char textUnexpectedEnd[] __asm__("s_09810894");
extern const char textAdditionalAttributes[] __asm__("s_098108b0");
extern const char textRouteAttributes[] __asm__("s_098108cc");
extern const char textUnknownType[] __asm__("s_098108e4");
extern const char textAdministrationNotNull[] __asm__("s_09810ea0");
extern const char textIsOperable[] __asm__("s_09811340");
extern const char textIgnoringNoAdministration[] __asm__("s_09811654");
extern const char textIgnoringNotOperable[] __asm__("s_09811698");
extern const char textInvalidChange[] __asm__("s_098116d4");
extern const char textRequired[] __asm__("s_09811700");
extern const char textChange[] __asm__("s_0981173c");
extern const char textNoChange[] __asm__("s_09811788");

#define CHECK_SIZE(line, size) \
    if (iterator.m_size < (size)) { \
        GN_ASSERT(&traceProcessSegment, GnError, line, textFalse, (textUnexpectedEnd)); \
        return false; \
    }

bool CGGdbMostRouteProvider::processSegment(CBlockIterator &iterator, SGMrdInformation &information)
{
    CGnTraceScope trace(&traceProcessSegment);
    information.m_mask = 0;
    information.m_count = 1;
    CHECK_SIZE(1267, 4);
    unsigned amount = iterator.readUInt32();
    for (unsigned i = 0; i < amount; i++) {
        CHECK_SIZE(1280, 1);
        switch (iterator.readUInt8()) {
        case 10:
            information.m_mask |= 0x2;
            break;
        case 12:
            CHECK_SIZE(1300, 1);
            information.m_mask |= 0x4;
            information.m_type = iterator.readUInt8();
            break;
        case 13:
            CHECK_SIZE(1316, 1);
            information.m_mask |= 0x8;
            information.m_state = iterator.readUInt8();
            break;
        case 14:
            CHECK_SIZE(1332, 2);
            information.m_mask |= 0x10;
            information.m_additionalAttributes = iterator.readUInt16();
            GN_TRACE(&traceProcessSegment, GnChange, (textAdditionalAttributes, information.m_additionalAttributes));
            break;
        case 140:
            CHECK_SIZE(1349, 1);
            information.m_mask |= 0x20;
            information.m_routeAttributes = iterator.readUInt8();
            GN_TRACE(&traceProcessSegment, GnChange, (textRouteAttributes, information.m_routeAttributes));
            break;
        case 25:
            CHECK_SIZE(1366, 4);
            information.m_mask |= 0x40;
            information.m_length = iterator.readUInt32();
            break;
        case 27:
            CHECK_SIZE(1382, 1);
            information.m_mask |= 0x100;
            information.m_60 = iterator.readUInt8();
            break;
        case 28:
            CHECK_SIZE(1398, 1);
            information.m_mask |= 0x200;
            information.m_64 = iterator.readUInt8();
            break;
        case 29:
            CHECK_SIZE(1414, 1);
            information.m_change = iterator.readUInt8();
            information.m_mask |= 0x80000;
            break;
        case 45:
            CHECK_SIZE(1430, 1);
            information.m_mask |= 0x80;
            information.m_56 = iterator.readUInt8();
            break;
        case 129:
            {
                SGRouteId id;
                CHECK_SIZE(1448, 16);
                information.m_mask |= 0x1;
                id.m_0 = iterator.readUInt32();
                id.m_4 = iterator.readUInt32();
                id.m_8 = iterator.readUInt32();
                id.m_c = iterator.readUInt32();
                information.m_key.set(id.m_0, id.m_4, id.m_8, id.m_c);
                unsigned char navId = m_navId;
                information.m_key.m_index = navId;
            }
            break;
        case 130:
            CHECK_SIZE(1470, 4);
            information.m_mask |= 0x10000;
            information.m_116 = iterator.readUInt32();
            break;
        case 134:
            CHECK_SIZE(1486, 4);
            iterator.advance(4);
            break;
        case 135:
            CHECK_SIZE(1500, 8);
            information.m_mask |= 0x4000;
            information.m_100[0] = iterator.readUInt32();
            information.m_100[1] = iterator.readUInt32();
            break;
        case 137:
            CHECK_SIZE(1517, 8);
            information.m_mask |= 0x8000;
            information.m_108[0] = iterator.readUInt32();
            information.m_108[1] = iterator.readUInt32();
            break;
        case 138:
            CHECK_SIZE(1534, 8);
            information.m_mask |= 0x1000;
            information.m_84[0] = iterator.readUInt32();
            information.m_84[1] = iterator.readUInt32();
            break;
        case 139:
            CHECK_SIZE(1551, 8);
            information.m_mask |= 0x2000;
            information.m_92[0] = iterator.readUInt32();
            information.m_92[1] = iterator.readUInt32();
            break;
        case 141:
            CHECK_SIZE(1568, 8);
            information.m_mask |= 0x400;
            information.m_68[0] = iterator.readUInt32();
            information.m_68[1] = iterator.readUInt32();
            break;
        case 142:
            CHECK_SIZE(1585, 8);
            information.m_mask |= 0x800;
            information.m_76[0] = iterator.readUInt32();
            information.m_76[1] = iterator.readUInt32();
            break;
        case 143:
            CHECK_SIZE(1604, 8);
            {
                information.m_count = iterator.readUInt32() + 1;
                unsigned size = iterator.readUInt32();
                CHECK_SIZE(1614, size);
                information.m_mask |= 0x20000;
                information.m_data.set(iterator.m_data, size);
                iterator.advance(size);
            }
            break;
        case 144:
            CHECK_SIZE(1632, 4);
            information.m_offset = iterator.readUInt32();
            information.m_mask |= 0x40000;
            break;
        default:
            GN_ASSERT(&traceProcessSegment, GnWarning, 1646, textFalse, (textUnknownType));
            return false;
        }
    }
    return true;
}

void CGGdbMostRouteProvider::processSegmentChangedEvent()
{
    CGnTraceScope trace(&traceSegmentChanged);
    CGGdbRouteAdministrationReference administration = getRouteAdministration(1);
    if (!administration.get()) {
        GN_ASSERT(&traceSegmentChanged, GnWarning, 632, textAdministrationNotNull,
                  (textIgnoringNoAdministration, m_navId));
        return;
    }
    if (!m_isOperable) {
        GN_ASSERT(&traceSegmentChanged, GnWarning, 640, textIsOperable, (textIgnoringNotOperable, m_navId));
        return;
    }
    const CGMostStream &stream = getRouteChange(m_proxy)->m_change.value();
    CBlockIterator iterator(stream.data(), stream.size());
    SGMrdInformation information;
    information.m_index = 0;
    bool status = processSegment(iterator, information);
    if (!(status && (information.m_mask & SGMrdInformation::Required) == SGMrdInformation::Required)) {
        GN_ASSERT(&traceSegmentChanged, GnWarning, 659, textRequired, (textInvalidChange, m_navId));
        return;
    }
    SGRouteChange change;
    change.m_state.m_change = information.m_change & 0x78;
    if (change.m_state.m_change) {
        change.m_key = information.m_key;
        if ((information.m_mask >> 18) & 1)
            change.m_state.m_offset = information.m_offset;
        else
            change.m_state.m_offset = 0;
        {
            char text[48];
            GN_TRACE(&traceSegmentChanged, GnInfo,
                     (textChange, m_navId, change.m_key.format(text), information.m_change, change.m_state.m_offset));
        }
        m_mrd.m_changes.insert(m_mrd.m_changes.count(), 1, &change);
        request();
    } else {
        char text[48];
        GN_TRACE(&traceSegmentChanged, GnInfo,
                 (textNoChange, m_navId, change.m_key.format(text), information.m_change, change.m_state.m_offset));
    }
}
