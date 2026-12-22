/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c select=0x08049f30 strerror=0x080491bc __get_errno_ptr=0x0804acc0 read=0x0804af98 _ZN27CMlDeviceInfoListeningEventC1EPKc=0x085df32c _ZN27CMlDeviceInfoListeningEventD1Ev=0x085df340 */
#include "CHBTrace.h"

enum { MESSAGE_SIZE = 200, MINIMUM_MESSAGE_LENGTH = 12, TRACE_DEBUG = 64 };

struct CFileSet {
    int m_bits[8];
};

extern "C" {
int select(int count, CFileSet *readable, CFileSet *writable, CFileSet *failed, void *timeout);
const char *strerror(int error);
int *__get_errno_ptr(void);
int read(int file, void *data, unsigned size);
}

class CMlDeviceInfoListeningEvent {
public:
    CMlDeviceInfoListeningEvent(const char *message);
    ~CMlDeviceInfoListeningEvent();
    void send() __asm__("FUN_085df5a8");

private:
    const char *m_message;
};

class CMediaLauncherReader {
public:
    int execute() __asm__("FUN_085df5c8");

private:
    int m_0[11];
    int m_file;
    CFileSet m_files;
};

extern const CHBTraceInfo traceExecute __asm__("d_09ce1d40");
extern const char sSelectError[] __asm__("s_09592d4c");
extern const char sSelectNothing[] __asm__("s_09592d6c");
extern const char sAvailable[] __asm__("s_09592da0");
extern const char sReceived[] __asm__("s_09592dc8");
extern const char sSending[] __asm__("s_09592dec");
extern const char sTooShort[] __asm__("s_09592e30");
extern const char sTruncated[] __asm__("s_09592e94");

static inline int isSkipped(char c, int start, int end)
{
    return (c < 'A' || c > 'Z') && start != end;
}

int CMediaLauncherReader::execute()
{
    CHBTrace trace(&traceExecute);
    CFileSet *files = &m_files;
    switch (select(m_file + 1, files, 0, 0, 0)) {
    case -1:
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(sSelectError, strerror(*__get_errno_ptr()));
        break;
    case 0:
        trace.info(sSelectNothing);
        break;
    default:
        if ((files->m_bits[(unsigned)m_file / 32] >> (m_file & 31)) & 1) {
            trace.info(sAvailable);
            char buffer[MESSAGE_SIZE];
            int length;
            while ((length = read(m_file, buffer, MESSAGE_SIZE)) > 0) {
                trace.info(sReceived, length, buffer);
                int start = 0;
                int end;
                for (end = 0; end < length; end++) {
                    if (buffer[end] == '\n') {
                        buffer[end] = 0;
                        while (isSkipped(buffer[start], start, end))
                            start++;
                        trace.info(sSending, &buffer[start]);
                        if (end - start <= MINIMUM_MESSAGE_LENGTH) {
                            trace.error(sTooShort);
                        } else {
                            CMlDeviceInfoListeningEvent event(&buffer[start]);
                            event.send();
                        }
                        start = end + 1;
                        end = start;
                    }
                }
                if (start != end - 1)
                    trace.error(sTruncated, &buffer[start]);
            }
        }
    }
    return 0;
}
