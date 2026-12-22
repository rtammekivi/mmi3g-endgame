/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN20CMapScrollClientBaseD2Ev=0x00000000 _ZN20CMapScrollClientBaseC2Ev=0x0905fdd0 _ZN22CMapScrollDataListenerD2Ev=0x00000000 _ZN22CMapScrollDataListenerC2Ev=0x085690b4 _ZN16CMapScrollMapperD1Ev=0x00000001 _ZN16CMapScrollClientD1Ev=0x00000002 _ZTV21MapPresScrollSettings=0x09561748 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21MapPresScrollSettingsC1EP18CMapScrollListenerRK9CHBString=0x0856916c _ZN16CMapScrollMapperC1ERK9CHBStringP22CMapScrollDataListener=0x0856dd5c _ZN16CMapScrollClientC1ERK9CHBStringP16CMapScrollMapper=0x08523eb4 */
#include "MapPresScrollSettings.h"

extern const CHBTraceInfo traceScrollDefaults __asm__("d_09ce0768");
extern const char s_settingDefaults[] __asm__("s_09561834");

MapPresScrollSettings::MapPresScrollSettings(CMapScrollListener *listener, const CHBString &name)
    : m_mapper(name, this), m_client(name, &m_mapper), m_listener(listener)
{
    setReady(0);
}

void MapPresScrollSettings::setDefaults()
{
    CHBTrace trace(&traceScrollDefaults);
    trace.info(s_settingDefaults);
    setFrameRate(50);
    setTimeInterval(1000);
    setMode(0);
    if (m_isWideScreen != 0) {
        setSpeed1(7);
        setSpeed2(50);
        setSpeed3(150);
        m_mapper.speed1()->setSpeed1(7);
        m_mapper.speed2()->setSpeed2(50);
        m_mapper.speed3()->setSpeed3(150);
    } else {
        setSpeed1(15);
        setSpeed2(100);
        setSpeed3(300);
        m_mapper.speed1()->setSpeed1(15);
        m_mapper.speed2()->setSpeed2(100);
        m_mapper.speed3()->setSpeed3(300);
    }
    m_mapper.frameRate()->setFrameRate(50);
    m_mapper.timeInterval()->setTimeInterval(1000);
    m_mapper.mode()->setMode(0);
}
