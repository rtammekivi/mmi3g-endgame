/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern "C" void *pthread_getspecific(int key);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char sourceFileThreadData[] __asm__("s_0807770c");
extern int hbThreadDataKey __asm__("d_080806d0");
extern int hbThreadSlotCount __asm__("d_0807fadc");

struct HBThreadData {
    char m_head[0x118];
    int m_slots[1];
};

int *hbThreadSlot(int id) __asm__("FUN_080577b0");

int *hbThreadSlot(int id)
{
    int *slot = 0;
    HBThreadData *data = (HBThreadData *)pthread_getspecific(hbThreadDataKey);
    if (id < 0 || ((id >= hbThreadSlotCount) | (data == 0)) != 0)
        hbAssertFailed(253, sourceFileThreadData);
    else
        slot = &data->m_slots[id];
    return slot;
}
