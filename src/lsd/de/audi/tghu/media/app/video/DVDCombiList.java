/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.video.ChapterList;
import de.audi.tghu.media.app.video.TitleList;
import de.audi.tghu.media.app.video.VideoContent;
import de.audi.tghu.media.app.video.VideoList;
import org.dsi.ifc.media.ListEntry;

public class DVDCombiList
implements ListListener {
    private static final String LABEL = "[MC Video] DVDCombiList";
    private static final long INVALID_ENTRY_ID = Long.MIN_VALUE;
    private static final int COL_SYMBOL = 0;
    private static final int COL_NUMBER = 1;
    private static final int COL_SUBMENU = 2;
    private static final int COL_LLD = 3;
    private static final int COL_ENTRY_ID = 4;
    private static final int MAX_COLS = 5;
    private static final ListCell cellSubmenu = new IntegerListCell(17);
    private static final ListCell cellFolder = new IntegerListCell(31);
    private static final ListCell cellFolderUp = new IntegerListCell(36);
    private static final ListCell cellNoNumber = new TextListCell("");
    private static final ListCell cellLLDGoUp = new IntegerListCell(0);
    private static final ListCell cellLLDTitle = new IntegerListCell(1);
    private static final ListCell cellLLDChapter = new IntegerListCell(2);
    private static final ListCell cellLLDMenu = new IntegerListCell(3);
    private final VideoContent vc;
    private final ListModelApp list;
    private VideoList parentList;
    private ListEntry[] titles = new ListEntry[0];
    private long selectedChapterEntryID = Long.MIN_VALUE;

    DVDCombiList(VideoContent videoContent) {
        this.vc = videoContent;
        this.list = videoContent.getModelBank().videoCombiList;
        this.list.setMaxColumns(5);
        this.list.setListListener(this);
    }

    public void itemSelected(int n, int n2, int n3) {
        this.vc.logger.hmi.log(10000000, 132240, (Object)LABEL, (long)n2);
        if (this.parentList != null) {
            ListEntry listEntry = this.parentList.getEntry(n2);
            if (listEntry == VideoList.MENU_ENTRY) {
                this.vc.dsi.setMenuCmd(1);
            } else if (listEntry == ChapterList.GOUP_ENTRY) {
                this.fillWithTitles(this.titles);
            } else {
                this.parentList.itemSelected(n2);
            }
        } else {
            this.vc.logger.main.log(10000, 132241, (Object)LABEL, (long)n2);
        }
    }

    void fillWithChapters(ListEntry[] listEntryArray, boolean bl) {
        this.vc.logger.main.log(10000000, 132242, (Object)LABEL, (Object)String.valueOf(bl));
        try {
            this.list.beginTransaction();
            this.list.clear();
            this.list.setMaxRows(listEntryArray.length + 1);
            if (bl) {
                this.list.addRow(this.buildMenuRow());
            } else {
                this.list.addRow(this.buildGoUpRow());
            }
            for (int i = 0; i < listEntryArray.length; ++i) {
                ListEntry listEntry = listEntryArray[i];
                if (listEntry != null) {
                    this.list.addRow(this.buildChapterRow(i + 1, listEntry.entryID));
                }
            }
            this.parentList = this.vc.chapterList;
            if (this.selectedChapterEntryID != Long.MIN_VALUE) {
                this.setSelectedChapter(this.selectedChapterEntryID);
            }
            this.list.endTransaction();
        }
        catch (Exception exception) {
            this.vc.logger.main.log(10000, 132243, (Object)LABEL, (Throwable)exception);
            this.list.abortTransaction();
        }
    }

    void fillWithTitles(ListEntry[] listEntryArray) {
        this.vc.logger.main.log(10000000, 132244, (Object)LABEL);
        this.titles = listEntryArray;
        try {
            this.list.beginTransaction();
            this.list.clear();
            this.list.setMaxRows(listEntryArray.length + 1);
            this.list.addRow(this.buildMenuRow());
            for (int i = 0; i < listEntryArray.length; ++i) {
                ListEntry listEntry = listEntryArray[i];
                if (TitleList.isTitle(listEntry)) {
                    this.list.addRow(this.buildTitleRow(i + 1, listEntry.entryID));
                }
            }
            this.list.setSelected(-1);
            this.list.endTransaction();
            this.parentList = this.vc.titleList;
        }
        catch (Exception exception) {
            this.vc.logger.main.log(10000, 132245, (Object)LABEL, (Throwable)exception);
            this.list.abortTransaction();
        }
    }

    void setSelectedChapter(long l) {
        this.selectedChapterEntryID = l;
        if (this.parentList == this.vc.chapterList) {
            int n = -1;
            for (int i = 0, n2 = this.list.getLength(); i < n2; ++i) {
                if (l == this.getEntryID(i)) {
                    n = i;
                    break;
                }
            }
            this.list.setSelected(n);
        }
    }

    private ListCell[] buildMenuRow() {
        ListCell[] listCellArray = new ListCell[5];
        listCellArray[3] = cellLLDMenu;
        listCellArray[0] = cellFolder;
        listCellArray[1] = cellNoNumber;
        listCellArray[2] = cellSubmenu;
        return listCellArray;
    }

    private ListCell[] buildGoUpRow() {
        ListCell[] listCellArray = new ListCell[5];
        listCellArray[3] = cellLLDGoUp;
        listCellArray[0] = cellFolderUp;
        listCellArray[1] = cellNoNumber;
        listCellArray[2] = cellSubmenu;
        return listCellArray;
    }

    private ListCell[] buildChapterRow(int n, long l) {
        ListCell[] listCellArray = new ListCell[5];
        listCellArray[3] = cellLLDChapter;
        listCellArray[1] = new TextListCell(Integer.toString(n));
        listCellArray[0] = cellFolder;
        listCellArray[2] = cellSubmenu;
        listCellArray[4] = new LongListCell(l);
        return listCellArray;
    }

    private ListCell[] buildTitleRow(int n, long l) {
        ListCell[] listCellArray = new ListCell[5];
        listCellArray[3] = cellLLDTitle;
        listCellArray[1] = new TextListCell(Integer.toString(n));
        listCellArray[0] = cellFolder;
        listCellArray[2] = cellSubmenu;
        listCellArray[4] = new LongListCell(l);
        return listCellArray;
    }

    private long getEntryID(int n) {
        LongListCell longListCell = (LongListCell)this.list.getCell(n, 4);
        if (longListCell != null) {
            return longListCell.getValue();
        }
        return Long.MIN_VALUE;
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }
}

