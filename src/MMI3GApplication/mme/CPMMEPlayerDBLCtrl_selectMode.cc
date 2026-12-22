/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CPMMEPlayerModel {
public:
    void setActiveMedia(unsigned long long deviceID, int enabled, unsigned long long mediaID, int autoPlay,
                        const int &source) __asm__("FUN_0918d768");
};

class CPMMEPlayerControl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void requestSetEntry(const long long &entryID, int play);
};

struct SPlaybackMedium {
    int m_0;
    int m_4;
    unsigned long long m_id;
};

class CPMMEPlayerDBLCtrl {
public:
    void selectMode(const int &mode) __asm__("FUN_087acbe0");

private:
    void updateTables(int kind, int force) __asm__("FUN_087ac3a0");

    int m_0[12];
    CPMMEPlayerModel *m_model;
    CPMMEPlayerControl *m_player;
    int m_56[(0xfc - 56) / 4];
    SPlaybackMedium m_medium;
    int m_10c[(0x210 - 0x10c) / 4];
    int m_isSelecting;
    int m_214[(0x274 - 0x214) / 4];
    int m_mode;
};

void CPMMEPlayerDBLCtrl::selectMode(const int &mode)
{
    m_mode = mode;
    m_isSelecting = 1;
    switch (mode) {
    case 1:
    case 3:
        updateTables(-1, 0);
        break;
    case 2:
        if (m_medium.m_id != 0) {
            m_player->requestSetEntry(m_medium.m_id, 0);
            m_model->setActiveMedia(1, 1, m_medium.m_id, 1, 1);
        } else {
            updateTables(-1, 0);
        }
        break;
    }
}
