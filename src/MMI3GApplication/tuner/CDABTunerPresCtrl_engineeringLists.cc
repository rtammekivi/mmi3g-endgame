/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CDABEngineeringFrequencyC1Ev=0x09076f4c _ZN9CHBStringD1Ev=0x08077774 _ZN8CDABListI24CDABEngineeringFrequencyE6appendERKS0_=0x088b6b04 _ZN8CDABListI24CDABEngineeringFrequencyE5clearEv=0x088b6958 _ZN11CDABMOTInfoC1Ev=0x09077154 _ZN8CDABListI11CDABMOTInfoE6appendERKS0_=0x088b7034 _ZN8CDABListI11CDABMOTInfoE5clearEv=0x088b6ec4 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceEngineeringFrequencyList __asm__("d_09d00730");
extern const char msgEngineeringFrequencyList[] __asm__("s_096957e8");
extern const char msgEngineeringFrequencyListComplete[] __asm__("s_09695824");
extern const char msgEngineeringFrequencyListRange[] __asm__("s_09695870");

static inline int either(int a, int b)
{
    return a | b;
}

static inline int both(int a, int b)
{
    return a & b;
}

void CDABTunerPresCtrl::processStatusEngineeringFrequencyListRU(unsigned pos, int timeout)
{
    CHBTrace trace(&traceEngineeringFrequencyList);
    if (pos <= 19) {
        int tag = m_device->getFrequencyList().getTag(pos);
        trace.info(msgEngineeringFrequencyList, pos, tag);
        if (either(tag == 0xffff, timeout == 1)) {
            trace.info(msgEngineeringFrequencyListComplete);
            m_frequencyListTimer.stop();
            CDABFrequencyListTable &table = m_device->getFrequencyList();
            CDABEngineeringFrequency frequency;
            CSPHDABTunerEngineeringStub::getEngineeringFrequencyList().clear();
            for (unsigned i = 0; i <= 19; i++) {
                if (m_frequencyFlags.test(i) == 1) {
                    int id = table.getTag(i);
                    if (id) {
                        frequency.m_frequency = table.getFrequency(id);
                        frequency.m_label = table.getLabel(id);
                        frequency.m_ensembleId = table.getEnsembleId(id);
                        frequency.m_ecc = table.getEcc(id);
                        CSPHDABTunerEngineeringStub::getEngineeringFrequencyList().append(frequency);
                    } else {
                        m_frequencyFlags.clear(i);
                    }
                }
            }
            printEngineeringFrequencyList();
            CSPHDABTunerEngineeringStub::notify(0xc0000012);
        } else {
            m_frequencyListTimer.start(5000, 1);
            if (!m_device->getFrequencyList().getEnsembleId(tag))
                m_frequencyFlags.clear(pos);
            else
                m_frequencyFlags.set(pos);
        }
    } else {
        trace.warning(msgEngineeringFrequencyListRange, pos);
    }
}

void CDABTunerPresCtrl::processStatusMOTDecoder(int pos, int timeout)
{
    if (both(timeout == 0, pos != 0)) {
        m_motTimer.start(500, 1);
        return;
    }
    CDABMOTTable &table = m_device->getMOTDecoder();
    CDABList<CDABMOTInfo> &list = CSPHDABTunerEngineeringStub::getMOTList();
    CDABMOTInfo info;
    list.clear();
    for (int i = 0; i < table.count(); i++) {
        info.m_values[0] = table.get0(i);
        info.m_values[1] = table.get1(i);
        info.m_values[2] = table.get2(i);
        info.m_values[3] = table.get3(i);
        info.m_values[4] = table.get4(i);
        info.m_values[5] = table.get5(i);
        info.m_values[6] = table.get6(i);
        info.m_values[7] = table.get7(i);
        info.m_values[8] = table.get8(i);
        info.m_values[9] = table.get9(i);
        info.m_values[10] = table.get10(i);
        info.m_values[11] = table.get11(i);
        info.print();
        list.append(info);
    }
    CSPHDABTunerEngineeringStub::notify(0xc0000017);
}
