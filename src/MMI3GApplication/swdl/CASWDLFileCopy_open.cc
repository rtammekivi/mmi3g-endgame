/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c */
#include "CASWDLFileCopy.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"

struct FileStatus {
    int m_0[2];
    int m_size;
    int m_c[10];
    int m_blockSize;
    int m_38[4];
};

struct FileSystemStatus {
    unsigned long m_blockSize;
    unsigned long m_fragmentSize;
    unsigned long long m_blocks;
    unsigned long long m_freeBlocks;
    unsigned long long m_availableBlocks;
    int m_20[34];
};

extern "C" {
int closeFile(int file) __asm__("FUN_086e8aac");
int openFile(const char *name, int flags, int mode) __asm__("FUN_086e86f4");
int removeFile(const char *name) __asm__("FUN_086e893c");
int seekFile(int file, int offset, int origin) __asm__("FUN_086e9bd0");
int fileStatus(int file, FileStatus *status) __asm__("FUN_086e80f8");
int fileSystemStatus(const char *path, FileSystemStatus *status) __asm__("FUN_086e90b4");
int *errorNumber() __asm__("FUN_0804acc0");
}

extern const char sInitDIO[] __asm__("s_095b1f74");
extern const char sChecksumSizeIsnTModulo128k[] __asm__("s_095b1f8c");
extern const char sOpenSizeSourceDIOFailed[] __asm__("s_095b1fb0");
extern const char sOpenTargetFailed[] __asm__("s_095b1fd4");
extern const char sText[] __asm__("s_095b1ff0");
extern const char sSourceFile[] __asm__("s_095b1a48");
extern const char sStatvfsFailedFor[] __asm__("s_095b1ff4");
extern const char sStatvfsUU[] __asm__("s_095b200c");
extern const char sStSizeSStatVfsBufferFBsizeSStatVfsBufferF[] __asm__("s_095b2030");
extern const char sInsufficientSpaceOnTarget[] __asm__("s_095b2078");
extern const char sInitDIOUseDirectIO[] __asm__("s_095b2098");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

void CASWDLFileCopy::openFiles()
{
    CHBTrace trace(&copyTrace);
    if (trace.isEnabled(64))
        trace.debug(sInitDIO, m_source.c_str(), m_resumeOffset, m_target.c_str());
    m_doneRaised = 0;
    m_sourceClosed = 0;
    m_fileFinished = 0;
    m_isPostCheck = 0;
    m_finished = 0;
    if (m_info->m_checksumSize * 1024 % 0x20000u) {
        trace.error(sChecksumSizeIsnTModulo128k, m_info->m_checksumSize);
        reportError(0xa2);
        return;
    }
    if (m_sourceFile != -1) {
        closeFile(m_sourceFile);
        m_sourceFile = -1;
    }
    m_sourceFile = openFile(m_source.c_str(), 0, 0);
    CAGetFFSDataTarget directory;
    m_fileSize = directory.size(CSwdlString(m_source));
    if (m_fileSize < 0 || m_sourceFile == -1) {
        trace.error(sOpenSizeSourceDIOFailed, m_source.c_str(), m_resumeOffset);
        reportError(0x82);
        return;
    }
    m_size = m_fileSize - m_resumeOffset;
    m_pending = m_size;
    m_writePending = m_size;
    m_readPosition = m_resumeOffset;
    m_writePosition = m_resumeOffset;
    if (m_resumeOffset && seekFile(m_sourceFile, m_resumeOffset, 0) == -1) {
        reportError(0x8b);
        return;
    }
    if (m_targetFile != -1) {
        closeFile(m_targetFile);
        m_targetFile = -1;
    }
    if (m_resumeOffset == 0) {
        removeFile(m_target.c_str());
        m_targetFile = openFile(m_target.c_str(), 0x302, 0666);
    } else {
        m_targetFile = openFile(m_target.c_str(), 2, 0);
    }
    if (m_targetFile == -1) {
        if (trace.isEnabled(64))
            trace.debug(sOpenTargetFailed, m_target.c_str(), *errorNumber());
        reportError(0x8a);
        closeFile(m_sourceFile);
        m_sourceFile = -1;
        return;
    }
    FileStatus sourceStatus;
    FileStatus targetStatus;
    if (fileStatus(m_sourceFile, &sourceStatus) == -1 || fileStatus(m_targetFile, &targetStatus) == -1) {
        reportError(0x98);
        return;
    }
    m_sourceBlockSize = sourceStatus.m_blockSize;
    m_targetBlockSize = targetStatus.m_blockSize;
    if (m_resumeOffset == 0) {
        if (pregrow(m_targetFile, sourceStatus.m_size) == 0) {
            m_isDirectIo = supportsDirectIo(CSwdlString(m_source), m_sourceFile, 0) &&
                           supportsDirectIo(CSwdlString(m_target), m_targetFile, 1);
        } else {
            m_isDirectIo = 0;
            CSwdlString path;
            int slash = m_checkpointPath.lastIndexOf(CSwdlString(sText));
            if (slash == 0)
                path = CSwdlString(sText);
            else
                path = m_checkpointPath.substr(0, slash);
            FileSystemStatus status;
            if (fileSystemStatus(path.c_str(), &status)) {
                hbAssertFailed(307, sSourceFile);
                trace.error(sStatvfsFailedFor, path.c_str());
            }
            trace.info(sStatvfsUU, status.m_blockSize, status.m_fragmentSize, status.m_blocks, status.m_freeBlocks,
                       status.m_availableBlocks);
            trace.info(sStSizeSStatVfsBufferFBsizeSStatVfsBufferF, (unsigned long long)sourceStatus.m_size, status.m_blockSize * status.m_freeBlocks);
            if (sourceStatus.m_size >= status.m_blockSize * status.m_freeBlocks) {
                trace.error(sInsufficientSpaceOnTarget);
                reportError(0x8c);
                return;
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sInitDIOUseDirectIO, m_isDirectIo, m_sourceBlockSize, m_targetBlockSize);
    if (m_sourceBlockSize)
        m_sourceBlocks = 0x10000 / (unsigned)m_sourceBlockSize;
    else
        m_isDirectIo = 0;
    if (m_isDirectIo) {
        if (!mapBuffer(m_directIo0) || !mapBuffer(m_directIo1)) {
            reportError(0x90);
            return;
        }
    } else {
        if (!m_buffer0)
            m_buffer0 = new char[0x40000];
        if (!m_buffer1)
            m_buffer1 = new char[0x40000];
    }
    if (m_resumeOffset && seekFile(m_targetFile, m_resumeOffset, 0) == -1) {
        reportError(0x91);
        return;
    }
}
