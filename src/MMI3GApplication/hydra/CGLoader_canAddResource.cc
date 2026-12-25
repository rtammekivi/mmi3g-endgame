/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: strrchr=0x0804a550 strncmp=0x0804b0cc */
#include "CGLoaderRequests.h"

extern "C" {
char *strrchr(const char *text, int character);
int strncmp(const char *first, const char *second, unsigned length);
}

bool CGLoader::canAddResource(CGResource *resource, unsigned index)
{
    if (index >= MaximumResourceAmount || m_resources[index])
        return false;
    const char *name = resource->m_name.c_str();
    if (!name)
        return false;
    const char *extension = strrchr(name, '.');
    if (!extension)
        return false;
    int length = extension - name + 1;
    for (unsigned char i = 0; i < MaximumResourceAmount; i++) {
        if (m_resources[i]) {
            const char *otherName = m_resources[i]->m_name.c_str();
            if (otherName) {
                if (strncmp(name, otherName, length) == 0)
                    return true;
            }
        }
    }
    return false;
}
