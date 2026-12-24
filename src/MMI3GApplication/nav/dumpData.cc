/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct SNavTrace;

void navTrace(const SNavTrace *trace, const char *format, ...) __asm__("FUN_08e832b0");
void print(const char *format, ...) __asm__("FUN_08e830f0");
int dumpData(int mode, int width, int line, const unsigned char *data, int size) __asm__("FUN_093881a0");

extern const SNavTrace errorTrace __asm__("d_09a5b6a4");
extern const char formatLine[] __asm__("s_09a1daa8");
extern const char formatAddress[] __asm__("s_09a1db30");
extern const char formatByte[] __asm__("s_09a1db38");
extern const char textNoByte[] __asm__("s_09a1db40");
extern const char textGap[] __asm__("s_09a1db44");
extern const char textSeparator[] __asm__("s_09a1db48");
extern const char formatCharacter[] __asm__("s_09a1db4c");
extern const char textLineEnd[] __asm__("s_09a1db50");

enum { DUMP_HEXADECIMAL = 1, DUMP_WIDTH = 16, DUMP_GAP = 7 };

int dumpData(int mode, int width, int line, const unsigned char *data, int size)
{
    const unsigned char *bytes = data;
    short i;
    if (line)
        navTrace(&errorTrace, formatLine, -1, 83, line);
    if (mode == DUMP_HEXADECIMAL) {
        if (width <= 0)
            width = DUMP_WIDTH;
        while (size > 0) {
            print(formatAddress, bytes);
            for (i = 0; i < width; i++) {
                if (i < size)
                    print(formatByte, bytes[i]);
                else
                    print(textNoByte);
                if (i == DUMP_GAP)
                    print(textGap);
            }
            print(textSeparator);
            for (i = 0; i < width; i++) {
                if (i < size)
                    print(formatCharacter, bytes[i] < ' ' ? '.' : bytes[i]);
                else
                    print(textGap);
                if (i == DUMP_GAP)
                    print(textGap);
            }
            print(textLineEnd);
            bytes += i;
            size -= i;
        }
    } else {
        for (int k = 0; k < size; k++)
            print(formatCharacter, data[k]);
        print(textLineEnd);
    }
    return 0;
}
