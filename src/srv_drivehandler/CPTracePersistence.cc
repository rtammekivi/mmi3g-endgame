/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#include "CHBTrace.h"

typedef struct _FILE FILE;

struct stat {
    unsigned st_ino;
    unsigned st_ino_hi;
    int st_size;
    int st_size_hi;
    char m_16[56];
};

extern "C" {
int sprintf(char *buf, const char *fmt, ...);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *f);
unsigned fwrite(const void *buf, unsigned size, unsigned n, FILE *f);
int stat(const char *path, struct stat *st);
}

extern const char *persistenceDir __asm__("d_0807fb04");
extern const CHBTraceInfo tracePersistence __asm__("d_08080878");

struct CHBBuffer {
    char *data() const __asm__("FUN_080543f4");

    int m_0[4];
    unsigned m_size;
};

class CPTracePersistence {
public:
    void write(const char *name, const CHBBuffer &buffer) __asm__("FUN_080609d8");
    void reset(const char *name) __asm__("FUN_08060a8c");
};

void CPTracePersistence::write(const char *name, const CHBBuffer &buffer)
{
    CHBTrace trace(&tracePersistence);
    char path[256];
    sprintf(path, "%spersistTrace%s.bin", persistenceDir, name);
    FILE *f = fopen(path, "wb");
    if (f) {
        unsigned size = buffer.m_size;
        if (buffer.m_size != fwrite(buffer.data(), 1, size, f))
            trace.error("Error writing persistence data!");
        fclose(f);
    }
}

void CPTracePersistence::reset(const char *name)
{
    char path[256];
    struct stat st;
    sprintf(path, "%spersistTrace%s.bin", persistenceDir, name);
    if (stat(path, &st) == 0 && st.st_size < 0) {
        FILE *f = fopen(path, "wb");
        if (f)
            fclose(f);
    }
}
