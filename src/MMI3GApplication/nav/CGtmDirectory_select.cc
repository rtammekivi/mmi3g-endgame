/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGtmTourReaderC1Ei=0x08232d52 _ZN14CGtmTourReaderD1Ev=0x08232d74 */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern const char s_idFormat[] __asm__("s_09425358");
extern const char s_tourFile[] __asm__("s_09425360");
extern const char s_pathFormat[] __asm__("s_09425370");
extern const char s_tourFound[] __asm__("s_09425378");

int formatText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");
const char *getPath(const void *path) __asm__("FUN_08232450");

class CGtmTourReader : public CGtmFileReader {
public:
    CGtmTourReader(int isQuiet);
    ~CGtmTourReader();
};

class CGtmDirectory {
public:
    bool findAndSelectGT(int id) __asm__("FUN_082325e4");
    void clear() __asm__("FUN_082325d0");

private:
    int m_id;
    CGtmFileReader m_reader;
    int m_values[1540];
    unsigned int m_pathCount;
    const void *m_paths[2];
    char m_path[1024];
};

bool CGtmDirectory::findAndSelectGT(int id)
{
    int isFound = false;
    if (m_id)
        clear();
    if (id) {
        CGtmTourReader reader(1);
        for (unsigned int i = 0; !isFound && ((i < m_pathCount) & (id != 0)); i++) {
            const char *path = getPath(m_paths[i]);
            char name[64];
            formatText(name, sizeof(name), s_idFormat, id);
            reader.setPath(s_tourFile, path, name);
            if (reader.open() && reader.close()) {
                m_id = id;
                formatText(m_path, sizeof(m_path), s_pathFormat, path, name);
                m_reader.setPath(s_tourFile, path, name);
                navTrace(guidedTourTrace, s_tourFound, m_path);
                isFound = true;
            }
        }
    }
    return isFound;
}
