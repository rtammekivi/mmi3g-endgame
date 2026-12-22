/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc _ZN12CDABEnsembleC1Ev=0x0907605c _ZN12CDABEnsembleD1Ev=0x088adbfc _ZN11CDABServiceC1Ev=0x09076a28 _ZN11CDABServiceD1Ev=0x088af6c4 _ZN13CDABComponentC1Ev=0x09076118 _ZN13CDABComponentD1Ev=0x088adbfc _ZN15CDABDataServiceC1Ev=0x090762d0 _ZN15CDABDataServiceD1Ev=0x088af8b8 _ZN8CDABListI12CDABEnsembleEixEi=0x088b2da4 _ZN8CDABListI11CDABServiceEixEi=0x088b274c _ZN8CDABListI13CDABComponentEixEi=0x088b3ab0 _ZN8CDABListI15CDABDataServiceEixEi=0x088b3010 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceSortEnsembleList __asm__("d_09d0067c");
extern const CHBTraceInfo traceSortServiceList __asm__("d_09d00670");
extern const char msgSwapping[] __asm__("s_09695190");
extern const CHBTraceInfo traceSortComponentList __asm__("d_09d00664");

extern "C" void *memset(void *buffer, int value, unsigned size);

static inline int both(int a, int b)
{
    return a & b;
}
void ddEncodeText(const CHBString &text, unsigned short *buffer, unsigned size) __asm__("FUN_088bc158");

struct CDABServiceSortKey {
    unsigned short m_ensembleId;
    unsigned short m_label[16];
};

struct CDABComponentSortKey {
    unsigned short m_ensembleId;
    unsigned short m_sid;
    unsigned short m_label[16];
};

void CDABTunerPresCtrl::rankTexts(const unsigned short *texts, unsigned width, unsigned char *ranks, unsigned count)
{
    memset(ranks, 0, count);
    if (both(count > 1, texts != 0) && ranks) {
        for (unsigned i = 0; i < count - 1; i++) {
            for (unsigned j = i + 1; j < count; j++) {
                unsigned k = 0;
                while (k < width) {
                    const unsigned short &first = texts[i * width + k];
                    const unsigned short &second = texts[j * width + k];
                    if (first == second) {
                        if (!first) {
                            ranks[j]++;
                            break;
                        }
                        k++;
                    } else if (first > second) {
                        ranks[i]++;
                        break;
                    } else {
                        ranks[j]++;
                        break;
                    }
                }
                if (k >= width)
                    ranks[j]++;
            }
        }
    }
}

void CDABTunerPresCtrl::sortEnsembleList()
{
    CHBTrace trace(&traceSortEnsembleList);
    CDABList<CDABEnsemble> &list = CSPHDABTunerStub::getEnsembleList();
    int count = list.count() > 254 ? 255 : list.count();
    if (count > 1) {
        unsigned char ranks[255];
        unsigned short texts[255][16];
        unsigned char order[255];
        int i;
        for (i = 0; i < count; i++)
            ddEncodeText(list[i].getLabel(), texts[i], 16);
        rankTexts(texts[0], 16, ranks, count);
        CDABEnsemble first;
        for (i = 0; i < count - 1; i++) {
            if (ranks[i] != 255 && ranks[i] != i) {
                order[0] = ranks[i];
                ranks[i] = 255;
                first = list[i];
                int n = 1;
                for (int j = i + 1; j < count; j++) {
                    if (ranks[order[n - 1]] == 255)
                        break;
                    order[n] = ranks[order[n - 1]];
                    ranks[order[n - 1]] = 255;
                    n++;
                }
                for (n--; n > 0; n--)
                    list[order[n]] = list[order[n - 1]];
                list[order[0]] = first;
            }
        }
    }
}

void CDABTunerPresCtrl::sortServiceList()
{
    CHBTrace trace(&traceSortServiceList);
    CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
    int count = list.count() > 254 ? 255 : list.count();
    if (count > 1) {
        unsigned char ranks[255];
        CDABServiceSortKey keys[255];
        unsigned char order[255];
        int i;
        for (i = 0; i < count; i++) {
            keys[i].m_ensembleId = list[i].getId();
            ddEncodeText(list[i].getLabel(), keys[i].m_label, 16);
        }
        rankTexts(&keys[0].m_ensembleId, 17, ranks, count);
        CDABService first;
        for (i = 0; i < count - 1; i++) {
            if (ranks[i] != 255 && ranks[i] != i) {
                trace.info(msgSwapping, i);
                order[0] = ranks[i];
                ranks[i] = 255;
                first = list[i];
                int n = 1;
                for (int j = i + 1; j < count; j++) {
                    if (ranks[order[n - 1]] == 255)
                        break;
                    order[n] = ranks[order[n - 1]];
                    ranks[order[n - 1]] = 255;
                    n++;
                }
                for (n--; n > 0; n--)
                    list[order[n]] = list[order[n - 1]];
                list[order[0]] = first;
            }
        }
    }
}

void CDABTunerPresCtrl::sortComponentList()
{
    CHBTrace trace(&traceSortComponentList);
    CDABList<CDABComponent> &list = CSPHDABTunerStub::getComponentList();
    int count = list.count() > 254 ? 255 : list.count();
    if (count > 1) {
        unsigned char ranks[255];
        CDABComponentSortKey keys[255];
        unsigned char order[255];
        int i;
        for (i = 0; i < count; i++) {
            keys[i].m_ensembleId = list[i].getId();
            keys[i].m_sid = list[i].getSid();
            ddEncodeText(list[i].getLabel(), keys[i].m_label, 16);
        }
        rankTexts(&keys[0].m_ensembleId, 18, ranks, count);
        CDABComponent first;
        for (i = 0; i < count - 1; i++) {
            if (ranks[i] != 255 && ranks[i] != i) {
                order[0] = ranks[i];
                ranks[i] = 255;
                first = list[i];
                int n = 1;
                for (int j = i + 1; j < count; j++) {
                    if (ranks[order[n - 1]] == 255)
                        break;
                    order[n] = ranks[order[n - 1]];
                    ranks[order[n - 1]] = 255;
                    n++;
                }
                for (n--; n > 0; n--)
                    list[order[n]] = list[order[n - 1]];
                list[order[0]] = first;
            }
        }
    }
}

void CDABTunerPresCtrl::sortDataServiceList()
{
    CDABList<CDABDataService> &list = CSPHDABTunerStub::getDataServiceList();
    int count = list.count() > 254 ? 255 : list.count();
    if (count > 1) {
        unsigned char ranks[255];
        unsigned short texts[255][16];
        unsigned char order[255];
        int i;
        for (i = 0; i < count; i++)
            ddEncodeText(list[i].getComponentLabel(), texts[i], 16);
        rankTexts(texts[0], 16, ranks, count);
        CDABDataService first;
        for (i = 0; i < count - 1; i++) {
            if (ranks[i] != 255 && ranks[i] != i) {
                order[0] = ranks[i];
                ranks[i] = 255;
                first = list[i];
                int n = 1;
                for (int j = i + 1; j < count; j++) {
                    if (ranks[order[n - 1]] == 255)
                        break;
                    order[n] = ranks[order[n - 1]];
                    ranks[order[n - 1]] = 255;
                    n++;
                }
                for (n--; n > 0; n--)
                    list[order[n]] = list[order[n - 1]];
                list[order[0]] = first;
            }
        }
    }
}
