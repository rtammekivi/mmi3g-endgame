/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc _Znaj=0x0807e760 _Znwj=0x0807e738 _ZN17CNavTelegramStoreC1EPcii=0x09387aac _ZN19CNavTelegramDecoderC1Ev=0x09387d70 */
extern "C" void *memset(void *target, int value, unsigned size);

class CNavTelegramStore {
public:
    CNavTelegramStore(char *buffer, int size, int amount);

private:
    int m_0[5];
};

class CNavTelegramDecoder {
public:
    CNavTelegramDecoder();

private:
    enum { Size = 1024, BufferSize = 512, TelegramAmount = 10 };

    int m_0[26];
    CNavTelegramStore *m_store;
    int m_108[229];
};

CNavTelegramDecoder::CNavTelegramDecoder()
{
    memset(this, 0, Size);
    m_store = new CNavTelegramStore(new char[BufferSize], BufferSize, TelegramAmount);
}
