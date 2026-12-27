#include <stdio.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "onoff/CEmergencyOnOffDevCtrl.hpp"
#include "swdl/CSwdlFlash.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLMainUVersions_getFpgaVersion);

UInt32 findMark(UInt32 address, CSwdlString const& startMark, CSwdlString const& endMark);
Int32 getReleaseDate(char const* pHeader);

UInt32 getFpgaVersion(UInt32 address)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLMainUVersions_getFpgaVersion);
    UInt8 header[4];
    CSwdlFlash flash;
    if (flash.access(CSwdlFlash::READ, address, sizeof(header), header) != 0)
    {
        localTraceServerScope.sendFormattedMessage("Read fpga header failed\n");
        return 0;
    }
    if (header[0] != '.' || header[1] != 'H' || header[2] != 'D' || header[3] != 'G')
    {
        printf("Fpga header is not 0x4744482e (0x%x%x%x%x)!\n", header[3], header[2], header[1], header[0]);
        do
        {
            localTraceServerScope.sendFormattedMessage("Fpga header is not 0x4744482e (0x%x%x%x%x)!\n", header[3],
                header[2], header[1], header[0]);
        } while (0);
        return 0;
    }
    UInt32 offset = findMark(address, CSwdlString(".HGR"), CSwdlString(".HGD"));
    if (offset == 0)
    {
        localTraceServerScope.sendFormattedMessage("Couldn't get fpga offset!\n");
        return 0;
    }
    char info[256 + 1];
    if (flash.access(CSwdlFlash::READ, offset, 256, info) != 0)
    {
        localTraceServerScope.sendFormattedMessage("Read fpga info failed!\n");
        return 0;
    }
    return getReleaseDate(info);
}
