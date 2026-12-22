/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *to, const void *from, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char errorHandlerFile[] __asm__("s_093d4490");
extern const char componentRegistryFile[] __asm__("s_093d494c");

void copyHandlers(void **to, void *const *from, int count) __asm__("FUN_0806b864");
void copyComponents(void **to, void *const *from, int count) __asm__("FUN_0806d758");

void copyHandlers(void **to, void *const *from, int count)
{
    bool missing = to == 0 || from == 0;
    if (missing || count < 0)
        hbAssertFailed(159, errorHandlerFile);
    else if (count > 0)
        memcpy(to, from, count * sizeof(void *));
}

void copyComponents(void **to, void *const *from, int count)
{
    bool missing = to == 0 || from == 0;
    if (missing || count < 0)
        hbAssertFailed(145, componentRegistryFile);
    else if (count > 0)
        memcpy(to, from, count * sizeof(void *));
}
