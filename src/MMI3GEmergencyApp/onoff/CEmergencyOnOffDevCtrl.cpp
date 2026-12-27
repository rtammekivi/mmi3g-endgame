#include <stdio.h>

#include "framework/core/base/HBError.hpp"
#include "framework/core/oswrapper/HBOperatingSystem.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "onoff/CEmergencyOnOffDevCtrl.hpp"
#include "onoff/CGraphicsInterface.hpp"
#include "swdl/CSwdlFile.hpp"

TRACE_SCOPE_DEF(project_devctrl_onoff_COnOffDevCtrl_processEvent);
TRACE_SCOPE_DEF(project_devctrl_onoff_COnOffDevCtrl_timerExpired);

void sleepMs(Int32 milliseconds);
void runScript(char const* pName);

inline void CEmergencyOnOffDevCtrl::enableWatchdog()
{
    mCommand.mWatchdogMode = 8;
    printf("Enabling IOC watchdog\n");
}

inline void CEmergencyOnOffDevCtrl::disableWatchdog()
{
    mCommand.mWatchdogMode = 7;
    printf("Disabling IOC watchdog\n");
}

void CEmergencyOnOffDevCtrl::checkFpgas()
{
    mAppFpgaValid = getFpgaVersion(0x40000) != 0;
    printf("App FPGA valid %d\n", mAppFpgaValid);
    mEmergencyFpgaValid = getFpgaVersion(0x100000) != 0;
    printf("Emergency FPGA valid %d\n", mEmergencyFpgaValid);
}

void CEmergencyOnOffDevCtrl::processEvent(COnOffIPCEvent const& event)
{
    TRACE_SCOPE(project_devctrl_onoff_COnOffDevCtrl_processEvent);
    SOnOffIpcStatus const& status = event.mStatus;
    printf("OnOff: process IPC event HWsample %u HWvariant %u FinalShutdown %u\n", status.getHwSample(),
        status.getHwVariant(), status.getFinalShutdown());
    if (status.getVersion() != 0x22)
    {
        localTraceServerScope.sendFormattedError(
            "COnOffDevCtrl::processEvent: event from OnOffIPC unknown IO-Ctrl version! ");
        printf("FATAL: Wrong IPC interface version %u - expected %u\n", status.getVersion(), 0x22);
        return;
    }
    if (!mAppFpgaValid && mEmergencyFpgaValid)
    {
        if (status.getState() != 6 && status.getHwSample() == 0 && status.getHwVariant() == 0)
        {
            printf("OnOff: reset into bolo mode to get hw info via IPC!!!\n");
            mCommand.mRequest = 4;
        }
        else if (status.getHwSample() != 0 && status.getHwVariant() != 0 && !mUpdateStarted)
        {
            mUpdateStarted = true;
            startUpdate(status.getHwSample(), status.getHwVariant());
            if (!mShutdownInitiated)
            {
                unregisterClient(this);
            }
        }
    }
    if (mShutdownInitiated && status.getFinalShutdown() == 1)
    {
        printf("Confirm shutdown to IOC\n");
        mCommand.mShutdownStatus = 2;
    }
}

void CEmergencyOnOffDevCtrl::onDeviceName(CHBString const& name, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: DeviceName %s\n", name.getBuffer());
        mDeviceName = name;
        if (mRegion.isEmpty())
        {
            mpDisplay->setDevice(mDeviceName.getBuffer());
        }
        else
        {
            mpDisplay->setDevice((mDeviceName + " (" + mRegion + ")").getBuffer());
        }
        mpDisplay->redraw();
    }
}

void CEmergencyOnOffDevCtrl::showImage()
{
    CHBString text;
    text.format("%d/%d %s -> V%d", mImageIndex, mMaxImages, mImageName.getBuffer(), mReleaseVersion);
    mpDisplay->setImage(text.getBuffer());
    mpDisplay->redraw();
}

void CEmergencyOnOffDevCtrl::onMaxImages(UInt8 const& images, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: Max images %d\n", images);
        mMaxImages = images;
        showImage();
    }
}

void CEmergencyOnOffDevCtrl::onImageIndex(UInt8 const& index, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: image index %d\n", index);
        mImageIndex = index;
        showImage();
    }
}

void CEmergencyOnOffDevCtrl::onError(Int32 const& error, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        mpDisplay->setError(true);
        CHBString text;
        if (error == 0)
            text = "No medium";
        else if (error == 1)
            text = "No metainfo";
        else if (error == 2)
            text = "Parse error";
        else if (error == 3)
            text = "Region error";
        else if (error == 4)
            text = "Variant error";
        else if (error == 5)
            text = "Read medium error";
        else if (error == 6)
            text = "Flash read error";
        else if (error == 7)
            text = "Flash erase error";
        else if (error == 8)
            text = "Flash CRC error";
        else if (error == 9)
            text = "Read info error";
        else if (error == 10)
            text = "Read info persistence error";
        else if (error == 11)
            text = "Invalid info";
        else if (error == 12)
            text = "Erase FPGA error";
        else if (error == 13)
            text = "Copy info to FPGA error";
        else if (error == 14)
            text = "Copy FSC to FPGA";
        else if (error == 15)
            text = "Copy Swdl data to FPGA";
        else if (error == 16)
            text = "Mount error";
        else if (error == 17)
            text = "Out of memory";
        else if (error == 18)
            text = "Metainfo CRC error";
        else if (error == 19)
            text = "Erase orphaned headers error";
        else if (error == 20)
            text = "Consistency error";
        else if (error == 21)
            text = "Start thread error";
        else if (error == 22)
            text = "Write signature error";
        else if (error == 23)
            text = "Flash CRC read error";
        else if (error == 24)
            text = "Unknwon flash error";
        else if (error == 25)
            text = "Flash write error";
        else if (error == 27)
            text = "Set FPGA info filled error";
        else if (error == 28)
            text = "File error";
        else if (error == 29)
            text = "Update FPGA flag (I) failed";
        else if (error == 30)
            text = "Update FPGA flag (II) failed";
        else if (error == 31)
            text = "New ifs root would overwrite emergency";
        else
            text = "<unknown error!>";
        printf("OnOff: error %s!!!\n", text.getBuffer());
        mpDisplay->setPhase(text.getBuffer());
        mpDisplay->redraw();
        setNotification(ATTRIBUTE_PHASE, false);
        setNotification(ATTRIBUTE_PROGRESS, false);
    }
}

void CEmergencyOnOffDevCtrl::onImageName(CHBString const& name, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: image name %s\n", name.getBuffer());
        mImageName = name;
        showImage();
    }
}

void CEmergencyOnOffDevCtrl::onReleaseVersion(UInt32 const& version, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: image release version %d\n", version);
        mReleaseVersion = version;
        showImage();
    }
}

void CEmergencyOnOffDevCtrl::onPhase(Int32 const& phase, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        CHBString text;
        if (phase == 1)
            text = "Read";
        else if (phase == 2)
            text = "Erase";
        else if (phase == 3)
            text = "Program";
        else if (phase == 4)
            text = "Scan metainfo";
        else if (phase == 5)
            text = "Check CRC";
        else
            text = "<unknwon phase!>";
        printf("OnOff: phase %s\n", text.getBuffer());
        mpDisplay->setPhase(text.getBuffer());
        mpDisplay->redraw();
    }
}

void CEmergencyOnOffDevCtrl::onProgress(UInt8 const& progress, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: Progress %.3d\n", progress);
        mpDisplay->setProgress(progress);
    }
}

void CEmergencyOnOffDevCtrl::onRegion(CHBString const& region, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        mRegion = region;
        if (mDeviceName.isEmpty())
        {
            mpDisplay->setDevice((CHBString("--- (") + mDeviceName + ")").getBuffer());
        }
        else
        {
            mpDisplay->setDevice((mDeviceName + " (" + mRegion + ")").getBuffer());
        }
        printf("OnOff: region '%s'\n", region.getBuffer());
        mpDisplay->redraw();
    }
}

void CEmergencyOnOffDevCtrl::onVariant(CHBString const& variant, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        printf("OnOff: variant %s\n", variant.getBuffer());
        mVariant = variant;
    }
}

void CEmergencyOnOffDevCtrl::onFileAccessStatus(bool const& isBlocked, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        mFileAccessBlocked = isBlocked;
        if (mFileAccessBlocked)
        {
            CHBString text;
            text.format("OnOff: Problem %s %s since %d s - still trying!\n", mFileAccessOpen ? "opening" : "reading",
                mFileAccessName.getBuffer(), mFileAccessDuration);
            printf("%s", text.getBuffer());
            text.format("Try %s %d %s", mFileAccessOpen ? "opening" : "reading", mFileAccessDuration,
                mFileAccessName.getBuffer());
            mpDisplay->setMessage(text.getBuffer());
            mpDisplay->setBlocked(true);
        }
        else
        {
            printf("OnOff: FileAccess for %s continues!\n", mFileAccessName.getBuffer());
            mpDisplay->setMessage("Please Wait...");
            mpDisplay->setBlocked(false);
        }
    }
}

void CEmergencyOnOffDevCtrl::onFileAccessType(bool const& isOpen, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        mFileAccessOpen = isOpen;
        printf("OnOff: Current file access type: %s\n", mFileAccessOpen ? "open" : "read");
    }
}

void CEmergencyOnOffDevCtrl::onFileAccessName(CHBString const& name, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        mFileAccessName = name;
        printf("OnOff: Current file access name: %s\n", mFileAccessName.getBuffer());
    }
}

void CEmergencyOnOffDevCtrl::onFileAccessDuration(UInt32 const& seconds, EHBAttributeState const& state)
{
    if (state == ATTRIBUTE_VALID)
    {
        mFileAccessDuration = seconds;
        CHBString text;
        text.format("OnOff: Problem %s %s since %d s - still trying!\n", mFileAccessOpen ? "opening" : "reading",
            mFileAccessName.getBuffer(), mFileAccessDuration);
        printf("%s", text.getBuffer());
        text.format("Try %s %d %s", mFileAccessOpen ? "open" : "read", mFileAccessDuration,
            mFileAccessName.getBuffer());
        mpDisplay->setMessage(text.getBuffer());
    }
}

void CEmergencyOnOffDevCtrl::sendCommand()
{
    static UInt8 sLastStatus = 0xff;
    if (!mIpc.isOpen())
    {
        mIpc.open("/dev/ipc/ch2", 2);
    }
    if (mCommand.mDisplayStatus != sLastStatus)
    {
        sLastStatus = mCommand.mDisplayStatus;
        printf("Set DisplayStatus to %d\n", mCommand.mDisplayStatus);
    }
    Int32 written = mIpc.write(&mCommand, sizeof(mCommand), 2000);
    if (written < 0)
    {
        return;
    }
}

bool CEmergencyOnOffDevCtrl::isDeveloperMode()
{
    CSwdlFileIn file;
    return file.exists("/HBpersistence/DeveloperMode", false);
}

void CEmergencyOnOffDevCtrl::printDeveloperMode()
{
    if (!isDeveloperMode())
    {
        printf("***********************************************************\n");
        printf("**  DeveloperMode is off!!!!                             **\n");
        printf("**  The system will shutdown soon!                       **\n");
        printf("**  DO NOT FLASH WITH SCRIPTS IN THIS MODE!!!            **\n");
        printf("***********************************************************\n");
        printf("**  You can enable DeveloperMode like this:              **\n");
        printf("**  echo dummy > /HBpersistence/DeveloperMode            **\n");
        printf("***********************************************************\n");
    }
    else
    {
        printf("******** DeveloperMode is on ******************************\n");
    }
}

void CEmergencyOnOffDevCtrl::showShutdown()
{
    bool developerMode = isDeveloperMode();
    CSwdlString text;
    if (developerMode && !mUpdateFailed)
    {
        text = "We will do nothing!";
        mShutdownTimer.stop();
        disableWatchdog();
    }
    else if (mShutdownTimer.getRemaining() != 0)
    {
        text << "Trigger shutdown in " << mShutdownTimer.getRemaining() << " sec!";
    }
    else
    {
        text = "Shutdown after BEM timeout...";
    }
    mpDisplay->setImage(text.getBuffer());
    mpDisplay->setError(!developerMode);
}

void CEmergencyOnOffDevCtrl::startEfsDriver()
{
    Int32 retries = 10;
    runScript("start_efs_driver.sh");
    sleepMs(500);
    CSwdlFileIn file;
    while (!file.isDirectory("/HBpersistence/SWDL", false) && retries > 0)
    {
        --retries;
        printf("Wait for HBpersistence...\n");
        sleepMs(500);
    }
    if (retries <= 0)
    {
        printf("HBpersistence is not available!\n");
    }
    else
    {
        printf("HBpersistence is available!\n");
    }
}

void CEmergencyOnOffDevCtrl::onFinished(bool success)
{
    if (success)
    {
        mpDisplay->setMessage("Update succeeded! Restarting soon...");
        mCommand.mRequest = 3;
        enableWatchdog();
        mUpdateSucceeded = true;
        mResetTimer.start(5000, 20);
    }
    else
    {
        mpDisplay->setError(true);
        startEfsDriver();
        if (isDeveloperMode())
        {
            mpDisplay->setMessage("Update failed! Retry after reset...");
            mResetTimer.start(60000, 20);
        }
        else
        {
            mUpdateFailed = true;
            mpDisplay->setMessage("Update failed! Trigger shutdown after countdown...");
            mShutdownTimer.start(1000, 60);
        }
    }
    mpDisplay->redraw();
}

void CEmergencyOnOffDevCtrl::start()
{
    UInt32 emergencyVersion = getFpgaVersion(0x100000);
    UInt32 emergencyRelease = getFpgaRelease(0x1c0000);
    fprintf(stderr, "\nEmergencyApp-MMI3G: version %s.%d.%d, date of build %02d.%02d.%04d\n", "22", emergencyRelease,
        emergencyVersion, 14, 10, 2009);
    mpDisplay->init();
    CHBString text;
    text.format("MMI3G EmApp %s.%d.%d", "22", emergencyRelease, emergencyVersion);
    mpDisplay->setHeadline(text.getBuffer());
    mpDisplay->setError(!mEmergencyFpgaValid);
    if (!mAppFpgaValid && mEmergencyFpgaValid)
    {
        mpDisplay->setDevice("Update in Progress");
        mpDisplay->setImage("Starting up.");
        mpDisplay->setMessage("Please Wait...");
    }
    else if (mAppFpgaValid)
    {
        printf("The FPGA for the application is valid!\n");
        printf("Emergency application will do nothing!\n");
        startEfsDriver();
        printDeveloperMode();
        mpDisplay->setDevice("AppFPGA is valid!");
        mShutdownTimer.start(1000, 60);
        showShutdown();
        if (!mEmergencyFpgaValid)
        {
            printf("Note: The emergency FPGA is invalid!\n");
            mpDisplay->setMessage("EmFPGA is invalid!");
        }
    }
    else if (!mEmergencyFpgaValid)
    {
        printf("The emergency FPGA is not valid!\n");
        printf("Emergency application will do nothing!\n");
        mpDisplay->setDevice("Em-FPGA is not valid!");
        mpDisplay->setImage("We will do nothing!");
    }
    mpDisplay->redraw();
}

void CEmergencyOnOffDevCtrl::countUpdate(CSwdlString const& fileName)
{
    Int32 count = 1;
    CSwdlFileIn in;
    CSwdlFileOut out;
    if (in.exists(fileName, false))
    {
        in.open(fileName, true, true);
        in.readLong(count);
        in.close();
        ++count;
    }
    out.create(fileName);
    out.open(fileName, true);
    out.writeLong(count);
}

void CEmergencyOnOffDevCtrl::writeResult()
{
    if (!isDeveloperMode())
    {
        if (mAppFpgaValid)
        {
            countUpdate("/HBpersistence/SWDL/Emergency/FpgaOK");
        }
        else
        {
            countUpdate("/HBpersistence/SWDL/Emergency/Update");
        }
    }
}

void CEmergencyOnOffDevCtrl::onTimer(CHBTimerEvent const& event)
{
    TRACE_SCOPE(project_devctrl_onoff_COnOffDevCtrl_timerExpired);
    if (mIpcTimer.isExpired(event))
    {
        sendCommand();
    }
    else if (mResetTimer.isExpired(event))
    {
        mCommand.mRequest = 3;
        enableWatchdog();
    }
    else if (mShutdownTimer.isExpired(event))
    {
        if (mShutdownTimer.getRemaining() < 30)
        {
            enableWatchdog();
        }
        if (mShutdownTimer.getRemaining() == 0)
        {
            writeResult();
            mShutdownInitiated = true;
            registerClient(this);
            mCommand.mRequest = 18;
            printf("Initiate shutdown (after BEM timeout)...\n");
        }
        showShutdown();
        mpDisplay->redraw();
    }
}

CEmergencyOnOffDevCtrl::CEmergencyOnOffDevCtrl(CHBString const& threadName)
    : CSPEmergencySwdlDevCtrlClientBase("EmergencySwdlDevCtrl"), mIpcTimer(*this, "EmergencyDevCtrlIpc"),
      mShutdownTimer(*this, "EmergencyDevCtrlShutdown"), mResetTimer(*this, "EmergencyDevCtrlReset"),
      mIpcThread(HBOSTypes::noThreadContextID), mUpdateSucceeded(false), mUpdateStarted(false),
      mpDisplay(new CGraphicsInterface), mMaxImages(0), mImageIndex(0), mReleaseVersion(0), mFileAccessBlocked(false),
      mFileAccessOpen(false), mFileAccessDuration(0), mReserved0(0), mReserved1(0), mAppFpgaValid(false),
      mEmergencyFpgaValid(false), mShutdownInitiated(false), mUpdateFailed(false)
{
    for (Int32 i = 0; i < 1; ++i)
    {
        checkFpgas();
    }
    setNotification(ATTRIBUTE_DEVICE_NAME, true);
    setNotification(ATTRIBUTE_MAX_IMAGES, true);
    setNotification(ATTRIBUTE_IMAGE_INDEX, true);
    setNotification(ATTRIBUTE_ERROR, true);
    setNotification(ATTRIBUTE_IMAGE_NAME, true);
    setNotification(ATTRIBUTE_RELEASE_VERSION, true);
    setNotification(ATTRIBUTE_PHASE, true);
    setNotification(ATTRIBUTE_PROGRESS, true);
    setNotification(ATTRIBUTE_REGION, true);
    setNotification(ATTRIBUTE_VARIANT, true);
    setNotification(ATTRIBUTE_FILE_ACCESS_STATUS, true);
    setNotification(ATTRIBUTE_FILE_ACCESS_TYPE, true);
    setNotification(ATTRIBUTE_FILE_ACCESS_NAME, true);
    setNotification(ATTRIBUTE_FILE_ACCESS_DURATION, true);
    registerClient(this);
    mIpcThread = startOnOffIpcThread(threadName.getBuffer());
    mCommand.mVersion = 0x22;
    mCommand.mResetReason = 3;
    mCommand.mDisplayStatus = 2;
    mCommand.mRequest = 0;
    mCommand.mReserved0 = 0;
    mCommand.mReserved1 = 0;
    disableWatchdog();
    mIpcTimer.start(500, CSwdlTimer::UNLIMITED);
}

CEmergencyOnOffDevCtrl::~CEmergencyOnOffDevCtrl()
{
    setNotification(ATTRIBUTE_DEVICE_NAME, false);
    setNotification(ATTRIBUTE_MAX_IMAGES, false);
    setNotification(ATTRIBUTE_IMAGE_INDEX, false);
    setNotification(ATTRIBUTE_ERROR, false);
    setNotification(ATTRIBUTE_IMAGE_NAME, false);
    setNotification(ATTRIBUTE_RELEASE_VERSION, false);
    setNotification(ATTRIBUTE_PHASE, false);
    setNotification(ATTRIBUTE_PROGRESS, false);
    setNotification(ATTRIBUTE_REGION, false);
    setNotification(ATTRIBUTE_VARIANT, false);
    setNotification(ATTRIBUTE_FILE_ACCESS_STATUS, false);
    setNotification(ATTRIBUTE_FILE_ACCESS_TYPE, false);
    setNotification(ATTRIBUTE_FILE_ACCESS_NAME, false);
    setNotification(ATTRIBUTE_FILE_ACCESS_DURATION, false);
    if (mIpcThread != HBOSTypes::noThreadContextID)
    {
        CHBThread::join(mIpcThread);
        mIpcThread = HBOSTypes::noThreadContextID;
    }
    mIpcTimer.stop();
    mResetTimer.stop();
    if (mpDisplay != 0)
    {
        delete mpDisplay;
        mpDisplay = 0;
    }
}

static void runOnOffIpc(void*, CHBThread* pThread)
{
    COnOffIPC worker;
    pThread->run(worker);
}

HBOSTypes::ThreadContextID startOnOffIpcThread(char const* pName)
{
    return CHBThread::start(runOnOffIpc, 0, pName);
}
