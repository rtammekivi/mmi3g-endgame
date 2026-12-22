/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fcheck-new -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN9CFlagListC1EiPK10CStateInfo=0x0809cdf4 _ZN10CValueListC1EiPK10CStateInfo=0x0809cc98 */
#include "CHBString.h"

void *operator new(unsigned size) __asm__("FUN_0807e738");

typedef void (*CInputFilter)();

void acceptAll() __asm__("FUN_08c7ac40");

struct CStateInfo;

extern const CStateInfo flagInfo __asm__("d_09cf6e28");
extern const CStateInfo valueInfo __asm__("d_09a6b9f8");

class CItemSet {
public:
    void reset(int count) __asm__("FUN_0809e120");
    void add(void *item) __asm__("FUN_0809e178");

private:
    int m_0[5];
};

class CItemRange {
public:
    void assign(int first, int last) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

class CItemList {
public:
    void append(void *const &item) __asm__("FUN_0805f580");
    void *&operator[](int index) __asm__("FUN_0807193c");

private:
    int m_0[4];
};

class CInputField {
public:
    CInputField(const CHBString &text, int size, int mode, CInputFilter filter, int flags, int mask);

private:
    int m_0[12];
};

class CStateList {
public:
    CStateList(int state, const CStateInfo *info);

private:
    int m_0[6];
};

class CFlagList {
public:
    CFlagList(int state, const CStateInfo *info);

private:
    int m_0[6];
};

class CValueList {
public:
    CValueList(int state, const CStateInfo *info);

private:
    int m_0[6];
};

class CPlayerList1043 {
public:
    void setRowCount(int rows) __asm__("FUN_08750d94");

private:
    int m_0[59];
    CItemSet m_236;
    int m_256[20];
    CItemSet m_336;
    int m_356[5];
    CItemRange m_376;
    CItemRange m_388;
    int m_400[6];
    unsigned char m_maximum;
    unsigned char m_columns;
    unsigned char m_rows;
    int m_428[3];
    CItemList m_titles;
    CItemList m_flags;
    CItemList m_values;
    CItemList m_details;
};

void CPlayerList1043::setRowCount(int rows)
{
    if ((unsigned)rows <= m_rows || (unsigned)rows > m_maximum)
        return;
    int i;
    for (i = m_rows; i < rows; i++) {
        CInputField *title = new CInputField(CHBString(), 255, 0, acceptAll, 0, 63);
        m_titles.append(title);
        CFlagList *flags = new CFlagList(0x80000001, &flagInfo);
        m_flags.append(flags);
        CValueList *values = new CValueList(0, &valueInfo);
        m_values.append(values);
        CInputField *details = new CInputField(CHBString(), 255, 0, acceptAll, 0, 63);
        m_details.append(details);
    }
    m_336.reset(rows * m_columns);
    for (i = m_rows; i < rows; i++) {
        m_336.add(m_titles[i]);
        m_336.add(m_flags[i]);
        m_336.add(m_values[i]);
        m_336.add(m_details[i]);
    }
    m_rows = rows;
    m_388.assign(rows * m_columns, 0);
    m_376.assign(rows * m_columns, 0);
}
