/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#pragma interface

extern const char fileAudioChannel[] __asm__("s_094e2e8c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct ACMixer;
void acMixerApply(ACMixer *m) __asm__("FUN_08382208");
struct ACCtx {
    int m_0;
    int m_4;
    ACMixer *mixer;
};
ACCtx *audioContext() __asm__("FUN_08384cc8");

extern unsigned short g_activeVolume __asm__("d_09a37700");

class ACState {
public:
    virtual ~ACState();
    virtual void exit();
    virtual void enter();
    virtual ACState *next(int event, unsigned short id);
    int m_4;
    int m_volume;
};

class ACSink {
public:
    virtual ~ACSink();
    virtual int handle(int event) __asm__("FUN_08384d2c");

private:
    ACState *m_state;
    char m_8[0xb0];
    unsigned short m_id;
};

int ACSink::handle(int event)
{
    int ret = 0;
    if (event <= 25) {
        ACState *s = m_state->next(event, m_id);
        if (s) {
            if (s->m_volume != m_state->m_volume) {
                if (s->m_volume) {
                    g_activeVolume -= m_id;
                    if (g_activeVolume == 0)
                        acMixerApply(audioContext()->mixer);
                } else {
                    g_activeVolume += m_id;
                }
                if (g_activeVolume > 78)
                    hbAssertFailed(552, fileAudioChannel);
            }
            m_state = s;
            s->enter();
            ret = 1;
        }
    }
    return ret;
}
