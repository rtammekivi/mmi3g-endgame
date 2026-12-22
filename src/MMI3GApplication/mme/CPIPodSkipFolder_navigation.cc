/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14SSkipFolderRefC1ERKS_=0x087b5abc _ZN14SSkipFolderRefD1Ev=0x087b5a54 */
#include "CHBString.h"
#include "CHBTrace.h"

struct SSkipFolderRef {
    SSkipFolderRef(const SSkipFolderRef &ref);
    ~SSkipFolderRef();
    SSkipFolderRef &operator=(const SSkipFolderRef &ref) __asm__("FUN_087b5b08");

    int m_index;
    int m_parentIndex;
    int m_childCount;
    int m_offset;
    CHBString m_name;
    int m_entry[7];
    int m_48;
};

class CSkipFolderPath {
public:
    const SSkipFolderRef &operator[](int i) const __asm__("FUN_087b5dac");
    const SSkipFolderRef &last() const __asm__("FUN_087b5f88");
    void removeLast() __asm__("FUN_087b5aa0");
    void append(const SSkipFolderRef &ref) __asm__("FUN_087b66f8");
    int count() const { return m_count; }

private:
    int m_count;
};

class CPIPodSkipFolder {
public:
    void getPathName(CHBString &name) const __asm__("FUN_087b5de4");
    void enterNextChildBackward() __asm__("FUN_087b6c48");
    void enterNextChildForward() __asm__("FUN_087b6de0");

private:
    void enterChild(int index) __asm__("FUN_087b6a34");
    void enterParent() __asm__("FUN_087b5e58");

    char m_0[0xd4];
    CSkipFolderPath m_path;
};

extern const CHBString emptyName __asm__("d_09a6b4c0");
extern const char sSeparator[] __asm__("s_0960d778");
extern const CHBTraceInfo traceNextChildBackward __asm__("d_09cf9d80");
extern const CHBTraceInfo traceNextChildForward __asm__("d_09cf9d8c");
extern const char sNoMoreChildren[] __asm__("s_0960dd80");
extern const char sReturnToParent[] __asm__("s_0960dde8");
extern const char sEndOfHierarchy[] __asm__("s_0960de38");
extern const char sNotExplored[] __asm__("s_0960de90");
extern const char sNegativeOffset[] __asm__("s_0960def4");

void CPIPodSkipFolder::getPathName(CHBString &name) const
{
    name = emptyName;
    for (int i = 0; i < m_path.count(); i++) {
        name.append(sSeparator);
        name.append(m_path[i].m_name);
    }
}

void CPIPodSkipFolder::enterNextChildBackward()
{
    bool toParent = false;
    CHBTrace trace(&traceNextChildBackward);
    SSkipFolderRef folder(m_path.last());
    m_path.removeLast();
    folder.m_index = folder.m_parentIndex - 1;
    while (folder.m_index < 0) {
        toParent = true;
        if (folder.m_childCount < 0) {
            trace.info(sNotExplored, folder.m_name.c_str(), m_path.count(), folder.m_offset);
            break;
        }
        if (m_path.count() <= 1) {
            trace.info(sEndOfHierarchy);
            folder.m_parentIndex = folder.m_childCount;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sNoMoreChildren, folder.m_name.c_str(), m_path.count(), folder.m_offset);
        folder = m_path.last();
        folder.m_index = folder.m_parentIndex - 1;
        m_path.removeLast();
    }
    m_path.append(folder);
    if (toParent) {
        CHBString name;
        getPathName(name);
        if (trace.isEnabled(64))
            trace.debug(sReturnToParent, m_path.count(), folder.m_childCount, name.c_str());
        enterParent();
    } else {
        enterChild(folder.m_index + 1);
    }
}

void CPIPodSkipFolder::enterNextChildForward()
{
    bool toParent = false;
    CHBTrace trace(&traceNextChildForward);
    SSkipFolderRef folder(m_path.last());
    m_path.removeLast();
    if (folder.m_index < 0) {
        trace.error(sNegativeOffset);
        return;
    }
    while (folder.m_index >= folder.m_childCount) {
        toParent = true;
        if (folder.m_childCount < 0) {
            trace.info(sNotExplored, folder.m_name.c_str(), m_path.count(), folder.m_offset);
            break;
        }
        if (m_path.count() <= 1) {
            trace.info(sEndOfHierarchy);
            folder.m_index = 0;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sNoMoreChildren, folder.m_name.c_str(), m_path.count(), folder.m_offset);
        folder = m_path.last();
        m_path.removeLast();
    }
    if (toParent) {
        m_path.append(folder);
        CHBString name;
        getPathName(name);
        if (trace.isEnabled(64))
            trace.debug(sReturnToParent, m_path.count(), folder.m_childCount, name.c_str());
        enterParent();
    } else {
        folder.m_index++;
        m_path.append(folder);
        enterChild(folder.m_index);
    }
}
