/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"
#include "CHBParameter.h"

class CHBString;

class CHBSearchableParameter : public CHBParameter {
public:
    virtual int contains(const CHBString &text);
};

struct CArrayWindow {
    int m_0[2];
    unsigned short m_tag;
    unsigned short m_size;
};

struct CArrayWindowEntry {
    int m_key;
    CArrayWindow *m_window;
};

class CArrayWindowMap {
public:
    int find(const unsigned short &window) __asm__("FUN_0809728c");
    CArrayWindowEntry &at(int index) __asm__("FUN_08096c14");

private:
    int m_0[8];
};

class CHBFunctionPropMotherArrayMap {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void sendWindow(CArrayWindow *window);

    int search(unsigned short windowId, unsigned char column, const CHBString &text) __asm__("FUN_0923e6a0");

private:
    unsigned short tagAt(int index) __asm__("FUN_080a18a0");
    int positionOf(unsigned short tag) __asm__("FUN_080a1cc4");

    char m_4[228];
    unsigned char m_columns;
    char m_233[187];
    CHBParameterRecords m_records;
    char m_452[96];
    CArrayWindowMap m_windows;
};

static inline int isMissing(const void *object)
{
    return object == 0;
}

static inline int isBehind(unsigned char column, unsigned char columns)
{
    return column > columns;
}

int CHBFunctionPropMotherArrayMap::search(unsigned short windowId, unsigned char column, const CHBString &text)
{
    int found = -1;
    int index = m_windows.find(windowId);
    if (index != -1) {
        CArrayWindow *window = m_windows.at(index).m_window;
        if (window) {
            if (column && !isBehind(column, m_columns)) {
                int isInvalid = isMissing(window);
                int start = positionOf(window->m_tag);
                for (int row = start + 1; row < m_records.count(); row++) {
                    CHBParameterArray parameters = m_records[row].parameters();
                    if (static_cast<CHBSearchableParameter *>(parameters[column - 1])->contains(text)) {
                        found = row;
                        break;
                    }
                }
                if (found == -1) {
                    for (int row = 0; row < start; row++) {
                        CHBParameterArray parameters = m_records[row].parameters();
                        if (static_cast<CHBSearchableParameter *>(parameters[column - 1])->contains(text)) {
                            found = row;
                            break;
                        }
                    }
                }
                if (found != -1) {
                    if (isInvalid)
                        window->m_tag = 0;
                    window->m_tag = tagAt(found);
                    sendWindow(window);
                }
            }
        }
    }
    return found;
}
