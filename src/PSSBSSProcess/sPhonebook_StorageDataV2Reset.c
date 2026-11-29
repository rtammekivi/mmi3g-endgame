/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
};

struct PbStorageDataV2 {
    int f00;
    int index;
};

extern const char msg_invalid[] __asm__("s_0824c1f8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

int sPhonebook_StorageDataV2Reset(struct Phonebook *pb, struct PbStorageDataV2 *sd) __asm__("FUN_080530f0");

int sPhonebook_StorageDataV2Reset(struct Phonebook *pb, struct PbStorageDataV2 *sd)
{
    int ret = 5;

    if (pb != 0) {
        if (sd == 0)
            CDispatcher_SendError2Router(pb->owner, msg_invalid);
        else {
            sd->index = -1;
            ret = 1;
        }
    }
    return ret;
}
