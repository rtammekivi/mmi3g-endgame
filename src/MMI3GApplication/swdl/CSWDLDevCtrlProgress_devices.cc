/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#include "CSWDLDevCtrlProgress.h"



enum CSwdlDownloadError {
    DownloadError11 = 11,
    DownloadError35 = 35,
    DownloadError37 = 37,
    DownloadError38 = 38
};

CSwdlDownloadProgress &CSwdlDownloadProgress::operator=(const CSwdlDownloadProgress &progress)
{
    m_device = progress.m_device;
    m_module = progress.m_module;
    m_remaining = progress.m_remaining;
    m_name = progress.m_name;
    return *this;
}

int CSwdlDownloadProgress::operator==(const CSwdlDownloadProgress &progress) const
{
    return m_device == progress.m_device && m_module == progress.m_module && m_remaining == progress.m_remaining
        && m_name == progress.m_name;
}

int CSWDLDevCtrlProgress::buttonOfError(const int &error)
{
    switch (CSwdlDownloadError(error)) {
    case DownloadError11:
        return 3;
    case DownloadError35:
        return 5;
    case DownloadError37:
        return 16;
    case DownloadError38:
        return 17;
    default:
        return 15;
    }
}

void CSWDLDevCtrlProgress::clearPendingDevices(const CHBString &device)
{
    for (int i = 0; i < m_258.count(); i++) {
        if (device.isEmpty() || device == m_258[i]) {
            const CHBString &name = m_258[i];
            setError(4, name);
        }
    }
    m_258.clear();
}

void CSWDLDevCtrlProgress::clearRequestedDevices(const CHBString &device)
{
    for (int i = 0; i < m_requestedDevices.count(); i++) {
        if (device.isEmpty() || device == m_requestedDevices[i]) {
            const CHBString &name = m_requestedDevices[i];
            setError(3, name);
        }
    }
    m_requestedDevices.clear();
}

void CSWDLDevCtrlProgress::clearReconnectingDevices(const CHBString &device)
{
    for (int i = 0; i < m_reconnecting.count(); i++) {
        if (device.isEmpty() || device == m_reconnecting[i]) {
            const CHBString &name = m_reconnecting[i];
            setError(2, name);
        }
    }
    m_reconnecting.clear();
}
