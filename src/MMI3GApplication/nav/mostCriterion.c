/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strncpy=0x0804b1ac strcpy=0x08048cd0 */
typedef struct {
    int m_0[14];
    int m_kinds[8];
    int m_count;
} SMostCategories;

typedef struct SMostOwner SMostOwner;
typedef struct SDebprot SDebprot;

enum { NameSize = 16, TextSize = 224 };

extern const SDebprot g_error __asm__("d_09d2aa88");
extern const char g_file[] __asm__("s_09a1ec20");

char *strncpy(char *target, const char *source, unsigned size);
char *strcpy(char *target, const char *source);
void printDebprotLine(const SDebprot *config, const char *format, int line, ...) __asm__("FUN_08e832b0");
int readCategories(SMostCategories *categories, int kind) __asm__("FUN_0938c80c");
int showPageEntry(SMostOwner *owner, int page, const char *name, int kind) __asm__("FUN_0938d27c");
int parseLocation(int *location, char *text, int options) __asm__("FUN_0938f980");

int findCriterion(int kind) __asm__("FUN_0938cd78");
void showPage(SMostOwner *owner, int page, const char *name, int kind) __asm__("FUN_0938d5b8");
int readLocation(int *location, const char *text, int options) __asm__("FUN_0938fc38");

int findCriterion(int kind)
{
    SMostCategories categories;
    return readCategories(&categories, kind) == 0 && categories.m_count > 0 ? categories.m_kinds[0] : -1;
}

void showPage(SMostOwner *owner, int page, const char *name, int kind)
{
    char text[NameSize];
    if (name) {
        strncpy(text, name, NameSize - 1);
        text[NameSize - 1] = 0;
        showPageEntry(owner, page, text, kind);
    } else {
        showPageEntry(owner, page, 0, kind);
    }
}

int readLocation(int *location, const char *text, int options)
{
    char copy[TextSize];
    int isMissing = !location || !text;
    if (isMissing) {
        printDebprotLine(&g_error, g_file, 732, -1);
        return -1;
    }
    strcpy(copy, text);
    return parseLocation(location, copy, options);
}
