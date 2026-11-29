#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "CHBMediaDriveFTenDV0115.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveFile.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveInquiryInfo.h"
#include "CHBMediaDrivePassThrough.h"
#include "CHBMediaDriveSenseData.h"
#include "CHBMediaDriveString.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDriveFTenDV0115::CHBMediaDriveFTenDV0115(const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveSpecificImpl(eUpdateFinished, msDriveIdStrings, 1, atapiDevice), mTemperatureStatus(0)
{
}

CHBMediaDriveFTenDV0115::~CHBMediaDriveFTenDV0115()
{
}

int CHBMediaDriveFTenDV0115::setDriveSpeed(const EHBDriveSpeeds &speed)
{
    int ret = 0;
    if (speed == eSpeedHigh) {
        CHBMediaDrivePassThrough passThrough;
        passThrough.setCommand(0xea);
        if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0)
            ret = 1;
    } else {
        ret = -2;
    }
    HBVERBOSE("%d = setDriveSpeed(%s)", ret, speed == eSpeedHigh ? "HIGH" : "NORMAL");
    return ret;
}

int CHBMediaDriveFTenDV0115::getDriveTemperatureStatus()
{
    int ret = -1;
    CHBMediaDriveSenseData senseData(20);
    int error = mAtapiDevice.getSenseData(senseData);
    if (error == 0 && senseData.getAdditionalData()[0] != 0) {
        if (mTemperatureStatus == 1) {
            if (senseData.getAdditionalData()[0] > 39) {
                mTemperatureStatus = 0;
                ret = 0;
            } else {
                ret = 1;
            }
        } else {
            if (senseData.getAdditionalData()[0] <= 33) {
                mTemperatureStatus = 1;
                ret = 1;
            } else {
                ret = 0;
            }
        }
    }
    return ret;
}

int CHBMediaDriveFTenDV0115::getDriveTemperature(short &temperature)
{
    int ret;
    CHBMediaDriveSenseData senseData(20);
    if (mAtapiDevice.getSenseData(senseData) == 0) {
        unsigned char value = senseData.getAdditionalData()[0];
        ret = 1;
        if (value == 0)
            ret = -3;
        temperature = msTemperatureLookupTable[value];
    } else {
        ret = -4;
        temperature = 0;
    }
    return ret;
}

int CHBMediaDriveFTenDV0115::getLoaderState()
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

int CHBMediaDriveFTenDV0115::isDriveCompletelyEmpty(unsigned int &discCount)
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

bool CHBMediaDriveFTenDV0115::isUpdatePossible() const
{
    bool ret = false;
    CHBMediaDriveInquiryInfo inquiryInfo;
    if (mAtapiDevice.getInquiryInfo(inquiryInfo) == 0) {
        char version[5];
        memcpy(version, inquiryInfo.getRevisionLevel().c_str(), sizeof(version));
        HBVERBOSE("Current version of single drive: %s", version);
        ret = atoi(version + 1) > 210;
    }
    return ret;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDriveFTenDV0115::updateDriveFirmware(
    const CHBMediaDriveAtapiDevice &atapiDevice, const CHBMediaDriveString &fileName, const unsigned int fileCRC,
    CHBMediaDriveCRC::CRCTypes type)
{
    EHBDriveFirmwareUpdateResult ret;
    mUpdateResult = eUpdateRunning;
    mUpdateProgress = 0;
    if (isUpdatePossible() == true) {
        CHBMediaDriveSenseData senseData;
        CHBMediaDrivePassThrough passThrough(senseData.getSize(), 0x20000);
        passThrough.setCommand(0xeb);
        passThrough.setDirection(CHBMediaDrivePassThrough::eDirOut);
        unsigned char *buffer = passThrough.getData();
        if (buffer != 0) {
            CHBMediaDriveFile file;
            bool opened = file.open(fileName.c_str(), CHBMediaDriveFile::eRead);
            if (opened == true) {
                if (passThrough.getDataSize() == loadFirmwareFile(file, buffer, 0x20000)) {
                    CHBMediaDriveCRC crc(CHBMediaDriveCRC::eSum);
                    SHBFirmwareUpdatePage page = {0x20000, &crc};
                    if (checkFileCRCAndCalcDriveCRC(buffer, 0x20000, fileCRC, type, &page, 1) == true) {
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
            HBVERBOSE("Error during drive update: Unable to allocate update data buffer of %d bytes!", 0x20000);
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

const short CHBMediaDriveFTenDV0115::msTemperatureLookupTable[256] = {
    6500, 1090, 1090, 1090, 1090, 1090, 1090, 1090, 1090, 1090, 1090, 1090,
    1090, 1090, 1090, 1090, 1090, 1090, 1090, 1090, 1081, 1063, 1045, 1029,
    1013, 998, 983, 969, 956, 943, 931, 919, 907, 896, 885, 874,
    864, 854, 845, 835, 826, 817, 809, 800, 792, 784, 776, 768,
    760, 753, 746, 738, 731, 725, 718, 711, 705, 698, 692, 686,
    679, 673, 667, 661, 656, 650, 644, 639, 633, 628, 622, 617,
    612, 607, 602, 597, 592, 587, 582, 577, 572, 567, 563, 558,
    553, 549, 544, 540, 535, 531, 526, 522, 518, 513, 509, 505,
    501, 496, 492, 488, 484, 480, 476, 472, 468, 464, 460, 456,
    452, 448, 444, 440, 436, 433, 429, 425, 421, 417, 414, 410,
    406, 402, 399, 395, 391, 388, 384, 380, 377, 373, 369, 366,
    362, 359, 355, 351, 348, 344, 341, 337, 334, 330, 326, 323,
    319, 316, 312, 309, 305, 301, 298, 294, 291, 287, 284, 280,
    276, 273, 269, 266, 262, 258, 255, 251, 247, 244, 240, 237,
    233, 229, 225, 222, 218, 214, 211, 207, 203, 199, 195, 192,
    188, 184, 180, 176, 172, 168, 164, 160, 156, 152, 148, 144,
    140, 136, 131, 127, 123, 119, 114, 110, 105, 101, 96, 92,
    87, 83, 78, 73, 68, 63, 58, 53, 48, 43, 38, 33,
    27, 22, 16, 10, 5, -1, -7, -14, -20, -26, -33, -40,
    -47, -54, -61, -68, -76, -84, -92, -101, -110, -119, -129, -139,
    -149, -160, -172, -184, -198, -212, -227, -244, -262, -282, -305, -310,
    -310, -310, -310, -310
};

CHBMediaDriveIdStrings CHBMediaDriveFTenDV0115::msDriveIdStrings[] = {
    CHBMediaDriveIdStrings(CHBMediaDriveString("FJ-TEN"), CHBMediaDriveString("DVD-ROM DV-01"))};
