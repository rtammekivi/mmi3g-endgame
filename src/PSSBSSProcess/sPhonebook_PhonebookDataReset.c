/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
};

struct PbPhonebookData {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
};

extern const char msg_invalid[] __asm__("s_0824c930");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

int sPhonebook_PhonebookDataReset(struct Phonebook *pb, struct PbPhonebookData *d) __asm__("FUN_0805350c");

int sPhonebook_PhonebookDataReset(struct Phonebook *pb, struct PbPhonebookData *d)
{
    int ret = 5;

    if (pb != 0) {
        if (d == 0)
            CDispatcher_SendError2Router(pb->owner, msg_invalid);
        else {
            d->f0c = -1;
            d->f10 = 0;
            d->f14 = -1;
            d->f18 = -1;
            d->f20 = -1;
            d->f1c = -1;
            ret = 1;
        }
    }
    return ret;
}
