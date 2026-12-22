/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN28CASWDLProgressComponentEventC1EiPK7CHBListI9CHBStringEiRKS1_S6_ii=0x0863a360 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEaSERKS1_=0x080b1208 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV28CASWDLProgressComponentEvent=0x095af270 _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CASWDLProgressComponentEvent.h"


CASWDLProgressComponentEvent::CASWDLProgressComponentEvent(int kind, const CHBList<CHBString> *arguments, int state,
                                                           const CHBString &device, const CHBString &module, int instance,
                                                           int progress)
    : m_kind(kind), m_state(state), m_device(device), m_module(module), m_instance(instance), m_progress(progress)
{
    if (arguments)
        m_arguments = *arguments;
}
