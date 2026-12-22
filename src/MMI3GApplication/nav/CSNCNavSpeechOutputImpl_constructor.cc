/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSNCNavSpeechOutputImplC1Ev=0x081f0cd4 _ZTV23CSNCNavSpeechOutputImpl=0x09415088 _ZN16CNavSpeechObjectC2Ev=0x08075388 _ZN23CSNCNavSpeechOutputStubC2Ev=0x08e4fb54 _ZN20CNavSpeechRingReaderC2Ev=0x08e45ecc _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN23CNavSpeechOutputFromMMIC1EP23CSNCNavSpeechOutputImpl=0x081f1614 */
#include "CSNCNavSpeechOutputImpl.h"

enum { MAX_ORDERS = 4 };

CSNCNavSpeechOutputImpl::CSNCNavSpeechOutputImpl()
    : m_auftragVector(MAX_ORDERS), m_channel(speechRingSpeicher.openOutputChannel()), m_audioMode(0), m_fromMMI(this)
{
    setNotification(0);
    setAdviceState(0);
}
