/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CHBSmartSharedMemRefC1EP17CHBSmartSharedMem=0x083c67d4 _ZN20CHBSmartSharedMemRefD1Ev=0x083c67f8 _ZN7CHBListI20CHBSmartSharedMemRefE6appendERKS0_=0x083c6e4c _ZN7CHBListI20CHBSmartSharedMemRefEixEi=0x083c6aec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 fopen=0x0804b778 fseek=0x0804ab8c ftell=0x0804b8ac fread=0x0804b5d4 fclose=0x0804b98c */
#define CHBSTRING_IMPL
#include "CHBSharedFileManager.h"
#include "CHBTrace.h"

struct FILE;
extern "C" {
FILE *fopen(const char *name, const char *mode);
int fseek(FILE *file, long offset, int whence);
long ftell(FILE *file);
unsigned fread(void *data, unsigned size, unsigned count, FILE *file);
int fclose(FILE *file);
}

extern const CHBTraceInfo traceOpen __asm__("d_09cd9c34");
extern const char sAlreadyOpen[] __asm__("s_094f4b68");
extern const char sUnableToOpen[] __asm__("s_094f4b9c");
extern const char sSeekError[] __asm__("s_094f4bbc");
extern const char sNoSize[] __asm__("s_094f4bd0");
extern const char sNoMemory[] __asm__("s_094f4be8");
extern const char sAlreadyShared[] __asm__("s_094f4c1c");
extern const char sReadError[] __asm__("s_094f4c50");
extern const char sFrom[] __asm__("s_094f4c7c");
extern const char sTo[] __asm__("s_094f4c80");
extern const char sReading[] __asm__("s_094f4c84");
extern const char sReadBinary[] __asm__("s_094f4ca0");
extern const char sNotShared[] __asm__("s_094f4ca4");
extern const char sLoaded[] __asm__("s_094f4cd4");

char *CHBSharedFileManager::open(const CHBString &name)
{
    CHBTrace trace(&traceOpen);
    char *data = 0;
    int error = 0;
    CHBSmartSharedMemRef memory;
    int index = m_names.indexOf(name);
    if (index != -1) {
        m_useCounts[index]++;
        data = m_files[index]->data();
        trace.info(sAlreadyOpen, name.c_str());
    } else {
        CHBString shared(name);
        shared.replaceAll(sFrom, sTo);
        trace.info(sReading, name.c_str());
        FILE *file = fopen(name.c_str(), sReadBinary);
        for (;;) {
            if (!file) {
                trace.error(sUnableToOpen, name.c_str());
                error = 1;
                break;
            }
            if (fseek(file, 0, 2) != 0) {
                trace.error(sSeekError);
                error = 1;
                break;
            }
            int size = ftell(file);
            if (!size) {
                trace.error(sNoSize);
                error = 1;
                break;
            }
            memory = CHBSmartSharedMem::create(shared.c_str(), size);
            data = memory->data();
            if (!data) {
                trace.error(sNoMemory);
                error = 1;
                break;
            }
            if (memory->useCount() > 1) {
                trace.info(sAlreadyShared, name.c_str());
                break;
            }
            trace.info(sNotShared, name.c_str());
            fseek(file, 0, 0);
            int count = fread(data, 1, size, file);
            if (count != size) {
                trace.error(sReadError, count, size);
                error = 1;
                break;
            }
            trace.info(sLoaded, name.c_str());
            break;
        }
        if (!(error & 1)) {
            data = memory->data();
            m_files.append(memory);
            m_names.append(name);
            m_useCounts.append(1);
        }
        if (file)
            fclose(file);
    }
    return data;
}
