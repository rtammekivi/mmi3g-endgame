/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 */
#include "CMediaQuery.h"

class CRecorderSelectionList {
public:
    void resize(int n, const long long &fill) __asm__("FUN_084075ac");

private:
    int m_0[5];
};

class CRecorderControl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void updateFolderEmpty(const int &empty);
};

class CPMMERecDBLCtrl {
public:
    void updateAfterFileSelection(const unsigned long long *entryID, int contentType) __asm__("FUN_087a3984");
    void getCounts() __asm__("FUN_087a3a90");

private:
    int m_0[10];
    CMediaDMSFacade *m_dmsFacade;
    int m_44[2];
    CRecorderControl *m_control;
    int m_56[(0xbc - 56) / 4];
    struct {
        int m_0[13];
        int viewMode;
    } m_view;
    int m_f4[(0x17c - 0xf4) / 4];
    struct {
        int m_0[3];
        CMediaResultSet *query;
        CMediaResultSet *countQuery;
        long long artistID;
        long long albumID;
        long long genreID;
        long long composerID;
        long long m_52;
    } m_info;
    int m_1b8;
    struct {
        int m_0;
        CRecorderSelectionList entries;
        int m_24;
        int m_28;
    } m_selection;
};

extern const CHBTraceInfo traceFileSelection __asm__("d_09cf9524");
extern const char sqlSelectTrackInfo[] __asm__("s_09602ef8");
extern const CHBTraceInfo traceGetCounts __asm__("d_09cf9500");
extern const char sViewMode[] __asm__("s_09602f10");
extern const char fmtNoPlaylists[] __asm__("s_09602f20");
extern const char fmtTracks[] __asm__("s_09602f2c");
extern const char fmtArtist[] __asm__("s_09602f34");
extern const char fmtArtistAlbum[] __asm__("s_09602f50");
extern const char fmtAlbum[] __asm__("s_09602f7c");
extern const char fmtGenre[] __asm__("s_09602f98");
extern const char fmtGenreArtist[] __asm__("s_09602fb4");
extern const char fmtGenreArtistAlbum[] __asm__("s_09602fe0");
extern const char fmtComposer[] __asm__("s_0960301c");
extern const char fmtComposerAlbum[] __asm__("s_09603038");
extern const char sqlCountUpdate[] __asm__("s_09603068");

void CPMMERecDBLCtrl::getCounts()
{
    CHBTrace trace(&traceGetCounts);
    CHBString filter;
    trace.info(sViewMode, m_view.viewMode);
    switch (m_view.viewMode) {
    case 1:
        filter.format(fmtNoPlaylists);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        filter.format(fmtTracks);
        break;
    case 11:
        filter.format(fmtArtist, m_info.artistID);
        break;
    case 12:
        filter.format(fmtArtistAlbum, m_info.artistID, m_info.albumID);
        break;
    case 13:
        filter.format(fmtAlbum, m_info.albumID);
        break;
    case 14:
        filter.format(fmtGenre, m_info.genreID);
        break;
    case 15:
        filter.format(fmtGenreArtist, m_info.genreID, m_info.artistID);
        break;
    case 16:
        filter.format(fmtGenreArtistAlbum, m_info.genreID, m_info.artistID, m_info.albumID);
        break;
    case 17:
        filter.format(fmtComposer, m_info.composerID);
        break;
    case 18:
        filter.format(fmtComposerAlbum, m_info.composerID, m_info.albumID);
        break;
    }
    CHBVariantListBuilder builder(1, 1);
    builder.append(CHBVariant64(filter, 0));
    CHBVariant64 arguments(builder.list());
    m_info.countQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)((int *)this + 5), CHBString(sqlCountUpdate), 0,
                                                 -1, 0, 0, &arguments, -1);
}

void CPMMERecDBLCtrl::updateAfterFileSelection(const unsigned long long *entryID, int contentType)
{
    CHBTrace trace(&traceFileSelection);
    m_selection.m_24 = 0;
    m_selection.m_28 = 1;
    m_selection.entries.resize(0, 0);
    m_info.artistID = 0;
    m_info.albumID = 0;
    m_info.genreID = 0;
    m_info.composerID = 0;
    m_info.m_52 = 0;
    if (contentType == 1) {
        CHBVariant64 arguments(*entryID);
        m_info.query = m_dmsFacade->selectQuery((CMediaDMSListener *)((int *)this + 5), CHBString(sqlSelectTrackInfo), 0,
                                                -1, 0, 0, &arguments, -1);
    } else {
        while (false) {
        }
        m_control->updateFolderEmpty(0);
    }
}
