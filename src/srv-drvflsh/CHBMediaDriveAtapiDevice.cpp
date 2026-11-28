#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveDeviceInfo.h"
#include "CHBMediaDriveInquiryInfo.h"
#include "CHBMediaDrivePassThrough.h"
#include "CHBMediaDriveSenseData.h"
#include "CHBMediaDriveVerboseOutput.h"

struct hb_firmware_update
{
    int reserved;
    int status;
    char revision[28];
    unsigned int size;
};

struct hb_enable_device
{
    int enable;
};

#define DCMD_HB_FIRMWARE_UPDATE __DIOTF(0x10, 8, struct hb_firmware_update)
#define DCMD_HB_ENABLE_DEVICE __DIOT(_DCMD_CAM_SIM, 0xec, struct hb_enable_device)

CHBMediaDriveAtapiDevice::CHBMediaDriveAtapiDevice(const CHBMediaDriveString &deviceName)
    : mDeviceName(deviceName)
{
}

CHBMediaDriveAtapiDevice::~CHBMediaDriveAtapiDevice()
{
}

CHBMediaDriveAtapiDevice::CHBMediaDriveAtapiDevice(const CHBMediaDriveAtapiDevice &other)
    : mDeviceName(other.mDeviceName)
{
}

bool CHBMediaDriveAtapiDevice::isAvailable() const
{
    struct stat st;
    return stat(mDeviceName.getBuffer(), &st) == 0;
}

void CHBMediaDriveAtapiDevice::closeHandle(int &handle) const
{
    close(handle);
    handle = -1;
}

CHBMediaDriveAtapiDevice::EHBAtapiDeviceErrors CHBMediaDriveAtapiDevice::getLastAtapiDeviceError(int error) const
{
    EHBAtapiDeviceErrors result = eErrorUnknown;
    switch (error) {
    case ENOENT:
        result = eErrorNoEntry;
        break;
    case EBADF:
        result = eErrorBadFile;
        break;
    case EINTR:
        result = eErrorInterrupted;
        break;
    case ENOSYS:
        result = eErrorNoSys;
        break;
    case EIO:
        result = eErrorIO;
        break;
    case ESRCH:
        result = eErrorNoProcess;
        break;
    case ENOTTY:
        result = eErrorNotTty;
        break;
    default:
        HBVERBOSE("CHBAtapiDevice: Received unknown error type: errno=%d -> %s", error, strerror(error));
        break;
    }
    return result;
}

CHBMediaDriveAtapiDevice::EHBAtapiDeviceErrors CHBMediaDriveAtapiDevice::openHandle(int &handle) const
{
    EHBAtapiDeviceErrors result;
    do {
        handle = open(mDeviceName.getBuffer(), O_RDONLY);
        if (handle != -1) {
            result = eErrorNone;
            break;
        }
        result = getLastAtapiDeviceError(errno);
    } while (result == eErrorInterrupted);
    return result;
}

bool CHBMediaDriveAtapiDevice::recoverableError(int &handle, const EHBAtapiDeviceErrors &error) const
{
    bool recovered = false;
    if (error == eErrorNoEntry || error == eErrorNoProcess || error == eErrorIO) {
        closeHandle(handle);
        recovered = (openHandle(handle) == eErrorNone);
    }
    return recovered;
}

int CHBMediaDriveAtapiDevice::sendDevCtl(unsigned int command, void *data, unsigned int size) const
{
    int handle = -1;
    EHBAtapiDeviceErrors result = openHandle(handle);
    if (result == eErrorNone) {
        result = eErrorInterrupted;
        while (result == eErrorInterrupted || recoverableError(handle, result) == true) {
            int error = devctl(handle, command, data, size, 0);
            if (error == EOK)
                result = eErrorNone;
            else
                result = getLastAtapiDeviceError(error);
        }
        closeHandle(handle);
    } else
        result = eErrorOpen;
    return result;
}

int CHBMediaDriveAtapiDevice::sendMediaPassThrough(CHBMediaDrivePassThrough &passThrough) const
{
    return sendDevCtl(DCMD_CAM_PASS_THRU, passThrough.getPassThru(), passThrough.getSize());
}

int CHBMediaDriveAtapiDevice::loadMediaDirect(EHBAtapiLoadTypes type, unsigned int timeout)
{
    CHBMediaDrivePassThrough passThrough;
    passThrough.setCommand(0xa6);
    passThrough.setCdbValue(1, 1);
    passThrough.setCdbValue(4, type);
    passThrough.setCdbValue(8, timeout);
    return sendMediaPassThrough(passThrough);
}

int CHBMediaDriveAtapiDevice::ejectMediaDirect()
{
    CHBMediaDrivePassThrough passThrough;
    passThrough.setCommand(0x1b);
    passThrough.setCdbValue(1, 1);
    passThrough.setCdbValue(4, 2);
    return sendMediaPassThrough(passThrough);
}

int CHBMediaDriveAtapiDevice::enableDevice(bool enable)
{
    struct hb_enable_device data;
    memset(&data, 0, sizeof(data));
    data.enable = enable ? 1 : 0;
    return sendDevCtl(DCMD_HB_ENABLE_DEVICE, &data, sizeof(data));
}

int CHBMediaDriveAtapiDevice::sendMediaUpdDrv(const CHBMediaDriveString &fileName) const
{
    int error = EOK;
    const char *deviceName = mDeviceName.getBuffer();
    char *file = strdup(fileName.getBuffer());
    int result = -1;
    struct stat st;
    struct hb_firmware_update update;
    memset(&update, 0, sizeof(update));
    int fd = open(file, O_RDONLY);
    if (fd != -1) {
        if (fstat(fd, &st) != -1) {
            void *buffer = malloc(st.st_size);
            if (buffer != 0) {
                if (read(fd, buffer, st.st_size) != -1) {
                    int device = open(deviceName, O_RDONLY);
                    if (device != -1) {
                        HBVERBOSE("CHBAtapiDevice: Updating 0x%x Bytes on device %s", st.st_size, deviceName);
                        iov_t iov[2];
                        update.size = st.st_size;
                        SETIOV(&iov[0], &update, sizeof(update));
                        SETIOV(&iov[1], buffer, st.st_size);
                        error = devctlv(device, DCMD_HB_FIRMWARE_UPDATE, 2, 1, iov, iov, 0);
                        close(device);
                        result = 0;
                    } else
                        HBVERBOSE("CHBAtapiDevice: Could not open:  %s, (%s)", deviceName, strerror(errno));
                } else
                    HBVERBOSE("CHBAtapiDevice: BadFileDescriptorError read: %s (%s)", file, strerror(errno));
                free(buffer);
            } else
                HBVERBOSE("CHBAtapiDevice: HardwareError malloc failure: %d bytes (%s)", st.st_size, strerror(errno));
        } else
            HBVERBOSE("CHBAtapiDevice: BadFileDescriptorError fstat %s (%s)", file, strerror(errno));
    } else {
        HBVERBOSE("CHBAtapiDevice: BadFileDescriptorError file: %s", file);
        return result;
    }
    close(fd);
    if (result == 0) {
        if (error != EOK)
            HBVERBOSE("CHBAtapiDevice: dcmd_hb_firmware_update:  %s", strerror(error));
        result = update.status;
        switch (result) {
        case 0:
            HBVERBOSE("CHBAtapiDevice: Firmware update successful!  Revision %s", update.revision);
            break;
        case 2:
            HBVERBOSE("CHBAtapiDevice: Firmware update failure");
            break;
        case 3:
            HBVERBOSE("CHBAtapiDevice: Firmware update not supported");
            break;
        case 4:
            HBVERBOSE("CHBAtapiDevice: Firmware update cksum error");
            break;
        case 5:
            HBVERBOSE("CHBAtapiDevice: Firmware update failure (same version)");
            break;
        case 6:
            HBVERBOSE("CHBAtapiDevice: Firmware update failure (invalid version)");
            break;
        case 7:
            HBVERBOSE("CHBAtapiDevice: Firmware update failure (Update No Execute)");
            break;
        default:
            HBVERBOSE("CHBAtapiDevice: Firmware status unknown");
            break;
        }
    }
    return result;
}

int CHBMediaDriveAtapiDevice::getInquiryInfo(CHBMediaDriveInquiryInfo &inquiryInfo) const
{
    CHBMediaDrivePassThrough passThrough(0, inquiryInfo.getSize());
    passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
    passThrough.setCommand(0x12);
    passThrough.setCdbValue(4, inquiryInfo.getSize());
    int error = sendMediaPassThrough(passThrough);
    if (error == 0)
        inquiryInfo.setData(passThrough.getData(), passThrough.getDataSize());
    return error;
}

int CHBMediaDriveAtapiDevice::getSenseData(CHBMediaDriveSenseData &senseData) const
{
    CHBMediaDrivePassThrough passThrough(0, senseData.getSize());
    passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
    passThrough.setCommand(0x03);
    passThrough.setCdbValue(4, senseData.getSize());
    int error = sendMediaPassThrough(passThrough);
    if (error == 0)
        senseData.setData(passThrough.getData(), passThrough.getDataSize());
    return error;
}

int CHBMediaDriveAtapiDevice::getDeviceInfo(CHBMediaDriveDeviceInfo &deviceInfo) const
{
    return sendDevCtl(DCMD_CAM_DEVINFO, deviceInfo.getData(), deviceInfo.getSize());
}

int CHBMediaDriveAtapiDevice::testUnitReady(CHBMediaDriveSenseData &senseData) const
{
    CHBMediaDrivePassThrough passThrough(senseData.getSize());
    int error = sendMediaPassThrough(passThrough);
    if (error == 0)
        senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
    return error;
}
