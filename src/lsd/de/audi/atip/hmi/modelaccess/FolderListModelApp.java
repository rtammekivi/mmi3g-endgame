/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.util.SimpleIntIntMap;

public interface FolderListModelApp
extends ListModelApp {
    public static final int INDEX_ROW_ID = 0;
    public static final int INDEX_FOLDER_ID = 1;
    public static final int INDEX_IS_FOLDER = 2;
    public static final int OPEN = 1;
    public static final int CLOSED = 0;

    public SimpleIntIntMap getFolderStates();

    public boolean isOpen(int var1);

    public boolean isVisible(int var1);

    public void setContentModel(BufferedFolderListContentModel var1);

    public void setFolderStates(SimpleIntIntMap var1);

    public int getIndexByRowId(int var1);

    public void setRecordSetColumn(int var1);
}

