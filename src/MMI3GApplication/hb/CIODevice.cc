/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: close=0x0804d12c read=0x0804af98 write=0x0804a72c devctl=0x0804acdc */
#include "CIODevice.h"

enum {
    EINTR = 4,
    ENOSYS = 89,
    ETIMEDOUT = 260,
    NO_DEVICE = -1,
    TIMEOUT_SEND_REPLY = 80
};

extern "C" {
int close(int descriptor);
int read(int descriptor, void *data, int size);
int write(int descriptor, const void *data, int size);
int devctl(int descriptor, int command, void *data, int size, int *info);
}
int hbGetErrno() __asm__("FUN_08081b5c");
void hbSetErrno(int error) __asm__("FUN_08080a1c");
unsigned long long hbDeadline(int timeout) __asm__("FUN_08080a58");
int hbTimeoutAt(unsigned long long deadline, int states) __asm__("FUN_08080a3c");

bool CIODevice::close()
{
    if (m_localDevice != NO_DEVICE)
        m_status = hbLocalClose(&m_localDevice) ? STATUS_OK : STATUS_ERROR;
    if (m_localDevice == NO_DEVICE) {
        m_status = STATUS_OK;
        for (;;) {
            if (::close(m_descriptor) >= 0)
                break;
            int error = hbGetErrno();
            if (error == EINTR)
                continue;
            if (error == ENOSYS)
                break;
            if (error != 0)
                m_status = STATUS_ERROR;
            break;
        }
        m_descriptor = -1;
    }
    return m_status == STATUS_OK;
}

int CIODevice::read(void *data, int size, int timeout)
{
    int result = -1;
    if (m_localDevice != NO_DEVICE)
        result = hbLocalRead(&m_localDevice, data, size, timeout);
    if (m_localDevice == NO_DEVICE) {
        int error = 0;
        if (timeout == INFINITE_TIMEOUT) {
            do {
                error = 0;
                result = ::read(m_descriptor, data, size);
                if (result < 0)
                    error = hbGetErrno();
            } while (error == EINTR);
        } else {
            unsigned long long deadline = hbDeadline(timeout);
            if (deadline != 0) {
                do {
                    error = 0;
                    if (hbTimeoutAt(deadline, TIMEOUT_SEND_REPLY))
                        result = ::read(m_descriptor, data, size);
                    if (result < 0)
                        error = hbGetErrno();
                } while (error == EINTR);
            }
        }
        m_status = STATUS_OK;
        if (error == ETIMEDOUT) {
            m_status = STATUS_TIMEOUT;
            if (result < 0)
                result = 0;
        } else if (error != 0)
            m_status = STATUS_ERROR;
    }
    return result;
}

int CIODevice::write(const void *data, int size, int timeout)
{
    int result = -1;
    if (m_localDevice != NO_DEVICE)
        result = hbLocalWrite(&m_localDevice, data, size, timeout);
    if (m_localDevice == NO_DEVICE) {
        int error = 0;
        if (timeout == INFINITE_TIMEOUT) {
            do {
                error = 0;
                result = ::write(m_descriptor, data, size);
                if (result < 0)
                    error = hbGetErrno();
            } while (error == EINTR);
        } else {
            unsigned long long deadline = hbDeadline(timeout);
            if (deadline != 0) {
                do {
                    error = 0;
                    if (hbTimeoutAt(deadline, TIMEOUT_SEND_REPLY))
                        result = ::write(m_descriptor, data, size);
                    if (result < 0)
                        error = hbGetErrno();
                } while (error == EINTR);
                m_status = STATUS_OK;
                if (error == ETIMEDOUT) {
                    m_status = STATUS_TIMEOUT;
                    if (result < 0)
                        result = 0;
                } else if (error != 0)
                    m_status = STATUS_ERROR;
            }
        }
        m_status = STATUS_OK;
        if (error == ETIMEDOUT) {
            m_status = STATUS_TIMEOUT;
            if (result < 0)
                result = 0;
        } else if (error != 0)
            m_status = STATUS_ERROR;
    }
    return result;
}

bool CIODevice::devctl(int command, void *data, int size, int *info, int timeout)
{
    int error = 0;
    if (m_localDevice != NO_DEVICE) {
        if (!hbLocalDevctl(&m_localDevice, command, data, size, info, timeout))
            error = -1;
    }
    if (m_localDevice == NO_DEVICE) {
        if (timeout == INFINITE_TIMEOUT) {
            do
                error = ::devctl(m_descriptor, command, data, size, info);
            while (error == EINTR);
        } else {
            unsigned long long deadline = hbDeadline(timeout);
            if (deadline != 0) {
                do {
                    error = 0;
                    if (hbTimeoutAt(deadline, TIMEOUT_SEND_REPLY))
                        error = ::devctl(m_descriptor, command, data, size, info);
                } while (error == EINTR);
            }
        }
        m_status = STATUS_OK;
        if (error == ETIMEDOUT)
            m_status = STATUS_TIMEOUT;
        else if (error != 0)
            m_status = STATUS_ERROR;
    }
    hbSetErrno(error);
    return error == 0;
}

bool CIODevice::isOpen()
{
    if (m_localDevice == NO_DEVICE)
        return m_descriptor != -1;
    return hbLocalIsOpen(&m_localDevice);
}
