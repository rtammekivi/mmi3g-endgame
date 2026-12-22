/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CGNavMapAppAttributeAC1Ev=0x0811294c _ZN21CGNavMapAppAttributeBC1Ev=0x0810f788 _ZN21CGNavMapAppAttributeCC1Ev=0x0810f770 _ZN21CGNavMapAppAttributeDC1Ev=0x08d666bc _ZN21CGNavMapAppAttributeEC1Ev=0x081231d0 _ZN21CGNavMapAppAttributeGC1Ev=0x08d6633c _ZN21CGNavMapAppAttributeHC1Ev=0x08111bec _ZN21CGNavMapAppAttributeIC1Ev=0x08d67868 _ZN21CGNavMapAppAttributeJC1Ev=0x08121258 _ZN21CGNavMapAppAttributeKC1Ev=0x08d67cc4 _ZN21CGNavMapAppAttributeLC1Ev=0x08d672e4 _ZN21CGNavMapAppAttributeMC1Ev=0x08d314ec _ZN21CGNavMapAppAttributeNC1Ev=0x081138a8 _ZN21CGNavMapAppAttributeOC1Ev=0x0816635c _ZN21CGNavMapAppAttributePC1Ev=0x08112374 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiEaSERKS0_=0x080d6bd4 _ZN16CSGMapAppPayloadC1Ev=0x08169154 _ZN16CSGMapAppPayloadC1ER14CHBInputStream=0x0816a508 _ZN16CSGMapAppPayloadC1ERKS_=0x0816a6d8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGNavMapAppStub.h"

extern template class CHBList<int>;

CSGMapAppPayload::CSGMapAppPayload()
{
}

CSGMapAppPayload::CSGMapAppPayload(CHBInputStream &stream)
{
    stream >> *this;
}

CSGMapAppPayload::CSGMapAppPayload(const CSGMapAppPayload &other)
{
    *this = other;
}
