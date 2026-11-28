#ifndef CHBMEDIADRIVESPECIFICIMPLBASE_H
#define CHBMEDIADRIVESPECIFICIMPLBASE_H

#include "CHBMediaDriveCRC.h"

class CHBMediaDriveAtapiDevice;
class CHBMediaDriveFile;
class CHBMediaDriveIdStrings;
class CHBMediaDriveString;

class CHBMediaDriveSpecificImplBase
{
public:
    enum EHBDriveFirmwareUpdateResult
    {
        eUpdateError16 = -16,
        eUpdateError15,
        eUpdateError14,
        eUpdateError13,
        eUpdateError12,
        eUpdateError11,
        eUpdateError10,
        eUpdateError9,
        eUpdateError8,
        eUpdateError7,
        eUpdateError6,
        eUpdateError5,
        eUpdateError4,
        eUpdateError3,
        eUpdateNotSupported,
        eUpdateFailed,
        eUpdateRunning,
        eUpdateFinished
    };

    enum EHBDriveSpeeds
    {
        eSpeedDefault,
        eSpeedHigh
    };

    enum EHBSetActiveSlotCommand
    {
        eSlotCommandDefault
    };

    struct SHBFirmwareUpdatePage
    {
        unsigned int size;
        CHBMediaDriveCRC *pCRC;
    };

    struct SHBUpdateResultCategory
    {
        EHBDriveFirmwareUpdateResult result;
        int category;
    };

    CHBMediaDriveSpecificImplBase(const EHBDriveFirmwareUpdateResult &result, const CHBMediaDriveIdStrings *idStrings,
                                  unsigned int idStringsCount, const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveSpecificImplBase();

    void driveImplSleep(unsigned int milliseconds) const;
    int checkDevice(const CHBMediaDriveString &vendorId, const CHBMediaDriveString &deviceId) const;
    unsigned int loadFirmwareFile(CHBMediaDriveFile &file, unsigned char *buffer, unsigned int bufferSize) const;
    bool checkFileCRCAndCalcDriveCRC(const unsigned char *data, unsigned int size, unsigned int fileCRC,
                                     CHBMediaDriveCRC::CRCTypes type, const SHBFirmwareUpdatePage *pages,
                                     unsigned int pageCount) const;

    static int getUpdateResultCategory(EHBDriveFirmwareUpdateResult result);

    EHBDriveFirmwareUpdateResult getUpdateResult() const { return mUpdateResult; }
    int getUpdateProgress() const { return mUpdateProgress; }

    static const SHBUpdateResultCategory msUpdateResultCotegories[18];

protected:
    void setUpdateProgress(int progress)
    {
        if (progress < 0)
            mUpdateProgress = -100;
        else if (progress > 99)
            mUpdateProgress = 100;
        else
            mUpdateProgress = progress;
    }

    EHBDriveFirmwareUpdateResult mUpdateResult;
    int mUpdateProgress;
    const CHBMediaDriveIdStrings *mpIdStrings;
    unsigned int mIdStringsCount;
    const CHBMediaDriveAtapiDevice &mAtapiDevice;
};

#endif
