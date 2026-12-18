/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E08044d6cE3addEPKS0_=0x08044fc0 _ZN8CGIrcLogI9E08044d6cE3addERKS0_=0x0804506c _ZN9E08044d6caSERKS_=0x080638b8 _ZN15CGIrcRingBufferI9E08044da4E3addEPKS0_=0x08045184 _ZN8CGIrcLogI9E08044da4E3addERKS0_=0x08045230 _ZN9E08044da4aSERKS_=0x080639c8 */
extern const char ircSourceFile[] __asm__("s_0806f1fc");

#include "GIrcLogEntries.h"

template int CGIrcRingBuffer<E08044d6c>::add(const E08044d6c *e);
template int CGIrcLog<E08044d6c>::add(const E08044d6c &e);
template int CGIrcRingBuffer<E08044da4>::add(const E08044da4 *e);
template int CGIrcLog<E08044da4>::add(const E08044da4 &e);
