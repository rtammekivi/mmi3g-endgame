#include <stdio.h>

typedef struct HGFontFile {
    char pad[20];
    const char *path;
    FILE *file;
    int pos;
} HGFontFile;

__asm__(".section .rodata.align,\"a\"\n\t.p2align 3\n\t.text");

const char hgFontReadMode[] __attribute__((visibility("hidden"))) = "rb";

int hgFontFileRead(HGFontFile *f, void *buf, int off, int len)
{
    int i;
    int n;
    int e;

    for (i = 0; i <= 1; i++) {
        if (f->file == 0) {
            f->file = fopen(f->path, hgFontReadMode);
            if (f->file == 0)
                return 0;
            f->pos = 0;
        }
        if (f->pos != off) {
            if (fseek(f->file, off, 0) != 0) {
                n = 0;
                fclose(f->file);
                f->file = 0;
                continue;
            }
            f->pos = off;
        }
        n = fread(buf, 1, len, f->file);
        e = ferror(f->file);
        if (len > n && e != 0) {
            n = 0;
            fclose(f->file);
            f->file = 0;
        } else {
            f->pos += n;
            if (n == len && e == 0)
                break;
        }
    }
    return n;
}
