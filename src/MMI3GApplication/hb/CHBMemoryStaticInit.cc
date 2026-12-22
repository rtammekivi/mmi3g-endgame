/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CMemoryHooks;
class CMemoryInitializer;
class CMemoryTracerHook;
typedef void (*RequestHandler)();

void constructTracerHook(CMemoryTracerHook *hook) __asm__("FUN_08081bec");
int copyDefaults(CMemoryHooks *hooks, const CMemoryHooks *defaults, unsigned size) __asm__("FUN_08049910");
void constructInitializer(CMemoryInitializer *initializer, RequestHandler initialize) __asm__("FUN_0807e338");
void destroyInitializer(CMemoryInitializer *initializer) __asm__("FUN_0807e7c4");

extern CMemoryTracerHook memoryTracerHook __asm__("d_09a6b564");
extern CMemoryHooks memoryHooks __asm__("d_09a313f4");
extern const CMemoryHooks defaultMemoryHooks __asm__("d_093d5ec0");
extern CMemoryInitializer memoryInitializer __asm__("d_09a6b565");
void handle() __asm__("FUN_0807e26c");

void staticInitHBMemory(int initialize, int priority) __asm__("FUN_0807e7d4");

void staticInitHBMemory(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructTracerHook(&memoryTracerHook);
    if (int now = priority == 0xffff && initialize == 1)
        copyDefaults(&memoryHooks, &defaultMemoryHooks, 32);
    if (int now = priority == 0xffff && initialize == 1)
        constructInitializer(&memoryInitializer, handle);
    if (int now = priority == 0xffff && initialize == 0)
        destroyInitializer(&memoryInitializer);
}
