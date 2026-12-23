/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_nullPointer[] __asm__("s_09924bf0");

void SotOperatingMode::setAutomatic()
{
    switch (m_mode) {
    case Inactive:
        m_mode = Automatic;
        break;
    case Equidistant:
        m_mode = Automatic;
        if (!m_tracer) {
            sotTrace(&sotError, s_nullPointer, 55);
            return;
        }
        m_tracer->clear();
        break;
    }
}

void SotOperatingMode::setEquidistant(int spacing)
{
    if (spacing >= 100 && spacing <= 1000)
        m_spacing = spacing;
    else
        m_spacing = 500;
    switch (m_mode) {
    case Inactive:
        m_mode = Equidistant;
        break;
    case Automatic:
        m_mode = Equidistant;
        if (!m_tracer) {
            sotTrace(&sotError, s_nullPointer, 80);
            return;
        }
        m_tracer->convertTrack();
        break;
    }
}
