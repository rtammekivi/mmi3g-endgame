#ifndef CLWTCOLUMNSFILLER_H
#define CLWTCOLUMNSFILLER_H

class CISLitColumns;
class CLimList;
class CRequestItem;

class CLwtColumnsFiller {
public:
    CLwtColumnsFiller(CISLitColumns *columns) __asm__("FUN_08f0ec08");
    int fill(CRequestItem *item) __asm__("FUN_08f0ec78");
    int fillAll(const CLimList &list) __asm__("FUN_08f0fd2c");

private:
    CISLitColumns *const m_columns;
    int m_column;
    int m_lastColumn;
};

#endif
