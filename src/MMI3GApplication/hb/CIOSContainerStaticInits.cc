/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */

#include "CIOSTraceName.h"

class CIOSProcess {
public:
    void construct(int a, int b, int c) __asm__("FUN_08f579ac");
    void destroy() __asm__("FUN_08f57ca4");
};

class CIOSItem {
public:
    void construct() __asm__("FUN_08f53860");
    void destroy() __asm__("FUN_08f51b00");
};

extern CIOSTraceName containerName __asm__("d_09d7682c");
extern const char nameOfContainerName[] __asm__("s_0992f7e8");
extern CIOSTraceName rootName __asm__("d_09d768c8");
extern const char nameOfRootName[] __asm__("s_0992fd20");
extern CIOSTraceName nodeName __asm__("d_09d768cc");
extern const char nameOfNodeName[] __asm__("s_0992fd2c");
extern CIOSProcess iosProcess __asm__("d_09d76820");
extern CIOSItem iosItem __asm__("d_09d767c4");

void staticInitIOSContainer(int initialize, int priority) __asm__("FUN_08f58910");

void staticInitIOSContainer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        containerName.set(nameOfContainerName);
    if (int now = priority == 0xffff && initialize == 0)
        containerName.clear();
}

void staticInitIOSRoot(int initialize, int priority) __asm__("FUN_08f598ec");

void staticInitIOSRoot(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        rootName.set(nameOfRootName);
    if (int now = priority == 0xffff && initialize == 0)
        rootName.clear();
}

void staticInitIOSNode(int initialize, int priority) __asm__("FUN_08f5998c");

void staticInitIOSNode(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        nodeName.set(nameOfNodeName);
    if (int now = priority == 0xffff && initialize == 0)
        nodeName.clear();
}

void staticInitIOSProcess(int initialize, int priority) __asm__("FUN_08f58778");

void staticInitIOSProcess(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        iosProcess.construct(0, 0, 0);
    if (int now = priority == 0xffff && initialize == 0)
        iosProcess.destroy();
}

void staticInitIOSItem(int initialize, int priority) __asm__("FUN_08f53898");

void staticInitIOSItem(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        iosItem.construct();
    if (int now = priority == 0xffff && initialize == 0)
        iosItem.destroy();
}
