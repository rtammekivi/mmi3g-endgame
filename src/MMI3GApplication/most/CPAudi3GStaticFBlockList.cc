/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CStaticBlockC1Ev=0x08744cc8 _ZN14CStaticChannelC1Ehi=0x08744898 _ZN9CNameListC1ERKS_=0x087449e8 _ZN9CNameListC1Ev=0x087448f8 _ZN9CNameListD1Ev=0x08744910 */
#include "CHBTrace.h"

extern const CHBTraceInfo tableInfo __asm__("d_09cf6cb4");
extern const char sourceFile[] __asm__("d_095df554");
extern const char msgNoTable[] __asm__("d_095df574");
extern const char msgNoTableF0[] __asm__("d_095df638");
extern const unsigned char sinkChannel __asm__("d_0998084c");
extern const unsigned char sourceChannel __asm__("d_0998084d");
extern const unsigned char diagnosticsBlock __asm__("d_0998d8a4");
extern const char *const diagnosticsName __asm__("d_09a5cce0");
extern const char name11[] __asm__("d_095df5c0");
extern const char name12[] __asm__("d_095df5c8");
extern const char name22[] __asm__("d_095df5d0");
extern const char name24[] __asm__("d_095df5d8");
extern const char name28[] __asm__("d_095df5e0");
extern const char name31[] __asm__("d_095df5e8");
extern const char name34[] __asm__("d_095df5f0");
extern const char name40[] __asm__("d_095df5f8");
extern const char name42[] __asm__("d_095df600");
extern const char name43[] __asm__("d_095df608");
extern const char name44[] __asm__("d_095df610");
extern const char name50[] __asm__("d_095df618");
extern const char name52[] __asm__("d_095df620");
extern const char nameC4[] __asm__("d_095df628");
extern const char nameCA[] __asm__("d_095df630");
extern const char nameF0[] __asm__("d_095df680");
extern const char nameF6[] __asm__("d_095df688");
extern const char nameF8[] __asm__("d_095df690");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CStaticChannel {
public:
    CStaticChannel(unsigned char direction, int channels);

private:
    unsigned char m_0;
    unsigned char m_1;
};

class CStaticChannelMap {
public:
    int insert(const unsigned char &index, CStaticChannel *const &channel) __asm__("FUN_087453f0");

private:
    int m_0[7];
};

class CStaticBlock {
public:
    CStaticBlock();

    CStaticChannelMap m_0;
    CStaticChannelMap m_28;
};

class CNameList {
public:
    CNameList();
    CNameList(const CNameList &other);
    ~CNameList();
    CNameList &operator=(const CNameList &other) __asm__("FUN_08744bc8");
    void append(const char *const &name) __asm__("FUN_08744df0");

private:
    int m_0[4];
};

struct CBlockNamesEntry {
    unsigned char m_block;
    CNameList m_names;
};

class CBlockNamesMap {
public:
    int find(const unsigned char &block) const __asm__("FUN_08745118");
    CBlockNamesEntry &operator[](int index) __asm__("FUN_08744b50");
    void remove(const unsigned char &block) __asm__("FUN_08745830");
    int insert(const unsigned char &block, const CNameList &names) __asm__("FUN_08745ae4");

private:
    int m_0[10];
};

class CBlockTable {
public:
    int insert(const char *const &name, CStaticBlock *const &block) __asm__("FUN_08745750");

private:
    int m_0[7];
};

class CPAudi3GStaticFBlockList {
public:
    void initializeTables() __asm__("FUN_08745b20");

private:
    int m_0;
    CBlockNamesMap m_4;
    CBlockTable m_44;
};

void CPAudi3GStaticFBlockList::initializeTables()
{
    CHBTrace trace(&tableInfo);
    CStaticBlock *block;
    const char *name;
    int done;

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_28.insert(0, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(1, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(59, sourceFile);
        trace.error(msgNoTable);
    }
    name = name11;
    if (!m_44.insert(name, block))
        hbAssertFailed(65, sourceFile);
    CNameList names = m_4.find(0x11) != -1 ? CNameList(m_4[m_4.find(0x11)].m_names) : CNameList();
    m_4.remove(0x11);
    names.append(name);
    if (!m_4.insert(0x11, names))
        hbAssertFailed(70, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(76, sourceFile);
        trace.error(msgNoTable);
    }
    name = name12;
    if (!m_44.insert(name, block))
        hbAssertFailed(82, sourceFile);
    names = m_4.find(0x12) != -1 ? CNameList(m_4[m_4.find(0x12)].m_names) : CNameList();
    m_4.remove(0x12);
    names.append(name);
    if (!m_4.insert(0x12, names))
        hbAssertFailed(87, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_28.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_28.insert(1, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(2, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(3, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(4, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_28.insert(5, new CStaticChannel(sinkChannel, 14));
    if (done)
        done = block->m_28.insert(6, new CStaticChannel(sourceChannel, 14));
    if (done)
        done = block->m_28.insert(7, new CStaticChannel(sinkChannel, 6));
    if (done)
        done = block->m_28.insert(8, new CStaticChannel(sourceChannel, 8));
    if (!done) {
        hbAssertFailed(104, sourceFile);
        trace.error(msgNoTable);
    }
    name = name22;
    if (!m_44.insert(name, block))
        hbAssertFailed(110, sourceFile);
    names = m_4.find(0x22) != -1 ? CNameList(m_4[m_4.find(0x22)].m_names) : CNameList();
    m_4.remove(0x22);
    names.append(name);
    if (!m_4.insert(0x22, names))
        hbAssertFailed(115, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sinkChannel, 6));
    if (done)
        done = block->m_0.insert(5, new CStaticChannel(sinkChannel, 14));
    if (done)
        done = block->m_0.insert(6, new CStaticChannel(sourceChannel, 14));
    if (done)
        done = block->m_0.insert(7, new CStaticChannel(sourceChannel, 0));
    if (done)
        done = block->m_0.insert(8, new CStaticChannel(sourceChannel, 0));
    if (done)
        done = block->m_0.insert(9, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(130, sourceFile);
        trace.error(msgNoTable);
    }
    name = name24;
    if (!m_44.insert(name, block))
        hbAssertFailed(136, sourceFile);
    names = m_4.find(0x24) != -1 ? CNameList(m_4[m_4.find(0x24)].m_names) : CNameList();
    m_4.remove(0x24);
    names.append(name);
    if (!m_4.insert(0x24, names))
        hbAssertFailed(141, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_28.insert(0, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(1, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(2, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(3, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(4, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(5, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(151, sourceFile);
        trace.error(msgNoTable);
    }
    name = name28;
    if (!m_44.insert(name, block))
        hbAssertFailed(157, sourceFile);
    names = m_4.find(0x28) != -1 ? CNameList(m_4[m_4.find(0x28)].m_names) : CNameList();
    m_4.remove(0x28);
    names.append(name);
    if (!m_4.insert(0x28, names))
        hbAssertFailed(162, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (!done) {
        hbAssertFailed(170, sourceFile);
        trace.error(msgNoTable);
    }
    name = name31;
    if (!m_44.insert(name, block))
        hbAssertFailed(176, sourceFile);
    names = m_4.find(0x31) != -1 ? CNameList(m_4[m_4.find(0x31)].m_names) : CNameList();
    m_4.remove(0x31);
    names.append(name);
    if (!m_4.insert(0x31, names))
        hbAssertFailed(181, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sinkChannel, 6));
    if (done)
        done = block->m_0.insert(5, new CStaticChannel(sinkChannel, 14));
    if (done)
        done = block->m_0.insert(6, new CStaticChannel(sourceChannel, 14));
    if (!done) {
        hbAssertFailed(193, sourceFile);
        trace.error(msgNoTable);
    }
    name = name34;
    if (!m_44.insert(name, block))
        hbAssertFailed(199, sourceFile);
    names = m_4.find(0x34) != -1 ? CNameList(m_4[m_4.find(0x34)].m_names) : CNameList();
    m_4.remove(0x34);
    names.append(name);
    if (!m_4.insert(0x34, names))
        hbAssertFailed(204, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(5, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(6, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(216, sourceFile);
        trace.error(msgNoTable);
    }
    name = name40;
    if (!m_44.insert(name, block))
        hbAssertFailed(222, sourceFile);
    names = m_4.find(0x40) != -1 ? CNameList(m_4[m_4.find(0x40)].m_names) : CNameList();
    m_4.remove(0x40);
    names.append(name);
    if (!m_4.insert(0x40, names))
        hbAssertFailed(227, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (!done) {
        hbAssertFailed(233, sourceFile);
        trace.error(msgNoTable);
    }
    name = name42;
    if (!m_44.insert(name, block))
        hbAssertFailed(239, sourceFile);
    names = m_4.find(0x42) != -1 ? CNameList(m_4[m_4.find(0x42)].m_names) : CNameList();
    m_4.remove(0x42);
    names.append(name);
    if (!m_4.insert(0x42, names))
        hbAssertFailed(244, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sourceChannel, 14));
    if (!done) {
        hbAssertFailed(254, sourceFile);
        trace.error(msgNoTable);
    }
    name = name43;
    if (!m_44.insert(name, block))
        hbAssertFailed(260, sourceFile);
    names = m_4.find(0x43) != -1 ? CNameList(m_4[m_4.find(0x43)].m_names) : CNameList();
    m_4.remove(0x43);
    names.append(name);
    if (!m_4.insert(0x43, names))
        hbAssertFailed(265, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sourceChannel, 14));
    if (!done) {
        hbAssertFailed(275, sourceFile);
        trace.error(msgNoTable);
    }
    name = name44;
    if (!m_44.insert(name, block))
        hbAssertFailed(281, sourceFile);
    names = m_4.find(0x44) != -1 ? CNameList(m_4[m_4.find(0x44)].m_names) : CNameList();
    m_4.remove(0x44);
    names.append(name);
    if (!m_4.insert(0x44, names))
        hbAssertFailed(286, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(0, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(1, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(2, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(295, sourceFile);
        trace.error(msgNoTable);
    }
    name = name50;
    if (!m_44.insert(name, block))
        hbAssertFailed(301, sourceFile);
    names = m_4.find(0x50) != -1 ? CNameList(m_4[m_4.find(0x50)].m_names) : CNameList();
    m_4.remove(0x50);
    names.append(name);
    if (!m_4.insert(0x50, names))
        hbAssertFailed(306, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(312, sourceFile);
        trace.error(msgNoTable);
    }
    name = name52;
    if (!m_44.insert(name, block))
        hbAssertFailed(318, sourceFile);
    names = m_4.find(0x52) != -1 ? CNameList(m_4[m_4.find(0x52)].m_names) : CNameList();
    m_4.remove(0x52);
    names.append(name);
    if (!m_4.insert(0x52, names))
        hbAssertFailed(323, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 6));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sourceChannel, 6));
    if (done)
        done = block->m_0.insert(5, new CStaticChannel(sourceChannel, 14));
    if (done)
        done = block->m_0.insert(6, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_28.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_28.insert(1, new CStaticChannel(sourceChannel, 6));
    if (done)
        done = block->m_28.insert(2, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_28.insert(3, new CStaticChannel(sourceChannel, 6));
    if (!done) {
        hbAssertFailed(339, sourceFile);
        trace.error(msgNoTable);
    }
    name = diagnosticsName;
    if (!m_44.insert(name, block))
        hbAssertFailed(347, sourceFile);
    names = m_4.find(diagnosticsBlock) != -1 ? CNameList(m_4[m_4.find(diagnosticsBlock)].m_names) : CNameList();
    m_4.remove(diagnosticsBlock);
    names.append(name);
    if (!m_4.insert(diagnosticsBlock, names))
        hbAssertFailed(352, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (!done) {
        hbAssertFailed(358, sourceFile);
        trace.error(msgNoTable);
    }
    name = nameC4;
    if (!m_44.insert(name, block))
        hbAssertFailed(364, sourceFile);
    names = m_4.find(0xc4) != -1 ? CNameList(m_4[m_4.find(0xc4)].m_names) : CNameList();
    m_4.remove(0xc4);
    names.append(name);
    if (!m_4.insert(0xc4, names))
        hbAssertFailed(369, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 4));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 8));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 12));
    if (done)
        done = block->m_0.insert(4, new CStaticChannel(sourceChannel, 14));
    if (!done) {
        hbAssertFailed(379, sourceFile);
        trace.error(msgNoTable);
    }
    name = nameCA;
    if (!m_44.insert(name, block))
        hbAssertFailed(385, sourceFile);
    names = m_4.find(0xca) != -1 ? CNameList(m_4[m_4.find(0xca)].m_names) : CNameList();
    m_4.remove(0xca);
    names.append(name);
    if (!m_4.insert(0xca, names))
        hbAssertFailed(390, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(396, sourceFile);
        trace.error(msgNoTableF0);
    }
    name = nameF0;
    if (!m_44.insert(name, block))
        hbAssertFailed(402, sourceFile);
    names = m_4.find(0xf0) != -1 ? CNameList(m_4[m_4.find(0xf0)].m_names) : CNameList();
    m_4.remove(0xf0);
    names.append(name);
    if (!m_4.insert(0xf0, names))
        hbAssertFailed(407, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(0, 4));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(0, 20));
    if (!done) {
        hbAssertFailed(414, sourceFile);
        trace.error(msgNoTable);
    }
    name = nameF6;
    if (!m_44.insert(name, block))
        hbAssertFailed(420, sourceFile);
    names = m_4.find(0xf6) != -1 ? CNameList(m_4[m_4.find(0xf6)].m_names) : CNameList();
    m_4.remove(0xf6);
    names.append(name);
    if (!m_4.insert(0xf6, names))
        hbAssertFailed(425, sourceFile);

    block = new CStaticBlock;
    done = 1;
    if (done)
        done = block->m_0.insert(0, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_0.insert(1, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_0.insert(2, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_0.insert(3, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(0, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(1, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(2, new CStaticChannel(sourceChannel, 2));
    if (done)
        done = block->m_28.insert(3, new CStaticChannel(sourceChannel, 2));
    if (!done) {
        hbAssertFailed(446, sourceFile);
        trace.error(msgNoTable);
    }
    name = nameF8;
    if (!m_44.insert(name, block))
        hbAssertFailed(453, sourceFile);
    names = m_4.find(0xf8) != -1 ? CNameList(m_4[m_4.find(0xf8)].m_names) : CNameList();
    m_4.remove(0xf8);
    names.append(name);
    if (!m_4.insert(0xf8, names))
        hbAssertFailed(458, sourceFile);
}
