/* asmtree-syms: _ZTV6CInGps=0x08090218 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Ei=0x080484b4 _ZN6CInGpsC1EiPKcS1_ii=0x080613dc _ZN6CInGpsD1Ev=0x0806153c _ZN6CInGpsD0Ev=0x080615d0 _ZN6CSeActC2EiPKcS1_S1_=0x080880e0 _ZN6CSeActC1EiPKcS1_S1_=0x08088114 _ZN6CSeActD2Ev=0x08088148 _ZN6CSeActD1Ev=0x08088168 _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN9CGpsStateC1Ev=0x0807d570 _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <devctl.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include "CInGps.h"
#include "CContainer.h"
#include "CGpsLog.h"
#include "CTrace.h"

extern const char *gpsDevice __asm__("d_080997bc");
CContainer *rootObject() __asm__("FUN_08048abc");

extern CClassInfo inGpsClass __asm__("d_0809b524");
extern CClassInfo inGpsCastClass __asm__("d_0809abac");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern int inGpsType __asm__("d_0809b528");
extern int readErrors __asm__("d_080997c0");

void sleepMs(int ms) __asm__("FUN_080822f8");
void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");


class CTimerService {
public:
    static CTimerService *instance() __asm__("FUN_08048b28");
    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
};

struct GpsVersion {
    unsigned hwModel;
    unsigned hwVersion;
    unsigned long swVersion;
    unsigned long cfgVersion;
    char cfgName[32];
    char swName[30];
    char hwName[10];
    char aux1[30];
    char aux2[30];
};

const char *CInGps::className()
{
    const char *n = inGpsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CInGps::thread()
{
    return &mThread;
}

CInGps::CInGps(int id, const char *name, const char *b, int prio, int policy)
    : CSeAct(id, name, b, ""), CThreadOwner(), mThread(prio, policy), mFd(-1),
      m0(0), mPollMs(100), mOpenErrors(0), mReopens(0), mTimer(-1), mTimerMs(10000), mTimerStarts(0),
      md48(), mf4c(-1), mPos(0x7c000101, "", "", "")
{
    memset(mBuf, 0, sizeof mBuf);
    memset(m8d8, 0, sizeof m8d8);
    memset(m9e4, 0, sizeof m9e4);
    memset(mb94, 0, sizeof mb94);
    memset(&md48, 0, sizeof md48);
    rootObject()->addMember(&mPos, 0);
    mPos.addListener(this, -1);
}

CInGps::~CInGps()
{
    close(mFd);
}

int CInGps::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

void CInGps::threadExit(int timeout)
{
    mThread.stop(timeout);
}

int CInGps::isA(const void *type)
{
    if (type == &inGpsType)
        return 1;
    return CSeAct::isA(type);
}


CIOSObject *CInGps::cast(const CClassInfo *info)
{
    if (info == &inGpsCastClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CSeAct::cast(info);
}

int CInGps::openDevice(int fd0, int flags)
{
    int fd = open(gpsDevice, flags, 0666);
    int err = errno;
    if (fd == -1) {
        if (mOpenErrors <= 5) {
            mOpenErrors++;
            debugErr("can't open(2) (%s), (%s)\n", gpsDevice, strerror(err));
        }
    } else {
        mf4c = 1;
        debugErr("GPS Device opened: %s\n", gpsDevice);
        if (mTimerMs != 0) {
            if (mTimerStarts != 0)
                debugErr("ERROR! GPS Timer for devctrl was previously %i times started\n", mTimerStarts);
            debugStd("start GPS Timer for devctrl\n");
            startTimer(&mTimer, mTimerMs);
            rootObject()->member(0x20314)->invalidate();
            rootObject()->member(0x20315)->invalidate();
            rootObject()->member(0x20313)->invalidate();
            rootObject()->member(0xbd317)->invalidate();
        }
    }
    return fd;
}

int CInGps::isRegularFile(int fd)
{
    struct stat st;
    int ret = 0;
    if (fd != -1 && fstat(fd, &st) == 0 && (st.st_mode & S_IFMT) == S_IFREG)
        ret = 1;
    return ret;
}

int CInGps::getVersion(int fd)
{
    GpsVersion v;
    char buf[12];
    int r = devctl(fd, 0xc0040503, &v, sizeof v, 0);
    if (r != 0) {
        debugErr("error FLEXGPS_DRV_IOCTL_GET_GPS_VERSIONS, %s\n", strerror(r));
        return 1;
    }
    if (snprintf(buf, sizeof buf, "%lu", v.swVersion) == -1)
        debugErr("error FLEXGPS_DRV_IOCTL_GET_GPS_VERSIONS snprintf, %s\n", strerror(0));
    rootObject()->member(0x20314)->update(CValue(buf), -1);
    if (snprintf(buf, sizeof buf, "%u", v.hwVersion) == -1)
        debugErr("error FLEXGPS_DRV_IOCTL_GET_GPS_VERSIONS snprintf, %s\n", strerror(0));
    rootObject()->member(0x20315)->update(CValue(buf), -1);
    if (snprintf(buf, sizeof buf, "%u", v.hwModel) == -1)
        debugErr("error FLEXGPS_DRV_IOCTL_GET_GPS_VERSIONS snprintf, %s\n", strerror(0));
    rootObject()->member(0x20313)->update(CValue(buf), -1);
    debugStd("FLEXGPS_DRV_IOCTL_GET_GPS_VERSIONS info\n");
    debugStd("IS_HW_Modell  = %u\n", v.hwModel);
    debugStd("IS_HW_Version = %u\n", v.hwVersion);
    debugStd("IS_SW_Version = %lu\n", v.swVersion);
    debugStd("Konfig_VersNr = %lu\n", v.cfgVersion);
    debugStd("Konfig_VersName = %s\n", v.cfgName);
    debugStd("SW_Vers = %s\n", v.swName);
    debugStd("HW_Vers = %s\n", v.hwName);
    debugStd("Aux_Vers1 = %s\n", v.aux1);
    debugStd("Aux_Vers2 = %s\n", v.aux2);
    return 0;
}


int CInGps::threadRun()
{
    if (mPos.mValue.intValue() != 0) {
        sleepMs(mPollMs);
        return 1;
    }
    memset(mBuf, 0, sizeof mBuf);
    if (mFd == -1) {
        mFd = reopen(mFd, O_RDWR);
        if (mFd == -1) {
            if (mOpenErrors <= 5)
                debugErr("wrong GPSDEVICE descriptor = %i, open retry in 1000ms\n", mFd);
            sleepMs(1000);
        }
        mf50 = isRegularFile(mFd);
        if (mf50 == 1)
            mf4c = 1;
        return 1;
    }
    int n;
    if (mf50 != 0) {
        int len;
        if (read(mFd, mBuf, 4) == -1)
            debugErr("GPS file read failed %s\n", strerror(errno));
        memcpy(&len, mBuf, 4);
        int l = len;
        int size = l + 12;
        int got = read(mFd, mBuf + 4, size);
        if (size != got)
            n = -1;
        else
            n = l + 16;
    } else {
        int t = getTimeMs();
        n = read(mFd, mBuf, sizeof mBuf);
        checkTimeDbg(t, 900, "Ndr::CInGps read");
        CGpsLog::instance()->write(1, 0, getTimeMs(), mBuf, n);
    }
    int err = errno;
    if (n == -1) {
        readErrors += 2;
        if (readErrors == 101) {
            debugInfo("read GPS data bytes(%i), err=(%i),%s, mFdRead=(%d)\n", n, err, strerror(err), mFd);
            readErrors = 0;
        }
        close(mFd);
        mFd = -1;
        return 1;
    }
    if (n == 0) {
        lseek(mFd, 0, SEEK_SET);
        return 1;
    }
    debugInfo("read GPS data bytes(%i), mFdRead=(%d), lastRecErrors=(%i)\n", n, mFd, readErrors);
    readErrors = 0;
    mfd4.setBytes(mBuf, n);
    int t1 = getTimeMs();
    lock(id());
    int t2 = getTimeMs();
    update(mfd4, -1);
    int t3 = getTimeMs();
    notifyListeners();
    int t4 = getTimeMs();
    unlock();
    int t5 = getTimeMs();
    if (t5 - t1 > 1)
        debugErr("Ndr::CInGps::runLoop time too long! time1-5: %ld %ld %ld %ld %ld,(%ld) id=0x%x\n",
                 t1, t2, t3, t4, t5, t5 - t1, id());
    return 1;
}

int CInGps::getFlashState(int fd)
{
    int state = -1;
    if (fd > 0) {
        int r = devctl(fd, 0xc004051d, 0, 0, &state);
        if (r != 0) {
            debugErr("error FLEXGPS_DRV_IOCTL_GET_GPS_FLASH_AVAILABILITY, %s\n", strerror(r));
            state = -1;
        } else {
            debugStd("flexGPS_getFlashState returns (%d)\n", state);
        }
    } else {
        debugErr("FLEXGPS_DRV_IOCTL_GET_GPS_FLASH_AVAILABILITY failed due to invalid file descriptor\n");
    }
    return state;
}

void CInGps::onTimer(int *t)
{
    if (*t != mTimer) {
        debugErr("CInGPS: wrong timer handle\n");
        return;
    }
    mTimerStarts--;
    debugStd("flexGPS_getGPS_Version\n");
    getVersion(mFd);
    int s = getFlashState(mFd);
    if (s >= 0) {
        switch (s) {
        case 0:
            rootObject()->member(0xbd317)->update(CValue(0), -1);
            debugStd("flexGPS_getFlashState...GPS_FLASH_OK\n");
            break;
        case 1:
            rootObject()->member(0xbd317)->update(CValue(1), -1);
            debugErr("flexGPS_getFlashState...GPS_FLASH_ERROR\n");
            break;
        case 3:
            startTimer(&mTimer, mTimerMs);
            debugStd("flexGPS_getFlashState...GPS_FLASH_EAGAIN, retrying later\n");
            break;
        default:
            debugStd("flexGPS_getFlashState...undefined result (%ld)\n", s);
            break;
        }
    } else {
        debugStd("flexGPS_getFlashState...failed\n");
    }
}

void CInGps::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    CValue &v = src->value(-1);
    debugInfo("COutNavCore: id=(%08x)\n", arg);
    if (arg == 0x7c000101) {
        int on = v.intValue();
        mPos.update(CValue(on), -1);
        if (on) {
            close(mFd);
            mFd = -1;
        }
    }
}

int CInGps::getDrvState(int fd)
{
    int state = -1;
    if (fd > 0) {
        int r = devctl(fd, 0xc004051b, 0, 0, &state);
        if (r != 0) {
            debugErr("error FLEXGPS_DRV_IOCTL_GET_DRV_STATE, %s\n", strerror(r));
            state = -1;
        } else {
            debugStd("flexGPS_getDrvState returns (%d)\n", state);
        }
    } else {
        debugErr("FLEXGPS_DRV_IOCTL_GET_DRV_STATE failed due to invalid file descriptor\n");
    }
    return state;
}

int CInGps::setReset(int mode)
{
    int r = -1;
    if (mFd > 0) {
        r = devctl(mFd, 0xc0040502, &mode, 4, 0);
        if (r != 0)
            debugErr("FLEXGPS_DRV_IOCTL_RESET_GPS_HW error (%s)\n", strerror(r));
    } else {
        debugErr("FLEXGPS_DRV_IOCTL_RESET_GPS_HW failed due to invalid file descriptor\n");
    }
    rootObject()->member(0x20672)->update(CValue(r), -1);
    rootObject()->member(0x20672)->notifyListeners();
    return r;
}

int CInGps::update(const CValue &v, int id)
{
    if (id == 0x20671) {
        int m = v.intValue();
        int r = setReset(m);
        debugErr("CInGPS: flexGPS_setReset with reason/result (%ld/%ld[%s])\n", m, r, strerror(r));
        return 1;
    }
    return CSeAct::update(v, id);
}

int CInGps::startTimer(int *handle, int ms)
{
    *handle = CTimerService::instance()->start(handle, ms, this);
    mTimerStarts++;
    return *handle != -1;
}


void staticInit(int init, int prio) __asm__("FUN_08062440");
void globalInit() __asm__("FUN_080624bc");
void globalExit() __asm__("FUN_080624d8");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        inGpsType = newType();
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&inGpsClass, "CInGPS");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&inGpsClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

int CInGps::reopen(int fd, int flags)
{
    register int f __asm__ ("r5") = fd;
    if (f == -1) {
        CInGpsCfg *c = (CInGpsCfg *)&m0;
        fd = openDevice(f, flags);
        if (fd == -1 && ++c->mReopens == 10) {
            CTrace::instance();
            CTrace::point(0x578, 14);
            CTrace::log(5, "can't open a !gps device!\n");
            c->mReopens = 0;
        }
    }
    return fd;
}
