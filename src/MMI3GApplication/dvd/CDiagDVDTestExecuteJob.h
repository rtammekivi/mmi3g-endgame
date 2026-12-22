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
    void insert(int index, int count, const CDVDTestBlock *blocks) __asm__("FUN_085e1eb0");
    void insert(int index, const CDVDTestBlock &block) { insert(index, 1, &block); }
    CDVDTestBlock &at(int index) __asm__("FUN_085e1b88");

private:
    int m_data[6];
};

class CFileIO {
public:
    static int file() { return m_file; }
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
    CFileIO *operator->() const __asm__("FUN_085e1b64");

private:
    CFileIOHolder *m_holder;
};

class CHBReadBuffer {
public:
    void *data() const __asm__("FUN_0807d964");

private:
    int m_data[6];
};

struct CDVDTestRange {
    unsigned m_blockSize;
    unsigned long long m_blocksPerStep;
    unsigned long long m_skippedBlocks;
    unsigned long long m_start;
    unsigned long long m_end;
    unsigned long long m_capacity;
    unsigned long long m_size;
    unsigned long long m_blocksPerRead;
};

class CHBJobBase {
public:
    CHBJobBase();
    virtual ~CHBJobBase();
    virtual int execute();
    bool isCancelled() const { return m_cancelled != 0; }

private:
    int m_4[4];
    int m_cancelled;
    int m_24[3];
};

class CDiagDVDTestExecuteJob : public CHBJobBase {
public:
    CDiagDVDTestExecuteJob(signed char mode);
    virtual ~CDiagDVDTestExecuteJob();
    void *operator new(unsigned size) throw();
    virtual int execute() __asm__("FUN_085e2e80");

    int startTest() __asm__("FUN_085e2b80");
    int readBlocks(unsigned long long firstBlock) __asm__("FUN_085e2578");
    int finishTest() __asm__("FUN_085e227c");
    void reportResult() __asm__("FUN_085e20d4");
    void abortTest(const CHBString &text, const int &error, unsigned short status) __asm__("FUN_085e21dc");

private:
    signed char m_mode;
    CFileIOPointer m_file;
    CDVDTestBlockList m_blocks;
    CHBReadBuffer m_buffer;
    CDVDTestRange m_range;
    unsigned long long m_position;
    unsigned short m_160;
    unsigned m_block;
    unsigned long long m_cyclesPerSecond;
    int m_error;
    unsigned m_minRate;
    unsigned m_maxRate;
    int m_averageRate;
    unsigned short m_countBlocks;
    unsigned short m_defectBlocks;
    unsigned short m_status;
};

#endif
