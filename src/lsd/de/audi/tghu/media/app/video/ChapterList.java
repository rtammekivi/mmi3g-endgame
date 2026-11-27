/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.video.FolderPath;
import de.audi.tghu.media.app.video.VideoContent;
import de.audi.tghu.media.app.video.VideoList;
import org.dsi.ifc.media.ListEntry;

public class ChapterList
extends VideoList
implements ListListener,
ButtonListener {
    private static final String LABEL = "[MC Video] ChapterList";
    private static final IntegerListCell CELL_LLD_GOUP = new IntegerListCell(2);
    static ListEntry GOUP_ENTRY = new ListEntry(0L, null, null, 0, 0, 0);
    static final int JUMP_TO_FULLSCREEN = 0;
    static final int JUMP_TO_TITLELIST = 1;
    private static final int INDEX_UNDEFINED = -1;
    private static final int INDEX_NOT_FOUND = -2;
    private static final int COL_CHAPTER_NUMBER = 0;
    private static final int COL_PLAYTIME = 2;
    private static final int COL_LISTENTRY = 3;
    private static final int COL_LLD = 4;
    private static final int MAX_COLS = 5;
    private final PlayingChapter playingChapter = new PlayingChapter();
    private boolean showMenuEntry = false;

    ChapterList(VideoContent videoContent) {
        super(videoContent, videoContent.getModelBank().videoChaptersList);
        this.listModel.setListListener(this);
        this.listModel.setMaxColumns(5);
        this.mmb.videoGroupGoUpButton.setButtonListener(this);
    }

    public String toString() {
        return "ChapterList";
    }

    void reset() {
        this.listModel.clear();
        this.showMenuEntry = false;
    }

    int getListEntryColumn() {
        return 3;
    }

    void fill(ListEntry[] listEntryArray) {
        if (this.vc.logger.main.getCurrentLogThreshold() == 100000000) {
            this.vc.logger.main.log(100000000, 132332, (Object)LABEL, (Object)FolderPath.toString(listEntryArray));
        }
        this.listModel.clear();
        this.listModel.setMaxRows(listEntryArray.length + 1);
        ListCell[] listCellArray = new ListCell[5];
        if (this.showMenuEntry) {
            listCellArray[3] = new ObjectListCell(VideoList.MENU_ENTRY);
            listCellArray[4] = VideoList.CELL_LLD_MENU;
        } else {
            listCellArray[3] = new ObjectListCell(GOUP_ENTRY);
            listCellArray[4] = CELL_LLD_GOUP;
        }
        this.listModel.addRow(listCellArray);
        for (int i = 0; i < listEntryArray.length; ++i) {
            ListEntry listEntry = listEntryArray[i];
            if (listEntry == null) {
                this.vc.logger.main.log(10000, 132333, (Object)LABEL, (long)i);
                continue;
            }
            ListCell[] listCellArray2 = new ListCell[5];
            listCellArray2[0] = new TextListCell(Integer.toString(i + 1));
            listCellArray2[2] = new TextListCell("");
            listCellArray2[3] = new ObjectListCell(listEntry);
            listCellArray2[4] = VideoList.CELL_LLD_DEFAULT;
            this.listModel.addRow(listCellArray2);
        }
        this.playingChapter.listIndex = -1;
        this.mmb.mediaMvVideoSyncChoice.setStatus(1);
        this.vc.combiList.fillWithChapters(listEntryArray, this.showMenuEntry);
    }

    void updatePlayPosition(long l, String string) {
        this.vc.logger.dsiPeriodic.log(10000000, 132386, (Object)LABEL, (Object)string, l);
        if (this.playingChapter.listIndex == -2) {
            return;
        }
        int n2 = this.playingChapter.listIndex;
        int n;
        if (this.playingChapter.entryID != l) {
            n = this.updatePlayingChapter(l);
            if (n == -2) {
                return;
            }
            this.listModel.setSelected(this.playingChapter.listIndex);
            this.vc.combiList.setSelectedChapter(this.playingChapter.entryID);
        }
        n = this.listModel.getLength();
        if (n2 != this.playingChapter.listIndex && n2 >= 0 && n2 < n) {
            this.listModel.setCell(n2, 2, new TextListCell(""));
        }
        if (this.playingChapter.listIndex >= 0 && this.playingChapter.listIndex < n) {
            this.playingChapter.playPositionCell.setText(string);
            this.listModel.setCell(this.playingChapter.listIndex, 2, this.playingChapter.playPositionCell);
        }
    }

    int getNowPlayingChapterNumber() {
        return this.playingChapter.listIndex;
    }

    void showGoUp(boolean bl) {
        this.vc.logger.main.log(10000000, 132387, bl, (Object)LABEL);
        this.showMenuEntry = !bl;
        this.vc.getModelBank().videoGroupAvailalbeChoice.setValue(bl ? 1 : 0);
    }

    void itemSelected(int i) {
        ListEntry entry = getEntry(i);
        this.vc.logger.hmi.log(10000000, 132388, (Object) LABEL, (Object) entry, i);
        if (entry == null) {
        } else if (entry == VideoList.MENU_ENTRY) {
            this.vc.dsi.setMenuCmd(1);
            this.vc.fullScreenHandler.jumpToFullscreen();
        } else if (entry == GOUP_ENTRY) {
            this.vc.getModelBank().videoChapterlistChoice.setValue(1);
            this.listModel.fireEvent(0);
        } else {
            this.vc.dsi.setChapter(entry.entryID);
            this.vc.fullScreenHandler.jumpToFullscreen();
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        this.vc.logger.hmi.log(10000000, 132339, (Object)LABEL, (long)n2);
        this.vc.restartTimers();
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.vc.logger.hmi.log(10000000, 132389, (Object)LABEL);
        this.mmb.videoGroupGoUpButton.fireEvent(0);
    }

    private int updatePlayingChapter(long l) {
        for (int i = 0, n = this.getLength(); i < n; ++i) {
            ListEntry listEntry = this.getEntry(i);
            if (!(listEntry == null || listEntry.entryID != l)) {
                this.playingChapter.listIndex = i;
                this.playingChapter.entryID = l;
                this.playingChapter.playPositionCell = (TextListCell)this.listModel.getCell(i, 2);
                return this.playingChapter.listIndex;
            }
        }
        this.playingChapter.listIndex = -2;
        return -2;
    }

    private static class PlayingChapter {
        long entryID = 0L;
        int listIndex = -1;
        TextListCell playPositionCell = null;

        private PlayingChapter() {
        }
    }
}

