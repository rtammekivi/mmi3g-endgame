/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV11CPlayer1056=0x095e13c8 _ZN11CPlayer1056D0Ev=0x08750420 _ZN11CPlayer1056D1Ev=0x08750584 _ZN11CPlayerBaseD2Ev=0x08c603d4 _ZN15CPlayerItemListD1Ev=0x0805f374 */

#pragma interface

class CPlayerItem {
public:
    virtual ~CPlayerItem();
    void update() __asm__("FUN_0809e5c4");
};

class CPlayerItemList {
public:
    ~CPlayerItemList();
    CPlayerItem *&at(int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_0[4];
};

class CPlayerManager {
public:
    void remove(void *player) __asm__("FUN_08c59a58");
};

CPlayerManager *playerManager() __asm__("FUN_08c59114");

class CPlayerBase {
public:
    virtual ~CPlayerBase();
    void update() __asm__("FUN_08c6d80c");

protected:
    char m_4[132];
    void *m_136;
    char m_140[286];
    unsigned char m_426;
    char m_427[13];
};

class CPlayer1056 : public CPlayerBase {
public:
    virtual ~CPlayer1056();
    void update() __asm__("FUN_087502a0");
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    CPlayerItemList m_440;
    CPlayerItemList m_456;
    CPlayerItemList m_472;
    CPlayerItemList m_488;
};

CPlayer1056::~CPlayer1056()
{
    int i;
    for (i = m_426 - 1; i >= 0; i--) {
        CPlayerItem *item = m_440.at(i);
        m_440.remove(i, i);
        delete item;
    }
    for (i = m_426 - 1; i >= 0; i--) {
        CPlayerItem *item = m_456.at(i);
        m_456.remove(i, i);
        delete item;
    }
    for (i = m_426 - 1; i >= 0; i--) {
        CPlayerItem *item = m_472.at(i);
        m_472.remove(i, i);
        delete item;
    }
    for (i = m_426 - 1; i >= 0; i--) {
        CPlayerItem *item = m_488.at(i);
        m_488.remove(i, i);
        delete item;
    }
    playerManager()->remove(m_136);
}

void CPlayer1056::update()
{
    CPlayerBase::update();
    int i;
    for (i = 0; i < m_426; i++)
        m_440.at(i)->update();
    for (i = 0; i < m_426; i++)
        m_456.at(i)->update();
    for (i = 0; i < m_426; i++)
        m_472.at(i)->update();
    for (i = 0; i < m_426; i++)
        m_488.at(i)->update();
}
