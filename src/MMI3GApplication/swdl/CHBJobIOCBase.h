#ifndef CHBJOBIOCBASE_H
#define CHBJOBIOCBASE_H

#include "CHBIpcBase.h"
#include "CHBSWDLJobBase.h"

#pragma interface

class CHBJobIOCBase : public CHBIpcBase, public CHBSWDLJobBase {
public:
    CHBJobIOCBase(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobIOCBase();
    virtual CHBString contextName();
    virtual unsigned char headerLength();
    virtual void finishJob(int errorCode, int waitForThread);
    virtual void handleMessage(CHBIpcMessage &message) __asm__("FUN_08fa3db4");
    virtual void deactivate();
    virtual void init() __asm__("FUN_08fa3cc0");
    virtual void vf28();
    virtual void vf2c();
    virtual void sendRequestDownload() __asm__("FUN_08fa4398");
    virtual void sendTransferData(int next) __asm__("FUN_08fa45c4");
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void sendActivateModule() __asm__("FUN_08fa4768");

protected:
    enum {
        MemoryBolo = 1,
        MemoryRoutingTable = 2,
        MemoryPhysical = 3,
        MemoryMainApplication = 6,
        MemoryPWC = 10
    };

    int memoryType(CHBSWDLDataObject *dataObject) __asm__("FUN_08fa4a18");
    void startErase(int type, unsigned address, unsigned size) __asm__("FUN_08fa4810");
    void startProgram(int type) __asm__("FUN_08fa4968");
    void startVerify(int type, unsigned address, unsigned size) __asm__("FUN_08fa49c0");

    int m_memoryType;
};

class CHBJobIOCVerify : public CHBJobIOCBase {
public:
    CHBJobIOCVerify(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobIOCVerify();
    virtual void execute() __asm__("FUN_08fa33b8");
};

class CHBJobIOCProgram : public CHBJobIOCBase {
public:
    CHBJobIOCProgram(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobIOCProgram();
    virtual void execute() __asm__("FUN_08fa36c4");
};

class CHBJobIOCErase : public CHBJobIOCBase {
public:
    CHBJobIOCErase(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobIOCErase();
    virtual void execute() __asm__("FUN_08fa3998");
};

#endif
