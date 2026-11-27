/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c malloc=0x08045300 memset=0x08045954 */
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
extern "C" void *malloc(unsigned int n);
extern "C" void *memset(void *d, int c, unsigned int n);

struct nvrm_map {
    unsigned int start;
    unsigned int end;
    char pad8[20];
    nvrm_map *next;
};

struct nvrm_device {
    char pad0[172];
    nvrm_map *maps;
};

struct nvrm_client {
    int id;
    int dev;
    int fd;
    int h[20];
    char pad5c[8];
    nvrm_map *maps;
    nvrm_device *device;
    nvrm_client *next;
};

extern char nvrm_lock[] __asm__("d_08374fb8");
extern nvrm_client *nvrm_clients __asm__("d_08382248");

nvrm_client *nvrm_client_new(int id, int dev) __asm__("FUN_0815bf80");
nvrm_client *nvrm_client_new(int id, int dev)
{
    pthread_mutex_lock(nvrm_lock);
    nvrm_client *c = (nvrm_client *)malloc(sizeof(nvrm_client));
    if (!c) {
        pthread_mutex_unlock(nvrm_lock);
        return 0;
    }
    memset(c, 0, sizeof(nvrm_client));
    c->fd = -1;
    for (int i = 0; i < 20; i++)
        c->h[i] = -1;
    c->id = id;
    c->next = nvrm_clients;
    nvrm_clients = c;
    c->dev = dev;
    pthread_mutex_unlock(nvrm_lock);
    return c;
}

nvrm_map *nvrm_map_find(nvrm_client *c, unsigned int addr, unsigned int len) __asm__("FUN_0815c040");
nvrm_map *nvrm_map_find(nvrm_client *c, unsigned int addr, unsigned int len)
{
    nvrm_map *m;
    for (m = c->maps; m; m = m->next)
        if (addr >= m->start && addr + len <= m->end)
            return m;
    for (m = c->device->maps; m; m = m->next)
        if (addr >= m->start && addr + len <= m->end)
            return m;
    return 0;
}
