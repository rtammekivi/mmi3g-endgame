/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 strchr=0x0804ce00 strlen=0x0804cc08 */

void flushDumpText() __asm__("FUN_08eb70d0");
int formatList(char *text, int size, const char *format, __builtin_va_list list) __asm__("FUN_08e857c8");
void vprintAcbsLog(const char *format, __builtin_va_list list) __asm__("FUN_08e83080");
extern "C" char *strchr(const char *text, int character);
extern "C" unsigned int strlen(const char *text);
void writeDumpText(const char *format, ...) __asm__("FUN_08eb7108");

extern char *dumpBuffer __asm__("d_09a5be10");
extern char dumpGuard __asm__("d_09d23070");
extern char *dumpCursor __asm__("d_09d23074");
extern int dumpSize __asm__("d_09d23078");

inline void writeDumpList(const char *format, __builtin_va_list list)
{
    if (dumpBuffer) {
        char guard = dumpGuard;
        unsigned int left = dumpSize - (dumpCursor - dumpBuffer);
        if (left <= 1) {
            if (!guard) {
                dumpBuffer[dumpSize - 1] = guard;
                return;
            }
            flushDumpText();
            left = dumpSize - (dumpCursor - dumpBuffer);
        }
        int length = formatList(dumpCursor, left - 1, format, list);
        if (guard) {
            if (length < 0) {
                *dumpCursor = 0;
                flushDumpText();
                vprintAcbsLog(format, list);
            } else {
                dumpCursor[length] = 0;
                char *line = strchr(dumpCursor, '\n');
                dumpCursor += length;
                if (line)
                    flushDumpText();
            }
        } else {
            dumpBuffer[dumpSize - 1] = guard;
            dumpCursor += strlen(dumpCursor);
        }
    } else {
        vprintAcbsLog(format, list);
    }
}

void writeDumpText(const char *format, ...)
{
    __builtin_va_list list;
    __builtin_stdarg_start(list, format);
    writeDumpList(format, list);
}
