/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZNK7CHBListI12CGMapPoiInfoEixEi=0x08114430 _ZN7CHBListI12CGMapPoiInfoE6insertEiiPKS0_=0x08120480 _ZN12CGMapPoiInfoC1Ev=0x08114978 _ZN12CGMapPoiInfoD1Ev=0x08110c84 _ZN7CHBListI12CGMapPoiInfoEaSERKS1_=0x08d32818 _ZN7CHBListI16CGMapObjectStateE6insertEiiPKS0_=0x08124450 */
#include "CGMapPosInfoCollector.h"

template <> void CHBList<CGMapPoiInfo>::insert(int index, int count, const CGMapPoiInfo *values);
template <> CHBList<CGMapPoiInfo> &CHBList<CGMapPoiInfo>::operator=(const CHBList<CGMapPoiInfo> &other);
template <> void CHBList<CGMapObjectState>::insert(int index, int count, const CGMapObjectState *values);

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &value) __asm__("FUN_08077954");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805ed94");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapPoiInfo &info) __asm__("FUN_08d320cc");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapPoiInfo &info) __asm__("FUN_08d32338");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapObjectSelection &selection) __asm__("FUN_08d321b0");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapObjectSelection &selection) __asm__("FUN_08d326bc");
CHBInputStream &operator>>(CHBInputStream &stream, CHBList<CGMapObjectState> &states) __asm__("FUN_08d324b8");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapPoiInfo &info)
{
    int type = info.m_type;
    writeEnum(stream, type);
    stream << info.m_name;
    stream << info.m_street;
    stream << info.m_town;
    stream << info.m_country;
    stream << info.m_brand;
    stream << info.m_description;
    stream << info.m_category;
    stream << (const unsigned short &)info.m_iconId;
    stream << info.m_objectId;
    int source = info.m_44;
    writeEnum(stream, source);
    writeEnum(stream, info.m_longitude);
    writeEnum(stream, info.m_latitude);
    stream << info.m_56;
    stream << info.m_60;
    stream << info.m_routeIndex;
    stream << info.m_area;
    writeEnum(stream, info.m_isSelected);
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGMapPoiInfo &info)
{
    int value;
    stream >> value;
    info.m_type = value;
    stream >> info.m_name;
    stream >> info.m_street;
    stream >> info.m_town;
    stream >> info.m_country;
    stream >> info.m_brand;
    stream >> info.m_description;
    stream >> value;
    info.m_category = value;
    stream >> (unsigned short &)info.m_iconId;
    stream >> info.m_objectId;
    stream >> value;
    info.m_44 = value;
    readEnum(stream, info.m_longitude);
    readEnum(stream, info.m_latitude);
    stream >> info.m_56;
    stream >> info.m_60;
    stream >> info.m_routeIndex;
    stream >> (CGMapRect &)info.m_area;
    readEnum(stream, info.m_isSelected);
    return stream;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapObjectSelection &selection)
{
    int type = selection.m_112[0];
    writeEnum(stream, type);
    stream << selection.m_112[1];
    writeEnum(stream, selection.m_position.m_x);
    writeEnum(stream, selection.m_position.m_y);
    writeEnum(stream, selection.m_112[3]);
    writeEnum(stream, selection.m_8);
    int count = selection.m_objects.count();
    writeEnum(stream, count);
    int last = selection.m_objects.count();
    for (int i = 0; i < last; i++)
        stream << selection.m_objects[i];
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGMapObjectSelection &selection)
{
    int type = 0;
    readEnum(stream, type);
    selection.m_112[0] = type;
    stream >> selection.m_112[1];
    readEnum(stream, selection.m_position.m_x);
    readEnum(stream, selection.m_position.m_y);
    readEnum(stream, selection.m_112[3]);
    readEnum(stream, selection.m_8);
    int count = 0;
    readEnum(stream, count);
    while (--count >= 0) {
        CGMapPoiInfo info;
        stream >> info;
        selection.m_objects.insert(selection.m_objects.count(), 1, &info);
    }
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CHBList<CGMapObjectState> &states)
{
    int count = 0;
    readEnum(stream, count);
    while (--count >= 0) {
        CGMapObjectState state;
        int id;
        stream >> id;
        state.m_id = id;
        stream >> (unsigned &)state.m_state;
        states.insert(states.count(), 1, &state);
    }
    return stream;
}

CGMapObjectSelection &CGMapObjectSelection::operator=(const CGMapObjectSelection &other)
{
    if (&other != this) {
        m_position = other.m_position;
        m_8 = other.m_8;
        m_112[0] = other.m_112[0];
        m_112[1] = other.m_112[1];
        m_objects = other.m_objects;
        m_112[0] = other.m_112[0];
        *(short *)&m_112[2] = *(const short *)&other.m_112[2];
        m_112[3] = other.m_112[3];
    }
    return *this;
}
