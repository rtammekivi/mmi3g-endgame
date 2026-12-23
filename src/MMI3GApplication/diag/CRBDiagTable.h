#ifndef CRBDIAGTABLE_H
#define CRBDIAGTABLE_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CHBList.h"

class CRBDiagBlockFactory;

template <> CHBList<short>::CHBList(int capacity);
template <> short &CHBList<short>::operator[](int i);
template <> void CHBList<short>::append(const short &value);
template <> CHBList<char>::CHBList(int capacity);
template <> char &CHBList<char>::operator[](int i);
template <> void CHBList<char>::append(const char &value);

template <> CHBList<int>::CHBList(int capacity);
template <> int &CHBList<int>::operator[](int i);
template <> void CHBList<int>::append(const int &value);

class CRBDiagTable : public CRBDiagBlock {
public:
    enum {
        FunctionMap,
        FunctionIsAvailable,
        FunctionGet,
        FunctionSetRow,
        FunctionSetColumn,
        FunctionSetPosition,
        FunctionDenial,
        FunctionGetFirst,
        FunctionGetNext,
        FunctionIf,
        FunctionElseIf1,
        FunctionElseIf2,
        FunctionElseIf3,
        FunctionElseIf4,
        FunctionElseIf5,
        FunctionGetBits,
        FunctionCheckParameters,
        FunctionCheckText,
        FunctionMapUnsigned,
        FunctionMapReverse,
        FunctionMapUnsignedReverse,
        FunctionElse,
        NoFunction = 0xffff
    };

    CRBDiagTable(CRBDiagBlockFactory *factory, int rowCount, int columnCount, int cellCount, const int *cells, const char *name,
                 const char *processor);

    int mapNext(CRBDiagExecInfo *execInfo, CDiagParameters **result, int isFirst) __asm__("FUN_093adc30");
    virtual void onConnect(int function, int index, CDiagParameters *values);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int get(CDiagParameters **result) __asm__("FUN_093ad684");
    int checkText(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093ad714");
    int checkParameters(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
        __asm__("FUN_093ad954");
    int isAvailable(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
        __asm__("FUN_093ada44");
    int getBits(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093adb3c");
    int map(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result, int isUnsigned, int isReverse)
        __asm__("FUN_093add54");
    int select(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093adf4c");
    int setPosition(CDiagParameters *values, int index, CDiagParameters **result) __asm__("FUN_093ae258");
    int setColumn(CDiagParameters *values, int index, CDiagParameters **result) __asm__("FUN_093ae334");
    int setRow(CDiagParameters *values, int index, CDiagParameters **result) __asm__("FUN_093ae438");
    int mapFirst(CRBDiagExecInfo *execInfo, CDiagParameters **result) __asm__("FUN_093add34");
    int getCell(unsigned *value, int index, unsigned short page) const __asm__("FUN_093ad60c");
    int getCell(unsigned *value, int row, int column, unsigned short page) const __asm__("FUN_093ad644");

private:
    int isRowOpen(int index)
    {
        if (index + 1 > m_rows.count())
            return 1;
        if (m_rows[index] == -1)
            return 1;
        return 0;
    }
    int isColumnOpen(int index)
    {
        if (index + 1 > m_rows.count())
            return 1;
        if (m_columns[index] == -1)
            return 1;
        return 0;
    }
    int isPositionOpen(int index)
    {
        if (index + 1 > m_positions.count())
            return 1;
        if (m_positions[index] == 0xffff)
            return 1;
        return 0;
    }

    CRBDiagBlockFactory *m_factory;
    int m_rowCount;
    int m_columnCount;
    int m_cellCount;
    int *m_cells;
    int m_page;
    unsigned m_position;
    CHBList<short> m_rows;
    CHBList<char> m_columns;
    CHBList<int> m_positions;
};

#endif
