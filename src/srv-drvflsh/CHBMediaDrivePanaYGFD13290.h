#ifndef CHBMEDIADRIVEPANAYGFD13290_H
#define CHBMEDIADRIVEPANAYGFD13290_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDriveInquiryInfo;

class CHBMediaDrivePanaYGFD13290 : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDrivePanaYGFD13290(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDrivePanaYGFD13290();

    virtual int getDriveTemperature(short &temperature);
    virtual int getDriveTemperatureStatus();
    virtual int setDriveSpeed(const EHBDriveSpeeds &speed);
    virtual int getCurrentSlot(unsigned char &slot);
    virtual int setActiveSlot(unsigned char slot, EHBSetActiveSlotCommand command);
    virtual int isDriveCompletelyEmpty(unsigned int &discCount);
    virtual int getLoaderState();
    void setAutoSpindleOffTimeout(unsigned short timeout);
    virtual void initDrive();
    void getUpdateCommandAndOptionCode(const CHBMediaDriveInquiryInfo &inquiryInfo, unsigned char &command,
                                       unsigned char &option) const;
    bool updateWithOldMechanism(const CHBMediaDriveAtapiDevice &atapiDevice);
    EHBDriveFirmwareUpdateResult updateWithNewMechanism(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                        const CHBMediaDriveInquiryInfo &inquiryInfo,
                                                        const CHBMediaDriveString &fileName, unsigned int fileCRC,
                                                        CHBMediaDriveCRC::CRCTypes type, unsigned int pageSize);
    virtual EHBDriveFirmwareUpdateResult updateDriveFirmware(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                             const CHBMediaDriveString &fileName,
                                                             unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type);
    virtual bool checkSlotBitsAtMechanismState(unsigned char &slotBits);
    virtual void executeInitialDriveAction();
    virtual int getMediaBCAcode(short &code, unsigned char *data);
    virtual int getMechanicalStatus(unsigned char *status1, unsigned char *status2, unsigned char *status3,
                                    unsigned char *status4);

    static CHBMediaDriveIdStrings msDriveIdStrings[2];
};

#endif
