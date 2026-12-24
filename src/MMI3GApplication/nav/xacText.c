/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int getXacTexts(int language) __asm__("FUN_093a4850");
int navCopyText(int table, int id, char *text, int size, int language) __asm__("FUN_08ea36cc");

int copyXacText(int id, int language, char *text, int size) __asm__("FUN_093a48d0");

static inline int copyText(int id, int texts, char *text, int size)
{
    return navCopyText(texts, id, text, size, 0);
}

int copyXacText(int id, int language, char *text, int size)
{
    return copyText(id, getXacTexts(language), text, size) - 1;
}
