/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.cdda;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaStorage;
import de.audi.tghu.media.app.cdda.CDDAContent;

class CDDASettings {
    private static final int SK_REPEAT_MODE = 0;
    public static final int REPEAT_LIST_COLUMNS = 2;
    public static final int COL_REPEAT_MODE = 0;
    public static final int COL_REPEAT_MODE_SELECTION = 1;
    public static final int DEFAULT_REPEAT_MODE = 0;
    private CDDAContent content;
    private MediaModelBank modelBank;
    private Logger logger;
    protected MediaStorage storage;
    private ModelListener modelListener = new ModelListener();
    private boolean initialised = false;
    private int lastRepeatMode = 0;

    public CDDASettings(CDDAContent cDDAContent) {
        this.content = cDDAContent;
        this.logger = cDDAContent.getLogger();
        this.modelBank = cDDAContent.getModelBank();
        this.storage = cDDAContent.getStorage();
        this.initModels();
    }

    private void initModels() {
        this.modelBank.cdTextSettingChoice.setValue(1);
        this.modelBank.cddaRepeatModeList.setMaxColumns(2);
        this.modelBank.cddaRepeatModeList.setListListener(this.modelListener);
    }

    public void initSettings() {
        int n = this.storage.loadSetting(this.content, 0, 0);
        this.updateRepeatMode(n);
        this.content.repeatModeChanged();
        this.initialised = true;
    }

    public void resetSettings() {
        int n = 0;
        this.storage.storeSetting(this.content, 0, n);
        int n2 = this.modelBank.cddaRepeatModeList.getLength();
        for (int i = 0; i < n2; ++i) {
            boolean bl = ((IntegerListCell)this.modelBank.cddaRepeatModeList.getCell(i, 0)).getValue() == n;
            IntegerListCell integerListCell = (IntegerListCell)this.modelBank.cddaRepeatModeList.getCell(i, 1);
            integerListCell.setValue(bl ? 1 : 0);
            this.modelBank.cddaRepeatModeList.setCell(i, 1, integerListCell);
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
        int n3 = 0;
        int n2;
        int n;
        for (n2 = 0; n2 < nArray.length; ++n2) {
            n = nArray[n2];
            if (!(!CDDASettings.isCDDARepeatMode(n) || !this.content.isSourceScope(n))) {
                ListCell[] listCellArray = new ListCell[2];
                boolean bl = this.modelBank.cddaRepeatModeList.getRow(n3, listCellArray);
                if (bl) {
                    ((IntegerListCell)listCellArray[0]).setValue(n);
                    ((IntegerListCell)listCellArray[1]).setValue(n == this.getRepeatMode() ? 1 : 0);
                    this.modelBank.cddaRepeatModeList.setRow(n3, listCellArray);
                } else {
                    listCellArray[0] = new IntegerListCell(n);
                    listCellArray[1] = new IntegerListCell(n == this.getRepeatMode() ? 1 : 0);
                    this.modelBank.cddaRepeatModeList.addRow(listCellArray);
                }
                ++n3;
            }
        }
        n2 = this.modelBank.cddaRepeatModeList.getLength();
        for (n = n2 - 1; n >= n3; --n) {
            this.modelBank.cddaRepeatModeList.removeRow(n);
        }
    }

    private static final boolean isCDDARepeatMode(int n) {
        switch (n) {
            case 0: 
            case 1: 
            case 4: {
                return true;
            }
        }
        return false;
    }

    boolean updateRepeatMode(int n) {
        switch (n) {
            case 2: 
            case 3: {
                n = 1;
            }
            case 0: 
            case 1: 
            case 4: {
                int n2 = this.modelBank.cddaRepeatModeList.getLength();
                for (int i = 0; i < n2; ++i) {
                    boolean bl = ((IntegerListCell)this.modelBank.cddaRepeatModeList.getCell(i, 0)).getValue() == n;
                    IntegerListCell integerListCell = (IntegerListCell)this.modelBank.cddaRepeatModeList.getCell(i, 1);
                    integerListCell.setValue(bl ? 1 : 0);
                    this.modelBank.cddaRepeatModeList.setCell(i, 1, integerListCell);
                    if (bl) {
                        this.modelBank.cddaRepeatModeList.setSelected(i);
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
            case 2: 
            case 3: {
                n = 1;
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
            ((CDDASettings)CDDASettings.this).logger.hmi.log(10000000, 131529, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
            switch (n) {
                default: 
            }
            ((CDDASettings)CDDASettings.this).logger.hmi.log(100000, 131530, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
        }

        public void keyTyped(int n) {
            ((CDDASettings)CDDASettings.this).logger.hmi.log(10000000, 131531, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
            switch (n) {
                default: 
            }
            ((CDDASettings)CDDASettings.this).logger.hmi.log(100000, 131532, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
        }

        public void keyReleased(int n) {
            ((CDDASettings)CDDASettings.this).logger.hmi.log(10000000, 131533, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
            switch (n) {
                default: 
            }
            ((CDDASettings)CDDASettings.this).logger.hmi.log(100000, 131534, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
        }

        public void itemSelected(int n, int n2, int n3) {
            ((CDDASettings)CDDASettings.this).logger.hmi.log(10000000, 131535, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n, (long)n2);
            switch (n) {
                case 20156: {
                    CDDASettings.this.updateRepeatMode(n2);
                    CDDASettings.this.content.repeatModeChanged();
                    break;
                }
                case 20024: {
                    int n4 = ((IntegerListCell)((CDDASettings)CDDASettings.this).modelBank.cddaRepeatModeList.getCell(n2, 0)).getValue();
                    CDDASettings.this.updateRepeatMode(n4);
                    CDDASettings.this.content.repeatModeChanged();
                    ((CDDASettings)CDDASettings.this).content.mediaPlayer.getContentManager().setRepeatMode(n4);
                    break;
                }
                default: {
                    ((CDDASettings)CDDASettings.this).logger.hmi.log(100000, 131536, (Object)((CDDASettings)CDDASettings.this).content.CONTENT_NAME, (long)n);
                    return;
                }
            }
        }

        public void itemReleased(int n, int n2, int n3) {
        }

        public void itemFocused(int n, int n2, int n3) {
        }
    }
}

