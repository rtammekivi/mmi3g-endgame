/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceGetValueByName __asm__("d_09cffb80");
extern const CHBTraceInfo traceGetDeviceHashcodeViewChanged __asm__("d_09cffb8c");
extern const char s_0968b554[];
extern const char s_0968b574[];
extern const char s_0968b5a4[];
extern const char s_0968b5bc[];
extern const char s_0968b5cc[];
extern const char s_0968ae3c[];

extern const CProfileManagerPresCtrl::Callback downloadFinished5Callback __asm__("d_0968b4d8");
extern const CProfileManagerPresCtrl::HashcodeCallback meHashcodeReceivedCallback __asm__("d_0968b5f0");

void CProfileManagerPresCtrl::compareHashcodes()
{
    if (downloadState() == 1) {
        m_devicePids.resize(0);
        m_devicePids.append(m_meDevicePid);
        m_devicePids.append(m_simDevicePid);
        m_afterDevicePidsDeleted = downloadFinished5Callback;
        deleteNextDownloadDevicePid();
    } else {
        downloadFinished5();
    }
}

void CProfileManagerPresCtrl::requestOtherProfilePhoneEntryCount()
{
    CHBVariantListBuilder builder(2, 1);
    CHBVariant value;
    value = m_oldMeStorageId;
    builder.add(value);
    value = m_oldSimStorageId;
    builder.add(value);
    CHBVariant arguments(builder.list());
    m_phoneEntryCountView = m_dms->createView(this, s_0968b554, 0, -1, 0, 0, &arguments, -1);
}

void CProfileManagerPresCtrl::simHashcodeReceived(const CHBString &hashcode)
{
    m_simHashcode = hashcode;
    if (m_oldMeHashcode == m_meHashcode && m_oldSimHashcode == m_simHashcode) {
        m_newDataLoaded = 0;
        compareHashcodes();
    } else {
        m_newDataLoaded = 1;
        requestOtherProfilePhoneEntryCount();
    }
}

void CProfileManagerPresCtrl::responseDevProp_GetValueByName(const int &result, const CHBString &value)
{
    CHBTrace trace(&traceGetValueByName);
    if (result != 0) {
        trace.error(s_0968b574, result);
        requestOtherProfilePhoneEntryCount();
    } else if (m_afterHashcode) {
        if (trace.isEnabled(64))
            trace.debug(s_0968b5a4, value.c_str());
        typedef void (*Function)(void *, const CHBString &);
        Function function = (memberCall(m_afterHashcode).m_function & 1)
            ? *(Function *)(*(int *)((char *)this + memberCall(m_afterHashcode).m_offset) + memberCall(m_afterHashcode).m_function - 1)
            : (Function)memberCall(m_afterHashcode).m_function;
        function((char *)this + memberCall(m_afterHashcode).m_offset, value);
    } else {
        trace.error(s_0968b5bc);
        requestOtherProfilePhoneEntryCount();
    }
}

void CProfileManagerPresCtrl::getDeviceHashcodeViewChanged()
{
    CHBTrace trace(&traceGetDeviceHashcodeViewChanged);
    CHBSqlRow row;
    if (m_hashcodeView->status() == 1) {
        m_hashcodeView->fetchRow(0, &row);
        m_oldMeHashcode = row.value(0).toPlainString();
        m_oldSimHashcode = row.value(1).toPlainString();
        if (trace.isEnabled(64))
            trace.debug(s_0968b5cc, m_oldMeHashcode.c_str(), m_oldSimHashcode.c_str());
        m_afterHashcode = meHashcodeReceivedCallback;
        requestDeviceHashcode(m_meDevicePid);
    } else {
        trace.error(s_0968ae3c);
        requestOtherProfilePhoneEntryCount();
    }
}
