/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 itoa=0x08049e18 write=0x0804a72c _ZN20CMediaLauncherReaderC1Ei=0x085df3f4 _ZN12CHBJobThreadC2Ev=0x08c781e8 _ZTV20CMediaLauncherReader=0x09592c9c */
#include "CHBTrace.h"

extern "C" {
unsigned strlen(const char *text);
char *itoa(int value, char *text, int base);
int write(int file, const void *data, unsigned size);
void *memset(void *data, int value, unsigned size);
}

enum { NOTIFICATION_COUNT = 7, TEXT_SIZE = 52 };

struct CNotificationList {
    int m_ids[NOTIFICATION_COUNT];
};

struct CFileSet {
    unsigned m_bits[8];
};

class CHBJobThread {
public:
    CHBJobThread();
    virtual ~CHBJobThread();

private:
    int m_4[10];
};

class CMediaLauncherReader : public CHBJobThread {
public:
    CMediaLauncherReader(int file);
    virtual ~CMediaLauncherReader();

private:
    int m_file;
    CFileSet m_files;
};

extern const CHBTraceInfo traceReader __asm__("d_09ce1d4c");
extern const CNotificationList notifications __asm__("d_09592d30");
extern const char sConstructor[] __asm__("s_09592cf4");

CMediaLauncherReader::CMediaLauncherReader(int file)
{
    CHBTrace trace(&traceReader);
    trace.info(sConstructor);
    m_file = file;
    char text[TEXT_SIZE];
    CNotificationList ids = notifications;
    for (unsigned i = 0; i < NOTIFICATION_COUNT; i++) {
        itoa(ids.m_ids[i], text, 10);
        unsigned size = strlen(text) + 1;
        write(m_file, text, size);
    }
    CFileSet *files = &m_files;
    memset(files, 0, sizeof *files);
    files->m_bits[(unsigned)m_file / 32] |= 1 << (m_file % 32u);
}
