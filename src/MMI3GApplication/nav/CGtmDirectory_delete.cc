/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CNavTrace.h"

extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" char *strncpy(char *to, const char *from, unsigned int size);

extern const char s_idFormat[] __asm__("s_09425358");
extern const char s_pathFormat[] __asm__("s_09425370");
extern const char s_tourNotFound[] __asm__("s_09425420");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

int formatText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");

class CGtmDirAccess {
public:
    const char *getPath() __asm__("FUN_08232450");
    bool createSubDir(const char *name) __asm__("FUN_08233224");
    bool openDir() __asm__("FUN_08233558");
    void closeDir() __asm__("FUN_08233300");
    const char *getFirstName() __asm__("FUN_08233828");
    const char *getNextName() __asm__("FUN_0823374c");
    int remove(const char *name) __asm__("FUN_08233350");

private:
    int m_values[1540];
};

class CGtmDirectory {
public:
    int createGuidedTour(char *path, int size) __asm__("FUN_08232bd0");
    int deleteGuidedTour(int id, char *path, int size) __asm__("FUN_08232a88");
    int getGuidedTourId(const char *name) __asm__("FUN_0823271c");

private:
    int m_id;
    int m_values[266];
    CGtmDirAccess m_access;
    unsigned int m_pathCount;
    CGtmDirAccess *m_paths[2];
};

int CGtmDirectory::deleteGuidedTour(int id, char *path, int size)
{
    int isDeleted = 0;
    const char *name = 0;
    int found = 0;
    CGtmDirAccess *access = 0;
    if (id) {
        for (unsigned int i = 0; (i < m_pathCount) & (id != found); i++) {
            access = m_paths[i];
            access->closeDir();
            if (access->openDir()) {
                name = access->getFirstName();
                found = getGuidedTourId(name);
                while (name && (areBoth(*name != 0, id != found))) {
                    name = access->getNextName();
                    found = getGuidedTourId(name);
                }
                access->closeDir();
            }
        }
        if ((areBoth(name != 0, found == id)) && access) {
            isDeleted = access->remove(name);
            if (isDeleted) {
                if (path)
                    strncpy(path, name, size);
                if (m_id == id)
                    m_id = 0;
            }
        } else {
            navTrace(guidedTourTrace, s_tourNotFound, id);
        }
    }
    return isDeleted;
}

int CGtmDirectory::createGuidedTour(char *path, int size)
{
    int created = 0;
    int freeId = 4097;
    unsigned int maximumId = 4096;
    char name[1024];
    m_access.closeDir();
    if (m_access.openDir()) {
        for (const char *entry = m_access.getFirstName(); entry; entry = m_access.getNextName()) {
            unsigned int id = getGuidedTourId(entry);
            if (id > maximumId)
                maximumId = id;
            if (id) {
                if (freeId != id) {
                    memset(name, 0, sizeof(name));
                    formatText(name, sizeof(name), s_idFormat, freeId);
                    if (m_access.createSubDir(name)) {
                        created = freeId;
                        formatText(path, size, s_pathFormat, m_access.getPath(), name);
                    } else {
                        freeId = id + 1;
                    }
                } else {
                    freeId++;
                }
            }
            if (created)
                break;
        }
        m_access.closeDir();
        if (created)
            return created;
    }
    memset(name, 0, sizeof(name));
    created = maximumId + 1;
    formatText(name, sizeof(name), s_idFormat, created);
    if (m_access.createSubDir(name))
        formatText(path, size, s_pathFormat, m_access.getPath(), name);
    else
        created = 0;
    return created;
}
