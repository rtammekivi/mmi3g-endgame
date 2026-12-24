/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int openConsole(void) __asm__("FUN_08f4ba44");
int readConsoleKey(int console, int isWaiting) __asm__("FUN_093882ec");

char *readConsoleLine(char *text, int size) __asm__("FUN_09388340");

char *readConsoleLine(char *text, int size)
{
    enum { EndOfInput = -1, Backspace = 8, LineEnd = 10 };

    if (!text)
        return 0;
    int console = openConsole();
    if (!console)
        return 0;
    int length = 0;
    while (length < size - 1) {
        int key = readConsoleKey(console, 1);
        if (key == Backspace) {
            if (length > 0)
                length--;
        } else if (key == EndOfInput) {
            text[length] = 0;
            return 0;
        } else {
            text[length++] = key;
            if (key == LineEnd) {
                text[length] = 0;
                return text;
            }
        }
    }
    if (length < size)
        text[length] = 0;
    return text;
}
