/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN20CTileElementAccessorC2Ev=0x092467d8 _ZTV19CLitPoiTileAccessor=0x099f59f8 _ZN19CLitPoiTileAccessorC1ERK18CLitPoiTileContentji=0x0925395c */
#include "CGnTrace.h"
#include "CTileElementAccessor.h"

extern const CGnTraceContext traceConstructor __asm__("d_099f5d44");
extern const CGnTraceContext traceGetNumberOfElementsOfForm __asm__("d_099f5d50");
extern const CGnTraceContext traceGetFirstIndexOfForm __asm__("d_099f5d5c");
extern const CGnTraceContext traceGetLastIndexOfForm __asm__("d_099f5d68");
extern const CGnTraceContext traceGetForm __asm__("d_099f5d74");
extern const CGnTraceContext traceGetBasicAttributes __asm__("d_099f5d80");
extern const CGnTraceContext traceGetAttribute __asm__("d_099f5d8c");
extern const CGnTraceContext traceGetBoundings __asm__("d_099f5d98");
extern const CGnTraceContext traceGetPoints __asm__("d_099f5da4");
extern const char s_isFirstRecord[] __asm__("s_099f5afc");
extern const char s_recordNotFound[] __asm__("s_099f5b38");
extern const char s_illegalRange[] __asm__("s_099f5b60");
extern const char s_isInRange[] __asm__("s_099f5b80");
extern const char s_isFormDefined[] __asm__("s_099f5c00");
extern const char s_empty[] __asm__("d_099f5c20");
extern const char s_isIndexValid[] __asm__("s_099f5ca4");

CLitPoiTileAccessor::CLitPoiTileAccessor(const CLitPoiTileContent &content, unsigned firstRecord, int numberOfPoi)
    : m_content(content)
{
    CGnTraceScope trace(&traceConstructor);
    m_firstRecord = firstRecord;
    m_numberOfPoi = numberOfPoi;
    if ((firstRecord == 0 && numberOfPoi <= 0) != 0) {
        m_numberOfPoi = m_content.getNumberOfPoi();
    } else {
        m_firstRecord = firstRecord - 1;
        while (m_firstRecord && (m_firstRecord >= m_content.getNumberOfPoi() || m_content.getPoi(m_firstRecord).m_recordIndex > firstRecord))
            m_firstRecord--;
        if (!(m_content.getPoi(m_firstRecord).m_recordIndex == firstRecord))
            GN_ASSERT(&traceConstructor, GnError, 60, s_isFirstRecord, (s_recordNotFound));
    }
    if (!(m_firstRecord + static_cast<unsigned>(m_numberOfPoi) <= m_content.getNumberOfPoi()))
        GN_ASSERT(&traceConstructor, GnError, 63, s_isInRange, (s_illegalRange));
}

unsigned short CLitPoiTileAccessor::getNumberOfElementsOfForm(EElementForm form) const
{
    if (form == ElementForm_Point)
        return m_numberOfPoi;
    GN_LIGHT_ASSERT(form != ElementForm_Undefined, &traceGetNumberOfElementsOfForm, GnWarning, 89, s_isFormDefined, (s_empty));
    return 0;
}

unsigned short CLitPoiTileAccessor::getFirstIndexOfForm(EElementForm form) const
{
    if (form == ElementForm_Point)
        return 0;
    GN_LIGHT_ASSERT(form != ElementForm_Undefined, &traceGetFirstIndexOfForm, GnWarning, 111, s_isFormDefined, (s_empty));
    return 0;
}

int CLitPoiTileAccessor::getLastIndexOfForm(EElementForm form) const
{
    CGnTraceScope trace(&traceGetLastIndexOfForm);
    if (form == ElementForm_Point)
        return m_numberOfPoi - 1;
    if (!(form != ElementForm_Undefined))
        GN_ASSERT(&traceGetLastIndexOfForm, GnWarning, 132, s_isFormDefined, (s_empty));
    return -1;
}

EElementForm CLitPoiTileAccessor::getForm(unsigned short elementIndex) const
{
    CGnTraceScope trace(&traceGetForm);
    if (elementIndex < m_numberOfPoi)
        return ElementForm_Point;
    GN_ASSERT(&traceGetForm, GnWarning, 155, s_isIndexValid, (s_empty));
    return ElementForm_Undefined;
}

void CLitPoiTileAccessor::getBasicAttributes(unsigned short elementIndex, TElementAttributes &attributes) const
{
    CGnTraceScope trace(&traceGetBasicAttributes);
    if (elementIndex < m_numberOfPoi) {
        const SLitPoi &poi = m_content.getPoi(m_firstRecord + elementIndex);
        attributes.m_kind = TElementAttributes::Kind_Poi;
        attributes.m_category = poi.m_8;
        if (poi.m_12 == 0) {
            reinterpret_cast<unsigned short &>(attributes.m_4) = poi.m_10;
            attributes.m_6 = 0;
        } else {
            attributes.m_4 = poi.m_12;
            attributes.m_6 = poi.m_10;
        }
        attributes.m_8 = 0;
        attributes.m_12 = poi.m_18 * 1000;
        attributes.m_pointAmount = 1;
        attributes.m_18 = 1;
        attributes.m_priority = 128 - poi.m_14;
        attributes.m_20 = poi.m_16;
        attributes.m_22 = 1;
        attributes.m_23 = 0;
        attributes.m_25 = 0;
        attributes.m_24 = 0;
        attributes.m_28 = 0;
        attributes.m_26 = 0;
        attributes.m_27 = 0;
        attributes.m_29 = -1;
        attributes.m_30 = poi.m_13;
    } else {
        GN_ASSERT(&traceGetBasicAttributes, GnError, 392, s_isIndexValid, (s_empty));
    }
}

int CLitPoiTileAccessor::getAttribute(unsigned short elementIndex, int attribute) const
{
    CGnTraceScope trace(&traceGetAttribute);
    if (elementIndex < m_numberOfPoi) {
        const SLitPoi &poi = m_content.getPoi(m_firstRecord + elementIndex);
        switch (attribute) {
        case Attribute_TileIndex:
            return m_content.getTileIndex();
        case Attribute_RecordIndex:
            return poi.m_recordIndex;
        case Attribute_Value28:
            return poi.m_28;
        case Attribute_Value24:
            return poi.m_24;
        }
        return 0;
    }
    GN_ASSERT(&traceGetAttribute, GnError, 428, s_isIndexValid, (s_empty));
    return 0;
}

void CLitPoiTileAccessor::getBoundings(unsigned short elementIndex, TElementBounds &bounds) const
{
    if (elementIndex < m_numberOfPoi) {
        const SLitPoi &poi = m_content.getPoi(m_firstRecord + elementIndex);
        bounds.m_left = bounds.m_right = poi.m_x;
        bounds.m_bottom = bounds.m_top = poi.m_y;
    } else {
        GN_LIGHT_ASSERT(elementIndex < m_numberOfPoi, &traceGetBoundings, GnError, 448, s_isIndexValid, (s_empty));
    }
}

unsigned short CLitPoiTileAccessor::getPoints(unsigned short elementIndex, unsigned short firstPoint, unsigned short pointAmount, CElementPointReceiver &receiver) const
{
    if ((elementIndex < m_numberOfPoi && firstPoint == 0) != 0) {
        const SLitPoi &poi = m_content.getPoi(m_firstRecord + elementIndex);
        if (receiver.addPoint(0, poi.m_x, poi.m_y, 0))
            return 1;
        return 0;
    }
    GN_LIGHT_ASSERT(elementIndex < m_numberOfPoi, &traceGetPoints, GnError, 489, s_isIndexValid, (s_empty));
    return 0;
}
