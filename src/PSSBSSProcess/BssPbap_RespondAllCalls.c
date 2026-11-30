/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbap {
    void *owner;
};

struct BssPbapCall {
    void *resp;
    void *arg;
    void *buf;
};

struct BssPbapInst {
    struct BssPbap *self;
    char pad4[0x18 - 0x4];
    struct BssPbapCall open;
    char pad24[0x54 - 0x24];
    struct BssPbapCall close;
    char pad60[0x90 - 0x60];
    struct BssPbapCall connect;
    char pad9C[0xcc - 0x9c];
    struct BssPbapCall disconnect;
    char padD8[0x108 - 0xd8];
    struct BssPbapCall abort;
    char pad114[0x144 - 0x114];
    void *readResp;
    char pad148[0x16c - 0x148];
    void *readBuf;
    char pad170[0x180 - 0x170];
    struct BssPbapCall pullPhoneBook;
    char pad18C[0x1bc - 0x18c];
    struct BssPbapCall pullvCardListing;
    char pad1C8[0x1f8 - 0x1c8];
    struct BssPbapCall pullvCardEntry;
    char pad204[0x234 - 0x204];
    struct BssPbapCall setPhoneBook;
    char pad240[0x2ac - 0x240];
    int f2ac;
    char pad2B0[0xd1c - 0x2b0];
    int fd1c;
};

extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");
extern const char msg_send[] __asm__("s_083713bc");
extern const char s_data[] __asm__("s_083713f8");
extern const char d_08370dde[] __asm__("d_08370dde");
extern const char msg_append[] __asm__("s_08371400");
extern const char s_error[] __asm__("s_08371440");
extern const char s_readErrorDefault[] __asm__("s_08371448");

int BssPbap_SendGCFResp(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bb844");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbap_RespondAllCalls(struct BssPbapInst *inst, void *except) __asm__("FUN_081bb8b4");

void BssPbap_RespondAllCalls(struct BssPbapInst *inst, void *except)
{
    struct BssPbap *self = inst->self;

    if (inst->open.resp != 0 && except != inst->open.resp) {
        if (BssPbap_SendGCFResp(self, inst->open.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->open.resp);
        }
        inst->open.resp = 0;
        if (inst->open.buf != 0) {
            internStarRec_PAL_free(inst->open.buf);
            inst->open.buf = 0;
            inst->open.arg = 0;
        }
    }
    if (inst->close.resp != 0 && except != inst->close.resp) {
        if (BssPbap_SendGCFResp(self, inst->close.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->close.resp);
        }
        inst->close.resp = 0;
        if (inst->close.buf != 0) {
            internStarRec_PAL_free(inst->close.buf);
            inst->close.buf = 0;
            inst->close.arg = 0;
        }
    }
    if (inst->connect.resp != 0 && except != inst->connect.resp) {
        if (BssPbap_SendGCFResp(self, inst->connect.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->connect.resp);
        }
        inst->connect.resp = 0;
        if (inst->connect.buf != 0) {
            internStarRec_PAL_free(inst->connect.buf);
            inst->connect.buf = 0;
            inst->connect.arg = 0;
        }
    }
    if (inst->disconnect.resp != 0 && except != inst->disconnect.resp) {
        if (BssPbap_SendGCFResp(self, inst->disconnect.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->disconnect.resp);
        }
        inst->disconnect.resp = 0;
        if (inst->disconnect.buf != 0) {
            internStarRec_PAL_free(inst->disconnect.buf);
            inst->disconnect.buf = 0;
            inst->disconnect.arg = 0;
        }
    }
    if (inst->pullPhoneBook.resp != 0 && except != inst->pullPhoneBook.resp) {
        if (BssPbap_SendGCFResp(self, inst->pullPhoneBook.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->pullPhoneBook.resp);
        }
        inst->pullPhoneBook.resp = 0;
        if (inst->pullPhoneBook.buf != 0) {
            internStarRec_PAL_free(inst->pullPhoneBook.buf);
            inst->pullPhoneBook.buf = 0;
            inst->pullPhoneBook.arg = 0;
        }
    }
    if (inst->pullvCardListing.resp != 0 && except != inst->pullvCardListing.resp) {
        if (BssPbap_SendGCFResp(self, inst->pullvCardListing.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->pullvCardListing.resp);
        }
        inst->pullvCardListing.resp = 0;
        if (inst->pullvCardListing.buf != 0) {
            internStarRec_PAL_free(inst->pullvCardListing.buf);
            inst->pullvCardListing.buf = 0;
            inst->pullvCardListing.arg = 0;
        }
    }
    if (inst->pullvCardEntry.resp != 0 && except != inst->pullvCardEntry.resp) {
        if (BssPbap_SendGCFResp(self, inst->pullvCardEntry.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->pullvCardEntry.resp);
        }
        inst->pullvCardEntry.resp = 0;
        if (inst->pullvCardEntry.buf != 0) {
            internStarRec_PAL_free(inst->pullvCardEntry.buf);
            inst->pullvCardEntry.buf = 0;
            inst->pullvCardEntry.arg = 0;
        }
    }
    if (inst->setPhoneBook.resp != 0 && except != inst->setPhoneBook.resp) {
        if (BssPbap_SendGCFResp(self, inst->setPhoneBook.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->setPhoneBook.resp);
        }
        inst->setPhoneBook.resp = 0;
        if (inst->setPhoneBook.buf != 0) {
            internStarRec_PAL_free(inst->setPhoneBook.buf);
            inst->setPhoneBook.buf = 0;
            inst->setPhoneBook.arg = 0;
        }
    }
    if (inst->abort.resp != 0 && except != inst->abort.resp) {
        if (BssPbap_SendGCFResp(self, inst->abort.resp, s_result, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->abort.resp);
        }
        inst->abort.resp = 0;
        if (inst->abort.buf != 0) {
            internStarRec_PAL_free(inst->abort.buf);
            inst->abort.buf = 0;
            inst->abort.arg = 0;
        }
    }
    if (inst->readResp != 0 && except != inst->readResp) {
        if (GCFStruct_AppendStringFV(inst->readResp, s_data, d_08370dde + 2) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_append);
            GCFStruct_FreeGCFStruct(inst->readResp);
        } else if (BssPbap_SendGCFResp(self, inst->readResp, s_error, s_readErrorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->readResp);
        }
        inst->readResp = 0;
        internStarRec_PAL_free(inst->readBuf);
        inst->readBuf = 0;
    }
    inst->fd1c = 0;
    inst->f2ac = 0;
}
