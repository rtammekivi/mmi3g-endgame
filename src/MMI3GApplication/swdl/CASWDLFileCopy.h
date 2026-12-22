#ifndef CASWDLFILECOPY_H
#define CASWDLFILECOPY_H

#pragma interface

#include "CASWDLFileCopyInfo.h"
#include "CSwdlTextCrc.h"

class CSwdlSignal {
public:
    CSwdlSignal(int count, int flags);
    ~CSwdlSignal();
    void raise() __asm__("FUN_08c7b598");

private:
    int m_0[21];
};

class CSwdlDirectIoMap {
public:
    CSwdlDirectIoMap();
    ~CSwdlDirectIoMap();
    int indexOf(const CSwdlString &directory) const __asm__("FUN_0864ee30");
    int insert(const CSwdlString &directory, const int &isSupported) __asm__("FUN_0864f0fc");
    int &at(int i) __asm__("FUN_0864d3c4");

private:
    int m_0[9];
};

struct CSwdlDirectIoRequest {
    long long m_position;
    int m_size;
    int m_flags;
    int m_physicalAddress;
    void *m_address;
};

struct CSwdlDirectIoBuffer {
    CSwdlDirectIoBuffer();

    int m_blocks;
    void *m_address;
    long long m_physicalAddress;
    CSwdlDirectIoRequest m_request;
    int m_isMapped;
    int m_2c;
};

struct CASWDLFileCopyCheckpoint {
    CASWDLFileCopyCheckpoint();
    CASWDLFileCopyCheckpoint(const CHBString &source, const CHBString &target, int offset, long long bytesCopied,
                             long long position, unsigned crc, int checkedBytes, long long remaining, int checksumIndex,
                             int metaInfoCrc, int checkpointCrc);
    ~CASWDLFileCopyCheckpoint();
    CASWDLFileCopyCheckpoint &operator=(const CASWDLFileCopyCheckpoint &other) __asm__("FUN_0864c690");

    CHBString m_source;
    CHBString m_target;
    int m_offset;
    long long m_bytesCopied;
    long long m_position;
    unsigned m_crc;
    int m_checkedBytes;
    long long m_remaining;
    int m_checksumIndex;
    int m_metaInfoCrc;
    int m_checkpointCrc;
    int m_isPending;
};

class CASWDLFileCopy {
public:
    CASWDLFileCopy(int &stopping, int &failed, int &isDone);
    virtual ~CASWDLFileCopy();
    void stop(int failed) __asm__("FUN_0864c50c");
    int checkpointCrc(const CSwdlString &source, const CSwdlString &target, int offset, long long bytesCopied, long long position,
                      unsigned crc, int checkedBytes, long long remaining, int checksumIndex, int metaInfoCrc)
        __asm__("FUN_0864c588");
    void openFiles() __asm__("FUN_0864f234");
    void copyBlocks() __asm__("FUN_0864eb10");
    void startPostCheck() __asm__("FUN_0864ebb8");
    void saveCheckpoint(int isCrc) __asm__("FUN_0864c6f8");
    int writeCheckpoint(const CASWDLFileCopyCheckpoint &checkpoint, int isCrc) __asm__("FUN_0864c8f0");
    int pregrow(int file, long long length) __asm__("FUN_0864ccf0");
    int mapBuffer(CSwdlDirectIoBuffer &buffer) __asm__("FUN_0864cd88");
    void reportError(int error) __asm__("FUN_0864d630");
    int checkCrc(int isDirectIo) __asm__("FUN_0864d8d0");
    void addProgress(unsigned bytes, int total, int isCopying) __asm__("FUN_0864daa8");
    void updateChecksum(int buffer) __asm__("FUN_0864dc98");
    void updateChecksumDirectIo(int buffer) __asm__("FUN_0864df7c");
    void write(int buffer) __asm__("FUN_0864e344");
    void writeDirectIo(int buffer) __asm__("FUN_0864e450");
    void writeBuffer(int buffer) __asm__("FUN_0864e5e8");
    void read(int buffer) __asm__("FUN_0864e6f8");
    void readDirectIo(int buffer) __asm__("FUN_0864e8a8");
    void writeCheckpoints() __asm__("FUN_0864da2c");
    void readBuffer(int buffer) __asm__("FUN_0864ea8c");
    int supportsDirectIo(const CSwdlString &path, int file, int isWrite) __asm__("FUN_0864f138");

    int &m_stopping;
    int &m_failed;
    int &m_isDone;
    int m_restart;
    int m_14;
    int m_sourceClosed;
    int m_fileFinished;
    int m_isPostCheck;
    int m_finished;
    CSwdlTextCrc m_crc;
    CSwdlString m_checkpointPath;
    int m_size;
    int m_pending;
    long long m_remaining;
    int m_checkCrc;
    int m_writePending;
    unsigned long long m_bytesCopied;
    int m_offset;
    int m_checkpointDue;
    unsigned long long m_position;
    unsigned long long m_total;
    long long m_readPosition;
    int m_writePosition;
    int m_checkedBytes;
    int m_checkedTotal;
    unsigned m_checkpointInterval;
    long long m_90;
    signed char m_progress;
    int m_fileSize;
    int m_sourceBlockSize;
    unsigned m_sourceBlocks;
    int m_targetBlockSize;
    CSwdlSignal m_start;
    CHBString m_source;
    CHBString m_target;
    CHBList<unsigned char> m_108;
    int m_checksumIndex;
    int m_11c;
    int m_isDirectIo;
    unsigned m_resumeOffset;
    CASWDLFileCopyInfo *m_info;
    CSwdlSignal m_12c;
    int m_bytes0;
    int m_184;
    char *m_buffer0;
    int m_18c;
    CSwdlDirectIoBuffer m_directIo0;
    CSwdlSignal m_1c0;
    int m_bytes1;
    int m_218;
    char *m_buffer1;
    CSwdlDirectIoBuffer m_directIo1;
    CSwdlSignal m_done;
    int m_doneRaised;
    int m_sourceFile;
    int m_targetFile;
    CSwdlDirectIoMap m_directIoSupport;
    int m_metaInfoCrc;
    CASWDLFileCopyCheckpoint m_checkpoint;
    CASWDLFileCopyCheckpoint m_crcCheckpoint;
};

#endif
