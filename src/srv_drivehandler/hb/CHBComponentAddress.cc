/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN10CHBAddressC1ERK10CHBProcessRK10CHBChannel=0x08049d20 _ZN10CHBProcessC1ERKS_=0x0804c38e _ZN10CHBChannelC1ERKS_=0x0804c9ca */

struct CHBProcess {
    CHBProcess(const CHBProcess &other);
    bool operator!=(const CHBProcess &other) const __asm__("FUN_08049d08");
    char m_0[8];
};

struct CHBChannel {
    CHBChannel(const CHBChannel &other);
    bool operator!=(const CHBChannel &other) const __asm__("FUN_080490a0");
    char m_0[8];
};

extern const CHBProcess hbInvalidProcess __asm__("d_080804f8");
extern const CHBChannel hbInvalidChannel __asm__("d_08080504");
extern const char sourceFileAddress[] __asm__("s_08076408");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c") __attribute__((noreturn));

class CHBAddress {
public:
    CHBAddress(const CHBProcess &process, const CHBChannel &channel);

private:
    CHBProcess m_process;
    CHBChannel m_channel;
};

CHBAddress::CHBAddress(const CHBProcess &process, const CHBChannel &channel)
    : m_process(process), m_channel(channel)
{
    if (!(m_process != hbInvalidProcess && m_channel != hbInvalidChannel))
        hbAssertFailed(33, sourceFileAddress);
}

class CHBComponent {
public:
    CHBAddress address() const __asm__("FUN_08071c7c");

private:
    char m_0[20];
    CHBProcess m_process;
    CHBChannel m_channel;
};

CHBAddress CHBComponent::address() const
{
    return CHBAddress(m_process, m_channel);
}
