/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CAmpLC {
public:
    unsigned char instId() __asm__("FUN_0836f54c");
};

enum { FBLOCK_AMPLIFIER = 34 };

class CGAudioManagementDevCtrl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void setSinkAddress(const int &sink, const unsigned char &fblock, const unsigned char &instance,
                                  const unsigned char &channels);
    virtual void vf16();
    virtual void setSourceAddress(const int &source, const unsigned char &fblock, const unsigned char &instance,
                                  const unsigned char &channels);

    void setAmplifierAvailable(int available) __asm__("FUN_08389988");
};

class CAudioMngDevCtrl {
public:
    void setAmplifierAvailable(const int &available) __asm__("FUN_08366240");
};

class CAudioMngWrapper3G {
public:
    void setAmplifierAvailable(const int &available) __asm__("FUN_08365778");

private:
    int m_0[7];
    CGAudioManagementDevCtrl *m_server;
    CAudioMngDevCtrl *m_devCtrl;
    int m_36[4];
    CAmpLC *m_ampLC;
};

void CAudioMngWrapper3G::setAmplifierAvailable(const int &available)
{
    m_server->setAmplifierAvailable(available);
    m_devCtrl->setAmplifierAvailable(available);
    if (available && m_ampLC) {
        m_server->setSourceAddress(0, FBLOCK_AMPLIFIER, m_ampLC->instId(), 0xff);
        m_server->setSourceAddress(1, FBLOCK_AMPLIFIER, m_ampLC->instId(), 6);
        m_server->setSourceAddress(2, FBLOCK_AMPLIFIER, m_ampLC->instId(), 8);
        m_server->setSinkAddress(50, FBLOCK_AMPLIFIER, m_ampLC->instId(), 1);
    }
}
