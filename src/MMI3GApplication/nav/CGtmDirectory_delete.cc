/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strncpy=0x0804b1ac */
#include "CNavTrace.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);

extern const char s_tourNotFound[] __asm__("s_09425420");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

class CGtmDirAccess {
public:
    bool openDir() __asm__("FUN_08233558");
    void closeDir() __asm__("FUN_08233300");
    const char *getFirstName() __asm__("FUN_08233828");
    const char *getNextName() __asm__("FUN_0823374c");
    int remove(const char *name) __asm__("FUN_08233350");
};

class CGtmDirectory {
public:
    int deleteGuidedTour(int id, char *path, int size) __asm__("FUN_08232a88");
    int getGuidedTourId(const char *name) __asm__("FUN_0823271c");

private:
    int m_id;
    int m_values[1806];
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
