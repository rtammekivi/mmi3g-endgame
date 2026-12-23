#ifndef CRBDIAGTABLE_H
#define CRBDIAGTABLE_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CHBList.h"

class CRBDiagBlockFactory;

template <> CHBList<short>::CHBList(int capacity);
template <> CHBList<unsigned char>::CHBList(int capacity);

class CDiagIntList {
public:
    CDiagIntList(int capacity);
    ~CDiagIntList();

private:
    int m_0[4];
};

class CRBDiagTable : public CRBDiagBlock {
public:
    CRBDiagTable(CRBDiagBlockFactory *factory, int rowCount, int columnCount, int cellCount, const int *cells, const char *name,
                 const char *processor);

    int map(CRBDiagExecInfo *execInfo, CRBDiagValues **values, int isFirst) __asm__("FUN_093adc30");
    int mapFirst(CRBDiagExecInfo *execInfo, CRBDiagValues **values) __asm__("FUN_093add34");
    int getCell(int *value, int index, int page) const __asm__("FUN_093ad60c");
    int getCell(int *value, int row, int column, unsigned short page) const __asm__("FUN_093ad644");

private:
    CRBDiagBlockFactory *m_factory;
    int m_rowCount;
    int m_columnCount;
    int m_cellCount;
    int *m_cells;
    int m_page;
    int m_position;
    CHBList<short> m_ranges;
    CHBList<unsigned char> m_bytes;
    CDiagIntList m_values;
};

#endif
