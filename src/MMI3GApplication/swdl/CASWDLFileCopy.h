#ifndef CASWDLFILECOPY_H
#define CASWDLFILECOPY_H

#pragma interface

#include "CSwdlString.h"

class CSwdlSignal {
public:
    void raise() __asm__("FUN_08c7b598");
};

class CASWDLFileCopy {
public:
    CASWDLFileCopy(int &stopping, int &failed, int &isDone);
    virtual ~CASWDLFileCopy();
    void stop(int failed) __asm__("FUN_0864c50c");
    int checkpointCrc(const CSwdlString &source, const CSwdlString &target, int blocksWritten, long long bytesCopied,
                      long long position, int m30, int m84, long long m48, int m118, int metaCrc)
        __asm__("FUN_0864c588");
    void openFiles() __asm__("FUN_0864f234");
    void copyBlocks() __asm__("FUN_0864eb10");
    void startPostCheck() __asm__("FUN_0864ebb8");

    char m_4[12];
    int m_restart;
    int m_14;
    int m_18;
    int m_fileFinished;
    int m_20;
    int m_finished;
    int m_28[2];
    int m_30;
    int m_34[3];
    int m_size;
    int m_pending;
    long long m_48;
    int m_50;
    int m_54;
    long long m_bytesCopied;
    int m_offset;
    int m_64;
    long long m_position;
    int m_70[5];
    int m_84;
    int m_88;
    int m_8c[3];
    unsigned char m_progress;
    char m_99[19];
    CSwdlSignal m_start;
    char m_b0[80];
    CHBString m_source;
    CHBString m_target;
    int m_108[4];
    int m_118;
    int m_11c[2];
    int m_resumeOffset;
    int m_128[74];
    CSwdlSignal m_done;
    char m_254[80];
    int m_doneRaised;
    int m_sourceFile;
    int m_targetFile;
    int m_2b0[40];
};

#endif
