/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN6CHBJobC2Ev=0x08c78038 _ZN10CHddMgrJobC1ERK16CHddMgrRequesteriPK9CHBStringii=0x08533ad4 _ZTV10CHddMgrJob=0x09551e28 _ZN15CTimeoutHandlerC1Ev=0x0853ce98 */
#include "CHddMgrJob.h"

CHddMgrJob::CHddMgrJob(const CHddMgrRequester &requester, int command, const CHBString *path, int option, int data)
    : m_requester(requester), m_command(command), m_option(option), m_data(data), m_connection(0)
{
    if (path)
        m_path = *path;
    m_connection = hddMgrConnection();
}
