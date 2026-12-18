/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E080445ccE3addEPKS0_=0x08044740 _ZN8CGIrcLogI9E080445ccE3addERKS0_=0x080447e8 _ZN9E080445ccaSERKS_=0x080651e4 */
extern const char ircSourceFile[] __asm__("s_0806ef50");

#include "GIrcLogEntries.h"

template int CGIrcRingBuffer<E080445cc>::add(const E080445cc *e);
template int CGIrcLog<E080445cc>::add(const E080445cc &e);
