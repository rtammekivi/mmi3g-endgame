/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CNdlPageHandleC1Ev=0x082341d0 _ZN14CNdlPageHandleD1Ev=0x08cc48ec atomic_add=0x0804992c */
#include "CNavTrace.h"

class CNdlBlock;

class CNdlPageHandle {
public:
    CNdlPageHandle();
    CNdlPageHandle(const CNdlPageHandle &other);
    ~CNdlPageHandle();

    int isValid() const { return m_block != 0; }
    bool operator==(const CNdlPageHandle &other) const { return m_block == other.m_block; }
    int assign(const CNdlPageHandle &other) __asm__("FUN_08cc4914");
    CNdlBlock *getBlock() __asm__("FUN_08234262");
    CNdlBlock *getIndex() __asm__("FUN_08234282");
    int getSize() const __asm__("FUN_082341e2");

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

    int m_values[2];
    unsigned int m_flags;
    CNdlHandleList m_handles;
    CNdlPageHandle m_block;
    int m_blockId;
    int m_blockSize;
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

int findNamePage(int page, int part) __asm__("FUN_08ea37c4");
int isTableIndexed(CNdlTable *table) __asm__("FUN_0823424e");
CNdlPageHandle loadIndexedPages(CNdlTable *table, int start, int count, int flags) __asm__("FUN_08cf2a5c");
CNdlPageHandle loadIndexedBlock(CNdlBlock *block, int page, int count) __asm__("FUN_08cf1638");
CNdlPageHandle loadNamePages(CNdlTable *table, int start, int count, int flags) __asm__("FUN_08cf271c");
CNdlPageHandle loadNameBlock(CNdlBlock *block, int part, int count) __asm__("FUN_08cf5be4");

extern bool hasNameDatabase __asm__("d_09bde144");
extern int nameDatabase __asm__("d_09bde1ec");
extern const char s_nameError[] __asm__("s_09425b38");

extern bool hasPageDatabase __asm__("d_09bde13c");
extern int pageDatabase __asm__("d_09bde1e8");
extern const char s_pageError[] __asm__("s_09425b18");

extern "C" void atomic_add(volatile unsigned *value, unsigned amount);
int findBlock(int block) __asm__("FUN_08ea3e74");
int findBlockSize(int block) __asm__("FUN_08ea3e34");
void findBlockPage(CNdlTable *table, int block, int *page, int *part) __asm__("FUN_08cf2230");
void findBlockRange(CNdlTable *table, int page, int part, int *first, int *last) __asm__("FUN_08cf2170");
CNdlPageHandle loadIndexedGroup(CNdlBlock *block, int page, int count) __asm__("FUN_08cf1514");
CNdlPageHandle loadWholeBlock(CNdlBlock *block, int count) __asm__("FUN_08cf5e0c");
CNdlPageHandle loadBlockPart(CNdlBlock *block, int index, int count) __asm__("FUN_08cf58d8");
CNdlPageHandle loadBlockHeader(CNdlBlock *block, int count) __asm__("FUN_08cf5d5c");
int getBlockData(int size, int index) __asm__("FUN_08cf46a8");
int isShared(int size, const CNdlPageHandle &handle) __asm__("FUN_080b70f0");

extern bool usesWholeBlocks __asm__("d_09874987");
extern bool hasBlockDatabase __asm__("d_09bde14c");
extern int blockDatabase __asm__("d_09bde1f0");
extern const char s_groupMissing[] __asm__("s_09425b58");
extern const char s_blockPageError[] __asm__("s_09425bbc");
extern const char s_blockError[] __asm__("s_09425bf0");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

class CNdlManager {
public:
    int loadPage(int page, int part) __asm__("FUN_08235194");
    int loadName(int page, int part) __asm__("FUN_0823538c");
    int loadBlock(int block) __asm__("FUN_082355e8");
    CNdlContext *getContext() __asm__("FUN_082343d4");

private:
    int m_values[274];
    volatile unsigned m_handleCount;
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

int CNdlManager::loadName(int page, int part)
{
    int found = findNamePage(page, part);
    if (found)
        return found;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    if (!hasNameDatabase) {
        nameDatabase = getNdlDatabase();
        hasNameDatabase = true;
    }
    CNdlTable *table = getNdlTable(nameDatabase);
    if (!table)
        return 0;
    CNdlPageHandle handle;
    int size = 0;
    if (part > 2) {
        int start = findPageStart(table, page);
        if (isTableIndexed(table)) {
            CNdlPageHandle block = loadIndexedPages(table, start, part, 1);
            if (block.isValid()) {
                handle.assign(loadIndexedBlock(block.getIndex(), page, 1));
                if (!handle.isValid())
                    return 0;
                registerNdlHandle(context, handle);
                size = getNdlSize(handle.getSize());
            }
        }
        if (!handle.isValid()) {
            handle.assign(loadNamePages(table, start, part - 1, 0));
            if (!handle.isValid())
                return 0;
            registerNdlHandle(context, handle);
            size = getPageData(handle.getSize(), 1, page);
        }
    } else {
        CNdlPageHandle block = loadNdlBlock(table, page, 1);
        if (!block.isValid())
            return 0;
        handle.assign(loadNameBlock(block.getBlock(), part - 1, 1));
        size = registerNdlHandle(context, handle);
    }
    if (!size)
        navTrace(ndlErrorTrace, s_nameError, page, part);
    return size;
}

int CNdlManager::loadBlock(int block)
{
    if (findBlock(block) <= 0)
        return 0;
    int found = findBlockSize(block);
    if (found)
        return found;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    if (context->m_blockId == block)
        return context->m_blockSize;
    if (!hasBlockDatabase) {
        blockDatabase = getNdlDatabase();
        hasBlockDatabase = true;
    }
    CNdlTable *table = getNdlTable(blockDatabase);
    if (!table)
        return 0;
    int isGrouped = 0;
    int page;
    int part;
    int last;
    int first;
    findBlockPage(table, block, &page, &part);
    findBlockRange(table, page, part, &first, &last);
    CNdlPageHandle handle;
    if (part > 1) {
        int start = findPageStart(table, page);
        if (isTableIndexed(table)) {
            CNdlPageHandle group = loadIndexedPages(table, start, part, 1);
            if (group.isValid())
                handle.assign(loadIndexedGroup(group.getIndex(), page, 1));
            else
                navTrace(ndlTrace, s_groupMissing, block, start);
        }
        if (!handle.isValid()) {
            isGrouped = 1;
            handle.assign(loadNamePages(table, start, part, 1));
        }
    } else {
        CNdlPageHandle source = loadNdlBlock(table, page, 1);
        if (!source.isValid()) {
            navTrace(ndlErrorTrace, s_blockPageError, block, page);
            return 0;
        }
        if (part == 0) {
            CNdlPageHandle &target = handle;
            target.assign(usesWholeBlocks ? loadWholeBlock(source.getBlock(), 1)
                                          : loadBlockPart(source.getBlock(), block - first, 1));
        } else {
            handle.assign(loadBlockHeader(source.getBlock(), 1));
        }
    }
    if (!handle.isValid()) {
        navTrace(ndlErrorTrace, s_blockError, block);
        return 0;
    }
    int size = getNdlSize(handle.getSize());
    if (part > 0 || usesWholeBlocks) {
        if (part > 1)
            if (isGrouped)
                size = getPageData(handle.getSize(), 0, page);
        handle.getSize();
        size = getBlockData(size, block - first);
    }
    if (context->m_flags & 2) {
        if (!isShared(handle.getSize(), handle)) {
            int count = context->m_handles.getCount();
            for (int i = 0; i < count; i++) {
                if (*(const CNdlPageHandle *)context->m_handles.getItem(i) == handle)
                    goto loaded;
            }
        }
        registerNdlHandle(context, handle);
    } else {
        if (!context->m_block.isValid())
            atomic_add(&m_handleCount, 1);
        context->m_block.assign(handle);
    }
loaded:
    context->m_blockId = block;
    context->m_blockSize = size;
    return size;
}



