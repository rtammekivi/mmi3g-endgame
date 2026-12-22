/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringD1Ev=0x08609ae0 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc */
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"

void CASWDLLogPostMissingWriter::write()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileWriter writer;
    if (!writer.open(container->blockMissingFile(), 0) || !writer.write((unsigned char)0) || !writer.write(container->release())
        || !writer.write(container->user()) || !writer.close()) {
    }
}
