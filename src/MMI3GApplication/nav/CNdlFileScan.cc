/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strrchr=0x0804a550 */
struct CNdlFileKey {
    char m_data[20];
};

class CNdlFileFinder {
public:
    int findNext(CNdlFileKey *key) __asm__("FUN_08e8c6a0");
    void setPattern(const char *pattern) { m_pattern = pattern; }

private:
    int m_values[6];
    const char *m_pattern;
};

class CNdlFileTable {
public:
    void set(int index, const CNdlFileKey *key) __asm__("FUN_08236fa0");
};

extern "C" const char *strrchr(const char *text, int character);

extern CNdlFileTable mapFiles __asm__("d_09bde6a4");
extern CNdlFileTable indexFiles __asm__("d_09bde22c");
extern const char s_anyFile[] __asm__("s_09425f9c");
extern const char s_mapFile[] __asm__("s_09425fa0");
extern const char s_indexFile[] __asm__("s_09425fa8");
extern const char s_blobFile[] __asm__("s_09425fb0");
extern const char s_doneFile[] __asm__("s_09425fb8");
extern const char s_index2File[] __asm__("s_09425fc0");
extern const char s_index3File[] __asm__("s_09425fc8");
extern const char s_index4File[] __asm__("s_09425fd0");
extern const char s_index5File[] __asm__("s_09425fd8");
extern const char s_index6File[] __asm__("s_09425fe0");
extern const char s_index7File[] __asm__("s_09425fe8");
extern const char s_index8File[] __asm__("s_09425ff0");
extern const char s_index9File[] __asm__("s_09425ff8");
extern const char s_map2File[] __asm__("s_09426000");

int getFileName(const CNdlFileKey *key, char *name, int size) __asm__("FUN_08e8c1a8");
int compareExtension(const char *first, const char *second) __asm__("FUN_08e7c9e4");

class CNdlFileScan {
public:
    void scan(CNdlFileFinder *finder) __asm__("FUN_082368f0");
};

void CNdlFileScan::scan(CNdlFileFinder *finder)
{
    for (;;) {
        CNdlFileKey key;
        char name[80];
        finder->setPattern(s_anyFile);
        if (finder->findNext(&key) || getFileName(&key, name, sizeof(name)))
            break;
        const char *extension = strrchr(name, '.');
        if (extension) {
            if (!compareExtension(extension, s_mapFile)) {
                mapFiles.set(0, &key);
            } else if (!compareExtension(extension, s_indexFile)) {
                indexFiles.set(0, &key);
            } else if (!compareExtension(extension, s_blobFile)) {
            } else if (!compareExtension(extension, s_doneFile)) {
            } else if (!compareExtension(extension, s_index2File)) {
                indexFiles.set(1, &key);
            } else if (!compareExtension(extension, s_index3File)) {
                indexFiles.set(2, &key);
            } else if (!compareExtension(extension, s_index4File)) {
                indexFiles.set(3, &key);
            } else if (!compareExtension(extension, s_index5File)) {
                indexFiles.set(4, &key);
            } else if (!compareExtension(extension, s_index6File)) {
                indexFiles.set(5, &key);
            } else if (!compareExtension(extension, s_index7File)) {
                indexFiles.set(6, &key);
            } else if (!compareExtension(extension, s_index8File)) {
                indexFiles.set(7, &key);
            } else if (!compareExtension(extension, s_index9File)) {
                indexFiles.set(8, &key);
            } else if (!compareExtension(extension, s_map2File)) {
                mapFiles.set(1, &key);
            }
        }
    }
}
