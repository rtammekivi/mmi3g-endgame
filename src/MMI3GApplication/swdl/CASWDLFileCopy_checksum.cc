/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivsi3_i4=0x0804a33c */
#include "CASWDLFileCopy.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"

extern const char sSourceFile[] __asm__("s_095b1a48");
extern const char sDIOUpdateChksumBytesFromBufferRemains[] __asm__("s_095b1cf0");
extern const char sDIOAddToCRC[] __asm__("s_095b1d2c");
extern const char sText[] __asm__("s_095b1d3c");
extern const char sDIOUpdateChksumBytesFromBufferRemains2[] __asm__("s_095b1d40");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

void CASWDLFileCopy::updateChecksum(int buffer)
{
    CHBTrace trace(&copyTrace);
    if (m_pending <= 0 || m_failed || m_isDone)
        return;
    if (!m_info)
        hbAssertFailed(542, sSourceFile);
    unsigned checksumSize = m_info->m_checksumSize;
    unsigned bytes = buffer == 0 ? m_bytes0 : m_bytes1;
    const unsigned char *data = (const unsigned char *)(buffer != 0 ? m_buffer1 : m_buffer0);
    trace.info(sDIOUpdateChksumBytesFromBufferRemains, bytes, buffer, m_pending, m_remaining);
    int isCopying = m_targetFile != -1;
    if (checksumSize && ((isCopying && m_info->m_checkMode == 2) || (!isCopying && m_info->m_checkMode == 3 && m_isPostCheck))) {
        unsigned i;
        CSwdlString text(sDIOAddToCRC);
        text.setDecimal(0).setWidth(1);
        for (i = 0; i < 20; i++) {
            if (i >= bytes)
                break;
            text << (int)data[i];
        }
        if (trace.isEnabled(64))
            trace.debug(sText, text.c_str());
        for (i = 0; i < bytes; i++) {
            if (m_checkCrc && m_checkedTotal == 0 && !checkCrc(0))
                return;
            m_crc.update(data[i]);
            m_checkedBytes++;
            m_checkedTotal++;
            m_pending--;
            m_remaining--;
            if (isCopying) {
                m_bytesCopied++;
                m_offset++;
            }
            if (m_checkedBytes % checksumSize == 0 || m_remaining == 0)
                m_checkCrc = 1;
            if (m_checkCrc && ((m_checkedTotal & 0xffff) == 0 || m_remaining == 0) && !checkCrc(0))
                return;
        }
    } else {
        m_pending -= bytes;
        if (isCopying) {
            m_bytesCopied += bytes;
            m_offset += bytes;
        }
    }
    addProgress(bytes, m_fileSize, isCopying);
}

void CASWDLFileCopy::updateChecksumDirectIo(int buffer)
{
    CHBTrace trace(&copyTrace);
    if (m_pending <= 0 || m_failed || m_isDone)
        return;
    if (!m_info)
        hbAssertFailed(449, sSourceFile);
    unsigned checksumSize = m_info->m_checksumSize;
    int bytes = buffer != 0 ? m_bytes1 : m_bytes0;
    if (bytes > m_pending)
        bytes = m_pending;
    CSwdlDirectIoBuffer &data = buffer != 0 ? m_directIo1 : m_directIo0;
    trace.info(sDIOUpdateChksumBytesFromBufferRemains2, bytes, buffer, m_pending, m_remaining, *(const unsigned char *)data.m_address);
    int isCopying = m_targetFile != -1;
    if (checksumSize && ((isCopying && m_info->m_checkMode == 2) || (!isCopying && m_info->m_checkMode == 3 && m_isPostCheck))) {
        unsigned i;
        CSwdlString text(sDIOAddToCRC);
        text.setDecimal(0).setWidth(1);
        for (i = 0; i < 20; i++) {
            if (i >= (unsigned)bytes)
                break;
            text << (int)((const unsigned char *)data.m_address)[i];
        }
        if (trace.isEnabled(64))
            trace.debug(sText, text.c_str());
        for (i = 0; i < (unsigned)bytes; i++) {
            if (m_checkCrc && m_checkedTotal == 0 && !checkCrc(1))
                return;
            m_crc.update(((const unsigned char *)data.m_address)[i]);
            m_checkedBytes++;
            m_checkedTotal++;
            m_pending--;
            m_remaining--;
            if (isCopying) {
                m_bytesCopied++;
                m_offset++;
            }
            if (m_checkedBytes % checksumSize == 0 || m_remaining == 0)
                m_checkCrc = 1;
            if (m_checkCrc && ((m_checkedTotal & 0xffff) == 0 || m_remaining == 0) && !checkCrc(1))
                return;
        }
    } else {
        m_pending -= bytes;
        if (isCopying) {
            m_bytesCopied += (unsigned)bytes;
            m_offset += bytes;
        }
    }
    addProgress(bytes, m_fileSize, isCopying);
}
