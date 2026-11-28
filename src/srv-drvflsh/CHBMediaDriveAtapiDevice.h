#ifndef CHBMEDIADRIVEATAPIDEVICE_H
#define CHBMEDIADRIVEATAPIDEVICE_H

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
        eErrorGeneric = -1,
        eErrorFailed = -2,
        eErrorNotAvailable = -3,
        eErrorBusy = -4,
        eErrorIO = -5,
        eErrorInterrupted = -6,
        eErrorNoDevice = -7,
        eErrorBadHandle = -9,
        eErrorAccess = -10,
        eErrorNotSupported = -11
    };

    CHBMediaDriveAtapiDevice(const CHBMediaDriveString &deviceName);
    CHBMediaDriveAtapiDevice(const CHBMediaDriveAtapiDevice &other);
    virtual ~CHBMediaDriveAtapiDevice();

    virtual int ejectMedia();
    virtual int loadMedia();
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
    int getLastAtapiDeviceError(int error) const;
    int openHandle(int &handle) const;
    bool recoverableError(int &handle, const EHBAtapiDeviceErrors &error) const;
    int sendDevCtl(unsigned int command, void *data, unsigned int size) const;

    CHBMediaDriveString mDeviceName;
};

#endif
