#include <errno.h>
#include <string.h>
#include "CHBMediaDriveFTenDVBase.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveFile.h"
#include "CHBMediaDrivePassThrough.h"
#include "CHBMediaDriveSenseData.h"
#include "CHBMediaDriveString.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDriveFTenDVBase::CHBMediaDriveFTenDVBase(const CHBMediaDriveAtapiDevice &atapiDevice,
                                                 const CHBMediaDriveIdStrings *idStrings, unsigned int idStringsCount)
    : CHBMediaDriveSpecificImpl(eUpdateFinished, idStrings, idStringsCount, atapiDevice), mTemperatureStatus(0)
{
}

CHBMediaDriveFTenDVBase::~CHBMediaDriveFTenDVBase()
{
}

int CHBMediaDriveFTenDVBase::setDriveSpeed(const EHBDriveSpeeds &speed)
{
    int ret = 0;
    CHBMediaDrivePassThrough passThrough;
    passThrough.setCommand(0xea);
    passThrough.setCdbValue(1, speed == eSpeedHigh);
    if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0)
        ret = 1;
    HBVERBOSE("%d = setDriveSpeed(%s)", ret, speed == eSpeedHigh ? "HIGH" : "NORMAL");
    return ret;
}

int CHBMediaDriveFTenDVBase::getDriveTemperatureStatus()
{
    int ret = -1;
    CHBMediaDriveSenseData senseData(20);
    int error = mAtapiDevice.getSenseData(senseData);
    if (error == 0 && senseData.getAdditionalData()[1] != 0) {
        if (mTemperatureStatus == 1) {
            if (senseData.getAdditionalData()[1] == 1) {
                mTemperatureStatus = 0;
                ret = 0;
            } else {
                ret = 1;
            }
        } else {
            if (senseData.getAdditionalData()[1] == 2) {
                mTemperatureStatus = 1;
                ret = 1;
            } else {
                ret = 0;
            }
        }
    }
    return ret;
}

int CHBMediaDriveFTenDVBase::getLoaderState()
{
    int ret = 16;
    CHBMediaDriveSenseData senseData;
    if (mAtapiDevice.testUnitReady(senseData) == 0) {
        unsigned char key = senseData.getSenseKey();
        unsigned char asc = senseData.getAdditionalSenseCode();
        unsigned char ascq = senseData.getAdditionalSenseCodeQualifier();
        if (key == 0 && asc == 0 && ascq == 0)
            ret = 19;
        else if ((key == 2) & (asc == 4) && ascq == 1)
            ret = 21;
        else if ((key == 2) & (asc == 58) && ascq == 0)
            ret = 18;
        else if ((key == 2) & (asc == 4) && ascq == 0)
            ret = 20;
        else if ((key == 4) & (asc == 9))
            ret = 22;
    }
    return ret;
}

int CHBMediaDriveFTenDVBase::isDriveCompletelyEmpty(unsigned int &discCount)
{
    int ret = -1;
    discCount = 0;
    CHBMediaDriveSenseData senseData;
    if (mAtapiDevice.testUnitReady(senseData) == 0) {
        bool discInserted = false;
        if (senseData.getSenseKey() != 2 || senseData.getAdditionalSenseCode() != 58 ||
            senseData.getAdditionalSenseCodeQualifier() != 0)
            discInserted = true;
        discCount = discInserted;
        ret = !discInserted;
    }
    return ret;
}

int CHBMediaDriveFTenDVBase::getCurrentSlot(unsigned char &slot)
{
    return -2;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDriveFTenDVBase::updateDriveFirmware(
    const CHBMediaDriveAtapiDevice &atapiDevice, const CHBMediaDriveString &fileName, const unsigned int fileCRC,
    CHBMediaDriveCRC::CRCTypes type)
{
    EHBDriveFirmwareUpdateResult ret;
    unsigned int bufferSize = 0;
    mUpdateResult = eUpdateRunning;
    mUpdateProgress = 0;
    if (isUpdatePossible(bufferSize) == true) {
        CHBMediaDriveSenseData senseData;
        CHBMediaDrivePassThrough passThrough(senseData.getSize(), bufferSize);
        passThrough.setCommand(0xeb);
        passThrough.setDirection(CHBMediaDrivePassThrough::eDirOut);
        unsigned char *buffer = passThrough.getData();
        if (buffer != 0) {
            CHBMediaDriveFile file;
            bool opened = file.open(fileName.c_str(), CHBMediaDriveFile::eRead);
            if (opened == true) {
                if (passThrough.getDataSize() == loadFirmwareFile(file, buffer, bufferSize)) {
                    CHBMediaDriveCRC crc(CHBMediaDriveCRC::eSum);
                    SHBFirmwareUpdatePage page = {bufferSize, &crc};
                    if (checkFileCRCAndCalcDriveCRC(buffer, bufferSize, fileCRC, type, &page, 1) == true) {
                        unsigned short checksum = crc.getCRC();
                        passThrough.setCdbValue(2, checksum >> 8);
                        passThrough.setCdbValue(3, checksum);
                        HBVERBOSE("Starting update of the DVD single (checksum: 0x%04X)...", checksum);
                        CHBMediaDriveString name(fileName);
                        HBVERBOSE("Starting update of the DVD single file: %s...", name.getBuffer());
                        switch (atapiDevice.sendMediaUpdDrv(name)) {
                        case 0:
                            HBVERBOSE("CHBAtapiDevice: Firmware update successful!");
                            for (unsigned int i = 0; i < 18; i++) {
                                driveImplSleep(1000);
                                setUpdateProgress((i + 1) * 6);
                            }
                            HBVERBOSE("Drive update finished successfully!");
                            mUpdateResult = eUpdateFinished;
                            ret = eUpdateFinished;
                            break;
                        case 2:
                            HBVERBOSE("CHBAtapiDevice: Firmware update failure");
                            mUpdateResult = eUpdateError3;
                            ret = eUpdateError3;
                            break;
                        case 3:
                            HBVERBOSE("CHBAtapiDevice: Firmware update not supported");
                            mUpdateResult = eUpdateError9;
                            ret = eUpdateError9;
                            break;
                        case 4:
                            HBVERBOSE("CHBAtapiDevice: Firmware update cksum error");
                            mUpdateResult = eUpdateError8;
                            ret = eUpdateError8;
                            break;
                        case 5:
                            HBVERBOSE("CHBAtapiDevice: Firmware update failure (same version)");
                            mUpdateResult = eUpdateError6;
                            ret = eUpdateError6;
                            break;
                        case 6:
                            HBVERBOSE("CHBAtapiDevice: Firmware update failure (invalid version)");
                            mUpdateResult = eUpdateError9;
                            ret = eUpdateError9;
                            break;
                        case 7:
                            HBVERBOSE("CHBAtapiDevice: Firmware update failure (Update No Execute)");
                            mUpdateResult = eUpdateError13;
                            ret = eUpdateError13;
                            break;
                        default:
                            HBVERBOSE("CHBAtapiDevice: Firmware status unknown");
                            mUpdateResult = eUpdateError7;
                            ret = eUpdateError7;
                            break;
                        }
                    } else {
                        HBVERBOSE("Error during drive update: CRC of the firmware data is not valid!");
                        mUpdateResult = eUpdateError11;
                        ret = eUpdateError11;
                    }
                } else {
                    HBVERBOSE("Error during drive update: File read error!");
                    mUpdateResult = eUpdateError10;
                    ret = eUpdateError10;
                }
            } else {
                HBVERBOSE("Error opening the firmware file \"%s\"! -> %s", fileName.c_str(), strerror(errno));
                mUpdateResult = eUpdateError4;
                ret = eUpdateError4;
            }
        } else {
            HBVERBOSE("Error during drive update: Unable to allocate update data buffer of %d bytes!", bufferSize);
            mUpdateResult = eUpdateError12;
            ret = eUpdateError12;
        }
    } else {
        HBVERBOSE("Error during drive update: Firmware of the drive is too old!");
        mUpdateResult = eUpdateError9;
        ret = eUpdateError9;
    }
    setUpdateProgress(-1);
    return ret;
}

int CHBMediaDriveFTenDVBase::getMediaBCAcode(short &code, unsigned char *data)
{
    static const unsigned short bcaSize = 0xc0;
    int ret = 0;
    if (code <= 0 || data == 0) {
        HBVERBOSE("Error: No Buffer for reading BCA !");
    } else {
        CHBMediaDriveSenseData senseData;
        CHBMediaDrivePassThrough passThrough(senseData.getSize(), bcaSize);
        passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
        passThrough.setCommand(0xad);
        passThrough.setCdbValue(7, 3);
        passThrough.setCdbValue(8, 0);
        passThrough.setCdbValue(9, bcaSize);
        if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
            senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
            unsigned char key = senseData.getSenseKey();
            unsigned char asc = senseData.getAdditionalSenseCode();
            unsigned char ascq = senseData.getAdditionalSenseCodeQualifier();
            if (key == 0 && asc == 0 && ascq == 0) {
                ret = 1;
                short length = (passThrough.getData()[0] << 8) + passThrough.getData()[1] - 4;
                HBVERBOSE("[%d]%d bytes [0x%X,0x%X,...] BCA code received [SC%02X;ASC%02X;ASCQ%02X]", length + 4,
                          length, passThrough.getData()[4], passThrough.getData()[5], key, asc, ascq);
                if (length >= 0) {
                    code = code >= length ? length : code;
                    memcpy(data, passThrough.getData() + 4, code);
                } else {
                    code = 0;
                    HBVERBOSE("Hint: No BCA code to return");
                }
            } else {
                HBVERBOSE("Error: Unable to get the DVD-Struct for BCA code! SC: %02X; ASC: %02X; ASCQ: %02X", key,
                          asc, ascq);
            }
        } else {
            HBVERBOSE("Error: Unable to send passthrough to get the DVD-Struct!");
        }
    }
    return ret;
}
