/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZTV18CPTracePersistence=0x080789e8 _ZN18CPTracePersistenceC1Ev=0x080607e4 _ZN9B080789f0C2Ev=0x0806ef28 _Znwj=0x080550a0 */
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

struct B080789f0 {
    B080789f0();
    ~B080789f0();
};

class CPTracePersistence : public B080789f0 {
public:
    CPTracePersistence();
    virtual ~CPTracePersistence();
    static CPTracePersistence *instance() __asm__("FUN_08060b10");
    void write(const char *name, const CHBBuffer &buffer) __asm__("FUN_080609d8");
    void reset(const char *name) __asm__("FUN_08060a8c");

    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};

extern bool tracePersistenceCreated __asm__("d_08080884");
extern CPTracePersistence *tracePersistenceInstance __asm__("d_0808088c");

CPTracePersistence::CPTracePersistence() : m_4(0), m_8(0), m_12(0), m_16(0), m_20(0)
{
}

CPTracePersistence *CPTracePersistence::instance()
{
    if (!tracePersistenceCreated) {
        tracePersistenceInstance = new CPTracePersistence;
        tracePersistenceCreated = true;
    }
    return tracePersistenceInstance;
}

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
