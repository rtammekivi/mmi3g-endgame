/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CSwdlSignalD1Ev=0x08c7b570 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN14CASWDLFileCopyD0Ev=0x0864d0cc _ZN14CASWDLFileCopyD1Ev=0x0864d230 _ZN16CSwdlDirectIoMapD1Ev=0x0864d0b4 _ZN24CASWDLFileCopyCheckpointD1Ev=0x0864c4e4 _ZN7CHBListIhED1Ev=0x0804d504 _ZN9CHBStringD1Ev=0x08077774 _ZTV14CASWDLFileCopy=0x095b1a38 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 */
#include "CASWDLFileCopy.h"

int closeFile(int file) __asm__("FUN_086e8aac");
int unmapMemory(void *address, unsigned size) __asm__("FUN_086e9968");

CASWDLFileCopy::~CASWDLFileCopy()
{
    if (m_buffer0) {
        delete[] m_buffer0;
        m_buffer0 = 0;
    }
    if (m_buffer1) {
        delete[] m_buffer1;
        m_buffer1 = 0;
    }
    if (m_sourceFile != -1) {
        closeFile(m_sourceFile);
        m_sourceFile = -1;
    }
    if (m_targetFile != -1) {
        closeFile(m_targetFile);
        m_targetFile = -1;
    }
    if (m_directIo0.m_isMapped) {
        unmapMemory(m_directIo0.m_address, 0x10000);
        m_directIo0.m_isMapped = 0;
    }
    if (m_directIo1.m_isMapped) {
        unmapMemory(m_directIo1.m_address, 0x10000);
        m_directIo1.m_isMapped = 0;
    }
}
