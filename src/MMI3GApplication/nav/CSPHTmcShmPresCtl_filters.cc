/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CTmcIdListC1Ev=0x08073e7c _ZN10CTmcIdListD1Ev=0x0804d504 _ZN11CTmcCommandC1Eiiii=0x080f3fec _ZN16CTmcRequestFlagsC1Ev=0x080d4244 _ZN10CTmcFilterC1Ev=0x080d4d00 _ZN14CTmcFilterListC1Ev=0x080d4d3c _ZN14CTmcFilterListC1Ei=0x085ad640 _ZN14CTmcFilterListD1Ev=0x080d5120 memcpy=0x08049910 */
#include "CSPHTmcShmPresCtl.h"

extern const CHBTraceInfo traceTmcControl __asm__("d_09ce15dc");
extern const CHBTraceInfo traceTmcEtc __asm__("d_09ce1600");
extern const CHBTraceInfo traceTmcReadInt __asm__("d_09ce15e8");
extern const CHBTraceInfo traceTmcInit __asm__("d_09ce160c");
extern const CHBTraceInfo traceTmcStatus __asm__("d_09ce163c");
extern const char sEmpty[] __asm__("s_0957b07c");
extern const char sDeactivated[] __asm__("s_0957b094");
extern const char sTmclr[] __asm__("s_0957b108");
extern const char sRequestEtc[] __asm__("s_0957b110");
extern const char sTmcWndOne[] __asm__("s_0957b4d0");
extern const char sTmcWndTwo[] __asm__("s_0957b4dc");
extern const char sTmcWndThree[] __asm__("s_0957b4e8");
extern const char sTmcWndOnRoute[] __asm__("s_0957b4f4");
extern const char sTmcWndXUrgent[] __asm__("s_0957b504");
extern const char sWriteDeactivated[] __asm__("s_0957b624");
extern const char sResponseReadInt[] __asm__("s_0957b630");
extern const char sRepeatRequest[] __asm__("s_0957b684");
extern const char sTmcStatusInit[] __asm__("s_0957b6d0");
extern const char sNarFilters[] __asm__("s_0957b6f0");
extern const char sEceFilters[] __asm__("s_0957b70c");
extern const char sRegisterClientListener[] __asm__("s_0957b728");

const char *const &processName() __asm__("FUN_0804d424");

void requestWriteInt(CSPHPersistenceClientBase *client, int nameSpace, long long key, int value) __asm__("FUN_08588fe0");

void registerClientListener(CSGTmcCmdCtrlClientBase *client, const CHBString &name, int id) __asm__("FUN_080d42ec");

inline CTmcWndProxyListener *windowListener(CSPHTmcShmPresCtl *controller)
{
    return controller;
}

void CSPHTmcShmPresCtl::requestSetDeactivated(const int &deactivated, const int &persist)
{
    m_deactivated = deactivated;
    CHBTrace trace(&traceTmcControl);
    if (persist) {
        requestWriteInt(this, 4, 0xa000, m_deactivated);
        trace.info(sWriteDeactivated);
    }
    if (m_deactivated) {
        CTmcRequestFlags flags;
        requestTmcData(flags);
        if (m_variant != VARIANT_NAR) {
            CTmcFilterList filters(0);
            requestFilters(filters);
        }
        requestETC(this, sTmclr);
    } else {
        CTmcRequestFlags flags;
        if (m_variant != VARIANT_NAR)
            flags.m_flags |= 2;
        flags.m_flags |= 64;
        if (m_variant != VARIANT_NAR)
            flags.m_flags |= 4;
        requestTmcData(flags);
        if (m_variant != VARIANT_NAR) {
            CTmcFilterList filters;
            CTmcFilter filter;
            CTmcFilterTime from;
            CTmcFilterTime to;
            filter.m_type = 4;
            filter.m_mode = 2;
            filter.m_mask = 32;
            from.m_hour = 15;
            from.m_minute = 29;
            from.m_second = 58;
            filter.m_from = from;
            to.m_hour = 15;
            to.m_minute = 32;
            to.m_second = 58;
            filter.m_to = to;
            filter.m_name = sEmpty;
            filters.append(filter);
            filter.m_type = 2;
            filter.m_mode = 2;
            filter.m_mask = 64;
            from.m_hour = 13;
            from.m_minute = 1;
            from.m_second = -1;
            filter.m_from = from;
            to.m_hour = 13;
            to.m_minute = 1;
            to.m_second = -1;
            filter.m_to = to;
            filter.m_name = sEmpty;
            filters.append(filter);
            filter.m_type = 2;
            filter.m_mode = 2;
            filter.m_mask = 32;
            from.m_hour = -1;
            from.m_minute = -1;
            from.m_second = -1;
            filter.m_from = from;
            to.m_hour = -1;
            to.m_minute = -1;
            to.m_second = -1;
            filter.m_to = to;
            filter.m_name = sEmpty;
            filters.append(filter);
            requestFilters(filters);
        }
    }
    updateAvailable(1);
    if (!m_deactivated) {
        if (m_variant != VARIANT_NAR) {
            switch (m_siriusState) {
            case -1:
                updateStatus(0);
                break;
            case 0:
                updateStatus(2);
                break;
            case 1:
                updateStatus(2);
                break;
            }
        } else if (m_siriusAvailable) {
            switch (m_siriusState) {
            case 1:
                updateStatus(4);
                break;
            case 2:
                updateStatus(3);
                break;
            default:
                updateStatus(4);
                break;
            }
        } else {
            updateStatus(5);
            requestETC(this, sTmclr);
            CHBTrace etcTrace(&traceTmcEtc);
            etcTrace.info(sRequestEtc);
        }
    } else {
        trace.info(sDeactivated);
        updateStatus(6);
    }
}

void CSPHTmcShmPresCtl::responseReadInt(int nameSpace, long long key, int value, const int &error)
{
    CHBTrace trace(&traceTmcReadInt);
    trace.info(sResponseReadInt, nameSpace, (int)key, value, error);
    if (nameSpace == 4) {
        if (key == 0xa000) {
            trace.info(sResponseReadInt, nameSpace, (int)key, value, error);
            if (error == 9) {
                if (trace.isEnabled(64))
                    trace.debug(sRepeatRequest);
                requestReadInt(nameSpace, key);
            } else if (error == 0) {
                m_deactivated = value != 0;
                if (m_deactivated) {
                    CTmcRequestFlags flags;
                    requestTmcData(flags);
                    if (m_variant != VARIANT_NAR) {
                        CTmcFilterList filters(0);
                        requestFilters(filters);
                    }
                    requestETC(this, sTmclr);
                } else {
                    CTmcRequestFlags flags;
                    if (m_variant != VARIANT_NAR)
                        flags.m_flags |= 2;
                    flags.m_flags |= 64;
                    if (m_variant != VARIANT_NAR)
                        flags.m_flags |= 4;
                    requestTmcData(flags);
                    if (m_variant != VARIANT_NAR) {
                        CTmcFilterList filters;
                        CTmcFilter filter;
                        CTmcFilterTime from;
                        CTmcFilterTime to;
                        filter.m_type = 4;
                        filter.m_mode = 2;
                        filter.m_mask = 32;
                        from.m_hour = 15;
                        from.m_minute = 29;
                        from.m_second = 58;
                        filter.m_from = from;
                        to.m_hour = 15;
                        to.m_minute = 32;
                        to.m_second = 58;
                        filter.m_to = to;
                        filter.m_name = sEmpty;
                        filters.append(filter);
                        filter.m_type = 2;
                        filter.m_mode = 2;
                        filter.m_mask = 64;
                        from.m_hour = 13;
                        from.m_minute = 1;
                        from.m_second = -1;
                        filter.m_from = from;
                        to.m_hour = 13;
                        to.m_minute = 1;
                        to.m_second = -1;
                        filter.m_to = to;
                        filter.m_name = sEmpty;
                        filters.append(filter);
                        filter.m_type = 2;
                        filter.m_mode = 2;
                        filter.m_mask = 32;
                        from.m_hour = -1;
                        from.m_minute = -1;
                        from.m_second = -1;
                        filter.m_from = from;
                        to.m_hour = -1;
                        to.m_minute = -1;
                        to.m_second = -1;
                        filter.m_to = to;
                        filter.m_name = sEmpty;
                        filters.append(filter);
                        requestFilters(filters);
                    }
                }
                if (!m_deactivated) {
                    if (m_variant != VARIANT_NAR) {
                        switch (m_siriusState) {
                        case -1:
                            updateStatus(0);
                            break;
                        case 0:
                            updateStatus(2);
                            break;
                        case 1:
                            updateStatus(2);
                            break;
                        }
                    } else if (m_siriusAvailable) {
                        switch (m_siriusState) {
                        case 1:
                            updateStatus(4);
                            break;
                        case 2:
                            updateStatus(3);
                            break;
                        default:
                            updateStatus(4);
                            break;
                        }
                    } else {
                        updateStatus(5);
                        requestETC(this, sTmclr);
                        CHBTrace etcTrace(&traceTmcEtc);
                        etcTrace.info(sRequestEtc);
                    }
                } else {
                    trace.info(sDeactivated);
                    updateStatus(6);
                }
            }
        }
    }
}

void CSPHTmcShmPresCtl::initializeSharedMemory()
{
    CTmcRequestFlags flags;
    if (m_variant != VARIANT_NAR)
        flags.m_flags |= 2;
    flags.m_flags |= 64;
    if (m_variant != VARIANT_NAR)
        flags.m_flags |= 4;
    requestTmcData(flags);
    if (m_variant != VARIANT_NAR) {
        updateStatus(0);
        sendTmcCommand(new CTmcCommand(0, 200000, 1000, 1));
        CTmcFilterList filters;
        CTmcFilter filter;
        CTmcFilterTime from;
        CTmcFilterTime to;
        filter.m_type = 4;
        filter.m_mode = 2;
        filter.m_mask = 32;
        from.m_hour = 15;
        from.m_minute = 29;
        from.m_second = 58;
        filter.m_from = from;
        to.m_hour = 15;
        to.m_minute = 32;
        to.m_second = 58;
        filter.m_to = to;
        filter.m_name = sEmpty;
        filters.append(filter);
        filter.m_type = 2;
        filter.m_mode = 2;
        filter.m_mask = 64;
        from.m_hour = 13;
        from.m_minute = 1;
        from.m_second = -1;
        filter.m_from = from;
        to.m_hour = 13;
        to.m_minute = 1;
        to.m_second = -1;
        filter.m_to = to;
        filter.m_name = sEmpty;
        filters.append(filter);
        filter.m_type = 2;
        filter.m_mode = 2;
        filter.m_mask = 32;
        from.m_hour = -1;
        from.m_minute = -1;
        from.m_second = -1;
        filter.m_from = from;
        to.m_hour = -1;
        to.m_minute = -1;
        to.m_second = -1;
        filter.m_to = to;
        filter.m_name = sEmpty;
        filters.append(filter);
        requestFilters(filters);
    } else {
        sendTmcCommand(new CTmcCommand(0, 200000, 1000, 1));
        if (serviceState() == 2) {
            m_siriusAvailable = 1;
            updateStatus(4);
        } else {
            m_siriusAvailable = 0;
            updateStatus(5);
        }
        CHBTrace statusTrace(&traceTmcStatus);
        statusTrace.info(sTmcStatusInit, m_siriusState, m_siriusAvailable);
    }
    CHBTrace trace(&traceTmcInit);
    m_startTimer.stop();
    if (m_variant == VARIANT_NAR) {
        trace.info(sNarFilters);
        requestWindowFilter(sTmcWndOne, 5, 0);
        requestWindowFilter(sTmcWndTwo, 6, 0);
        requestWindowFilter(sTmcWndThree, 7, 0);
        requestWindowFilter(sTmcWndOnRoute, 8, 0);
    } else {
        trace.info(sEceFilters);
        requestWindowFilter(sTmcWndOne, 0, 0);
        requestWindowFilter(sTmcWndTwo, 1, 0);
        requestWindowFilter(sTmcWndThree, 2, 0);
        requestWindowFilter(sTmcWndOnRoute, 3, 0);
    }
    requestWindowFilter(sTmcWndXUrgent, 4, 0);
    if (m_variant == VARIANT_NAR) {
        trace.info(sRegisterClientListener, processName());
        {
            CHBString name(processName());
            registerClientListener(this, name, -2);
        }
        requestUpdates(1);
    }
    m_windowOne->requestNotification(0x80000001, windowListener(this));
    m_windowOne->requestNotification(0x80000002, windowListener(this));
    m_windowTwo->requestNotification(0x80000001, windowListener(this));
    m_windowThree->requestNotification(0x80000001, windowListener(this));
    m_windowOnRoute->requestNotification(0x80000001, windowListener(this));
    m_windowOnRoute->requestNotification(0x80000002, windowListener(this));
    m_windowXUrgent->requestNotification(0x80000001, windowListener(this));
    m_windowXUrgent->requestNotification(0x80000002, windowListener(this));
    m_windowOnRoute->requestSetWindow(windowListener(this), 10, 0, CTmcIdList(), 5);
    m_windowXUrgent->requestSetWindow(windowListener(this), 10, 0, CTmcIdList(), 6);
    requestReadInt(4, 0xa000);
}
