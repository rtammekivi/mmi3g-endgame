/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: memcpy=0x08049910 __udivdi3_i4=0x0804c428 __sdivsi3_i4=0x08048e3c */
#include "CGMmeRipImpl.h"

enum ECopyUnits { COPYUNITS_NONE, COPYUNITS_TIME, COPYUNITS_BYTES };

void CGMmeRipImpl::onCopyStatus(const CMediaCopyStatusMessage &message)
{
    CMediaCopyStatus status = message.event().status();
    if (status.m_sourceFileId != 0 && m_encodingState == ENCODINGSTATE_RUNNING) {
        m_currentFileId = status.m_sourceFileId;
        CRipProgress progress;
        progress.m_copyId = status.m_queueId;
        progress.m_sourceFileId = status.m_sourceFileId;
        progress.m_destinationFileId = status.m_destinationFileId;
        progress.m_timePos = -1;
        progress.m_duration = -1;
        progress.m_bytePos = (unsigned long long)-1;
        progress.m_totalBytes = (unsigned long long)-1;
        progress.m_percent = 0;
        if (status.m_units == COPYUNITS_TIME) {
            progress.m_timePos = status.m_position;
            progress.m_duration = status.m_length;
            if (progress.m_duration > 0)
                progress.m_percent = progress.m_timePos * 100 / progress.m_duration;
        }
        if (status.m_units == COPYUNITS_BYTES) {
            progress.m_bytePos = status.m_position;
            progress.m_totalBytes = status.m_length;
            if (progress.m_totalBytes > 0)
                progress.m_percent = progress.m_bytePos * 100 / progress.m_totalBytes;
        }
        if (!status.m_units)
            progress.m_percent = status.m_units;
        m_if.updateProgress(progress);
    }
}
