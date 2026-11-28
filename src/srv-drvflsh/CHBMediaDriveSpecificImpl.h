#ifndef CHBMEDIADRIVESPECIFICIMPL_H
#define CHBMEDIADRIVESPECIFICIMPL_H

#include "CHBMediaDriveSpecificImplBase.h"

class CHBMediaDriveSpecificImpl : public CHBMediaDriveSpecificImplBase
{
public:
    CHBMediaDriveSpecificImpl(const EHBDriveFirmwareUpdateResult &result, const CHBMediaDriveIdStrings *idStrings,
                              unsigned int idStringsCount, const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveSpecificImpl();

    virtual void initDrive();
    virtual int setDriveSpeed(const EHBDriveSpeeds &speed);
    virtual int getDriveTemperatureStatus();
    virtual int getDriveTemperature(short &temperature);
    virtual int getLoaderState();
    virtual int getCurrentSlot(unsigned char &slot);
    virtual int setActiveSlot(unsigned char slot, EHBSetActiveSlotCommand command);
    virtual int isDriveCompletelyEmpty(unsigned int &discCount);
    virtual EHBDriveFirmwareUpdateResult updateDriveFirmware(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                             const CHBMediaDriveString &fileName,
                                                             unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type);
    virtual bool checkSlotBitsAtMechanismState(unsigned char &slotBits);
    virtual void executeInitialDriveAction();
    virtual int getMediaBCAcode(short &code, unsigned char *data);
    virtual int getMechanicalStatus(unsigned char *status1, unsigned char *status2, unsigned char *status3,
                                    unsigned char *status4);
};

#endif
