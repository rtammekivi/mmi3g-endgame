/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.av;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.media.app.av.AVContent;

public class AVSettings
implements ChoiceListener,
ListListener {
    private static final int COL_CHECKBOX = 1;
    private static final int AVNORM_ROW_PAL = 0;
    private static final int AVNORM_ROW_NTSC = 1;
    private static final int AVNORM_ROW_SECAM = 2;
    private static final IntegerListCell CELL_CHECKBOX_DISABLED = new IntegerListCell(0);
    private static final IntegerListCell CELL_CHECKBOX_ENABLED = new IntegerListCell(1);
    private static final byte HMI_VIDEO_FORMAT_4_3 = 0;
    private static final byte HMI_VIDEO_FORMAT_16_9 = 1;
    private final AVContent av;

    AVSettings(AVContent aVContent) {
        this.av = aVContent;
        this.av.modelBank.avVideoFormatChoice.setChoiceListener(this);
        this.initAVNormList();
    }

    private void initAVNormList() {
        this.av.modelBank.avNormList.setMaxColumns(2);
        this.av.modelBank.avNormList.setMaxRows(3);
        this.av.modelBank.avNormList.addRow(new ListCell[]{new IntegerListCell(0), CELL_CHECKBOX_DISABLED});
        this.av.modelBank.avNormList.addRow(new ListCell[]{new IntegerListCell(1), CELL_CHECKBOX_DISABLED});
        this.av.modelBank.avNormList.addRow(new ListCell[]{new IntegerListCell(2), CELL_CHECKBOX_DISABLED});
        this.av.modelBank.avNormList.setListListener(this);
    }

    void init(int n) {
        this.av.logger.av.log(10000000, 131475, (Object)this.av.getActiveSourceName());
        int n2 = this.av.storage.loadAVNorm(n);
        this.callDSIAVNorm(n, n2);
        this.av.logger.av.log(10000000, 131476, (Object)this.av.getActiveSourceName());
        int n3 = this.av.storage.loadVideoFormat(n);
        this.callDSIVideoFormat(n3);
    }

    void updateAVNorm(int n, int n2) {
        this.av.logger.av.log(10000000, 131477, (long)n, (long)n2);
        int n3 = this.av.getActiveSource();
        if (n != n3) {
            this.av.logger.av.log(10000, 131478, (long)n, (long)n3);
            return;
        }
        int n4 = this.av.storage.loadAVNorm(n);
        if (n2 == n4) {
            this.updateAVNormModel(n2);
        } else {
            this.av.logger.av.log(1000000, 131479, (long)n, (long)n2, (long)n4);
        }
    }

    void updateVideoFormat(int n, int n2) {
        this.av.logger.av.log(10000000, 131480, (long)n, (long)n2);
        int n3 = this.av.storage.loadVideoFormat(n);
        if (n2 == n3) {
            this.updateVideoFormatModel(n2);
        } else {
            this.av.logger.av.log(1000000, 131481, (long)n, (long)n2, (long)n3);
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        this.av.logger.av.log(10000000, 131482, (long)n, (long)n2);
        switch (n) {
            case 20344: {
                this.av.modelBank.avNormList.fireEvent(0);
                this.setAVNorm(n2);
                break;
            }
            case 20013: {
                this.setVideoFormat(n2);
                break;
            }
            default: {
                this.av.logger.av.log(10000, 131483, (long)n, (long)n2);
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }

    private int updateAVNormModel(int n) {
        int n2;
        this.av.modelBank.avNormList.setCell(0, 1, CELL_CHECKBOX_DISABLED);
        this.av.modelBank.avNormList.setCell(1, 1, CELL_CHECKBOX_DISABLED);
        this.av.modelBank.avNormList.setCell(2, 1, CELL_CHECKBOX_DISABLED);
        switch (n) {
            case 1: {
                n2 = 0;
                break;
            }
            case 2: {
                n2 = 1;
                break;
            }
            case 3: {
                n2 = 2;
                break;
            }
            default: {
                n2 = -1;
            }
        }
        this.av.modelBank.avNormList.setSelected(n2);
        if (n2 != -1) {
            this.av.modelBank.avNormList.setCell(n2, 1, CELL_CHECKBOX_ENABLED);
        }
        return n2;
    }

    private void updateVideoFormatModel(int n) {
        switch (n) {
            case 1: {
                this.av.logger.av.log(10000000, 131484);
                this.av.modelBank.avVideoFormatChoice.setValue(0);
                break;
            }
            case 2: {
                this.av.logger.av.log(10000000, 131485);
                this.av.modelBank.avVideoFormatChoice.setValue(1);
                break;
            }
            default: {
                this.av.logger.av.log(10000, 131486, (long)n);
            }
        }
    }

    private void setAVNorm(int n) {
        int n2;
        switch (n) {
            case 0: {
                n2 = 1;
                break;
            }
            case 1: {
                n2 = 2;
                break;
            }
            case 2: {
                n2 = 3;
                break;
            }
            default: {
                this.av.logger.av.log(10000, 131487, (long)n);
                return;
            }
        }
        int n3 = this.av.getActiveSource();
        switch (n3) {
            case 1: 
            case 2: {
                this.av.logger.av.log(10000000, 131488, (long)n3, (long)n2);
                this.av.storage.saveAVNorm(n3, n2);
                this.callDSIAVNorm(n3, n2);
                break;
            }
            default: {
                this.av.logger.av.log(10000, 131489, (long)n2, (long)n3);
            }
        }
    }

    private void setVideoFormat(int n) {
        int n2;
        String string;
        switch (n) {
            case 0: {
                n2 = 1;
                string = "4:3";
                break;
            }
            case 1: {
                n2 = 2;
                string = "16:9";
                break;
            }
            default: {
                this.av.logger.av.log(10000, 131490, (long)n);
                return;
            }
        }
        int n3 = this.av.getActiveSource();
        switch (n3) {
            case 1: 
            case 2: {
                this.av.logger.av.log(10000000, 131491, (Object)string);
                this.av.storage.saveVideoFormat(n3, n2);
                this.callDSIVideoFormat(n2);
                break;
            }
            default: {
                this.av.logger.av.log(10000, 131492, (Object)string, (long)n3);
            }
        }
    }

    private void callDSIVideoFormat(int n) {
        try {
            this.av.logger.av.log(10000000, 131493, (long)n);
            this.av.getDSI().setVideoFormat(n);
        }
        catch (NullPointerException nullPointerException) {
            this.av.logger.av.log(100000, 131494, (long)n);
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131495, (long)n, (Throwable)exception);
        }
    }

    private void callDSIAVNorm(int n, int n2) {
        try {
            this.av.logger.av.log(10000000, 131496, (long)n, (long)n2);
            this.av.getDSI().setAVNorm(n, n2);
        }
        catch (NullPointerException nullPointerException) {
            this.av.logger.av.log(100000, 131497);
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131498, (long)n, (long)n2, (Throwable)exception);
        }
    }
}

