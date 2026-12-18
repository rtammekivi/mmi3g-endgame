/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern "C" void *pthread_getspecific(int key);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
extern const char sourceFileThreadData[] __asm__("s_080738a0");
extern int hbThreadDataKey __asm__("d_080763f8");
extern int hbThreadSlotCount __asm__("d_080752fc");

struct HBThreadData {
    char m_head[0x118];
    int m_slots[1];
};

int *hbThreadSlot(int id) __asm__("FUN_0806d204");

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
