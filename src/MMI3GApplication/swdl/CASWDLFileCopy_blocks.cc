/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivsi3_i4=0x0804a33c */
#include "CASWDLFileCopy.h"
#include "CASWDLFileCopyThread.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"

extern "C" {
int closeFile(int file) __asm__("FUN_086e8aac");
int openFile(const char *name, int flags, int mode) __asm__("FUN_086e86f4");
int readFile(int file, void *data, unsigned size) __asm__("FUN_086e9d08");
int writeFile(int file, const void *data, unsigned size) __asm__("FUN_086e9e94");
int deviceControl(int file, int command, void *data, unsigned size, int *result) __asm__("FUN_086e8bdc");
int *errorNumber() __asm__("FUN_0804acc0");
}

int supportsDirectIo(int file, int isWrite, unsigned size) __asm__("FUN_0864ce68");

extern const char sDIOWriteBytesFromBufferRemains[] __asm__("s_095b1d88");
extern const char sWriteError2[] __asm__("s_095b1db8");
extern const char sDIOCloseTarget[] __asm__("s_095b1dd8");
extern const char sDIOWriteBufferVaddrPaddrPosnSblks[] __asm__("s_095b1dec");
extern const char sDIOWRITEError[] __asm__("s_095b1e58");
extern const char sReadError[] __asm__("s_095b1e70");
extern const char sSourceFile[] __asm__("s_095b1a48");
extern const char sDIOReadBytesFromBufferRemains[] __asm__("s_095b1e90");
extern const char sDIOCloseSource[] __asm__("s_095b1ec0");
extern const char sDIOCloseSource2[] __asm__("s_095b1ed4");
extern const char sDIOREADErrorRemainReadBytesSourceBlockSizeSourceBlocks[] __asm__("s_095b1ee8");
extern const char sOpeningFileForPostCheck[] __asm__("s_095b1f40");
extern const char sSupportsDio[] __asm__("s_095b1f60");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");
extern int simulateReadError __asm__("d_09a38450");

void CASWDLFileCopy::write(int buffer)
{
    CHBTrace trace(&copyTrace);
    int bytes = buffer == 0 ? m_bytes0 : m_bytes1;
    const char *data = buffer != 0 ? m_buffer1 : m_buffer0;
    trace.info(sDIOWriteBytesFromBufferRemains, bytes, buffer, m_writePending);
    if (bytes > 0 && m_targetFile != -1) {
        int written = writeFile(m_targetFile, data, bytes);
        if (written != bytes) {
            trace.error(sWriteError2, written, bytes, m_targetFile, data, bytes);
            reportError(0x9e);
            return;
        }
        m_writePending -= written;
    }
    if (m_writePending <= 0) {
        trace.info(sDIOCloseTarget);
        closeFile(m_targetFile);
        m_targetFile = -1;
    }
}

void CASWDLFileCopy::writeDirectIo(int buffer)
{
    CHBTrace trace(&copyTrace);
    int bytes = buffer == 0 ? m_bytes0 : m_bytes1;
    CSwdlDirectIoBuffer &data = buffer == 0 ? m_directIo0 : m_directIo1;
    unsigned blocks = (m_fileSize - m_writePosition + m_targetBlockSize - 1) / (unsigned)m_targetBlockSize;
    unsigned dataBlocks = (data.m_blocks * m_sourceBlockSize + m_targetBlockSize - 1) / (unsigned)m_targetBlockSize;
    if (blocks > dataBlocks)
        blocks = dataBlocks;
    trace.info(sDIOWriteBufferVaddrPaddrPosnSblks, buffer, data.m_address, data.m_physicalAddress, m_writePosition, data.m_blocks, m_sourceBlockSize,
               blocks, m_targetBlockSize);
    if (bytes > 0 && m_targetFile != -1) {
        data.m_request.m_flags = 34;
        data.m_request.m_position = (unsigned)m_writePosition;
        data.m_request.m_size = blocks * m_targetBlockSize;
        data.m_request.m_physicalAddress = data.m_physicalAddress;
        data.m_request.m_address = data.m_address;
        int result = deviceControl(m_targetFile, 0x8018020f, &data.m_request, 24, 0);
        if (result) {
            trace.error(sDIOWRITEError, result, *errorNumber());
            reportError(0x81);
            return;
        }
        m_writePosition += blocks * m_targetBlockSize;
        m_writePending -= blocks * m_targetBlockSize;
    }
    if (m_writePending <= 0) {
        m_writePosition = m_fileSize;
        m_writePending = 0;
        trace.info(sDIOCloseTarget);
        closeFile(m_targetFile);
        m_targetFile = -1;
    }
}

void CASWDLFileCopy::read(int buffer)
{
    CHBTrace trace(&copyTrace);
    if (m_size > 0) {
        int size = buffer == 0 && m_size < 0x80000 ? m_size / 2 : 0x40000;
        char *data = buffer == 0 ? m_buffer0 : m_buffer1;
        int &bytes = buffer == 0 ? m_bytes0 : m_bytes1;
        if (simulateReadError)
            bytes = -5555;
        else
            bytes = readFile(m_sourceFile, data, size);
        if (bytes < 0) {
            trace.error(sReadError, bytes, *errorNumber(), m_sourceFile, data, size);
            reportError(0x9d);
            return;
        }
        m_size -= bytes;
        if (m_size < 0)
            hbAssertFailed(845, sSourceFile);
        m_readPosition += bytes;
        trace.info(sDIOReadBytesFromBufferRemains, bytes, buffer, m_size);
        if (m_size <= 0) {
            m_sourceClosed = 1;
            trace.info(sDIOCloseSource);
            closeFile(m_sourceFile);
            m_sourceFile = -1;
        }
    } else if (!m_sourceClosed) {
        m_sourceClosed = 1;
        trace.info(sDIOCloseSource2);
        closeFile(m_sourceFile);
        m_sourceFile = -1;
    }
}

void CASWDLFileCopy::readDirectIo(int buffer)
{
    CHBTrace trace(&copyTrace);
    if (m_size > 0) {
        CSwdlDirectIoBuffer &data = buffer == 0 ? m_directIo0 : m_directIo1;
        int &bytes = buffer == 0 ? m_bytes0 : m_bytes1;
        unsigned blocks = (m_size + m_sourceBlockSize - 1) / (unsigned)m_sourceBlockSize;
        if (blocks > m_sourceBlocks)
            blocks = m_sourceBlocks;
        data.m_blocks = blocks;
        data.m_request.m_flags = 1;
        data.m_request.m_position = m_readPosition;
        data.m_request.m_size = blocks * m_sourceBlockSize;
        data.m_request.m_physicalAddress = data.m_physicalAddress;
        data.m_request.m_address = data.m_address;
        int result = deviceControl(m_sourceFile, 0x8018020f, &data.m_request, 24, 0);
        if (result) {
            int blockSize = m_sourceBlockSize;
            trace.error(sDIOREADErrorRemainReadBytesSourceBlockSizeSourceBlocks, result, *errorNumber(), m_size, m_readPosition, blockSize, data.m_blocks);
            reportError(0x80);
            return;
        }
        bytes = data.m_blocks * m_sourceBlockSize;
        m_readPosition += bytes;
        m_size -= bytes;
        if (m_size < -m_sourceBlockSize)
            hbAssertFailed(780, sSourceFile);
        trace.info(sDIOReadBytesFromBufferRemains, bytes, buffer, m_size);
        if (m_size <= 0) {
            m_readPosition = m_fileSize;
            m_size = 0;
            m_sourceClosed = 1;
            trace.info(sDIOCloseSource);
            closeFile(m_sourceFile);
            m_sourceFile = -1;
        }
    } else if (!m_sourceClosed) {
        m_sourceClosed = 1;
        trace.info(sDIOCloseSource2);
        closeFile(m_sourceFile);
        m_sourceFile = -1;
    }
}

void CASWDLFileCopy::readBuffer(int buffer)
{
    CHBTrace trace(&copyTrace);
    if ((!m_sourceClosed || !m_fileFinished) && m_sourceFile != -1 && !m_failed && !m_isDone) {
        if (m_isDirectIo)
            readDirectIo(buffer);
        else
            read(buffer);
    }
}

void CASWDLFileCopy::startPostCheck()
{
    CHBTrace trace(&copyTrace);
    trace.info(sOpeningFileForPostCheck, m_target.c_str());
    m_isPostCheck = 1;
    if (m_sourceFile != -1) {
        closeFile(m_sourceFile);
        m_sourceFile = -1;
    }
    m_sourceFile = openFile(m_target.c_str(), 0, 0);
    CAGetFFSDataTarget directory;
    m_fileSize = directory.size(CSwdlString(m_target));
    if (m_fileSize < 0 || m_sourceFile == -1) {
        reportError(0x94);
        return;
    }
    m_size = m_fileSize;
    m_pending = m_fileSize;
    m_writePending = m_fileSize;
    m_sourceBlockSize = m_targetBlockSize;
    m_sourceBlocks = 0x10000 / (unsigned)m_sourceBlockSize;
    m_readPosition = 0;
    m_writePosition = 0;
}

int CASWDLFileCopy::supportsDirectIo(const CSwdlString &path, int file, int isWrite)
{
    CHBTrace trace(&copyTrace);
    CSwdlString directory = CASWDLFileCopyThread::parentDirectory(path);
    int i = m_directIoSupport.indexOf(directory);
    if (i != -1)
        return m_directIoSupport.at(i);
    int isSupported = ::supportsDirectIo(file, isWrite, isWrite ? m_targetBlockSize : m_sourceBlockSize);
    if (trace.isEnabled(64))
        trace.debug(sSupportsDio, directory.c_str(), isSupported);
    m_directIoSupport.insert(directory, isSupported);
    return isSupported;
}
