// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.sdsmanager.app;

import de.audi.atip.sds.GCFContainer;

abstract class SDSVCHelper
{
    private static int[] gcfVideoContexts;
    private static int[] apVideoContexts;
    
    public static int getAPVideoContext(final int n) {
        final int length = SDSVCHelper.apVideoContexts.length;
        final int length2 = SDSVCHelper.gcfVideoContexts.length;
        if (length != length2) {
            System.err.println("getAPVideoContext: apLen=" + length + " != gcfLen= " + length2 + "!");
            return -1;
        }
        int n2 = -1;
        for (int i = 0; i < length2; ++i) {
            if (SDSVCHelper.gcfVideoContexts[i] == n) {
                n2 = i;
                break;
            }
        }
        if (n2 == -1) {
            System.err.println("getAPVideoContext: gcfVideoContext " + n + " not found!");
            return -1;
        }
        return SDSVCHelper.apVideoContexts[n2];
    }
    
    public static int getGCFVideoContext(final int n) {
        final int length = SDSVCHelper.apVideoContexts.length;
        final int length2 = SDSVCHelper.gcfVideoContexts.length;
        if (length != length2) {
            System.err.println("getGCFVideoContext: apLen=" + length + " != gcfLen= " + length2 + "!");
            return -1;
        }
        int n2 = -1;
        for (int i = 0; i < length2; ++i) {
            if (SDSVCHelper.apVideoContexts[i] == n) {
                n2 = i;
                break;
            }
        }
        if (n2 == -1) {
            System.err.println("getGCFVideoContext: apVideoContext " + n + " not found!");
            return -1;
        }
        return SDSVCHelper.gcfVideoContexts[n2];
    }
    
    static {
        SDSVCHelper.gcfVideoContexts = new int[] { GCFContainer.SYSTEM_VIDEO_DEFAULT.id, GCFContainer.SYSTEM_VIDEO_ADDB.id, GCFContainer.SYSTEM_VIDEO_ADDB_ADDRESS_LIST.id, GCFContainer.SYSTEM_VIDEO_ADDB_DETAIL.id, GCFContainer.SYSTEM_VIDEO_ADDB_LIST.id, GCFContainer.SYSTEM_VIDEO_MAP.id, GCFContainer.SYSTEM_VIDEO_MAP_IMPERIAL_UK.id, GCFContainer.SYSTEM_VIDEO_MAP_IMPERIAL_US.id, GCFContainer.SYSTEM_VIDEO_MAP_METRIC.id, GCFContainer.SYSTEM_VIDEO_MEDIA.id, GCFContainer.SYSTEM_VIDEO_MEDIA_ALBUMS.id, GCFContainer.SYSTEM_VIDEO_MEDIA_ARTISTS.id, GCFContainer.SYSTEM_VIDEO_MEDIA_AUDIOBOOKS.id, GCFContainer.SYSTEM_VIDEO_MEDIA_COMPOSERS.id, GCFContainer.SYSTEM_VIDEO_MEDIA_GENRES.id, GCFContainer.SYSTEM_VIDEO_MEDIA_INFO.id, GCFContainer.SYSTEM_VIDEO_MEDIA_JUKEBOX.id, GCFContainer.SYSTEM_VIDEO_MEDIA_LIST.id, GCFContainer.SYSTEM_VIDEO_MEDIA_MOVIES.id, GCFContainer.SYSTEM_VIDEO_MEDIA_PICTURES.id, GCFContainer.SYSTEM_VIDEO_MEDIA_PLAYLISTS.id, GCFContainer.SYSTEM_VIDEO_MEDIA_SONGS.id, GCFContainer.SYSTEM_VIDEO_MEDIA_VOICE_MEMOS.id, GCFContainer.SYSTEM_VIDEO_NAVI.id, GCFContainer.SYSTEM_VIDEO_NAVI_ADB_LIST.id, GCFContainer.SYSTEM_VIDEO_NAVI_ADD_DEST_FORM.id, GCFContainer.SYSTEM_VIDEO_NAVI_ALTERNATIVE_ROUTE.id, GCFContainer.SYSTEM_VIDEO_NAVI_DEMO_MODE.id, GCFContainer.SYSTEM_VIDEO_NAVI_DEST_FORM.id, GCFContainer.SYSTEM_VIDEO_NAVI_LAST_DESTINATION.id, GCFContainer.SYSTEM_VIDEO_NAVI_MAPCODE_SPELLER.id, GCFContainer.SYSTEM_VIDEO_NAVI_POI_AREA.id, GCFContainer.SYSTEM_VIDEO_NAVI_ROUTE_LIST.id, GCFContainer.SYSTEM_VIDEO_NAVI_TMC.id, GCFContainer.SYSTEM_VIDEO_NAVI_TOP_DESTINATION.id, GCFContainer.SYSTEM_VIDEO_NAVI_VICS_FIGURE_INFO.id, GCFContainer.SYSTEM_VIDEO_NAVI_VICS_TEXT.id, GCFContainer.SYSTEM_VIDEO_NAVI_VICS_TRAFFIC_JAM.id, GCFContainer.SYSTEM_VIDEO_PHONE.id, GCFContainer.SYSTEM_VIDEO_PHONE_ADB_LIST.id, GCFContainer.SYSTEM_VIDEO_PHONE_ANSWERED_CALLS.id, GCFContainer.SYSTEM_VIDEO_PHONE_LAST_CALLS.id, GCFContainer.SYSTEM_VIDEO_PHONE_MISSED_CALLS.id, GCFContainer.SYSTEM_VIDEO_PHONE_NUMBER_SPELLER.id, GCFContainer.SYSTEM_VIDEO_PHONE_PIN_SPELLER.id, GCFContainer.SYSTEM_VIDEO_POSTTRAINING_ACTION.id, GCFContainer.SYSTEM_VIDEO_POSTTRAINING_FAILED.id, GCFContainer.SYSTEM_VIDEO_POSTTRAINING_SUCCESSFUL.id, GCFContainer.SYSTEM_VIDEO_TUNER.id, GCFContainer.SYSTEM_VIDEO_TUNER_AM.id, GCFContainer.SYSTEM_VIDEO_TUNER_DAB.id, GCFContainer.SYSTEM_VIDEO_TUNER_DAB_SLIDESHOW.id, GCFContainer.SYSTEM_VIDEO_TUNER_DAB_WEB.id, GCFContainer.SYSTEM_VIDEO_TUNER_FM.id, GCFContainer.SYSTEM_VIDEO_TUNER_MEMORYLIST.id, GCFContainer.SYSTEM_VIDEO_TUNER_RADIO_TEXT.id, GCFContainer.SYSTEM_VIDEO_TUNER_SAT.id, GCFContainer.SYSTEM_VIDEO_TUNER_STATIONLIST.id, GCFContainer.SYSTEM_VIDEO_TV.id };
        SDSVCHelper.apVideoContexts = new int[] { -1, 0, 34, 35, 36, 1, 42, 43, 44, 2, 3, 4, 5, 6, 7, 8, 9, 37, 10, 11, 12, 13, 14, 15, 48, 38, 41, 45, 16, 39, 46, 17, 18, 19, 40, 47, 54, 55, 20, 49, 21, 22, 23, 24, 25, 59, 60, 61, 26, 27, 28, 56, 57, 29, 30, 58, 31, 32, 33 };
    }
}
