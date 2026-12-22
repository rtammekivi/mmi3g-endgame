#ifndef CHBJOBDRIVEUPDATE_H
#define CHBJOBDRIVEUPDATE_H

#include "CGSwdlIODeviceQNX.h"
#include "CHBSWDLJobBase.h"

#pragma interface

class CHBJobDriveUpdate : public CHBSWDLJobBase {
public:
    CHBJobDriveUpdate(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobDriveUpdate();
    virtual void execute() __asm__("FUN_08fa0c68");

private:
    int init() __asm__("FUN_08fa0544");
    void resetDrive() __asm__("FUN_08fa0634");
    void sendFile() __asm__("FUN_08fa07d8");
    void closeDoor() __asm__("FUN_08fa08ec");
    void interpreter() __asm__("FUN_08fa0a34");

    int m_fileSize;
    CGSwdlIODeviceQNX m_driver;
    int m_updateStarted;
    unsigned char m_readBuffer[256];
    unsigned char m_openRetries;
};

#endif
