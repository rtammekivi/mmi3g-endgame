/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSGMapping __asm__("d_09cd9638");
extern const char msgRegisterSourceMapping[] __asm__("s_094e53b0");
extern const char msgRegisterSourceInvalid[] __asm__("s_094e53f8");
extern const char keyRegisterSourceMapping[] __asm__("s_094e543c");
extern const char keyGetSourceMapping[] __asm__("s_094e545c");
extern const char msgGetSourceInvalid[] __asm__("s_094e5474");
extern const char msgGetSourceMapping[] __asm__("s_094e54b0");
extern const char msgRegisterSinkMapping[] __asm__("s_094e54f4");
extern const char msgRegisterSinkInvalid[] __asm__("s_094e553c");
extern const char keyRegisterSinkMapping[] __asm__("s_094e557c");
extern const char keyGetSinkMapping[] __asm__("s_094e5598");
extern const char msgGetSinkInvalid[] __asm__("s_094e55b0");
extern const char msgGetSinkMapping[] __asm__("s_094e55e8");

const char *sourceName(int id) __asm__("FUN_083816d8");
const char *sinkName(int id) __asm__("FUN_08381cb0");
void reportMissingRegistration(const char *request) __asm__("FUN_083898a0");

class CAudioMappingServer {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void registerSourceMapping(int src, unsigned char a, unsigned char b, unsigned char c);
    virtual void registerSinkMapping(int sink, unsigned char a, unsigned char b, unsigned char c);
    virtual int getSourceMapping(int src, unsigned char *a, unsigned char *b, unsigned char *c);
    virtual int getSinkMapping(int sink, unsigned char *a, unsigned char *b, unsigned char *c);
};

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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void responseGetSourceMapping(const int &src, const unsigned char &a, const unsigned char &b,
                                          const unsigned char &c);
    virtual void responseGetSinkMapping(const int &sink, const unsigned char &a, const unsigned char &b,
                                        const unsigned char &c);

    void requestRegisterSourceMapping(const int &src, const unsigned char &a, const unsigned char &b,
                                      const unsigned char &c) __asm__("FUN_083899ec");
    void requestGetSourceMapping(const int &src) __asm__("FUN_08389ad4");
    void requestRegisterSinkMapping(const int &sink, const unsigned char &a, const unsigned char &b,
                                    const unsigned char &c) __asm__("FUN_08389c0c");
    void requestGetSinkMapping(const int &sink) __asm__("FUN_08389cec");

private:
    int checkAvailable(const char *request) __asm__("FUN_083898f8");
    void postError(unsigned id) __asm__("FUN_0838f6b4");

    char m_4[276];
    CAudioMappingServer *m_server;
};

void CGAudioManagementDevCtrl::requestRegisterSourceMapping(const int &src, const unsigned char &a,
                                                            const unsigned char &b, const unsigned char &c)
{
    CHBTrace t(&traceSGMapping);
    t.info(msgRegisterSourceMapping, sourceName(src), a, b, c);
    if (((src == -1) | (src == -3)) != 0 || src == -2) {
        t.error(msgRegisterSourceInvalid);
        return;
    }
    if (!checkAvailable(keyRegisterSourceMapping))
        return;
    m_server->registerSourceMapping(src, a, b, c);
}

void CGAudioManagementDevCtrl::requestGetSourceMapping(const int &src)
{
    CHBTrace t(&traceSGMapping);
    if (!m_server) {
        reportMissingRegistration(keyGetSourceMapping);
        postError(0x80000005);
        return;
    }
    unsigned char a, b, c;
    bool invalid = src == -1 || src == -3 || src == -2;
    if (invalid) {
        t.error(msgGetSourceInvalid, sourceName(src));
        a = b = c = 0xff;
    } else if (!m_server->getSourceMapping(src, &a, &b, &c)) {
        a = b = c = 0xff;
    }
    responseGetSourceMapping(src, a, b, c);
    t.info(msgGetSourceMapping, sourceName(src), a, b, c);
}

void CGAudioManagementDevCtrl::requestRegisterSinkMapping(const int &sink, const unsigned char &a,
                                                          const unsigned char &b, const unsigned char &c)
{
    CHBTrace t(&traceSGMapping);
    t.info(msgRegisterSinkMapping, sinkName(sink), a, b, c);
    bool invalid = sink == -1 || sink == -2;
    if (invalid) {
        t.error(msgRegisterSinkInvalid);
        return;
    }
    if (!checkAvailable(keyRegisterSinkMapping))
        return;
    m_server->registerSinkMapping(sink, a, b, c);
}

void CGAudioManagementDevCtrl::requestGetSinkMapping(const int &sink)
{
    CHBTrace t(&traceSGMapping);
    if (!m_server) {
        reportMissingRegistration(keyGetSinkMapping);
        postError(0x80000006);
        return;
    }
    unsigned char a, b, c;
    bool invalid = sink == -1 || sink == -2;
    if (invalid) {
        t.error(msgGetSinkInvalid, sinkName(sink));
        a = b = c = 0xff;
    } else if (!m_server->getSinkMapping(sink, &a, &b, &c)) {
        a = b = c = 0xff;
    }
    responseGetSinkMapping(sink, a, b, c);
    t.info(msgGetSinkMapping, sinkName(sink), a, b, c);
}
