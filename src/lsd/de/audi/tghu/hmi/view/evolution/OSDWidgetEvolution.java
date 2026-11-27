/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.intercommunication.OSDConstants;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.DropShadowRenderer;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class OSDWidgetEvolution
extends AbstractWidget
implements OSDConstants {
    private static final int COMPOSITE_ROOT = 0;
    private static final int COMPOSITE_TEXTURE = 1;
    private static final int COMPOSITE_ICON_EPG = 3;
    private static final int COMPOSITE_ICON_TELETEXT = 4;
    private static final int COMPOSITE_ICON_AUDIOFORMAT = 5;
    private static final int COMPOSITE_ICON_MULTICHANNEL = 6;
    private static final int COMPOSITE_MAX = 7;
    private static final int ICON_GAP = 3;
    private static final int INDEX_ICON_EPG = 0;
    private static final int INDEX_ICON_TELETEXT = 1;
    private static final int INDEX_ICON_MONO = 2;
    private static final int INDEX_ICON_STEREO = 3;
    private static final int INDEX_ICON_SURROUND = 4;
    private static final int INDEX_ICON_SURROUND51 = 5;
    private static final int INDEX_ICON_CHANNEL = 6;
    private static final int INDEX_ICON_CH1 = 7;
    private static final int INDEX_ICON_CH2 = 8;
    private static final int INDEX_ICON_DVB_SYMBOL = 9;
    private static final int TEXT_TV_NORM_ANALOG = 0;
    private static final int TEXT_TV_NORM_DIGITAL = 1;
    private static final int TEXT_TV_NORM_TUNER = 2;
    private static final String TEXT_JP_AUDIOCHANNEL_MAIN = "MAIN";
    private static final String TEXT_JP_AUDIOCHANNEL_SUB = "SUB";
    private static final int TEXTURE_WIDTH = 764;
    private static final int TEXTURE_HEIGHT = 121;
    public static final int FONT_CONTENT = 0;
    public static final int FONT_TITLEBAR = 1;
    private static final int LEFT_BORDER_DISTANCE = 11;
    private static final int RIGHT_BORDER_DISTANCE = 10;
    private static final int HEIGHT_SINGLE_ROW = 71;
    private static final int HEIGHT_DOUBLE_ROW = 121;
    private static final int ICON_OFFSET_Y = 35;
    private static final int TITLEBAR_OFFSET_Y = 21;
    private static final int ROW1_BASELINE = 58;
    private static final int ROW2_BASELINE = 108;
    private int boxHeight = 0;
    private ListCell[] listCells = null;
    private DropShadowRenderer dropShadow;
    private Bitmap backgroundTexture = null;
    private Path titleBarPath = null;
    private Path borderPath = null;
    private static final byte[] titleBarCmds = new byte[]{2, 20, 6, 20, 8, 18, 6, 18, 8};
    private static final byte[] borderCmds = new byte[]{2, 8, 18, 6, 18, 8, 18, 6, 18};
    private float[] titleBarCoordinates;
    private float[] borderCoordinates;
    private int renderStyle = 0;
    private String channelName = "";
    private String programName = "";
    private String playTime = "";
    private String senderInformation = "";
    private boolean dvb = false;
    private boolean epgAvailable = false;
    private boolean teletextAvailable = false;
    private int audioChannelSetting = -1;
    private int audioChannelSettingJP = -1;
    private int multiChannelSetting = -1;
    private int contentGroup = -1;
    private TextElement timeTextElement = null;
    private TextElement channelNameTextElement = null;
    private TextElement programNameTextElement = null;
    private TextElement senderInformationTextElement = null;
    private TextElement tvNormTextElement = null;
    private TextElement contentGroupTextElement = null;
    private TextElement audioChannelSettingJPTextElement = null;
    private int leftIconBorder = 0;
    private int[] textIDs;
    private int[] contentGroupTextIDs;

    public OSDWidgetEvolution() {
    }

    public OSDWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 7;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.model != null) {
            this.initializeCells();
        }
        this.initializePaths();
        this.updateValues();
        this.setCompositesDirty(true);
    }

    private void initializeCells() {
        int n = ((ListModelGUI)((Object)this.model)).getMaxColumns();
        if (this.listCells == null || n != this.listCells.length) {
            this.listCells = new ListCell[n];
        }
    }

    private void initializePaths() {
        if (this.titleBarPath == null) {
            this.titleBarPath = new Path(9, 26);
            this.titleBarCoordinates = new float[]{0.5f, 7.5f, 7.0f, 7.0f, 0.0f, 7.5f, 0.5f, (float)this.width - 7.5f, 7.0f, 7.0f, 0.0f, (float)this.width - 0.5f, 7.5f, 34.0f, 7.0f, 7.0f, 0.0f, (float)this.width - 7.5f, 26.5f, 7.5f, 7.0f, 7.0f, 0.0f, 0.5f, 34.0f, 7.5f};
            this.titleBarPath.append(titleBarCmds, this.titleBarCoordinates);
        }
        if (this.borderPath == null) {
            this.borderPath = new Path(9, 26);
        }
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.backgroundTexture != null) {
            hWGManager.destroyDrawable(this.backgroundTexture);
            this.backgroundTexture = null;
        }
        if (this.titleBarPath != null) {
            this.titleBarPath.dispose();
            this.titleBarPath = null;
            this.titleBarCoordinates = null;
        }
        if (this.borderPath != null) {
            this.borderPath.dispose();
            this.borderPath = null;
        }
        if (this.timeTextElement != null) {
            hWGManager.destroyDrawable(this.timeTextElement);
            this.timeTextElement = null;
        }
        if (this.channelNameTextElement != null) {
            hWGManager.destroyDrawable(this.channelNameTextElement);
            this.channelNameTextElement = null;
        }
        if (this.programNameTextElement != null) {
            hWGManager.destroyDrawable(this.programNameTextElement);
            this.programNameTextElement = null;
        }
        if (this.senderInformationTextElement != null) {
            hWGManager.destroyDrawable(this.senderInformationTextElement);
            this.senderInformationTextElement = null;
        }
        if (this.tvNormTextElement != null) {
            hWGManager.destroyDrawable(this.tvNormTextElement);
            this.tvNormTextElement = null;
        }
        if (this.dropShadow != null) {
            DropShadowRenderer.releaseDropShadow(this.dropShadow);
            this.dropShadow = null;
        }
        if (this.contentGroupTextElement != null) {
            hWGManager.destroyDrawable(this.contentGroupTextElement);
            this.contentGroupTextElement = null;
        }
        if (this.audioChannelSettingJPTextElement != null) {
            hWGManager.destroyDrawable(this.audioChannelSettingJPTextElement);
            this.audioChannelSettingJPTextElement = null;
        }
        this.propagateDisconnecting();
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                hWGManager.addDrawable(this.composites[0], 5, redrawContext.getCompositeID());
            }
            this.composites[0].setPosition(this.x, this.y);
            this.composites[0].setOpacity(this.opacity);
            this.composites[0].clearDrawables();
            this.leftIconBorder = this.width - 10;
            switch (this.renderStyle) {
                case 0: {
                    this.renderContentAnalog(redrawContext);
                    break;
                }
                case 1: {
                    this.renderContentDigital(redrawContext);
                    break;
                }
                case 2: {
                    this.renderContentTuner(redrawContext);
                    break;
                }
                default:
            }
            if (this.compositeDirty[1]) {
                this.renderBackgroundTexture(redrawContext);
            }
            this.composites[0].addDrawable(this.composites[1], 30);
            this.renderDropShadow(redrawContext);
        }
    }

    private void renderBackgroundTexture(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.backgroundTexture == null) {
            this.backgroundTexture = hWGManager.getBitmap(1, 764, 121);
        }
        this.borderPath.clear();
        this.borderCoordinates = new float[]{0.5f, 27.5f, (float)this.boxHeight - 7.5f, 7.0f, 7.0f, 0.0f, 7.5f, (float)this.boxHeight - 0.5f, (float)this.width - 7.5f, 7.0f, 7.0f, 0.0f, (float)this.width - 0.5f, (float)this.boxHeight - 7.5f, 36.0f, 7.0f, 7.0f, 0.0f, (float)this.width - 7.5f, 27.5f, 7.5f, 7.0f, 7.0f, 0.0f, 0.5f, 36.0f, 7.5f};
        this.borderPath.append(borderCmds, this.borderCoordinates);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.backgroundTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(redrawContext.getPaint(1));
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.setFill(RedrawContext.PAINT_SHADE);
        graphics2D.fillAndStrokePath(this.borderPath);
        graphics2D.setFill(redrawContext.getPaint(1));
        graphics2D.fillAndStrokePath(this.titleBarPath);
        graphics2D.releaseTarget();
        if (this.composites[1] == null) {
            this.composites[1] = hWGManager.getComposite(764, 121);
            this.composites[1].addDrawable(this.backgroundTexture, 0);
        }
    }

    private void renderContentAnalog(RedrawContext redrawContext) {
        this.renderIconAudioFormat(redrawContext);
        this.renderIconTeletext(redrawContext);
        this.dvb = false;
        this.renderSenderInformation(redrawContext, 0);
        this.renderChannelName(redrawContext);
        if (this.boxHeight == 121) {
            this.setCompositeDirty(1);
        }
        this.boxHeight = 71;
    }

    private void renderContentDigital(RedrawContext redrawContext) {
        this.renderIconMultiChannel(redrawContext);
        this.renderIconAudioFormat(redrawContext);
        this.renderIconTeletext(redrawContext);
        this.renderIconEPG(redrawContext);
        this.dvb = true;
        this.renderSenderInformation(redrawContext, 1);
        this.renderPlayTime(redrawContext);
        this.renderChannelName(redrawContext);
        this.renderProgramName(redrawContext);
        this.renderContentGroup(redrawContext);
        if (this.boxHeight == 71) {
            this.setCompositeDirty(1);
        }
        this.boxHeight = 121;
    }

    private void renderContentTuner(RedrawContext redrawContext) {
        this.dvb = true;
        this.renderSenderInformation(redrawContext, 2);
        this.renderPlayTime(redrawContext);
        this.renderChannelName(redrawContext);
        this.renderProgramName(redrawContext);
        if (this.boxHeight == 71) {
            this.setCompositeDirty(1);
        }
        this.boxHeight = 121;
    }

    private void renderPlayTime(RedrawContext redrawContext) {
        if (this.timeTextElement == null) {
            this.timeTextElement = this.terminal.getHWGManager().getTextElement(redrawContext.getFont(1), this.playTime, -16777216);
        }
        this.composites[0].addDrawable(this.timeTextElement, 10);
        this.timeTextElement.setPosition(11, 21);
    }

    private void renderChannelName(RedrawContext redrawContext) {
        if (this.channelNameTextElement == null) {
            this.channelNameTextElement = this.terminal.getHWGManager().getTextElement(redrawContext.getFont(0), this.channelName, -1);
        }
        this.abbreviateText(this.channelName, this.channelNameTextElement, this.leftIconBorder - 11 - 10);
        this.composites[0].addDrawable(this.channelNameTextElement, 10);
        this.channelNameTextElement.setPosition(11, 58);
    }

    private void renderProgramName(RedrawContext redrawContext) {
        if (this.programNameTextElement == null) {
            this.programNameTextElement = this.terminal.getHWGManager().getTextElement(redrawContext.getFont(0), this.programName, -1);
        }
        this.abbreviateText(this.programName, this.programNameTextElement, this.width - 11 - 10);
        this.composites[0].addDrawable(this.programNameTextElement, 10);
        this.programNameTextElement.setPosition(11, 108);
    }

    private void abbreviateText(String string, TextElement textElement, int n) {
        if (textElement.getWidth() > n) {
            this.terminal.getStringUtility().abbreviateText(string, textElement, n);
        } else {
            textElement.enableFade(false);
        }
    }

    private void renderSenderInformation(RedrawContext redrawContext, int n) {
        if (this.textIDs != null && this.textIDs.length > n) {
            if (this.screenFactory != null) {
                this.senderInformation = this.screenFactory.getText(this.textIDs[n]);
            } else {
                AbstractWidget.logChannel.log(10000, "OSDWidgetEvolution#renderSenderInformation screenFactory is null, cannot access resource manager");
            }
        }
        if (this.senderInformation.length() > 0) {
            if (this.senderInformationTextElement == null) {
                this.senderInformationTextElement = this.terminal.getHWGManager().getTextElement(redrawContext.getFont(1), this.senderInformation, -16777216);
            } else {
                this.senderInformationTextElement.setString(this.senderInformation);
            }
            this.composites[0].addDrawable(this.senderInformationTextElement, 10);
            this.senderInformationTextElement.setPosition(this.width - 11 - this.senderInformationTextElement.getWidth(), 21);
            if (this.dvb && this.bitmapIndices != null && this.bitmapIndices.length > 9) {
                Bitmap bitmap = this.getBitmap(9);
                this.composites[0].addDrawable(bitmap, 10);
                bitmap.setPosition(this.width - 11 - 3 - this.senderInformationTextElement.getWidth() - bitmap.getWidth(), 5);
            }
        }
    }

    private void renderIconMultiChannel(RedrawContext redrawContext) {
        Bitmap bitmap;
        if (this.audioChannelSettingJP > 0) {
            return;
        }
        switch (this.multiChannelSetting) {
            case 0: {
                bitmap = this.getBitmap(6);
                break;
            }
            case 1: {
                bitmap = this.getBitmap(7);
                break;
            }
            case 2: {
                bitmap = this.getBitmap(8);
                break;
            }
            case -1:
            default: {
                return;
            }
        }
        if (this.composites[6] == null) {
            this.composites[6] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
        } else if (bitmap.getWidth() != this.composites[6].getWidth() || bitmap.getHeight() != this.composites[6].getHeight()) {
            this.composites[6].clearDrawables();
            HWGManager hWGManager = this.terminal.getHWGManager();
            hWGManager.destroyDrawable(this.composites[6]);
            this.composites[6] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
        } else {
            this.composites[6].clearDrawables();
        }
        this.composites[6].addDrawable(bitmap, 10);
        this.composites[0].addDrawable(this.composites[6], 10);
        this.leftIconBorder -= this.composites[6].getWidth();
        this.composites[6].setPosition(this.leftIconBorder, 35);
        this.leftIconBorder -= 3;
    }

    private void renderIconAudioFormat(RedrawContext redrawContext) {
        if (this.audioChannelSettingJP > 0) {
            String string = "";
            switch (this.audioChannelSettingJP) {
                case 2: {
                    string = TEXT_JP_AUDIOCHANNEL_MAIN;
                    break;
                }
                case 3: {
                    string = TEXT_JP_AUDIOCHANNEL_SUB;
                    break;
                }
                case 1: {
                    break;
                }
                default: {
                    return;
                }
            }
            if (this.audioChannelSettingJPTextElement == null) {
                this.audioChannelSettingJPTextElement = this.terminal.getHWGManager().getTextElement(redrawContext.getFont(1), string, redrawContext.getColor(1));
            } else {
                this.audioChannelSettingJPTextElement.setString(string);
            }
            this.composites[0].addDrawable(this.audioChannelSettingJPTextElement, 10);
            this.leftIconBorder -= this.audioChannelSettingJPTextElement.getWidth();
            this.audioChannelSettingJPTextElement.setPosition(this.leftIconBorder, 54);
            this.leftIconBorder -= 3;
        } else {
            Bitmap bitmap;
            switch (this.audioChannelSetting) {
                case 0: {
                    bitmap = this.getBitmap(2);
                    break;
                }
                case 1: {
                    bitmap = this.getBitmap(3);
                    break;
                }
                case 2: {
                    bitmap = this.getBitmap(4);
                    break;
                }
                case 3: {
                    bitmap = this.getBitmap(5);
                    break;
                }
                case -1:
                default: {
                    return;
                }
            }
            int n = bitmap.getWidth();
            int n2 = bitmap.getHeight();
            if (this.composites[5] == null) {
                this.composites[5] = this.terminal.getHWGManager().getComposite(n, n2);
            } else if (n != this.composites[5].getWidth() || n2 != this.composites[5].getHeight()) {
                this.composites[5].clearDrawables();
                HWGManager hWGManager = this.terminal.getHWGManager();
                hWGManager.destroyDrawable(this.composites[5]);
                this.composites[5] = hWGManager.getComposite(n, n2);
            } else {
                this.composites[5].clearDrawables();
            }
            this.composites[5].addDrawable(bitmap, 10);
            this.composites[0].addDrawable(this.composites[5], 10);
            this.leftIconBorder -= this.composites[5].getWidth();
            this.composites[5].setPosition(this.leftIconBorder, 35);
            this.leftIconBorder -= 3;
        }
    }

    private void renderIconTeletext(RedrawContext redrawContext) {
        if (this.teletextAvailable) {
            Bitmap bitmap = this.getBitmap(1);
            if (this.composites[4] == null) {
                this.composites[4] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else if (bitmap.getWidth() != this.composites[4].getWidth() || bitmap.getHeight() != this.composites[4].getHeight()) {
                this.composites[4].clearDrawables();
                HWGManager hWGManager = this.terminal.getHWGManager();
                hWGManager.destroyDrawable(this.composites[4]);
                this.composites[4] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            }
            this.composites[4].addDrawable(bitmap, 10);
            this.composites[0].addDrawable(this.composites[4], 10);
            this.leftIconBorder -= this.composites[4].getWidth();
            this.composites[4].setPosition(this.leftIconBorder, 35);
            this.leftIconBorder -= 3;
        }
    }

    private void renderIconEPG(RedrawContext redrawContext) {
        if (this.epgAvailable) {
            Bitmap bitmap = this.getBitmap(0);
            if (this.composites[3] == null) {
                this.composites[3] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else if (bitmap.getWidth() != this.composites[3].getWidth() || bitmap.getHeight() != this.composites[3].getHeight()) {
                this.composites[3].clearDrawables();
                HWGManager hWGManager = this.terminal.getHWGManager();
                hWGManager.destroyDrawable(this.composites[3]);
                this.composites[3] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            }
            this.composites[3].addDrawable(bitmap, 10);
            this.composites[0].addDrawable(this.composites[3], 10);
            this.leftIconBorder -= this.composites[3].getWidth();
            this.composites[3].setPosition(this.leftIconBorder, 35);
            this.leftIconBorder -= 3;
        }
    }

    private void renderContentGroup(RedrawContext redrawContext) {
        if (this.contentGroup != -1) {
            String string = "";
            if (this.contentGroupTextIDs != null && this.contentGroupTextIDs.length > this.contentGroup) {
                if (this.screenFactory != null) {
                    string = this.screenFactory.getText(this.contentGroupTextIDs[this.contentGroup]);
                } else {
                    AbstractWidget.logChannel.log(10000, "OSDWidgetEvolution#renderContentGroup screenFactory is null, cannot access resource manager");
                }
            }
            if (string.length() > 0) {
                if (this.contentGroupTextElement == null) {
                    this.contentGroupTextElement = this.terminal.getHWGManager().getTextElement(redrawContext.getFont(0), string, -1);
                } else {
                    this.contentGroupTextElement.setString(string);
                }
                this.composites[0].addDrawable(this.contentGroupTextElement, 10);
                this.contentGroupTextElement.setPosition(this.width - 10 - this.contentGroupTextElement.getWidth(), 108);
            }
        }
    }

    private void renderDropShadow(RedrawContext redrawContext) {
        if (this.dropShadow == null) {
            this.dropShadow = DropShadowRenderer.getDropShadow(2, this.terminal, this.x - 1, this.y - 1, this.width + 1, this.boxHeight + 1, 10);
        } else {
            this.dropShadow.setParameters(2, this.terminal, this.x - 1, this.y - 1, this.width + 1, this.boxHeight + 1, 10);
        }
        this.dropShadow.show(redrawContext.getCompositeID());
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 10: {
                this.updateValue(modelUpdateEvent.getClientData2());
                break;
            }
            case 1: 
            case 5: 
            case 6: 
            case 7: 
            case 8: 
            case 9: 
            case 16: {
                this.updateValues();
                break;
            }
            case 2: {
                AbstractWidget.logChannelEvent.log(10000000, "ListWidget#processModelUpdateEvent event: %1 received - do nothing", (long)modelUpdateEvent.getUpdateType());
                break;
            }
            default: {
                AbstractWidget.logChannelEvent.log(10000, "ListWidget#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    public void setVisible(boolean bl) {
        if (bl != this.isVisible()) {
            super.setVisible(bl);
            if (bl) {
                AbstractWidget.logChannel.log(10000000, "OSDWidgetEvolution#setVisible true");
                this.setCompositesDirty(true);
                if (this.composites[0] != null) {
                    this.terminal.getHWGManager().addDrawable(this.composites[0], 5, 0);
                }
            } else {
                AbstractWidget.logChannel.log(10000000, "OSDWidgetEvolution#setVisible false");
                if (this.dropShadow != null) {
                    this.dropShadow.hide();
                }
                if (this.composites[0] != null) {
                    this.terminal.getHWGManager().releaseDrawable(this.composites[0], 0);
                }
            }
        }
    }

    public void setTextIDs(int[] nArray) {
        this.textIDs = nArray;
    }

    public void setContentGroupTextIDs(int[] nArray) {
        this.contentGroupTextIDs = nArray;
    }

    private void updateValues() {
        if (!this.readData()) {
            return;
        }
        this.setVisible(((IntegerListCell)this.listCells[0]).getValue() == 1);
        if (this.isVisible()) {
            final int value = ((IntegerListCell)this.listCells[1]).getValue();
            if (this.renderStyle != value) {
                this.renderStyle = value;
                this.borderPath.clear();
            }
            this.channelName = ((TextListCell)this.listCells[2]).getText();
            if (this.channelNameTextElement != null) {
                this.channelNameTextElement.setString(this.channelName);
            }
            this.programName = ((TextListCell)this.listCells[3]).getText();
            if (this.programNameTextElement != null) {
                this.programNameTextElement.setString(this.programName);
            }
            this.playTime = ((TextListCell)this.listCells[4]).getText();
            if (this.timeTextElement != null) {
                this.timeTextElement.setString(this.playTime);
            }
            if (this.listCells.length > 5) {
                this.epgAvailable = (((IntegerListCell)this.listCells[5]).getValue() == 1);
            }
            if (this.listCells.length > 6) {
                this.teletextAvailable = (((IntegerListCell)this.listCells[6]).getValue() == 1);
            }
            if (this.listCells.length > 7) {
                this.audioChannelSetting = ((IntegerListCell)this.listCells[7]).getValue();
            }
            if (this.listCells.length > 8) {
                this.multiChannelSetting = ((IntegerListCell)this.listCells[8]).getValue();
            }
            if (this.listCells.length > 10) {
                this.contentGroup = ((IntegerListCell)this.listCells[10]).getValue();
            }
            if (this.listCells.length > 11) {
                this.audioChannelSettingJP = ((IntegerListCell)this.listCells[11]).getValue();
            }
            this.setCompositeDirty(0);
        }
        else {
            AbstractWidget.logChannel.log(10000000, "OSDWidgetEvolution#updateValue OSD is invisible");
        }
    }

    private void updateValue(final int n) {
        if (super.model == null) {
            return;
        }
        this.listCells[n] = ((ListModelGUI)super.model).getCell(0, n);
        switch (n) {
            case 0: {
                this.setVisible(((IntegerListCell)this.listCells[0]).getValue() == 1);
                break;
            }
            case 1: {
                final int value = ((IntegerListCell)this.listCells[1]).getValue();
                if (this.renderStyle != value) {
                    this.renderStyle = value;
                    this.borderPath.clear();
                    break;
                }
                break;
            }
            case 2: {
                this.channelName = ((TextListCell)this.listCells[2]).getText();
                if (this.channelNameTextElement != null) {
                    this.channelNameTextElement.setString(this.channelName);
                    break;
                }
                break;
            }
            case 3: {
                this.programName = ((TextListCell)this.listCells[3]).getText();
                if (this.programNameTextElement != null) {
                    this.programNameTextElement.setString(this.programName);
                    break;
                }
                break;
            }
            case 4: {
                this.playTime = ((TextListCell)this.listCells[4]).getText();
                if (this.timeTextElement != null) {
                    this.timeTextElement.setString(this.playTime);
                    break;
                }
                break;
            }
            case 5: {
                this.epgAvailable = (((IntegerListCell)this.listCells[5]).getValue() == 1);
                break;
            }
            case 6: {
                this.teletextAvailable = (((IntegerListCell)this.listCells[6]).getValue() == 1);
                break;
            }
            case 7: {
                this.audioChannelSetting = ((IntegerListCell)this.listCells[7]).getValue();
                break;
            }
            case 8: {
                this.multiChannelSetting = ((IntegerListCell)this.listCells[8]).getValue();
                break;
            }
            case 11: {
                this.audioChannelSettingJP = ((IntegerListCell)this.listCells[11]).getValue();
                break;
            }
            case 10: {
                this.contentGroup = ((IntegerListCell)this.listCells[10]).getValue();
                break;
            }
            default:
        }
        this.setCompositeDirty(0);
    }

    private boolean readData() {
        if (this.model != null) {
            return ((ListModelGUI)((Object)this.model)).getRow(0, this.listCells);
        }
        return false;
    }
}

