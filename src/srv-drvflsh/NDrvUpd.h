#ifndef NDRVUPD_H
#define NDRVUPD_H

class CHBMediaDrive;

namespace NDrvUpd
{
    enum tAtaCmdStates
    {
        eAtaCmdIdle = 0x800,
        eAtaCmdEject = 0x810,
        eAtaCmdReset = 0x820,
        eAtaCmdPLoad = 0x830,
        eAtaCmdELoad = 0x840,
        eAtaCmdStatus = 0x850,
        eAtaCmdBusy = 0x860,
        eAtaCmdSpeed = 0x870
    };

    struct tDrvStates
    {
        int Temperature;
        int TempRdState;
        int OverTempState;
        int UpdateState;
        int LdrStateBackUp;
        int CurrSlotNum;
        int AvailableDiscs;
    };

    void initStaticDrvUpdElements();
    int readUpdateState();
    void setDriveUpdateState(int state);
    int aquireDriveUpdateState();
    int aquireDriveUpdateStateCategory();
    void setDriveTempRdState(int state);
    int aquireDriveTempRdState();
    void setDriveTemperature(int temperature);
    int aquireDriveTemperature();
    void setDriveOverTempState(int state);
    int aquireDriveOverTempState();
    int aquireDriveLoaderState();
    void setDrvLdrStateBackUp(int state);
    int aquireDrvLdrStateBackUp();
    void setAtaCmdState(tAtaCmdStates state);
    tAtaCmdStates getAtaCmdState();
    void setDrvUsrReqSlotNum(int slot);
    int aquireDrvUsrReqSlotNum();
    void setDrvReqSpeed(int speed);
    int aquireDrvReqSpeed();
    void setCurrSlotNum(int slot);
    int aquireCurrSlotNum();
    void setAvailableDiscs(int discs);
    int aquireAvailableDiscs();
    void setRmUpdProgressState(unsigned char state);
    unsigned char getRmUpdProgressState();
    void setUpdTrackable(char trackable);
    char getUpdTrackable();
    void setUpdateThreadRunning(char running);
    char aquireUpdateThreadRunning();
    void setDdrvUpdFirmwareOk(int ok);
    int aquireDdrvUpdFirmwareOk();
    void setMediaDrivePointer(CHBMediaDrive *drive);
    CHBMediaDrive *aquireMediaDrivePointer();
    void setUpdFileNamePtr(char *name);
    char *aquireUpdFileNamePtr();
    void setFwCheckSum(unsigned int checkSum);
    unsigned int getFwCheckSum();

    extern tDrvStates DrvStates;
    extern tAtaCmdStates AtaCmdState;
    extern int ReqSlotNum;
    extern int ReqSpeed;
    extern int DdrvUpdFirmwareOk;
    extern char UpdateThreadRunning;
    extern char UpdTrackable;
    extern unsigned char rmUpdProgressState;
    extern char *UpdFileName;
    extern CHBMediaDrive *ptrMediaDrive;
    extern int drvFwUpdCategory;
    extern unsigned int fwCheckSum;
}

#endif
