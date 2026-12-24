/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGtmTourReaderC1Ei=0x08232d52 _ZN14CGtmTourReaderD1Ev=0x08232d74 strncpy=0x0804b1ac */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);

extern const char s_idFormat[] __asm__("s_09425358");
extern const char s_tourFile[] __asm__("s_09425360");
extern const char s_pathFormat[] __asm__("s_09425370");
extern const char s_noDirectory[] __asm__("s_094253ac");
extern const char s_nextTourFound[] __asm__("s_094253b0");
extern const char s_tourFound[] __asm__("s_09425378");

int formatText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");

struct CGtmPaths {
    int m_values[4];
    const char *m_fixedPath;
    const char *m_importPath;
};

extern const CGtmPaths gtmPaths __asm__("d_09874a68");

extern const char s_firstTourFound[] __asm__("s_094253e8");
extern const char s_importPath[] __asm__("s_09425300");
extern const char s_fixedPath[] __asm__("s_0942532c");

class CGtmDirAccess {
public:
    const char *getPath() __asm__("FUN_08232450");
    bool openDir() __asm__("FUN_08233558");
    int closeDir() __asm__("FUN_08233300");
    const char *getNextName() __asm__("FUN_0823374c");
    const char *getFirstName() __asm__("FUN_08233828");
};

class CGtmTourReader : public CGtmFileReader {
public:
    CGtmTourReader(int isQuiet);
    ~CGtmTourReader();
};

class CGtmDirectory {
public:
    int getFirstGuidedTour(int isSelected) __asm__("FUN_082328fc");
    static const char *getGTImportPath() __asm__("FUN_082324b8");
    static const char *getGTFixedPath() __asm__("FUN_082324ec");
    int getNextGuidedTour(int isSelected) __asm__("FUN_08232760");
    int getGuidedTourId(const char *name) __asm__("FUN_0823271c");
    bool findAndSelectGT(int id) __asm__("FUN_082325e4");
    void clear() __asm__("FUN_082325d0");

private:
    int m_id;
    CGtmFileReader m_reader;
    int m_values[1540];
    unsigned int m_pathCount;
    CGtmDirAccess *m_paths[2];
    char m_path[1024];
    const char *m_tourName;
    int m_tourId;
    unsigned int m_pathIndex;
};

bool CGtmDirectory::findAndSelectGT(int id)
{
    int isFound = false;
    if (m_id)
        clear();
    if (id) {
        CGtmTourReader reader(1);
        for (unsigned int i = 0; !isFound && ((i < m_pathCount) & (id != 0)); i++) {
            const char *path = m_paths[i]->getPath();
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

int CGtmDirectory::getNextGuidedTour(int isSelected)
{
    int id = 0;
    if (m_pathIndex < m_pathCount) {
        do {
            m_tourName = m_paths[m_pathIndex]->getNextName();
            id = getGuidedTourId(m_tourName);
            if (!id && m_pathIndex < m_pathCount - 1) {
                m_paths[m_pathIndex++]->closeDir();
                if (m_paths[m_pathIndex]->openDir()) {
                    m_tourName = m_paths[m_pathIndex]->getFirstName();
                    id = getGuidedTourId(m_tourName);
                }
            }
            if (id)
            if (isSelected)
            if (m_tourName) {
                CGtmTourReader reader(1);
                reader.setPath(s_tourFile, m_tourName, s_noDirectory);
                if (reader.open() && reader.close()) {
                    m_id = id;
                    m_reader = reader;
                    strncpy(m_path, m_tourName, sizeof(m_path));
                    navTrace(guidedTourTrace, s_nextTourFound, m_path);
                } else {
                    id = 0;
                }
            }
        } while (!id && m_tourName);
    }
    if (!id) {
        for (unsigned int i = 0; i < m_pathCount; i++)
            m_paths[i]->closeDir();
    }
    return id;
}

int CGtmDirectory::getFirstGuidedTour(int isSelected)
{
    int id = 0;
    m_tourName = 0;
    m_tourId = 0;
    m_pathIndex = 0;
    for (unsigned int i = 0; i < m_pathCount; i++)
        m_paths[i]->closeDir();
    if (m_pathIndex < m_pathCount && m_paths[m_pathIndex]->openDir()) {
        m_tourName = m_paths[m_pathIndex]->getFirstName();
        if (m_tourName && (m_tourId = getGuidedTourId(m_tourName)))
            id = m_tourId;
        else
            id = getNextGuidedTour(isSelected);
        if (id) if (isSelected) {
            CGtmTourReader reader(1);
            reader.setPath(s_tourFile, m_tourName, s_noDirectory);
            if (reader.open() && reader.close()) {
                m_id = id;
                m_reader = reader;
                strncpy(m_path, m_tourName, sizeof(m_path));
                navTrace(guidedTourTrace, s_firstTourFound, m_path);
            } else {
                id = getNextGuidedTour(isSelected);
            }
        }
    }
    if (!id) {
        for (unsigned int i = 0; i < m_pathCount; i++)
            m_paths[i]->closeDir();
    }
    return id;
}

const char *CGtmDirectory::getGTImportPath()
{
    const char *path = gtmPaths.m_importPath;
    navTrace(guidedTourTrace, s_importPath, path);
    return path;
}

const char *CGtmDirectory::getGTFixedPath()
{
    const char *path = gtmPaths.m_fixedPath;
    navTrace(guidedTourTrace, s_fixedPath, path);
    return path;
}
