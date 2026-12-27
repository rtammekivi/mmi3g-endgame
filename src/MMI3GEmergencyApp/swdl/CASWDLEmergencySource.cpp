#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CASWDLEmergencySource.hpp"
#include "swdl/CASWDLEmergencySourceEvent.hpp"
#include "swdl/CASWDLMountWorker.hpp"
#include "swdl/CSwdlFile.hpp"
#include "swdl/SwdlAssert.hpp"
#include "swdl/SwdlRetry.hpp"
#include "swdl/THBWorkerStarter.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_mount);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_getFirstServer);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_getIpOfNfsServer);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_getNfsPath);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_processEventMount);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_processEventTimer);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_getMedialauncherMountPoint);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_getSdcardMountPoint);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencySource_importData);

CHBEventInfo CASWDLEmergencySourceEvent::sInfo("CASWDLEmergencySourceEvent");

CHBString CASWDLEmergencySource::sDirectory("");
CHBString CASWDLEmergencySource::sMountThreadName("SwdlDevCtrlMountWorkerThread");
CHBString CASWDLEmergencySource::sNfsServer("");
CHBString CASWDLEmergencySource::sNfsPath("");

static Int32 sNextID = 0;

typedef THBWorkerStarter2<CASWDLMountWorker, CASWDLMountWorker::EAction, CSwdlMount> MountWorkerStarter;

void CASWDLEmergencySource::setFileAccess(CASWDLFileAccess* pFileAccess)
{
    mpFileAccess = pFileAccess;
}

CHBString CASWDLEmergencySource::getNfsPath()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_getNfsPath);
    CSwdlString path("/usr/HBexportTarget/Audi_NG3/SWDL");
    if (!sNfsPath.isEmpty())
    {
        path = CSwdlString(sNfsPath);
    }
    else if (!mNfsPath.isEmpty())
    {
        path = CSwdlString(mNfsPath);
    }
    else
    {
        CHBString fileName("/HBpersistence/SWDL/NfsPath");
        CSwdlFileIn file;
        if (!file.open(fileName, true, true))
        {
            if (localTraceServerScope.isTraceFlagSet(0x40))
            {
                localTraceServerScope.sendMessageUnconditionally(
                    "opening file %s for Nfs path failed - we're using the default %s!", fileName.getBuffer(),
                    path.getBuffer());
            }
            return path.getString();
        }
        if (!file.readLine(path))
        {
            if (localTraceServerScope.isTraceFlagSet(0x40))
            {
                localTraceServerScope.sendMessageUnconditionally(
                    "reading file %s for NfsServer IP failed - we're using the default %s!", fileName.getBuffer(),
                    path.getBuffer());
            }
            return path.getString();
        }
        path.trimmed();
    }
    return CHBString(path.getBuffer());
}

void CASWDLEmergencySource::setPath(CSwdlString const& releasePath)
{
    if (!releasePath.isEmpty())
    {
        mReleasePath = releasePath;
    }
    CSwdlString path;
    if (mReleasePath.isEmpty())
    {
        path = mRootPath;
    }
    else if (mReleasePath.startsWith("./"))
    {
        path = mRootPath + mReleasePath.substr(1);
    }
    else
    {
        path = mReleasePath;
    }
    mpFileAccess->setPath(path);
}

bool CASWDLEmergencySource::getMedialauncherMountPoint(EMassStorageClass storageClass, CHBString& mountPoint,
    bool isFirst)
{
    CHBString tag;
    if (storageClass == MASS_STORAGE_USB)
    {
        tag = "ADD_USB_MSD_";
    }
    else if (storageClass == MASS_STORAGE_SDC)
    {
        tag = "ADD_SDC_MSD_";
    }
    else
    {
        return false;
    }
    Int32 handle = retryOpen("/dev/medialauncher", O_RDWR, 0);
    if (handle != -1)
    {
        mIsMedialauncherRunning = true;
        printf("Src: Medialauncher is running\n");
        char text[20];
        if (retryWriteAll(handle, itoa(storageClass, text, 10), 4) == -1)
        {
            retryClose(handle);
            return false;
        }
        char reply[500];
        UInt32 size;
        bool isFound = false;
        while ((size = retryReadAll(handle, reply, sizeof(reply))) != 0)
        {
            if (size == static_cast<UInt32>(-1) || reply[0] != 'A')
            {
                break;
            }
            UInt32 position = 0;
            while (!isFound && position < size)
            {
                char path[50];
                if (sscanf(&reply[position], (tag + CHBString("%[^\n]")).getBuffer(), path) != 1)
                {
                    ++position;
                }
                else
                {
                    if (storageClass == MASS_STORAGE_SDC)
                    {
                        CSwdlString name(path);
                        if ((isFirst && !name.startsWith("/mnt/sdcard1")) || (!isFirst && !name.startsWith("/mnt/sdcard2")))
                        {
                            position += name.length();
                            continue;
                        }
                    }
                    if (retryAccess((CHBString(path) + CHBString("/metainfo2.txt")).getBuffer(), 0, 0) == 0)
                    {
                        mountPoint = path;
                        isFound = true;
                    }
                    else
                    {
                        position += strlen(path) + 13;
                    }
                }
            }
            if (position < size)
            {
                break;
            }
            retryClose(handle);
            return false;
        }
        retryClose(handle);
        return isFound;
    }
    printf("Src: Medialauncher is not running\n");
    mIsMedialauncherRunning = false;
    return false;
}

bool CASWDLEmergencySource::getSdcardMountPoint(CHBString& mountPoint, bool isFirst)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_getSdcardMountPoint);
    return getMedialauncherMountPoint(MASS_STORAGE_SDC, mountPoint, isFirst);
}

bool CASWDLEmergencySource::getUsbMountPoint(CHBString& mountPoint)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_getMedialauncherMountPoint);
    return getMedialauncherMountPoint(MASS_STORAGE_USB, mountPoint, false);
}

void CASWDLEmergencySource::setUseSubDirs(UInt32 subDir)
{
    if (subDir != 0 || mSubDir != 0)
    {
        if (subDir != 0)
        {
            mSubDir = subDir;
        }
        CSwdlString path;
        if (mReleasePath.isEmpty())
        {
            path = mRootPath;
        }
        else if (mReleasePath.startsWith("./"))
        {
            path = mRootPath + mReleasePath.substr(1);
        }
        else
        {
            path = mReleasePath;
        }
        path << "/" << mSubDir;
        mpFileAccess->setPath(path);
    }
}

void CASWDLEmergencySource::setRootPath(CSwdlString const& path)
{
    mRootPath = path;
    mpFileAccess->setPath(mRootPath);
}

void CASWDLEmergencySource::mountCd()
{
    CSwdlFileIn file;
    bool isCdAvailable = file.isDirectory("/dev/cd0", false);
    bool isFsAvailable = file.isDirectory("/dev/fs0", false);
    if (isCdAvailable && isFsAvailable && !mIsCdMounted)
    {
        runCommand("/bin/mount /dev/cd0 /fs/cd0 &");
        mIsCdMounted = true;
    }
    else
    {
        printf("Delay mount internal drive %d %d\n", isCdAvailable, isFsAvailable);
    }
}

CASWDLEmergencySource::~CASWDLEmergencySource()
{
    CSWDLMountEventClient::remove(this);
}

CASWDLEmergencySource::CASWDLEmergencySource(ISwdlMountListener* pListener)
    : mIsNfs(false),
      mThreadID(HBOSTypes::noThreadContextID),
      mpListener(pListener),
      mMedium(MEDIUM_CD),
      mServerIndex(-1),
      mState(STATE_IDLE),
      mIsActive(true),
      mID(sNextID++),
      mTimer(*this, (CSwdlString("SWDLSource") << mID).getString()),
      mCifsTimer(*this, (CSwdlString("SWDLSourceCifs") << mID).getString()),
      mSubDir(0),
      mStep(0),
      mMaxSubDir(0),
      mpFileAccess(0),
      mIsMedialauncherRunning(false),
      mCifsMounts(0),
      mIsCdMounted(false)
{
    CSWDLMountEventClient::add(this);
}

CHBString CASWDLEmergencySource::getNextServer()
{
    ++mServerIndex;
    if (mServerIndex < mServers.size())
    {
        return mServers.get(mServerIndex);
    }
    return CHBString("");
}

bool CASWDLEmergencySource::parse(CSwdlVector<CSwdlString> const& lines)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_importData);
    CHBString source;
    mPath = "";
    CSwdlString line;
    CSwdlString unused;
    mSubDir = 0;
    mStep = 1;
    mMaxSubDir = 0;
    for (Int32 i = 0; i < lines.getSize(); ++i)
    {
        line = lines[i];
        line.trimmed();
        if (line.indexOf("Source = ") == 0)
        {
            source = line.substr(9).getBuffer();
        }
        else if (line.indexOf("Path = ") == 0)
        {
            mPath = line.substr(7);
        }
        else if (line.indexOf("ReleasePath = ") == 0)
        {
            if (static_cast<UInt32>(line.length()) > 14)
            {
                mReleasePath = line.substr(14);
            }
            else
            {
                mReleasePath = "";
            }
        }
        else if (line.indexOf("UseSubDir = ") == 0)
        {
            UInt32 value = 0;
            if (static_cast<UInt32>(line.length()) > 12 && sscanf(line.substr(12).getBuffer(), "%u", &value) == 1)
            {
                mSubDir = value;
            }
        }
        else if (line.indexOf("CurrentStep = ") == 0)
        {
            UInt32 value = 0;
            if (static_cast<UInt32>(line.length()) > 14 && sscanf(line.substr(14).getBuffer(), "%u", &value) == 1)
            {
                mStep = value;
            }
        }
        else if (line.indexOf("MaxSubDir = ") == 0)
        {
            UInt32 value = 0;
            if (static_cast<UInt32>(line.length()) > 12 && sscanf(line.substr(12).getBuffer(), "%u", &value) == 1)
            {
                mMaxSubDir = value;
            }
        }
    }
    if (!((mSubDir != 0 && mMaxSubDir != 0) || (mSubDir == 0 && mMaxSubDir == 0)))
    {
#line 891
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    printf("Import: Sourcepath = %s, ReleasePath = %s, SubDir = %u/%u, Step = %u\n", mPath.getBuffer(),
        mReleasePath.getBuffer(), mSubDir, mMaxSubDir, mStep);
    if (source == CHBString("CD"))
    {
        mMedium = MEDIUM_CD;
        localTraceServerScope.sendFormattedMessage("Import: Server is internal drive");
    }
    else if (source.getStart() == source.find(CHBString("NFS:")))
    {
        mMedium = MEDIUM_NFS;
        mServer = source.getRight(source.getLength() - 4);
        mNfsPath = mPath.getBuffer();
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Import: Server is NFS (%s - %s)", mServer.getBuffer(),
                mNfsPath.getBuffer());
        }
    }
    else if (source.getStart() == source.find(CHBString("FS:")))
    {
        mMedium = MEDIUM_DIRECTORY;
        mDirectory = source.getRight(source.getLength() - 3);
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Import: Server is FS (%s)", mDirectory.getBuffer());
        }
    }
    else if (source == CHBString("USB"))
    {
        mMedium = MEDIUM_USB;
        localTraceServerScope.sendFormattedMessage("Import: Server is USB");
    }
    else if (source == CHBString("SD1"))
    {
        mMedium = MEDIUM_SD1;
        localTraceServerScope.sendFormattedMessage("Import: Server is SD card 1");
    }
    else if (source == CHBString("SD2"))
    {
        mMedium = MEDIUM_SD2;
        localTraceServerScope.sendFormattedMessage("Import: Server is SD card 2");
    }
    else if (source.getStart() == source.find(CHBString("CIFS:")))
    {
        char host[200];
        char share[400];
        char user[50];
        char password[50];
        if (sscanf(source.getBuffer(), "CIFS:%[^;];%[^;];%[^;];%s", host, share, user, password) == 4)
        {
            mMedium = MEDIUM_CIFS;
            mCifsHost = host;
            mCifsShare = share;
            mCifsUser = user;
            mCifsPassword = password;
            localTraceServerScope.sendFormattedMessage("Import: Server is CIFS: %s %s %s %s", mCifsHost.getBuffer(),
                mCifsShare.getBuffer(), mCifsUser.getBuffer(), mCifsPassword.getBuffer());
        }
        else
        {
            localTraceServerScope.sendFormattedError("Import of server failed: %s", source.getBuffer());
            return false;
        }
    }
    else
    {
        localTraceServerScope.sendFormattedError("Import: Unknown server %s", source.getBuffer());
        return false;
    }
    return true;
}

CHBString CASWDLEmergencySource::getFirstServer()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_getFirstServer);
    mServerIndex = -1;
    mServers.clear();
    CSwdlFileIn file;
    CHBString fileName("/proc/boot/server.cfg");
    if (!file.open(fileName.getBuffer(), true, true))
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("opening file %s for getting possible servers failed!",
                fileName.getBuffer());
        }
        return CHBString("");
    }
    CSwdlString line;
    while (file.readLine(line))
    {
        char name[32];
        char space[20];
        char server[32];
        if (sscanf(line.getBuffer(), "%[^ \t]%[ \t]%[^ \t\r\n]", name, space, server) == 3)
        {
            localTraceServerScope.sendFormattedMessage("Adding possible server %s.", server);
            mServers.push_back(CHBString(server));
        }
    }
    return getNextServer();
}

CHBString CASWDLEmergencySource::getIpOfNfsServer()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_getIpOfNfsServer);
    mServerIndex = -1;
    if (!sNfsServer.isEmpty())
    {
        return sNfsServer;
    }
    if (!mServer.isEmpty())
    {
        return mServer;
    }
    CSwdlString fileName("/HBpersistence/SWDL/NfsServer");
    CSwdlString server;
    CSwdlFileIn file;
    if (!file.open(fileName, true, true))
    {
        server = CSwdlString(getFirstServer());
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally(
                "opening file '%s' for NfsServer IP failed - we're trying the default servers, starting with %s!",
                fileName.getBuffer(), server.getBuffer());
        }
        return server.getString();
    }
    if (!file.readLine(server))
    {
        server = CSwdlString(getFirstServer());
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally(
                "reading file %s for NfsServer IP failed -  we're trying the default servers, starting with %s!",
                fileName.getBuffer(), server.getBuffer());
        }
        return server.getString();
    }
    server.trimmed();
    return CHBString(server.getBuffer());
}

void CASWDLEmergencySource::notify(bool isAvailable)
{
    CASWDLEmergencySourceEvent::send(CASWDLEmergencySourceState(isAvailable));
}

void CASWDLEmergencySource::onMediumMounted(CHBString mountPoint)
{
    if (mMedium < MEDIUM_CD || mMedium > MEDIUM_CIFS)
    {
#line 1420
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    setRootPath(mountPoint);
    mPath = "/";
    notify(true);
}

void CASWDLEmergencySource::onTimer(CHBTimerEvent const& event)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_processEventTimer);
    if (mTimer.isExpired(event))
    {
        CHBString mountPoint;
        bool isMounted;
        if (mMedium == MEDIUM_USB)
        {
            isMounted = getUsbMountPoint(mountPoint);
        }
        else if (mMedium == MEDIUM_SD1 || mMedium == MEDIUM_SD2)
        {
            isMounted = getSdcardMountPoint(mountPoint, mMedium == MEDIUM_SD1);
        }
        else
        {
            if (mMedium != MEDIUM_CD)
            {
#line 505
                doCheapAssert(__LINE__, HB_SOURCE_FILE);
            }
            CSwdlFileIn file;
            isMounted = file.isDirectory("/fs/cd0", false);
            if (isMounted)
            {
                printf("Src: mount from CD OK\n");
                mountPoint = "/fs/cd0";
            }
            else if (mTimer.getRemaining() == 0)
            {
                printf("Src: mount from CD failed - we give up\n");
            }
            else
            {
                if (!mIsCdMounted)
                {
                    mountCd();
                    mTimer.start(1000, 20);
                }
                printf("Src: mount from CD ... still waiting...\n");
                return;
            }
        }
        if (isMounted)
        {
            mTimer.stop();
            onMediumMounted(mountPoint);
            printf("Src: mount OK\n");
        }
        else if (mIsMedialauncherRunning && mTimer.getRemaining() == 0)
        {
            mState = STATE_FAILED;
            printf("Src: mount failed (medium unavailable 2)\n");
            notify(false);
        }
        else
        {
            printf("Medialauncher running %d, Timer amount %u", mIsMedialauncherRunning, mTimer.getRemaining());
        }
    }
    else if (mCifsTimer.isExpired(event))
    {
        CSwdlFileIn file;
        if (mCifsTimer.getRemaining() == 0)
        {
            mState = STATE_FAILED;
            notify(false);
        }
        else if (file.exists(mCifsMountPoint + CHBString("/metainfo2.txt"), false))
        {
            onMediumMounted(mCifsMountPoint);
            mCifsTimer.stop();
        }
        else if (mCifsTimer.getRemaining() % 20 == 0)
        {
            CSwdlString user(mCifsUser);
            Int32 colon = user.lastIndexOf(":", 0);
            if (colon == -1)
            {
#line 575
                doCheapAssert(__LINE__, HB_SOURCE_FILE);
            }
            CHBString domain(user.substr(0, colon).getString());
            CHBString name(user.substr(colon + 1).getString());
            CHBString command;
            command.format("fs-cifs -d %s //%s:/%s %s %s %s &", domain.getBuffer(), mCifsHost.getBuffer(),
                mCifsShare.getBuffer(), mCifsMountPoint.getBuffer(), name.getBuffer(), mCifsPassword.getBuffer());
            system(command.getBuffer());
            localTraceServerScope.sendFormattedMessage("Trying to mount windows share (%s)", command.getBuffer());
            mCifsTimer.start(500, 120);
        }
    }
}

void CASWDLEmergencySource::processEvent(CSWDLMountEvent const& event)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_processEventMount);
    if (!mIsActive)
    {
        localTraceServerScope.sendFormattedMessage("MountEvent is ignored - not active!");
        return;
    }
    CHBThread::join(mThreadID);
    if (event.getResult() == MOUNT_RESULT_MOUNTED)
    {
        localTraceServerScope.sendFormattedMessage("MountOK.");
        notify(true);
    }
    else if (mIsNfs)
    {
        mCurrentServer = getNextServer();
        if (mCurrentServer.isEmpty())
        {
            mState = STATE_FAILED;
            printf("Src: mount failed\n");
            notify(false);
            mIsNfs = false;
        }
        else
        {
            CHBString mountPoint;
            mountPoint = "/mnt/SWDL-NFS";
            CHBString path(getNfsPath());
            mPath = CSwdlString(path);
            CHBString nfsSource;
            nfsSource.format("%s:%s", mCurrentServer.getBuffer(), path.getBuffer());
            if (localTraceServerScope.isTraceFlagSet(0x40))
            {
                localTraceServerScope.sendMessageUnconditionally("Trying to connect to NFS (%s)",
                    nfsSource.getBuffer());
            }
            CSwdlMount mount(nfsSource, mountPoint, 1, CSwdlMount::NFS, CHBString(""));
            if ((mThreadID = MountWorkerStarter::start(CASWDLMountWorker::MOUNT, mount, sMountThreadName.getBuffer()))
                == HBOSTypes::noThreadContextID)
            {
                mState = STATE_FAILED;
                printf("Src: mount failed (invalad TID)\n");
                notify(false);
                mIsNfs = false;
            }
        }
    }
    else
    {
        mState = STATE_FAILED;
        printf("Src: mount failed (medium unavailable)\n");
        notify(false);
    }
}

void CASWDLEmergencySource::mount(ESwdlMedium const& medium)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencySource_mount);
    mIsNfs = false;
    mMedium = medium;
    if (!sDirectory.isEmpty())
    {
        onMediumMounted(sDirectory);
        printf("Src: mount OK\n");
        mPath = CSwdlString(sDirectory);
    }
    else if (medium == MEDIUM_DIRECTORY)
    {
        mpFileAccess->setPath(mDirectory);
        printf("Src: mount OK\n");
        notify(true);
        mPath = CSwdlString(mDirectory);
    }
    else if (medium == MEDIUM_NFS)
    {
        localTraceServerScope.sendFormattedMessage("mounting NFS");
        mIsNfs = true;
        CHBString mountPoint;
        mountPoint = "/mnt/SWDL-NFS";
        mpFileAccess->setPath(mountPoint);
        mCurrentServer = getIpOfNfsServer();
        CHBString path(getNfsPath());
        mPath = CSwdlString(path);
        CHBString nfsSource;
        nfsSource.format("%s:%s", mCurrentServer.getBuffer(), path.getBuffer());
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Trying to connect to NFS (%s)", nfsSource.getBuffer());
        }
        CSwdlMount mount(nfsSource, mountPoint, 1, CSwdlMount::NFS, CHBString(""));
        if ((mThreadID = MountWorkerStarter::start(CASWDLMountWorker::MOUNT, mount, sMountThreadName.getBuffer()))
            == HBOSTypes::noThreadContextID)
        {
            mState = STATE_FAILED;
            printf("Src: mount failed  (medium unavailable 3)\n");
            notify(false);
        }
    }
    else if (medium == MEDIUM_CD)
    {
        mpFileAccess->setPath("/fs/cd0");
        mPath = "/";
        CSwdlFileIn file;
        if (file.isDirectory("/fs/cd0", false))
        {
            localTraceServerScope.sendFormattedMessage("/fs/cd0 already exists - thus we're using this directory");
            printf("Src: mount from CD OK\n");
            onMediumMounted("/fs/cd0");
        }
        else
        {
            mountCd();
            mTimer.start(1000, 8);
        }
    }
    else if (medium == MEDIUM_USB)
    {
        localTraceServerScope.sendFormattedMessage("Using USB as server");
        CHBString mountPoint;
        if (!getUsbMountPoint(mountPoint))
        {
            if (mIsMedialauncherRunning)
            {
                printf("Src: mount failed. Retry once in 1 s\n");
                mTimer.start(1000, 1);
                return;
            }
            printf("Src: start timer\n");
            mTimer.start(500, 30);
            return;
        }
        onMediumMounted(mountPoint);
        printf("Src: mount OK\n");
    }
    else if (medium == MEDIUM_SD1 || medium == MEDIUM_SD2)
    {
        localTraceServerScope.sendFormattedMessage("Using SDCard %d as server", medium == MEDIUM_SD1 ? 1 : 2);
        CHBString mountPoint;
        if (!getSdcardMountPoint(mountPoint, medium == MEDIUM_SD1))
        {
            if (mIsMedialauncherRunning)
            {
                printf("Src: mount failed. Retry once in 1 s\n");
                mTimer.start(1000, 1);
                return;
            }
            printf("Src: start timer\n");
            mTimer.start(500, 30);
            return;
        }
        onMediumMounted(mountPoint);
        printf("Src: mount OK\n");
    }
    else if (medium == MEDIUM_CIFS)
    {
        ++mCifsMounts;
        mCifsMountPoint.format("/mnt/SWDL-cifs%u", mCifsMounts);
        CSwdlString user(mCifsUser);
        Int32 colon = user.lastIndexOf(":", 0);
        if (colon != -1)
        {
            CHBString domain(user.substr(0, colon).getString());
            CHBString name(user.substr(colon + 1).getString());
            CHBString command;
            command.format("fs-cifs -d %s //%s:/%s %s %s %s &", domain.getBuffer(), mCifsHost.getBuffer(),
                mCifsShare.getBuffer(), mCifsMountPoint.getBuffer(), name.getBuffer(), mCifsPassword.getBuffer());
            system(command.getBuffer());
            localTraceServerScope.sendFormattedMessage("Trying to mount windows share (%s)", command.getBuffer());
            mCifsTimer.start(500, 120);
        }
        else
        {
#line 375
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            localTraceServerScope.sendFormattedError("Mount for fs-cifs failed: Domain:User not found in '%s'",
                mCifsUser.getBuffer());
            mState = STATE_FAILED;
            notify(false);
        }
    }
    else
    {
        mState = STATE_FAILED;
        printf("Src: mount failed (unknown server %d)\n", medium);
        notify(false);
    }
}
