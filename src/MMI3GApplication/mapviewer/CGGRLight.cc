/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN9CGGRLightC1Ev=0x092f00bc */
#include "CGRenderer.h"

CGGRLight::CGGRLight() : m_isEnabled(1), m_4(0), m_angle(37), m_12(0), m_28(0), m_scale(1)
{
    m_position.m_x = 0;
    m_position.m_y = 0;
    m_position.m_z = 0;
}
