/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractStatusBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class StatusBarWidgetEvolution
extends AbstractStatusBarWidget
implements ICellManager {
    private static final int BITMAP_INDEX_TA_OVERLAY_BACKGROUND = 0;
    private static final int BITMAP_INDEX_SDS_HELP_OVERLAY_BACKGROUND = 1;
    private static final int ICON_SIGNAL_STRENGTH_WIDTH = 53;
    private static final int ICON_BLUE_TOOTH_STATE_WIDTH = 27;
    private static final int ICON_MUTE_WIDTH = 35;
    private static final int GAP_CLOCK_RIGHT = 4;
    private static final int GAP_TEMPERATURE_RIGHT = 7;
    private static final int SPACER_WIDTH = 3;
    private static final int STYLE_MAP_Y_OFFSET = 1;
    private static final int THEME_Y_OFFSET = 7;
    private static final int COMPOSITE_STATUSBAR_ROOT = 0;
    private static final int COMPOSITE_STATUSBAR_STANDARD = 1;
    private static final int COMPOSITE_CLOCK = 2;
    private static final int COMPOSITE_SIGNAL_STRENGTH = 3;
    private static final int COMPOSITE_MUTE = 4;
    private static final int COMPOSITE_BLUETOOTH = 5;
    private static final int COMPOSITE_CENTER_FRAME = 6;
    private static final int COMPOSITE_DAB = 7;
    private static final int COMPOSITE_STATUSBAR_SDS = 8;
    private static final int COMPOSITE_SDS_CENTER_FRAME = 9;
    private static final int COMPOSITE_TEMPERATURE = 10;
    private static final int COMPOSITE_STATUSBAR_INSTRUCTION_TEXT = 11;
    private static final int COMPOSITE_STATUSBAR_OVERLAY = 12;
    private static final int COMPOSITE_ETC_STATUS = 13;
    private static final int COMPOSITE_MAX = 14;
    private static final int SDS_MODE_MINIMUM_WIDTH = 250;
    private static final int OVERLAY_POS_X = 146;
    private static final int OVERLAY_TA_POS_X = 146;
    private static final int OVERLAY_POS_Y = 380;
    private static final int OVERLAY_WIDTH = 507;
    private static final int OVERLAY_TA_WIDTH = 507;
    private static final int OVERLAY_HEIGHT = 70;
    private static final int OVERLAY_BORDER_SPACE = 10;
    private static final int OVERLAY_TA_CELL_GAP = 5;
    private int clockCellWidth = 0;
    private int temperatureCellWidth = 0;
    private int etcCellWidth = 0;
    private int centerFrameContentWidth = 0;
    private int centerSDSFrameContentWidth = 0;
    private static int renderedStyle = -1;
    private static Bitmap centerFrameTexture = null;
    private static Path centerPartPath;
    private static byte[] centerPartCmds;
    private static float[] centerPartPoly;
    private static Path centerPartSDSPath;
    private static float[] centerPartSDSPoly;
    private static Path centerPartMapPath;
    private static byte[] centerPartMapCmds;
    private static float[] centerPartMapPoly;
    private static Bitmap centerSDSFrameTexture;
    private int rightEdge = 0;
    private int leftEdge = 0;
    private ContainerCellWidget sdsContainerCell = null;
    private TextElement overlayTextElement1 = null;
    private TextElement overlayTextElement2 = null;
    private int styleYOffset = 0;
    private boolean rootCompositeAdded = false;
    private static final int OVERLAY_TA = 1;
    private static final int OVERLAY_SDS_HELP = 2;
    private int showOverlay = -1;
    public static final LogChannel statusbarLogCh;

    public StatusBarWidgetEvolution() {
    }

    public StatusBarWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 14;
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        this.initializePaths();
        hmiTerminalImpl.getAnimationController().registerWidget(this, 3);
        final HWGManager hwgManager = hmiTerminalImpl.getHWGManager();
        if (super.composites[0] == null) {
            super.composites[0] = hwgManager.getComposite(super.width, super.height);
        }
        this.rootCompositeAdded = false;
        super.composites[0].setPosition(super.x, this.getRestingY());
        super.composites[0].setOpacity(super.opacity);
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
        super.mode = -1;
        this.checkModeSwitch();
        this.showOverlay = -1;
        this.checkOverlaySwitch();
        if (super.renderStyle == 1) {
            this.styleYOffset = 1;
        }
        else {
            this.styleYOffset = 0;
        }
    }

    private int getRestingY() {
        return this.y + (Theme.isEnabled() && this.renderStyle != 1 ? THEME_Y_OFFSET : 0);
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.overlayTextElement1 != null) {
            hWGManager.destroyDrawable(this.overlayTextElement1);
            this.overlayTextElement1 = null;
        }
        if (this.overlayTextElement2 != null) {
            hWGManager.destroyDrawable(this.overlayTextElement2);
            this.overlayTextElement2 = null;
        }
        this.propagateDisconnecting();
    }

    private void initializePaths() {
        if (centerPartPath == null) {
            centerPartCmds = new byte[]{2, 8, 18, 6, 18, 8};
            centerPartPoly = new float[15];
            centerPartPath = new Path(6, 15);
            centerPartPath.append(centerPartCmds, centerPartPoly);
        }
        if (centerPartSDSPath == null) {
            centerPartSDSPoly = new float[15];
            centerPartSDSPath = new Path(6, 15);
            centerPartSDSPath.append(centerPartCmds, centerPartSDSPoly);
        }
        if (centerPartMapPath == null) {
            centerPartMapCmds = new byte[]{2, 8, 18, 6, 18, 8, 18, 6, 18};
            centerPartMapPoly = new float[26];
            centerPartMapPath = new Path(9, 26);
            centerPartMapPath.append(centerPartMapCmds, centerPartMapPoly);
        }
    }

    public void add(AbstractWidget abstractWidget, int n) {
        switch (n) {
            case 1: {
                if (this.clockCell != null) {
                    this.remove(this.clockCell);
                }
                if (abstractWidget != null) {
                    this.clockCell = (ClockCellWidget)abstractWidget;
                    super.add(this.clockCell);
                    break;
                }
                this.clockCell = null;
                break;
            }
            case 2: {
                if (this.signalStrengthCell != null) {
                    this.remove(this.signalStrengthCell);
                }
                if (abstractWidget != null) {
                    this.signalStrengthCell = (ChoiceImageCellWidget)abstractWidget;
                    this.signalStrengthCell.setWidthBehaviour(true);
                    super.add(this.signalStrengthCell);
                    break;
                }
                this.signalStrengthCell = null;
                break;
            }
            case 10: {
                if (this.phoneStatusCell != null) {
                    this.remove(this.phoneStatusCell);
                }
                if (abstractWidget != null) {
                    this.phoneStatusCell = (ChoiceImageCellWidget)abstractWidget;
                    this.phoneStatusCell.setWidthBehaviour(true);
                    super.add(this.phoneStatusCell);
                    break;
                }
                this.phoneStatusCell = null;
                break;
            }
            case 5: {
                if (this.audioMuteCell != null) {
                    this.remove(this.audioMuteCell);
                }
                if (abstractWidget != null) {
                    this.audioMuteCell = (ChoiceImageCellWidget)abstractWidget;
                    this.audioMuteCell.setWidthBehaviour(true);
                    super.add(this.audioMuteCell);
                    break;
                }
                this.audioMuteCell = null;
                break;
            }
            case 6: {
                if (this.phoneMuteCell != null) {
                    this.remove(this.phoneMuteCell);
                }
                if (abstractWidget != null) {
                    this.phoneMuteCell = (ChoiceImageCellWidget)abstractWidget;
                    this.phoneMuteCell.setWidthBehaviour(true);
                    super.add(this.phoneMuteCell);
                    break;
                }
                this.phoneMuteCell = null;
                break;
            }
            case 3: {
                if (this.bluetoothCell != null) {
                    this.remove(this.bluetoothCell);
                }
                if (abstractWidget != null) {
                    this.bluetoothCell = (ChoiceImageCellWidget)abstractWidget;
                    this.bluetoothCell.setWidthBehaviour(true);
                    super.add(this.bluetoothCell);
                    break;
                }
                this.bluetoothCell = null;
                break;
            }
            case 4: {
                if (this.smsStatusCell != null) {
                    this.remove(this.smsStatusCell);
                }
                if (abstractWidget != null) {
                    this.smsStatusCell = (ChoiceImageCellWidget)abstractWidget;
                    this.smsStatusCell.setWidthBehaviour(true);
                    super.add(this.smsStatusCell);
                    break;
                }
                this.smsStatusCell = null;
                break;
            }
            case 9: {
                if (this.missedCallsCell != null) {
                    this.remove(this.missedCallsCell);
                }
                if (abstractWidget != null) {
                    this.missedCallsCell = (ChoiceImageCellWidget)abstractWidget;
                    this.missedCallsCell.setWidthBehaviour(true);
                    super.add(this.missedCallsCell);
                    break;
                }
                this.missedCallsCell = null;
                break;
            }
            case 30: {
                if (this.dabStatusCell != null) {
                    this.remove(this.dabStatusCell);
                }
                if (abstractWidget != null) {
                    this.dabStatusCell = (LabelCellWidget)abstractWidget;
                    super.add(this.dabStatusCell);
                    break;
                }
                this.dabStatusCell = null;
                break;
            }
            case 11: {
                this.sdsContainerCell = this.addCellToContainer(this.sdsContainerCell, abstractWidget, n);
                if (this.sdsRecognizerHeadCell != null) {
                    this.sdsContainerCell.remove(this.sdsRecognizerHeadCell);
                }
                if (abstractWidget != null) {
                    this.sdsRecognizerHeadCell = (ImageCellWidget)abstractWidget;
                    break;
                }
                this.sdsRecognizerHeadCell = null;
                break;
            }
            case 12: {
                this.sdsContainerCell = this.addCellToContainer(this.sdsContainerCell, abstractWidget, n);
                if (this.sdsRecognizerTextCell != null) {
                    this.sdsContainerCell.remove(this.sdsRecognizerTextCell);
                }
                if (abstractWidget != null) {
                    this.sdsRecognizerTextCell = (ChoiceLabelCellWidget)abstractWidget;
                    break;
                }
                this.sdsRecognizerTextCell = null;
                break;
            }
            case 14: {
                if (this.temperatureCell != null) {
                    this.remove(this.temperatureCell);
                }
                if (abstractWidget != null) {
                    this.temperatureCell = (LabelCellWidget)abstractWidget;
                    super.add(this.temperatureCell);
                    break;
                }
                this.temperatureCell = null;
                break;
            }
            case 15: {
                if (this.taIconCell != null) {
                    this.remove(this.taIconCell);
                }
                if (abstractWidget != null) {
                    this.taIconCell = (ImageCellWidget)abstractWidget;
                    int n2 = SysConst.getSysConst(30);
                    if (n2 == 3 || n2 == 4) {
                        this.taIconCell.setValue(0);
                    } else {
                        this.taIconCell.setValue(1);
                    }
                    super.add(this.taIconCell);
                    break;
                }
                this.taIconCell = null;
                break;
            }
            case 16: {
                if (this.taTextCell != null) {
                    this.remove(this.taTextCell);
                }
                if (abstractWidget != null) {
                    this.taTextCell = (ChoiceLabelCellWidget)abstractWidget;
                    this.taTextCell.setWidthBehaviour(true);
                    super.add(this.taTextCell);
                    break;
                }
                this.taTextCell = null;
                break;
            }
            case 17: {
                if (this.taAbortTextCell != null) {
                    this.remove(this.taAbortTextCell);
                }
                if (abstractWidget != null) {
                    this.taAbortTextCell = (LabelCellWidget)abstractWidget;
                    super.add(this.taAbortTextCell);
                    break;
                }
                this.taAbortTextCell = null;
                break;
            }
            case 18: {
                if (this.instructionTextCell != null) {
                    this.remove(this.instructionTextCell);
                }
                if (abstractWidget != null) {
                    this.instructionTextCell = (ChoiceLabelCellWidget)abstractWidget;
                    super.add(this.instructionTextCell);
                    break;
                }
                this.instructionTextCell = null;
                break;
            }
            case 19: {
                if (this.etcStatusCell != null) {
                    this.remove(this.etcStatusCell);
                }
                if (abstractWidget != null) {
                    this.etcStatusCell = (ChoiceImageCellWidget)abstractWidget;
                    this.etcStatusCell.setWidthBehaviour(true);
                    super.add(this.etcStatusCell);
                    break;
                }
                this.etcStatusCell = null;
                break;
            }
            default: {
                statusbarLogCh.log(100000, "StatusBarWidgetEvolution#add unknown cell type", (long)n);
            }
        }
    }

    private ContainerCellWidget addCellToContainer(ContainerCellWidget containerCellWidget, AbstractWidget abstractWidget, int n) {
        if (containerCellWidget == null) {
            containerCellWidget = new ContainerCellWidget(0, 0, this.width, this.height);
            containerCellWidget.setAlignment(2, 0, 0, -1);
            super.add(containerCellWidget);
        }
        if (abstractWidget != null) {
            containerCellWidget.add(abstractWidget);
        }
        return containerCellWidget;
    }

    public void render(RedrawContext redrawContext) {
        if (!this.rootCompositeAdded) {
            this.terminal.getHWGManager().addDrawable(this.composites[0], 40, this.terminal.getRedrawContext().getCompositeID());
            this.rootCompositeAdded = true;
        }
        switch (this.mode) {
            case 0: {
                this.renderModeStandard(redrawContext);
                break;
            }
            case 3: {
                this.renderModeInstructionText(redrawContext);
                break;
            }
            case 6: {
                this.renderModeSDS(redrawContext);
                break;
            }
            default: {
                statusbarLogCh.log(10000, "StatusBarWidgetEvolution#render unknown mode: %1 - nothing is rendered", (long)this.mode);
            }
        }
        if (this.compositeDirty[12]) {
            switch (this.showOverlay) {
                case -1: {
                    if (this.composites[12] != null) {
                        this.composites[12].clearDrawables();
                    }
                    break;
                }
                case 1: {
                    this.renderOverlayTA(redrawContext);
                    break;
                }
                case 2: {
                    this.renderOverlaySDSHelp(redrawContext);
                    break;
                }
                default: {
                    statusbarLogCh.log(10000, "StatusBarWidgetEvolution#render unknown overlay mode: %1 - no overlay is rendered", (long)this.showOverlay);
                }
            }
        }
    }

    private void renderModeStandard(RedrawContext redrawContext) {
        if (this.composites[1] == null) {
            this.composites[0].clearDrawables();
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[1] = hWGManager.getComposite(this.width, this.height);
            this.composites[0].addDrawable(this.composites[1], 40);
            this.composites[1].setPosition(0, 0);
        }
        if (this.composites[8] != null) {
            this.composites[8].clearDrawables();
        }
        if (this.clockCell != null && this.signalStrengthCell != null && this.phoneStatusCell != null && this.temperatureCell != null) {
            if (this.compositeDirty[2]) {
                this.renderClock();
            }
            if (this.compositeDirty[3]) {
                this.renderPhoneSignal();
            }
            if (this.compositeDirty[10]) {
                if (this.temperatureCell.isVisible()) {
                    this.renderTemperature();
                } else {
                    if (this.composites[10] != null) {
                        this.composites[10].clearDrawables();
                    }
                    this.temperatureCellWidth = 0;
                }
            }
            if (this.etcStatusCell != null && this.checkVisibilityOfCell(this.etcStatusCell) && this.compositeDirty[13]) {
                this.renderETCStatus();
            }
            if (this.compositeDirty[6]) {
                this.centerFrameContentWidth = 4;
                this.centerFrameContentWidth += this.clockCell.getContentWidth() + 4;
                boolean bl = this.isPhoneActive();
                if (!bl && this.checkVisibilityOfCell(this.phoneStatusCell) || bl && this.checkVisibilityOfCell(this.signalStrengthCell)) {
                    this.centerFrameContentWidth += 56;
                }
                if (this.temperatureCellWidth > 0) {
                    this.centerFrameContentWidth += this.temperatureCellWidth + 7 + 3;
                }
                if (this.etcStatusCell != null && this.checkVisibilityOfCell(this.etcStatusCell)) {
                    this.centerFrameContentWidth += this.etcCellWidth + 3;
                }
                this.renderCenterFrameTexture(redrawContext);
            }
            int n = (int)((float)this.width / 2.0f - (float)this.centerFrameContentWidth / 2.0f + 0.5f);
            this.rightEdge = n + 2;
            if (this.composites[13] != null) {
                this.composites[13].setPosition(this.rightEdge, this.styleYOffset);
                if (this.etcStatusCell != null && this.checkVisibilityOfCell(this.etcStatusCell)) {
                    this.rightEdge += this.etcCellWidth + 3;
                }
            }
            if (this.composites[10] != null) {
                this.composites[10].setPosition(this.rightEdge, this.styleYOffset);
                if (this.temperatureCellWidth > 0) {
                    this.rightEdge += this.temperatureCellWidth + 7 + 3;
                }
            }
            if (this.composites[2] != null) {
                this.composites[2].setPosition(this.rightEdge, this.styleYOffset);
                this.rightEdge += this.clockCellWidth + 4 + 3;
            }
            if (this.composites[3] != null) {
                this.composites[3].setPosition(this.rightEdge, this.styleYOffset);
            }
            centerFrameTexture.setPosition(n, 0);
            this.leftEdge = n;
            this.rightEdge = n + centerFrameTexture.getWidth() + 1;
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#render cell missing - configuration error - render errors may occur clockCell: %1 signalStrengthCell: %2 phoneStatusCell: %3 temperatureCell: %4", (Object)this.clockCell, (Object)this.signalStrengthCell, (Object)this.phoneStatusCell, (Object)this.temperatureCell);
        }
        if (this.audioMuteCell != null && this.phoneMuteCell != null) {
            if (this.compositeDirty[4]) {
                this.renderMute();
            }
            if ((this.checkVisibilityOfCell(this.audioMuteCell) || this.checkVisibilityOfCell(this.phoneMuteCell)) && this.composites[4] != null) {
                this.composites[4].setPosition(this.leftEdge - 35 + 6, 0);
                this.leftEdge -= 41;
            }
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#render cell missing - configuration errer - render errors may occur audioMuteCell: %1 phoneMuteCell: %2", (Object)this.audioMuteCell, (Object)this.phoneMuteCell);
        }
        if (this.bluetoothCell != null && this.smsStatusCell != null && this.missedCallsCell != null) {
            if (this.compositeDirty[5]) {
                this.renderBluetooth();
            }
            if (this.composites[5] != null && (this.checkVisibilityOfCell(this.bluetoothCell) || this.checkVisibilityOfCell(this.smsStatusCell) || this.checkVisibilityOfCell(this.missedCallsCell))) {
                this.composites[5].setPosition(this.rightEdge - 8, 0);
                this.rightEdge += 19;
            }
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#render cell missing - configuration errer - render errors may occur bluetoothCell: %1 smsStatusCell: %2 missedCallsCell: %3", (Object)this.bluetoothCell, (Object)this.smsStatusCell, (Object)this.missedCallsCell);
        }
        if (this.dabStatusCell != null) {
            if (this.compositeDirty[7] || this.composites[7] == null) {
                this.renderDAB();
            }
            this.composites[7].setPosition(this.rightEdge, 0);
            this.rightEdge += 100;
        }
    }

    private void renderClock() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        this.clockCellWidth = this.clockCell.getContentWidth();
        if (this.clockCellWidth > 0) {
            if (this.composites[2] == null) {
                this.composites[2] = hWGManager.getComposite(this.clockCellWidth, this.height);
                this.composites[1].addDrawable(this.composites[2], 0);
                this.clockCell.setBounds(0, 0, this.clockCellWidth, this.height);
            }
            this.composites[2].clearDrawables();
            if (this.composites[2].getWidth() < this.clockCellWidth) {
                this.composites[1].removeDrawable(this.composites[2]);
                hWGManager.destroyDrawable(this.composites[2]);
                this.composites[2] = hWGManager.getComposite(this.clockCellWidth, this.height);
                this.composites[1].addDrawable(this.composites[2], 0);
                this.clockCell.setBounds(0, 0, this.clockCellWidth, this.height);
            }
            this.clockCell.setStandardComposite(this.composites, this.compositeDirty, 2);
            this.clockCell.setAlignment(3, 0, 0, -1);
            this.clockCell.setHighlighted(true);
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#renderClock clockCell couldn't be initialized, because width of clock cell is: %1", (long)this.clockCellWidth);
        }
    }

    private void renderPhoneSignal() {
        if (this.composites[3] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[3] = hWGManager.getComposite(53, this.height);
            this.composites[1].addDrawable(this.composites[3], 40);
        }
        this.composites[3].clearDrawables();
        boolean bl = this.isPhoneActive();
        if (this.checkVisibilityOfCell(this.phoneStatusCell) && !bl) {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#renderPhoneSignal phoneStatusCell is onScreen: true, signalStrength cell is onScreen: false");
            this.phoneStatusCell.setOnScreen(true);
            this.signalStrengthCell.setOnScreen(false);
            this.phoneStatusCell.setStandardComposite(this.composites, this.compositeDirty, 3);
            this.phoneStatusCell.setBounds(0, 0, 53, this.height);
        } else {
            boolean bl2 = bl && this.checkVisibilityOfCell(this.signalStrengthCell);
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#renderPhoneSignal phoneStatusCell is onScreen: false, signalStrength cell is onScreen: %1", bl2);
            this.phoneStatusCell.setOnScreen(false);
            this.signalStrengthCell.setOnScreen(bl2);
            this.signalStrengthCell.setStandardComposite(this.composites, this.compositeDirty, 3);
            this.signalStrengthCell.setBounds(0, 0, 53, this.height);
        }
    }

    private boolean isPhoneActive() {
        int n = this.phoneStatusCell.getValue();
        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#isPhoneActive phoneStatusCell value: %1", (long)n);
        return n == 5;
    }

    private void renderTemperature() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        this.temperatureCellWidth = this.temperatureCell.getContentWidth();
        if (this.temperatureCellWidth > 0) {
            this.temperatureCellWidth += 5;
            if (this.composites[10] == null) {
                this.composites[10] = hWGManager.getComposite(this.temperatureCellWidth, this.height);
                this.composites[1].addDrawable(this.composites[10], 0);
                this.temperatureCell.setBounds(0, 0, this.temperatureCellWidth, this.height);
            }
            this.composites[10].clearDrawables();
            if (this.composites[10].getWidth() < this.temperatureCellWidth) {
                this.composites[1].removeDrawable(this.composites[10]);
                hWGManager.destroyDrawable(this.composites[10]);
                this.composites[10] = hWGManager.getComposite(this.temperatureCellWidth, this.height);
                this.composites[1].addDrawable(this.composites[10], 0);
            }
            this.temperatureCell.setBounds(0, 0, this.temperatureCellWidth, this.height);
            this.temperatureCell.setStandardComposite(this.composites, this.compositeDirty, 10);
            this.temperatureCell.setAlignment(3, 0, 0, -1);
            this.temperatureCell.setHighlighted(true);
        } else {
            statusbarLogCh.log(100000, "StatusBarWidgetEvolution#renderTemperature temperatureCell couldn't be initialized, because width of temperatureCell is: %1", (long)this.temperatureCellWidth);
        }
    }

    private void renderETCStatus() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        this.etcCellWidth = this.etcStatusCell.getContentWidth();
        if (this.etcCellWidth > 1) {
            if (this.composites[13] == null) {
                this.composites[13] = hWGManager.getComposite(this.etcCellWidth, this.height);
                this.composites[1].addDrawable(this.composites[13], 0);
                this.etcStatusCell.setBounds(0, 0, this.etcCellWidth, this.height);
            }
            this.composites[13].clearDrawables();
            if (this.composites[13].getWidth() < this.etcCellWidth) {
                this.composites[1].removeDrawable(this.composites[13]);
                hWGManager.destroyDrawable(this.composites[13]);
                this.composites[13] = hWGManager.getComposite(this.etcCellWidth, this.height);
                this.composites[1].addDrawable(this.composites[13], 0);
                this.etcStatusCell.setBounds(0, 0, this.etcCellWidth, this.height);
            }
            this.etcStatusCell.setStandardComposite(this.composites, this.compositeDirty, 13);
            this.etcStatusCell.setAlignment(3, 0, 0, -1);
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#renderETCStatus etcCell couldn't be initialized, because width of etc cell is: %1", (long)this.etcCellWidth);
        }
    }

    private void renderCenterFrameTexture(RedrawContext redrawContext) {
        if (centerFrameTexture == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            centerFrameTexture = hWGManager.getBitmap(3, this.centerFrameContentWidth, this.height);
            if (this.renderStyle == 1) {
                this.renderFrameMapTexture(redrawContext);
            } else {
                this.renderFrameTexture(redrawContext);
            }
        } else if (centerFrameTexture.getWidth() != this.centerFrameContentWidth || this.checkStyleChange()) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[1].removeDrawable(centerFrameTexture);
            hWGManager.destroyDrawable(centerFrameTexture);
            centerFrameTexture = hWGManager.getBitmap(3, this.centerFrameContentWidth, this.height);
            if (this.renderStyle == 1) {
                this.renderFrameMapTexture(redrawContext);
            } else {
                this.renderFrameTexture(redrawContext);
            }
        }
        centerFrameTexture.setModulateColor(redrawContext.getColor(1));
        this.composites[1].addDrawable(centerFrameTexture, 50);
    }

    private void renderFrameTexture(final RedrawContext redrawContext) {
        StatusBarWidgetEvolution.renderedStyle = 0;
        StatusBarWidgetEvolution.centerPartPoly[0] = 1.0f;
        StatusBarWidgetEvolution.centerPartPoly[1] = 0.0f;
        StatusBarWidgetEvolution.centerPartPoly[2] = 27.0f;
        StatusBarWidgetEvolution.centerPartPoly[3] = 5.5f;
        StatusBarWidgetEvolution.centerPartPoly[4] = 5.5f;
        StatusBarWidgetEvolution.centerPartPoly[5] = 90.0f;
        StatusBarWidgetEvolution.centerPartPoly[6] = 6.5f;
        StatusBarWidgetEvolution.centerPartPoly[7] = 32.0f;
        StatusBarWidgetEvolution.centerPartPoly[8] = this.centerFrameContentWidth - 6.5f;
        StatusBarWidgetEvolution.centerPartPoly[9] = 5.5f;
        StatusBarWidgetEvolution.centerPartPoly[10] = 5.5f;
        StatusBarWidgetEvolution.centerPartPoly[11] = 90.0f;
        StatusBarWidgetEvolution.centerPartPoly[12] = this.centerFrameContentWidth - 1.0f;
        StatusBarWidgetEvolution.centerPartPoly[13] = 27.0f;
        StatusBarWidgetEvolution.centerPartPoly[14] = 0.0f;
        StatusBarWidgetEvolution.centerPartPath.clear();
        StatusBarWidgetEvolution.centerPartPath.append(StatusBarWidgetEvolution.centerPartCmds, StatusBarWidgetEvolution.centerPartPoly);
        int n = 2;
        if (super.etcStatusCell != null && this.checkVisibilityOfCell(super.etcStatusCell)) {
            n += this.etcCellWidth;
            this.appendSpacerPath(n);
            n += 3;
        }
        if (this.temperatureCellWidth > 0) {
            n += this.temperatureCellWidth + 7;
            this.appendSpacerPath(n);
            n += 3;
        }
        if (this.checkVisibilityOfCell(super.phoneStatusCell)) {
            n = n + (this.clockCellWidth + 4);
            this.appendSpacerPath(n);
            n += 3;
        }
        final Graphics2D instance = Graphics2D.getInstance();
        instance.bindTarget(StatusBarWidgetEvolution.centerFrameTexture);
        instance.clear(0);
        if (!Theme.isEnabled()) {
            instance.setStroke(RedrawContext.whitePaint);
            instance.setStrokeWidth(2.0f);
            instance.setFill(RedrawContext.PAINT_SHADE);
            instance.fillAndStrokePath(StatusBarWidgetEvolution.centerPartPath);
        }
        instance.releaseTarget();
    }

    private void appendSpacerPath(int n) {
        centerPartPath.appendLine(n + 1, 0.0f, n + 1, 32.0f);
        centerPartPath.appendLine(n + 2, 0.0f, n + 2, 32.0f);
    }

    private void renderFrameMapTexture(RedrawContext redrawContext) {
        renderedStyle = 1;
        StatusBarWidgetEvolution.centerPartMapPoly[0] = 1.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[1] = 5.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[2] = 29.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[3] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[4] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[5] = 90.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[6] = 6.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[7] = 34.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[8] = (float)this.centerFrameContentWidth - 6.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[9] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[10] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[11] = 90.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[12] = (float)this.centerFrameContentWidth - 1.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[13] = 29.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[14] = 5.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[15] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[16] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[17] = 90.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[18] = (float)this.centerFrameContentWidth - 6.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[19] = 1.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[20] = 6.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[21] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[22] = 5.5f;
        StatusBarWidgetEvolution.centerPartMapPoly[23] = 90.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[24] = 1.0f;
        StatusBarWidgetEvolution.centerPartMapPoly[25] = 5.0f;
        centerPartMapPath.clear();
        centerPartMapPath.append(centerPartMapCmds, centerPartMapPoly);
        int n = 0;
        if (this.temperatureCellWidth > 0) {
            centerPartMapPath.appendLine(this.temperatureCellWidth + 7, 0.0f, this.temperatureCellWidth + 7, 32.0f);
            centerPartMapPath.appendLine(this.temperatureCellWidth + 7 + 1, 0.0f, this.temperatureCellWidth + 7 + 1, 32.0f);
            n = this.temperatureCellWidth + 7;
        }
        if (this.checkVisibilityOfCell(this.phoneStatusCell)) {
            centerPartMapPath.appendLine(n + this.clockCellWidth + 4, 0.0f, n + this.clockCellWidth + 4, 32.0f);
            centerPartMapPath.appendLine(n + this.clockCellWidth + 4 + 1, 0.0f, n + this.clockCellWidth + 4 + 1, 32.0f);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(centerFrameTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(2.0f);
        graphics2D.setFill(RedrawContext.PAINT_SHADE);
        graphics2D.fillAndStrokePath(centerPartMapPath);
        graphics2D.releaseTarget();
    }

    private void renderMute() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[4] == null) {
            this.composites[4] = hWGManager.getComposite(35, this.height);
            this.composites[1].addDrawable(this.composites[4], 0);
        }
        this.composites[4].clearDrawables();
        boolean bl = this.checkVisibilityOfCell(this.phoneMuteCell);
        if (bl) {
            this.phoneMuteCell.setOnScreen(true);
            this.audioMuteCell.setOnScreen(false);
            this.phoneMuteCell.setBounds(0, 0, 35, this.height);
            this.phoneMuteCell.setStandardComposite(this.composites, this.compositeDirty, 4);
        } else {
            this.phoneMuteCell.setOnScreen(false);
            this.audioMuteCell.setOnScreen(this.checkVisibilityOfCell(this.audioMuteCell));
            this.audioMuteCell.setBounds(0, 0, 35, this.height);
            this.audioMuteCell.setStandardComposite(this.composites, this.compositeDirty, 4);
        }
    }

    private boolean checkVisibilityOfCell(ChoiceImageCellWidget choiceImageCellWidget) {
        return choiceImageCellWidget.getValue() != 0;
    }

    private void renderBluetooth() {
        if (this.composites[5] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[5] = hWGManager.getComposite(27, this.height);
            this.composites[1].addDrawable(this.composites[5], 40);
        }
        this.composites[5].clearDrawables();
        if (this.checkVisibilityOfCell(this.missedCallsCell)) {
            this.missedCallsCell.setOnScreen(true);
            this.smsStatusCell.setOnScreen(false);
            this.bluetoothCell.setOnScreen(false);
            this.setBluetoothCellBounds(this.missedCallsCell);
        } else {
            this.missedCallsCell.setOnScreen(false);
            if (this.checkVisibilityOfCell(this.smsStatusCell)) {
                this.smsStatusCell.setOnScreen(true);
                this.bluetoothCell.setOnScreen(false);
                this.setBluetoothCellBounds(this.smsStatusCell);
            } else {
                this.smsStatusCell.setOnScreen(false);
                this.bluetoothCell.setOnScreen(this.checkVisibilityOfCell(this.bluetoothCell));
                this.setBluetoothCellBounds(this.bluetoothCell);
            }
        }
    }

    private void setBluetoothCellBounds(AbstractCellWidget abstractCellWidget) {
        abstractCellWidget.setBounds(0, 0, 27, this.height);
        abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, 5);
    }

    private void renderDAB() {
        if (this.composites[7] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[7] = hWGManager.getComposite(100, this.height);
            this.composites[1].addDrawable(this.composites[7], 40);
        }
        this.composites[7].clearDrawables();
        this.dabStatusCell.setBounds(0, 0, 100, this.height);
        this.dabStatusCell.setStandardComposite(this.composites, this.compositeDirty, 7);
    }

    private void renderModeInstructionText(RedrawContext redrawContext) {
        if (this.composites[11] == null) {
            this.composites[0].clearDrawables();
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[11] = hWGManager.getComposite(this.width, this.height);
            this.composites[0].addDrawable(this.composites[11], 40);
            this.composites[11].setPosition(0, 0);
        }
        if (this.compositeDirty[11] && this.instructionTextCell != null) {
            this.composites[11].clearDrawables();
            this.instructionTextCell.setOnScreen(true);
            this.instructionTextCell.setBounds(0, 0, this.width, this.height);
            this.instructionTextCell.setStandardComposite(this.composites, this.compositeDirty, 11);
        } else {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#renderModeInstructionText compositeDirty: %1 cell configuration instructionTextCell: %2", this.compositeDirty[11], (Object)this.instructionTextCell);
        }
    }

    private void renderModeSDS(RedrawContext redrawContext) {
        if (this.composites[8] == null) {
            this.composites[0].clearDrawables();
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[8] = hWGManager.getComposite(this.width, this.height);
            this.composites[0].addDrawable(this.composites[8], 40);
            this.composites[8].setPosition(0, 0);
        }
        if (this.compositeDirty[8] && this.sdsRecognizerHeadCell != null && this.sdsRecognizerTextCell != null) {
            this.composites[8].clearDrawables();
            this.sdsRecognizerHeadCell.setOnScreen(true);
            if (this.sdsRecognizerTextCell.getValue() < 4) {
                if (this.sdsRecognizerTextCell.getValue() == 2) {
                    this.sdsRecognizerTextCell.setOnScreen(false);
                } else {
                    this.sdsRecognizerTextCell.setOnScreen(true);
                }
            } else {
                this.sdsRecognizerTextCell.setOnScreen(false);
            }
            this.sdsContainerCell.setStandardComposite(this.composites, this.compositeDirty, 8);
            if (this.compositeDirty[9]) {
                this.centerSDSFrameContentWidth = this.sdsContainerCell.getContentWidth() + 6;
                if (this.centerSDSFrameContentWidth < 250) {
                    this.centerSDSFrameContentWidth = 250;
                }
                if (centerSDSFrameTexture == null) {
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    centerSDSFrameTexture = hWGManager.getBitmap(3, this.centerSDSFrameContentWidth, this.height);
                    this.renderSDSCenterFrameTexture(redrawContext);
                } else if (centerSDSFrameTexture.getWidth() < this.centerSDSFrameContentWidth) {
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    this.composites[8].removeDrawable(centerSDSFrameTexture);
                    hWGManager.destroyDrawable(centerSDSFrameTexture);
                    centerSDSFrameTexture = hWGManager.getBitmap(3, this.centerSDSFrameContentWidth, this.height);
                    this.renderSDSCenterFrameTexture(redrawContext);
                }
                this.composites[8].addDrawable(centerSDSFrameTexture, 41);
                centerSDSFrameTexture.setModulateColor(redrawContext.getAccent());
                int n = this.width / 2 - this.centerSDSFrameContentWidth / 2;
                this.sdsContainerCell.setBounds(0, 0, this.centerSDSFrameContentWidth, this.height);
                this.sdsContainerCell.setLeftPosition(n);
                centerSDSFrameTexture.setPosition(n, 0);
            }
        } else {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#renderModeSDS compositeDirty: %1 cell configuration sdsRecognizerHeadCell: %2 sdsRecognizerTextCell: %3 ", this.compositeDirty[8], (Object)this.sdsRecognizerHeadCell, (Object)this.sdsRecognizerTextCell);
        }
    }

    private void renderSDSCenterFrameTexture(RedrawContext redrawContext) {
        StatusBarWidgetEvolution.centerPartSDSPoly[0] = 1.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[1] = 0.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[2] = 27.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[3] = 5.5f;
        StatusBarWidgetEvolution.centerPartSDSPoly[4] = 5.5f;
        StatusBarWidgetEvolution.centerPartSDSPoly[5] = 90.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[6] = 6.5f;
        StatusBarWidgetEvolution.centerPartSDSPoly[7] = 32.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[8] = (float)this.centerSDSFrameContentWidth - 6.5f;
        StatusBarWidgetEvolution.centerPartSDSPoly[9] = 5.5f;
        StatusBarWidgetEvolution.centerPartSDSPoly[10] = 5.5f;
        StatusBarWidgetEvolution.centerPartSDSPoly[11] = 90.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[12] = (float)this.centerSDSFrameContentWidth - 1.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[13] = 27.0f;
        StatusBarWidgetEvolution.centerPartSDSPoly[14] = 0.0f;
        centerPartSDSPath.clear();
        centerPartSDSPath.append(centerPartCmds, centerPartSDSPoly);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(centerSDSFrameTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(2.0f);
        graphics2D.fillAndStrokePath(centerPartSDSPath);
        graphics2D.releaseTarget();
    }

    protected void setMode(final int mode) {
        StatusBarWidgetEvolution.statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#setMode switch to mode: %1", mode);
        super.setMode(mode);
        try {
            if (super.composites[0] != null) {
                switch (mode) {
                    case 0: {
                        if (super.composites[1] != null) {
                            super.composites[0].clearDrawables();
                            super.composites[0].addDrawable(super.composites[1], 40);
                        }
                        this.setCompositeDirty(2);
                        this.setCompositeDirty(6);
                        this.setCompositeDirty(3);
                        this.setCompositeDirty(10);
                        this.setCompositeDirty(13);
                        super.temperatureCell.setInvalid(true);
                        super.clockCell.setInvalid(true);
                        super.signalStrengthCell.setInvalid(true);
                        super.phoneStatusCell.setInvalid(true);
                        this.setCompositeDirty(5);
                        super.bluetoothCell.setInvalid(true);
                        super.smsStatusCell.setInvalid(true);
                        super.missedCallsCell.setInvalid(true);
                        this.setCompositeDirty(4);
                        super.audioMuteCell.setInvalid(true);
                        super.phoneMuteCell.setInvalid(true);
                        if (super.etcStatusCell != null) {
                            super.etcStatusCell.setInvalid(true);
                        }
                        if (super.dabStatusCell != null) {
                            this.setCompositeDirty(7);
                            super.dabStatusCell.setInvalid(true);
                            break;
                        }
                        break;
                    }
                    case 3: {
                        if (super.composites[11] != null) {
                            super.composites[0].clearDrawables();
                            super.composites[0].addDrawable(super.composites[11], 40);
                        }
                        this.setCompositeDirty(11);
                        super.instructionTextCell.setInvalid(true);
                        break;
                    }
                    case 6: {
                        if (super.composites[8] != null) {
                            super.composites[0].clearDrawables();
                            super.composites[0].addDrawable(super.composites[8], 40);
                        }
                        this.setCompositeDirty(8);
                        this.setCompositeDirty(9);
                        if (this.sdsContainerCell != null) {
                            this.sdsContainerCell.setInvalid(true);
                            break;
                        }
                        break;
                    }
                    default: {
                        StatusBarWidgetEvolution.statusbarLogCh.log(10000, "StatusBarWidgetEvolution#setMode unknown mode: %1 switch to standard mode", mode);
                        super.setMode(0);
                        break;
                    }
                }
            }
        }
        catch (final NullPointerException ex) {
            StatusBarWidgetEvolution.statusbarLogCh.log(10000, "StatusBarWidgetEvolution#setMode configuration error - try to set mode: %4 - cell missing clockCell: %1, signalStrengthCell: %2, phoneStatusCell: %3 ", super.clockCell, super.signalStrengthCell, super.phoneStatusCell, mode);
            StatusBarWidgetEvolution.statusbarLogCh.log(10000, "    audioMuteCell:%1, phoneMuteCell: %2, bluetoothCell: %3, smsStatusCell: %4", super.audioMuteCell, super.phoneMuteCell, super.bluetoothCell, super.smsStatusCell);
            StatusBarWidgetEvolution.statusbarLogCh.log(10000, "    missedCallsCell: %1, dabStatusCell: %2, sdsContainerCell: %3, temperatureCell: %4", super.missedCallsCell, super.dabStatusCell, this.sdsContainerCell, super.temperatureCell);
            StatusBarWidgetEvolution.statusbarLogCh.log(10000, "    instructionTextCell: %1 etcStatusCell: %2", super.instructionTextCell, super.etcStatusCell);
        }
    }

    private void renderOverlayTA(RedrawContext redrawContext) {
        Composite composite = this.getOverlayComposite(redrawContext, 146);
        composite.clearDrawables();
        Bitmap bitmap = this.getBitmap(0);
        composite.addDrawable(bitmap, 40);
        if (this.taIconCell != null && this.taTextCell != null && this.taAbortTextCell != null) {
            this.taIconCell.setOnScreen(true);
            this.taTextCell.setOnScreen(true);
            this.taAbortTextCell.setOnScreen(true);
            this.taIconCell.setStandardComposite(this.composites, this.compositeDirty, 12);
            this.taTextCell.setStandardComposite(this.composites, this.compositeDirty, 12);
            this.taAbortTextCell.setStandardComposite(this.composites, this.compositeDirty, 12);
            int n = this.taIconCell.getContentWidth();
            int n2 = this.taAbortTextCell.getContentWidth();
            int n3 = 487;
            this.taTextCell.setBounds(10, 5, n3, 30);
            this.taTextCell.setAlignment(2, 0, 0, -1);
            int n4 = 0;
            if (n2 + n > 482) {
                int n5 = 482 - n;
                this.taAbortTextCell.setBounds(10, 40, n5, 30);
                n4 = n5 + 10 + 5;
                this.taIconCell.setBounds(n4, 40, n, 30);
            } else {
                int n6 = n2 + n + 5;
                int n7 = (int)((float)(n3 - n6) / 2.0f + 0.5f) + 10;
                this.taAbortTextCell.setBounds(n7, 40, n2, 30);
                n4 = n7 + n2 + 5;
                this.taIconCell.setBounds(n4, 40, n, 30);
            }
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#renderOverlayTA cell missing - configuration error - render errors may occur taIconCell: %1 taTextCell: %2 ", (Object)this.taIconCell, (Object)this.taTextCell);
        }
    }

    private void renderOverlaySDSHelp(RedrawContext redrawContext) {
        Composite composite = this.getOverlayComposite(redrawContext, 146);
        composite.clearDrawables();
        Bitmap bitmap = this.getBitmap(1);
        composite.addDrawable(bitmap, 40);
        if (this.sdsRecognizerTextCell != null) {
            String string = "";
            if (this.sdsHelpTextIDs != null && this.sdsHelpTextIDs.length > 1 && this.screenFactory != null) {
                int n = 0;
                if (this.sdsRecognizerTextCell.getValue() == 6) {
                    n = 1;
                }
                string = this.screenFactory.getText(this.sdsHelpTextIDs[n]);
            } else {
                statusbarLogCh.log(10000, "StatusBarWidgetEvolution#renderOverlaySDSHelp screenFactory is null or no sdsHelpTextIDs configured. ScreenFactory: %1 textId: %2", (Object)this.screenFactory, (Object)this.sdsHelpTextIDs);
            }
            Font font = redrawContext.getCurrentFont();
            String[] stringArray = this.terminal.getStringUtility().wrapText(string, font, 487, 487);
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (this.overlayTextElement1 == null) {
                this.overlayTextElement1 = hWGManager.getTextElement(font, stringArray[0], -16777216);
                this.overlayTextElement1.setPosition(10, 30);
            } else {
                this.overlayTextElement1.setString(stringArray[0]);
            }
            composite.addDrawable(this.overlayTextElement1, 20);
            if (stringArray.length > 1) {
                if (this.overlayTextElement2 == null) {
                    this.overlayTextElement2 = hWGManager.getTextElement(font, "", -16777216);
                    this.overlayTextElement2.setPosition(10, 60);
                }
                this.overlayTextElement2.setString(stringArray[1]);
                composite.addDrawable(this.overlayTextElement2, 20);
            }
        } else {
            statusbarLogCh.log(10000, "StatusBarWidgetEvolution#renderOverlaySDSHelp cell missing - configuration error - render errors may occur sdsRecognizerTextCell: %1 ", (Object)this.sdsRecognizerTextCell);
        }
    }

    private Composite getOverlayComposite(RedrawContext redrawContext, int n) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[12] == null) {
            this.composites[12] = hWGManager.getComposite(512, 75);
            hWGManager.addDrawable(this.composites[12], 0, redrawContext.getCompositeID());
        }
        this.composites[12].setPosition(n, 380);
        this.composites[12].setOpacity(this.opacity);
        return this.composites[12];
    }

    public void cellChanged(AbstractCellWidget abstractCellWidget) {
        if (this.terminal == null) {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged called for cell %1, terminal is null", (Object)abstractCellWidget.getClass());
            return;
        }
        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged called by cellWidget: %1", (Object)abstractCellWidget);
        if (!this.checkModeSwitch()) {
            switch (this.mode) {
                case 0: {
                    if (abstractCellWidget == this.clockCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at clockCell called");
                        this.setCompositeDirty(2);
                        this.setCompositeDirty(6);
                        this.clockCell.setInvalid(true);
                        break;
                    }
                    if (abstractCellWidget == this.phoneStatusCell || abstractCellWidget == this.signalStrengthCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at phoneStatusCell or signalStrengthCell called");
                        this.setCompositeDirty(3);
                        this.setCompositeDirty(6);
                        this.phoneStatusCell.setInvalid(true);
                        this.signalStrengthCell.setInvalid(true);
                        break;
                    }
                    if (abstractCellWidget == this.audioMuteCell || abstractCellWidget == this.phoneMuteCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at audioMuteCell or phoneMuteCell called");
                        this.setCompositeDirty(4);
                        this.audioMuteCell.setInvalid(true);
                        this.phoneMuteCell.setInvalid(true);
                        break;
                    }
                    if (abstractCellWidget == this.bluetoothCell || abstractCellWidget == this.missedCallsCell || abstractCellWidget == this.smsStatusCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at bluetoothCell or missedCallsCell or smsStatusCell called");
                        this.setCompositeDirty(5);
                        this.bluetoothCell.setInvalid(true);
                        this.missedCallsCell.setInvalid(true);
                        this.smsStatusCell.setInvalid(true);
                        break;
                    }
                    if (abstractCellWidget == this.dabStatusCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at dabStatusCell");
                        this.setCompositeDirty(7);
                        this.dabStatusCell.setInvalid(true);
                        break;
                    }
                    if (abstractCellWidget == this.temperatureCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at temperatureCell");
                        this.setCompositeDirty(10);
                        this.setCompositeDirty(6);
                        this.temperatureCell.setInvalid(true);
                        if (this.temperatureCell.getContentWidth() != this.temperatureCellWidth) {
                            this.setCompositeDirty(6);
                        }
                        break;
                    }
                    if (abstractCellWidget == this.etcStatusCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_STANDARD at etcStatusCell called");
                        this.setCompositeDirty(13);
                        this.setCompositeDirty(6);
                        this.etcStatusCell.setInvalid(true);
                        break;
                    }
                    statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged cell: %1 changed but is not visible in current mode: %2", (Object)abstractCellWidget, (long)this.mode);
                    break;
                }
                case 3: {
                    if (abstractCellWidget == this.instructionTextCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_INSTRUCTION_TEXT at instructionTextCell called");
                        this.setCompositeDirty(11);
                        this.instructionTextCell.setInvalid(true);
                        break;
                    }
                    statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged cell: %1 changed but is not visible in current mode: %2", (Object)abstractCellWidget, (long)this.mode);
                    break;
                }
                case 6: {
                    if (abstractCellWidget == this.sdsContainerCell) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in MODE_SDS at sdsContainerCell called");
                        this.setCompositeDirty(9);
                        this.setCompositeDirty(8);
                        this.sdsContainerCell.setInvalid(true);
                        break;
                    }
                    statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged cell: %1 changed but is not visible in current mode: %2", (Object)abstractCellWidget, (long)this.mode);
                    break;
                }
                default: {
                    statusbarLogCh.log(10000, "StatusBarWidgetEvolution#cellChanged unknwon mode: %1", (long)this.mode);
                }
            }
        }
        if (!this.checkOverlaySwitch()) {
            switch (this.showOverlay) {
                case -1: {
                    break;
                }
                case 1: {
                    if (this.taTextCell != null && this.taIconCell != null && this.taAbortTextCell != null) {
                        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#cellChanged in OVERLAY_TA called");
                        this.taIconCell.setInvalid(true);
                        this.taTextCell.setInvalid(true);
                        this.taAbortTextCell.setInvalid(true);
                    }
                    this.setCompositeDirty(12);
                    break;
                }
                case 2: {
                    this.setCompositeDirty(12);
                    break;
                }
                default: {
                    statusbarLogCh.log(10000, "StatusBarWidgetEvolution#cellChanged unknwon overlay Mode: %1", (long)this.mode);
                }
            }
        }
    }

    private void setOverlay(int n) {
        statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#setOverlay called overlay: %1", (long)n);
        this.showOverlay = n;
        this.setCompositeDirty(12);
        switch (n) {
            case 1: {
                if (!(this.taTextCell == null || this.taIconCell == null || this.taAbortTextCell == null)) {
                    this.taIconCell.setInvalid(true);
                    this.taTextCell.setInvalid(true);
                    this.taAbortTextCell.setInvalid(true);
                }
                break;
            }
            case -1: 
            case 2: {
                break;
            }
            default: {
                statusbarLogCh.log(10000, "StatusBarWidgetEvolution#setOverlay unknown overlay mode: %1", (long)n);
            }
        }
    }

    private boolean checkModeSwitch() {
        int n = 0;
        if (this.sdsRecognizerTextCell != null && this.isSDSActive()) {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#checkModeSwitch switch to MODE_SDS");
            n = 6;
        } else if (this.instructionTextCell != null && this.instructionTextCell.getValue() != 0) {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#checkModeSwitch switch to MODE_INSTRUCTION_TEXT");
            n = 3;
        } else {
            statusbarLogCh.log(10000000, "StatusBarWidgetEvolution#checkModeSwitch switch to MODE_STANDARD");
        }
        if (n != this.mode) {
            this.setMode(n);
            return true;
        }
        return false;
    }

    private boolean isSDSActive() {
        int n = this.sdsRecognizerTextCell.getValue();
        return n != 0 && n != 5;
    }

    private boolean checkOverlaySwitch() {
        int n = -1;
        if (this.taTextCell != null && this.taTextCell.getValue() != 0) {
            n = 1;
        } else if (this.sdsRecognizerTextCell != null && (this.sdsRecognizerTextCell.getValue() == 6 || this.sdsRecognizerTextCell.getValue() == 7)) {
            n = 2;
        }
        if (n != this.showOverlay) {
            this.setOverlay(n);
            return true;
        }
        return false;
    }

    private boolean checkStyleChange() {
        return this.renderStyle != renderedStyle;
    }

    public void moveStatusbar(int n) {
        if (this.composites[0] != null) {
            this.composites[0].setPosition(this.x, this.getRestingY() - n);
        }
    }

    public void setOpacity(float f) {
        this.opacity = f;
        if (this.composites[0] != null) {
            this.composites[0].setOpacity(f);
        } else {
            statusbarLogCh.log(100000, "StatusBarWidgetEvolution#setOpacity opacity cannot be set at the composite, because root composite is null");
        }
        if (this.composites[12] != null) {
            this.composites[12].setOpacity(f);
        }
    }

    static {
        centerSDSFrameTexture = null;
        statusbarLogCh = Framework.getLogChannel("Fw.Widgets.Statusbar");
    }
}

