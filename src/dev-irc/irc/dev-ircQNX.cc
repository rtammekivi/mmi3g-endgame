/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E08043d44E3addEPKS0_=0x08044330 _ZN8CGIrcLogI9E08043d44E3addERKS0_=0x080443d8 _ZN9E08043d44aSERKS_=0x0806251c */
extern const char ircSourceFile[] __asm__("s_0806ed64");

#include "GIrcLogEntries.h"

template int CGIrcRingBuffer<E08043d44>::add(const E08043d44 *e);
template int CGIrcLog<E08043d44>::add(const E08043d44 &e);
