/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CDisplayContextC1ERKi=0x085edb3c _ZN15CDisplayContextD1Ev=0x085edafc */
#include "CDisplayManagementDevCtrl.h"

extern const CHBTraceInfo traceDeclareContexts __asm__("d_09ce2490");
extern const char sAddedDisplayable[] __asm__("s_09596edc");
extern const char sInvalidDisplayable[] __asm__("s_09596f00");
extern const char sDuplicateContext[] __asm__("s_09596f28");
extern const char sDeclaredContext[] __asm__("s_09596f48");
extern const char sOverview[] __asm__("s_09596f7c");
extern const char sSeparator[] __asm__("s_09596fa0");
extern const char sPosition[] __asm__("s_09596fe8");
extern const char sTotal[] __asm__("s_09597024");

void CDisplayManagementDevCtrl::requestDeclareContexts(const CContextDefinitionList &definitions)
{
    CHBTrace trace(&traceDeclareContexts);
    for (int i = 0; i < definitions.count(); i++) {
        CDisplayContext context(definitions.at(i).m_id);
        const CDisplayableIDList &ids = definitions.at(i).m_displayables;
        for (int j = 0; j < ids.count(); j++) {
            CDisplayable &displayable = getDisplayable(ids.at(j));
            if (displayable.getID() != DISPLAYABLE_INVALID) {
                context.add(displayable);
                if (trace.isEnabled(64))
                    trace.debug(sAddedDisplayable, displayableName(displayable.getID()), context.getID());
            } else {
                trace.error(sInvalidDisplayable, ids.at(j), context.getID());
                requestFailed(REQUEST_DECLARE_CONTEXTS);
                return;
            }
        }
        if (m_contexts.insert(context.getID(), context) != 1) {
            trace.error(sDuplicateContext, context.getID());
            requestFailed(REQUEST_DECLARE_CONTEXTS);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sDeclaredContext, context.getID(), &getDisplayContext(context.getID()));
    }
    if (trace.isEnabled(8)) {
        trace.info(sOverview);
        trace.info(sSeparator);
        for (int i = 0; i < m_contexts.count(); i++) {
            CDisplayContextEntry &entry = m_contexts.entryAt(i);
            if (trace.isEnabled(64)) {
                int id = entry.m_context.getID();
                trace.debug(sPosition, i, &m_contexts.at(i), id, entry.m_key);
            }
        }
        trace.info(sSeparator);
    }
    if (trace.isEnabled(64))
        trace.debug(sTotal, m_contexts.count());
}
