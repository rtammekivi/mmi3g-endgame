#ifndef CKEYPANELDEVCTRL_H
#define CKEYPANELDEVCTRL_H

#pragma interface
#include "CHBTrace.h"

enum KeySource { KEYSOURCE_FRONT = 1, KEYSOURCE_REAR = 2, KEYSOURCE_MFL = 4, KEYSOURCE_JOYSTICK = 5 };
enum KeyEventType { KEY_RELEASED = 0, KEY_PRESSED = 1, KEY_LONG_PRESSED = 3 };

struct CKeyMapping {
    int m_code;
    unsigned m_source;
    unsigned m_key;
};

struct CBinaryKeyMapping {
    int m_data[2];
    unsigned char m_mask;
    unsigned m_key;
};

extern const CBinaryKeyMapping binaryKeys[4][8] __asm__("d_0959bc94");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CKeyEvent {
    CKeyEvent();
    ~CKeyEvent();

    int m_source;
    int m_key;
    int m_type;
};

struct CEncoderEvent {
    CEncoderEvent();
    ~CEncoderEvent();

    int m_source;
    int m_index;
    signed char m_increments;
};

class CHBChannel {
public:
    CHBChannel();
    ~CHBChannel();
    int open(const char *path, int flags) __asm__("FUN_0807ff70");
    int read(void *data, int size, int timeout) __asm__("FUN_0808008c");
    int write(const void *data, int size, int timeout) __asm__("FUN_0808017c");
    int isOpen() __asm__("FUN_08082e38");
    int getFailures() __asm__("FUN_08082e10");

private:
    int m_data[3];
};

struct CIlluminationMessage {
    unsigned char m_bytes[8];
};

class CKeyPanelTimer {
public:
    void start(int milliseconds, int repeat) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_active != 0; }

private:
    int m_data[3];
    int m_active;
};

class CKeyPanelDevCtrlBase {
public:
    virtual ~CKeyPanelDevCtrlBase();

private:
    int m_data[4];
};

class CKeyPanelDevCtrlStub {
public:
    virtual ~CKeyPanelDevCtrlStub();
    virtual void slot2();
    virtual void slot3();
    virtual void updateKey(const CKeyEvent &event);
    virtual void updateEncoder(const CEncoderEvent &event);

private:
    int m_data[34];
};

class CKeyPanelDevCtrl : public CKeyPanelDevCtrlBase, public CKeyPanelDevCtrlStub {
public:
    void requestKeyInputAvailable(unsigned code, unsigned type) __asm__("FUN_085facac");
    void requestMFLInputAvailable(unsigned code, unsigned type) __asm__("FUN_085fadb4");
    void requestRollerInputAvailable(unsigned code, int increments) __asm__("FUN_085fae54");
    void requestSlider1InputAvailable(unsigned code, int increments) __asm__("FUN_085faedc");
    void requestSlider2InputAvailable(unsigned code, int increments) __asm__("FUN_085faf70");
    void requestJoystickInputAvailable(unsigned code, unsigned type) __asm__("FUN_085fb004");
    void sendDataToIPC(CIlluminationMessage message) __asm__("FUN_085fb084");
    void processKeyboardData(const unsigned &keyboard, const unsigned &key, const int &light) __asm__("FUN_085fb108");
    virtual void requestSetIllumination(const int &keyboard, const int &key, const int &light) __asm__("FUN_085fb25c");

private:
    int m_data[78];
    CKeyPanelTimer *m_onOffTimer;
};

#endif
