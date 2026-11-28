#include "NDrvUpd.h"
#include "CHBMediaDrive.h"

namespace NDrvUpd
{
    tDrvStates DrvStates;
    tAtaCmdStates AtaCmdState;
    int ReqSlotNum;
    int ReqSpeed;
    int DdrvUpdFirmwareOk;
    char UpdateThreadRunning;
    char UpdTrackable;
    unsigned char rmUpdProgressState;
    char *UpdFileName;
    CHBMediaDrive *ptrMediaDrive;
    int drvFwUpdCategory;
    unsigned int fwCheckSum;
}

void NDrvUpd::initStaticDrvUpdElements()
{
    AtaCmdState = eAtaCmdIdle;
    DdrvUpdFirmwareOk = -46;
    UpdateThreadRunning = 0;
    UpdTrackable = 0;
    rmUpdProgressState = 0;
    ptrMediaDrive = 0;
    fwCheckSum = 0;
    ReqSlotNum = 0;
    ReqSpeed = 0;
    drvFwUpdCategory = -20;
    DrvStates.OverTempState = -1;
    DrvStates.TempRdState = 0;
    DrvStates.Temperature = -7777;
    DrvStates.UpdateState = -46;
    DrvStates.LdrStateBackUp = 250;
    DrvStates.CurrSlotNum = 250;
    DrvStates.AvailableDiscs = 250;
}

int NDrvUpd::readUpdateState()
{
    CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult state = ptrMediaDrive->getDriveUpdateState();
    drvFwUpdCategory = ptrMediaDrive->getUpdResultCategory(state);
    int ret;
    if (state != CHBMediaDriveSpecificImplBase::eUpdateRunning) {
        if (state == CHBMediaDriveSpecificImplBase::eUpdateFinished)
            ret = DdrvUpdFirmwareOk;
        else
            ret = state;
    } else if (UpdTrackable) {
        ret = rmUpdProgressState;
    } else {
        ret = ptrMediaDrive->getDriveUpdateProgress();
    }
    return ret;
}

void NDrvUpd::setDriveUpdateState(int state)
{
    DrvStates.UpdateState = state;
}

int NDrvUpd::aquireDriveUpdateState()
{
    if (DrvStates.UpdateState < 0)
        UpdTrackable = 0;
    else
        drvFwUpdCategory = 0;
    return DrvStates.UpdateState;
}

int NDrvUpd::aquireDriveUpdateStateCategory()
{
    return (unsigned char)aquireDriveUpdateState() | ((unsigned char)drvFwUpdCategory << 8);
}

void NDrvUpd::setDriveTempRdState(int state)
{
    DrvStates.TempRdState = state;
}

int NDrvUpd::aquireDriveTempRdState()
{
    return DrvStates.TempRdState;
}

void NDrvUpd::setDriveTemperature(int temperature)
{
    DrvStates.Temperature = temperature;
}

int NDrvUpd::aquireDriveTemperature()
{
    return DrvStates.Temperature;
}

void NDrvUpd::setDriveOverTempState(int state)
{
    DrvStates.OverTempState = state;
}

int NDrvUpd::aquireDriveOverTempState()
{
    return DrvStates.OverTempState;
}

int NDrvUpd::aquireDriveLoaderState()
{
    return ptrMediaDrive->getLoaderState();
}

void NDrvUpd::setDrvLdrStateBackUp(int state)
{
    DrvStates.LdrStateBackUp = state;
}

int NDrvUpd::aquireDrvLdrStateBackUp()
{
    return DrvStates.LdrStateBackUp;
}

void NDrvUpd::setAtaCmdState(tAtaCmdStates state)
{
    AtaCmdState = state;
}

NDrvUpd::tAtaCmdStates NDrvUpd::getAtaCmdState()
{
    return AtaCmdState;
}

void NDrvUpd::setDrvUsrReqSlotNum(int slot)
{
    ReqSlotNum = slot;
}

int NDrvUpd::aquireDrvUsrReqSlotNum()
{
    return ReqSlotNum;
}

void NDrvUpd::setDrvReqSpeed(int speed)
{
    ReqSpeed = speed;
}

int NDrvUpd::aquireDrvReqSpeed()
{
    return ReqSpeed;
}

void NDrvUpd::setCurrSlotNum(int slot)
{
    DrvStates.CurrSlotNum = slot;
}

int NDrvUpd::aquireCurrSlotNum()
{
    return DrvStates.CurrSlotNum;
}

void NDrvUpd::setAvailableDiscs(int discs)
{
    DrvStates.AvailableDiscs = discs;
}

int NDrvUpd::aquireAvailableDiscs()
{
    return DrvStates.AvailableDiscs;
}

void NDrvUpd::setRmUpdProgressState(unsigned char state)
{
    rmUpdProgressState = state;
}

unsigned char NDrvUpd::getRmUpdProgressState()
{
    return rmUpdProgressState;
}

void NDrvUpd::setUpdTrackable(char trackable)
{
    UpdTrackable = trackable;
}

char NDrvUpd::getUpdTrackable()
{
    return UpdTrackable;
}

void NDrvUpd::setUpdateThreadRunning(char running)
{
    UpdateThreadRunning = running;
}

char NDrvUpd::aquireUpdateThreadRunning()
{
    return UpdateThreadRunning;
}

void NDrvUpd::setDdrvUpdFirmwareOk(int ok)
{
    DdrvUpdFirmwareOk = ok;
}

int NDrvUpd::aquireDdrvUpdFirmwareOk()
{
    return DdrvUpdFirmwareOk;
}

void NDrvUpd::setMediaDrivePointer(CHBMediaDrive *drive)
{
    ptrMediaDrive = drive;
}

CHBMediaDrive *NDrvUpd::aquireMediaDrivePointer()
{
    return ptrMediaDrive;
}

void NDrvUpd::setUpdFileNamePtr(char *name)
{
    UpdFileName = name;
}

char *NDrvUpd::aquireUpdFileNamePtr()
{
    return UpdFileName;
}

void NDrvUpd::setFwCheckSum(unsigned int checkSum)
{
    fwCheckSum = checkSum;
}

unsigned int NDrvUpd::getFwCheckSum()
{
    return fwCheckSum;
}
