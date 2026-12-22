/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGRPMJob.h"

extern const CHBTraceInfo descriptorInfo __asm__("d_09d7da44");
extern const char typeDiffersText[] __asm__("d_09982820");
extern const char quantityDiffersText[] __asm__("d_09982870");

int CResourceDescriptorBase::isEquivalentTo(CResourceDescriptorBase *other)
{
    CHBTrace trace(&descriptorInfo);
    int result = 1;
    if (other->type() != type()) {
        result = 0;
        trace.info(typeDiffersText, type(), other->type());
    } else if (quantity() != other->quantity()) {
        result = 0;
        trace.info(quantityDiffersText, quantity(), other->quantity());
    }
    return result;
}
