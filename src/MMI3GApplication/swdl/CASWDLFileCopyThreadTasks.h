#ifndef CASWDLFILECOPYTHREADTASKS_H
#define CASWDLFILECOPYTHREADTASKS_H

#pragma interface

class CASWDLSignal {
public:
    void send() __asm__("FUN_08c7b598");

private:
    char m_0[84];
};

class CASWDLFileCopy {
public:
    void finish(int error) __asm__("FUN_0864c50c");
    void writeBlock() __asm__("FUN_0864e650");
    void checkBlock() __asm__("FUN_0864e29c");

    int m_0;
    const int *m_isFinished;
    const int *m_isStopped;
    const int *m_isFailed;
    char m_16[20];
    int m_isCancelled;
    char m_40[132];
    CASWDLSignal m_started;
    char m_256[336];
    CASWDLSignal m_cancelled;
    int m_isReported;
};

class CASWDLFileCopyThread {
public:
    virtual ~CASWDLFileCopyThread();

    char m_4[40];
    CASWDLFileCopy *m_copy;
    int m_isRunning;
};

class CASWDLFileCopyThreadWrite : public CASWDLFileCopyThread {
public:
    int execute() __asm__("FUN_086c52a4");
};

class CASWDLFileCopyThreadCheck : public CASWDLFileCopyThread {
public:
    int execute() __asm__("FUN_086c5498");
};

#endif
