/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E0804801cE3addEPKS0_=0x08047b44 _ZN8CGIrcLogI9E0804801cE3addERKS0_=0x08047bec _ZN9E0804801caSERKS_=0x08062ec8 _ZN15CGIrcRingBufferI9E08046e1cE3addEPKS0_=0x08047364 _ZN8CGIrcLogI9E08046e1cE3addERKS0_=0x08047410 _ZN9E08046e1caSERKS_=0x08062d30 _ZN15CGIrcRingBufferI9E08046eb0E3addEPKS0_=0x0804782c _ZN8CGIrcLogI9E08046eb0E3addERKS0_=0x080478d4 _ZN9E08046eb0aSERKS_=0x08062640 _ZN15CGIrcRingBufferI9E08046e78E3addEPKS0_=0x0804744c _ZN8CGIrcLogI9E08046e78E3addERKS0_=0x080474f8 _ZN9E08046e78aSERKS_=0x08063cc0 */
extern const char ircSourceFile[] __asm__("s_0806fa0c");

#include "GIrcLogEntries.h"

template int CGIrcRingBuffer<E0804801c>::add(const E0804801c *e);
template int CGIrcLog<E0804801c>::add(const E0804801c &e);
template int CGIrcRingBuffer<E08046e1c>::add(const E08046e1c *e);
template int CGIrcLog<E08046e1c>::add(const E08046e1c &e);
template int CGIrcRingBuffer<E08046eb0>::add(const E08046eb0 *e);
template int CGIrcLog<E08046eb0>::add(const E08046eb0 &e);
template int CGIrcRingBuffer<E08046e78>::add(const E08046e78 *e);
template int CGIrcLog<E08046e78>::add(const E08046e78 &e);
