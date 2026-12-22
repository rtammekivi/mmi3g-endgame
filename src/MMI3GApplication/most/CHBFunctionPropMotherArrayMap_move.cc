/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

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

struct CPendingChange {
    int isInserting() const { return m_inserting; }
    int isDeleting() const { return m_deleting; }

    int m_0[3];
    int m_inserting;
    int m_deleting;
};

class CMoveArrayWindowFunction {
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
    virtual void sendResult(long long handle);
};

class CHBFunctionBlock {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual CMoveArrayWindowFunction *moveArrayWindow();
};

enum {
    MOVE_TOP = 0,
    MOVE_BOTTOM = 1,
    MOVE_UP = 2,
    MOVE_DOWN = 3,
    MOVE_ABSOLUTE = 4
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
    virtual int recordCount();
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

    void moveWindow(long long handle, unsigned short windowId, unsigned char mode, unsigned short tag,
                    unsigned short steps, int withResult) __asm__("FUN_0923e820");

private:
    int indexOf(unsigned short tag) __asm__("FUN_080a19b0");

    char m_4[84];
    CHBFunctionBlock *m_block;
    char m_92[328];
    CHBParameterRecords m_records;
    char m_452[96];
    CArrayWindowMap m_windows;
    CPendingChange m_pending;
};

extern const CHBTraceInfo traceMoveWindow __asm__("d_09d835e4");
extern const char sCHBFunctionPropMotherArrayMapCpp[] __asm__("s_099ef264");
extern const char sArrayWindowFuncId0xXWasMovedStartingTag0x[] __asm__("s_099ef4e4");

void CHBFunctionPropMotherArrayMap::moveWindow(long long handle, unsigned short windowId, unsigned char mode,
                                               unsigned short tag, unsigned short steps, int withResult)
{
    CHBTrace trace(&traceMoveWindow);
    int count = recordCount();
    if (!m_pending.isDeleting() && m_pending.isInserting())
        count++;
    else if (m_pending.isDeleting() && !m_pending.isInserting())
        count--;
    int index = m_windows.find(windowId);
    if (index != -1) {
        CArrayWindow *window = m_windows.at(index).m_window;
        if (window) {
            int row;
            switch (mode) {
            case MOVE_TOP:
                window->m_tag = m_records[0].m_tag;
                break;
            case MOVE_BOTTOM:
                if (count > window->m_size)
                    window->m_tag = m_records[count - window->m_size].m_tag;
                else
                    window->m_tag = m_records[0].m_tag;
                break;
            case MOVE_UP:
                row = indexOf(window->m_tag);
                if (row != -1) {
                    if (row > steps)
                        window->m_tag = m_records[row - steps].m_tag;
                    else
                        window->m_tag = m_records[0].m_tag;
                } else {
                    window->m_tag = m_records[0].m_tag;
                }
                break;
            case MOVE_DOWN:
                row = indexOf(window->m_tag);
                if (row != -1) {
                    int next = row + steps;
                    if (next + window->m_size < count)
                        window->m_tag = m_records[next].m_tag;
                    else if (count > window->m_size)
                        window->m_tag = m_records[count - window->m_size].m_tag;
                    else
                        window->m_tag = m_records[0].m_tag;
                } else {
                    window->m_tag = m_records[0].m_tag;
                }
                break;
            case MOVE_ABSOLUTE:
                row = indexOf(tag);
                if (row != -1) {
                    if (row + window->m_size < count)
                        window->m_tag = tag;
                    else if (count > window->m_size)
                        window->m_tag = m_records[count - window->m_size].m_tag;
                    else
                        window->m_tag = m_records[0].m_tag;
                }
                break;
            }
            if (!m_block) {
                hbAssertFailed(1625, sCHBFunctionPropMotherArrayMapCpp);
            } else {
                CMoveArrayWindowFunction *function = m_block->moveArrayWindow();
                if (function) {
                    if (withResult)
                        function->sendResult(handle);
                }
            }
            trace.info(sArrayWindowFuncId0xXWasMovedStartingTag0x, windowId, window->m_tag);
            sendWindow(window);
        }
    }
}
