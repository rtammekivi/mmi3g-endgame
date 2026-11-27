/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBAddressC1ERK10CHBProcessRK10CHBChannel=0x0806fe78 _ZN10CHBProcessC1ERKS_=0x08072692 _ZN10CHBChannelC1ERKS_=0x08073d42 */

struct CHBProcess {
    CHBProcess(const CHBProcess &other);
    bool operator!=(const CHBProcess &other) const __asm__("FUN_0806fe60");
    char m_0[8];
};

struct CHBChannel {
    CHBChannel(const CHBChannel &other);
    bool operator!=(const CHBChannel &other) const __asm__("FUN_0806d740");
    char m_0[8];
};

extern const CHBProcess hbInvalidProcess __asm__("d_09a6b37c");
extern const CHBChannel hbInvalidChannel __asm__("d_09a6b3b0");
extern const char sourceFileAddress[] __asm__("s_093d4af8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc") __attribute__((noreturn));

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
    CHBAddress address() const __asm__("FUN_0809313c");

private:
    char m_0[20];
    CHBProcess m_process;
    CHBChannel m_channel;
};

CHBAddress CHBComponent::address() const
{
    return CHBAddress(m_process, m_channel);
}
