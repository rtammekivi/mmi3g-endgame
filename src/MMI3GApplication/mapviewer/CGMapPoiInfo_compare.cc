/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGMapPosInfoCollector.h"

bool CGMapPoiInfo::operator==(const CGMapPoiInfo &other) const
{
    return m_type == other.m_type && m_objectId == other.m_objectId && m_name == other.m_name && m_name == other.m_name && m_street == other.m_street
           && m_town == other.m_town && m_country == other.m_country && m_brand == other.m_brand && m_description == other.m_description
           && m_44 == other.m_44 && m_56 == other.m_56 && m_60 == other.m_60 && m_category == other.m_category;
}
