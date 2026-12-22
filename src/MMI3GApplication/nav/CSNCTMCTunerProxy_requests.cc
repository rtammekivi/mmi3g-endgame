/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CHBProxy.h"

struct CTMCStation {
    char m_0[13];
};

class CTMCStationSelection {
public:
    const unsigned short &program() const { return m_program; }
    const unsigned short &frequency() const { return m_frequency; }
    const int &quality() const { return m_quality; }
    const CTMCStation &station() const { return m_station; }
    void setProgram(const unsigned short &program) { m_program = program; }
    void setFrequency(const unsigned short &frequency) { m_frequency = frequency; }

    int m_0;
    unsigned short m_program;
    unsigned short m_frequency;
    CTMCStation m_station;
    int m_quality;
};

struct CSNCTMCTunerRequestValues {
    void setTuner(const unsigned char &tuner) { m_tuner = tuner; }

    int m_0;
    unsigned char m_tuner;
    CTMCStationSelection m_selection;
};

class CSNCTMCTunerRequest : public CHBProxyMessage {
public:
    CSNCTMCTunerRequestValues m_values;
};

class CSNCTMCTunerProxy : public CHBProxy {
public:
    void selectStation(unsigned char tuner, const CTMCStationSelection &selection) __asm__("FUN_08e4a6c8");

private:
    CSNCTMCTunerRequest *createRequest(int kind) __asm__("FUN_08e4a61c");
    void send(CSNCTMCTunerRequest *request) __asm__("FUN_08093164");
};

void CSNCTMCTunerProxy::selectStation(unsigned char tuner, const CTMCStationSelection &selection)
{
    CSNCTMCTunerRequest *request = createRequest(2);
    request->m_values.setTuner(tuner);
    CTMCStationSelection &target = request->m_values.m_selection;
    target.m_program = selection.m_program;
    target.m_frequency = selection.m_frequency;
    target.m_station = selection.m_station;
    target.m_quality = selection.m_quality;
    send(request);
}
