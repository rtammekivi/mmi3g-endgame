/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBRequestProxy.h"

struct CTVColour {
    int m_brightness;
    int m_contrast;
};

struct CTVModeCommand {
    CTVModeCommand();
    int m_type;
    char m_mode;
    int m_value;
};

struct CTVKeyCommand {
    CTVKeyCommand();
    int m_type;
    char m_group;
    char m_key;
};

class CTVParams {
public:
    void setColour(const CTVColour &colour) { m_colour = colour; }
    CTVParams();
    void setMode(const CTVModeCommand &mode) { m_mode = mode; }
    void setKey(const CTVKeyCommand &key) { m_key = key; }

private:
    char m_0[56];
    CTVColour m_colour;
    char m_64[8];
    CTVModeCommand m_mode;
    char m_84[4];
    CTVKeyCommand m_key;
};

struct CTVRequest : public CHBRequestMessage {
    CTVRequest();
    CTVParams m_params;
};

class CSGTVHI01Proxy : public CHBRequestProxy {
public:
    void setColour(const CTVColour &colour) __asm__("FUN_084782c8");
    void setMode(const CTVModeCommand &mode) __asm__("FUN_084783b4");
    void sendKey(const CTVKeyCommand &key) __asm__("FUN_0847842c");

private:
    CTVRequest *newRequest(int code) __asm__("FUN_08478014");
};

void CSGTVHI01Proxy::setColour(const CTVColour &colour)
{
    CTVRequest *request = newRequest(10);
    CTVParams &params = request->m_params;
    params.setColour(colour);
    post(request);
}

void CSGTVHI01Proxy::setMode(const CTVModeCommand &mode)
{
    CTVRequest *request = newRequest(18);
    CTVParams &params = request->m_params;
    params.setMode(mode);
    post(request);
}

void CSGTVHI01Proxy::sendKey(const CTVKeyCommand &key)
{
    CTVRequest *request = newRequest(20);
    CTVParams &params = request->m_params;
    params.setKey(key);
    post(request);
}
