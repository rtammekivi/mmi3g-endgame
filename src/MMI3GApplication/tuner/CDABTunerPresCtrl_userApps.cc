/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CDABDataServiceC1Ev=0x090762d0 _ZN15CDABDataServiceD1Ev=0x088af8b8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CDABListI15CDABDataServiceE6appendERKS0_=0x088b7550 _ZN8CDABListI15CDABDataServiceE5clearEv=0x088b73a8 _ZN8CDABListI15CDABDataServiceEixEi=0x088b3010 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceUserAppList __asm__("d_09d00718");
extern const char msgUserAppList[] __asm__("s_096959c0");
extern const char textNo[] __asm__("s_09694c88");
extern const char textYes[] __asm__("s_09694c8c");
extern const char msgFilterMask[] __asm__("s_09695a0c");
extern const char msgIPConnection[] __asm__("s_09695a50");
extern const char textNot[] __asm__("s_09695a48");
extern const char msgUserApp[] __asm__("s_09695a70");
extern const char msgUnknownDataMode[] __asm__("s_09695ab8");
extern const char msgAddUserApp[] __asm__("s_09695af4");
extern const char msgSkipUserApp[] __asm__("s_09695b30");
extern const char testServiceLabel[] __asm__("s_09695b64");
extern const char testComponentLabel[] __asm__("s_09695b74");
extern const char testUrl[] __asm__("s_09695b84");
extern const char msgUpdateUrl[] __asm__("s_09695ba8");
extern const char msgUserAppListRange[] __asm__("s_09695bc8");

extern const CHBString emptyString __asm__("d_09a6b4c0");
extern unsigned char testServiceCounter __asm__("d_09a50280");

enum {
    DATAMODE_IP = 1,
    DATAMODE_BROADCAST = 2
};

static inline int both(int a, int b)
{
    return a & b;
}

static inline int either(int a, int b)
{
    return a | b;
}

void CDABTunerPresCtrl::processStatusUserAppListRU(int pos, int tag, int timeout)
{
    CHBTrace trace(&traceUserAppList);
    if (pos >= -1 && pos <= 254) {
        CDABUserAppTable &table = m_device->getUserAppList();
        int validTag = table.isValidTag(pos);
        trace.info(msgUserAppList, pos, validTag, !timeout ? textNo : textYes, table.getCount());
        int complete = pos == -1;
        if (either(complete, validTag == 0xffff) || (timeout == 1 && m_userAppListReceived == 1)) {
            if (complete > 0) {
                for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                    if (!table.getEnsembleId(i))
                        m_userAppFlags.clear(i);
                    else
                        m_userAppFlags.set(i);
                }
            }
            m_dataServiceListReceived = 1;
            m_userAppListReceived = 1;
            m_userAppListTimer.stop();
            CDABDataService service;
            CHBString text;
            CSPHDABTunerStub::getDataServiceList().clear();
            trace.info(msgFilterMask, m_settings, m_ensembleId, m_ecc, m_sid);
            trace.info(msgIPConnection, !m_ipAvailable ? textNot : emptyText);
            int showType1 = m_settings & 1;
            int showType3 = (m_settings & 4) > 0;
            int showCurrentService = (m_settings & 0x100) > 0;
            int showBroadcast = (m_settings & 0x200) > 0;
            int showIP = (m_settings & 0x400) > 0;
            int showOtherEnsembles = (m_settings & 0x800) > 0;
            int showUrls = (m_settings & 0x1000) > 0;
            for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                if (m_userAppFlags.test(i) == 1) {
                    int type = convertUserAppType(table.getType(i));
                    unsigned short ensembleId = table.getEnsembleId(i);
                    unsigned char ecc = table.getEcc(i);
                    unsigned sid = table.getSid(i);
                    const CHBString &url = table.getUrl(i);
                    int mode = table.getDataMode(i);
                    if (trace.isEnabled(64))
                        trace.debug(msgUserApp, type, mode, ensembleId, ecc, sid, url.c_str());
                    if (mode != DATAMODE_IP && mode != DATAMODE_BROADCAST)
                        trace.warning(msgUnknownDataMode, mode);
                    if ((both(type == 1, showType1) || type == 2 || both(type == 3, showType3)) &&
                        ((mode == DATAMODE_BROADCAST && sid == m_sid && m_ensembleId == ensembleId &&
                          both(m_ecc == ecc, showCurrentService == 1)) ||
                         both(mode == DATAMODE_BROADCAST, showBroadcast == 1) || both(mode == DATAMODE_IP, showIP == 1)) &&
                        ((m_ensembleId == ensembleId && m_ecc == ecc) || showOtherEnsembles == 1 ||
                         (url.length() && showUrls == 1))) {
                        trace.info(msgAddUserApp, ensembleId, sid);
                        service.set(ensembleId, ecc, sid, table.getScidi(i), type, 0, 0, emptyString, emptyString,
                                    !m_ipAvailable ? emptyString : url, table.getState(i));
                        if (table.hasLabel(i) == 1)
                            service.setLabel(table.getLabel(i), table.getLabelMask(i));
                        if (table.hasComponentLabel(i) == 1)
                            service.setComponentLabel(table.getComponentLabel(i), table.getComponentLabelMask(i));
                        else if (table.hasLabel(i) == 1)
                            service.setComponentLabel(table.getLabel(i), table.getLabelMask(i));
                        CSPHDABTunerStub::getDataServiceList().append(service);
                    } else {
                        trace.info(msgSkipUserApp, ensembleId, sid);
                    }
                }
            }
            if ((m_settings & 0x80) > 0 && CSPHDABTunerStub::getDataServiceList().count() <= 254) {
                service.set(0xffff, 0xff, 0xffffffff, 0, 2, 0xff00, 0xff00, CHBString(testServiceLabel),
                            CHBString(testComponentLabel), CHBString(testUrl), testServiceCounter);
                if (++testServiceCounter == 255)
                    testServiceCounter = 0;
                CSPHDABTunerStub::getDataServiceList().append(service);
            }
            sortDataServiceList();
            printDataServiceList();
            CSPHDABTunerStub::notify(0xc0000007);
        } else if (both(tag == 13, pos >= 0) && m_userAppFlags.test(pos) == 1) {
            CSPHDABTunerStub *stub = this;
            CDABList<CDABDataService> &list = stub->getDataServiceList();
            const CHBString &url = table.getUrl(pos);
            for (int i = 0; i < list.count(); i++) {
                CDABDataService &service = list[i];
                if (url == service.m_url) {
                    service.setState(table.getState(pos));
                    if (trace.isEnabled(64))
                        trace.debug(msgUpdateUrl, service.m_url.c_str(), service.m_state);
                    stub->notify(0xc0000007);
                    break;
                }
            }
        } else if (!timeout) {
            m_userAppListTimer.start(5000, 1);
            if (!table.getEnsembleId(pos))
                m_userAppFlags.clear(pos);
            else
                m_userAppFlags.set(pos);
        }
    } else {
        trace.warning(msgUserAppListRange, pos);
    }
}
