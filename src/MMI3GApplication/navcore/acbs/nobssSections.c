/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac strcpy=0x08048cd0 malloc=0x0805e5e0 */
enum { SectionLogData, SectionChecked, FirstUncheckedSection, SectionSignature = 11, LastSection = 14 };

typedef struct {
    char *m_start;
    unsigned m_size;
    unsigned m_clearSize;
    int m_isKept;
} SNobssSection;

extern SNobssSection g_sections[] __asm__("d_09d11a4c");
extern const char g_notInitialized[] __asm__("s_09874b94");
extern const char g_sectionFormat[] __asm__("s_09874bb0");
extern const char g_emptyAreas[] __asm__("s_09874bd4");
extern const char g_nameFormat[] __asm__("s_09874bf0");
extern const char g_lineEnd[] __asm__("s_09874bf4");
extern const char g_setFormat[] __asm__("s_09874bf8");
extern const char g_badSignature[] __asm__("s_09874c1c");
extern const char g_clearDone[] __asm__("s_09874c48");

void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
unsigned strlen(const char *text);
char *strcpy(char *target, const char *source);
char *strncpy(char *target, const char *source, unsigned size);
void *malloc(unsigned size);

const char *getSectionName(unsigned index) __asm__("FUN_08e821b8");
int isSectionAfter(const char *start, const char *previous) __asm__("FUN_08e82280");
const char *getVersionSignature() __asm__("FUN_08e820d4");
int isNobssInitialized() __asm__("FUN_08e8278c");
void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
void invalidateNobssSwap() __asm__("FUN_08e85f68");
int calcChecksum(int checksum, const void *data, int size) __asm__("FUN_08e83524");
int calcSectionSeed(unsigned size) __asm__("FUN_08e822fc");
int loadNobssSwap(int seed, void *start, unsigned size) __asm__("FUN_08e86008");
int getMemoryLayout(char **start, unsigned *size, int *isAvailable) __asm__("FUN_08e8b3d8");

void placeSection(char **position, int index, unsigned size, unsigned clearSize, int isKept) __asm__("FUN_08e820e8");
void allocateSection(int index, unsigned size, unsigned clearSize) __asm__("FUN_08e82134");
void addNameToChecksum(int *checksum, const char *name) __asm__("FUN_08e822a0");
void checkSections() __asm__("FUN_08e82360");
void printSections() __asm__("FUN_08e827ec");
void clearSections(int isAll, int isKeeping) __asm__("FUN_08e82044");
void setNobssSignature() __asm__("FUN_08e82958");
void clearNobssSignature() __asm__("FUN_08e829c4");
int getSection(unsigned index, char **start, unsigned *size) __asm__("FUN_08e82a30");
int getSectionOffset(unsigned index, int *offset) __asm__("FUN_08e82a98");

static inline int canClear(const SNobssSection *section, int isKeeping)
{
    if (!section->m_isKept)
        return 1;
    if (isKeeping)
        return 0;
    return 1;
}

static inline void clearSection(SNobssSection *section, unsigned size)
{
    memset(section->m_start, 0, size);
}

void clearSections(int isAll, int isKeeping)
{
    int i;
    SNobssSection *section = g_sections;
    for (i = 0; i <= LastSection; i++, section++) {
        unsigned size;
        if ((unsigned)i <= SectionChecked)
            continue;
        if (!section->m_start)
            continue;
        if (!section->m_size)
            continue;
        size = section->m_clearSize;
        if ((size > section->m_size) | (isAll != 0))
            size = section->m_size;
        if (canClear(section, isKeeping) && size)
            clearSection(section, size);
    }
}

void placeSection(char **position, int index, unsigned size, unsigned clearSize, int isKept)
{
    SNobssSection *section = &g_sections[index];
    if (!section->m_start && !section->m_size) {
        if (clearSize > size)
            clearSize = size;
        section->m_clearSize = clearSize;
        section->m_isKept = isKept;
        if (size) {
            char *start;
            char *end;
            start = *position;
            end = (char *)(((unsigned)start + size + 31) & ~31);
            section->m_start = start;
            section->m_size = end - start;
            *position = end;
        }
    }
}

void allocateSection(int index, unsigned size, unsigned clearSize)
{
    SNobssSection *section = &g_sections[index];
    unsigned alignedSize;
    char *start;
    if (section->m_start)
        return;
    if (section->m_size)
        return;
    if (!size)
        return;
    alignedSize = (size + 31) & ~31;
    start = malloc(alignedSize);
    section->m_start = start;
    if (!start)
        return;
    section->m_size = alignedSize;
    if (clearSize > alignedSize)
        clearSize = alignedSize;
    section->m_clearSize = clearSize;
    section->m_isKept = 0;
    if (clearSize)
        memset(start, 0, clearSize);
}

void addNameToChecksum(int *checksum, const char *name)
{
    char text[32];
    unsigned length;
    memset(text, 0, sizeof(text));
    length = strlen(name);
    if (length > sizeof(text) - 1)
        length = sizeof(text) - 1;
    memcpy(text, name, length);
    *checksum = calcChecksum(*checksum, text, sizeof(text));
}

void checkSections()
{
    int seed = calcSectionSeed(g_sections[SectionChecked].m_size);
    if (loadNobssSwap(seed, g_sections[SectionChecked].m_start, g_sections[SectionChecked].m_size) < 0)
        memset(g_sections[SectionChecked].m_start, 0, g_sections[SectionChecked].m_size);
}

void printSections()
{
    unsigned index;
    int nameSize;
    const char *previous;
    if (!isNobssInitialized()) {
        printAcbsLog(g_notInitialized);
        return;
    }
    nameSize = 1;
    for (index = 0; (int)index <= LastSection; index++) {
        const char *name = getSectionName(index);
        if (name && g_sections[index].m_start) {
            int length = strlen(name);
            if (length > nameSize)
                nameSize = length;
        }
    }
    printAcbsLog(g_sectionFormat, -nameSize, getSectionName(SectionLogData), g_sections[SectionLogData].m_start,
                 g_sections[SectionLogData].m_size);
    printAcbsLog(g_sectionFormat, -nameSize, getSectionName(SectionChecked), g_sections[SectionChecked].m_start,
                 g_sections[SectionChecked].m_size);
    previous = 0;
    for (;;) {
        const char *name;
        int next = -1;
        for (index = 0; (int)index <= LastSection; index++) {
            if (index >= FirstUncheckedSection && isSectionAfter(g_sections[index].m_start, previous) &&
                (next < 0 || isSectionAfter(g_sections[next].m_start, g_sections[index].m_start)))
                next = index;
        }
        if (next < 0)
            break;
        name = getSectionName(next);
        printAcbsLog(g_sectionFormat, -nameSize, name, g_sections[next].m_start, g_sections[next].m_size);
        previous = g_sections[next].m_start;
    }
    printAcbsLog(g_emptyAreas);
    for (index = 0; (int)index <= LastSection; index++) {
        if (!g_sections[index].m_start)
            printAcbsLog(g_nameFormat, getSectionName(index));
    }
    printAcbsLog(g_lineEnd);
}

void setNobssSignature()
{
    if (isNobssInitialized() && g_sections[SectionSignature].m_start) {
        memset(g_sections[SectionSignature].m_start, 0, g_sections[SectionSignature].m_size);
        strcpy(g_sections[SectionSignature].m_start, getVersionSignature());
        printAcbsLog(g_setFormat, g_sections[SectionSignature].m_start);
    }
}

void clearNobssSignature()
{
    if (isNobssInitialized() && g_sections[SectionSignature].m_start) {
        memset(g_sections[SectionSignature].m_start, 255, g_sections[SectionSignature].m_size);
        strncpy(g_sections[SectionSignature].m_start, g_badSignature, g_sections[SectionSignature].m_size);
        printAcbsLog(g_clearDone);
        invalidateNobssSwap();
    }
}

int getSection(unsigned index, char **start, unsigned *size)
{
    char *sectionStart = 0;
    int result = -1;
    unsigned sectionSize = 0;
    if (isNobssInitialized() && index <= LastSection) {
        sectionSize = g_sections[index].m_size;
        sectionStart = g_sections[index].m_start;
        result = 0;
    }
    if (start)
        *start = sectionStart;
    if (size)
        *size = sectionSize;
    return result;
}

int getSectionOffset(unsigned index, int *offset)
{
    char *start;
    char *memoryStart;
    unsigned memorySize;
    int isAvailable;
    if (offset)
        *offset = -1;
    if (getSection(index, &start, 0) < 0 || getMemoryLayout(&memoryStart, &memorySize, &isAvailable) < 0)
        return 0;
    if (isAvailable && memoryStart && start && offset)
        *offset = start - memoryStart;
    return isAvailable;
}
