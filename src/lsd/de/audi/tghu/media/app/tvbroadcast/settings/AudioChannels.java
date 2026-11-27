/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.settings;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.tvbroadcast.TVContent;

public class AudioChannels
implements ListListener {
    public static final short AK_UNKNOWN = 0;
    public static final short AK1_A = 1;
    public static final short AK1_AB = 17;
    public static final short AK2_A = 2;
    public static final short AK2_AB = 34;
    public static final short AK3_A = 4;
    public static final short AK3_AB = 68;
    public static final short AK4_A = 8;
    public static final short AK4_AB = 136;
    private static final int COL_CHECKBOX = 2;
    private static final int COL_AUDIO_FORMAT = 3;
    private static final int MAX_COLS = 4;
    private static final int MAX_ROWS = 8;
    private static final ListCell cellAudioUnknown = new IntegerListCell(0);
    private static final ListCell cellAudioChannel1 = new IntegerListCell(1);
    private static final ListCell cellAudioChannel2 = new IntegerListCell(2);
    private static final ListCell cellAudioChannel3 = new IntegerListCell(3);
    private static final ListCell cellAudioChannel4 = new IntegerListCell(4);
    private static final ListCell cellAudioSapNone = new IntegerListCell(0);
    private static final ListCell cellAudioSapA = new IntegerListCell(1);
    private static final ListCell cellAudioSapB = new IntegerListCell(2);
    private static final ListCell cellCheckboxDisabled = new IntegerListCell(0);
    private static final ListCell cellCheckboxEnabled = new IntegerListCell(1);
    public static final ListCell[] rowUnknown = new ListCell[]{cellAudioUnknown, cellAudioSapNone, cellCheckboxDisabled, new IntegerListCell(0)};
    public static final ListCell[] rowChannel1SapNone = new ListCell[]{cellAudioChannel1, cellAudioSapNone, cellCheckboxDisabled, new IntegerListCell(1)};
    public static final ListCell[] rowChannel1SapA = new ListCell[]{cellAudioChannel1, cellAudioSapA, cellCheckboxDisabled, new IntegerListCell(1)};
    public static final ListCell[] rowChannel1SapB = new ListCell[]{cellAudioChannel1, cellAudioSapB, cellCheckboxDisabled, new IntegerListCell(17)};
    public static final ListCell[] rowChannel2SapNone = new ListCell[]{cellAudioChannel2, cellAudioSapNone, cellCheckboxDisabled, new IntegerListCell(2)};
    public static final ListCell[] rowChannel2SapA = new ListCell[]{cellAudioChannel2, cellAudioSapA, cellCheckboxDisabled, new IntegerListCell(2)};
    public static final ListCell[] rowChannel2SapB = new ListCell[]{cellAudioChannel2, cellAudioSapB, cellCheckboxDisabled, new IntegerListCell(34)};
    public static final ListCell[] rowChannel3SapNone = new ListCell[]{cellAudioChannel3, cellAudioSapNone, cellCheckboxDisabled, new IntegerListCell(4)};
    public static final ListCell[] rowChannel3SapA = new ListCell[]{cellAudioChannel3, cellAudioSapA, cellCheckboxDisabled, new IntegerListCell(4)};
    public static final ListCell[] rowChannel3SapB = new ListCell[]{cellAudioChannel3, cellAudioSapB, cellCheckboxDisabled, new IntegerListCell(68)};
    public static final ListCell[] rowChannel4SapNone = new ListCell[]{cellAudioChannel4, cellAudioSapNone, cellCheckboxDisabled, new IntegerListCell(8)};
    public static final ListCell[] rowChannel4SapA = new ListCell[]{cellAudioChannel4, cellAudioSapA, cellCheckboxDisabled, new IntegerListCell(8)};
    public static final ListCell[] rowChannel4SapB = new ListCell[]{cellAudioChannel4, cellAudioSapB, cellCheckboxDisabled, new IntegerListCell(136)};
    private final TVContent tv;
    private final ListModelApp model;
    private int availableAudioChannels = -1;
    private int activeAudioChannel = -1;
    private final ModelGroup eventCache = new ModelGroup();

    AudioChannels(TVContent tVContent) {
        this.tv = tVContent;
        this.model = tVContent.modelBank.tvAudioFormatList;
        this.model.setMaxColumns(4);
        this.model.setMaxRows(8);
        this.model.setListListener(this);
        this.eventCache.add(this.model);
    }

    public void updateAudioChannels(short s, int n) {
        if (this.tv.logger.main.getCurrentLogThreshold() == 100000000) {
            this.tv.logger.main.log(100000000, 132192, (Object)Integer.toHexString(s), (Object)Integer.toHexString(n));
        } else {
            this.tv.logger.main.log(10000000, 132193, (long)s, (long)n);
        }
        if (s != this.availableAudioChannels) {
            this.rebuildList(s);
        }
        if (s != this.availableAudioChannels || n != this.activeAudioChannel) {
            this.markActiveAudioChannel(n);
            this.availableAudioChannels = s;
            this.activeAudioChannel = n;
            this.eventCache.flush();
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        this.tv.logger.hmi.log(10000000, 132194, (long)n2);
        IntegerListCell integerListCell = (IntegerListCell)this.model.getCell(n2, 3);
        this.tv.dsi.setAudioFormat(integerListCell.getValue());
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    private void rebuildList(short s) {
        this.model.clear();
        if (s == 0) {
            this.model.addRow(rowUnknown);
        } else {
            if ((s & 0x11) == 17) {
                this.model.addRow(rowChannel1SapA);
                this.model.addRow(rowChannel1SapB);
            } else if ((s & 1) == 1) {
                this.model.addRow(rowChannel1SapNone);
            }
            if ((s & 0x22) == 34) {
                this.model.addRow(rowChannel2SapA);
                this.model.addRow(rowChannel2SapB);
            } else if ((s & 2) == 2) {
                this.model.addRow(rowChannel2SapNone);
            }
            if ((s & 0x44) == 68) {
                this.model.addRow(rowChannel3SapA);
                this.model.addRow(rowChannel3SapB);
            } else if ((s & 4) == 4) {
                this.model.addRow(rowChannel3SapNone);
            }
            if ((s & 0x88) == 136) {
                this.model.addRow(rowChannel4SapA);
                this.model.addRow(rowChannel4SapB);
            } else if ((s & 8) == 8) {
                this.model.addRow(rowChannel4SapNone);
            }
        }
    }

    private void markActiveAudioChannel(int n) {
        for (int i = 0, n2 = this.model.getLength(); i < n2; ++i) {
            int n3 = ((IntegerListCell)this.model.getCell(i, 3)).getValue();
            ListCell listCell;
            listCell = n3 == n ? cellCheckboxEnabled : cellCheckboxDisabled;
            if (listCell != this.model.getCell(i, 2)) {
                this.model.setCell(i, 2, listCell);
            }
        }
    }
}

