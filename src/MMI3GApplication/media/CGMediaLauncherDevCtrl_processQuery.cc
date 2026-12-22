/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMediaLauncherDevCtrl.h"

extern const CHBTraceInfo traceQuery __asm__("d_09ce1d14");
extern const char sUsbDeviceInfo[] __asm__("s_09592644");
extern const char sNoUsbDeviceInfo[] __asm__("s_0959266c");
extern const char sLauncherError[] __asm__("s_09592684");
extern const char sUsbDeviceInfoExtended[] __asm__("s_095926a8");
extern const char sNoUsbDeviceInfoExtended[] __asm__("s_095926dc");
extern const char sSdDeviceInfo[] __asm__("s_095926fc");
extern const char sNoSdDeviceInfo[] __asm__("s_09592724");
extern const char sSdDeviceInfoExtended[] __asm__("s_0959273c");
extern const char sNoSdDeviceInfoExtended[] __asm__("s_0959276c");
extern const char sUnknownRequest[] __asm__("s_0959278c");

enum {
    REQUEST_USB_DEVICE_INFO = 0x80000000,
    REQUEST_USB_DEVICE_INFO_EXTENDED = 0x80000001,
    REQUEST_SD_DEVICE_INFO = 0x80000002,
    REQUEST_SD_DEVICE_INFO_EXTENDED = 0x80000003
};

void CGMediaLauncherDevCtrl::processQuery(const CMediaLauncherEvent &event)
{
    CHBTrace trace(&traceQuery);
    const CMediaLauncherQuery &query = event.m_query;
    switch (query.m_request) {
    case 0:
        trace.info(sUsbDeviceInfo);
        if (!m_usbDeviceInfo) {
            trace.error(sNoUsbDeviceInfo);
            requestFailed(REQUEST_USB_DEVICE_INFO, 0);
            return;
        }
        if (query.m_error) {
            trace.error(sLauncherError, query.m_error);
            requestFailed(REQUEST_USB_DEVICE_INFO, 1);
            return;
        }
        switch (event.m_query.m_type) {
        case 0:
            m_usbDeviceInfo->m_type = 0;
            break;
        case 1:
            m_usbDeviceInfo->m_type = 1;
            break;
        case 2:
            m_usbDeviceInfo->m_type = 2;
            break;
        case 3:
            m_usbDeviceInfo->m_type = 3;
            break;
        case 4:
            m_usbDeviceInfo->m_type = 4;
            break;
        case 5:
            m_usbDeviceInfo->m_type = 5;
            break;
        case 6:
            m_usbDeviceInfo->m_type = 6;
            break;
        default:
            m_usbDeviceInfo->m_type = 7;
            break;
        }
        m_usbDeviceInfo->m_4[0] = query.m_12;
        m_usbDeviceInfo->m_4[1] = query.m_16;
        m_usbDeviceInfo->m_4[2] = query.m_20;
        m_usbDeviceInfo->m_4[3] = query.m_24;
        m_usbDeviceInfo->m_20 = event.m_query.m_9;
        m_usbDeviceInfo->m_24 = query.m_28;
        switch (query.m_speed) {
        case 1:
            m_usbDeviceInfo->m_speed = 0;
            break;
        case 2:
            m_usbDeviceInfo->m_speed = 2;
            break;
        default:
            m_usbDeviceInfo->m_speed = 1;
            break;
        }
        m_usbDeviceInfo->m_32 = query.m_228;
        responseUsbDeviceInfo(*m_usbDeviceInfo);
        break;
    case 1:
        trace.info(sUsbDeviceInfoExtended);
        if (!m_usbDeviceInfoExtended) {
            trace.error(sNoUsbDeviceInfoExtended);
            requestFailed(REQUEST_USB_DEVICE_INFO_EXTENDED, 0);
            return;
        }
        if (query.m_error) {
            trace.error(sLauncherError, query.m_error);
            requestFailed(REQUEST_USB_DEVICE_INFO_EXTENDED, 1);
            return;
        }
        switch (event.m_query.m_type) {
        case 0:
            m_usbDeviceInfoExtended->m_type = 0;
            break;
        case 1:
            m_usbDeviceInfoExtended->m_type = 1;
            break;
        case 2:
            m_usbDeviceInfoExtended->m_type = 2;
            break;
        case 3:
            m_usbDeviceInfoExtended->m_type = 3;
            break;
        case 4:
            m_usbDeviceInfoExtended->m_type = 4;
            break;
        case 5:
            m_usbDeviceInfoExtended->m_type = 5;
            break;
        case 6:
            m_usbDeviceInfoExtended->m_type = 6;
            break;
        default:
            m_usbDeviceInfoExtended->m_type = 7;
            break;
        }
        m_usbDeviceInfoExtended->m_4[0] = query.m_12;
        m_usbDeviceInfoExtended->m_4[1] = query.m_16;
        m_usbDeviceInfoExtended->m_4[2] = query.m_20;
        m_usbDeviceInfoExtended->m_4[3] = query.m_24;
        m_usbDeviceInfoExtended->m_20 = event.m_query.m_9;
        m_usbDeviceInfoExtended->m_24 = query.m_28;
        switch (query.m_speed) {
        case 1:
            m_usbDeviceInfoExtended->m_speed = 0;
            break;
        case 2:
            m_usbDeviceInfoExtended->m_speed = 2;
            break;
        default:
            m_usbDeviceInfoExtended->m_speed = 1;
            break;
        }
        m_usbDeviceInfoExtended->m_32 = event.m_query.m_10;
        m_usbDeviceInfoExtended->m_33 = event.m_query.m_11;
        m_usbDeviceInfoExtended->m_34 = event.m_query.m_8;
        m_usbDeviceInfoExtended->m_36 = query.m_228;
        m_usbDeviceInfoExtended->m_40 = event.m_query.m_36;
        m_usbDeviceInfoExtended->m_44 = event.m_query.m_100;
        m_usbDeviceInfoExtended->m_48 = query.m_164;
        m_usbDeviceInfoExtended->m_52 = query.m_292;
        m_usbDeviceInfoExtended->m_56 = query.m_356;
        responseUsbDeviceInfoExtended(*m_usbDeviceInfoExtended);
        break;
    case 2:
        trace.info(sSdDeviceInfo);
        if (!m_sdDeviceInfo) {
            trace.error(sNoSdDeviceInfo);
            requestFailed(REQUEST_SD_DEVICE_INFO, 0);
            return;
        }
        if (query.m_error) {
            trace.error(sLauncherError, query.m_error);
            requestFailed(REQUEST_SD_DEVICE_INFO, 1);
            return;
        }
        switch (event.m_query.m_type) {
        case 441:
            m_sdDeviceInfo->m_type = 441;
            break;
        case 443:
            m_sdDeviceInfo->m_type = 442;
            break;
        case 448:
            m_sdDeviceInfo->m_type = 443;
            break;
        case 449:
            m_sdDeviceInfo->m_type = 444;
            break;
        case 450:
            m_sdDeviceInfo->m_type = 445;
            break;
        default:
            m_sdDeviceInfo->m_type = 446;
            break;
        }
        m_sdDeviceInfo->m_4 = query.m_12;
        m_sdDeviceInfo->m_8 = query.m_16;
        m_sdDeviceInfo->m_12 = event.m_query.m_9;
        m_sdDeviceInfo->m_16 = query.m_28;
        m_sdDeviceInfo->m_20 = query.m_228;
        responseSdDeviceInfo(*m_sdDeviceInfo);
        break;
    case 3:
        trace.info(sSdDeviceInfoExtended);
        if (!m_sdDeviceInfoExtended) {
            trace.error(sNoSdDeviceInfoExtended);
            requestFailed(REQUEST_SD_DEVICE_INFO_EXTENDED, 0);
            return;
        }
        if (query.m_error) {
            trace.error(sLauncherError, query.m_error);
            requestFailed(REQUEST_SD_DEVICE_INFO_EXTENDED, 1);
            return;
        }
        switch (event.m_query.m_type) {
        case 441:
            m_sdDeviceInfoExtended->m_type = 441;
            break;
        case 443:
            m_sdDeviceInfoExtended->m_type = 442;
            break;
        case 448:
            m_sdDeviceInfoExtended->m_type = 443;
            break;
        case 449:
            m_sdDeviceInfoExtended->m_type = 444;
            break;
        case 450:
            m_sdDeviceInfoExtended->m_type = 445;
            break;
        default:
            m_sdDeviceInfoExtended->m_type = 446;
            break;
        }
        m_sdDeviceInfoExtended->m_4 = query.m_12;
        m_sdDeviceInfoExtended->m_8 = query.m_16;
        m_sdDeviceInfoExtended->m_12 = event.m_query.m_9;
        m_sdDeviceInfoExtended->m_16 = query.m_28;
        m_sdDeviceInfoExtended->m_20 = query.m_228;
        m_sdDeviceInfoExtended->m_24 = event.m_query.m_36;
        m_sdDeviceInfoExtended->m_28 = event.m_query.m_100;
        m_sdDeviceInfoExtended->m_32 = query.m_164;
        m_sdDeviceInfoExtended->m_36 = query.m_292;
        m_sdDeviceInfoExtended->m_40 = query.m_356;
        responseSdDeviceInfoExtended(*m_sdDeviceInfoExtended);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sUnknownRequest, query.m_request);
        break;
    }
}
