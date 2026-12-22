/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV18CGMmeMostDevConfig=0x09971238 _ZN18CGMmeMostDevConfigC2Ev=0x08fe5f54 _ZN16CSpeechSourceMapC1Ev=0x081c419c */
#include "CGMmeMostDevConfig.h"



enum {
    MME_FBLOCK_ID = 0xc7
};

CGMmeMostDevConfig::CGMmeMostDevConfig()
    : m_fblockId(MME_FBLOCK_ID), m_instanceId(1), m_dtcpRequired(0), m_syncDataSinkCount(0)
{
}
