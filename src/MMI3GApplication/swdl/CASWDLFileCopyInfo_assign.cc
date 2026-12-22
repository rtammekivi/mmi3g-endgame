/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9CHBStringEaSERKS1_=0x080b1208 _ZN7CHBListImEaSERKS0_=0x080d6bd4 _ZN7CHBListIiEaSERKS0_=0x0832d5f8 */
#include "CASWDLFileCopyInfo.h"

CASWDLFileCopyInfo &CASWDLFileCopyInfo::operator=(const CASWDLFileCopyInfo &other)
{
    m_isDirectory = other.m_isDirectory;
    m_device = other.m_device;
    m_module = other.m_module;
    m_hardware = other.m_hardware;
    m_10 = other.m_10;
    m_version = other.m_version;
    m_18 = other.m_18;
    m_1c = other.m_1c;
    m_dependsDevices = other.m_dependsDevices;
    m_dependsVersions = other.m_dependsVersions;
    m_40 = other.m_40;
    m_50 = other.m_50;
    m_60 = other.m_60;
    m_70 = other.m_70;
    m_80 = other.m_80;
    m_90 = other.m_90;
    m_a0 = other.m_a0;
    m_b0 = other.m_b0;
    m_c0 = other.m_c0;
    m_d0 = other.m_d0;
    m_installedVersions = other.m_installedVersions;
    m_installed = other.m_installed;
    m_100 = other.m_100;
    m_requiredComponents = other.m_requiredComponents;
    m_requiredVersions = other.m_requiredVersions;
    m_130 = other.m_130;
    m_134 = other.m_134;
    m_138 = other.m_138;
    m_13c = other.m_13c;
    m_140 = other.m_140;
    m_144 = other.m_144;
    m_148 = other.m_148;
    m_14c = other.m_14c;
    m_150 = other.m_150;
    m_154 = other.m_154;
    m_15c = other.m_15c;
    m_160 = other.m_160;
    m_removeFiles = other.m_removeFiles;
    m_removeModules = other.m_removeModules;
    m_184 = other.m_184;
    m_188 = other.m_188;
    m_18c = other.m_18c;
    m_190 = other.m_190;
    m_checksumSize = other.m_checksumSize;
    m_checksums = other.m_checksums;
    m_checkMode = other.m_checkMode;
    m_1ac = other.m_1ac;
    m_1b0 = other.m_1b0;
    m_1b4 = other.m_1b4;
    m_target = other.m_target;
    return *this;
}
