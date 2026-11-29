#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/cpt.h>
#include <sys/dcmd_cam.h>
#include "CAtaDrvUpd.h"
#include "CHBMediaDrive.h"
#include "CHBMediaDriveFTenDV0115.h"
#include "CHBMediaDriveFTenDV04.h"
#include "CHBMediaDriveFTenDV05.h"
#include "CHBMediaDriveFTenDV05B3.h"
#include "CHBMediaDriveFTenDV05B3F.h"
#include "CHBMediaDriveFTenDV05FT2.h"
#include "CHBMediaDrivePanaYGFD13290.h"
#include "CHBMediaDrivePanaYGFD63790.h"
#include "CHBMediaDrivePhilipsM5.h"
#include "CHBMediaDriveVerboseOutput.h"
#include "NDrvUpd.h"

static NDrvUpd::tAtaCmdStates sAtaCmdState;

CAtaDrvUpd::CAtaDrvUpd()
{
    NDrvUpd::initStaticDrvUpdElements();
    sAtaCmdState = NDrvUpd::eAtaCmdIdle;
}

CAtaDrvUpd::~CAtaDrvUpd()
{
}

static int attachDrive(const char *deviceName, const char *updateDeviceName)
{
    int result;
    pthread_attr_t attr;
    pthread_t thread;

    static CHBMediaDrive mediaDrive((CHBMediaDriveString(deviceName)), CHBMediaDriveString(updateDeviceName));
    static CHBMediaDrivePanaYGFD13290 panaYGFD13290(mediaDrive.mAtapiDevice);
    static CHBMediaDrivePanaYGFD63790 panaYGFD63790(mediaDrive.mAtapiDevice);
    static CHBMediaDriveFTenDV0115 fTenDV0115(mediaDrive.mAtapiDevice);
    static CHBMediaDriveFTenDV04 fTenDV04(mediaDrive.mAtapiDevice);
    static CHBMediaDriveFTenDV05 fTenDV05(mediaDrive.mAtapiDevice);
    static CHBMediaDriveFTenDV05B3 fTenDV05B3(mediaDrive.mAtapiDevice);
    static CHBMediaDriveFTenDV05B3F fTenDV05B3F(mediaDrive.mAtapiDevice);
    static CHBMediaDriveFTenDV05FT2 fTenDV05FT2(mediaDrive.mAtapiDevice);
    static CHBMediaDrivePhilipsM5 philipsM5(mediaDrive.mAtapiDevice);

    NDrvUpd::setMediaDrivePointer(&mediaDrive);
    CHBMediaDriveVerboseOutput::getInstance().setUseSLog(true);
    CHBMediaDriveVerboseOutput::getInstance().setEnabled(true);
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&thread, &attr, CAtaDrvUpd::AtaCmdThread, 0) != 0) {
        CHBMediaDriveVerboseOutput::getInstance().printF("%s: ERROR: No Atapi Cmd Thread !", "srv-drvflash");
        printf("%s: ERROR: No Atapi Cmd Thread !\n", "srv-drvflash");
        result = 1;
    } else if (NDrvUpd::aquireMediaDrivePointer() == 0) {
        CHBMediaDriveVerboseOutput::getInstance().printF("%s: ERROR: No mediadrive available !", "srv-drvflash");
        printf("%s: ERROR: No mediadrive available !\n", "srv-drvflash");
        result = 1;
    } else if (NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.isAvailable() != false) {
        if (NDrvUpd::aquireMediaDrivePointer()->identifyConnectedDrive() != false) {
            if (NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId().c_str() != 0) {
                int index = fTenDV04.checkDevice(NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                                 NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                if (index == -1) {
                    index = fTenDV05.checkDevice(NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                                 NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                    if (index == -1) {
                        index = fTenDV05B3.checkDevice(
                            NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                            NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                        if (index == -1) {
                            index = fTenDV05B3F.checkDevice(
                                NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                            if (index == -1) {
                                index = fTenDV05FT2.checkDevice(
                                    NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                    NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                                if (index == -1) {
                                    index = fTenDV0115.checkDevice(
                                        NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                        NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                                    if (index == -1) {
                                        index = panaYGFD13290.checkDevice(
                                            NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                            NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                                        if (index == -1) {
                                            index = panaYGFD63790.checkDevice(
                                                NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                                NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                                            if (index == -1) {
                                                index = philipsM5.checkDevice(
                                                    NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getVendorId(),
                                                    NDrvUpd::aquireMediaDrivePointer()->mInquiryInfo.getProductId());
                                                if (index == -1) {
                                                    CHBMediaDriveVerboseOutput::getInstance().printF(
                                                        "%s: ERROR: Unknown Drive !", "srv-drvflash");
                                                    printf("%s: ERROR: Unknown Drive !\n", "srv-drvflash");
                                                    return 1;
                                                }
                                                NDrvUpd::setDdrvUpdFirmwareOk(-42);
                                                NDrvUpd::aquireMediaDrivePointer()->mpImpl = &philipsM5;
                                                CAtaDrvUpd::initDVDSingleSlotDrive();
                                            } else {
                                                NDrvUpd::setDdrvUpdFirmwareOk(-37);
                                                NDrvUpd::aquireMediaDrivePointer()->mpImpl = &panaYGFD63790;
                                                CAtaDrvUpd::initDVDChangerDrive();
                                            }
                                        } else {
                                            NDrvUpd::setDdrvUpdFirmwareOk(-38);
                                            NDrvUpd::aquireMediaDrivePointer()->mpImpl = &panaYGFD13290;
                                            CAtaDrvUpd::initDVDChangerDrive();
                                        }
                                    } else {
                                        NDrvUpd::setDdrvUpdFirmwareOk(-47);
                                        NDrvUpd::aquireMediaDrivePointer()->mpImpl = &fTenDV0115;
                                        CAtaDrvUpd::initDVDSingleSlotDrive();
                                    }
                                } else {
                                    NDrvUpd::setDdrvUpdFirmwareOk(-39);
                                    NDrvUpd::aquireMediaDrivePointer()->mpImpl = &fTenDV05FT2;
                                    CAtaDrvUpd::initDVDSingleSlotDrive();
                                }
                            } else {
                                NDrvUpd::setDdrvUpdFirmwareOk(-40);
                                NDrvUpd::aquireMediaDrivePointer()->mpImpl = &fTenDV05B3F;
                                CAtaDrvUpd::initDVDSingleSlotDrive();
                            }
                        } else {
                            NDrvUpd::setDdrvUpdFirmwareOk(-41);
                            NDrvUpd::aquireMediaDrivePointer()->mpImpl = &fTenDV05B3;
                            CAtaDrvUpd::initDVDSingleSlotDrive();
                        }
                    } else {
                        NDrvUpd::setDdrvUpdFirmwareOk(-43);
                        NDrvUpd::aquireMediaDrivePointer()->mpImpl = &fTenDV05;
                        CAtaDrvUpd::initDVDSingleSlotDrive();
                    }
                } else {
                    NDrvUpd::setDdrvUpdFirmwareOk(index - 46);
                    NDrvUpd::aquireMediaDrivePointer()->mpImpl = &fTenDV04;
                    CAtaDrvUpd::initDVDSingleSlotDrive();
                }
            }
            unsigned int driveType = NDrvUpd::aquireDdrvUpdFirmwareOk() & 0xff;
            CHBMediaDriveVerboseOutput::getInstance().printF("%s: Identified DriveType= 0x%X ", "srv-drvflash",
                                                             driveType);
            printf("%s: Identified DriveType= 0x%X \n", "srv-drvflash", driveType);
            NDrvUpd::aquireMediaDrivePointer()->initDrive();
            pthread_attr_init(&attr);
            pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
            int error = pthread_create(&thread, &attr, CAtaDrvUpd::ReadStatesThread, 0);
            result = 0;
            if (error != 0) {
                CHBMediaDriveVerboseOutput::getInstance().printF("%s: ERROR: No ReadThread !", "srv-drvflash");
                printf("%s: ERROR: No ReadThread !\n", "srv-drvflash");
                result = 1;
            }
        } else {
            CHBMediaDriveVerboseOutput::getInstance().printF("%s: ERROR: No vendor ID and product ID received!!",
                                                             "srv-drvflash");
            printf("%s: ERROR: No vendor ID and product ID received!!\n", "srv-drvflash");
            result = 1;
        }
    } else {
        CHBMediaDriveVerboseOutput::getInstance().printF("%s: ERROR: No Drive available !", "srv-drvflash");
        printf("%s: ERROR: No Drive available !\n", "srv-drvflash");
        result = 1;
    }
    return result;
}

void CAtaDrvUpd::initDVDSingleSlotDrive()
{
    unsigned int discCount = 0;
    NDrvUpd::setCurrSlotNum(1);
    NDrvUpd::aquireMediaDrivePointer()->isDriveCompletelyEmpty(discCount);
    NDrvUpd::setAvailableDiscs(discCount);
}

void CAtaDrvUpd::initDVDChangerDrive()
{
    unsigned char slotBits;
    unsigned char mechanismState;
    unsigned char currentSlot;
    int result;

    NDrvUpd::setCurrSlotNum(0);
    NDrvUpd::setAvailableDiscs(0);
    slotBits = 0;
    mechanismState = 0;
    currentSlot = 0;
    do {
        result = NDrvUpd::aquireMediaDrivePointer()->getMechanicalStatus(&mechanismState, &currentSlot, 0, 0);
        if (result != 1 || (unsigned char)(mechanismState - 0x83) > 1)
            break;
        sleep(2);
        HBVERBOSE("Retry to get the Mechanical Status 0x%X", mechanismState);
    } while (result == 1 && (unsigned char)(mechanismState - 0x83) < 2);
    HBVERBOSE("CAtaDrvUpd::initDVDC MT:0x%X,MS:0x%X,CS:0x%X", mechanismState, result, currentSlot);
    if (result == 1)
        NDrvUpd::setCurrSlotNum(currentSlot);
    if (NDrvUpd::aquireMediaDrivePointer()->checkSlotBitsAtMechanismState(slotBits) == false) {
        HBVERBOSE("CAtaDrvUpd::initDVDC Slots are invalid -> InitAction");
        if (NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.loadMediaDirect(
                (CHBMediaDriveAtapiDevice::EHBAtapiLoadTypes)15, 0) == 0)
            sleep(12);
    }
    NDrvUpd::aquireMediaDrivePointer()->checkSlotBitsAtMechanismState(slotBits);
    NDrvUpd::setAvailableDiscs(slotBits);
}

int CAtaDrvUpd::attachAtaDrive(const char *deviceName, const char *updateDeviceName)
{
    return attachDrive(deviceName, updateDeviceName);
}

int CAtaDrvUpd::startAtaDriveUpdate(char *fileName) const
{
    if (NDrvUpd::aquireUpdateThreadRunning() == 1)
        return EBUSY;
    NDrvUpd::setFwCheckSum(0);
    if (fileName == 0)
        return EOK;
    char *name = strstr(fileName, "/");
    if (name == 0)
        name = fileName;
    else if (name > fileName && name - fileName == 8)
        NDrvUpd::setFwCheckSum(strtoul(fileName, 0, 16));
    int fd = open(name, O_RDONLY);
    if (fd == -1)
        return EINVAL;
    pthread_attr_t updAttr;
    pthread_attr_t trkAttr;
    close(fd);
    NDrvUpd::setUpdFileNamePtr((char *)malloc(strlen(name) + 1));
    strncpy(NDrvUpd::aquireUpdFileNamePtr(), name, strlen(name) + 1);
    pthread_attr_init(&updAttr);
    pthread_attr_setdetachstate(&updAttr, PTHREAD_CREATE_DETACHED);
    NDrvUpd::setUpdateThreadRunning(1);
    NDrvUpd::setRmUpdProgressState(0);
    NDrvUpd::setDriveUpdateState(0);
    NDrvUpd::setUpdTrackable(1);
    int result = pthread_create(0, &updAttr, UpdThread, 0);
    if (result != EOK) {
        NDrvUpd::setUpdateThreadRunning(0);
        return result;
    }
    pthread_attr_init(&trkAttr);
    pthread_attr_setdetachstate(&trkAttr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(0, &trkAttr, TrkThread, 0) != EOK)
        NDrvUpd::setUpdTrackable(0);
    return EOK;
}

int CAtaDrvUpd::execAtaCmd(const char *command) const
{
    int type = 0;
    int result = EOK;
    if (command != 0) {
        if (strncmp(command, "d-eject", 7) == 0)
            type = 1;
        else if (strncmp(command, "d-pload", 7) == 0)
            type = 2;
        else if (strncmp(command, "d-eload", 7) == 0)
            type = 3;
        else if (strncmp(command, "d-reset", 7) == 0)
            type = 4;
        else if (strncmp(command, "d-speed", 7) == 0)
            type = 5;
        if (NDrvUpd::getUpdTrackable() == 0) {
            if (type == 1) {
                if (sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
                    sAtaCmdState = NDrvUpd::eAtaCmdEject;
                    NDrvUpd::setDrvLdrStateBackUp(0xfa);
                    NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdEject);
                }
            } else if (NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdIdle && sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
                switch (type) {
                case 2:
                    NDrvUpd::setDrvUsrReqSlotNum(atoi(command + 7));
                    NDrvUpd::setDrvLdrStateBackUp(0xfa);
                    NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdPLoad);
                    break;
                case 3:
                    NDrvUpd::setDrvUsrReqSlotNum(atoi(command + 7));
                    NDrvUpd::setDrvLdrStateBackUp(0xfa);
                    NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdELoad);
                    break;
                case 4:
                    NDrvUpd::setDrvLdrStateBackUp(0xfa);
                    NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdReset);
                    break;
                case 5:
                    NDrvUpd::setDrvReqSpeed(atoi(command + 7));
                    NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdSpeed);
                    break;
                default:
                    result = EINVAL;
                    break;
                }
            } else
                result = EBUSY;
        } else
            result = EBUSY;
    }
    return result;
}

unsigned int CAtaDrvUpd::requestAtaDrvLoaderState()
{
    unsigned int state = NDrvUpd::aquireAvailableDiscs();
    state = state << 8 | (NDrvUpd::aquireCurrSlotNum() & 0xff);
    state = state << 8 | (NDrvUpd::aquireDrvLdrStateBackUp() & 0xff);
    if (NDrvUpd::aquireDrvLdrStateBackUp() == 0xfa) {
        if (NDrvUpd::getUpdTrackable() == 0 && NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdIdle &&
            sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
            NDrvUpd::setDrvLdrStateBackUp(0xfb);
            state = 0xfb;
            NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdStatus);
        } else
            state = 0xfc;
    } else if (NDrvUpd::aquireDrvLdrStateBackUp() != 0xfb)
        NDrvUpd::setDrvLdrStateBackUp(0xfa);
    return state;
}

void *CAtaDrvUpd::UpdThread(void *arg)
{
    if (NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.isAvailable() == true) {
        bool identified = NDrvUpd::aquireMediaDrivePointer()->identifyConnectedDrive();
        if (identified == true) {
            if (NDrvUpd::getFwCheckSum() == 0)
                NDrvUpd::aquireMediaDrivePointer()->updateDriveFirmware(
                    CHBMediaDriveString(NDrvUpd::aquireUpdFileNamePtr()), 0, (CHBMediaDriveCRC::CRCTypes)0);
            else
                NDrvUpd::aquireMediaDrivePointer()->updateDriveFirmware(
                    CHBMediaDriveString(NDrvUpd::aquireUpdFileNamePtr()), NDrvUpd::getFwCheckSum(),
                    CHBMediaDriveCRC::eCRC32);
        }
    }
    free(NDrvUpd::aquireUpdFileNamePtr());
    NDrvUpd::setUpdateThreadRunning(0);
    return 0;
}

void *CAtaDrvUpd::TrkThread(void *arg)
{
    NDrvUpd::setUpdTrackable(1);
    while (NDrvUpd::getUpdTrackable() == 1) {
        if (NDrvUpd::aquireDdrvUpdFirmwareOk() == -38 || NDrvUpd::aquireDdrvUpdFirmwareOk() == -37)
            delay(590);
        else
            delay(190);
        NDrvUpd::setRmUpdProgressState(NDrvUpd::getRmUpdProgressState() + 1);
        if (NDrvUpd::getRmUpdProgressState() > 99)
            NDrvUpd::setRmUpdProgressState(99);
    }
    NDrvUpd::setRmUpdProgressState(0);
    return 0;
}

void *CAtaDrvUpd::ReadStatesThread(void *arg)
{
    int counter = 30;
    short temperature = 0;
    NDrvUpd::tDrvStates states;
    for (;;) {
        counter++;
        if (NDrvUpd::getUpdTrackable() == 0) {
            if (counter > 9 && NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdIdle &&
                sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
                counter = 0;
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
                NDrvUpd::setDriveOverTempState(-1);
                NDrvUpd::setDriveTempRdState(0);
                NDrvUpd::setDriveTemperature(-8888);
                states.TempRdState = NDrvUpd::aquireMediaDrivePointer()->getDriveTemperture(temperature);
                states.Temperature = temperature;
                if (NDrvUpd::getUpdTrackable() == 0 && sAtaCmdState == NDrvUpd::eAtaCmdIdle)
                    states.OverTempState = NDrvUpd::aquireMediaDrivePointer()->getDriveTemperatureStatus();
                if (NDrvUpd::getUpdTrackable() == 0 && sAtaCmdState == NDrvUpd::eAtaCmdIdle)
                    states.UpdateState = NDrvUpd::readUpdateState();
                NDrvUpd::setDriveOverTempState(states.OverTempState);
                NDrvUpd::setDriveTempRdState(states.TempRdState);
                NDrvUpd::setDriveTemperature(states.Temperature);
                NDrvUpd::setDriveUpdateState(states.UpdateState);
                if (NDrvUpd::getUpdTrackable() == 0 && sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
                    int loaderState = NDrvUpd::aquireDriveLoaderState();
                    if (loaderState != NDrvUpd::aquireDrvLdrStateBackUp())
                        NDrvUpd::setDrvLdrStateBackUp(loaderState);
                }
                if (NDrvUpd::getUpdTrackable() == 0 && sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
                    unsigned char slot = 0;
                    if (NDrvUpd::aquireMediaDrivePointer()->getCurrentSlot(slot) == 1)
                        NDrvUpd::setCurrSlotNum(slot);
                }
                if (NDrvUpd::getUpdTrackable() == 0 && sAtaCmdState == NDrvUpd::eAtaCmdIdle) {
                    if (NDrvUpd::aquireDdrvUpdFirmwareOk() == -38 || NDrvUpd::aquireDdrvUpdFirmwareOk() == -37) {
                        unsigned char slotBits = 0;
                        NDrvUpd::aquireMediaDrivePointer()->checkSlotBitsAtMechanismState(slotBits);
                        NDrvUpd::setAvailableDiscs(slotBits);
                    } else {
                        unsigned int discCount = 0;
                        NDrvUpd::aquireMediaDrivePointer()->isDriveCompletelyEmpty(discCount);
                        NDrvUpd::setAvailableDiscs(discCount);
                    }
                }
                if (sAtaCmdState == NDrvUpd::eAtaCmdIdle)
                    NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            }
        } else {
            NDrvUpd::setDriveOverTempState(-1);
            NDrvUpd::setDriveTempRdState(0);
            NDrvUpd::setDriveTemperature(-9999);
            if (NDrvUpd::aquireUpdateThreadRunning() != 0)
                NDrvUpd::setDriveUpdateState(NDrvUpd::getRmUpdProgressState());
            else {
                int state = NDrvUpd::readUpdateState();
                NDrvUpd::setDriveUpdateState(state);
                if (state < 0)
                    NDrvUpd::aquireDriveUpdateState();
            }
            if (counter > 19) {
                counter = 10;
                NDrvUpd::aquireDriveUpdateState();
            }
        }
        delay(500);
    }
}

bool CAtaDrvUpd::AtaDiscEject()
{
    int fd = 0;
    CAM_PASS_THRU passThru;
    memset(&passThru, 0, sizeof(passThru));
    passThru.cam_flags = CAM_DIR_NONE;
    passThru.cam_timeout = fd;
    passThru.cam_cdb_len = 16;
    fd = open("/dev/cd0", O_RDONLY);
    if (fd == -1)
        return true;
    passThru.cam_cdb[0] = 0x1b;
    passThru.cam_cdb[1] = 1;
    passThru.cam_cdb[4] = 2;
    devctl(fd, DCMD_CAM_PASS_THRU, &passThru, sizeof(passThru), NULL);
    close(fd);
    return false;
}

void *CAtaDrvUpd::AtaCmdThread(void *arg)
{
    for (;;) {
        if (sAtaCmdState == NDrvUpd::eAtaCmdEject) {
            sAtaCmdState = NDrvUpd::eAtaCmdBusy;
            NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
            AtaDiscEject();
            NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            sAtaCmdState = NDrvUpd::eAtaCmdIdle;
        } else if (NDrvUpd::getAtaCmdState() != NDrvUpd::eAtaCmdIdle &&
                   NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.isAvailable() != false &&
                   NDrvUpd::aquireMediaDrivePointer()->identifyConnectedDrive() != false) {
            if (NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdReset) {
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
                NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.enableDevice(false);
                delay(500);
                NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.enableDevice(true);
                delay(500);
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            }
            if (NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdSpeed) {
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
                CHBMediaDriveSpecificImplBase::EHBDriveSpeeds speed =
                    (CHBMediaDriveSpecificImplBase::EHBDriveSpeeds)NDrvUpd::aquireDrvReqSpeed();
                NDrvUpd::aquireMediaDrivePointer()->setDriveSpeed(speed);
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            }
            if (NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdPLoad) {
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
                unsigned char slot = 0;
                if (NDrvUpd::aquireMediaDrivePointer()->getCurrentSlot(slot) == 1 ||
                    NDrvUpd::aquireDrvUsrReqSlotNum() > 0) {
                    if (NDrvUpd::aquireDrvUsrReqSlotNum() > 0)
                        slot = NDrvUpd::aquireDrvUsrReqSlotNum();
                    NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.loadMediaDirect(
                        (CHBMediaDriveAtapiDevice::EHBAtapiLoadTypes)3, slot);
                }
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            }
            if (NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdELoad) {
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
                unsigned char slot = 0;
                if (NDrvUpd::aquireMediaDrivePointer()->getCurrentSlot(slot) == 1 ||
                    NDrvUpd::aquireDrvUsrReqSlotNum() > 0) {
                    if (NDrvUpd::aquireDrvUsrReqSlotNum() > 0)
                        slot = NDrvUpd::aquireDrvUsrReqSlotNum();
                    int error = 0;
                    if (slot == 'N') {
                        NDrvUpd::aquireMediaDrivePointer()->executeInitialDriveAction();
                        HBVERBOSE("%s: ExeLd78=> Execute Drive Init !", "srv-drvflash");
                    } else if (slot == 'O') {
                        error = NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.loadMediaDirect(
                            (CHBMediaDriveAtapiDevice::EHBAtapiLoadTypes)15, 0);
                        HBVERBOSE("%s: ExeLd79=> Execute Drive Init [SlotNum %d [AtaErr= %d]]!", "srv-drvflash", slot,
                                  error);
                    } else if (slot == 'P') {
                        error = NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.loadMediaDirect(
                            (CHBMediaDriveAtapiDevice::EHBAtapiLoadTypes)2, 0);
                        HBVERBOSE("%s: ExeLd80=> Execute Drive SlotIn [SlotNum %d [AtaErr= %d]]!", "srv-drvflash",
                                  slot, error);
                    } else if (slot == 'S') {
                        unsigned int slotMask = 0;
                        int result = NDrvUpd::aquireMediaDrivePointer()->isDriveCompletelyEmpty(slotMask);
                        HBVERBOSE("%s: ExeLd83=> CompleteEmpty Req[SlotMsk %X [result= %d]]!", "srv-drvflash",
                                  slotMask, result);
                    } else if (slot == 'T') {
                        short length = 0x1248;
                        unsigned char code[200];
                        memset(code, 0, sizeof(code));
                        code[0] = '^';
                        int valid = NDrvUpd::aquireMediaDrivePointer()->getMediaBCAcode(length, code);
                        HBVERBOSE("%s: ExeLd84=> GetBCA-Code Valide=0x%X; len%d, code=%s\n", "srv-drvflash", valid,
                                  length, code);
                    } else
                        NDrvUpd::aquireMediaDrivePointer()->mAtapiDevice.loadMediaDirect(
                            (CHBMediaDriveAtapiDevice::EHBAtapiLoadTypes)1, slot);
                }
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            }
            if (NDrvUpd::getAtaCmdState() == NDrvUpd::eAtaCmdStatus) {
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdBusy);
                unsigned char slot = 0;
                if (NDrvUpd::aquireMediaDrivePointer()->getCurrentSlot(slot) == 1)
                    NDrvUpd::setCurrSlotNum(slot);
                if (NDrvUpd::aquireDdrvUpdFirmwareOk() == -38 || NDrvUpd::aquireDdrvUpdFirmwareOk() == -37) {
                    unsigned char slotBits = 0;
                    NDrvUpd::aquireMediaDrivePointer()->checkSlotBitsAtMechanismState(slotBits);
                    NDrvUpd::setAvailableDiscs(slotBits);
                } else {
                    unsigned int discCount = 0;
                    NDrvUpd::aquireMediaDrivePointer()->isDriveCompletelyEmpty(discCount);
                    NDrvUpd::setAvailableDiscs(discCount);
                }
                NDrvUpd::setDrvLdrStateBackUp(NDrvUpd::aquireDriveLoaderState());
                NDrvUpd::setAtaCmdState(NDrvUpd::eAtaCmdIdle);
            }
        }
        delay(500);
    }
}
