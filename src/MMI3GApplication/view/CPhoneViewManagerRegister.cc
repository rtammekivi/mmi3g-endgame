/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CView {
private:
    int m_0;
};

class CPhoneViewManager {
public:
    void registerViews() __asm__("FUN_0875c9ac");

private:
    void registerView(CView *view) __asm__("FUN_08091478");
    void setModes(unsigned char first, unsigned char second, unsigned char third)
    {
        m_172 = first;
        m_173 = second;
        m_174 = third;
    }

    int m_0;
    char m_4[168];
    unsigned char m_172;
    unsigned char m_173;
    unsigned char m_174;
    char m_175[9];
    CView m_184;
    char m_188[400];
    CView m_588;
    char m_592[352];
    CView m_944;
    char m_948[352];
    CView m_1300;
    char m_1304[376];
    CView m_1680;
    char m_1684[464];
    CView m_2148;
    char m_2152[396];
    CView m_2548;
    char m_2552[352];
    CView m_2904;
    char m_2908[400];
    CView m_3308;
    char m_3312[472];
    CView m_3784;
    char m_3788[352];
    CView m_4140;
    char m_4144[352];
    CView m_4496;
    char m_4500[352];
    CView m_4852;
    char m_4856[376];
    CView m_5232;
    char m_5236[420];
    CView m_5656;
    char m_5660[432];
    CView m_6092;
    char m_6096[400];
    CView m_6496;
    char m_6500[400];
    CView m_6900;
    char m_6904[352];
    CView m_7256;
    char m_7260[352];
    CView m_7612;
    char m_7616[352];
    CView m_7968;
    char m_7972[352];
    CView m_8324;
    char m_8328[352];
    CView m_8680;
    char m_8684[352];
    CView m_9036;
    char m_9040[352];
    CView m_9392;
    char m_9396[352];
    CView m_9748;
    char m_9752[352];
    CView m_10104;
    char m_10108[352];
    CView m_10460;
    char m_10464[352];
    CView m_10816;
    char m_10820[396];
    CView m_11216;
    char m_11220[396];
    CView m_11616;
    char m_11620[400];
    CView m_12020;
    char m_12024[400];
    CView m_12424;
};

void CPhoneViewManager::registerViews()
{
    registerView(&m_184);
    registerView(&m_588);
    registerView(&m_944);
    registerView(&m_1300);
    registerView(&m_1680);
    registerView(&m_2148);
    registerView(&m_2548);
    registerView(&m_2904);
    registerView(&m_3308);
    registerView(&m_3784);
    registerView(&m_4140);
    registerView(&m_4496);
    registerView(&m_4852);
    registerView(&m_5232);
    registerView(&m_5656);
    registerView(&m_6092);
    registerView(&m_6496);
    registerView(&m_6900);
    registerView(&m_7256);
    registerView(&m_7612);
    registerView(&m_7968);
    registerView(&m_8324);
    registerView(&m_8680);
    registerView(&m_9036);
    registerView(&m_9392);
    registerView(&m_9748);
    registerView(&m_10104);
    registerView(&m_10460);
    registerView(&m_10816);
    registerView(&m_11216);
    registerView(&m_11616);
    registerView(&m_12020);
    registerView(&m_12424);
    setModes(1, 1, 0);
}
