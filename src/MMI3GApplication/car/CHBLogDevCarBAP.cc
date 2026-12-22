/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV15CHBLogDevCarBAP=0x099dd810 _ZN15CHBLogDevCarBAPC1EhhP15CHBEventHandler=0x091e5314 _ZN13CHBLogDevBaseC2EhhP15CHBEventHandler=0x08c6ed74 _ZN18CCarBAPFunction405C1Ev=0x091d43c8 _ZN18CCarBAPFunction406C1Ev=0x091d5594 _ZN18CCarBAPFunction409C1Ev=0x091d6488 _ZN18CCarBAPFunction40aC1Ev=0x091d6c50 _ZN18CCarBAPFunction40dC1Ev=0x091d73a4 _ZN18CCarBAPFunction40eC1Ev=0x091d7770 _ZN18CCarBAPFunction411C1Ev=0x091d7a9c _ZN18CCarBAPFunction412C1Ev=0x091d8460 _ZN18CCarBAPFunction415C1Ev=0x091d8750 _ZN18CCarBAPFunction416C1Ev=0x091d8a10 _ZN18CCarBAPFunction417C1Ev=0x091d8ce0 _ZN18CCarBAPFunction418C1Ev=0x091d91dc _ZN18CCarBAPFunction419C1Ev=0x091d96a4 _ZN18CCarBAPFunction41aC1Ev=0x091d9a68 _ZN18CCarBAPFunction41bC1Ev=0x091d9dc4 _ZN18CCarBAPFunction41cC1Ev=0x091da494 _ZN18CCarBAPFunction41dC1Ev=0x091da860 _ZN18CCarBAPFunction41eC1Ev=0x091dac94 _ZN18CCarBAPFunction443C1Ev=0x091db028 _ZN18CCarBAPFunction444C1Ev=0x091db45c _ZN18CCarBAPFunction41fC1Ev=0x091db7f0 _ZN18CCarBAPFunction420C1Ev=0x091dbbe0 _ZN18CCarBAPFunction421C1Ev=0x091dbf68 _ZN18CCarBAPFunction422C1Ev=0x091dc54c _ZN18CCarBAPFunction425C1Ev=0x091dca18 _ZN18CCarBAPFunction426C1Ev=0x091dce0c _ZN18CCarBAPFunction427C1Ev=0x091dd198 _ZN18CCarBAPFunction428C1Ev=0x091dd464 _ZN18CCarBAPFunction429C1Ev=0x091ddb10 _ZN18CCarBAPFunction42aC1Ev=0x091dded8 _ZN18CCarBAPFunction42bC1Ev=0x091de828 _ZN18CCarBAPFunction42cC1Ev=0x091df0c4 _ZN18CCarBAPFunction42dC1Ev=0x091df560 _ZN18CCarBAPFunction42eC1Ev=0x091df7ac _ZN18CCarBAPFunction42fC1Ev=0x091dfa6c _ZN18CCarBAPFunction430C1Ev=0x091dff1c _ZN18CCarBAPFunction433C1Ev=0x091e0364 _ZN18CCarBAPFunction434C1Ev=0x091e0fe4 _ZN18CCarBAPFunction435C1Ev=0x091e1554 _ZN18CCarBAPFunction436C1Ev=0x091e19e8 _ZN18CCarBAPFunction437C1Ev=0x091e1d48 _ZN18CCarBAPFunction438C1Ev=0x091e2148 _ZN18CCarBAPFunction439C1Ev=0x091e24ac _ZN18CCarBAPFunction43aC1Ev=0x091e2804 _ZN18CCarBAPFunction43bC1Ev=0x091e2af8 _ZN18CCarBAPFunction440C1Ev=0x091e2d20 _ZN18CCarBAPFunction442C1Ev=0x091e332c _ZN18CCarBAPFunction445C1Ev=0x091e372c _ZN18CCarBAPFunction446C1Ev=0x091e3a18 */
#include "CHBLogDevCarBAP.h"

CHBLogDevCarBAP::CHBLogDevCarBAP(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler)
    : CHBLogDevBase(fblockId, instanceId, handler)
{
    registerFunctions(fblockId);
}

void CHBLogDevCarBAP::registerFunctions(unsigned char)
{
    m_function405.setDevice(this);
    m_function406.setDevice(this);
    m_function409.setDevice(this);
    m_function40a.setDevice(this);
    m_function40d.setDevice(this);
    m_function40e.setDevice(this);
    m_function411.setDevice(this);
    m_function412.setDevice(this);
    m_function415.setDevice(this);
    m_function416.setDevice(this);
    m_function417.setDevice(this);
    m_function418.setDevice(this);
    m_function419.setDevice(this);
    m_function41a.setDevice(this);
    m_function41b.setDevice(this);
    m_function41c.setDevice(this);
    m_function41d.setDevice(this);
    m_function41e.setDevice(this);
    m_function443.setDevice(this);
    m_function444.setDevice(this);
    m_function41f.setDevice(this);
    m_function420.setDevice(this);
    m_function421.setDevice(this);
    m_function422.setDevice(this);
    m_function425.setDevice(this);
    m_function426.setDevice(this);
    m_function427.setDevice(this);
    m_function428.setDevice(this);
    m_function429.setDevice(this);
    m_function42a.setDevice(this);
    m_function42b.setDevice(this);
    m_function42c.setDevice(this);
    m_function42d.setDevice(this);
    m_function42e.setDevice(this);
    m_function42f.setDevice(this);
    m_function430.setDevice(this);
    m_function433.setDevice(this);
    m_function434.setDevice(this);
    m_function435.setDevice(this);
    m_function436.setDevice(this);
    m_function437.setDevice(this);
    m_function438.setDevice(this);
    m_function439.setDevice(this);
    m_function43a.setDevice(this);
    m_function43b.setDevice(this);
    m_function440.setDevice(this);
    m_function442.setDevice(this);
    m_function445.setDevice(this);
    m_function446.setDevice(this);
    unsigned short id = 0;
    id = m_function405.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function405);
    id = m_function406.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function406);
    id = m_function409.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function409);
    id = m_function40a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function40a);
    id = m_function40d.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function40d);
    id = m_function40e.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function40e);
    id = m_function411.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function411);
    id = m_function412.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function412);
    id = m_function415.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function415);
    id = m_function416.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function416);
    id = m_function417.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function417);
    id = m_function418.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function418);
    id = m_function419.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function419);
    id = m_function41a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function41a);
    id = m_function41b.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function41b);
    id = m_function41c.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function41c);
    id = m_function41d.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function41d);
    id = m_function41e.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function41e);
    id = m_function443.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function443);
    id = m_function444.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function444);
    id = m_function41f.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function41f);
    id = m_function420.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function420);
    id = m_function421.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function421);
    id = m_function422.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function422);
    id = m_function425.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function425);
    id = m_function426.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function426);
    id = m_function427.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function427);
    id = m_function428.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function428);
    id = m_function429.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function429);
    id = m_function42a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function42a);
    id = m_function42b.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function42b);
    id = m_function42c.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function42c);
    id = m_function42d.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function42d);
    id = m_function42e.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function42e);
    id = m_function42f.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function42f);
    id = m_function430.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function430);
    id = m_function433.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function433);
    id = m_function434.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function434);
    id = m_function435.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function435);
    id = m_function436.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function436);
    id = m_function437.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function437);
    id = m_function438.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function438);
    id = m_function439.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function439);
    id = m_function43a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function43a);
    id = m_function43b.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function43b);
    id = m_function440.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function440);
    id = m_function442.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function442);
    id = m_function445.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function445);
    id = m_function446.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function446);
}
