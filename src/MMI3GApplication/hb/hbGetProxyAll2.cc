/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef void *(*ProxyCreate)(const char *, const char *);

void *hbGetProxy(const char *interface, const char *name, ProxyCreate create, int major, int minor)
    __asm__("FUN_0809323c");

extern const char s08088518[] __asm__("s_093d6cd0");
void *create08088518(const char *, const char *) __asm__("FUN_08088800");
void *getProxy08088518(const char *name) __asm__("FUN_08088518");

void *getProxy08088518(const char *name)
{
    return hbGetProxy(s08088518, name, create08088518, 1, 1);
}

extern const char s08088544[] __asm__("s_093d6cd0");
void *create08088544(const char *, const char *) __asm__("FUN_08088800");
void *getProxy08088544(const char *name) __asm__("FUN_08088544");

void *getProxy08088544(const char *name)
{
    return hbGetProxy(s08088544, name, create08088544, 0, 1);
}

extern const char s08089fc0[] __asm__("s_093d6f20");
void *create08089fc0(const char *, const char *) __asm__("FUN_0808a58c");
void *getProxy08089fc0(const char *name) __asm__("FUN_08089fc0");

void *getProxy08089fc0(const char *name)
{
    return hbGetProxy(s08089fc0, name, create08089fc0, 1, 1);
}

extern const char s080f2ac8[] __asm__("s_093e6be4");
void *create080f2ac8(const char *, const char *) __asm__("FUN_080f2ee8");
void *getProxy080f2ac8(const char *name) __asm__("FUN_080f2ac8");

void *getProxy080f2ac8(const char *name)
{
    return hbGetProxy(s080f2ac8, name, create080f2ac8, 1, 1);
}

extern const char s08105b50[] __asm__("s_093e886c");
void *create08105b50(const char *, const char *) __asm__("FUN_08107a04");
void *getProxy08105b50(const char *name) __asm__("FUN_08105b50");

void *getProxy08105b50(const char *name)
{
    return hbGetProxy(s08105b50, name, create08105b50, 1, 1);
}

extern const char s0844cbe8[] __asm__("s_0951b93c");
void *create0844cbe8(const char *, const char *) __asm__("FUN_0844d124");
void *getProxy0844cbe8(const char *name) __asm__("FUN_0844cbe8");

void *getProxy0844cbe8(const char *name)
{
    return hbGetProxy(s0844cbe8, name, create0844cbe8, 1, 1);
}

extern const char s08542080[] __asm__("s_09554ac0");
void *create08542080(const char *, const char *) __asm__("FUN_08542220");
void *getProxy08542080(const char *name) __asm__("FUN_08542080");

void *getProxy08542080(const char *name)
{
    return hbGetProxy(s08542080, name, create08542080, 1, 1);
}

extern const char s0871951c[] __asm__("s_095d8238");
void *create0871951c(const char *, const char *) __asm__("FUN_08719c5c");
void *getProxy0871951c(const char *name) __asm__("FUN_0871951c");

void *getProxy0871951c(const char *name)
{
    return hbGetProxy(s0871951c, name, create0871951c, 1, 1);
}

extern const char s0876b654[] __asm__("s_095e5728");
void *create0876b654(const char *, const char *) __asm__("FUN_0876bd2c");
void *getProxy0876b654(const char *name) __asm__("FUN_0876b654");

void *getProxy0876b654(const char *name)
{
    return hbGetProxy(s0876b654, name, create0876b654, 1, 1);
}

extern const char s08da48e8[] __asm__("s_0984d7c0");
void *create08da48e8(const char *, const char *) __asm__("FUN_08da4c8c");
void *getProxy08da48e8(const char *name) __asm__("FUN_08da48e8");

void *getProxy08da48e8(const char *name)
{
    return hbGetProxy(s08da48e8, name, create08da48e8, 1, 1);
}

extern const char s0913df64[] __asm__("d_099d3330");
void *create0913df64(const char *, const char *) __asm__("FUN_0913e66c");
void *getProxy0913df64(const char *name) __asm__("FUN_0913df64");

void *getProxy0913df64(const char *name)
{
    return hbGetProxy(s0913df64, name, create0913df64, 1, 1);
}

extern const char s0919d270[] __asm__("d_099d8980");
void *create0919d270(const char *, const char *) __asm__("FUN_0919d4ec");
void *getProxy0919d270(const char *name) __asm__("FUN_0919d270");

void *getProxy0919d270(const char *name)
{
    return hbGetProxy(s0919d270, name, create0919d270, 1, 1);
}

