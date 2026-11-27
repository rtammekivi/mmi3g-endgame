/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.tghu.media.app.ATIPServices;
import java.util.HashMap;
import java.util.Map;

public class I18NEntryTypeMap {
    private static Map entryTypeMap = new HashMap();

    public static int getEntryType(String string) {
        Integer n = (Integer)entryTypeMap.get((Object)string);
        int n2 = -1;
        if (n != null) {
            n2 = n.intValue();
        }
        return n2;
    }

    public static String getEntryString(int n) {
        switch (n) {
            case 4: {
                return ATIPServices.getHMIService().getText((int)7001);
            }
            case 20: {
                return ATIPServices.getHMIService().getText((int)7003);
            }
            case 1: {
                return ATIPServices.getHMIService().getText((int)7005);
            }
            case 18: {
                return ATIPServices.getHMIService().getText((int)7008);
            }
            case 11: {
                return ATIPServices.getHMIService().getText((int)7013);
            }
            case 8: {
                return ATIPServices.getHMIService().getText((int)7018);
            }
            case 16: {
                return ATIPServices.getHMIService().getText((int)7021);
            }
            case 14: {
                return ATIPServices.getHMIService().getText((int)7007);
            }
            case 0: {
                return ATIPServices.getHMIService().getText((int)7022);
            }
            case 19: {
                return ATIPServices.getHMIService().getText((int)7023);
            }
            case 7: {
                return ATIPServices.getHMIService().getText((int)7025);
            }
            case 5: {
                return ATIPServices.getHMIService().getText((int)7000);
            }
            case 6: {
                return ATIPServices.getHMIService().getText((int)7002);
            }
            case 2: {
                return ATIPServices.getHMIService().getText((int)7004);
            }
            case 3: {
                return ATIPServices.getHMIService().getText((int)7006);
            }
            case 12: {
                return ATIPServices.getHMIService().getText((int)7012);
            }
            case 13: {
                return ATIPServices.getHMIService().getText((int)7014);
            }
            case 9: {
                return ATIPServices.getHMIService().getText((int)7017);
            }
            case 10: {
                return ATIPServices.getHMIService().getText((int)7019);
            }
            case 15: {
                return ATIPServices.getHMIService().getText((int)7028);
            }
            case 17: {
                return ATIPServices.getHMIService().getText((int)7030);
            }
        }
        return "i18n";
    }

    public static String getI18NKey(int n) {
        String string = null;
        switch (n) {
            case 4: {
                string = "filterCriteria.albums";
                break;
            }
            case 20: {
                string = "filterCriteria.all";
                break;
            }
            case 1: {
                string = "filterCriteria.artists";
                break;
            }
            case 14: {
                string = "filterCriteria.music";
                break;
            }
            case 18: {
                string = "filterCriteria.audiobooks";
                break;
            }
            case 11: {
                string = "filterCriteria.composers";
                break;
            }
            case 8: {
                string = "filterCriteria.genres";
                break;
            }
            case 16: {
                string = "filterCriteria.pictures";
                break;
            }
            case 0: {
                string = "filterCriteria.playlists";
                break;
            }
            case 19: {
                string = "filterCriteria.podcasts";
                break;
            }
            case 7: {
                string = "filterCriteria.songs";
                break;
            }
            case 5: {
                string = "filterCriteria.unknownAlbum";
                break;
            }
            case 6: {
                string = "filterCriteria.unknownAlbums";
                break;
            }
            case 2: {
                string = "filterCriteria.unknownArtist";
                break;
            }
            case 3: {
                string = "filterCriteria.unknownArtists";
                break;
            }
            case 12: {
                string = "filterCriteria.unknownComposer";
                break;
            }
            case 13: {
                string = "filterCriteria.unknownComposers";
                break;
            }
            case 9: {
                string = "filterCriteria.unknownGenre";
                break;
            }
            case 10: {
                string = "filterCriteria.unknownGenres";
                break;
            }
            case 15: {
                string = "filterCriteria.videos";
                break;
            }
            case 17: {
                string = "filterCriteria.voicememos";
                break;
            }
            default:
        }
        return string;
    }

    static {
        entryTypeMap.put((Object)"filterCriteria.albums", (Object)new Integer((int)4));
        entryTypeMap.put((Object)"filterCriteria.all", (Object)new Integer((int)20));
        entryTypeMap.put((Object)"filterCriteria.artists", (Object)new Integer((int)1));
        entryTypeMap.put((Object)"filterCriteria.audiobooks", (Object)new Integer((int)18));
        entryTypeMap.put((Object)"filterCriteria.composers", (Object)new Integer((int)11));
        entryTypeMap.put((Object)"filterCriteria.genres", (Object)new Integer((int)8));
        entryTypeMap.put((Object)"filterCriteria.pictures", (Object)new Integer((int)16));
        entryTypeMap.put((Object)"filterCriteria.music", (Object)new Integer((int)14));
        entryTypeMap.put((Object)"Audio", (Object)new Integer((int)14));
        entryTypeMap.put((Object)"filterCriteria.playlists", (Object)new Integer((int)0));
        entryTypeMap.put((Object)"Playlist", (Object)new Integer((int)0));
        entryTypeMap.put((Object)"filterCriteria.podcasts", (Object)new Integer((int)19));
        entryTypeMap.put((Object)"filterCriteria.songs", (Object)new Integer((int)7));
        entryTypeMap.put((Object)"filterCriteria.unknownAlbum", (Object)new Integer((int)5));
        entryTypeMap.put((Object)"filterCriteria.unknownAlbums", (Object)new Integer((int)6));
        entryTypeMap.put((Object)"filterCriteria.unknownArtist", (Object)new Integer((int)2));
        entryTypeMap.put((Object)"filterCriteria.unknownArtists", (Object)new Integer((int)3));
        entryTypeMap.put((Object)"filterCriteria.unknownComposer", (Object)new Integer((int)12));
        entryTypeMap.put((Object)"filterCriteria.unknownComposers", (Object)new Integer((int)13));
        entryTypeMap.put((Object)"filterCriteria.unknownGenre", (Object)new Integer((int)9));
        entryTypeMap.put((Object)"filterCriteria.unknownGenres", (Object)new Integer((int)10));
        entryTypeMap.put((Object)"filterCriteria.videos", (Object)new Integer((int)15));
        entryTypeMap.put((Object)"filterCriteria.voicememos", (Object)new Integer((int)17));
    }
}

