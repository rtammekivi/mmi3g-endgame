/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN18CASWDLFileCopyInfoC1Ev=0x08640b4c _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListImEC1Ev=0x08073e7c _ZN7CHBListIiEC1Ev=0x08099b5c */
#include "CASWDLFileCopyInfo.h"

CASWDLFileCopyInfo::CASWDLFileCopyInfo()
    : m_isDirectory(0), m_hardware(0), m_version(0), m_130(0), m_138(0), m_13c(0), m_140(0), m_144(0), m_148(0), m_154(0), m_160(0),
      m_184(1), m_188(0), m_18c(0), m_190(0), m_checksumSize(0), m_checkMode(0), m_1ac(255), m_1b0(0)
{
}
