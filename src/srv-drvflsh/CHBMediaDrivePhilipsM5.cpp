#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "CHBMediaDrivePhilipsM5.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveFile.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveInquiryInfo.h"
#include "CHBMediaDrivePassThrough.h"
#include "CHBMediaDriveSenseData.h"
#include "CHBMediaDriveString.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDrivePhilipsM5::CHBMediaDrivePhilipsM5(const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveSpecificImpl(eUpdateFinished, msDriveIdStrings, 1, atapiDevice), mTempLevelInvalid(0x8000),
      mTempHigh(0x4000), mTempCompared(0x2000), mDriveTempLevel(0x8000)
{
}

CHBMediaDrivePhilipsM5::~CHBMediaDrivePhilipsM5()
{
}

int CHBMediaDrivePhilipsM5::setDriveSpeed(const EHBDriveSpeeds &speed)
{
    int ret = 0;
    CHBMediaDrivePassThrough passThrough;
    passThrough.setCommand(0xfb);
    passThrough.setCdbValue(1, 0);
    passThrough.setCdbValue(2, 0x55);
    passThrough.setCdbValue(3, 9);
    passThrough.setCdbValue(4, speed == eSpeedHigh ? 5 : 3);
    if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0)
        ret = 1;
    HBVERBOSE("%d = setDriveSpeed(%s)", ret, speed == eSpeedHigh ? "HIGH" : "NORMAL");
    return ret;
}

int CHBMediaDrivePhilipsM5::getDriveTemperatureStatus()
{
    int ret = -1;
    if ((mDriveTempLevel & mTempLevelInvalid) != 0) {
        CHBMediaDrivePassThrough passThrough(12, 10);
        passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
        passThrough.setCommand(0xfc);
        passThrough.setCdbValue(2, 0x55);
        passThrough.setCdbValue(3, 4);
        passThrough.setCdbValue(5, 10);
        if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
            if (passThrough.getDataSize() > 2 && passThrough.getData()[0] == 4) {
                unsigned char value = passThrough.getData()[1];
                unsigned short &level = mDriveTempLevel;
                level = (value | level) & ~mTempLevelInvalid;
            }
            HBVERBOSE("mDriveTempLevel initialized= 0x%X", mDriveTempLevel);
        }
    } else if ((mDriveTempLevel & mTempCompared) != 0) {
        if ((mDriveTempLevel & mTempHigh) != 0)
            ret = 1;
        else
            ret = 0;
    }
    return ret;
}

int CHBMediaDrivePhilipsM5::getDriveTemperature(short &temperature)
{
    int ret;
    CHBMediaDrivePassThrough passThrough(12, 10);
    passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
    passThrough.setCommand(0xfc);
    passThrough.setCdbValue(2, 0x55);
    passThrough.setCdbValue(3, 1);
    passThrough.setCdbValue(5, 10);
    temperature = 0;
    ret = -4;
    if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
        if (passThrough.getDataSize() > 2 && passThrough.getData()[0] == 1) {
            unsigned char value = passThrough.getData()[1];
            ret = 1;
            if (value == 0xff) {
                ret = -3;
                HBVERBOSE("VGITemperature Response, drive in unexpected firmware update status !! (CmdCde=0x%X, "
                          "Val=0x%X)",
                          passThrough.getData()[0], passThrough.getData()[1]);
            } else {
                temperature = value;
                if ((mDriveTempLevel & mTempLevelInvalid) != 0) {
                    HBVERBOSE("Not Ready to Compare with Level");
                } else {
                    if ((mDriveTempLevel & 0xff) < value)
                        mDriveTempLevel |= mTempHigh;
                    else
                        mDriveTempLevel &= ~mTempHigh;
                    mDriveTempLevel |= mTempCompared;
                }
            }
        } else {
            HBVERBOSE("VGITemperature Response ERROR");
        }
    } else {
        HBVERBOSE("VGITemperature Read, send pass through ERROR");
        ret = 0;
    }
    return ret;
}

int CHBMediaDrivePhilipsM5::getLoaderState()
{
    int ret = 0x10;
    CHBMediaDrivePassThrough passThrough(12, 10);
    passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
    passThrough.setCommand(0xfc);
    passThrough.setCdbValue(1, 0);
    passThrough.setCdbValue(2, 0x55);
    passThrough.setCdbValue(3, 2);
    passThrough.setCdbValue(4, 0);
    passThrough.setCdbValue(5, 10);
    if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0 && passThrough.getDataSize() > 2) {
        switch (passThrough.getData()[1]) {
        case 1:
        case 2:
            ret = 0x12;
            break;
        case 3:
            ret = 0x13;
            break;
        case 5:
            ret = 0x14;
            break;
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
            ret = 0x15;
            break;
        case 0x81:
            ret = 0x16;
            break;
        default:
            ret = 0x10;
            break;
        }
    }
    return ret;
}

int CHBMediaDrivePhilipsM5::isDriveCompletelyEmpty(unsigned int &discCount)
{
    int ret;
    discCount = 0;
    if (getLoaderState() == 0x12) {
        ret = 1;
    } else {
        discCount = 1;
        ret = 0;
    }
    return ret;
}

bool CHBMediaDrivePhilipsM5::isUpdatePossible(unsigned int &fileSize, unsigned int &pageSize,
                                              unsigned int &pageCount) const
{
    bool ret = false;
    CHBMediaDriveInquiryInfo inquiryInfo;
    int error = mAtapiDevice.getInquiryInfo(inquiryInfo);
    if (error == 0) {
        char version[5];
        memcpy(version, inquiryInfo.getRevisionLevel().c_str(), 5);
        HBVERBOSE("Current version of drive firmware: %s", version);
        if (atoi(version) > 0x7e2) {
            ret = true;
            fileSize = 0x30000;
            pageSize = 0x4000;
            pageCount = 12;
        }
    } else {
        HBVERBOSE("::isUpdatePossible: getInquiryInfo failed with error %d", error);
    }
    return ret;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDrivePhilipsM5::uploadPagesTrackUpdPrgress(
    EHBDriveFirmwareUpdateResult result, const unsigned char *const data, unsigned int size, const unsigned int pageSize,
    const unsigned int pageCount, const unsigned short linearCRC, const unsigned short rotatedCRC)
{
    unsigned int pageIndex = 0;
    unsigned int remaining = size;
    while ((result == eUpdateRunning) & (pageCount > pageIndex)) {
        int step = (pageCount + 99) / (pageCount * 4);
        CHBMediaDriveSenseData senseData;
        CHBMediaDrivePassThrough passThrough(senseData.getSize(), pageSize);
        passThrough.setCommand(0xfb);
        passThrough.setDirection(CHBMediaDrivePassThrough::eDirOut);
        unsigned char *buffer = passThrough.getData();
        if (buffer != 0) {
            memcpy(buffer, data + pageIndex * pageSize, pageSize < remaining ? pageSize : remaining);
            remaining -= pageSize;
            passThrough.setCdbValue(2, 0x55);
            passThrough.setCdbValue(3, 0xa1);
            passThrough.setCdbValue(4, linearCRC >> 8);
            passThrough.setCdbValue(5, linearCRC);
            passThrough.setCdbValue(6, rotatedCRC >> 8);
            passThrough.setCdbValue(7, rotatedCRC);
            passThrough.setCdbValue(8, pageIndex);
            if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
                senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
                unsigned char key = senseData.getSenseKey();
                unsigned char asc = senseData.getAdditionalSenseCode();
                unsigned char ascq = senseData.getAdditionalSenseCodeQualifier();
                if (key == 0 && asc == 0 && ascq == 0) {
                    pageIndex++;
                    setUpdateProgress(pageIndex * step);
                    if (pageIndex == 12) {
                        HBVERBOSE("upload completed, track update progress (30seconds)");
                        pageIndex = pageIndex * step;
                        while (pageIndex < 93) {
                            driveImplSleep(1000);
                            pageIndex += 3;
                            setUpdateProgress(pageIndex);
                        }
                        while (pageIndex < 99) {
                            CHBMediaDriveSenseData readySense;
                            if (mAtapiDevice.testUnitReady(readySense) == 0) {
                                unsigned int readyKey = readySense.getSenseKey();
                                unsigned int readyAsc = readySense.getAdditionalSenseCode();
                                unsigned int readyAscq = readySense.getAdditionalSenseCodeQualifier();
                                HBVERBOSE("Unit Ready Sense: 0x%02X, ASC 0x%02X, ASCQ 0x%02X", readyKey, readyAsc,
                                          readyAscq);
                                if (readyKey == 6 && readyAsc == 0x3f && readyAscq == 1) {
                                    pageIndex = 99;
                                    setUpdateProgress(99);
                                    HBVERBOSE("Update of PLDS DVD-M5 finished successfully");
                                    mUpdateResult = eUpdateFinished;
                                    result = eUpdateFinished;
                                } else if (readyKey == 6 && readyAsc == 0x29 && readyAscq == 0) {
                                    HBVERBOSE("PowerOn, reset or bus device reset occured, retry ...");
                                } else {
                                    HBVERBOSE("Unknown Sense received, retry ...");
                                }
                            } else {
                                HBVERBOSE("ysr - PLDS M5: Error UR Sense Data ...");
                            }
                            if (pageIndex < 99) {
                                driveImplSleep(4000);
                                pageIndex++;
                                setUpdateProgress(pageIndex);
                            }
                        }
                        if (result == eUpdateRunning) {
                            HBVERBOSE("Update progress time out, state unknown ...");
                            mUpdateResult = eUpdateError7;
                            result = eUpdateError7;
                        }
                    }
                } else if (key == 3 && asc == 0x10 && ascq == 0) {
                    HBVERBOSE("Error while download FW pages: ID, CRC or ECC Error ! Sense 0x%02X, ASC 0x%02X, ASCQ "
                              "0x%02X",
                              key, asc, ascq);
                    mUpdateResult = eUpdateError11;
                    result = eUpdateError11;
                } else if (key == 5 && asc == 0x24 && ascq == 0) {
                    HBVERBOSE("Error while download FW pages: Error within the passthrough command (page numbers?)! "
                              "Sense 0x%02X, ASC 0x%02X, ASCQ 0x%02X",
                              key, asc, ascq);
                    mUpdateResult = eUpdateError15;
                    result = eUpdateError15;
                } else {
                    HBVERBOSE("Warning while download FW pages: Sense code received is unknown! Sense 0x%02X, ASC "
                              "0x%02X, ASCQ 0x%02X",
                              key, asc, ascq);
                    mUpdateResult = eUpdateError7;
                    result = eUpdateError7;
                }
            } else {
                HBVERBOSE("Error while download FW pages: Error sending pass through!");
                mUpdateResult = eUpdateError3;
                result = eUpdateError3;
            }
        } else {
            HBVERBOSE("Error while download FW pages: Unable to allocate update data buffer of %d bytes!", pageSize);
            mUpdateResult = eUpdateError12;
            result = eUpdateError12;
        }
    }
    HBVERBOSE("Firmware upload ended with result 0x%X (%d)", result, result);
    return result;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDrivePhilipsM5::updateDriveFirmware(
    const CHBMediaDriveAtapiDevice &atapiDevice, const CHBMediaDriveString &fileName, const unsigned int fileCRC,
    const CHBMediaDriveCRC::CRCTypes type)
{
    unsigned int fileSize = 0;
    unsigned int pageSize = 0;
    unsigned int pageCount = 0;
    mUpdateResult = eUpdateRunning;
    EHBDriveFirmwareUpdateResult result = eUpdateRunning;
    mUpdateProgress = 0;
    HBVERBOSE("PLDS DVD-M5 firmware update requested (Update Flash Command)");
    if (isUpdatePossible(fileSize, pageSize, pageCount) == true) {
        CHBMediaDriveFile file;
        if (file.open(fileName.c_str(), CHBMediaDriveFile::eRead) == true) {
            unsigned char *buffer = 0;
            unsigned int bufferSize = file.getSize();
            if (bufferSize <= 0x3bfff) {
                buffer = (unsigned char *)malloc(bufferSize);
            } else {
                HBVERBOSE("Firmware file size not plausible (>240KB)");
                mUpdateResult = eUpdateError8;
                result = eUpdateError8;
            }
            if (buffer != 0) {
                if (bufferSize == loadFirmwareFile(file, buffer, bufferSize)) {
                    CHBMediaDriveCRC linearCRC(CHBMediaDriveCRC::eSum);
                    CHBMediaDriveCRC rotatedCRC(CHBMediaDriveCRC::eRightRotatedSum);
                    SHBFirmwareUpdatePage linearPage = {fileSize, &linearCRC};
                    SHBFirmwareUpdatePage rotatedPage = {fileSize, &rotatedCRC};
                    if (checkFileCRCAndCalcDriveCRC(buffer + 0x24, fileSize, fileCRC, type, &linearPage, 0) == true) {
                        if (checkFileCRCAndCalcDriveCRC(buffer + 0x24, fileSize, fileCRC, type, &rotatedPage, 0) == true) {
                            HBVERBOSE("PLDS M5 linear/rotaded chksum ok: 0x%4.4X/0x%4.4X (infile: 0x%X,%X/0x%X,%X)",
                                      linearPage.pCRC->getCRC(), rotatedPage.pCRC->getCRC(), buffer[0x30025],
                                      buffer[0x30024], buffer[0x30027], buffer[0x30026]);
                            result = uploadPagesTrackUpdPrgress(result, buffer + 0x24, fileSize, pageSize, pageCount,
                                                                linearPage.pCRC->getCRC(),
                                                                rotatedPage.pCRC->getCRC());
                        } else {
                            HBVERBOSE("Error during drive update: rotated CRC of the firmware data is not valid "
                                      "(0x%2.2X%2.2X)",
                                      buffer[0x30027], buffer[0x30026]);
                            mUpdateResult = eUpdateError11;
                            result = eUpdateError11;
                        }
                    } else {
                        HBVERBOSE("Error during drive update: linear CRC of the firmware data is not valid "
                                  "(0x%2.2X%2.2X)",
                                  buffer[0x30025], buffer[0x30024]);
                        mUpdateResult = eUpdateError11;
                        result = eUpdateError11;
                    }
                } else {
                    HBVERBOSE("Error during drive update: File read error!");
                    mUpdateResult = eUpdateError10;
                    result = eUpdateError10;
                }
                free(buffer);
            } else {
                HBVERBOSE("Error during drive update: Unable to allocate update data buffer of %d bytes!",
                          bufferSize);
                mUpdateResult = eUpdateError12;
                result = eUpdateError12;
            }
        } else {
            HBVERBOSE("Error opening the firmware file \"%s\"! -> %s", fileName.c_str(), strerror(errno));
            mUpdateResult = eUpdateError4;
            result = eUpdateError4;
        }
    } else {
        HBVERBOSE("Error during drive update: Firmware of the drive is too old!");
        result = eUpdateError9;
        mUpdateResult = eUpdateError9;
        setUpdateProgress(-1);
    }
    return result;
}

int CHBMediaDrivePhilipsM5::getMediaBCAcode(short &code, unsigned char *data)
{
    static const unsigned short bcaSize = 0xc0;
    int ret = 0;
    HBVERBOSE("ysr - PLDS M5 get bca code");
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
                    code = length > code ? code : length;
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

CHBMediaDriveIdStrings CHBMediaDrivePhilipsM5::msDriveIdStrings[1] = {
    CHBMediaDriveIdStrings(CHBMediaDriveString("PLDS AUT"), CHBMediaDriveString("DVD-M5   R"))};
