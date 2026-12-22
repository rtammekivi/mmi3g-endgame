/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZplRK9CHBStringS1_=0x0806a180 _ZdlPv=0x0807e414 _ZTV20CMediaDetectorWorker=0x094f82e0 _ZN20CMediaDetectorWorkerC1ERK20CMediaDetectorConfig=0x083d1cf4 _ZN20CMediaDetectorWorkerD0Ev=0x083d1b58 _ZN20CMediaDetectorWorkerD1Ev=0x083d1bfc _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN15CHBWorkerThreadD2Ev=0x08c78280 _ZN20CMediaDetectorConfigC1ERKS_=0x083d2d1c _ZN20CMediaDetectorConfigD1Ev=0x083d2c58 _ZN23CMediaDetectorWatchListC1Ei=0x083d1cdc _ZN23CMediaDetectorWatchListD1Ev=0x083d1b40 _ZN24CMediaDetectorMountpointC1Ev=0x08467838 _ZN24CMediaDetectorMountpointC1ERK9CHBStringS2_S2_RKi=0x08467884 _ZN24CMediaDetectorMountpointD1Ev=0x08467b40 _ZN9CIODeviceC1Ev=0x0807ff34 _ZN9CIODeviceD1Ev=0x0807ff4c open=0x0804cc5c close=0x0804d12c read=0x0804af98 select=0x08049f30 memset=0x0804b7cc __get_errno_ptr=0x0804acc0 */
#include "CGMediaDetectorWorker.h"

struct fd_set {
    int m_bits[8];
};

struct timeval {
    int tv_sec;
    int tv_usec;
};

extern "C" {
void *memset(void *data, int value, unsigned size);
int open(const char *path, int flags, ...);
int close(int file);
int read(int file, void *data, unsigned size);
int select(int count, fd_set *readSet, fd_set *writeSet, fd_set *errorSet, timeval *timeout);
int *__get_errno_ptr();
}

#define errno (*__get_errno_ptr())
#define FD_SETSIZE 256
#define FD_ZERO(set) memset(set, 0, sizeof(*(set)))
#define FD_SET(file, set) ((set)->m_bits[(unsigned)(file) >> 5] |= 1 << ((file) & 31))
#define FD_ISSET(file, set) (((set)->m_bits[(unsigned)(file) >> 5] >> ((file) & 31)) & 1)

enum {
    DCMD_GET_MOUNTPOINT = 0x41000212,
    DCMD_GET_DEVICE_NAME = 0x41000210,
    DEVICE_TIMEOUT = 5000,
    O_NONBLOCK = 0x80
};

extern const CHBTraceInfo traceOpenRules __asm__("d_09cda054");
extern const CHBTraceInfo traceMatched __asm__("d_09cda06c");
extern const CHBTraceInfo traceExecute __asm__("d_09cda078");
extern const CHBTraceInfo traceDestroy __asm__("d_09cda084");
extern const CHBTraceInfo traceCreate __asm__("d_09cda090");
extern const char sOpenRuleFailed[] __asm__("s_094f8354");
extern const char sSeparator[] __asm__("s_094f836c");
extern const char sRuleOpened[] __asm__("s_094f8370");
extern const char sEmpty[] __asm__("d_094f838c");
extern const char sSendMountpoint[] __asm__("s_094f8390");
extern const char sSendDevice[] __asm__("s_094f83a8");
extern const char sReadFailed[] __asm__("s_094f83c0");
extern const char sOpenDeviceFailed[] __asm__("s_094f8414");
extern const char sNotInitialised[] __asm__("s_094f844c");
extern const char sWatching[] __asm__("s_094f8460");
extern const char sFileTooLarge[] __asm__("s_094f8484");
extern const char sSelectFailed[] __asm__("s_094f84ac");
extern const char sFileData[] __asm__("s_094f84e0");

CMediaDetectorWorker::CMediaDetectorWorker(const CMediaDetectorConfig &config)
    : m_watches(config.m_rules.count()), m_changeRule(config.m_changeRule), m_pollInterval(config.m_pollInterval),
      m_isOpened(0), m_config(config)
{
    CHBTrace trace(&traceCreate);
}

CMediaDetectorWorker::~CMediaDetectorWorker()
{
    CHBTrace trace(&traceDestroy);
    for (int i = 0; i < m_watches.count(); i++)
        close(m_watches[i].m_file);
}

int CMediaDetectorWorker::openRules()
{
    CHBTrace trace(&traceOpenRules);
    if (m_isOpened == 1)
        return 1;
    m_isOpened = 1;
    for (int i = 0; i < m_config.m_rules.count(); i++) {
        int file = 0;
        CHBString path = m_config.m_path + CHBString(sSeparator) + m_config.m_rules[i];
        file = open(path.c_str(), O_NONBLOCK);
        if (file == -1) {
            m_isOpened = 0;
            trace.info(sOpenRuleFailed, path.c_str());
            return m_isOpened;
        }
        trace.info(sRuleOpened, path.c_str());
        const CHBString &rule = m_config.m_rules[i];
        CMediaDetectorMountpoint mountpoint(rule, CHBString(sEmpty), CHBString(sEmpty), MEDIADETECTORSTATE_UNMATCHED);
        m_watches.add(file, mountpoint);
    }
    return m_isOpened;
}

void CMediaDetectorWorker::onRuleMatched(int file, const CMediaDetectorMountpoint &mountpoint, const CHBString &device)
{
    CHBTrace trace(&traceMatched);
    CIODevice handle;
    if (handle.open(device.c_str(), 1)) {
        char buffer[256];
        if (handle.control(DCMD_GET_MOUNTPOINT, buffer, sizeof(buffer), 0, DEVICE_TIMEOUT)) {
            CHBString mountPath(buffer);
            CMediaDetectorMountpoint found(mountpoint.m_rule, device, mountPath, MEDIADETECTORSTATE_MATCHED);
            found.send();
            trace.info(sSendMountpoint, found.m_rule.c_str(), found.m_device.c_str(), found.m_mountPath.c_str(),
                       found.m_state);
        } else if (handle.control(DCMD_GET_DEVICE_NAME, buffer, sizeof(buffer), 0, DEVICE_TIMEOUT)) {
            CHBString name(buffer);
            CMediaDetectorMountpoint found(mountpoint.m_rule, name, device, MEDIADETECTORSTATE_MATCHED);
            found.send();
            trace.info(sSendDevice, found.m_rule.c_str(), found.m_device.c_str(), found.m_mountPath.c_str(),
                       found.m_state);
        } else {
            trace.error(sReadFailed, device.c_str(), mountpoint.m_rule.c_str(), errno);
        }
        handle.close();
    } else {
        trace.error(sOpenDeviceFailed, device.c_str(), mountpoint.m_rule.c_str(), errno);
    }
}

int CMediaDetectorWorker::execute()
{
    CHBTrace trace(&traceExecute);
    int result = 0;
    if (!openRules()) {
        trace.info(sNotInitialised);
        return m_pollInterval;
    }
    if (!m_watches.count())
        return m_pollInterval;
    trace.info(sWatching, m_watches.count());
    int maxFile = 0;
    int isTooLarge = 0;
    fd_set files;
    FD_ZERO(&files);
    for (int i = 0; i < m_watches.count(); i++) {
        int file = m_watches[i].m_file;
        if (file < FD_SETSIZE) {
            if (file > maxFile)
                maxFile = file;
            FD_SET(file, &files);
        } else {
            isTooLarge = 1;
            trace.info(sFileTooLarge, file, m_watches[i].m_mountpoint.m_rule.c_str(), FD_SETSIZE);
        }
    }
    if (isTooLarge) {
        CMediaDetectorMountpoint().send();
        return m_pollInterval;
    }
    timeval timeout;
    timeout.tv_sec = m_pollInterval / 1000;
    timeout.tv_usec = 0;
    switch (select(maxFile + 1, &files, 0, 0, &timeout)) {
    case -1:
        trace.info(sSelectFailed);
        CMediaDetectorMountpoint().send();
        result = m_pollInterval;
        break;
    case 0:
        break;
    default:
        for (int i = 0; i < m_watches.count(); i++) {
            int file = m_watches[i].m_file;
            if (FD_ISSET(file, &files)) {
                char buffer[256];
                if (read(file, buffer, sizeof(buffer)) > 0) {
                    if (m_watches[i].m_mountpoint.m_rule == m_changeRule) {
                        trace.info(sFileData, file, buffer);
                        onRulesChanged(CHBString(buffer), m_changeRule);
                    } else {
                        onRuleMatched(file, m_watches[i].m_mountpoint, CHBString(buffer));
                    }
                }
                buffer[0] = 0;
            }
        }
        break;
    }
    return result;
}
