/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBTrace.h"
#include "CPMMEPlayerFolderCtrl.h"

int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");
void stripExtension(CHBString &name) __asm__("FUN_0879cec8");

extern const CHBTraceInfo traceDetailInfo __asm__("d_09cfa12c");
extern const char sEmpty[] __asm__("s_0960fe54");
extern const char sNumber[] __asm__("s_0960ffac");
extern const char sNoDetailInfo[] __asm__("s_0960ffb4");
extern const char sReturnDetailInfo[] __asm__("s_0960ffd4");
extern const char sWrongEntryID[] __asm__("s_09610008");
extern const char sNotDetailInfo[] __asm__("s_09610040");

void CPMMEPlayerFolderCtrl::vcDetailInfo(CMediaResultSet *result)
{
    CHBTrace trace(&traceDetailInfo);
    if (m_detailInfoQuery == result && m_detailInfoQuery != 0) {
        m_detailInfo.entryId = 0;
        m_detailInfo.name = sEmpty;
        m_detailInfo.type = 0;
        m_detailInfo.displayName = sEmpty;
        m_detailInfo.m_20 = 0;
        m_detailInfo.m_28 = 0;
        m_detailInfo.m_36 = sEmpty;
        m_detailInfo.m_40 = sEmpty;
        m_detailInfo.m_44 = sEmpty;
        m_detailInfo.m_48 = sEmpty;
        m_detailInfo.m_52 = sEmpty;
        m_detailInfo.m_56 = sEmpty;
        m_detailInfo.m_60 = sEmpty;
        m_detailInfo.m_64 = 0;
        m_detailInfo.m_72 = 0;
        m_detailInfo.m_80 = 0;
        m_detailInfo.m_88 = 0;
        if (m_detailInfoQuery->rowCount() != 0) {
            CMediaRow row;
            CHBVariant64 value;
            m_detailInfoQuery->row(0, row);
            value = row.get(0);
            m_detailInfo.entryId = value.toUInt64();
            value = row.get(1);
            m_detailInfo.name = value.toString();
            stripExtension(m_detailInfo.name);
            value = row.get(2);
            m_detailInfo.displayName = value.toString();
            value = row.get(3);
            m_detailInfo.m_20 = value.toUInt64();
            value = row.get(4);
            m_detailInfo.m_36 = value.toString();
            value = row.get(5);
            m_detailInfo.m_40 = value.toString();
            value = row.get(6);
            m_detailInfo.m_44 = value.toString();
            value = row.get(7);
            m_detailInfo.m_48 = value.toString();
            value = row.get(8);
            m_detailInfo.m_56.format(sNumber, value.toUInt64());
            value = row.get(9);
            m_detailInfo.m_64 = value.toUInt64();
            value = row.get(10);
            m_detailInfo.m_72 = value.toUInt64();
            value = row.get(11);
            m_detailInfo.m_88 = value.toUInt64();
            value = row.get(12);
            m_detailInfo.m_80 = value.toUInt64();
            value = row.get(13);
            m_detailInfo.m_60 = value.toString();
            value = row.get(14);
            long long fid = value.toUInt64();
            m_detailInfo.type = ftypeFromId(fid);
        } else {
            trace.warning(sNoDetailInfo);
        }
        if (m_detailInfo.entryId == m_detailEntryID) {
            trace.info(sReturnDetailInfo, m_detailInfo.entryId);
            m_responses->updateDetailInfo(m_detailInfo);
        } else {
            trace.warning(sWrongEntryID);
        }
    } else {
        trace.error(sNotDetailInfo);
    }
}
