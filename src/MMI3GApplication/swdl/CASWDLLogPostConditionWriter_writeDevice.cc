/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: */
#include "CASWDLLogPostConditionWriter.h"
#include "CSWFile.h"

void CASWDLLogPostConditionWriter::writeDevice(CSWFileWriter *writer, const CSWString &device, int number)
{
    short count = writeApplications(0, device, number, 1) + writeRemaining(0, device, number, 1);
    if (!writer->write(count)) {
        setFailed();
        return;
    }
    writeApplications(writer, device, number, 0);
    writeRemaining(writer, device, number, 0);
}
