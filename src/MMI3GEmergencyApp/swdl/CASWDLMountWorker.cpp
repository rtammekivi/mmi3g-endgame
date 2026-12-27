#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CAProcessTableHelper.hpp"
#include "swdl/CASWDLMountWorker.hpp"
#include "swdl/CSWDLMountEvent.hpp"
#include "swdl/CSwdlFile.hpp"
#include "swdl/SWDLMountHelper.hpp"
#include "swdl/SwdlRetry.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLMountWorker_execute);

static UInt32 const sMaxRetries = 9;
static Int32 const sRetryDelay = 50;
static bool sIsCifsStarted = false;
static bool sIsNfs2Started = false;
static bool sIsNfs3Started = false;

CASWDLMountWorker::~CASWDLMountWorker()
{
}

Int32 CASWDLMountWorker::execute()
{
    Int32 delay = -1;
    TRACE_SCOPE(project_devctrl_swdl_CASWDLMountWorker_execute);
    ESwdlMountResult result = MOUNT_RESULT_NONE;
    localTraceServerScope.sendFormattedMessage("CASWDLMountWorker -- action: %d", mAction);
    switch (mAction)
    {
    case MOUNT:
        if (mRetries <= sMaxRetries)
        {
            if (mountDevice(mMount))
            {
                result = MOUNT_RESULT_MOUNTED;
            }
            else
            {
                ++mRetries;
                delay = sRetryDelay;
            }
        }
        else if (mMount.getType() == CSwdlMount::NFS)
        {
            if (!sIsNfs3Started)
            {
                sIsNfs3Started = true;
                CAProcessTableHelper processTable;
                CSwdlFileIn file;
                bool exists = file.exists("/usr/sbin/dhcp.client", false);
                bool isRunning = processTable.isRunning("dhcp.client");
                if (exists == true && isRunning == false)
                {
                    runCommand("/usr/sbin/dhcp.client -unbi en5 -t 1 &");
                    localTraceServerScope.sendFormattedMessage("starting process '/usr/sbin/dhcp.client'");
                    mRetries = 0;
                }
                else if (isRunning == true)
                {
                    localTraceServerScope.sendFormattedMessage("process '/usr/sbin/dhcp.client' already started");
                }
                else if (exists == false)
                {
                    localTraceServerScope.sendFormattedMessage("file '/usr/sbin/dhcp.client' does not exist");
                }
                exists = file.exists("/usr/sbin/fs-nfs3", false);
                isRunning = processTable.isRunning("fs-nfs3");
                if (exists == true && isRunning == false)
                {
                    runCommand("/usr/sbin/fs-nfs3 &");
                    localTraceServerScope.sendFormattedMessage("starting process '/usr/sbin/fs-nfs3'");
                    mRetries = 0;
                }
                else if (isRunning == true)
                {
                    localTraceServerScope.sendFormattedMessage("process '/usr/sbin/fs-nfs3' already started");
                }
                else if (exists == false)
                {
                    localTraceServerScope.sendFormattedMessage("file '/usr/sbin/fs-nfs3' does not exist");
                }
                delay = sRetryDelay;
            }
            else if (!sIsNfs2Started)
            {
                sIsNfs2Started = true;
                mMount.setOptions("");
                CAProcessTableHelper processTable;
                CSwdlFileIn file;
                bool exists = file.exists("/usr/sbin/fs-nfs2", false);
                bool isRunning = processTable.isRunning("fs-nfs2");
                if (exists == true && isRunning == false)
                {
                    runCommand("/usr/sbin/fs-nfs2 &");
                    localTraceServerScope.sendFormattedMessage("starting process '/usr/sbin/fs-nfs2'");
                    mRetries = 0;
                }
                else if (isRunning == true)
                {
                    localTraceServerScope.sendFormattedMessage("process '/usr/sbin/fs-nfs2' already started");
                }
                else if (exists == false)
                {
                    localTraceServerScope.sendFormattedMessage("file '/usr/sbin/fs-nfs2' does not exist");
                }
                delay = sRetryDelay;
            }
            else
            {
                result = MOUNT_RESULT_MOUNT_FAILED;
            }
        }
        else if (mMount.getType() == CSwdlMount::CIFS && !sIsCifsStarted)
        {
            sIsCifsStarted = true;
            CAProcessTableHelper processTable;
            CSwdlFileIn file;
            bool exists = file.exists("/usr/sbin/fs-cifs", false);
            bool isRunning = processTable.isRunning("fs-cifs");
            if (exists == true && isRunning == false)
            {
                runCommand("/usr/sbin/fs-cifs &");
                localTraceServerScope.sendFormattedMessage("starting process '/usr/sbin/fs-cifs'");
                mRetries = 0;
            }
            else if (isRunning == true)
            {
                localTraceServerScope.sendFormattedMessage("process '/usr/sbin/fs-cifs' already started");
            }
            else if (exists == false)
            {
                localTraceServerScope.sendFormattedMessage("file '/usr/sbin/fs-cifs' does not exist");
            }
            delay = sRetryDelay;
        }
        else
        {
            result = MOUNT_RESULT_MOUNT_FAILED;
        }
        break;
    case REMOUNT:
        if (mRetries <= sMaxRetries)
        {
            if (remountDevice(mMount, true))
            {
                result = MOUNT_RESULT_MOUNTED;
            }
            else
            {
                ++mRetries;
                delay = sRetryDelay;
            }
        }
        else
        {
            result = MOUNT_RESULT_MOUNT_FAILED;
        }
        break;
    case UNMOUNT:
        if (mRetries <= sMaxRetries)
        {
            if (unmountDevice(mMount, true))
            {
                result = MOUNT_RESULT_UNMOUNTED;
            }
            else
            {
                ++mRetries;
                delay = sRetryDelay;
            }
        }
        else
        {
            result = MOUNT_RESULT_UNMOUNT_FAILED;
        }
        break;
    default:
        break;
    }
    if (delay == -1)
    {
        CSWDLMountEvent::send(result);
        localTraceServerScope.sendFormattedMessage("CSWDLMountEvent::sendEvent( %d )", result);
        terminate();
    }
    return delay;
}
