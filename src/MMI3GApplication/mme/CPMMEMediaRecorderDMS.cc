/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI15SRecorderFolderEvPT_PKS1_i=0x087a6d3c _ZN7CHBListI15SRecorderFolderE7reserveEi=0x087a6db8 */
#include "CHBList.h"
#include "CMediaQuery.h"

struct SRecorderFolder {
    unsigned long long id;
    int kind;
    int trackCount;
};

class CRecorderFolderList {
public:
    const SRecorderFolder &operator[](int i) const __asm__("FUN_087a6390");
    int size() const { return m_count; }

private:
    int m_count;
};

class CRecorderPresCtrl {
public:
    const int &isCopying() const { return m_copying; }
    void updateFolderEmpty(const int &empty) __asm__("FUN_0877510c");

private:
    int m_0[52];
    int m_copying;
};

class CPMMEMediaRecorderDMS {
public:
    void getFolderBits(const unsigned &bits, const int &kind, unsigned &value) __asm__("FUN_087a6494");
    void requestFolderCount(const unsigned long long &folderID) __asm__("FUN_087a6b44");
    void requestSelectionState(const CFolderPath &path) __asm__("FUN_087a6870");
    void updateFolderFlag(const long long &folderID, const int &kind, const int &selected) __asm__("FUN_087a7e44");

private:
    void getSelectionFlags(int &flags, const int &kind, const int &selected) __asm__("FUN_087a6520");
    int hasTracks() const
    {
        if (m_trackCount)
            return 1;
        return 0;
    }
    void updateTrackCount(const int &hasTracks, const int &count) __asm__("FUN_087a6a40");

    int m_0;
    CRecorderPresCtrl *m_presCtrl;
    CMediaDMSFacade *m_dmsFacade;
    int m_12[3];
    CMediaResultSet *m_countQuery;
    int m_28[8];
    CMediaResultSet *m_selectionQuery;
    int m_64;
    unsigned long long m_folderID;
    char m_76[0x60 - 0x4c];
    int m_trackCount;
    int m_totalCount;
    int m_folderKind;
    CRecorderFolderList m_folders;
    int m_112[6];
    int m_selectAll;
};

extern const CHBTraceInfo traceFolderCount __asm__("d_09cf9708");
extern const CHBTraceInfo traceSelectionState __asm__("d_09cf9744");
extern const CHBTraceInfo traceFolderFlag __asm__("d_09cf9774");
extern const char sRootFolder[] __asm__("s_096041c8");
extern const char sContentFolder[] __asm__("s_096041ec");
extern const char sRealFolder[] __asm__("s_0960421c");
extern const char sqlSelectionState[] __asm__("s_09604240");
extern const char sUpdateFolderFlag[] __asm__("s_09604628");
extern const char sqlInsertCopyFolder[] __asm__("s_09604654");
extern const char sMarkingFolder[] __asm__("s_09604674");
extern const char sSelectionFlags[] __asm__("s_096046a0");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char sqlFolderCount[] __asm__("s_096042a8");

void CPMMEMediaRecorderDMS::getFolderBits(const unsigned &bits, const int &kind, unsigned &value)
{
    int index = -1;
    if (kind == 0) {
        value = bits & 15;
    } else {
        for (int i = 0; i < m_folders.size(); i++) {
            if (kind == m_folders[i].kind) {
                index = i;
                break;
            }
        }
        value = 0;
        int valid = index != -1 && index < 8;
        if (valid)
            value = (bits >> (index * 4)) & 15;
    }
}

void CPMMEMediaRecorderDMS::requestFolderCount(const unsigned long long &folderID)
{
    CHBTrace trace(&traceFolderCount);
    if (folderID != 0) {
        if (m_dmsFacade) {
            m_folderID = folderID;
            CHBVariant64 arguments(folderID);
            m_countQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlFolderCount), 0, -1, 0, 0,
                                                    &arguments, -1);
        } else {
            trace.error(sNoFacade);
            m_presCtrl->updateFolderEmpty(0);
        }
    } else {
        updateTrackCount(hasTracks(), m_totalCount);
    }
}

void CPMMEMediaRecorderDMS::requestSelectionState(const CFolderPath &path)
{
    CHBTrace trace(&traceSelectionState);
    m_selectAll = 0;
    int count = m_folders.size();
    if (count == 0)
        return;
    if (m_dmsFacade) {
        int depth = path.size();
        if (depth == 0)
            return;
        if (m_presCtrl->isCopying()) {
            m_selectAll = 1;
            if (depth == 1) {
                for (int i = 0; i < count; i++) {
                    if (m_folders[i].trackCount != 1) {
                        m_selectAll = 0;
                        break;
                    }
                }
                trace.info(sRootFolder, m_selectAll);
                return;
            }
            if (depth == 2) {
                for (int i = 0; i < count; i++) {
                    if (path.last().id == m_folders[i].id) {
                        if (m_folders[i].trackCount != 1)
                            m_selectAll = 0;
                        break;
                    }
                }
                trace.info(sContentFolder, path.last().id, m_selectAll);
            }
            if (depth == 2)
                return;
        }
        trace.info(sRealFolder, path.last().id);
        CHBVariant64 arguments(path.last().id);
        m_selectionQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlSelectionState), 0, -1, 0,
                                                    0, &arguments, -1);
    }
}

void CPMMEMediaRecorderDMS::updateFolderFlag(const long long &folderID, const int &, const int &selected)
{
    CHBTrace trace(&traceFolderFlag);
    trace.info(sUpdateFolderFlag);
    if (m_dmsFacade) {
        trace.info(sqlInsertCopyFolder);
        trace.info(sMarkingFolder, folderID, selected);
        if (selected == 1)
            m_trackCount = 1;
        m_totalCount = selected;
        int clearFlag = -1;
        getSelectionFlags(clearFlag, m_folderKind, 0);
        int selectionFlag = 0;
        getSelectionFlags(selectionFlag, m_folderKind, int(selected));
        trace.info(sSelectionFlags, clearFlag, selectionFlag, m_folderKind);
        CHBVariantListBuilder builder(4, 1);
        builder.append(CHBVariant64(clearFlag));
        builder.append(CHBVariant64(selectionFlag));
        builder.append(CHBVariant64(m_folderKind));
        builder.append(CHBVariant64(folderID));
        CHBVariant64 arguments(builder.list());
        m_dmsFacade->execute((CMediaDMSListener *)this, CHBString(sqlInsertCopyFolder), 0, &arguments, 1);
    } else {
        trace.error(sNoFacade);
    }
}

template void CHBList<SRecorderFolder>::reserve(int n);
