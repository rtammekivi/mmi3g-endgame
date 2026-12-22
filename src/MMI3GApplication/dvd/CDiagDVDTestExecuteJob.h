#ifndef CDIAGDVDTESTEXECUTEJOB_H
#define CDIAGDVDTESTEXECUTEJOB_H

#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

struct CDVDTestResult {
    CDVDTestResult(unsigned short status, int minRate, int maxRate, int averageRate, unsigned short defectBlocks, unsigned short countBlocks);
    const unsigned short &getDefectBlocks() const { return m_defectBlocks; }
    const unsigned short &getCountBlocks() const { return m_countBlocks; }

    unsigned short m_status;
    int m_minRate;
    int m_maxRate;
    int m_averageRate;
    unsigned short m_defectBlocks;
    unsigned short m_countBlocks;
};

class CDVDTestResultNotification {
public:
    CDVDTestResultNotification(const CDVDTestResult &result);
    ~CDVDTestResultNotification();
    void send() __asm__("FUN_085e20b4");

private:
    CDVDTestResult m_result;
};

struct CDVDTestBlock {
    CDVDTestBlock();
    CDVDTestBlock(float time, unsigned char flags, int value);

    float m_time;
    unsigned char m_flags;
    int m_8;
};

class CDVDTestBlockList {
public:
    CDVDTestBlock &at(int index) __asm__("FUN_085e1b88");

private:
    int m_data[6];
};

class CFileIO {
public:
    bool open(const CHBString &name, int flags) __asm__("FUN_085e19c0");
    void close() __asm__("FUN_085e1950");

private:
    static volatile int m_file __asm__("d_09a38384");
};

class CFileIOHolder {
public:
    ~CFileIOHolder() __asm__("FUN_085e1bc0");
    void release() __asm__("FUN_085e1bec");
    int decrement();

private:
    unsigned m_references;
    CFileIO *m_file;
};

class CFileIOPointer {
public:
    CFileIOPointer(CFileIO *file);

private:
    CFileIOHolder *m_holder;
};

class CHBJobBase {
public:
    CHBJobBase();
    virtual ~CHBJobBase();
    virtual int execute();

private:
    int m_data[8];
};

class CDiagDVDTestExecuteJob : public CHBJobBase {
public:
    CDiagDVDTestExecuteJob(signed char mode);
    virtual ~CDiagDVDTestExecuteJob();
    void *operator new(unsigned size) throw();
    virtual int execute() __asm__("FUN_085e2e80");

    int startTest() __asm__("FUN_085e2b80");
    int readBlocks(unsigned long long position) __asm__("FUN_085e2578");
    int finishTest() __asm__("FUN_085e227c");
    void reportResult() __asm__("FUN_085e20d4");
    void abortTest(const CHBString &text, const int &error, unsigned short status) __asm__("FUN_085e21dc");

private:
    signed char m_mode;
    CFileIOPointer m_file;
    CDVDTestBlockList m_blocks;
    int m_buffer[6];
    int m_92[3];
    unsigned long long m_104;
    int m_112[2];
    unsigned long long m_endPosition;
    int m_128[6];
    unsigned long long m_position;
    unsigned short m_160;
    int m_164;
    int m_168[2];
    int m_error;
    unsigned m_minRate;
    unsigned m_maxRate;
    int m_averageRate;
    unsigned short m_countBlocks;
    unsigned short m_defectBlocks;
    unsigned short m_status;
};

#endif
