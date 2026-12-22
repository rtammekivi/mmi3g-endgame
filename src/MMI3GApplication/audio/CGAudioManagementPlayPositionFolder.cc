/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum { MEDIUM_TYPE_NONE = 0, MEDIUM_TYPE_CDDA = 1 };
enum { PLAYER_STOPPED = 0, PLAYER_LOADING = 3, PLAYER_SEEKING_FORWARD = 4, PLAYER_SEEKING_BACKWARD = 5 };
enum { TRACE_DEBUG = 64, SEEK_UPDATES = 4 };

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
    int m_0[6];
};

class CTrackTime {
public:
    unsigned get() __asm__("FUN_0809d514");
};

struct CFolderPosition {
    int m_0[107];
    CTrackNumber m_folder;
    CTrackNumber m_file;
    CTrackTime m_time;
};

class CAudioMediaSource {
public:
    CFolderPosition *folderPosition() __asm__("FUN_0874fec6");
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
    void updatePlayPositionFolder() __asm__("FUN_085d52d8");

private:
    int mediumType()
    {
        if (m_activeMedium != 0 && m_media.count() != 0)
            return m_media[m_activeMedium - 1].m_type;
        return MEDIUM_TYPE_NONE;
    }

    int isInvalid() { return m_folderChange; }

    int m_4;
    int m_8;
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
    int m_folderChange;
    int m_308[3];
    int m_isPositionRequested;
};

extern const CHBTraceInfo traceUpdateFolder __asm__("d_09ce19b4");
extern const char sFolder[] __asm__("s_0958df90");
extern const char sFile[] __asm__("s_0958dfa4");
extern const char sEntry[] __asm__("s_0958dfb0");
extern const char sTime[] __asm__("s_0958dfbc");
extern const char sInvalid[] __asm__("s_0958dfcc");

void CGAudioManagementDevCtrl::updatePlayPositionFolder()
{
    CHBTrace trace(&traceUpdateFolder);
    int type = mediumType();
    if (m_source != 0 && !isInvalid() && m_playerState != PLAYER_LOADING && (m_playerState != PLAYER_STOPPED && type != MEDIUM_TYPE_CDDA) != 0) {
        unsigned entry = m_source->folderPosition()->m_folder.number() << 16 | m_source->folderPosition()->m_file.number();
        unsigned time = m_source->folderPosition()->m_time.get();
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(sFolder, m_source->folderPosition()->m_folder.number());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(sFile, m_source->folderPosition()->m_file.number());
        trace.info(sEntry, entry);
        trace.info(sTime, time);
        int isTimeChanged = time != m_time;
        if (entry != m_entry) {
            m_timeUpdates = 0;
            m_entry = entry;
            if (isTimeChanged)
                m_time = time;
            sendEntry();
        }
        if (isTimeChanged) {
            m_time = time;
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
        if (m_isPositionRequested == 1)
            m_isPositionRequested = 0;
    } else if (isInvalid() != 0) {
        trace.info(sInvalid);
    }
}
