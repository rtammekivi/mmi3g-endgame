/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
int hasConsoleKey(void *console) __asm__("FUN_08e8ab5c");
int readConsoleKey(void *console) __asm__("FUN_08e89ef0");
int sleepMilliseconds(int time) __asm__("FUN_08e880d8");
int getConsoleKey(void *console, int isWaiting) __asm__("FUN_093882ec");

int getConsoleKey(void *console, int isWaiting)
{
    if (!console)
        return -1;
    for (;;) {
        if (hasConsoleKey(console))
            return readConsoleKey(console);
        if (!isWaiting)
            return -1;
        sleepMilliseconds(10);
    }
}
