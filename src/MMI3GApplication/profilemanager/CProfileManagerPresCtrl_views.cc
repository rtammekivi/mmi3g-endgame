/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN12CProfileInfoC1Ev=0x08894b38 _ZN12CProfileInfoD1Ev=0x08894b5c _ZN13CProfileIdentC1Ev=0x088394e4 _ZN13CProfileIdentD1Ev=0x088394fc _ZN16CProfileSizeListC1Ev=0x08892998 _ZN16CProfileSizeListD1Ev=0x08894b10 _ZN17CProfileIdentListC1Ev=0x08839a08 _ZN17CProfileIdentListD1Ev=0x08839524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceViewEntryMeterChanged __asm__("d_09cffc7c");
extern const CHBTraceInfo traceAccessRightsViewChanged __asm__("d_09cffd60");
extern const CHBTraceInfo traceProfileInfoViewChanged __asm__("d_09cffd78");
extern const CHBTraceInfo traceProfileSizeViewChanged __asm__("d_09cffd6c");
extern const CHBTraceInfo traceProfileIdentViewChanged __asm__("d_09cffcb8");
extern const CHBTraceInfo traceValuesChanged __asm__("d_09cffc04");
extern const char s_0968b174[];
extern const char s_0968a57c[];
extern const char s_0968b4e0[];
extern const char s_0968b4f0[];
extern const char s_0968b508[];
extern const char s_0968b2ec[];
extern const char s_0968b520[];
extern const char s_0968b52c[];
extern const char s_0968b534[];
extern const char s_0968b544[];
extern const char s_0968b54c[];
extern const char s_0968b5f8[];

extern const char s_0968a49c[];

void CProfileManagerPresCtrl::entryMeterViewChanged()
{
    CHBTrace trace(&traceViewEntryMeterChanged);
    unsigned localEntries = 0;
    unsigned phoneEntries = 0;
    unsigned totalPhoneEntries = 0;
    CHBSqlRow row;
    CHBSqlColumn column;
    unsigned size = m_entryMeterView->status();
    const CHBSqlColumns *columns = m_entryMeterView->columns();
    if (columns != 0) {
        unsigned count = columns->count();
        int valid = size == 1 && count == 3;
        if (valid) {
            m_entryMeterView->fetchRow(0, &row);
            localEntries = row.value(0).toUInt();
            phoneEntries = row.value(1).toUInt();
            totalPhoneEntries = row.value(2).toUInt();
        } else {
            trace.error(s_0968b174, size, count);
        }
    } else {
        trace.error(s_0968a57c);
    }
    m_entryMeterView->release();
    m_entryMeterView = 0;
    finalizeEntryMeterResult(localEntries, phoneEntries, totalPhoneEntries);
}

void CProfileManagerPresCtrl::accessRightsViewChanged()
{
    CHBTrace trace(&traceAccessRightsViewChanged);
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    CProfileInfo &info = m_profileInfos[m_pinIndex];
    size = m_pinView->status();
    columns = m_pinView->columns();
    int valid = columns != 0 && size != 0;
    if (valid) {
        count = columns->count();
        for (unsigned i = 0; i < size; i++) {
            if (CHBSqlRowIndex(0) != m_pinView->fetchRow(i, &row)) {
                trace.info(s_0968b4e0);
                return;
            }
            for (unsigned j = 0; j < count; j++) {
                if (CHBSqlRowIndex(0) != columns->column(j, &column)) {
                    trace.info(s_0968b4f0);
                    return;
                }
                if (column.name() == s_0968b508)
                    info.m_foreignProfiles.append(toProfileNumber(row.value(j).toUInt()));
            }
        }
    }
    m_pinView->release();
    m_pinView = 0;
    getAccessRightsInfo();
}

void CProfileManagerPresCtrl::profileInfoViewChanged()
{
    CHBTrace trace(&traceProfileInfoViewChanged);
    CProfileInfo info;
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    m_profileInfos.clear();
    size = m_profilesView->status();
    columns = m_profilesView->columns();
    int valid = columns != 0 && size > 1;
    if (valid) {
        count = columns->count();
        for (unsigned i = 1; i < size; i++) {
            if (CHBSqlRowIndex(0) != m_profilesView->fetchRow(i, &row)) {
                trace.info(s_0968b4e0);
                return;
            }
            info.m_number = 0;
            info.m_name = s_0968a49c;
            info.m_pin = s_0968a49c;
            info.m_foreignProfiles.resize(0);
            for (unsigned j = 0; j < count; j++) {
                if (CHBSqlRowIndex(0) != columns->column(j, &column)) {
                    trace.info(s_0968b4f0);
                    return;
                }
                if (column.name() == s_0968b2ec)
                    info.m_number = toProfileNumber(row.value(j).toUInt());
                else if (column.name() == s_0968b520)
                    info.m_name = row.value(j).toPlainString();
                else if (column.name() == s_0968b52c)
                    info.m_pin = row.value(j).toPlainString();
            }
            m_profileInfos.append(info);
        }
    }
    m_profilesView->release();
    m_profilesView = 0;
    m_pinIndex = m_profileInfos.count();
    getAccessRightsInfo();
}

void CProfileManagerPresCtrl::profileSizeViewChanged()
{
    CHBTrace trace(&traceProfileSizeViewChanged);
    CHBSqlRow row;
    CHBSqlColumn column;
    CProfileSizeList sizes;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    size = m_profileSizeView->status();
    columns = m_profileSizeView->columns();
    int valid = columns != 0 && size > 1;
    if (valid) {
        count = columns->count();
        for (unsigned i = 1; i < size; i++) {
            if (CHBSqlRowIndex(0) != m_profileSizeView->fetchRow(i, &row)) {
                trace.info(s_0968b4e0);
                continue;
            }
            CProfileSize entry;
            for (unsigned j = 0; j < count; j++) {
                if (CHBSqlRowIndex(0) != columns->column(j, &column)) {
                    trace.info(s_0968b4f0);
                    continue;
                }
                if (column.name() == s_0968b2ec)
                    entry.m_number = toProfileNumber(row.value(j).toUInt());
                if (column.name() == s_0968b534)
                    entry.m_count = row.value(j).toUInt();
            }
            sizes.append(entry);
        }
    }
    m_profileSizeView->release();
    m_profileSizeView = 0;
    finalizeProfileSizeResult(0, sizes);
}

void CProfileManagerPresCtrl::profileIdentViewChanged()
{
    CHBTrace trace(&traceProfileIdentViewChanged);
    CProfileIdent ident;
    CProfileIdentList idents;
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    bool ok = true;
    m_idents.clear();
    size = m_profileIdentView->status();
    columns = m_profileIdentView->columns();
    int valid = columns != 0 && size != 0;
    if (valid) {
        count = columns->count();
        for (unsigned i = 0; ok && i < size; i++) {
            if (CHBSqlRowIndex(0) != m_profileIdentView->fetchRow(i, &row)) {
                trace.info(s_0968b4e0);
                ok = false;
                break;
            }
            ident.clear();
            for (unsigned j = 0; j < count; j++) {
                if (CHBSqlRowIndex(0) != columns->column(j, &column)) {
                    trace.info(s_0968b4f0);
                    ok = false;
                    break;
                }
                if (column.name() == s_0968b2ec)
                    ident.m_number = toProfileNumber(row.value(j).toUInt());
                else if (column.name() == s_0968b544)
                    ident.m_address = row.value(j).toPlainString();
                else if (column.name() == s_0968b54c)
                    ident.m_imsi = row.value(j).toPlainString();
            }
            m_idents.append(ident);
        }
    }
    m_profileIdentView->release();
    m_profileIdentView = 0;
    finalizeProfileIdentResult(ok ? 0 : 2, m_idents);
}

void CProfileManagerPresCtrl::valuesChanged(CHBDmsSqlView *view)
{
    CHBTrace trace(&traceValuesChanged);
    if (view->state() == 2) {
        if (view == m_deviceView)
            deviceConnectedViewChanged();
        else if (view == m_meStorageView)
            meStorageViewChanged();
        else if (view == m_simStorageView)
            simStorageViewChanged();
        else if (view == m_profilesView)
            profileInfoViewChanged();
        else if (view == m_pinView)
            accessRightsViewChanged();
        else if (view == m_profileSizeView)
            profileSizeViewChanged();
        else if (view == m_profileIdentView)
            profileIdentViewChanged();
        else if (view == m_entryMeterView)
            entryMeterViewChanged();
        else if (view == m_topDestCountView)
            profileSpecificTopDestSizeViewChanged();
        else if (view == m_versionView)
            versionViewChanged();
        else if (view == m_hashcodeView)
            getDeviceHashcodeViewChanged();
        else if (view == m_phoneEntryCountView)
            otherProfilePhoneEntryCountViewChanged();
        else if (view == m_devicePidsView)
            devicePidsViewChanged();
    } else if (view->state() == 0) {
        if (view == m_entryCountView)
            profileSpecificSizeViewChanged();
    } else if (view->state() == 3) {
        if (view == m_entryMeterView)
            trace.error(s_0968b5f8);
    }
}
