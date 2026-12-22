/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CNdlPageHandleC1Ev=0x082341d0 _ZN14CNdlPageHandleD1Ev=0x08cc48ec */
#include "CNavTrace.h"

class CNdlBlock;

class CNdlPageHandle {
public:
    CNdlPageHandle();
    CNdlPageHandle(const CNdlPageHandle &other);
    ~CNdlPageHandle();

    int isValid() const { return m_block != 0; }
    int assign(const CNdlPageHandle &other) __asm__("FUN_08cc4914");
    CNdlBlock *getBlock() __asm__("FUN_08234262");
    int getSize() __asm__("FUN_082341e2");

private:
    CNdlBlock *m_block;
};

class CNdlHandleList {
public:
    int getCount() __asm__("FUN_08236e3c");
    int *getItem(int index) __asm__("FUN_08236e4c");

private:
    int m_values[4];
};

class CNdlContext {
public:
    int isValid() __asm__("FUN_0823422c");

    int m_values[3];
    CNdlHandleList m_handles;
    int m_values2[3];
    int m_page;
    int m_pageIndex;
};

class CNdlTable;

int getNdlDatabase() __asm__("FUN_08210c08");
CNdlTable *getNdlTable(int database) __asm__("FUN_0823423e");
int findPage(int page, int part) __asm__("FUN_08ea3820");
int getNdlSize(int size) __asm__("FUN_08234272");
int findPageStart(CNdlTable *table, int page) __asm__("FUN_08cf22fc");
CNdlPageHandle loadPages(CNdlTable *table, int start, int count, int flags) __asm__("FUN_08cf28b8");
CNdlPageHandle loadNdlBlock(CNdlTable *table, int id, int count) __asm__("FUN_08cf20ac");
CNdlPageHandle loadBlockPages(CNdlBlock *block, int count) __asm__("FUN_08cf5ebc");
int getPageData(int size, int kind, unsigned short page) __asm__("FUN_08cf4a54");
int registerNdlHandle(CNdlContext *context, CNdlPageHandle &handle) __asm__("FUN_0823494c");

extern bool hasPageDatabase __asm__("d_09bde13c");
extern int pageDatabase __asm__("d_09bde1e8");
extern const char s_pageError[] __asm__("s_09425b18");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

class CNdlManager {
public:
    int loadPage(int page, int part) __asm__("FUN_08235194");
    CNdlContext *getContext() __asm__("FUN_082343d4");
};

int CNdlManager::loadPage(int page, int part)
{
    int found = findPage(page, part);
    if (found)
        return found;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    if (areBoth(context->m_page == page, part == 2))
        return getNdlSize(*context->m_handles.getItem(context->m_pageIndex));
    if (!hasPageDatabase) {
        pageDatabase = getNdlDatabase();
        hasPageDatabase = true;
    }
    CNdlTable *table = getNdlTable(pageDatabase);
    if (!table)
        return 0;
    CNdlPageHandle handle;
    if (part <= 1)
        return 0;
    int size;
    if (part > 2) {
        handle.assign(loadPages(table, findPageStart(table, page), part - 1, 1));
        if (!handle.isValid())
            return 0;
        registerNdlHandle(context, handle);
        size = getPageData(handle.getSize(), 2, page);
    } else {
        CNdlPageHandle block = loadNdlBlock(table, page, 1);
        if (!block.isValid())
            return 0;
        context->m_page = page;
        context->m_pageIndex = context->m_handles.getCount();
        handle.assign(loadBlockPages(block.getBlock(), 1));
        size = registerNdlHandle(context, handle);
    }
    if (!size)
        navTrace(ndlErrorTrace, s_pageError, page, part);
    return size;
}
