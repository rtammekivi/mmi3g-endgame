#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "CHBMediaDrivePanaYGFD63790.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveFile.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveInquiryInfo.h"
#include "CHBMediaDrivePassThrough.h"
#include "CHBMediaDriveSenseData.h"
#include "CHBMediaDriveString.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDrivePanaYGFD63790::CHBMediaDrivePanaYGFD63790(const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveSpecificImpl(eUpdateFinished, msDriveIdStrings, 1, atapiDevice)
{
}

CHBMediaDrivePanaYGFD63790::~CHBMediaDrivePanaYGFD63790()
{
}

int CHBMediaDrivePanaYGFD63790::getDriveTemperature(short &temperature)
{
    int ret;
    CHBMediaDriveSenseData senseData(20);
    if (mAtapiDevice.getSenseData(senseData) == 0) {
        temperature = senseData.getAdditionalData()[0] * 10;
        ret = 1;
    } else {
        ret = 0;
        HBVERBOSE("CHBMediaDrivePanaYGFD63790 = Temperature Value error");
    }
    return ret;
}

int CHBMediaDrivePanaYGFD63790::getDriveTemperatureStatus()
{
    int ret = -1;
    CHBMediaDriveSenseData senseData(20);
    if (mAtapiDevice.getSenseData(senseData) == 0) {
        switch (senseData.getAdditionalData()[1]) {
        case 0:
            break;
        case 1:
            ret = 0;
            break;
        case 2:
            ret = 1;
            HBVERBOSE("CHBMediaDrivePanaYGFD63790 = TemperatureState high");
            break;
        default:
            ret = -1;
            break;
        }
    } else {
        HBVERBOSE("CHBMediaDrivePanaYGFD63790 = TemperatureState Error");
    }
    return ret;
}

int CHBMediaDrivePanaYGFD63790::setDriveSpeed(const EHBDriveSpeeds &speed)
{
    int cdRet = 0;
    int dvdRet = 0;
    CHBMediaDriveSenseData senseData;
    CHBMediaDrivePassThrough cdSpeed(senseData.getSize());
    cdSpeed.setCommand(0xbb);
    cdSpeed.setCdbValue(2, speed == eSpeedHigh ? 0xff : 0);
    cdSpeed.setCdbValue(3, speed == eSpeedHigh ? 0xff : 0);
    if (mAtapiDevice.sendMediaPassThrough(cdSpeed) == 0) {
        senseData.setData(cdSpeed.getSenseData(), cdSpeed.getSenseSize());
        cdRet = senseData.isValid() == false ? 1 : -3;
        HBVERBOSE("%d = setDriveSpeed(%s)", cdRet, speed == eSpeedHigh ? "HIGH_CD" : "NORMAL_CD");
    }
    CHBMediaDrivePassThrough dvdSpeed(senseData.getSize());
    dvdSpeed.setCommand(0xf2);
    dvdSpeed.setCdbValue(3, speed == eSpeedHigh ? 4 : 2);
    if (mAtapiDevice.sendMediaPassThrough(dvdSpeed) == 0) {
        senseData.setData(dvdSpeed.getSenseData(), dvdSpeed.getSenseSize());
        dvdRet = senseData.isValid() == false ? 1 : -3;
        HBVERBOSE("%d = setDriveSpeed(%s)", dvdRet, speed == eSpeedHigh ? "HIGH" : "NORMAL");
    }
    if (cdRet == 1 && dvdRet == 1)
        return 1;
    return cdRet > dvdRet ? dvdRet : cdRet;
}

int CHBMediaDrivePanaYGFD63790::getCurrentSlot(unsigned char &slot)
{
    int ret = 0;
    slot = 0;
    if (getMechanicalStatus(0, &slot, 0, 0) == 1)
        ret = 1;
    return ret;
}

int CHBMediaDrivePanaYGFD63790::setActiveSlot(const unsigned char slot, const EHBSetActiveSlotCommand command)
{
    int ret = 0;
    CHBMediaDriveSenseData senseData;
    CHBMediaDrivePassThrough passThrough(senseData.getSize());
    switch (command) {
    case 0:
        passThrough.setCommand(0xa6);
        passThrough.setCdbValue(1, 1);
        passThrough.setCdbValue(4, 0);
        passThrough.setCdbValue(8, slot);
        break;
    case 1:
        passThrough.setCommand(0xa6);
        passThrough.setCdbValue(1, 1);
        passThrough.setCdbValue(4, 2);
        passThrough.setCdbValue(8, slot);
        break;
    case 2:
        passThrough.setCommand(0x1b);
        passThrough.setCdbValue(1, 1);
        passThrough.setCdbValue(4, 3);
        break;
    case 3:
        passThrough.setCommand(0xa6);
        passThrough.setCdbValue(1, 1);
        passThrough.setCdbValue(4, 2);
        passThrough.setCdbValue(8, slot);
        break;
    case 4:
        passThrough.setCommand(0xa6);
        passThrough.setCdbValue(1, 1);
        passThrough.setCdbValue(4, 3);
        passThrough.setCdbValue(8, slot);
        break;
    default:
        ret = -3;
        break;
    }
    if (ret != -3) {
        if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
            senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
            if (senseData.isValid() == false)
                ret = 1;
        }
    }
    return ret;
}

int CHBMediaDrivePanaYGFD63790::isDriveCompletelyEmpty(unsigned int &discCount)
{
    int ret = -1;
    discCount = 0;
    CHBMediaDriveSenseData senseData;
    CHBMediaDrivePassThrough passThrough(senseData.getSize(), 4);
    passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
    passThrough.setCommand(0xf4);
    passThrough.setCdbValue(8, 4);
    if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
        senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
        if (senseData.isValid() == false) {
            if (passThrough.getData()[2] == '?') {
                unsigned char discs = passThrough.getData()[3];
                discCount = discs;
                ret = discs == 0;
            }
        }
    }
    return ret;
}

int CHBMediaDrivePanaYGFD63790::getLoaderState()
{
    int ret = 0x40;
    unsigned char status;
    if (getMechanicalStatus(&status, 0, 0, 0) == 1) {
        switch (status) {
        case 0x00:
            ret = 0x41;
            break;
        case 0x01:
        case 0x40:
            ret = 0x44;
            break;
        case 0x70:
            ret = 0x42;
            break;
        case 0x71:
            ret = 0x46;
            break;
        case 0x74:
            ret = 0x47;
            break;
        case 0x75:
            ret = 0x43;
            break;
        case 0x82:
            ret = 0x45;
            break;
        default:
            ret = 0x40;
            break;
        }
    }
    return ret;
}

void CHBMediaDrivePanaYGFD63790::setAutoSpindleOffTimeout(const unsigned short timeout)
{
    unsigned short value = timeout / 10;
    unsigned char key;
    unsigned char asc;
    do {
        CHBMediaDriveSenseData senseData;
        CHBMediaDrivePassThrough passThrough(senseData.getSize(), 0);
        passThrough.setCommand(0xf3);
        passThrough.setCdbValue(1, 1);
        passThrough.setCdbValue(2, value >> 8);
        passThrough.setCdbValue(3, value);
        if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
            senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
            key = senseData.getSenseKey();
            asc = senseData.getAdditionalSenseCode();
            HBVERBOSE("DVD changer: set auto spindle off timeout=%d ! sens=0x%02X ASC=0x%02X ASCQ=0x%02X", timeout,
                      key, asc, senseData.getAdditionalSenseCodeQualifier());
        } else {
            HBVERBOSE("Error while setting the auto spindle off time of the DVD changer!!!");
            key = 0;
            asc = 0;
        }
    } while (key == 6 && asc == 0x29);
}

void CHBMediaDrivePanaYGFD63790::initDrive()
{
    setAutoSpindleOffTimeout(30000);
}

void CHBMediaDrivePanaYGFD63790::getUpdateCommandAndOptionCode(const CHBMediaDriveInquiryInfo &inquiryInfo,
                                                               unsigned char &command, unsigned char &option) const
{
    double version = atof(inquiryInfo.getRevisionLevel().c_str());
    HBVERBOSE("Current version of changer firmware: %f", version);
    if (version == 0.71) {
        command = 0xfb;
        option = 0;
    } else if (version == 0.74) {
        command = 0xf7;
        option = 0;
    } else if (version > 0.74) {
        command = 0xf7;
        option = 0x80;
    } else {
        command = 0;
        option = 0;
    }
    HBVERBOSE("Update command: 0x%02X, option code: 0x%02X", command, option);
}

bool CHBMediaDrivePanaYGFD63790::updateWithOldMechanism(const CHBMediaDriveAtapiDevice &atapiDevice)
{
    mUpdateProgress = 0;
    bool ret = false;
    HBVERBOSE("Starting update of the DVD changer (old style)...");
    CHBMediaDrivePassThrough info(0, 0x32);
    info.setCommand(0xf1);
    info.setDirection(CHBMediaDrivePassThrough::eDirIn);
    info.setCdbValue(7, 0);
    info.setCdbValue(8, 0x32);
    if (mAtapiDevice.sendMediaPassThrough(info) == 0) {
        CHBMediaDriveString fileVersion((const char *)info.getData(), 0x1c, 4);
        double version = atof(fileVersion.c_str());
        CHBMediaDriveString driveVersion((const char *)info.getData(), 0x20, 4);
        HBVERBOSE("Received drive update info! (file: %01.2f; drive: %s)", version, driveVersion.c_str());
        if (version != 0) {
            if (version >= 0.71f) {
                CHBMediaDriveSenseData senseData;
                CHBMediaDrivePassThrough update(senseData.getSize());
                update.setCommand(0xfd);
                if (mAtapiDevice.sendMediaPassThrough(update) == 0) {
                    senseData.setData(update.getSenseData(), update.getSenseSize());
                    unsigned char key = senseData.getSenseKey();
                    unsigned char asc = senseData.getAdditionalSenseCode();
                    unsigned char ascq = senseData.getAdditionalSenseCodeQualifier();
                    ret = key == 0 && asc == 0 && ascq == 0;
                    if (ret == true) {
                        mUpdateProgress = 100;
                        HBVERBOSE("Old update procedure finished successfully!!!");
                    } else {
                        HBVERBOSE("Old update procedure failed!!! (sense: 0x%02X; asc: 0x%02X; ascq: 0x%02X",
                                  senseData.getSenseKey(), senseData.getAdditionalSenseCode(),
                                  senseData.getAdditionalSenseCodeQualifier());
                    }
                } else {
                    HBVERBOSE("ATAPI error while sending the update command to the DVD changer!");
                }
            } else {
                HBVERBOSE("The update version for the old mechanism is still too old!");
            }
        } else {
            HBVERBOSE("There is no file for the old update mechanism available!");
        }
    } else {
        HBVERBOSE("Error while trying to get DVD changer update version!");
    }
    setUpdateProgress(-1);
    return ret;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDrivePanaYGFD63790::updateWithNewMechanism(
    const CHBMediaDriveAtapiDevice &atapiDevice, const CHBMediaDriveInquiryInfo &inquiryInfo,
    const CHBMediaDriveString &fileName, unsigned int fileCRC, CHBMediaDriveCRC::CRCTypes type,
    const unsigned int pageSize)
{
    static const unsigned int maxRetries = 2;
    mUpdateResult = eUpdateRunning;
    EHBDriveFirmwareUpdateResult ret = eUpdateRunning;
    mUpdateProgress = 0;
    CHBMediaDriveFile file;
    if (pageSize == 0)
        ret = eUpdateRunning;
    bool opened = file.open(fileName.c_str(), CHBMediaDriveFile::eRead);
    if (opened == true) {
        unsigned char command = 0;
        unsigned char option = 0;
        getUpdateCommandAndOptionCode(inquiryInfo, command, option);
        if (command != 0) {
            HBVERBOSE("Command ID used for the update: 0x%02X, option code: 0x%02X", command, option);
            unsigned int pageCount;
            unsigned int pageBytes = pageSize << 10;
            CHBMediaDriveCRC crc1(CHBMediaDriveCRC::eSum);
            CHBMediaDriveCRC crc2(CHBMediaDriveCRC::eSum);
            CHBMediaDriveCRC crc3(CHBMediaDriveCRC::eSum);
            CHBMediaDriveCRC crc4(CHBMediaDriveCRC::eSum);
            CHBMediaDriveCRC crc5(CHBMediaDriveCRC::eSum);
            CHBMediaDriveCRC crc6(CHBMediaDriveCRC::eSum);
            CHBMediaDriveCRC crc7(CHBMediaDriveCRC::eSum);
            SHBFirmwareUpdatePage pages[7] = {{pageBytes, &crc1}, {pageBytes, &crc2}, {pageBytes, &crc3},
                                              {pageBytes, &crc4}, {pageBytes, &crc5}, {pageBytes, &crc6},
                                              {pageBytes, &crc7}};
            pageCount = pageSize == 64 ? 3 : 7;
            unsigned int bufferSize = pageCount * pageBytes;
            HBVERBOSE("PageSize: %d, PageNumbers: %d, Buffersize: %d", pageBytes, pageCount, bufferSize);
            unsigned char *buffer = (unsigned char *)malloc(bufferSize);
            if (buffer != 0) {
                if (bufferSize == loadFirmwareFile(file, buffer, bufferSize)) {
                    if (checkFileCRCAndCalcDriveCRC(buffer, bufferSize, fileCRC, type, pages, pageCount) == true) {
                        unsigned int progressStep = (pageCount + 99) / pageCount;
                        unsigned char page = 0;
                        unsigned int retries = 0;
                        while (ret == eUpdateRunning && pageCount > page) {
                            CHBMediaDriveSenseData senseData;
                            CHBMediaDrivePassThrough passThrough(senseData.getSize(), pageBytes);
                            passThrough.setCommand(command);
                            passThrough.setDirection(CHBMediaDrivePassThrough::eDirOut);
                            unsigned char *data = passThrough.getData();
                            if (data != 0) {
                                memcpy(data, buffer + page * pageBytes, pageBytes);
                                unsigned short crc = pages[page].pCRC->getCRC();
                                passThrough.setCdbValue(1, crc >> 8);
                                passThrough.setCdbValue(2, crc);
                                passThrough.setCdbValue(5, page);
                                passThrough.setCdbValue(6, option);
                                if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
                                    senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
                                    unsigned char key = senseData.getSenseKey();
                                    unsigned char asc = senseData.getAdditionalSenseCode();
                                    unsigned char ascq = senseData.getAdditionalSenseCodeQualifier();
                                    HBVERBOSE("Data transfer of page %d finished! Sense 0x%02X, ASC 0x%02X, "
                                              "ASCQ 0x%02X",
                                              page, key, asc, ascq);
                                    if (key == 4 && asc == 0xfe && ascq == 1) {
                                        HBVERBOSE("Error during drive update: Check sum error in send firmware "
                                                  "data on drive!");
                                        mUpdateResult = eUpdateError8;
                                        ret = eUpdateError8;
                                    } else if (key == 5 && asc == 0x31 && ascq == 2) {
                                        HBVERBOSE("Error during drive update: This version of the firmware is "
                                                  "allready installed!");
                                        mUpdateResult = eUpdateError6;
                                        ret = eUpdateError6;
                                    } else if (key == 5 && asc == 0x2c && ascq == 0) {
                                        HBVERBOSE("Error during drive update: Drive operation in progress during "
                                                  "firmware update!");
                                        mUpdateResult = eUpdateError13;
                                        ret = eUpdateError13;
                                    } else if (key == 5 && asc == 0x31 && ascq == 1) {
                                        HBVERBOSE("Error during drive update: Firmware data does not match to the "
                                                  "drive update!");
                                        mUpdateResult = eUpdateError14;
                                        ret = eUpdateError14;
                                    } else if (key == 5 && asc == 0x26 && ascq == 0) {
                                        HBVERBOSE("Error during drive update: Error within the passthrough "
                                                  "command! Sense 0x%02X, ASC 0x%02X, ASCQ 0x%02X",
                                                  key, asc, ascq);
                                        mUpdateResult = eUpdateError15;
                                        ret = eUpdateError15;
                                    } else if (key == 6 && asc == 0x3f && ascq == 0x10) {
                                        HBVERBOSE("Error during drive update: Drive tells update failed! (Reason ?) "
                                                  "Sense 0x%02X, ASC 0x%02X, ASCQ 0x%02X",
                                                  key, asc, ascq);
                                        mUpdateResult = eUpdateError16;
                                        ret = eUpdateError16;
                                    } else if (key == 4 && asc == 0xfe && ascq == 2) {
                                        HBVERBOSE("Error during drive update: Drive tells update failed! (Reason ?) "
                                                  "Sense 0x%02X, ASC 0x%02X, ASCQ 0x%02X",
                                                  key, asc, ascq);
                                        if (retries < maxRetries) {
                                            HBVERBOSE("Error during drive update: Try to send update command again! "
                                                      "(n retry: %d; max retires: %d)",
                                                      retries, maxRetries);
                                            retries++;
                                        } else {
                                            HBVERBOSE("Error during drive update: Even after %d retries the update "
                                                      "command failed! Stop trying!");
                                            mUpdateResult = eUpdateError16;
                                            ret = eUpdateError16;
                                        }
                                    } else if (key == 0 && asc == 0 && ascq == 0) {
                                        page++;
                                        setUpdateProgress(page * progressStep);
                                        retries = 0;
                                    } else {
                                        HBVERBOSE("Error during drive update: Sense code received is error or "
                                                  "unknown! Sense 0x%02X, ASC 0x%02X, ASCQ 0x%02X",
                                                  key, asc, ascq);
                                        mUpdateResult = eUpdateError7;
                                        ret = eUpdateError7;
                                    }
                                } else {
                                    HBVERBOSE("Error during drive update: Error sending pass through!");
                                    mUpdateResult = eUpdateError3;
                                    ret = eUpdateError3;
                                }
                            } else {
                                HBVERBOSE(
                                    "Error during drive update: Unable to allocate update data buffer of %d bytes!",
                                    pageBytes);
                                mUpdateResult = eUpdateError12;
                                ret = eUpdateError12;
                            }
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
                free(buffer);
            } else {
                HBVERBOSE("Error during drive update: Unable to allocate update data buffer of %d bytes!",
                          bufferSize);
                mUpdateResult = eUpdateError12;
                ret = eUpdateError12;
            }
        } else {
            HBVERBOSE("The current version of the drive is too old!");
            mUpdateResult = eUpdateError9;
            ret = eUpdateError9;
        }
        if (ret == eUpdateRunning) {
            HBVERBOSE("Update of DVD changer finished successfully!!!");
            mUpdateResult = eUpdateFinished;
            ret = eUpdateFinished;
        }
    } else {
        HBVERBOSE("Error opening the firmware file \"%s\"! -> %s", fileName.c_str(), strerror(errno));
        mUpdateResult = eUpdateError4;
        ret = eUpdateError4;
    }
    setUpdateProgress(-1);
    return ret;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDrivePanaYGFD63790::updateDriveFirmware(
    const CHBMediaDriveAtapiDevice &atapiDevice, const CHBMediaDriveString &fileName, const unsigned int fileCRC,
    const CHBMediaDriveCRC::CRCTypes type)
{
    EHBDriveFirmwareUpdateResult ret;
    mUpdateResult = eUpdateRunning;
    CHBMediaDriveInquiryInfo inquiryInfo;
    if (mAtapiDevice.getInquiryInfo(inquiryInfo) == 0) {
        if (atof(inquiryInfo.getRevisionLevel().c_str()) >= 0.71f) {
            double newVersion = atof(inquiryInfo.getRevisionLevel().c_str());
            if (newVersion >= 1.13f)
                ret = updateWithNewMechanism(atapiDevice, inquiryInfo, fileName, fileCRC, type, 32);
            else
                ret = updateWithNewMechanism(atapiDevice, inquiryInfo, fileName, fileCRC, type, 64);
        } else {
            HBVERBOSE("Updating DVD-Changer with old mechanism");
            if (updateWithOldMechanism(atapiDevice) == false) {
                HBVERBOSE("Update with old mechanism failed");
                mUpdateResult = eUpdateError9;
                ret = eUpdateError9;
            } else {
                HBVERBOSE("Update with old mechanism succeed, run also update with new mechanism");
                ret = updateWithNewMechanism(atapiDevice, inquiryInfo, fileName, fileCRC, type, 64);
            }
        }
    } else {
        mUpdateResult = eUpdateError3;
        ret = eUpdateError3;
    }
    return ret;
}

bool CHBMediaDrivePanaYGFD63790::checkSlotBitsAtMechanismState(unsigned char &slotBits)
{
    bool ret = true;
    unsigned char state = 0;
    if (getMechanicalStatus(0, 0, &state, &slotBits) == 1)
        ret = state == '?';
    return ret;
}

void CHBMediaDrivePanaYGFD63790::executeInitialDriveAction()
{
    CHBMediaDriveSenseData senseData;
    CHBMediaDrivePassThrough passThrough(senseData.getSize());
    passThrough.setCommand(0xa6);
    passThrough.setCdbValue(1, 1);
    passThrough.setCdbValue(4, 0xf);
    passThrough.setCdbValue(8, 1);
    if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
        senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
        if (senseData.isValid() == false) {
            bool ok = false;
            unsigned char retries = 20;
            HBVERBOSE("Init action started with %d retries...", retries);
            sleep(5000);
            do {
                sleep(250);
                retries--;
                CHBMediaDriveSenseData statusSense;
                CHBMediaDrivePassThrough status(statusSense.getSize(), 4);
                status.setDirection(CHBMediaDrivePassThrough::eDirIn);
                status.setCommand(0xf4);
                status.setCdbValue(8, 4);
                if (mAtapiDevice.sendMediaPassThrough(status) == 0) {
                    statusSense.setData(status.getSenseData(), status.getSenseSize());
                    if (statusSense.isValid() == false)
                        ok = status.getData()[2] == '?';
                } else {
                    HBVERBOSE("Check failed cause sendMediaPassThrough failed (retries left %d)", retries);
                }
            } while ((ok == false) & (retries != 0));
            bool selected = setActiveSlot(1, (EHBSetActiveSlotCommand)1) == 1;
            HBVERBOSE("Init action %s (retries left %d) slot %s.", ok ? "successful" : "failed", retries,
                      selected ? "selected" : "failed");
        } else {
            HBVERBOSE("Init action failed! sens=0x%02X ASC=0x%02X ASCQ=0x%02X", senseData.getSenseKey(),
                      senseData.getAdditionalSenseCode(), senseData.getAdditionalSenseCodeQualifier());
        }
    } else {
        HBVERBOSE("Init action failed cause passThrough failed");
    }
}

int CHBMediaDrivePanaYGFD63790::getMediaBCAcode(short &code, unsigned char *data)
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
                short length = (passThrough.getData()[0] << 8) + passThrough.getData()[1] - 2;
                HBVERBOSE("[%d]%d bytes [0x%X,0x%X,...] Changer BCA code received [SC%02X;ASC%02X;ASCQ%02X]",
                          length + 2, length, passThrough.getData()[4], passThrough.getData()[5], key, asc, ascq);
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

int CHBMediaDrivePanaYGFD63790::getMechanicalStatus(unsigned char *const status1, unsigned char *const status2,
                                                    unsigned char *const status3, unsigned char *const status4)
{
    static const unsigned short statusSize = 4;
    int ret = 0;
    unsigned int retries = 1;
    bool retry = true;
    do {
        if (retries % 10 == 0)
            HBVERBOSE("Warning: Needed %d retries to get the mechanism status of the Pana YGFD63790 changer!",
                      retries);
        retries++;
        CHBMediaDriveSenseData senseData;
        CHBMediaDrivePassThrough passThrough(senseData.getSize(), statusSize);
        passThrough.setDirection(CHBMediaDrivePassThrough::eDirIn);
        passThrough.setCommand(0xf4);
        passThrough.setCdbValue(7, 0);
        passThrough.setCdbValue(8, statusSize);
        if (mAtapiDevice.sendMediaPassThrough(passThrough) == 0) {
            senseData.setData(passThrough.getSenseData(), passThrough.getSenseSize());
            unsigned char key = senseData.getSenseKey();
            unsigned char asc = senseData.getAdditionalSenseCode();
            unsigned char ascq = senseData.getAdditionalSenseCodeQualifier();
            if (key == 0 && asc == 0 && ascq == 0) {
                if (status1 != 0)
                    *status1 = passThrough.getData()[0];
                if (status2 != 0)
                    *status2 = passThrough.getData()[1];
                if (status3 != 0)
                    *status3 = passThrough.getData()[2];
                if (status4 != 0)
                    *status4 = passThrough.getData()[3];
                retry = false;
                ret = 1;
            } else if (key == 6 && asc == 0x28 && ascq == 0) {
            } else {
                HBVERBOSE("Error: Unable to get the mechanical status! SC: %02X; ASC: %02X; ASCQ: %02X", key, asc,
                          ascq);
                retry = false;
            }
        } else {
            HBVERBOSE("Error: Unable to send pass through to get the mechanical status from driver!");
            retry = false;
        }
    } while (retry == true);
    return ret;
}

CHBMediaDriveIdStrings CHBMediaDrivePanaYGFD63790::msDriveIdStrings[1] = {
    CHBMediaDriveIdStrings(CHBMediaDriveString("MATSHITA"), CHBMediaDriveString("DVD-ROMYGFD63790"))};
