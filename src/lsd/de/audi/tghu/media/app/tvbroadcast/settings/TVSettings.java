/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.settings;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.settings.AudioChannels;

public class TVSettings
implements ButtonListener,
ChoiceListener,
ListListener {
    public static final int TV_NORM_FACTORY_SETTINGS = 127;
    private static final byte HMI_VIDEO_FORMAT_AUTO = 0;
    private static final byte HMI_VIDEO_FORMAT_4_3 = 1;
    private static final byte HMI_VIDEO_FORMAT_16_9 = 2;
    private static final byte TT_ZOOM_ON = 0;
    private static final byte TT_ZOOM_OFF = 1;
    private static final byte CHANNEL_TRACING_ON = 0;
    private static final byte CHANNEL_TRACING_OFF = 1;
    private static final int TVNORM_COL_ID = 0;
    private static final int TVNORM_COL_CHECKBOX = 1;
    private static final int TVNORM_MAX_COLS = 2;
    private static final ListCell CELL_CHECKBOX_DISABLED = new IntegerListCell(0);
    private static final ListCell CELL_CHECKBOX_ENABLED = new IntegerListCell(1);
    private final TVContent tv;
    public final AudioChannels audioChannels;
    private final ChoiceModelApp imageRatio;
    private final ChoiceModelApp ttZoom;
    private final ChoiceModelApp channelTracing;
    private final ButtonModelApp deleteMemoryAll;
    private final ModelGroup tvNormModelCache = new ModelGroup();
    private int activeTVNorm = 0;

    public TVSettings(TVContent tVContent) {
        this.tv = tVContent;
        this.audioChannels = new AudioChannels(tVContent);
        this.imageRatio = this.tv.modelBank.imageRatioChoice;
        this.imageRatio.setChoiceListener(this);
        this.imageRatio.setValue(2);
        this.ttZoom = this.tv.modelBank.tvSetupTTLensChoice;
        this.ttZoom.setChoiceListener(this);
        this.ttZoom.setValue(0);
        this.channelTracing = this.tv.modelBank.tvSetupTraceChannelChoice;
        this.channelTracing.setChoiceListener(this);
        this.channelTracing.setValue(0);
        this.tv.modelBank.tvNormList.setMaxColumns(2);
        this.tv.modelBank.tvNormList.setListListener(this);
        this.tv.modelBank.tvNormFactorySettingsChoice.setChoiceListener(this);
        this.tvNormModelCache.add(this.tv.modelBank.tvNormList);
        this.tvNormModelCache.add(this.tv.modelBank.tvNormFactorySettingsChoice);
        this.deleteMemoryAll = this.tv.modelBank.tvSetupDeleteAllMemoryStationsButton;
        this.deleteMemoryAll.setButtonListener(this);
    }

    public void loadSettings() {
        this.tv.logger.main.log(10000000, 132195);
        this.tv.dsi.enableDiversity(this.tv.storage.loadDiversity() == 1);
        this.tv.logger.main.log(10000000, 132196);
        this.tv.dsi.setVideoFormat(this.tv.storage.loadAspectRatio());
        this.tv.logger.main.log(10000000, 132197);
        this.tv.dsi.setTeletextZoom(this.tv.storage.loadTeletextZoom());
    }

    public void resetSettings() {
        this.tv.storage.saveDiversity(1);
        this.tv.dsi.enableDiversity(this.tv.storage.loadDiversity() == 1);
        this.tv.storage.saveAspectRatio(6);
        if (this.tv.isActive()) {
            this.tv.dsi.setVideoFormat(this.tv.storage.loadAspectRatio());
        }
        this.tv.storage.saveTeletextZoom(2);
        this.tv.dsi.setTeletextZoom(this.tv.storage.loadTeletextZoom());
    }

    public void updateTVNormList(int[] nArray) {
        this.tv.modelBank.tvNormList.clear();
        this.tv.modelBank.tvNormList.setMaxRows(nArray.length);
        for (int i = 0; i < nArray.length; ++i) {
            ListCell[] listCellArray = new ListCell[2];
            listCellArray[0] = new IntegerListCell(nArray[i]);
            listCellArray[1] = CELL_CHECKBOX_DISABLED;
            this.tv.modelBank.tvNormList.addRow(listCellArray);
        }
        this.updateTVNormArea(this.activeTVNorm);
    }

    public void updateTVNormArea(int n) {
        this.activeTVNorm = n;
        this.tv.modelBank.tvNormFactorySettingsChoice.setValue(n == 127 ? 1 : 0);
        for (int i = 0, n2 = this.tv.modelBank.tvNormList.getLength(); i < n2; ++i) {
            int n3 = ((IntegerListCell)this.tv.modelBank.tvNormList.getCell(i, 0)).getValue();
            ListCell listCell;
            listCell = n3 == n ? CELL_CHECKBOX_ENABLED : CELL_CHECKBOX_DISABLED;
            if (listCell != this.tv.modelBank.tvNormList.getCell(i, 1)) {
                this.tv.modelBank.tvNormList.setCell(i, 1, listCell);
            }
        }
        this.tvNormModelCache.flush();
    }

    public void updateTeletextZoomModel(int n) {
        int n2 = this.tv.storage.loadTeletextZoom();
        if (n2 != n) {
            this.tv.logger.hmi.log(1000000, 132198, (long)n, (long)n2);
            return;
        }
        switch (n) {
            case 1: {
                this.tv.logger.hmi.log(10000000, 132199, (long)n);
                this.ttZoom.setValue(1);
                break;
            }
            case 2: {
                this.tv.logger.hmi.log(10000000, 132200, (long)n);
                this.ttZoom.setValue(0);
                break;
            }
            default:
        }
    }

    public void updateAspectRatioModel(int n) {
        int n2 = this.tv.storage.loadAspectRatio();
        if (n2 != n) {
            this.tv.logger.hmi.log(1000000, 132201, (long)n, (long)n2);
            return;
        }
        switch (n) {
            case 6: {
                this.tv.logger.hmi.log(10000000, 132202, (long)n);
                this.imageRatio.setValue(0);
                break;
            }
            case 2: {
                this.tv.logger.hmi.log(10000000, 132203, (long)n);
                this.imageRatio.setValue(2);
                break;
            }
            case 1: {
                this.tv.logger.hmi.log(10000000, 132204, (long)n);
                this.imageRatio.setValue(1);
                break;
            }
            default:
        }
    }

    public void updateDiversityModel(int n) {
        int n2 = this.tv.storage.loadDiversity();
        if (n2 != n) {
            this.tv.logger.hmi.log(1000000, 132205, (long)n, (long)n2);
            return;
        }
        switch (n) {
            case 1: {
                this.tv.logger.hmi.log(10000000, 132206, (long)n);
                this.channelTracing.setValue(0);
                break;
            }
            case 2: {
                this.tv.logger.hmi.log(10000000, 132207, (long)n);
                this.channelTracing.setValue(1);
                break;
            }
            default:
        }
    }

    public boolean isTeletextZoomEnabled() {
        return this.ttZoom.getValue() == 0;
    }

    public void itemSelected(int n, int n2, int n3) {
        this.tv.logger.hmi.log(10000000, 132208, (long)n, (long)n2);
        switch (n) {
            case 20208: {
                this.setDiversity(n2);
                break;
            }
            case 20206: {
                this.setTeletextZoom(n2);
                break;
            }
            case 20110: {
                this.setAspectRatio(n2);
                break;
            }
            case 20198: {
                this.tv.modelBank.tvNormList.fireEvent(0);
                IntegerListCell integerListCell = (IntegerListCell)this.tv.modelBank.tvNormList.getCell(n2, 0);
                this.tv.dsi.setNormArea(integerListCell.getValue());
                break;
            }
            case 20346: {
                this.tv.modelBank.tvNormList.fireEvent(0);
                this.tv.dsi.setNormArea(127);
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, 132209, (long)n, (long)n2);
            }
        }
    }

    public void keyTyped(int n) {
        switch (n) {
            case 20204: {
                this.tv.logger.hmi.log(10000000, 132210);
                this.tv.memoryList.deleteAllStoredServices();
                this.deleteMemoryAll.fireEvent(0);
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, 132211, (long)n);
            }
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    private void setTeletextZoom(int n) {
        switch (n) {
            case 0: {
                this.tv.logger.hmi.log(10000000, 132212, (long)n);
                this.tv.storage.saveTeletextZoom(2);
                this.tv.dsi.setTeletextZoom(2);
                break;
            }
            case 1: {
                this.tv.logger.hmi.log(10000000, 132213, (long)n);
                this.tv.storage.saveTeletextZoom(1);
                this.tv.dsi.setTeletextZoom(1);
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, 132214, (long)n);
            }
        }
    }

    private void setAspectRatio(int n) {
        switch (n) {
            case 0: {
                this.tv.logger.hmi.log(10000000, 132215, (long)n);
                this.tv.storage.saveAspectRatio(6);
                this.tv.dsi.setVideoFormat(6);
                break;
            }
            case 1: {
                this.tv.logger.hmi.log(10000000, 132216, (long)n);
                this.tv.storage.saveAspectRatio(1);
                this.tv.dsi.setVideoFormat(1);
                break;
            }
            case 2: {
                this.tv.logger.hmi.log(10000000, 132217, (long)n);
                this.tv.storage.saveAspectRatio(2);
                this.tv.dsi.setVideoFormat(2);
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, 132218, (long)n);
            }
        }
    }

    private void setDiversity(int n) {
        switch (n) {
            case 0: {
                this.tv.logger.hmi.log(10000000, 132219, (long)n);
                this.tv.storage.saveDiversity(1);
                this.tv.dsi.enableDiversity(true);
                break;
            }
            case 1: {
                this.tv.logger.hmi.log(10000000, 132220, (long)n);
                this.tv.storage.saveDiversity(2);
                this.tv.dsi.enableDiversity(false);
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, 132221, (long)n);
            }
        }
    }
}

