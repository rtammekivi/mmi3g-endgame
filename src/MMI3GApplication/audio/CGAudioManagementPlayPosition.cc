/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CHBTrace.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
char *strncpy(char *to, const char *from, unsigned size);
}

enum { MEDIUM_TYPE_NONE = 0, MEDIUM_TYPE_CDDA = 1 };
enum { PLAYER_STOPPED = 0, PLAYER_LOADING = 3, PLAYER_SEEKING_FORWARD = 4, PLAYER_SEEKING_BACKWARD = 5 };
enum { FILE_NAME_SIZE = 601, TRACE_DEBUG = 64, SEEK_UPDATES = 4, CDDA_FOLDER = 1 };

struct CAudioMedium {
    int m_0;
    int m_state;
    int m_contents;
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

class CTrackNumber {
public:
    int get() __asm__("FUN_0809d2a8");
    unsigned short number() { return get(); }

private:
    int m_0[13];
};

class CTrackTime {
public:
    unsigned get() __asm__("FUN_0809d630");
};

struct CTrackPosition {
    int m_0[106];
    CTrackNumber m_track;
    CTrackTime m_time;
};

class CAudioMediaSource {
public:
    CTrackPosition *trackPosition() __asm__("FUN_0874fe12");
    CTrackPosition *timePosition() __asm__("FUN_0874fdfe");
};

struct CPlayPosition {
    unsigned m_entry;
    int m_4;
    int m_time;
    char m_fileName[FILE_NAME_SIZE];
};

class CAudioManagementResponder {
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
    virtual void responsePlayPosition(const CPlayPosition &position, int error);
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
    virtual void sendEntry();
    virtual void sendTime();
    void updatePlayPosition() __asm__("FUN_085d54d8");

private:
    int mediumType()
    {
        int type = MEDIUM_TYPE_NONE;
        if (m_activeMedium != 0 && m_media.count() != 0)
            type = m_media[m_activeMedium - 1].m_type;
        return type;
    }

    int isInvalid() { return m_isInvalid; }

    int m_4;
    CAudioManagementResponder *m_responder;
    int m_12[8];
    CAudioMediaSource *m_source;
    int m_48[2];
    CAudioMediumList m_media;
    unsigned char m_activeMedium;
    unsigned m_playerState;
    int m_96[6];
    unsigned m_entry;
    unsigned m_time;
    int m_timeUpdates;
    int m_132[43];
    int m_isInvalid;
    int m_308[3];
    int m_isPositionRequested;
};

extern const CHBTraceInfo traceUpdate __asm__("d_09ce19f0");
extern const char sUpdate[] __asm__("s_0958e004");
extern const char sInvalid[] __asm__("s_0958e054");
extern const char sOnlyCdda[] __asm__("s_0958e08c");
extern const char sEmpty[] __asm__("s_0958df84");

void CGAudioManagementDevCtrl::updatePlayPosition()
{
    CHBTrace trace(&traceUpdate);
    int type = mediumType();
    if (m_source != 0 && !isInvalid() && type == MEDIUM_TYPE_CDDA && m_playerState != PLAYER_LOADING && m_playerState != PLAYER_STOPPED) {
        unsigned lastEntry = m_entry;
        unsigned lastTime = m_time;
        unsigned time = 0;
        unsigned entry = CDDA_FOLDER << 16 | m_source->trackPosition()->m_track.number();
        m_entry = entry;
        if (lastEntry != entry) {
            m_time = time;
        } else {
            time = m_source->timePosition()->m_time.get();
            m_time = time;
        }
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(sUpdate, CDDA_FOLDER, m_source->trackPosition()->m_track.number(), entry, time);
        if (lastEntry != entry) {
            m_timeUpdates = 0;
            sendEntry();
        }
        if (lastTime != time) {
            if (m_playerState == PLAYER_SEEKING_FORWARD || m_playerState == PLAYER_SEEKING_BACKWARD) {
                m_timeUpdates++;
                m_timeUpdates %= SEEK_UPDATES;
                if (time != 0) {
                    if (m_timeUpdates == SEEK_UPDATES - 1)
                        sendTime();
                } else {
                    sendTime();
                }
            } else {
                sendTime();
            }
        }
        if (m_isPositionRequested == 1) {
            CPlayPosition position;
            memset(&position, 0, sizeof position);
            position.m_entry = entry;
            position.m_time = 0;
            strncpy(position.m_fileName, sEmpty, sizeof position.m_fileName);
            m_responder->responsePlayPosition(position, 0);
            m_isPositionRequested = 0;
        }
    } else if (m_isInvalid != 0) {
        trace.info(sInvalid);
    } else if (type != MEDIUM_TYPE_CDDA) {
        trace.info(sOnlyCdda);
    }
}
