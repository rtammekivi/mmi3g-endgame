/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.dvda;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaStorage;
import de.audi.tghu.media.app.dvda.DVDAContent;

class DVDASettings {
    private static final int SK_REPEAT_MODE = 0;
    public static final int REPEAT_LIST_COLUMNS = 2;
    public static final int COL_REPEAT_MODE = 0;
    public static final int COL_REPEAT_MODE_SELECTION = 1;
    public static final int DEFAULT_REPEAT_MODE = 0;
    private DVDAContent content;
    private MediaModelBank modelBank;
    private Logger logger;
    private MediaStorage storage;
    private ModelListener modelListener = new ModelListener();
    private boolean initialised = false;
    private int lastRepeatMode = 0;

    public DVDASettings(DVDAContent dVDAContent) {
        this.content = dVDAContent;
        this.logger = dVDAContent.getLogger();
        this.modelBank = dVDAContent.getModelBank();
        this.storage = dVDAContent.getStorage();
        this.initModels();
    }

    private void initModels() {
        this.modelBank.dvdaRepeatModeList.setMaxColumns(2);
        this.modelBank.dvdaRepeatModeList.setListListener(this.modelListener);
    }

    public void initSettings() {
        int n = this.storage.loadSetting(this.content, 0, 0);
        int n2 = this.modelBank.dvdaRepeatModeList.getLength();
        for (int i = 0; i < n2; ++i) {
            boolean bl = ((IntegerListCell)this.modelBank.dvdaRepeatModeList.getCell(i, 0)).getValue() == n;
            IntegerListCell integerListCell = (IntegerListCell)this.modelBank.dvdaRepeatModeList.getCell(i, 1);
            integerListCell.setValue(bl ? 1 : 0);
            this.modelBank.dvdaRepeatModeList.setCell(i, 1, integerListCell);
        }
        this.content.repeatModeChanged();
        this.initialised = true;
    }

    public void resetSettings() {
        int n = 0;
        this.storage.storeSetting(this.content, 0, n);
        int n2 = this.modelBank.dvdaRepeatModeList.getLength();
        for (int i = 0; i < n2; ++i) {
            boolean bl = ((IntegerListCell)this.modelBank.dvdaRepeatModeList.getCell(i, 0)).getValue() == n;
            IntegerListCell integerListCell = (IntegerListCell)this.modelBank.dvdaRepeatModeList.getCell(i, 1);
            integerListCell.setValue(bl ? 1 : 0);
            this.modelBank.dvdaRepeatModeList.setCell(i, 1, integerListCell);
        }
        if (this.content.isActive()) {
            ATIPServices.getSystemModelBank().scopeChoice.setValue(n);
        }
        this.content.repeatModeChanged();
        this.initialised = true;
    }

    public boolean areInitialised() {
        return this.initialised;
    }

    public void scopeListChanged() {
        int[] nArray = this.content.getScopeList();
        int n2;
        int n;
        for (n2 = 0; n2 < nArray.length; ++n2) {
            n = nArray[n2];
            ListCell[] listCellArray = new ListCell[2];
            boolean bl = this.modelBank.dvdaRepeatModeList.getRow(n2, listCellArray);
            if (bl) {
                ((IntegerListCell)listCellArray[0]).setValue(n);
                ((IntegerListCell)listCellArray[1]).setValue(n == this.getRepeatMode() ? 1 : 0);
                this.modelBank.dvdaRepeatModeList.setRow(n2, listCellArray);
                continue;
            }
            listCellArray[0] = new IntegerListCell(n);
            listCellArray[1] = new IntegerListCell(n == this.getRepeatMode() ? 1 : 0);
            this.modelBank.dvdaRepeatModeList.addRow(listCellArray);
        }
        n2 = this.modelBank.dvdaRepeatModeList.getLength();
        for (n = n2 - 1; n >= nArray.length; --n) {
            this.modelBank.dvdaRepeatModeList.removeRow(n);
        }
    }

    boolean updateRepeatMode(int n) {
        switch (n) {
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                int n2 = this.modelBank.dvdaRepeatModeList.getLength();
                for (int i = 0; i < n2; ++i) {
                    boolean bl = ((IntegerListCell)this.modelBank.dvdaRepeatModeList.getCell(i, 0)).getValue() == n;
                    IntegerListCell integerListCell = (IntegerListCell)this.modelBank.dvdaRepeatModeList.getCell(i, 1);
                    integerListCell.setValue(bl ? 1 : 0);
                    this.modelBank.dvdaRepeatModeList.setCell(i, 1, integerListCell);
                    if (bl) {
                        this.modelBank.dvdaRepeatModeList.setSelected(i);
                    }
                }
                break;
            }
            default: {
                this.logger.main.log(10000, 131528, (Object)this.content.CONTENT_NAME, (long)n);
                return false;
            }
        }
        if (this.lastRepeatMode != n) {
            this.lastRepeatMode = n;
            this.storage.storeSetting(this.content, 0, n);
        }
        if (this.content.isActive()) {
            ATIPServices.getSystemModelBank().scopeChoice.setValue(n);
        }
        return true;
    }

    int getRepeatMode() {
        int n = ATIPServices.getSystemModelBank().scopeChoice.getValue();
        if (n != this.lastRepeatMode) {
            n = this.lastRepeatMode;
        }
        switch (n) {
            case 2: {
                n = 3;
            }
        }
        if (!this.content.isSourceScope(n)) {
            n = 0;
        }
        if (n != this.lastRepeatMode) {
            this.updateRepeatMode(n);
        }
        return n;
    }

    private class ModelListener
    implements ChoiceListener,
    ListListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
            ((DVDASettings)DVDASettings.this).logger.hmi.log(10000000, 131774, (long)n);
            switch (n) {
                default: 
            }
            ((DVDASettings)DVDASettings.this).logger.hmi.log(100000, 131775, (long)n);
        }

        public void keyTyped(int n) {
            ((DVDASettings)DVDASettings.this).logger.hmi.log(10000000, 131142, (long)n);
            switch (n) {
                default: 
            }
            ((DVDASettings)DVDASettings.this).logger.hmi.log(100000, 131776, (long)n);
        }

        public void keyReleased(int n) {
            ((DVDASettings)DVDASettings.this).logger.hmi.log(10000000, 131777, (long)n);
            switch (n) {
                default: 
            }
            ((DVDASettings)DVDASettings.this).logger.hmi.log(100000, 131778, (long)n);
        }

        public void itemSelected(int n, int n2, int n3) {
            ((DVDASettings)DVDASettings.this).logger.hmi.log(10000000, 131140, (long)n);
            switch (n) {
                case 20086: {
                    int n4 = ((IntegerListCell)((DVDASettings)DVDASettings.this).modelBank.dvdaRepeatModeList.getCell(n2, 0)).getValue();
                    DVDASettings.this.updateRepeatMode(n4);
                    DVDASettings.this.content.repeatModeChanged();
                    ((DVDASettings)DVDASettings.this).content.mediaPlayer.getContentManager().setRepeatMode(n4);
                    break;
                }
                default: {
                    ((DVDASettings)DVDASettings.this).logger.hmi.log(100000, 131141, (long)n);
                }
            }
        }

        public void itemReleased(int n, int n2, int n3) {
        }

        public void itemFocused(int n, int n2, int n3) {
        }
    }
}

