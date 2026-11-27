/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

extern const char nameMme[] __asm__("s_09933728");
extern const char nameMediastores[] __asm__("s_0993372c");
extern const char nameSlots[] __asm__("s_09933738");
extern const char nameControlcontexts[] __asm__("s_09933740");
extern const char nameCopyqueue[] __asm__("s_09933750");
extern const char nameEncodeformats[] __asm__("s_0993375c");
extern const char nameTrksessions[] __asm__("s_0993376c");
extern const char nameZones[] __asm__("s_09933778");
extern const char namePlaylists[] __asm__("s_09933780");
extern const char nameOutputdevices[] __asm__("s_0993378c");
extern const char nameLanguages[] __asm__("s_0993379c");
extern const char nameBookmarks[] __asm__("s_099337a8");
extern const char nameTrksessionview[] __asm__("s_099337b4");
extern const char nameLibraryExtra[] __asm__("s_099337c4");
extern const char nameMmelibPlaylistdata[] __asm__("s_099337d4");
extern const char nameMmelibLibrary[] __asm__("s_099337e8");
extern const char nameMmelibFolders[] __asm__("s_099337f8");
extern const char nameMmelibLibraryGenres[] __asm__("s_09933808");
extern const char nameMmelibLibraryArtists[] __asm__("s_09933820");
extern const char nameMmelibLibraryAlbums[] __asm__("s_09933838");
extern const char nameMmelibLibraryConductors[] __asm__("s_09933850");
extern const char nameMmelibLibrarySoloists[] __asm__("s_0993386c");
extern const char nameMmelibLibraryComposers[] __asm__("s_09933884");
extern const char nameMmelibLibraryCategories[] __asm__("s_099338a0");
extern const char nameMmelibLibraryLanguages[] __asm__("s_099338bc");
extern const char nameMmelibLibraryEnsembles[] __asm__("s_099338d8");
extern const char nameMmelibLibraryOpus[] __asm__("s_099338f4");
extern const char nameMmetempBrowse[] __asm__("s_09933908");
extern const char nameMmetempNowplaying[] __asm__("s_09933918");

extern CHBString dmsServiceName __asm__("d_09d76acc");
extern CHBString tableMediastores __asm__("d_09d76ac8");
extern CHBString tableSlots __asm__("d_09d76ac4");
extern CHBString tableControlcontexts __asm__("d_09d76ac0");
extern CHBString tableCopyqueue __asm__("d_09d76abc");
extern CHBString tableEncodeformats __asm__("d_09d76ab8");
extern CHBString tableTrksessions __asm__("d_09d76ab4");
extern CHBString tableZones __asm__("d_09d76ab0");
extern CHBString tablePlaylists __asm__("d_09d76aac");
extern CHBString tableOutputdevices __asm__("d_09d76aa8");
extern CHBString tableLanguages __asm__("d_09d76aa4");
extern CHBString tableBookmarks __asm__("d_09d76aa0");
extern CHBString tableTrksessionview __asm__("d_09d76a9c");
extern CHBString tableLibraryExtra __asm__("d_09d76a98");
extern CHBString tableMmelibPlaylistdata __asm__("d_09d76a94");
extern CHBString tableMmelibLibrary __asm__("d_09d76a90");
extern CHBString tableMmelibFolders __asm__("d_09d76a8c");
extern CHBString tableMmelibLibraryGenres __asm__("d_09d76a88");
extern CHBString tableMmelibLibraryArtists __asm__("d_09d76a84");
extern CHBString tableMmelibLibraryAlbums __asm__("d_09d76a80");
extern CHBString tableMmelibLibraryConductors __asm__("d_09d76a7c");
extern CHBString tableMmelibLibrarySoloists __asm__("d_09d76a78");
extern CHBString tableMmelibLibraryComposers __asm__("d_09d76a74");
extern CHBString tableMmelibLibraryCategories __asm__("d_09d76a70");
extern CHBString tableMmelibLibraryLanguages __asm__("d_09d76a6c");
extern CHBString tableMmelibLibraryEnsembles __asm__("d_09d76a68");
extern CHBString tableMmelibLibraryOpus __asm__("d_09d76a64");
extern CHBString tableMmetempBrowse __asm__("d_09d76a60");
extern CHBString tableMmetempNowplaying __asm__("d_09d76a5c");

void stringInit(CHBString *s, const char *text) __asm__("FUN_08078040");
void stringDestroy(CHBString *s) __asm__("FUN_08077774");
void staticInit(int initialize, int priority) __asm__("FUN_08f74e84");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&dmsServiceName, nameMme);
    if (int c = g)
        stringInit(&tableMediastores, nameMediastores);
    if (int c = g)
        stringInit(&tableSlots, nameSlots);
    if (int c = g)
        stringInit(&tableControlcontexts, nameControlcontexts);
    if (int c = g)
        stringInit(&tableCopyqueue, nameCopyqueue);
    if (int c = g)
        stringInit(&tableEncodeformats, nameEncodeformats);
    if (int c = g)
        stringInit(&tableTrksessions, nameTrksessions);
    if (int c = g)
        stringInit(&tableZones, nameZones);
    if (int c = g)
        stringInit(&tablePlaylists, namePlaylists);
    if (int c = g)
        stringInit(&tableOutputdevices, nameOutputdevices);
    g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&tableLanguages, nameLanguages);
    if (int c = g)
        stringInit(&tableBookmarks, nameBookmarks);
    if (int c = g)
        stringInit(&tableTrksessionview, nameTrksessionview);
    if (int c = g)
        stringInit(&tableLibraryExtra, nameLibraryExtra);
    if (int c = g)
        stringInit(&tableMmelibPlaylistdata, nameMmelibPlaylistdata);
    if (int c = g)
        stringInit(&tableMmelibLibrary, nameMmelibLibrary);
    if (int c = g)
        stringInit(&tableMmelibFolders, nameMmelibFolders);
    if (int c = g)
        stringInit(&tableMmelibLibraryGenres, nameMmelibLibraryGenres);
    if (int c = g)
        stringInit(&tableMmelibLibraryArtists, nameMmelibLibraryArtists);
    if (int c = g)
        stringInit(&tableMmelibLibraryAlbums, nameMmelibLibraryAlbums);
    g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&tableMmelibLibraryConductors, nameMmelibLibraryConductors);
    if (int c = g)
        stringInit(&tableMmelibLibrarySoloists, nameMmelibLibrarySoloists);
    if (int c = g)
        stringInit(&tableMmelibLibraryComposers, nameMmelibLibraryComposers);
    if (int c = g)
        stringInit(&tableMmelibLibraryCategories, nameMmelibLibraryCategories);
    if (int c = g)
        stringInit(&tableMmelibLibraryLanguages, nameMmelibLibraryLanguages);
    if (int c = g)
        stringInit(&tableMmelibLibraryEnsembles, nameMmelibLibraryEnsembles);
    if (int c = g)
        stringInit(&tableMmelibLibraryOpus, nameMmelibLibraryOpus);
    if (int c = g)
        stringInit(&tableMmetempBrowse, nameMmetempBrowse);
    if (int c = g)
        stringInit(&tableMmetempNowplaying, nameMmetempNowplaying);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringDestroy(&tableMmetempNowplaying);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringDestroy(&tableMmetempBrowse);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryOpus);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryEnsembles);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryLanguages);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryCategories);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryComposers);
    if (int c = g)
        stringDestroy(&tableMmelibLibrarySoloists);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryConductors);
    if (int c = g)
        stringDestroy(&tableMmelibLibraryAlbums);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringDestroy(&tableMmelibLibraryArtists);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringDestroy(&tableMmelibLibraryGenres);
    if (int c = g)
        stringDestroy(&tableMmelibFolders);
    if (int c = g)
        stringDestroy(&tableMmelibLibrary);
    if (int c = g)
        stringDestroy(&tableMmelibPlaylistdata);
    if (int c = g)
        stringDestroy(&tableLibraryExtra);
    if (int c = g)
        stringDestroy(&tableTrksessionview);
    if (int c = g)
        stringDestroy(&tableBookmarks);
    if (int c = g)
        stringDestroy(&tableLanguages);
    if (int c = g)
        stringDestroy(&tableOutputdevices);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringDestroy(&tablePlaylists);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringDestroy(&tableZones);
    if (int c = g)
        stringDestroy(&tableTrksessions);
    if (int c = g)
        stringDestroy(&tableEncodeformats);
    if (int c = g)
        stringDestroy(&tableCopyqueue);
    if (int c = g)
        stringDestroy(&tableControlcontexts);
    if (int c = g)
        stringDestroy(&tableSlots);
    if (int c = g)
        stringDestroy(&tableMediastores);
    if (int c = g)
        stringDestroy(&dmsServiceName);
}
