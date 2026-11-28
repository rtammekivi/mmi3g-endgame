#ifndef CHBMEDIADRIVEPHILIPSM5_H
#define CHBMEDIADRIVEPHILIPSM5_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDrivePhilipsM5 : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDrivePhilipsM5(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDrivePhilipsM5();

    virtual int setDriveSpeed(const EHBDriveSpeeds &speed);
    virtual int getDriveTemperatureStatus();
    virtual int getDriveTemperature(short &temperature);
    virtual int getLoaderState();
    virtual int isDriveCompletelyEmpty(unsigned int &discCount);
    bool isUpdatePossible(unsigned int &fileSize, unsigned int &pageSize, unsigned int &pageCount) const;
    EHBDriveFirmwareUpdateResult uploadPagesTrackUpdPrgress(EHBDriveFirmwareUpdateResult result,
                                                            const unsigned char *data, unsigned int size,
                                                            unsigned int pageSize, unsigned int pageCount,
                                                            unsigned short linearCRC, unsigned short rotatedCRC);
    virtual EHBDriveFirmwareUpdateResult updateDriveFirmware(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                             const CHBMediaDriveString &fileName,
                                                             unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type);
    virtual int getMediaBCAcode(short &code, unsigned char *data);

    static CHBMediaDriveIdStrings msDriveIdStrings[1];

private:
    unsigned short mTempLevelInvalid;
    unsigned short mTempHigh;
    unsigned short mTempCompared;
    unsigned short mDriveTempLevel;
};

#endif
