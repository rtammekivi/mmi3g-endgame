/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SContextC1Ev=0x088cf6d8 _ZN16CDisplayableListD1Ev=0x085e71e4 _ZN19CServiceContextListC1Ev=0x085e7224 _ZN19CServiceContextListD1Ev=0x085e7244 */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceDeclareContexts __asm__("d_09d017a0");
extern const char textDeclaring[] __asm__("s_096a31d8");
extern const char textContains[] __asm__("s_096a31f8");
extern const char textDeclare[] __asm__("s_096a322c");

void CDisplayManagementPresCtrl::requestDeclareContexts(const CContextList &contexts)
{
    CHBTrace trace(&traceDeclareContexts);
    CServiceContextList serviceContexts;
    for (int i = 0; i < contexts.m_count; i++) {
        SContext context;
        context.m_id = contexts.at(i).m_id;
        trace.info(textDeclaring, i, contexts.at(i).m_id);
        for (int j = 0; j < contexts.at(i).m_displayables.m_count; j++) {
            int displayable = contexts.at(i).m_displayables.at(j);
            int mapped = mapDisplayable(displayable);
            const int &original = contexts.at(i).m_displayables.at(j);
            trace.info(textContains, mapped, original, j);
            context.m_displayables.append(mapped);
        }
        serviceContexts.append(context);
        if (trace.isEnabled(64))
            trace.debug(textDeclare, context.m_id, context.m_displayables.m_count);
    }
    CDisplayManagementDevCtrlClient::requestDeclareContexts(serviceContexts);
}
