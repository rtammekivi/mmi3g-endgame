/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x080550a0 _ZN10CHBAddressC1ERK10CHBProcessRK10CHBChannel=0x08049d20 _ZN10CHBAddressD1Ev=0x080467d0 _ZN10CHBMessageC1ERK10CHBAddressiii=0x080499f8 */
void *operator new(unsigned size) throw();

class CHBProcess {
    int m_0[2];
};

class CHBChannel {
    int m_0[2];
};

class CHBAddress {
public:
    CHBAddress(const CHBProcess &process, const CHBChannel &channel);
    ~CHBAddress();

private:
    int m_0[4];
};

class CHBMessage {
public:
    CHBMessage(const CHBAddress &address, int type, int id, int sequence);

private:
    int m_0[14];
};

class CHBProxyBase {
public:
    void request(int type, int id) __asm__("FUN_08071e90");
    void send(CHBMessage *message) __asm__("FUN_08071ca4");

private:
    int m_0[5];
    CHBProcess m_address;
    CHBChannel m_channel;
};

void CHBProxyBase::request(int type, int id)
{
    CHBAddress address(m_address, m_channel);
    send(new CHBMessage(address, type, id, 0));
}
