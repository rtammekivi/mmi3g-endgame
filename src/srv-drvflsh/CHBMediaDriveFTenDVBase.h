#ifndef CHBMEDIADRIVEFTENDVBASE_H
#define CHBMEDIADRIVEFTENDVBASE_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDriveFTenDVBase : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDriveFTenDVBase(const CHBMediaDriveAtapiDevice &atapiDevice, const CHBMediaDriveIdStrings *idStrings,
                            unsigned int idStringsCount);
    virtual ~CHBMediaDriveFTenDVBase();

    virtual int setDriveSpeed(const EHBDriveSpeeds &speed);
    virtual int getDriveTemperatureStatus();
    virtual int getLoaderState();
    virtual int isDriveCompletelyEmpty(unsigned int &discCount);
    virtual int getCurrentSlot(unsigned char &slot);
    virtual EHBDriveFirmwareUpdateResult updateDriveFirmware(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                             const CHBMediaDriveString &fileName,
                                                             unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type);
    virtual int getMediaBCAcode(short &code, unsigned char *data);
    virtual bool isUpdatePossible(unsigned int &bufferSize) const = 0;

protected:
    int mTemperatureStatus;
};

#endif
