/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c open=0x0804cc5c devctl=0x0804acdc strerror=0x080491bc close=0x0804d12c memset=0x0804b7cc strncpy=0x0804b1ac read=0x0804af98 select=0x08049f30 _ZN18CMediaLauncherInfoC1Ev=0x089c39a8 _ZN18CMediaLauncherInfoC1ERKi=0x089c3a30 _ZN18CMediaLauncherInfoD1Ev=0x089c3cb8 _ZN18CMediaLauncherInfoC1ERK18EMediaLauncherSync=0x089c3abc _ZN18CMediaLauncherInfoC1ERKiS1_S1_RK21CMediaLauncherRequest=0x089c3bec _ZN18CMediaLauncherInfoC1ERKiS1_S1_S1_S1_RKhS3_S3_=0x089c3b48 _ZN19CMediaLauncherEventC1Ev=0x089c452c _ZN19CMediaLauncherEventC1ERK18CMediaLauncherInfo=0x089c4804 _ZN19CMediaLauncherEventD1Ev=0x089c4514 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CMediaLauncher.h"

extern "C" int open(const char *path, int flags, ...);
extern "C" int devctl(int fd, int command, void *data, unsigned size, int *info);
extern "C" int close(int fd);
extern "C" char *strerror(int error);
extern "C" void *memset(void *data, int value, unsigned size);
extern "C" int read(int fd, void *data, unsigned size);
extern "C" int select(int count, CFileSet *read, CFileSet *write, CFileSet *except, void *timeout);
extern "C" char *strncpy(char *to, const char *from, unsigned size);

void traceDebugInfo(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

extern const CHBTraceInfo unplugTrace __asm__("d_09d08c34");
extern const char s_device[] __asm__("s_0971cc58");
extern const char s_unplugged[] __asm__("s_0971cc6c");
extern const char s_unplugFailed[] __asm__("s_0971cc9c");
extern const char s_workerDevice[] __asm__("s_0971cd74");
extern const char s_noDevice[] __asm__("s_0971cccc");
extern int unplugging __asm__("d_09a504c0");

static inline void addFile(int file, CFileSet *files)
{
    files->m_bits[(unsigned)file >> 5] |= 1 << (file & 31);
}

static inline void removeFile(int file, CFileSet *files)
{
    files->m_bits[(unsigned)file >> 5] &= ~(1 << (file & 31));
}

static inline int hasFile(int file, const CFileSet *files)
{
    return (files->m_bits[(unsigned)file >> 5] >> (file & 31)) & 1;
}

static inline int isText(char c)
{
    return c != '\n' && c != 0;
}

int CMediaLauncherUnplugJob::unplug()
{
    int sent = 0;
    CHBTrace trace(&unplugTrace);
    if (!unplugging) {
        unplugging = 1;
        int device = open(s_device, 2);
        if (device != -1) {
            CMediaLauncherRequest request;
            memset(&request, 0, sizeof(request));
            strncpy(request.m_name, m_name.c_str(), 64);
            int error = devctl(device, 0xc1780504, &request, sizeof(request), 0);
            if (error == 0) {
                trace.info(s_unplugged);
                CMediaLauncherEvent event(CMediaLauncherInfo(4));
                event.send();
                sent = 1;
            } else {
                if (trace.isEnabled(32))
                    traceDebugInfo(&trace, s_unplugFailed, error, strerror(error));
                CMediaLauncherInfo info(5);
                info.setError(error);
                CMediaLauncherEvent event(info);
                event.send();
            }
            close(device);
        } else {
            trace.warning(s_noDevice);
        }
        unplugging = 0;
    }
    return isStopped() || sent;
}

void CMediaLauncherWorker::parse(const char *text)
{
    if (text) {
        CMediaLauncherInfo info;
        CMediaLauncherEvent event;
        int found = 0;
        char line[100];
        for (int position = 0; text[position]; position++) {
            int length = 0;
            while (isText(text[position]))
                line[length++] = text[position++];
            line[length] = 0;
            if (parseLine(CHBString(line), info)) {
                event.add(info);
                found = 1;
            }
            memset(line, 0, sizeof(line));
        }
        if (found)
            event.send();
    }
}

int CMediaLauncherWorker::parseLine(const CHBString &line, CMediaLauncherInfo &info)
{
    int parsed = 1;
    CHBString device;
    CHBString path;
    int reason;
    int code = 0;
    int event;
    int slot;
    int type;
    unsigned char slotNumber = 0;
    unsigned char upstreamPort = 0;
    unsigned char upstreamDevice = 0;
    unsigned char bus = 0;
    unsigned char number = 0;
    if (splitLine(line, event, slot, type, device, path, reason, code, slotNumber, upstreamPort, upstreamDevice, number, bus)) {
        switch (event) {
        case 1: {
            CMediaLauncherRequest request;
            memset(&request, 0, sizeof(request));
            if (type == 2) {
                strncpy(request.m_name, path.c_str(), 64);
            } else if (type == 4) {
                request.m_bus = bus;
                request.m_device = number;
            } else {
                strncpy(request.m_name, device.c_str(), 64);
            }
            if (devctl(m_file, 0xc1780503, &request, sizeof(request), 0) == 0) {
                info = CMediaLauncherInfo(event, slot, type, request);
            } else {
                CMediaLauncherEvent failure(CMediaLauncherInfo(6));
                failure.send();
            }
            break;
        }
        case 2: {
            CMediaLauncherRequest request;
            memset(&request, 0, sizeof(request));
            if (type == 2) {
                strncpy(request.m_name, path.c_str(), 64);
            } else if (type == 4) {
                request.m_bus = bus;
                request.m_device = number;
            } else {
                strncpy(request.m_name, device.c_str(), 64);
            }
            info = CMediaLauncherInfo(event, slot, type, request);
            break;
        }
        case 3:
        case 4:
            info = CMediaLauncherInfo(event, slot, type, reason, code, slotNumber, upstreamPort, upstreamDevice);
            break;
        case 5:
            info = CMediaLauncherInfo(MEDIA_LAUNCHER_SYNC);
            break;
        }
    } else {
        parsed = 0;
    }
    return parsed;
}

int CMediaLauncherWorker::run()
{
    int delay;
    if (m_file != -1) {
        int ready = select(m_file + 1, &m_files, 0, 0, 0);
        switch (ready) {
        case -1: {
            CMediaLauncherEvent event(CMediaLauncherInfo(1));
            event.send();
            removeFile(m_file, &m_files);
            close(m_file);
            m_file = -1;
            delay = 1000;
            break;
        }
        case 0:
            delay = 1000;
            break;
        default:
            if (hasFile(m_file, &m_files)) {
                char text[1024];
                memset(text, 0, sizeof(text));
                bool received = false;
                int size;
                while ((size = read(m_file, text, sizeof(text))) != 0) {
                    if (size != -1) {
                        received = true;
                        parse(text);
                    }
                }
                if (!received) {
                    CMediaLauncherEvent event(CMediaLauncherInfo(6));
                    event.send();
                }
            }
            delay = 0;
            break;
        }
        if (m_file != -1)
            addFile(m_file, &m_files);
    } else {
        m_file = open(s_workerDevice, 2);
        if (m_file != -1) {
            memset(&m_files, 0, sizeof(m_files));
            addFile(m_file, &m_files);
            delay = 0;
            CMediaLauncherEvent event(CMediaLauncherInfo(3));
            event.send();
            requestNotifications();
        } else {
            delay = 1000;
            CMediaLauncherEvent event(CMediaLauncherInfo(2));
            event.send();
        }
    }
    return delay;
}
