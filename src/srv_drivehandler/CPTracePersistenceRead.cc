/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#include "CHBTrace.h"

typedef struct _FILE FILE;

extern "C" {
int sprintf(char *buf, const char *fmt, ...);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *f);
unsigned fread(void *buf, unsigned size, unsigned n, FILE *f);
}

extern const char *persistenceDir __asm__("d_0807fb04");
extern const CHBTraceInfo tracePersistence __asm__("d_08080878");

class CHBTraceOutput {
public:
    virtual ~CHBTraceOutput();
    virtual void write() = 0;
    virtual void flush() = 0;
};

class CHBTraceInput {
public:
    virtual ~CHBTraceInput();
    virtual void read() = 0;
    virtual void open() = 0;
    virtual void accept();
    virtual unsigned write(const void *data, unsigned size);
};

class CHBBuffer : public CHBTraceOutput, public CHBTraceInput {
public:
    int m_8[2];
    unsigned m_size;
};

class CPTracePersistence {
public:
    void read(const char *name, CHBBuffer &buffer) __asm__("FUN_08060908");
};

static inline bool writeAll(CHBTraceInput &stream, const void *data, unsigned size)
{
    return stream.write(data, size) == size;
}

void CPTracePersistence::read(const char *name, CHBBuffer &buffer)
{
    CHBTrace trace(&tracePersistence);
    buffer.m_size = 0;
    char path[256];
    sprintf(path, "%spersistTrace%s.bin", persistenceDir, name);
    FILE *f = fopen(path, "rb");
    if (f) {
        char data[256];
        bool done = false;
        while (!done) {
            unsigned n = fread(data, 1, sizeof(data), f);
            if (n == 0)
                done = true;
            else if (!writeAll(buffer, data, n))
                trace.error("Error reading persistence data!");
        }
        fclose(f);
    }
}
