/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __sdivsi3_i4=0x08048e3c */
#include "CHBTrace.h"

struct CAudioMedium {
    int m_0;
    int m_state;
    int m_8;
    int m_12;
    int m_type;
};

class CAudioMediumList {
public:
    int count() const { return m_count; }
    CAudioMedium &operator[](int index) __asm__("FUN_085d4a44");

private:
    int m_count;
    int m_4[7];
};

class CAudioMediaSource {
public:
    class CAudioMediaDevice *device() __asm__("FUN_0874fe26");
};

class CAudioMediaDevice {
public:
    int select(unsigned char medium) __asm__("FUN_085d1ffc");
    int play() __asm__("FUN_08c6d43a");
};

class CGAudioManagementDevCtrl {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual int setMediaState(const int &state);
    int selectNextMedium() __asm__("FUN_085d4a7c");

private:
    int m_4[10];
    CAudioMediaSource *m_source;
    int m_48[2];
    CAudioMediumList m_media;
    unsigned char m_activeMedium;
    int m_92[5];
    int m_mediaState;
};

enum { MEDIUM_PLAYABLE = 1, MEDIUM_READY = 4, MEDIUM_TYPE_DATA = 3, MEDIA_STATE_PLAYING = 2 };

extern const CHBTraceInfo traceNextMedium __asm__("d_09ce1954");
extern const char sFound[] __asm__("s_0958dc50");
extern const char sNoMedium[] __asm__("s_0958dc80");

static inline int hasMedium(int count, unsigned char active)
{
    return active != 0 && count >= 0;
}

int CGAudioManagementDevCtrl::selectNextMedium()
{
    CHBTrace trace(&traceNextMedium);
    int count = m_media.count();
    if (m_source != 0 && hasMedium(count, m_activeMedium)) {
        int medium = m_activeMedium - 1;
        do {
            medium = (medium + 1) % count;
            int state = m_media[medium].m_state;
            if (state == MEDIUM_PLAYABLE || (state == MEDIUM_READY && m_media[medium].m_type != MEDIUM_TYPE_DATA)) {
                trace.info(sFound, medium);
                if (medium != m_activeMedium - 1) {
                    if (m_mediaState == MEDIA_STATE_PLAYING) {
                        setMediaState(1);
                        m_source->device()->select(medium + 1);
                        m_source->device()->play();
                        return medium;
                    }
                } else {
                    return -1;
                }
            }
        } while (medium != m_activeMedium - 1);
    }
    trace.info(sNoMedium);
    return -1;
}
