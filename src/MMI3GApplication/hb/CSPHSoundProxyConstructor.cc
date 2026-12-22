/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN14CSPHSoundProxyC1Eii=0x091ad9c4 _ZTV14CSPHSoundProxy=0x099d9854 _ZN12Attribute100C1Ev=0x091a9f28 _ZN12Attribute112C1Ev=0x091a9f76 _ZN12Attribute120C1Ev=0x091a9fce _ZN12Attribute128C1Ev=0x091aa012 _ZN12Attribute136C1Ev=0x091aa056 _ZN12Attribute144C1Ev=0x091aa09a _ZN12Attribute152C1Ev=0x091aa0de _ZN12Attribute160C1Ev=0x091aa122 _ZN12Attribute168C1Ev=0x091aa166 _ZN12Attribute176C1Ev=0x091aa1aa _ZN12Attribute184C1Ev=0x091aa1ee _ZN12Attribute192C1Ev=0x091aa22c _ZN12Attribute200C1Ev=0x091aa270 _ZN12Attribute236C1Ev=0x091aa2ca _ZN12Attribute284C1Ev=0x091aa344 */

const int *attributeInfo() __asm__("FUN_091ad96c");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute100 {
    Attribute100();

    int m_0[3];
};

struct Attribute112 {
    Attribute112();

    int m_0[2];
};

struct Attribute120 {
    Attribute120();

    int m_0[2];
};

struct Attribute128 {
    Attribute128();

    int m_0[2];
};

struct Attribute136 {
    Attribute136();

    int m_0[2];
};

struct Attribute144 {
    Attribute144();

    int m_0[2];
};

struct Attribute152 {
    Attribute152();

    int m_0[2];
};

struct Attribute160 {
    Attribute160();

    int m_0[2];
};

struct Attribute168 {
    Attribute168();

    int m_0[2];
};

struct Attribute176 {
    Attribute176();

    int m_0[2];
};

struct Attribute184 {
    Attribute184();

    int m_0[2];
};

struct Attribute192 {
    Attribute192();

    int m_0[2];
};

struct Attribute200 {
    Attribute200();

    int m_0;
};

struct Attribute236 {
    Attribute236();

    int m_0[12];
};

struct Attribute284 {
    Attribute284();

    int m_0[39];
};

class CSPHSoundProxy : public CHBClient {
public:
    CSPHSoundProxy(int a, int b);
    virtual ~CSPHSoundProxy();

private:
    Attribute100 m_100;
    Attribute112 m_112;
    Attribute120 m_120;
    Attribute128 m_128;
    Attribute136 m_136;
    Attribute144 m_144;
    Attribute152 m_152;
    Attribute160 m_160;
    Attribute168 m_168;
    Attribute176 m_176;
    Attribute184 m_184;
    Attribute192 m_192;
    Attribute200 m_200;
    Attribute200 m_204;
    Attribute200 m_208;
    Attribute200 m_212;
    Attribute200 m_216;
    Attribute200 m_220;
    Attribute200 m_224;
    Attribute200 m_228;
    char m_232[4];
    Attribute236 m_236;
    Attribute284 m_284;
    Attribute200 m_440;
};

CSPHSoundProxy::CSPHSoundProxy(int a, int b)
    : CHBClient(a, b, 71, attributeInfo(), reinterpret_cast<char *>(this) + 316, reinterpret_cast<char *>(this) + 412)
{
}
