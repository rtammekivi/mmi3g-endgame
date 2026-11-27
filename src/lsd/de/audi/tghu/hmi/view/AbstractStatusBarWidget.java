/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.RedrawContext;

public abstract class AbstractStatusBarWidget
extends AbstractWidget {
    public static final int MODE_STANDARD = 0;
    public static final int MODE_INSTRUCTION_TEXT = 3;
    public static final int MODE_SDS = 6;
    public static final int STYLE_STANDARD = 0;
    public static final int STYLE_MAP = 1;
    public static final int TYPE_CLOCK = 1;
    public static final int TYPE_PHONE_SIGNAL_STRENGTH = 2;
    public static final int TYPE_BLUE_TOOTH_STATUS = 3;
    public static final int TYPE_SMS_STATUS = 4;
    public static final int TYPE_MUTE_AUDIO = 5;
    public static final int TYPE_MUTE_PHONE = 6;
    public static final int TYPE_MUTE_SPEAKER = 7;
    public static final int TYPE_MUTE_MIC = 8;
    public static final int TYPE_MISSED_CALL_STATUS = 9;
    public static final int TYPE_PHONE_STATUS = 10;
    public static final int TYPE_SDS_RECOGNIZER_HEAD = 11;
    public static final int TYPE_SDS_RECOGNIZER_TEXT = 12;
    protected static final int TYPE_STATUS_BAR_CONTAINER = 13;
    public static final int TYPE_TEMPERATURE = 14;
    public static final int TYPE_TA_ICON = 15;
    public static final int TYPE_TA_TEXT = 16;
    public static final int TYPE_TA_ABORT_TEXT = 17;
    public static final int TYPE_INSTRUCTION_TEXT = 18;
    public static final int TYPE_ETC_STATUS = 19;
    public static final int TYPE_DAB_STATUS = 30;
    public static final int INACTIVE = 0;
    public static final int SDS_RECOGNIZER_INIT = 1;
    public static final int SDS_RECOGNIZER_OPEN = 2;
    public static final int SDS_RECOGNIZER_PAUSE = 3;
    public static final int SDS_ANNOUNCING = 4;
    protected int mode = -1;
    protected int renderStyle = 0;
    protected ClockCellWidget clockCell;
    protected ChoiceImageCellWidget signalStrengthCell;
    protected ChoiceImageCellWidget phoneStatusCell;
    protected ChoiceImageCellWidget audioMuteCell;
    protected ChoiceImageCellWidget phoneMuteCell;
    protected ChoiceImageCellWidget missedCallsCell;
    protected ChoiceImageCellWidget smsStatusCell;
    protected ChoiceImageCellWidget bluetoothCell;
    protected LabelCellWidget dabStatusCell;
    protected LabelCellWidget temperatureCell;
    protected ImageCellWidget sdsRecognizerHeadCell;
    protected ChoiceLabelCellWidget sdsRecognizerTextCell;
    protected ImageCellWidget taIconCell;
    protected ChoiceLabelCellWidget taTextCell;
    protected LabelCellWidget taAbortTextCell;
    protected ChoiceLabelCellWidget instructionTextCell;
    protected ChoiceImageCellWidget etcStatusCell;
    protected int[] sdsHelpTextIDs = null;

    public AbstractStatusBarWidget() {
        this.role |= 0x20;
    }

    protected void setMode(int n) {
        this.mode = n;
    }

    public int getMode() {
        return this.mode;
    }

    public void moveStatusbar(int n) {
        AbstractWidget.logChannel.log(10000000, "AbstractStatusBarWidget#moveStatusBar nothing is done if this method is not overwritten");
    }

    public abstract void add(AbstractWidget var1, int var2);

    protected void afterPaint(final RedrawContext redrawContext) {
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setInvalid(false);
            }
        }
        super.afterPaint(redrawContext);
    }

    public void setRenderStyle(int n) {
        this.renderStyle = n;
    }

    public void setSDSHelpTextIDs(int[] nArray) {
        this.sdsHelpTextIDs = nArray;
    }
}

