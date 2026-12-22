/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV26CNavDeviceSpeechOutputCtrl=0x0940b524 _ZN26CNavDeviceSpeechOutputCtrlD1Ev=0x081bc908 _ZN26CNavDeviceSpeechOutputCtrlD0Ev=0x081bc834 _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN25CSNCNavSpeechOutputClientD2Ev=0x081cef1c _ZN24CNavExDeviceSpeechOutputD1Ev=0x08e228f0 _ZdlPv=0x0807e414 */
#include "CNavDeviceSpeechOutputCtrl.h"

CNavDeviceSpeechOutputCtrl::~CNavDeviceSpeechOutputCtrl()
{
    CNavDeviceSpeechOutputCtrl *self = this;
    m_fblock->unregisterClient(self);
    m_proxy->unregister(this);
    m_proxy->release();
}
