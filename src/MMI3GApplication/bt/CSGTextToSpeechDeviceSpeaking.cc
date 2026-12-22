/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CTextToSpeechStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void onSpeechState(const int &state);

private:
    int m_4[69];
};

class CSGTextToSpeechDevice {
public:
    void speechStateChanged(int state) __asm__("FUN_0848682c");

private:
    CTextToSpeechStub *stub() { return &m_stub; }

    char m_0[20];
    CTextToSpeechStub m_stub;
    int m_active;
};

void CSGTextToSpeechDevice::speechStateChanged(int state)
{
    switch (state) {
    case 0:
        if (m_active > 1) {
            m_active--;
        } else {
            m_active = 0;
            stub()->onSpeechState(0);
        }
        break;
    case 1:
        if (m_active > 0) {
            m_active++;
        } else {
            m_active = 1;
            stub()->onSpeechState(1);
        }
        break;
    }
}
