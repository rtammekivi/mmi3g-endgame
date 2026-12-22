/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CBTProfileString {
public:
    void assign(const char *text) __asm__("FUN_08078040");

private:
    const char *m_text;
};

class CBTProfileService {
public:
    virtual ~CBTProfileService();

private:
    CBTProfileString m_name;
    unsigned short m_serviceClass;
};

void initProfileService(CBTProfileService *service, const CBTProfileString &name, const unsigned short &serviceClass)
    __asm__("FUN_08485f5c");

extern CBTProfileService profileServices[35] __asm__("d_09cdcd04");
extern const unsigned short serviceClasses[] __asm__("d_09521a20");
extern const char s_09521a70[] __asm__("s_09521a70");
extern const char s_09521a7c[] __asm__("s_09521a7c");
extern const char s_09521a84[] __asm__("s_09521a84");
extern const char s_09521a88[] __asm__("s_09521a88");
extern const char s_09521a90[] __asm__("s_09521a90");
extern const char s_09521a98[] __asm__("s_09521a98");
extern const char s_09521aa4[] __asm__("s_09521aa4");
extern const char s_09521aa8[] __asm__("s_09521aa8");
extern const char s_09521aac[] __asm__("s_09521aac");
extern const char s_09521ab8[] __asm__("s_09521ab8");
extern const char s_09521abc[] __asm__("s_09521abc");
extern const char s_09521ac0[] __asm__("s_09521ac0");
extern const char s_09521acc[] __asm__("s_09521acc");
extern const char s_09521ad8[] __asm__("s_09521ad8");
extern const char s_09521ae8[] __asm__("s_09521ae8");
extern const char s_09521af0[] __asm__("s_09521af0");
extern const char s_09521b04[] __asm__("s_09521b04");
extern const char s_09521b08[] __asm__("s_09521b08");
extern const char s_09521b0c[] __asm__("s_09521b0c");
extern const char s_09521b10[] __asm__("s_09521b10");
extern const char s_09521b18[] __asm__("s_09521b18");
extern const char s_09521b1c[] __asm__("s_09521b1c");
extern const char s_09521b28[] __asm__("s_09521b28");
extern const char s_09521b2c[] __asm__("s_09521b2c");
extern const char s_09521b34[] __asm__("s_09521b34");
extern const char s_09521b3c[] __asm__("s_09521b3c");
extern const char s_09521b48[] __asm__("s_09521b48");
extern const char s_09521b54[] __asm__("s_09521b54");
extern const char s_09521b60[] __asm__("s_09521b60");
extern const char s_09521b6c[] __asm__("s_09521b6c");
extern const char s_09521b74[] __asm__("s_09521b74");
extern const char s_09521b7c[] __asm__("s_09521b7c");
extern const char s_09521b80[] __asm__("s_09521b80");
extern const char s_09521b88[] __asm__("s_09521b88");
extern const char s_09521b90[] __asm__("s_09521b90");

void initializeProfileServices(int initialize, int priority) __asm__("FUN_0848609c");

void initializeProfileServices(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1) {
        CBTProfileString name;
        name.assign(s_09521a70);
        initProfileService(&profileServices[0], name, serviceClasses[29]);
        name.assign(s_09521a7c);
        initProfileService(&profileServices[1], name, serviceClasses[28]);
        name.assign(s_09521a84);
        initProfileService(&profileServices[2], name, serviceClasses[28]);
        name.assign(s_09521a88);
        initProfileService(&profileServices[3], name, serviceClasses[27]);
        name.assign(s_09521a90);
        initProfileService(&profileServices[4], name, serviceClasses[26]);
        name.assign(s_09521a98);
        initProfileService(&profileServices[5], name, serviceClasses[26]);
        name.assign(s_09521aa4);
        initProfileService(&profileServices[6], name, serviceClasses[25]);
        name.assign(s_09521aa8);
        initProfileService(&profileServices[7], name, serviceClasses[24]);
        name.assign(s_09521aac);
        initProfileService(&profileServices[8], name, serviceClasses[23]);
        name.assign(s_09521ab8);
        initProfileService(&profileServices[9], name, serviceClasses[22]);
        name.assign(s_09521abc);
        initProfileService(&profileServices[10], name, serviceClasses[21]);
        name.assign(s_09521ac0);
        initProfileService(&profileServices[11], name, serviceClasses[20]);
        name.assign(s_09521acc);
        initProfileService(&profileServices[12], name, serviceClasses[19]);
        name.assign(s_09521ad8);
        initProfileService(&profileServices[13], name, serviceClasses[18]);
        name.assign(s_09521ae8);
        initProfileService(&profileServices[14], name, serviceClasses[17]);
        name.assign(s_09521af0);
        initProfileService(&profileServices[15], name, serviceClasses[16]);
        name.assign(s_09521b04);
        initProfileService(&profileServices[16], name, serviceClasses[15]);
        name.assign(s_09521b08);
        initProfileService(&profileServices[17], name, serviceClasses[14]);
        name.assign(s_09521b0c);
        initProfileService(&profileServices[18], name, serviceClasses[13]);
        name.assign(s_09521b10);
        initProfileService(&profileServices[19], name, serviceClasses[12]);
        name.assign(s_09521b18);
        initProfileService(&profileServices[20], name, serviceClasses[11]);
        name.assign(s_09521b1c);
        initProfileService(&profileServices[21], name, serviceClasses[10]);
        name.assign(s_09521b28);
        initProfileService(&profileServices[22], name, serviceClasses[9]);
        name.assign(s_09521b2c);
        initProfileService(&profileServices[23], name, serviceClasses[8]);
        name.assign(s_09521b34);
        initProfileService(&profileServices[24], name, serviceClasses[7]);
        name.assign(s_09521b3c);
        initProfileService(&profileServices[25], name, serviceClasses[6]);
        name.assign(s_09521b48);
        initProfileService(&profileServices[26], name, serviceClasses[5]);
        name.assign(s_09521b54);
        initProfileService(&profileServices[27], name, serviceClasses[4]);
        name.assign(s_09521b60);
        initProfileService(&profileServices[28], name, serviceClasses[3]);
        name.assign(s_09521b6c);
        initProfileService(&profileServices[29], name, serviceClasses[2]);
        name.assign(s_09521b74);
        initProfileService(&profileServices[30], name, serviceClasses[1]);
        name.assign(s_09521b7c);
        initProfileService(&profileServices[31], name, serviceClasses[1]);
        name.assign(s_09521b80);
        initProfileService(&profileServices[32], name, serviceClasses[0]);
        name.assign(s_09521b88);
        initProfileService(&profileServices[33], name, serviceClasses[0]);
        name.assign(s_09521b90);
        initProfileService(&profileServices[34], name, serviceClasses[0]);
    }
    if (int now = priority == 0xffff && initialize == 0) {
        CBTProfileService *service = profileServices + 35;
        for (;;) {
            if (service == profileServices)
                break;
            service--;
            service->~CBTProfileService();
        }
    }
}
