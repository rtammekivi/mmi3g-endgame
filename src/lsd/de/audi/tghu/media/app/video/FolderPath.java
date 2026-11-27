/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.tghu.media.app.video.VideoContent;
import org.dsi.ifc.media.ListEntry;

public class FolderPath {
    private final VideoContent vc;
    private final Object mutex = this;
    private ListEntry[] rootFolder = null;
    private ListEntry[] playingFolderPath = null;
    private ListEntry[] browsingFolderPath = null;

    FolderPath(VideoContent videoContent) {
        this.vc = videoContent;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void setPlayingPath(ListEntry[] listEntryArray) {
        String string = listEntryArray.length == 1 ? "root" : "title";
        this.vc.logger.main.log(10000000, 132307, (Object)"[MC Video]", (Object)string);
        synchronized (this.mutex) {
            this.playingFolderPath = listEntryArray;
        }
        this.logFolderPath("Playing", this.playingFolderPath);
    }

    ListEntry[] getPlayingPath() {
        return this.playingFolderPath;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void setBrowsingPath(ListEntry[] listEntryArray) {
        synchronized (this.mutex) {
            this.browsingFolderPath = listEntryArray;
        }
        if (this.rootFolder == null && listEntryArray.length == 1) {
            this.rootFolder = listEntryArray;
        }
        this.logFolderPath("Browsing", this.browsingFolderPath);
    }

    ListEntry[] getBrowsingPath() {
        return this.browsingFolderPath;
    }

    ListEntry[] getRootPath() {
        return this.rootFolder;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    boolean isBrowsingFolderEqualsPlayingFolder() {
        synchronized (this.mutex) {
            if (this.browsingFolderPath == null || this.playingFolderPath == null) {
                return false;
            }
            if (this.browsingFolderPath.length != this.playingFolderPath.length) {
                return false;
            }
            for (int i = this.browsingFolderPath.length - 1; i >= 0; --i) {
                if (this.browsingFolderPath[i].entryID != this.playingFolderPath[i].entryID) {
                    return false;
                }
            }
        }
        return true;
    }

    private void logFolderPath(String string, ListEntry[] listEntryArray) {
        if (this.vc.logger.main.getCurrentLogThreshold() == 100000000) {
            this.vc.logger.main.log(100000000, 132308, (Object)string, (Object)FolderPath.toString(listEntryArray), (Object)"[MC Video]");
        }
    }

    public static String toString(ListEntry[] listEntryArray) {
        if (listEntryArray == null) {
            return "null";
        }
        if (listEntryArray.length == 0) {
            return "EMPTY";
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("\n");
        for (int i = 0; i < listEntryArray.length; ++i) {
            stringBuffer.append("\n[" + i + "] " + FolderPath.toString(listEntryArray[i]));
        }
        stringBuffer.append("\n");
        return stringBuffer.toString();
    }

    public static String toString(ListEntry listEntry) {
        if (listEntry == null) {
            return "null";
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("ListEntry: " + listEntry.entryID + ", ");
        switch (listEntry.contentType) {
            case 2: {
                stringBuffer.append("CONTENTTYPE_VIDEO");
                break;
            }
            case 8: {
                stringBuffer.append("CONTENTTYPE_VIDEO_FOLDER");
                break;
            }
            case 1: {
                stringBuffer.append("CONTENTTYPE_AUDIO");
                break;
            }
            case 7: {
                stringBuffer.append("CONTENTTYPE_AUDIO_FOLDER");
                break;
            }
            case 4: {
                stringBuffer.append("CONTENTTYPE_FOLDER");
                break;
            }
            case 3: {
                stringBuffer.append("CONTENTTYPE_IMAGE");
                break;
            }
            case 9: {
                stringBuffer.append("CONTENTTYPE_IMAGE_FOLDER");
                break;
            }
            case 5: {
                stringBuffer.append("CONTENTTYPE_PLAYLIST");
                break;
            }
            case 6: {
                stringBuffer.append("CONTENTTYPE_PLAYLIST_FOLDER");
                break;
            }
            case 10: {
                stringBuffer.append("CONTENTTYPE_VOICEMEMO");
                break;
            }
            case 11: {
                stringBuffer.append("CONTENTTYPE_VOICEMEMO_FOLDER");
                break;
            }
            case 0: {
                stringBuffer.append("CONTENTTYPE_UNKNOWN");
                break;
            }
            default: {
                stringBuffer.append("!!! Unknown content type = " + listEntry.contentType + " !!!");
            }
        }
        stringBuffer.append(", title=\"" + listEntry.title + "\", file=\"" + listEntry.filename + "\"");
        return stringBuffer.toString();
    }
}

