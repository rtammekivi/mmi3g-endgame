/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaStorage;
import de.audi.tghu.media.app.content.VideoSettingsUtil;
import de.audi.tghu.media.app.data.DataContent;

public class DataSettings {
    private static final int SK_REPEAT_MODE = 0;
    private static final int SK_TRACK_DISPLAY_MODE = 1;
    private static final int SK_FILEINFO_DISPLAY_MODE = 2;
    private static final int SK_EMBEDDED_PIC_DISPLAY_MODE = 3;
    private static final int SK_PICTURE_FORMAT = 4;
    public static final int REPEAT_LIST_COLUMNS = 2;
    public static final int COL_REPEAT_MODE = 0;
    public static final int COL_REPEAT_MODE_SELECTION = 1;
    public static final int TRACK_DSPL_MODE_FILENAME = 0;
    public static final int TRACK_DSPL_MODE_TITLE = 1;
    public static final int DEFAULT_TRACK_DSPL_MODE = 0;
    public static final int DEFAULT_FILEINFO_DSPL_MODE = 0;
    public static final int DEFAULT_EMBEDDED_PIC_DSPL_MODE = 0;
    public static final int DEFAULT_REPEAT_MODE = 0;
    public static final int DEFAULT_PICTURE_FORMAT = 0;
    private DataContent content;
    private MediaModelBank modelBank;
    private Logger logger;
    private MediaStorage storage;
    private ModelListener modelListener = new ModelListener();
    private boolean initialised = false;
    private int lastRepeatMode = 0;

    DataSettings(DataContent dataContent) {
        this.content = dataContent;
        this.logger = dataContent.getLogger();
        this.modelBank = dataContent.getModelBank();
        this.storage = dataContent.getStorage();
        this.initModels();
    }

    private void initModels() {
        this.modelBank.mp3TrackDisplaySettingChoice.setValue(0);
        this.modelBank.mp3TrackDisplaySettingChoice.setChoiceListener(this.modelListener);
        this.modelBank.dataTrackInfoDisplayChoice.setValue(0);
        this.modelBank.dataTrackInfoDisplayChoice.setChoiceListener(this.modelListener);
        this.modelBank.dataEmbeddedPicEnabledChoice.setValue(0);
        this.modelBank.dataEmbeddedPicEnabledChoice.setChoiceListener(this.modelListener);
        this.modelBank.dataRepeatModeList.setMaxColumns(2);
        this.modelBank.dataRepeatModeList.setListListener(this.modelListener);
        VideoSettingsUtil.initPictureFormatListModel(this.modelBank.dataPictureFormatList, this.modelListener);
    }

    public void initSettings() {
        int n = this.storage.loadSetting(this.content, 0, 0);
        this.updateRepeatMode(n);
        this.content.repeatModeChanged();
        int n2 = this.storage.loadSetting(this.content, 1, 0);
        this.modelBank.mp3TrackDisplaySettingChoice.setValue(n2);
        this.content.setTrackDisplayMode(n2);
        int n3 = this.storage.loadSetting(this.content, 2, 0);
        this.modelBank.dataTrackInfoDisplayChoice.setValue(n3);
        this.content.enableFileInfoTooltip(n3 == 1);
        int n4 = this.storage.loadSetting(this.content, 3, 0);
        this.modelBank.dataEmbeddedPicEnabledChoice.setValue(n4);
        int n5 = this.storage.loadSetting(this.content, 4, 0);
        this.initialised = true;
    }

    public void resetSettings() {
        try {
            this.updateRepeatMode(0);
            this.content.repeatModeChanged();
            int n = 0;
            this.storage.storeSetting(this.content, 1, n);
            this.modelBank.mp3TrackDisplaySettingChoice.setValue(n);
            this.content.setTrackDisplayMode(n);
            this.content.mediaPlayer.transCtrl.setTrackDisplayMode(n);
            int n2 = 0;
            this.storage.storeSetting(this.content, 2, n2);
            this.modelBank.dataTrackInfoDisplayChoice.setValue(n2);
            this.content.enableFileInfoTooltip(n2 == 1);
            int n3 = 0;
            this.storage.storeSetting(this.content, 3, n3);
            this.modelBank.dataEmbeddedPicEnabledChoice.setValue(n3);
            int n4 = 0;
            this.updatePictureFormat(n4);
            this.content.setPictureFormat(n4);
        }
        catch (NullPointerException nullPointerException) {
            this.logger.main.log(100000, 131773, (Object)this.content, (Throwable)nullPointerException);
        }
        this.initialised = true;
    }

    public boolean areInitialised() {
        return this.initialised;
    }

    public void scopeListChanged() {
        int[] nArray;
        nArray = this.content.getScopeList();
        int n3 = 0;
        int n2;
        int n;
        for (n2 = 0; n2 < nArray.length; ++n2) {
            n = nArray[n2];
            if (this.content.isSourceScope(n)) {
                ListCell[] listCellArray = new ListCell[2];
                boolean bl = this.modelBank.dataRepeatModeList.getRow(n3, listCellArray);
                if (bl) {
                    ((IntegerListCell)listCellArray[0]).setValue(n);
                    ((IntegerListCell)listCellArray[1]).setValue(n == this.getRepeatMode() ? 1 : 0);
                    this.modelBank.dataRepeatModeList.setRow(n3, listCellArray);
                } else {
                    listCellArray[0] = new IntegerListCell(n);
                    listCellArray[1] = new IntegerListCell(n == this.getRepeatMode() ? 1 : 0);
                    this.modelBank.dataRepeatModeList.addRow(listCellArray);
                }
                ++n3;
            }
        }
        n2 = this.modelBank.dataRepeatModeList.getLength();
        for (n = n2 - 1; n >= n3; --n) {
            this.modelBank.dataRepeatModeList.removeRow(n);
        }
    }

    boolean updateRepeatMode(int n) {
        switch (n) {
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                int n2 = this.modelBank.dataRepeatModeList.getLength();
                for (int i = 0; i < n2; ++i) {
                    boolean bl = ((IntegerListCell)this.modelBank.dataRepeatModeList.getCell(i, 0)).getValue() == n;
                    IntegerListCell integerListCell = (IntegerListCell)this.modelBank.dataRepeatModeList.getCell(i, 1);
                    integerListCell.setValue(bl ? 1 : 0);
                    this.modelBank.dataRepeatModeList.setCell(i, 1, integerListCell);
                    if (bl) {
                        this.modelBank.dataRepeatModeList.setSelected(i);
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
            this.storage.storeSetting(this.content, 0, this.lastRepeatMode);
        }
        if (this.content.isActive()) {
            ATIPServices.getSystemModelBank().scopeChoice.setValue(this.lastRepeatMode);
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

    boolean updatePictureFormat(int n) {
        if (VideoSettingsUtil.setPictureFormatSelection(this.modelBank.dataPictureFormatList, n)) {
            this.storage.storeSetting(this.content, 4, n);
        }
        return true;
    }

    int getTrackDisplayMode() {
        return this.modelBank.mp3TrackDisplaySettingChoice.getValue();
    }

    private class ModelListener
    implements ChoiceListener,
    ListListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
            ((DataSettings)DataSettings.this).logger.hmi.log(10000000, 131774, (long)n);
            switch (n) {
                default: 
            }
            ((DataSettings)DataSettings.this).logger.hmi.log(100000, 131775, (long)n);
        }

        public void keyTyped(int n) {
            ((DataSettings)DataSettings.this).logger.hmi.log(10000000, 131142, (long)n);
            switch (n) {
                default: 
            }
            ((DataSettings)DataSettings.this).logger.hmi.log(100000, 131776, (long)n);
        }

        public void keyReleased(int n) {
            ((DataSettings)DataSettings.this).logger.hmi.log(10000000, 131777, (long)n);
            switch (n) {
                default: 
            }
            ((DataSettings)DataSettings.this).logger.hmi.log(100000, 131778, (long)n);
        }

        public void itemSelected(int n, int n2, int n3) {
            ((DataSettings)DataSettings.this).logger.hmi.log(10000000, 131140, (long)n);
            switch (n) {
                case 20144: {
                    DataSettings.this.updateRepeatMode(n2);
                    DataSettings.this.content.repeatModeChanged();
                    break;
                }
                case 20041: {
                    int n4 = ((IntegerListCell)((DataSettings)DataSettings.this).modelBank.dataRepeatModeList.getCell(n2, 0)).getValue();
                    DataSettings.this.updateRepeatMode(n4);
                    DataSettings.this.content.repeatModeChanged();
                    ((DataSettings)DataSettings.this).content.mediaPlayer.getContentManager().setRepeatMode(n4);
                    break;
                }
                case 20150: {
                    DataSettings.this.storage.storeSetting(DataSettings.this.content, 1, n2);
                    ((DataSettings)DataSettings.this).modelBank.mp3TrackDisplaySettingChoice.setValue(n2);
                    DataSettings.this.content.setTrackDisplayMode(n2);
                    ((DataSettings)DataSettings.this).content.mediaPlayer.combiHandler.updateTitleLines();
                    ((DataSettings)DataSettings.this).content.mediaPlayer.transCtrl.setTrackDisplayMode(n2);
                    break;
                }
                case 20044: {
                    DataSettings.this.storage.storeSetting(DataSettings.this.content, 2, n2);
                    ((DataSettings)DataSettings.this).modelBank.dataTrackInfoDisplayChoice.setValue(n2);
                    DataSettings.this.content.enableFileInfoTooltip(n2 == 1);
                    break;
                }
                case 20034: {
                    DataSettings.this.storage.storeSetting(DataSettings.this.content, 3, n2);
                    ((DataSettings)DataSettings.this).modelBank.dataEmbeddedPicEnabledChoice.setValue(n2);
                    break;
                }
                case 20250: {
                    DataSettings.this.content.setPictureFormat(VideoSettingsUtil.getPictureFormatID(((DataSettings)DataSettings.this).modelBank.dataPictureFormatList, n2));
                    break;
                }
                default: {
                    ((DataSettings)DataSettings.this).logger.hmi.log(100000, 131141, (long)n);
                }
            }
        }

        public void itemReleased(int n, int n2, int n3) {
        }

        public void itemFocused(int n, int n2, int n3) {
        }
    }
}

