/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CSoundFifo {
    int m_count;
};
extern CSoundFifo soundFifo __asm__("d_09cd958c");
unsigned short *fifoAt(CSoundFifo *fifo, int index) __asm__("FUN_0806b67c");
void fifoPop(CSoundFifo *fifo, void *item, int wait) __asm__("FUN_0806451c");
void fifoPush(CSoundFifo *fifo, unsigned short *item) __asm__("FUN_08064768");

extern const char fileAudioChannel[] __asm__("s_094e2e8c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CAudioContext {
    int resourceOf(unsigned short sink) __asm__("FUN_0838533c");
    int isBusy(unsigned short sink, int resource) __asm__("FUN_08385880");
};

CAudioContext *audioContext() __asm__("FUN_08384cc8");

class CAudioChannel {
public:
    void Released() __asm__("FUN_083863b8");
    void Next() __asm__("FUN_083864b0");
    void Queue() __asm__("FUN_08386628");

private:
    void start(unsigned short sink) __asm__("FUN_08386190");

    char m_0[32];
    unsigned short m_channel;
};

void CAudioChannel::Released()
{
    CAudioContext *ctx = audioContext();
    unsigned short ch = m_channel;
    if (ctx->isBusy(ch, ctx->resourceOf(ch)) == 0) {
        unsigned short id = *fifoAt(&soundFifo, 0);
        fifoPop(&soundFifo, 0, 0);
        if (m_channel != id)
            hbAssertFailed(1369, fileAudioChannel);
        start(m_channel);
        if (soundFifo.m_count > 0) {
            id = *fifoAt(&soundFifo, 0);
            if (ctx->isBusy(id, ctx->resourceOf(id)) == 0) {
                id = *fifoAt(&soundFifo, 0);
                fifoPop(&soundFifo, 0, 0);
                start(id);
            }
        }
    }
}

void CAudioChannel::Next()
{
    unsigned short id = *fifoAt(&soundFifo, 0);
    fifoPop(&soundFifo, 0, 0);
    if (m_channel != id)
        hbAssertFailed(1335, fileAudioChannel);
    if (soundFifo.m_count > 0) {
        id = *fifoAt(&soundFifo, 0);
        CAudioContext *ctx = audioContext();
        if (ctx->isBusy(id, ctx->resourceOf(id)) == 0) {
            id = *fifoAt(&soundFifo, 0);
            fifoPop(&soundFifo, 0, 0);
            start(id);
        }
    }
}

void CAudioChannel::Queue()
{
    if (soundFifo.m_count == 0) {
        CAudioContext *ctx = audioContext();
        unsigned short ch = m_channel;
        if (ctx->isBusy(ch, ctx->resourceOf(ch)) == 1)
            fifoPush(&soundFifo, &m_channel);
        else
            start(m_channel);
    } else {
        fifoPush(&soundFifo, &m_channel);
    }
    if (soundFifo.m_count > 8)
        hbAssertFailed(1230, fileAudioChannel);
}
