/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec _ZN14CDmsStringListC1Ev=0x080642b0 _ZN17CDmsParameterListC1Ev=0x08787ffc _ZN14SDmsClientViewC1Ev=0x087d1e18 _ZN14SDmsClientViewC1Eyiiii9CHBStringS0_S0_S0_S0_S0_S0_S0_S0_S0_S0_i=0x087d1f44 */
#include "CPMMEBaseDBLCtrl.h"

extern const CHBTraceInfo traceFindClientView __asm__("d_09cfa4ec");
extern const char sGetDataIIReturning0xAsPos[] __asm__("s_09627cdc");
extern const char sGetDataNoClientFound[] __asm__("s_09627d0c");

SDmsClientView::SDmsClientView(uint64 id, int a, int root, int b, int parameters, CHBString c, CHBString d,
    CHBString e, CHBString count, CHBString select, CHBString skipFolder, CHBString f,
    CHBString folderPathSelect, CHBString tableName, CHBString g, CHBString parameterName, int h)
    : viewId(id), m_8(a), rootView(root), m_16(b), parameterCount(parameters), m_24(c), m_28(d), m_32(e), countCommand(count),
      selectCommand(select), skipFolderCommand(skipFolder), m_48(f), folderPathCommand(folderPathSelect), table(tableName),
      m_60(g), pathResult(0), countResult(0), selectResult(0), previousFolderResult(0), nextFolderResult(0), m_84(0), m_164(h)
{
    m_88.clear();
    this->parameters.clear();
    m_88.append(parameterName);
}

SDmsClientView &CDmsClientViews::find(CMediaResultSet *result)
{
    CHBTrace trace(&traceFindClientView);
    if (result != 0) {
        for (int i = 0; i < m_views.count; i++) {
            SDmsClientView *view = m_views.at(i);
            if (view != 0 && (result == view->pathResult || result == view->countResult || result == view->selectResult ||
                              result == view->previousFolderResult || result == view->nextFolderResult)) {
                if (trace.isEnabled(64))
                    trace.debug(sGetDataIIReturning0xAsPos, view, view->viewId, m_views.count, i);
                return *view;
            }
        }
    }
    trace.info(sGetDataNoClientFound);
    return m_invalid;
}
