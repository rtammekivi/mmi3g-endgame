/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN8CHBEventC2Ev=0x08075b40 _ZN18CIOControllerEventC1ERK14CIoctrlMessage=0x088d57b8 _ZTV18CIOControllerEvent=0x096a5f08 */
#include "CIOControllerPresCtrl.h"

CIOControllerEvent::CIOControllerEvent(const CIoctrlMessage &message) : m_message(message)
{
}
