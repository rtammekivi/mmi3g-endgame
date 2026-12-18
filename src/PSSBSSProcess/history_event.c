/* asmtree-cflags: -O2 -fdelayed-branch -fno-reorder-blocks -falign-jumps=1 -falign-labels=1 -falign-loops=1 -falign-functions=1 */
extern const char service_sdap[] __asm__("s_08385ac4");
extern int a2dp_connectFailed;

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int device_connected(unsigned device) __asm__("FUN_081e0af4");
int history_add_entry(unsigned device, const char *service) __asm__("FUN_081e1010");
int device_disconnected(unsigned device) __asm__("FUN_081e0b4c");
void forward_event(unsigned *event) __asm__("FUN_081d5e68");
void history_event(unsigned *event) __asm__("FUN_081d7484");

void history_event(unsigned *event)
{
    const char *service;

    switch (event[0]) {
    case 0x22:
        break;
    case 0x23:
        device_connected(event[1]);
        service = (const char *)event[2];
        if (StarRec_PAL_strcmp(service, service_sdap) != 0 &&
            StarRec_PAL_strcmp(service, "A2DP_SINK") != 0 &&
            !(service[0] == 'A' && service[1] == 'V'))
            history_add_entry(event[1], service);
        break;
    case 0x24:
        if (!a2dp_connectFailed)
            device_disconnected(event[1]);
        break;
    default:
        return;
    }
    forward_event(event);
}
