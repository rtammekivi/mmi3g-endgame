#include "prompter.h"

struct PlayDec {
    void *decoderMgr;
    char *f4;
    void *aoWindowSema;
    void *fragmentSema;
    struct PromptChannel *channel;
    unsigned int blockSize;
    void *inst;
    int buf;
    void *f32;
    void *f36;
    int f40;
    int f44;
    int f48;
    int f52;
};

struct PlayCbData {
    void *aoWindowSema;
    int (*cb)(struct PromptInst *inst);
    struct PromptInst *inst;
    int f12;
    int f16;
    int f20;
};

int StarRec_PAL_SemaWait(void *s);
int StarRec_IoMemInit(void **io, void *buf, unsigned int size, unsigned int cap, int mode, int flags);
int StarRec_IoMemClose(void **io);
int StarRec_IoTell(void *io, unsigned int *pos);
int StarRec_IoSeek(void *io, int off, int whence);
int playerSetNumPacketDecodedMarkerLL(struct PromptInst *inst) __asm__("FUN_0806235c");
int playerRemoveLastSetMarkerLL(struct PromptInst *inst) __asm__("FUN_08062640");
int playerStartDecode(void *in, void *amx, struct PlayDec *dec) __asm__("FUN_0806275c");
int playerPlayTTS(char *text, struct PromptInst *inst) __asm__("FUN_0806314c");
int playerSendMarkerEvent(struct PromptInst *inst, struct GCFStruct **event) __asm__("FUN_080650fc");
int convertPRSTRING2GCFString(const unsigned short *in, char **out) __asm__("FUN_08061a94");
int playerPlayerDecoderInit(struct PlayDec **dec, struct PromptInst *inst) __asm__("FUN_08061940");
int playerPlayerDecoderDeInit(struct PlayDec **dec) __asm__("FUN_08061a4c");
int playerSendAmxBuffer2Play(void **io, struct PlayDec *dec) __asm__("FUN_08061c40");
int playerReleaseAmxBuffer(void **io, struct PlayDec *dec) __asm__("FUN_08061ccc");
int playerGetAmxBuffer2Play(void **io, struct PlayDec *dec, unsigned int kind) __asm__("FUN_08061d38");
int playerEndAudioOut(struct PromptInst *inst) __asm__("FUN_08061f58");
