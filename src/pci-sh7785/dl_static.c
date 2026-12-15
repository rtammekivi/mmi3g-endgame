#include <stddef.h>
#include <string.h>
#include <errno.h>
#include <dlfcn.h>

struct dl_sym {
    const char *name;
    void *addr;
};

struct dl_lib {
    const char *name;
    const struct dl_sym *syms;
};

extern char pci_entry[] __asm__("d_080520a8");

static const struct dl_sym sh7785_syms[] = {
    { "pci_entry", pci_entry },
    { NULL, NULL }
};

static const struct dl_lib dl_libs[] = {
    { "pci-sh7785.so", sh7785_syms },
    { NULL, NULL }
};

int dl_is_static(void *handle)
{
    const struct dl_lib *l;

    for (l = dl_libs; l->name != NULL; l++)
        if (l == handle)
            return 1;
    return 0;
}

void *dl_open(const char *name, int mode)
{
    const struct dl_lib *l;

    for (l = dl_libs; l->name != NULL; l++)
        if (!strcmp(l->name, name))
            return (void *)l;
    return dlopen(name, mode);
}

void *dl_sym(void *handle, const char *name)
{
    const struct dl_sym *s;

    if (!dl_is_static(handle))
        return dlsym(handle, name);
    for (s = ((const struct dl_lib *)handle)->syms; s->name != NULL; s++)
        if (!strcmp(name, s->name))
            return s->addr;
    errno = ENOENT;
    return NULL;
}

int dl_close(void *handle)
{
    if (dl_is_static(handle))
        return 0;
    return dlclose(handle);
}

char *dl_error(void)
{
    return strerror(errno);
}
