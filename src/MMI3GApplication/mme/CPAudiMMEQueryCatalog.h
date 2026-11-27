#ifndef CPAUDIMMEQUERYCATALOG_H
#define CPAUDIMMEQUERYCATALOG_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

struct CMMEQueryPart {
    CMMEQueryPart();
    CMMEQueryPart(const char *text, const char *arg, int type, int a, int b);

    const char *m_text;
    const char *m_arg;
    int m_type;
    int m_a;
    int m_b;
};

typedef CHBList<CMMEQueryPart> CMMEQuery;

template <> CHBList<CMMEQueryPart>::CHBList();
template <> CHBList<CMMEQueryPart>::~CHBList();
template <> void CHBList<CMMEQueryPart>::append(const CMMEQueryPart &value);

class CDmsSqlPart {
public:
    CDmsSqlPart(const CMMEQueryPart &part);
    ~CDmsSqlPart();

private:
    int m_0[5];
};

class CDmsSqlStatement {
public:
    void append(const CDmsSqlPart &part) __asm__("FUN_0830b6b8");
};

struct CMMEQueryMapEntry {
    CMMEQueryMapEntry();
    CMMEQueryMapEntry(const CHBString &name, CMMEQuery *const &query);
    ~CMMEQueryMapEntry();
    CMMEQueryMapEntry &operator=(const CMMEQueryMapEntry &entry);

    CHBString m_name;
    CMMEQuery *m_query;
};

class CMMEQueryCompare {
public:
    CMMEQueryCompare() {}
    CMMEQueryCompare(const CMMEQueryCompare &other);
    int compare(const CMMEQueryMapEntry &a, const CMMEQueryMapEntry &b) const __asm__("FUN_085c2960");
};

class CMMEQueryMap {
public:
    CMMEQueryMap(int capacity);
    ~CMMEQueryMap();
    int insert(const CHBString &name, CMMEQuery *const &query) __asm__("FUN_085c2de8");
    int find(const CHBString &name) const __asm__("FUN_085c2a94");
    CMMEQueryMapEntry &operator[](int i) __asm__("FUN_085c2674");

private:
    int insertEntry(const CMMEQueryMapEntry &entry) __asm__("FUN_085c2d74");
    int findEntry(const CMMEQueryMapEntry &entry) const __asm__("FUN_085c2a3c");
    int lowerBound(const CMMEQueryMapEntry &entry) const __asm__("FUN_085c29e8");
    const CMMEQueryMapEntry &at(int i) const __asm__("FUN_085c2674");
    CMMEQueryMapEntry &at(int i) __asm__("FUN_085c26e4");
    void insertAt(int index, int n, const CMMEQueryMapEntry &entry) __asm__("FUN_085c2c0c");

    int m_count;
    int m_0[4];
    int m_multi;
    CMMEQueryCompare m_compare;
};

class CMMEQueryCatalog {
public:
    CMMEQueryCatalog();
    virtual ~CMMEQueryCatalog();
    virtual bool getQuery(const CHBString &name, CDmsSqlStatement &statement) = 0;
};

class CPAudiMMEQueryCatalog : public CMMEQueryCatalog {
public:
    CPAudiMMEQueryCatalog();
    virtual ~CPAudiMMEQueryCatalog();
    virtual bool getQuery(const CHBString &name, CDmsSqlStatement &statement);

private:
    CMMEQueryMap m_queries;
    CMMEQuery m_recGetTracksInFolder_window_replace;
    CMMEQuery m_insertTrackFolderTempDVD;
    CMMEQuery m_insertDelFileSingle_replace;
    CMMEQuery m_insertCopyFoldersRecurs_replace;
    CMMEQuery m_insertCopyFolderSingle_replace;
    CMMEQuery m_insertCopyFilesSingle_replace;
    CMMEQuery m_insertCopyFilesRecurs_replace;
    CMMEQuery m_insertCopyFilesFTypeRecurs_replace;
    CMMEQuery m_insertCopyFilesFTypeCurrFld_replace;
    CMMEQuery m_insertCopyFilesCurrFld_replace;
    CMMEQuery m_getSubFolderSize;
    CMMEQuery m_getSubFolderFTypeSize;
    CMMEQuery m_getRootFolderOnMedia_replace;
    CMMEQuery m_getPlaylistSize;
    CMMEQuery m_getPlayableMediastores;
    CMMEQuery m_getNumFilesForDelete;
    CMMEQuery m_getNowPlaying;
    CMMEQuery m_getFolderSize;
    CMMEQuery m_getFolderID;
    CMMEQuery m_getFolderFTypeSize;
    CMMEQuery m_getFileSize;
    CMMEQuery m_getFileInfo;
    CMMEQuery m_getAvailableMediaInfo;
    CMMEQuery m_fillBrowseTempTbl;
    CMMEQuery m_dropBrowseTracksTempTable;
    CMMEQuery m_deleteFromDelTblsTemp;
    CMMEQuery m_deleteFromCopyTblsTemp;
    CMMEQuery m_createBrowseTracksTempTable;
    CMMEQuery m_copyDelTblTemp;
    CMMEQuery m_clearBrowseTempTbl;
    CMMEQuery m_WaitForSyncDVD;
    CMMEQuery m_UpdateMetaInfo;
    CMMEQuery m_SelectVoicememosView_window;
    CMMEQuery m_SelectVoicememosDelView_window;
    CMMEQuery m_SelectTrackAddIDsInfo;
    CMMEQuery m_SelectSongsView_window;
    CMMEQuery m_SelectSongsDelView_window;
    CMMEQuery m_SelectPlaylistsView_window;
    CMMEQuery m_SelectPlaylistsDelView_window;
    CMMEQuery m_SelectPlaylistTracksView_window;
    CMMEQuery m_SelectPlaylistTracksDelView_window;
    CMMEQuery m_SelectPicturesView_window;
    CMMEQuery m_SelectPicturesDelView_window;
    CMMEQuery m_SelectPictureTimestampsView_window;
    CMMEQuery m_SelectPictureTimestampsDelView_window;
    CMMEQuery m_SelectMoviesView_window;
    CMMEQuery m_SelectMoviesDelView_window;
    CMMEQuery m_SelectGenresView_window;
    CMMEQuery m_SelectGenresDelView_window;
    CMMEQuery m_SelectGenreArtistsView_window;
    CMMEQuery m_SelectGenreArtistsDelView_window;
    CMMEQuery m_SelectGenreArtistAlbumsView_window;
    CMMEQuery m_SelectGenreArtistAlbumsDelView_window;
    CMMEQuery m_SelectGenreArtistAlbumTracksView_window;
    CMMEQuery m_SelectGenreArtistAlbumTracksDelView_window;
    CMMEQuery m_SelectFirstVoicememosFid_replace;
    CMMEQuery m_SelectFirstSongsFid_replace;
    CMMEQuery m_SelectFirstPlaylistFid_replace;
    CMMEQuery m_SelectFirstPicturesFid_replace;
    CMMEQuery m_SelectFirstMoviesFid_replace;
    CMMEQuery m_SelectFirstGenreFid_replace;
    CMMEQuery m_SelectFirstComposerFid_replace;
    CMMEQuery m_SelectFirstArtistFid_replace;
    CMMEQuery m_SelectFirstAlbumFid_replace;
    CMMEQuery m_SelectComposersView_window;
    CMMEQuery m_SelectComposersDelView_window;
    CMMEQuery m_SelectComposerAlbumsView_window;
    CMMEQuery m_SelectComposerAlbumsDelView_window;
    CMMEQuery m_SelectComposerAlbumTracksView_window;
    CMMEQuery m_SelectComposerAlbumTracksDelView_window;
    CMMEQuery m_SelectArtistsView_window;
    CMMEQuery m_SelectArtistsDelView_window;
    CMMEQuery m_SelectArtistAlbumsView_window;
    CMMEQuery m_SelectArtistAlbumsDelView_window;
    CMMEQuery m_SelectArtistAlbumTracksView_window;
    CMMEQuery m_SelectArtistAlbumTracksDelView_window;
    CMMEQuery m_SelectAlbumsView_window;
    CMMEQuery m_SelectAlbumsDelView_window;
    CMMEQuery m_SelectAlbumTracksView_window;
    CMMEQuery m_SelectAlbumTracksDelView_window;
    CMMEQuery m_PrevNextPlaylistsView_window_replace;
    CMMEQuery m_PrevNextGenresView_window_replace;
    CMMEQuery m_PrevNextComposerView_window_replace;
    CMMEQuery m_PrevNextArtistsView_window_replace;
    CMMEQuery m_PrevNextAlbumsView_window_replace;
    CMMEQuery m_MaxCurrItemsCount;
    CMMEQuery m_LMGetMsidStateFromFid;
    CMMEQuery m_LMGetIpodDevID;
    CMMEQuery m_GetTracksInFolderDVD_window;
    CMMEQuery m_GetTracksFromSameFolder_window;
    CMMEQuery m_GetTrackFromBrowseFolder_window;
    CMMEQuery m_GetTitleChapterFromEntryID;
    CMMEQuery m_GetSelectionStateForFldr;
    CMMEQuery m_GetRootBrowseFolder;
    CMMEQuery m_GetParentFolderOfTrack;
    CMMEQuery m_GetParentFolderOfFolder;
    CMMEQuery m_GetMediumInfo;
    CMMEQuery m_GetInfoFromBid;
    CMMEQuery m_GetFolderTracksFoldersCount;
    CMMEQuery m_GetFolderPathInfo_replace;
    CMMEQuery m_GetFolderPathInfoPlaylists;
    CMMEQuery m_GetFolderPathInfoGenres;
    CMMEQuery m_GetFolderPathInfoGeneral;
    CMMEQuery m_GetFolderPathInfoComposers;
    CMMEQuery m_GetFolderPathInfoArtists;
    CMMEQuery m_GetFolderPathInfoAlbums;
    CMMEQuery m_GetFirstTrackInBrowsedFolder;
    CMMEQuery m_GetFirstDeviceEntryDVD;
    CMMEQuery m_GetFidFromPlayPos;
    CMMEQuery m_GetDetailInfo;
    CMMEQuery m_GetCountTracksInFolderSelected;
    CMMEQuery m_GetCountFoldersInFolderSelected_replace;
    CMMEQuery m_GetCountFTypeTracksInFolderSelected;
    CMMEQuery m_GetCountBrowseEntries;
    CMMEQuery m_GetClientViewInitCount;
    CMMEQuery m_GetClientViewEntries_window_replace;
    CMMEQuery m_GetClientViewEntriesDel_window_replace;
    CMMEQuery m_GetClientDelViewInitCount;
    CMMEQuery m_GetBrowseTableSize;
    CMMEQuery m_GetBrowseEntryAtIndex_window;
    CMMEQuery m_GetAllSlots;
    CMMEQuery m_GetAllMediastores;
    CMMEQuery m_GetAllAlbumsFromMedium_window;
    CMMEQuery m_GenericNextPrev_window_id_replace;
    CMMEQuery m_FindBrowseTrack;
    CMMEQuery m_FCupdateTimestampcustom;
    CMMEQuery m_FCinsertTrackTemp_replace;
    CMMEQuery m_FCinsertTrackTempPlaylist_replace;
    CMMEQuery m_FCinsertTrackTempContentFilter_replace;
    CMMEQuery m_FCinsertTrackTempCDDA_replace;
    CMMEQuery m_FCinsertFolderTemp_replace;
    CMMEQuery m_FCinsertFolderTempPlaylist_replace;
    CMMEQuery m_FCinsertFolderTempContentFilter_replace;
    CMMEQuery m_FCinsertFolderTempCDDA_replace;
    CMMEQuery m_FCgetTimestampcustom;
    CMMEQuery m_FCdropTemp_replace;
    CMMEQuery m_FCcreateTemp_replace;
    CMMEQuery m_FCWaitForFID;
    CMMEQuery m_FCUpdateTrackRating;
    CMMEQuery m_FCGetTracksInFolder_window_replace;
    CMMEQuery m_FCGetTrackDetailsFromNowplaying;
    CMMEQuery m_FCGetTrackDetails;
    CMMEQuery m_FCGetSyncFlagForMsid;
    CMMEQuery m_FCGetSyncFlagForFolder;
    CMMEQuery m_FCGetRootFolder;
    CMMEQuery m_FCGetPosFromTrackTemp_replace;
    CMMEQuery m_FCGetPosFromFolderTemp_replace;
    CMMEQuery m_FCGetPlaylistsInFolder_window_replace;
    CMMEQuery m_FCGetPlaylistFileByPath_replace;
    CMMEQuery m_FCGetOffsetFromPlaylistTrack;
    CMMEQuery m_FCGetInfoFromFolder;
    CMMEQuery m_FCGetFullPathLib;
    CMMEQuery m_FCGetFoldersInFolder_window_replace;
    CMMEQuery m_FCGetFolderFromTrack;
    CMMEQuery m_FCGetFolderForTrack;
    CMMEQuery m_FCGetFirstTrackContentFilter;
    CMMEQuery m_FCGetFirstTrack;
    CMMEQuery m_FCGetFirstFidFromPlaylist;
    CMMEQuery m_FCGetFidByPath;
    CMMEQuery m_FCGetCountTracksInPlaylist;
    CMMEQuery m_FCGetCountTracksInFolderContentFilter;
    CMMEQuery m_FCGetCountTracksInFolder;
    CMMEQuery m_FCGetCountPlaylists;
    CMMEQuery m_FCGetCountPlaylists_2;
    CMMEQuery m_FCGetCountFoldersInFolder;
    CMMEQuery m_FCGetAllPlaylists;
    CMMEQuery m_FCGetAllFtypes;
    CMMEQuery m_FCGetAllFolders;
    CMMEQuery m_EstimateFreeSpaceReqSimple;
    CMMEQuery m_DumpTempBrowseTable;
    CMMEQuery m_DumpNowplayingTable;
    CMMEQuery m_DumpBrowseTable;
    CMMEQuery m_DSUpdateTrackRating;
    CMMEQuery m_DSSelectTrackParentFolder;
    CMMEQuery m_DSSelectTrackDetailsFromNowplaying;
    CMMEQuery m_DSSelectTrackDetails;
    CMMEQuery m_DSSelectTrack;
    CMMEQuery m_DSSelectRootFolder;
    CMMEQuery m_DSSelectFolderPath;
    CMMEQuery m_DSSelectFolderAtIndex_window;
    CMMEQuery m_DSSelectFolder;
    CMMEQuery m_DSSelectFirstTrackInFolder;
    CMMEQuery m_DSSelectCountEntriesInFolder;
    CMMEQuery m_DSNotifyLibrary;
    CMMEQuery m_DSGetMedium;
    CMMEQuery m_DSGetFullPathLib;
    CMMEQuery m_DSGetActualFolderEntries_window;
    CMMEQuery m_DSGetActualFolderEntriesEx_window;
    CMMEQuery m_DSFillActualFolderTempTbl;
    CMMEQuery m_DSDropActualFolderTempTable;
    CMMEQuery m_DSCreateActualFolderTempTable;
    CMMEQuery m_DSClearActualFolderTempTbl;
    CMMEQuery m_CreateMMETablesPCSim;
    CMMEQuery m_CreateDatabaseTarget;
    CMMEQuery m_CreateDatabasePCSim;
    CMMEQuery m_CountVoicememosView;
    CMMEQuery m_CountVoicememosDelView;
    CMMEQuery m_CountTmpDelTabUpdate_replace;
    CMMEQuery m_CountSongsView;
    CMMEQuery m_CountSongsDelView;
    CMMEQuery m_CountPlaylistsView;
    CMMEQuery m_CountPlaylistsDelView;
    CMMEQuery m_CountPlaylistTracksView;
    CMMEQuery m_CountPlaylistTracksDelView;
    CMMEQuery m_CountPicturesView;
    CMMEQuery m_CountPicturesDelView;
    CMMEQuery m_CountPictureTimestampsView;
    CMMEQuery m_CountPictureTimestampsDelView;
    CMMEQuery m_CountMoviesView;
    CMMEQuery m_CountMoviesDelView;
    CMMEQuery m_CountGenresView;
    CMMEQuery m_CountGenresDelView;
    CMMEQuery m_CountGenreArtistsView;
    CMMEQuery m_CountGenreArtistsDelView;
    CMMEQuery m_CountGenreArtistAlbumsView;
    CMMEQuery m_CountGenreArtistAlbumsDelView;
    CMMEQuery m_CountGenreArtistAlbumTracksView;
    CMMEQuery m_CountGenreArtistAlbumTracksDelView;
    CMMEQuery m_CountComposersView;
    CMMEQuery m_CountComposersDelView;
    CMMEQuery m_CountComposerAlbumsView;
    CMMEQuery m_CountComposerAlbumsDelView;
    CMMEQuery m_CountComposerAlbumTracksView;
    CMMEQuery m_CountComposerAlbumTracksDelView;
    CMMEQuery m_CountArtistsView;
    CMMEQuery m_CountArtistsDelView;
    CMMEQuery m_CountArtistAlbumsView;
    CMMEQuery m_CountArtistAlbumsDelView;
    CMMEQuery m_CountArtistAlbumTracksView;
    CMMEQuery m_CountArtistAlbumTracksDelView;
    CMMEQuery m_CountAlbumsView;
    CMMEQuery m_CountAlbumsDelView;
    CMMEQuery m_CountAlbumTracksView;
    CMMEQuery m_CountAlbumTracksDelView;
    CMMEQuery m_Check4Update_replace;
    CMMEQuery m_AllTablesUpdate;
    CMMEQuery m_AllTablesPurge;
    CMMEQuery m_AllTablesExtraUpdate;
    CMMEQuery m_AllTablesExtraDummyPurge;
    CMMEQuery m_AllTablesExtraDelete;
};

#endif
