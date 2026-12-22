/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CTracePersistence.h"

struct FILE;

extern const char s_fileName[] __asm__("s_0955b424");
extern const char s_directory[] __asm__("s_0955b43c");
extern const char s_read[] __asm__("s_0955b44c");
extern const char s_write[] __asm__("s_0955b450");
extern const char sourceFile[] __asm__("s_0955b454");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
FILE *openFile(const char *name, const char *mode) __asm__("FUN_0804b778");
unsigned readFile(void *data, unsigned size, unsigned count, FILE *file) __asm__("FUN_0804b5d4");
unsigned writeFile(const void *data, unsigned size, unsigned count, FILE *file) __asm__("FUN_0804c5e8");
int closeFile(FILE *file) __asm__("FUN_0804b98c");

void CTracePersistence::load(const char *name, CHBByteStream *stream)
{
    register int keep __asm__("r11");
    char path[256];
    char buffer[256];
    stream->clear();
    formatText(path, s_fileName, s_directory, name);
    FILE *file = openFile(path, s_read);
    if (file) {
        for (;;) {
            unsigned size = readFile(buffer, 1, sizeof(buffer), file);
            if (!size)
                break;
            stream->write(buffer, size);
        }
        closeFile(file);
    }
    __asm__ ("" : : "r" (keep));
}

void CTracePersistence::save(const char *name, CHBByteStream *stream)
{
    char path[256];
    formatText(path, s_fileName, s_directory, name);
    FILE *file = openFile(path, s_write);
    if (file) {
        unsigned written = writeFile(stream->data(), 1, stream->size(), file);
        if (stream->size() != written)
            hbAssertFailed(234, sourceFile);
        closeFile(file);
    }
}
