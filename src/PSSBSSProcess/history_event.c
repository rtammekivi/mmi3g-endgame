/* asmtree-cflags: -O2 -fdelayed-branch -fno-reorder-blocks -falign-jumps=1 -falign-labels=1 -falign-loops=1 -falign-functions=1 */
extern const char service_sdap[] __asm__("s_08385ac4");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int device_connected(unsigned device) __asm__("FUN_081e0af4");
int history_add_entry(unsigned device, const char *service) __asm__("FUN_081e1010");
int device_disconnected(unsigned device) __asm__("FUN_081e0b4c");
void forward_event(unsigned *event) __asm__("FUN_081d5e68");
void history_event(unsigned *event) __asm__("FUN_081d7484");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

struct hist_entry {
    char addr[18];
    char service[32];
};

extern struct hist_entry hist_entries[320] __asm__("d_083bcc74");
extern unsigned hist_entryCount __asm__("d_083b6e84");

static int history_media(const char *service)
{
    return service[0] == 'A' && (service[1] == '2' || service[1] == 'V');
}

void history_dropMedia(void)
{
    unsigned i = 0;
    int dropped = 0;

    while (i < hist_entryCount) {
        if (history_media(hist_entries[i].service)) {
            StarRec_PAL_memmove(&hist_entries[i], &hist_entries[i + 1],
                                (hist_entryCount - i - 1) * sizeof(struct hist_entry));
            hist_entryCount--;
            dropped++;
        } else
            i++;
    }
    a2dp_dbg_conn("hist", hist_entryCount, dropped, 0);
}

void history_event(unsigned *event)
{
    const char *service;

    switch (event[0]) {
    case 0x22:
        break;
    case 0x23:
        device_connected(event[1]);
        service = (const char *)event[2];
        if (StarRec_PAL_strcmp(service, service_sdap) != 0 && !history_media(service))
            history_add_entry(event[1], service);
        break;
    case 0x24:
        device_disconnected(event[1]);
        break;
    default:
        return;
    }
    forward_event(event);
}
