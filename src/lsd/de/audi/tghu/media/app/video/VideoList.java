/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.video.VideoContent;
import org.dsi.ifc.media.ListEntry;

public abstract class VideoList {
    static ListEntry MENU_ENTRY = new ListEntry(0L, null, null, 0, 0, 0);
    static final IntegerListCell CELL_LLD_DEFAULT = new IntegerListCell(0);
    static final IntegerListCell CELL_LLD_MENU = new IntegerListCell(1);
    final ListModelApp listModel;
    final VideoContent vc;
    final MediaModelBank mmb;
    private boolean visible = true;

    VideoList(VideoContent videoContent, ListModelApp listModelApp) {
        this.vc = videoContent;
        this.mmb = videoContent.getModelBank();
        this.listModel = listModelApp;
    }

    abstract void fill(ListEntry[] var1);

    abstract int getListEntryColumn();

    abstract void itemSelected(int var1);

    public void itemSelected(int n, int n2, int n3) {
        this.itemSelected(n2);
    }

    void setVisible(boolean bl) {
        this.visible = bl;
    }

    boolean isVisible() {
        return this.visible;
    }

    void highlightMenuEntry() {
        ListEntry listEntry = this.getEntry(0);
        if (listEntry == MENU_ENTRY) {
            this.listModel.setSelected(0);
        }
    }

    ListEntry getEntry(int n) {
        if (n < 0 || n >= this.getLength()) {
            return null;
        }
        try {
            ObjectListCell objectListCell = (ObjectListCell)this.listModel.getCell(n, this.getListEntryColumn());
            return (ListEntry)objectListCell.value;
        }
        catch (Exception exception) {
            return null;
        }
    }

    void clear() {
        this.listModel.clear();
    }

    int getLength() {
        return this.listModel.getLength();
    }

    boolean isEmpty() {
        return this.listModel.getLength() == 0;
    }

    public void itemReleased(int n, int n2, int n3) {
    }
}

