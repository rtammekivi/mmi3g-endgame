#ifndef CHBMEDIADRIVE_H
#define CHBMEDIADRIVE_H

#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveInquiryInfo.h"
#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDrive
{
public:
    CHBMediaDrive(const CHBMediaDriveString &deviceName, const CHBMediaDriveString &updateDeviceName);
    virtual ~CHBMediaDrive();

    bool identifyConnectedDrive();
    void initDrive();
    int setDriveSpeed(const CHBMediaDriveSpecificImplBase::EHBDriveSpeeds &speed);
    int getDriveTemperatureStatus();
    int getDriveTemperture(short &temperature);
    int getLoaderState();
    int getCurrentSlot(unsigned char &slot);
    int setActiveSlot(unsigned char slot, CHBMediaDriveSpecificImplBase::EHBSetActiveSlotCommand command);
    int isDriveCompletelyEmpty(unsigned int &discCount);
    CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult getDriveUpdateState() const;
    CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult
    updateDriveFirmware(const CHBMediaDriveString &fileName, unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type);
    int getUpdResultCategory(CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult result) const;
    int getDriveUpdateProgress() const;
    bool checkSlotBitsAtMechanismState(unsigned char &slotBits);
    int getMediaBCAcode(short &code, unsigned char *data);
    virtual int getMechanicalStatus(unsigned char *status1, unsigned char *status2, unsigned char *status3,
                                    unsigned char *status4);
    void executeInitialDriveAction();

private:
    CHBMediaDriveSpecificImpl *mpImpl;
    CHBMediaDriveAtapiDevice mAtapiDevice;
    CHBMediaDriveAtapiDevice mUpdateDevice;
    unsigned int mInitCount;
    CHBMediaDriveInquiryInfo mInquiryInfo;
};

#endif
