/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 */
#include "CHBTrace.h"
#include "libcImports.h"

#pragma interface

extern const CHBTraceInfo s_openTrace __asm__("d_09cf5c44");
extern const char s_flushFailed[] __asm__("s_095d1ebc");
extern const char s_makeDirectory[] __asm__("s_095d2038");
extern const char s_seekCommand[] __asm__("s_095d2044");
extern const char s_directoryFailed[] __asm__("s_095d2084");
extern const char s_noDirectory[] __asm__("s_095d20c4");
extern const char s_seekOpened[] __asm__("s_095d20e0");
extern const char s_seekRetry[] __asm__("s_095d2114");
extern const char s_writeCommand[] __asm__("s_095d214c");
extern const char s_writeMode[] __asm__("d_095d2184");
extern const char s_writeOpened[] __asm__("s_095d2188");
extern const char s_writeRetry[] __asm__("s_095d21b8");
extern const char s_writePipeFailed[] __asm__("s_095d21ec");
extern const char s_readMode[] __asm__("d_095d2224");
extern const char s_readPipeFailed[] __asm__("s_095d2228");
extern const char s_wrongMode[] __asm__("s_095d2260");
extern const char *s_packCommand __asm__("d_09a39570");
extern const char *s_unpackTarCommand __asm__("d_09a39574");
extern const char *s_readTarCommand __asm__("d_09a39578");
extern const char *s_tarCommand __asm__("d_09a3957c");

int open(const char *name, int flags, ...) __asm__("FUN_0804cc5c");
char *strcat(char *to, const char *from) __asm__("FUN_0804a8ec");
char *strncat(char *to, const char *from, unsigned size) __asm__("FUN_0804b52c");
void *popen(const char *command, const char *mode) __asm__("FUN_093cac20");
int pclose(void *pipe) __asm__("FUN_093caea0");
int delay(int time) __asm__("FUN_0804be08");
int runCommand(const char *command) __asm__("FUN_085d08d4");

class CFileIO {
public:
    enum Mode { Read, WritePacked, ReadPacked, WriteUnpacked, WriteSeek };
    virtual ~CFileIO();
    int open(Mode mode) __asm__("FUN_086f541c");
    int isDirectory(const char *name) __asm__("FUN_086f5220");
    char *directoryOf(const char *path, char *buffer, int size) __asm__("FUN_086f531c");

    char m_name[250];
    int m_fd;
    void *m_pipe;
};

int CFileIO::open(Mode mode)
{
    CHBTrace trace(&s_openTrace);
    int isOpen = 0;
    if (m_fd >= 0) {
        ::close(m_fd);
        m_fd = -1;
    }
    if (m_pipe) {
        if (fflush(m_pipe) != 0)
            trace.info(s_flushFailed);
        pclose(m_pipe);
        m_pipe = 0;
    }
    switch (mode) {
    case Read:
        m_fd = ::open(m_name, 0);
        if (m_fd >= 0)
            isOpen = 1;
        break;
    case WriteSeek: {
        char buffer[250];
        char command[260];
        char *directory = directoryOf(m_name, buffer, sizeof(buffer));
        if (isDirectory(directory) == -1) {
            strcpy(command, s_makeDirectory);
            strcat(command, directory);
            trace.info(s_seekCommand, command);
            if (runCommand(command) == -1) {
                trace.error(s_directoryFailed);
                return isOpen;
            }
        } else {
            trace.info(s_noDirectory, m_name);
        }
        m_fd = ::open(m_name, 258, 384);
        if (m_fd >= 0) {
            trace.info(s_seekOpened, m_name);
            isOpen = 1;
        } else {
            if (m_fd == -1) {
                unsigned char retries = 10;
                int isRepeated;
                do {
                    trace.info(s_seekRetry, m_name);
                    delay(10);
                    m_fd = ::open(m_name, 258, 384);
                    retries--;
                    isRepeated = m_fd == -1 && retries;
                } while (isRepeated);
            }
            if (m_fd >= 0)
                isOpen = 1;
        }
        break;
    }
    case WritePacked: {
        char buffer[250];
        char command[256];
        char makeDirectory[260];
        char *directory = directoryOf(m_name, buffer, sizeof(buffer));
        if (directory) {
            strcpy(makeDirectory, s_makeDirectory);
            strcat(makeDirectory, directory);
            trace.info(s_writeCommand, makeDirectory);
            if (runCommand(makeDirectory) == -1) {
                trace.error(s_directoryFailed);
                return isOpen;
            }
        } else {
            trace.info(s_noDirectory, m_name);
        }
        strcpy(command, s_packCommand);
        strncat(command, m_name, 511 - strlen(command));
        m_pipe = popen(command, s_writeMode);
        if (m_pipe) {
            trace.info(s_writeOpened, m_name);
            isOpen = 1;
        } else {
            unsigned char retries = 10;
            int isRepeated;
            do {
                trace.info(s_writeRetry, m_name);
                delay(10);
                m_pipe = popen(command, s_writeMode);
                retries--;
                isRepeated = !m_pipe && retries;
            } while (isRepeated);
            if (m_pipe)
                isOpen = 1;
            else
                trace.error(s_writePipeFailed);
        }
        break;
    }
    case ReadPacked: {
        char command[260];
        strcpy(command, s_tarCommand);
        strncat(command, m_name, 511 - strlen(command));
        strncat(command, s_readTarCommand, 511 - strlen(command));
        m_pipe = popen(command, s_readMode);
        if (m_pipe)
            isOpen = 1;
        else
            trace.error(s_readPipeFailed);
        break;
    }
    case WriteUnpacked: {
        char command[260];
        strcpy(command, s_unpackTarCommand);
        m_pipe = popen(command, s_writeMode);
        if (m_pipe)
            isOpen = 1;
        else
            trace.error(s_writePipeFailed);
        break;
    }
    default:
        trace.error(s_wrongMode);
    }
    return isOpen;
}
