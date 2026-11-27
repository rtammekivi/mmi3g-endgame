/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.video.FolderPath;
import de.audi.tghu.media.app.video.VideoContent;
import de.audi.tghu.media.app.video.VideoList;
import org.dsi.ifc.media.ListEntry;

public class TitleList
extends VideoList
implements ListListener {
    private static final String LABEL = "[MC Video] TitleList";
    private static final int EXIT_CHAPTERLIST = 0;
    private static final int EXIT_FULLSCREEN = 1;
    private static final int COL_TITLE_NUMBER = 0;
    private static final int COL_LISTENTRY = 1;
    private static final int COL_LLD = 2;
    private static final int MAX_COLS = 3;

    TitleList(VideoContent videoContent) {
        super(videoContent, videoContent.getModelBank().videoGroupsList);
        this.listModel.setListListener(this);
        this.listModel.setMaxColumns(3);
    }

    public String toString() {
        return "TitleList";
    }

    void reset() {
        this.listModel.clear();
    }

    int getListEntryColumn() {
        return 1;
    }

    void fill(ListEntry[] listEntryArray) {
        if (this.vc.logger.main.getCurrentLogThreshold() == 100000000) {
            this.vc.logger.main.log(100000000, 132332, (Object)LABEL, (Object)FolderPath.toString(listEntryArray));
        }
        this.listModel.clear();
        this.listModel.setMaxRows(listEntryArray.length + 1);
        ListCell[] listCellArray = new ListCell[3];
        listCellArray[1] = new ObjectListCell(VideoList.MENU_ENTRY);
        listCellArray[2] = VideoList.CELL_LLD_MENU;
        this.listModel.addRow(listCellArray);
        for (int i = 0; i < listEntryArray.length; ++i) {
            ListEntry listEntry = listEntryArray[i];
            if (listEntry == null) {
                this.vc.logger.main.log(10000, 132333, (Object)LABEL, (long)i);
                continue;
            }
            if (!TitleList.isTitle(listEntry)) {
                if (i != listEntryArray.length - 1) {
                    this.vc.logger.main.log(10000, 132334, (Object)LABEL, (long)i, (long)listEntry.contentType);
                }
            } else {
                ListCell[] listCellArray2 = new ListCell[3];
                listCellArray2[0] = new TextListCell(Integer.toString(i + 1));
                listCellArray2[1] = new ObjectListCell(listEntry);
                listCellArray2[2] = VideoList.CELL_LLD_DEFAULT;
                this.listModel.addRow(listCellArray2);
            }
        }
        this.vc.combiList.fillWithTitles(listEntryArray);
    }

    void jumpToChapterList() {
        this.mmb.mediaMvVideoSyncChoice.setStatus(0);
        this.mmb.videoTitleExitChoice.setValue(0);
        this.listModel.fireEvent(0);
    }

    void jumpToFullscreen() {
        this.mmb.videoTitleExitChoice.setValue(1);
        this.listModel.fireEvent(0);
    }

    ListEntry[] buildFirstTitleBrowsingPath() {
        ListEntry listEntry = this.getEntry(0);
        if (listEntry == VideoList.MENU_ENTRY) {
            listEntry = this.getEntry(1);
        }
        if (listEntry == null) {
            this.vc.logger.main.log(100000, 132335, (Object)LABEL);
            return null;
        }
        return this.appendTitleFolderToRoot(listEntry);
    }

    void itemSelected(int n) {
        ListEntry listEntry = this.getEntry(n);
        this.vc.logger.hmi.log(10000000, 132336, (Object)LABEL, (Object)listEntry, (long)n);
        if (listEntry == null) {
            return;
        }
        if (listEntry == VideoList.MENU_ENTRY) {
            this.vc.logger.hmi.log(10000000, 132337, (Object)LABEL);
            this.vc.dsi.setMenuCmd(1);
            this.jumpToFullscreen();
            return;
        }
        ListEntry[] listEntryArray = this.appendTitleFolderToRoot(listEntry);
        if (listEntryArray != null) {
            this.vc.chapterList.clear();
            this.vc.dsi.changeBrowsingFolder(listEntryArray);
            this.jumpToChapterList();
        } else {
            this.vc.logger.main.log(10000, 132338, (Object)LABEL, (long)n);
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        this.vc.logger.hmi.log(10000000, 132339, (Object)LABEL, (long)n2);
        this.vc.restartTimers();
    }

    private ListEntry[] appendTitleFolderToRoot(ListEntry listEntry) {
        ListEntry[] listEntryArray = this.vc.folderPath.getRootPath();
        if (listEntryArray == null) {
            return null;
        }
        return new ListEntry[]{listEntryArray[0], listEntry};
    }

    static boolean isTitle(ListEntry listEntry) {
        if (listEntry == null) {
            return false;
        }
        return listEntry.contentType == 8 || listEntry.contentType == 4;
    }
}

