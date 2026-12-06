/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class AudioManager {
public:
    void requestMode3(const int &id, short value) __asm__("FUN_08380fbc");
    void requestMode4(const int &id, short value) __asm__("FUN_08380f88");
    void requestMode5(const int &id, short value) __asm__("FUN_08381024");
    void requestMode6(const int &id, short value) __asm__("FUN_08380ff0");
    void requestMode0(const int &id, short value, int extra) __asm__("FUN_08381058");
    void send(const int &id, const int &mode, const short &value, const int &extra) __asm__("FUN_08380eec");
};

void AudioManager::requestMode3(const int &id, short value)
{
    send(id, 3, value, 0);
}

void AudioManager::requestMode4(const int &id, short value)
{
    send(id, 4, value, 0);
}

void AudioManager::requestMode5(const int &id, short value)
{
    send(id, 5, value, 0);
}

void AudioManager::requestMode6(const int &id, short value)
{
    send(id, 6, value, 0);
}

void AudioManager::requestMode0(const int &id, short value, int extra)
{
    send(id, 0, value, extra);
}
