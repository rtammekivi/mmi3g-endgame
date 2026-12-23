/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGTmcData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUpdateMRU __asm__("d_09d8acb0");
extern const char s_updateMRU[] __asm__("s_09a13a8c");

bool CGTmcTileUse::operator>(const CGTmcTileUse &other) const
{
    return m_time > other.m_time || (m_time == other.m_time && m_tile > other.m_tile);
}

bool CGTmcTileUse::operator==(const CGTmcTileUse &other) const
{
    return m_time == other.m_time && m_tile == other.m_tile;
}

bool CGTmcData::isSelected(int id) const
{
    return m_selection.count() == 0 || m_selection.find(id) >= 0;
}

void CGTmcData::updateMRU(CGTmcTileUse use)
{
    CHBTrace trace(&traceUpdateMRU);
    trace.info(s_updateMRU, use.m_tile, use.m_time);
    m_uses.removeValue(use);
    m_uses.append(use);
}

void CGTmcData::setSelection(const CGTmcIdList &ids)
{
    m_selection.resize(0, 0);
    for (int i = 0; i < ids.count(); i++)
        m_selection.insertSorted(ids.at(i));
    m_version++;
    update();
}

void CGTmcData::setLanguage(int language)
{
    m_version += m_language != language;
    m_language = language;
    update();
}
