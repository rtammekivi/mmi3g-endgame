/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 */
#include "CASWDLLogPostConditionWriter.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWDownloadEventList.h"

int CASWDLLogPostConditionWriter::writeRemaining(CSWFileWriter *writer, const CSWString &device, int number, int countOnly)
{
    short cleared = 0;
    if (!device.empty()) {
        unsigned i = 0;
        CSWString name;
        CSWString application;
        CSWString version;
        CSWDownloadEventList *events = swdlContainer()->events();
        unsigned count = events->count();
        for (; i < count; i++) {
            CSWDownloadEvent &event = events->at(i);
            application = event.m_application;
            if (!(device != event.m_device) && number == event.m_number && application.empty()) {
                event.m_retries.removeAll();
                cleared++;
            }
        }
    }
    return 0;
}
