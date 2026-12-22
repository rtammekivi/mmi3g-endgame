/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c open=0x0804cc5c devctl=0x0804acdc strerror=0x080491bc close=0x0804d12c memset=0x0804b7cc strncpy=0x0804b1ac _ZN18CMediaLauncherInfoC1Ev=0x089c39a8 _ZN18CMediaLauncherInfoC1ERKi=0x089c3a30 _ZN18CMediaLauncherInfoD1Ev=0x089c3cb8 _ZN19CMediaLauncherEventC1Ev=0x089c452c _ZN19CMediaLauncherEventC1ERK18CMediaLauncherInfo=0x089c4804 _ZN19CMediaLauncherEventD1Ev=0x089c4514 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CMediaLauncher.h"

extern "C" int open(const char *path, int flags, ...);
extern "C" int devctl(int fd, int command, void *data, unsigned size, int *info);
extern "C" int close(int fd);
extern "C" char *strerror(int error);
extern "C" void *memset(void *data, int value, unsigned size);
extern "C" char *strncpy(char *to, const char *from, unsigned size);

void traceDebugInfo(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

extern const CHBTraceInfo unplugTrace __asm__("d_09d08c34");
extern const char s_device[] __asm__("s_0971cc58");
extern const char s_unplugged[] __asm__("s_0971cc6c");
extern const char s_unplugFailed[] __asm__("s_0971cc9c");
extern const char s_noDevice[] __asm__("s_0971cccc");
extern int unplugging __asm__("d_09a504c0");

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

static inline int isText(char c)
{
    return c != '\n' && c != 0;
}

void CMediaLauncherReader::parse(const char *text)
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
