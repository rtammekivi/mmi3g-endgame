#ifndef CASWDLDIGITALRIGHTSTHREAD_H
#define CASWDLDIGITALRIGHTSTHREAD_H

#pragma interface

#include "CHBString.h"
#include "CSWFile.h"
#include "CSWFscList.h"

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual void v2();
    virtual void stop() __asm__("FUN_08c78408");
    virtual void v4();
    virtual int run() = 0;

private:
    int m_4[10];
};

class CASWDLDigitalRightsThread : public CHBWorkerThread {
public:
    CASWDLDigitalRightsThread(const CHBString &directory, const CHBString &file, int fast);
    CASWDLDigitalRightsThread(const CHBString &directory, int fast);
    virtual ~CASWDLDigitalRightsThread();
    virtual int run() __asm__("FUN_0869e8ac");

private:
    void moveIllegal(const CHBString &name, const CHBString &reason) __asm__("FUN_0869dc38");
    void removeIllegal(const CHBString &name, const CHBString &reason) __asm__("FUN_0869de38");
    bool checkFile(const CHBString &name, unsigned id) __asm__("FUN_0869e2a0");
    void updateSwEnabling() __asm__("FUN_0869e638");
    void updateIllegal() __asm__("FUN_0869e800");

    CHBString m_directory;
    CHBString m_file;
    int m_fast;
    CSWFscList m_fscs;
    CSWIllegalFscList m_illegal;
    CSWFileReader m_reader;
};

#endif
