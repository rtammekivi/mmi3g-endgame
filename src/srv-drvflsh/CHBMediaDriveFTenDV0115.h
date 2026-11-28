#ifndef CHBMEDIADRIVEFTENDV0115_H
#define CHBMEDIADRIVEFTENDV0115_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDriveFTenDV0115 : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDriveFTenDV0115(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveFTenDV0115();

    virtual int setDriveSpeed(const EHBDriveSpeeds &speed);
    virtual int getDriveTemperatureStatus();
    virtual int getDriveTemperature(short &temperature);
    virtual int getLoaderState();
    virtual int isDriveCompletelyEmpty(unsigned int &discCount);
    virtual EHBDriveFirmwareUpdateResult updateDriveFirmware(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                             const CHBMediaDriveString &fileName,
                                                             unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type);

    bool isUpdatePossible() const;

    static const short msTemperatureLookupTable[256];
    static CHBMediaDriveIdStrings msDriveIdStrings[];

private:
    int mTemperatureStatus;
};

#endif
