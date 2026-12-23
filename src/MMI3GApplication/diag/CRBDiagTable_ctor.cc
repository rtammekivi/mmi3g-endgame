/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN7CHBListIhEC1Ei=0x081b5dbc _ZN7CHBListIhEixEi=0x0835cd80 _ZN7CHBListIsEC1Ei=0x0806b5d4 __sdivsi3_i4=0x08048e3c _ZN12CRBDiagTableC1EP19CRBDiagBlockFactoryiiiPKiPKcS5_=0x093ae13c _ZTV12CRBDiagTable=0x09a254e4 _ZN12CDiagIntListC1Ei=0x08069378 */
#include "CRBDiagTable.h"

extern const char textTable[] __asm__("s_09a256d0");

CRBDiagTable::CRBDiagTable(CRBDiagBlockFactory *factory, int rowCount, int columnCount, int cellCount, const int *cells, const char *name,
                           const char *processor)
    : CRBDiagBlock(name ? name : textTable, 22, processor)
    , m_factory(factory)
    , m_rowCount(rowCount)
    , m_columnCount(columnCount)
    , m_cellCount(cellCount)
    , m_cells(0)
    , m_page(0)
    , m_position(0)
    , m_ranges(1)
    , m_bytes(1)
    , m_values(1)
{
    if (cells) {
        int size = m_rowCount * m_columnCount;
        int rest = m_cellCount % size;
        int missing = rest ? size - rest : 0;
        m_cells = new int[m_cellCount + missing];
        int largest = 0;
        int i;
        for (i = 0; i < m_cellCount; i++) {
            m_cells[i] = cells[i];
            if (m_cells[i] > largest)
                largest = m_cells[i];
        }
        for (i = m_cellCount; i < m_cellCount + missing; i++)
            m_cells[i] = 0;
        m_cellCount += missing;
    }
}
