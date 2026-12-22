/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEBaseDBLCtrl.h"

extern const CHBTraceInfo traceRequestViewList __asm__("d_09cf950c");
extern const char sRequestList[] __asm__("s_096032fc");
extern const char sViewInvalid[] __asm__("s_09603344");
extern const char sSelectParam[] __asm__("s_0960335c");
extern const char sAddedHddMsid[] __asm__("s_0960337c");
extern const char sSelectParamRepeated[] __asm__("s_096033a0");
extern const char sUsingSelectCommand[] __asm__("s_096033d8");
extern const char sFacadeNull[] __asm__("s_0960340c");
extern const char sReusingSelectCommand[] __asm__("s_09603438");

void CPMMEBaseDBLCtrl::requestViewList(const uint64 &entryId, const int &contentType, const int &index,
                                       const int &count)
{
    CHBTrace trace(&traceRequestViewList);
    int viewMode = m_viewMode;
    if (viewMode == 0) {
        viewMode = 1;
    }
    trace.info(sRequestList, entryId, viewMode, contentType, index, count);
    SDmsClientView &view = m_views.at(viewMode);
    if (!view.isValid()) {
        trace.warning(sViewInvalid);
        return;
    }
    int rows;
    if (entryId == 0) {
        rows = count;
    } else {
        rows = count * 2;
    }
    CHBVariantListBuilder builder(view.m_8 != -1 ? view.parameterCount * 2 + 3 : view.parameterCount + 2, 1);
    builder.append(CHBVariant64(entryId));
    builder.append(CHBVariant64((unsigned)(rows / 2 - 1)));
    for (int i = 1; i <= view.parameterCount; i++) {
        if (trace.isEnabled(64)) {
            trace.debug(sSelectParam, i, view.parameters[view.parameters.size() - i]);
        }
        builder.append(CHBVariant64(view.parameters[view.parameters.size() - i]));
    }
    if (view.m_8 != -1) {
        if (trace.isEnabled(64)) {
            trace.debug(sAddedHddMsid, m_media.mediaId);
        }
        builder.append(CHBVariant64(m_media.mediaId));
        for (int i = 1; i <= view.parameterCount; i++) {
            if (trace.isEnabled(64)) {
                trace.debug(sSelectParamRepeated, i, view.parameters[view.parameters.size() - i]);
            }
            builder.append(CHBVariant64(view.parameters[view.parameters.size() - i]));
        }
    }
    CHBVariant64 arguments(builder.list());
    if (view.selectResult == 0) {
        if (m_dms != 0) {
            if (trace.isEnabled(64)) {
                trace.debug(sUsingSelectCommand, view.selectCommand.c_str(), index, rows);
            }
            view.selectResult = m_dms->selectQuery(this, view.selectCommand, index, rows, 0, 4, &arguments, -1);
        } else {
            trace.error(sFacadeNull);
        }
    } else {
        if (trace.isEnabled(64)) {
            trace.debug(sReusingSelectCommand, view.table.c_str(), view.selectCommand.c_str(), index, rows);
        }
        view.selectResult->requestRows(arguments, index, rows, -1);
    }
}
