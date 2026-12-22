/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CVideoInputD1Ev=0x086ef64e _ZN10CVideoModeD1Ev=0x086ef6a8 */

class CVideoInput {
public:
    ~CVideoInput();
    void set(unsigned char id, unsigned char channel, unsigned char standard, unsigned char flag = 0,
        unsigned char value0 = 255, unsigned char value1 = 255, unsigned char value2 = 255, unsigned char value3 = 255, unsigned char value4 = 255, unsigned char value5 = 255, unsigned char value6 = 255, unsigned char value7 = 255) __asm__("FUN_086ef5fc");

private:
    unsigned char m_data[12];
};

class CVideoMode {
public:
    ~CVideoMode();
    void set(unsigned char id, unsigned char enabled, unsigned char visible,
        unsigned char value0 = 0, unsigned char value1 = 0, unsigned char value2 = 0, unsigned char value3 = 0, unsigned char value4 = 0, unsigned char value5 = 0, unsigned char value6 = 0, unsigned char value7 = 0) __asm__("FUN_086ef65c");

private:
    unsigned char m_data[16];
};

struct CHBString;

void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void destroyString(CHBString *string) __asm__("FUN_08077774");

extern CHBString videoControlDevice __asm__("d_09cf5b20");
extern CHBString videoWatchdogDevice __asm__("d_09cf5b1c");
extern CVideoInput videoInputs[16] __asm__("d_09cf5a5c");
extern CVideoMode videoModes[9] __asm__("d_09cf59cc");
extern const char videoControlPath[] __asm__("s_095d00c0");
extern const char videoWatchdogPath[] __asm__("s_095d00d0");

void staticInitCVideoInput(int initialize, int priority) __asm__("FUN_086ef6b8");

void staticInitCVideoInput(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&videoControlDevice, videoControlPath);
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&videoWatchdogDevice, videoWatchdogPath);
    if (int now = priority == 0xffff && initialize == 1) {
        int remaining = 15;
        videoInputs[0].set(11, 1, 2);
        --remaining;
        videoInputs[1].set(11, 2, 2);
        --remaining;
        videoInputs[2].set(2, 1, 1);
        --remaining;
        videoInputs[3].set(2, 2, 1);
        --remaining;
        videoInputs[4].set(15, 1, 1);
        --remaining;
        videoInputs[5].set(15, 2, 1);
        --remaining;
        videoInputs[6].set(3, 1, 0);
        --remaining;
        videoInputs[7].set(3, 2, 0);
        --remaining;
        videoInputs[8].set(19, 1, 0);
        --remaining;
        videoInputs[9].set(19, 2, 0);
        --remaining;
        videoInputs[10].set(17, 1, 0);
        --remaining;
        videoInputs[11].set(17, 2, 0);
        --remaining;
        videoInputs[12].set(18, 1, 0);
        --remaining;
        videoInputs[13].set(18, 2, 0);
        --remaining;
        videoInputs[14].set(4, 1, 255, 1);
        --remaining;
        videoInputs[15].set(4, 2, 255, 1);
        --remaining;
    }
    if (int now = priority == 0xffff && initialize == 1) {
        videoModes[0].set(0, 1, 1);
        videoModes[1].set(1, 1, 1);
        videoModes[2].set(2, 1, 1);
        videoModes[3].set(3, 1, 1);
        videoModes[4].set(4, 1, 1);
        videoModes[5].set(5, 0, 1);
        videoModes[6].set(6, 0, 1);
        videoModes[7].set(9, 1, 1);
        videoModes[8].set(7, 1, 0);
    }
    if (int now = priority == 0xffff && initialize == 0) {
        CVideoMode *mode = &videoModes[9];
        for (;;) {
            if (mode == videoModes)
                break;
            --mode;
            mode->~CVideoMode();
        }
    }
    if (int now = priority == 0xffff && initialize == 0) {
        CVideoInput *input = &videoInputs[16];
        for (;;) {
            if (input == videoInputs)
                break;
            --input;
            input->~CVideoInput();
        }
    }
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&videoWatchdogDevice);
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&videoControlDevice);
}
