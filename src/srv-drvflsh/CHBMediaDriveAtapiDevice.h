#ifndef CHBMEDIADRIVEATAPIDEVICE_H
#define CHBMEDIADRIVEATAPIDEVICE_H

#include <devctl.h>
#include <sys/dcmd_cam.h>
#include "CHBMediaDriveString.h"

class CHBMediaDriveDeviceInfo;
class CHBMediaDriveInquiryInfo;
class CHBMediaDrivePassThrough;
class CHBMediaDriveSenseData;

class CHBMediaDriveAtapiDevice
{
public:
    enum EHBAtapiLoadTypes
    {
        eLoadDefault
    };

    enum EHBAtapiDeviceErrors
    {
        eErrorNone = 0,
        eErrorUnknown = -1,
        eErrorOpen = -2,
        eErrorNoEntry = -4,
        eErrorBadFile = -5,
        eErrorInterrupted = -6,
        eErrorNoSys = -7,
        eErrorIO = -9,
        eErrorNoProcess = -10,
        eErrorNotTty = -11
    };

    CHBMediaDriveAtapiDevice(const CHBMediaDriveString &deviceName);
    CHBMediaDriveAtapiDevice(const CHBMediaDriveAtapiDevice &other);
    virtual ~CHBMediaDriveAtapiDevice();

    virtual int ejectMedia() { return sendDevCtl(DCMD_CAM_EJECT_MEDIA, 0, 0); }
    virtual int loadMedia() { return sendDevCtl(DCMD_CAM_LOAD_MEDIA, 0, 0); }
    virtual int ejectMediaDirect();
    virtual int loadMediaDirect(EHBAtapiLoadTypes type, unsigned int timeout);
    virtual int enableDevice(bool enable);

    bool isAvailable() const;
    int sendMediaPassThrough(CHBMediaDrivePassThrough &passThrough) const;
    int sendMediaUpdDrv(const CHBMediaDriveString &fileName) const;
    int getInquiryInfo(CHBMediaDriveInquiryInfo &inquiryInfo) const;
    int getSenseData(CHBMediaDriveSenseData &senseData) const;
    int getDeviceInfo(CHBMediaDriveDeviceInfo &deviceInfo) const;
    int testUnitReady(CHBMediaDriveSenseData &senseData) const;

private:
    void closeHandle(int &handle) const;
    EHBAtapiDeviceErrors getLastAtapiDeviceError(int error) const;
    EHBAtapiDeviceErrors openHandle(int &handle) const;
    bool recoverableError(int &handle, const EHBAtapiDeviceErrors &error) const;
    int sendDevCtl(unsigned int command, void *data, unsigned int size) const;

    CHBMediaDriveString mDeviceName;
};

#endif
