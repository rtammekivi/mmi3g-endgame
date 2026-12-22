/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CASWDLFileCopy.h"

void CASWDLFileCopy::writeBuffer(int buffer)
{
    if (!m_isPostCheck && m_writePending > 0 && m_targetFile != -1 && !m_failed && !m_isDone) {
        if (m_isDirectIo)
            writeDirectIo(buffer);
        else
            write(buffer);
    }
    writeCheckpoints();
}
