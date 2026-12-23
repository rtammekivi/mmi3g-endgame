/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct FILE;
extern "C" int fread(void *data, int size, int count, FILE *file);
extern "C" int *__get_errno_ptr();
extern "C" int feof(FILE *file);
extern "C" int fseek(FILE *file, int offset, int origin);
extern "C" char *strrchr(const char *text, int c);

enum { INTERRUPTED = 4 };

int hbReadLine(char *line, int size, FILE *file) __asm__("FUN_0805d5c8");

int hbReadLine(char *line, int size, FILE *file)
{
    int length = 0;
    do {
        int count = fread(line, 1, size, file);
        length += count >= 0 ? count : 0;
    } while (*__get_errno_ptr() == INTERRUPTED);
    if (length > 0 && !feof(file)) {
        char *end = strrchr(line, '\n');
        if (end) {
            int offset = end - line - length;
            length += offset;
            fseek(file, offset, 1);
            *end = 0;
        }
    }
    return length;
}
