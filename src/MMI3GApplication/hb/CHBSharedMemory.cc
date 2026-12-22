/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CHBSharedMemoryC1EPKcj=0x08c7b480 _Znaj=0x0807e760 strlen=0x0804cc08 strcpy=0x08048cd0 strcat=0x0804a8ec */
#include "CHBSharedMemory.h"

extern "C" {
unsigned strlen(const char *text);
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
}
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char *namePrefix __asm__("d_09a58fd4");
extern const char sourceFile[] __asm__("s_09808064");

CHBSharedMemory::CHBSharedMemory(const char *name, unsigned size) : m_address(0), m_name(0), m_size(size), m_handle(-1)
{
    if (!size)
        hbAssertFailed(31, sourceFile);
    if (!name)
        hbAssertFailed(32, sourceFile);
    else {
        m_name = new char[strlen(namePrefix) + strlen(name) + 1];
        if (!m_name)
            hbAssertFailed(35, sourceFile);
        else {
            strcpy(m_name, namePrefix);
            strcat(m_name, name);
        }
    }
}
