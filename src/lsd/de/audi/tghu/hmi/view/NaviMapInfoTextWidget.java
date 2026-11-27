/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.intercommunication.OverlayToolTipConstants;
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
import de.audi.tghu.hmi.view.StringUtility;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import java.util.ArrayList;
import fi.hybrid.a2dg.Paint;
import org.dsi.ifc.swdllogging.DSISwdlLogging;

public class NaviMapInfoTextWidget
extends AbstractWidget
implements OverlayToolTipConstants {
    public static final int COLUMN_INFO_TEXT = 0;
    public static final int COLUMN_X = 1;
    public static final int COLUMN_Y = 2;
    public static final int VISIBILITY = 3;
    public static final int TYPE = 4;
    public static final int ICON_X = 5;
    public static final int ICON_Y = 6;
    public static final int ICON_WIDTH = 7;
    public static final int ICON_HEIGHT = 8;
    private static final int COMPOSITE_TOOLTIP = 0;
    private static final int COMPOSITE_LINE = 1;
    private static final int COMPOSITE_FRAME_PORTRAIT = 2;
    private static final int COMPOSITE_FRAME_LANDSCAPE = 3;
    private int type = 0;
    public static final int ICON_POSITION_BORDER_LINE = 240;
    private static final int TYPE_2D3D_X1 = 350;
    private static final int TYPE_2D3D_Y1 = 160;
    private static final int TYPE_2D_POI_X1 = 322;
    private static final int TYPE_2D_POI_Y1 = 166;
    private static final int TYPE_2D_POI_X2 = 352;
    private static final int TYPE_2D_POI_Y2 = 312;
    private static final int TYPE_3D_POI_X = 50;
    private static final int TYPE_3D_POI_Y = 65;
    private static final int FRAME_WIDTH_LANDSCAPE = 324;
    private static final int FRAME_HEIGHT_LANDSCAPE = 305;
    private static final int IMAGE_HEIGHT_LANDSCAPE = 200;
    private static final int FRAME_WIDTH_PORTRAIT = 201;
    private static final int FRAME_HEIGHT_PORTRAIT = 201;
    private static final float ARC_WIDTH = 16.0f;
    private static final float ARC_HEIGHT = 18.0f;
    private static final int LINE_SPACING = 28;
    private static final int LEFT_BORDER_OFFSET = 13;
    private static final int MIN_WIDTH = 124;
    private static final int MAX_WIDTH = 324;
    private static final int TEXT_MAX_WIDTH = 298;
    private static Path borderPath = null;
    private static Path textAreaPath = null;
    private static Path linePath = null;
    private static Path lineShadowPath = null;
    private ListCell[] listCells = null;
    private int[] replacementIDs = null;
    private String text = null;
    private TextElement[] textElements = null;
    private int iconX = 0;
    private int iconY = 0;
    private int iconWidth = 0;
    private int iconHeight = 0;
    private Bitmap backgroundTexture = null;
    private Bitmap frameTexturePortrait = null;
    private Bitmap frameTextureLandscapeImage = null;
    private Bitmap frameTextureLandscapeText = null;
    private Bitmap lineTexture = null;
    private float[] lineShadowPolygon = null;
    private static final int TEXTURE_WIDTH = 328;
    private static final int TEXTURE_HEIGHT = 98;
    private static final int LINE_TEXTURE_WIDTH = 64;
    private static final int LINE_TEXTURE_HEIGHT = 128;
    private DropShadowRenderer dropShadowText = null;
    private DropShadowRenderer dropShadowImage = null;

    protected int getCompositeCount() {
        return 4;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePath();
        if (this.model != null) {
            this.listCells = new ListCell[((ListModelGUI)((Object)this.model)).getMaxColumns()];
        }
        this.updateText();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    private void initializePath() {
        if (borderPath == null) {
            borderPath = new Path(10, 26);
            linePath = new Path(2, 4);
            lineShadowPath = new Path(4, 8);
            textAreaPath = new Path(7, 16);
        } else {
            borderPath.clear();
            linePath.clear();
            lineShadowPath.clear();
            textAreaPath.clear();
        }
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.textElements != null) {
            for (int i = 0; i < this.textElements.length; ++i) {
                hWGManager.destroyDrawable(this.textElements[i]);
            }
            this.textElements = null;
        }
        if (this.backgroundTexture != null) {
            hWGManager.destroyDrawable(this.backgroundTexture);
            this.backgroundTexture = null;
        }
        if (this.lineTexture != null) {
            hWGManager.destroyDrawable(this.lineTexture);
            this.lineTexture = null;
        }
        this.lineShadowPolygon = null;
        if (this.frameTexturePortrait != null) {
            hWGManager.destroyDrawable(this.frameTexturePortrait);
            this.frameTexturePortrait = null;
        }
        if (this.frameTextureLandscapeImage != null) {
            hWGManager.destroyDrawable(this.frameTextureLandscapeImage);
            this.frameTextureLandscapeImage = null;
        }
        if (this.frameTextureLandscapeText != null) {
            hWGManager.destroyDrawable(this.frameTextureLandscapeText);
            this.frameTextureLandscapeText = null;
        }
        if (this.dropShadowText != null) {
            DropShadowRenderer.releaseDropShadow(this.dropShadowText);
            this.dropShadowText = null;
        }
        if (this.dropShadowImage != null) {
            DropShadowRenderer.releaseDropShadow(this.dropShadowImage);
            this.dropShadowImage = null;
        }
        this.propagateDisconnecting();
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            switch (this.type) {
                case 4: {
                    this.renderPOILandscape(redrawContext);
                    break;
                }
                case 3: {
                    this.renderToolTip(redrawContext);
                    this.renderPOIPortrait(redrawContext);
                    break;
                }
                default: {
                    this.renderToolTip(redrawContext);
                }
            }
        }
        if (this.compositeDirty[1]) {
            switch (this.type) {
                case 0: 
                case 2: {
                    this.renderLine(redrawContext);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000000, "NaviMapInfoTextWidget#render no line is rendered at widget of type: %1", (long)this.type);
                }
            }
        }
    }

    private void renderToolTip(RedrawContext redrawContext) {
        if (this.composites[0] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[0] = hWGManager.getComposite(328, 98);
            hWGManager.addDrawable(this.composites[0], 10, redrawContext.getCompositeID());
        }
        Composite composite = this.composites[0];
        composite.setOpacity(this.opacity);
        composite.clearDrawables();
        layoutTextElements(redrawContext, 0, 0);
        this.height = 14 + (this.textElements.length * 28);
        adjustPositionToolTip();
        if (this.backgroundTexture == null) {
            this.backgroundTexture = this.terminal.getHWGManager().getBitmap(1, 328, 98);
        }
        renderBorderLine(redrawContext, this.backgroundTexture, this.width, this.height, true);
        this.composites[0].addDrawable(this.backgroundTexture, 30);
        if (this.dropShadowText == null) {
            this.dropShadowText = DropShadowRenderer.getDropShadow(2, this.terminal, this.composites[0].getPosX(), this.composites[0].getPosY(), this.width, this.height, 20);
        } else {
            this.dropShadowText.setParameters(2, this.terminal, this.composites[0].getPosX(), this.composites[0].getPosY(), this.width, this.height, 20);
        }
        this.dropShadowText.show(redrawContext.getCompositeID());
    }

    private void layoutTextElements(final RedrawContext redrawContext, final int n, final int n2) {
        final HWGManager hwgManager = super.terminal.getHWGManager();
        final Font currentFont = redrawContext.getCurrentFont();
        final StringUtility stringUtility = super.terminal.getStringUtility();
        final ArrayList wrapOnLineBreak = stringUtility.wrapOnLineBreak(this.text, '\n');
        final int size = wrapOnLineBreak.size();
        if (this.textElements == null) {
            this.textElements = new TextElement[size];
        }
        else if (size != this.textElements.length) {
            for (int i = 0; i < this.textElements.length; ++i) {
                hwgManager.destroyDrawable(this.textElements[i]);
            }
            this.textElements = new TextElement[size];
        }
        int n3 = 0;
        for (int j = 0; j < size; ++j) {
            final String string = (String)wrapOnLineBreak.get(j);
            if (this.textElements[j] == null) {
                this.textElements[j] = hwgManager.getTextElement(currentFont, string, redrawContext.getColor(3));
            }
            else {
                this.textElements[j].setString(string);
            }
            int width = this.textElements[j].getWidth();
            if (width > n3) {
                if (width > 298) {
                    stringUtility.abbreviateText(string, this.textElements[j], 298);
                    width = 298;
                }
                else {
                    this.textElements[j].enableFade(false);
                }
                n3 = width;
            }
            super.composites[n].addDrawable(this.textElements[j], 20);
        }
        if (n3 < 298) {
            super.width = n3 + 26;
            if (super.width < 124) {
                super.width = 124;
            }
        }
        else {
            super.width = 324;
        }
        for (int k = 0; k < this.textElements.length; ++k) {
            this.textElements[k].setPosition(13, n2 + 1 + (k + 1) * 28);
        }
    }

    private void adjustPositionToolTip() {
        switch (this.type) {
            case 0:
            case 2:
            default:
                this.composites[0].setPosition(this.x - this.width, this.y - this.height);
                break;
            case 1:
                if (this.iconY > 240) {
                    this.x = 322;
                    this.y = 166;
                    this.composites[0].setPosition(this.x, this.y - this.height);
                } else {
                    this.x = TYPE_2D_POI_X2;
                    this.y = 312;
                    this.composites[0].setPosition(this.x - this.width, this.y);
                }
                break;
            case 3:
                this.x = TYPE_2D3D_X1;
                this.y = 160;
                this.composites[0].setPosition(this.x, this.y - this.height);
                break;
        }
    }

    private void renderLine(RedrawContext redrawContext) {
        if (this.composites[1] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[1] = hWGManager.getComposite(64, 128);
            hWGManager.addDrawable(this.composites[1], 10, redrawContext.getCompositeID());
        }
        Composite composite = this.composites[1];
        composite.setOpacity(this.opacity);
        composite.clearDrawables();
        this.adjustPositionLine();
        if (linePath.getNumCoordinates() == 0) {
            float f = this.iconX - composite.getPosX();
            float f2 = this.iconY - composite.getPosY();
            linePath.appendLine(0.0f, 0.0f, f, f2);
            if (this.lineTexture == null) {
                this.lineTexture = this.terminal.getHWGManager().getBitmap(1, 64, 128);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.lineTexture);
            graphics2D.clear(0);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.strokePath(linePath);
            graphics2D.releaseTarget();
        }
        this.composites[1].addDrawable(this.lineTexture, 20);
    }

    private void adjustPositionLine() {
        switch (this.type) {
            case 0: 
            case 2: {
                this.composites[1].setPosition(this.x - 5, this.y - 3);
                break;
            }
            case 4: {
                this.composites[1].setPosition(this.x, this.y);
                break;
            }
            case 3: {
                this.composites[1].setPosition(this.x, this.y);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(100000, "NaviMapInfoTextWidget#adjustPositionLine there's no line in mode: %1", (long)this.type);
            }
        }
    }

    private void renderPOILandscape(RedrawContext redrawContext) {
        clearAllComposites();
        if (this.composites[3] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[3] = hWGManager.getComposite(DSISwdlLogging.UNUSUALEVENT_CD_ERROR_FS_UNLOAD_ABORT, 305);
            hWGManager.addDrawable(this.composites[3], 10, redrawContext.getCompositeID());
        }
        Composite composite = this.composites[3];
        composite.setOpacity(this.opacity);
        layoutTextElements(redrawContext, 3, 200);
        this.height = 14 + (this.textElements.length * 28);
        renderLandscapeImageBorder(redrawContext);
        renderLandscapeTextArea(redrawContext);
        composite.addDrawable(this.frameTextureLandscapeImage, 30);
        composite.addDrawable(this.frameTextureLandscapeText, 30);
        composite.setPosition(50, 65);
        if (this.dropShadowText == null) {
            this.dropShadowText = DropShadowRenderer.getDropShadow(2, this.terminal, this.composites[3].getPosX(), this.composites[3].getPosY(), DSISwdlLogging.UNUSUALEVENT_CD_ERROR_FS_UNLOAD_ABORT, 200 + this.height, 20);
        } else {
            this.dropShadowText.setParameters(2, this.terminal, this.composites[3].getPosX(), this.composites[3].getPosY(), DSISwdlLogging.UNUSUALEVENT_CD_ERROR_FS_UNLOAD_ABORT, 200 + this.height, 20);
        }
        this.dropShadowText.show(redrawContext.getCompositeID());
    }

    private void renderLandscapeImageBorder(RedrawContext redrawContext) {
        if (this.frameTextureLandscapeImage == null) {
            this.frameTextureLandscapeImage = this.terminal.getHWGManager().getBitmap(1, 324, 200);
            this.composites[3].addDrawable(this.frameTextureLandscapeImage, 30);
            byte[] byArray = new byte[]{2, 8, 20, 6, 20, 8};
            float[] fArray = new float[]{1.5f, 200.0f, 9.0f, 8.0f, 9.0f, 0.0f, 9.5f, 1.0f, 314.5f, 8.0f, 9.0f, 0.0f, 322.5f, 11.0f, 200.0f};
            borderPath.clear();
            borderPath.append(byArray, fArray);
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.frameTextureLandscapeImage);
            graphics2D.clear(0);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.strokePath(borderPath);
            graphics2D.releaseTarget();
        }
    }

    private void renderLandscapeTextArea(RedrawContext redrawContext) {
        if (this.frameTextureLandscapeText == null) {
            this.frameTextureLandscapeText = this.terminal.getHWGManager().getBitmap(1, 324, 98);
            this.frameTextureLandscapeText.setPosition(0, 200);
        }
        byte[] byArray = new byte[]{2, 6, 8, 20, 6, 20, 0};
        float[] fArray = new float[]{1.5f, 1.0f, 322.5f, (float)this.height - 9.0f - 1.0f, 8.0f, 9.0f, 0.0f, 314.5f, (float)this.height - 1.0f, 9.5f, 8.0f, 9.0f, 0.0f, 1.5f, (float)this.height - 9.0f - 1.0f};
        textAreaPath.clear();
        textAreaPath.append(byArray, fArray);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.frameTextureLandscapeText);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.PAINT_SHADE);
        graphics2D.setStroke(redrawContext.getPaint(1));
        graphics2D.setStrokeWidth(2.0f);
        graphics2D.fillAndStrokePath(textAreaPath);
        graphics2D.releaseTarget();
    }

    private void renderBorderLine(RedrawContext redrawContext, Bitmap bitmap, int n, int n2, boolean bl) {
        if (borderPath.getNumCoordinates() == 0) {
            borderPath.appendRoundedRectangle(1.5f, 1.0f, (float)n - 3.0f, (float)n2 - 2.0f, 16.0f, 18.0f);
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(bitmap);
            graphics2D.clear(0);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.setStrokeWidth(2.0f);
            if (bl) {
                graphics2D.setFill(RedrawContext.PAINT_SHADE);
                graphics2D.fillAndStrokePath(borderPath);
            } else {
                graphics2D.strokePath(borderPath);
            }
            graphics2D.releaseTarget();
        }
    }

    private void renderPOIPortrait(RedrawContext redrawContext) {
        if (this.composites[2] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[2] = hWGManager.getComposite(201, 201);
            hWGManager.addDrawable(this.composites[2], 10, redrawContext.getCompositeID());
        }
        Composite composite = this.composites[2];
        composite.setOpacity(this.opacity);
        if (this.frameTexturePortrait == null) {
            this.frameTexturePortrait = this.terminal.getHWGManager().getBitmap(1, 201, 201);
            borderPath.clear();
            renderBorderLine(redrawContext, this.frameTexturePortrait, 201, 201, false);
        }
        composite.addDrawable(this.frameTexturePortrait, 30);
        composite.setPosition(50, 65);
        if (this.dropShadowImage == null) {
            this.dropShadowImage = DropShadowRenderer.getDropShadow(2, this.terminal, this.composites[2].getPosX(), this.composites[2].getPosY(), 201, 201, 20);
        } else {
            this.dropShadowImage.setParameters(2, this.terminal, this.composites[2].getPosX(), this.composites[2].getPosY(), 201, 201, 20);
        }
        this.dropShadowImage.show(redrawContext.getCompositeID());
    }

    private void clearAllComposites() {
        for (int i = 0; i < this.composites.length; ++i) {
            if (this.composites[i] != null) {
                this.composites[i].clearDrawables();
            }
        }
        if (this.dropShadowText != null) {
            this.dropShadowText.hide();
        }
        if (this.dropShadowImage != null) {
            this.dropShadowImage.hide();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 4) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 6: 
                case 8: 
                case 10: {
                    this.updateText();
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "NaviMapInfoTextWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    protected void updateText() {
        if (this.model != null && this.model.getModelType() == 4) {
            if (((ListModelGUI)((Object)this.model)).getRow(0, this.listCells)) {
                if (this.listCells[0] != null) {
                    this.text = ((TextListCell)this.listCells[0]).getText();
                }
                if (this.listCells[1] != null) {
                    this.x = ((IntegerListCell)this.listCells[1]).getValue();
                }
                if (this.listCells[2] != null) {
                    this.y = ((IntegerListCell)this.listCells[2]).getValue();
                }
                if (this.listCells.length > 4) {
                    if (this.listCells[4] != null) {
                        int n = ((IntegerListCell)this.listCells[4]).getValue();
                        if (n != this.type) {
                            this.clearAllComposites();
                        }
                        if (n != -1) {
                            this.setType(n);
                        }
                    }
                    if (this.listCells.length > 8) {
                        if (this.listCells[5] != null) {
                            this.iconX = ((IntegerListCell)this.listCells[5]).getValue();
                        }
                        if (this.listCells[6] != null) {
                            this.iconY = ((IntegerListCell)this.listCells[6]).getValue();
                            AbstractWidget.logChannel.log(10000000, "NaviMapInfoTextWidget#updateText reading iconY from model: %1", (long)this.iconY);
                        }
                        if (this.iconX == 0 && this.iconY == 0) {
                            this.iconX = 400;
                            this.iconY = 240;
                        }
                        if (this.listCells[7] != null) {
                            this.iconWidth = ((IntegerListCell)this.listCells[7]).getValue();
                        }
                        if (this.listCells[8] != null) {
                            this.iconHeight = ((IntegerListCell)this.listCells[8]).getValue();
                        }
                    }
                }
                if (this.type != 4 && this.type != 3) {
                    if (this.listCells[3] != null) {
                        this.setVisible(((IntegerListCell)this.listCells[3]).getValue() != 0);
                    }
                    this.setOpacity(1.0f);
                }
                AbstractWidget.logChannel.log(10000000, "NaviMapInfoTextWidget#updateText iconX: %1 iconY: %2 iconHeight: %3", (long)this.iconX, (long)this.iconY, (long)this.iconHeight);
                borderPath.clear();
                linePath.clear();
                lineShadowPath.clear();
                this.setCompositesDirty(true);
            } else {
                AbstractWidget.logChannel.log(1000000, "NaviMapInfoTextWidget#updateText no data in row 0 available in model: %1", (Object)this.model);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "NaviMapInfoTextWidget#updateText wrong model configured or model is null. model: %1", (Object)this.model);
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (bl) {
            this.setCompositesDirty(true);
        } else {
            if (this.composites[0] != null) {
                this.composites[0].clearDrawables();
            }
            if (this.composites[1] != null) {
                this.composites[1].clearDrawables();
            }
            if (this.composites[2] != null) {
                this.composites[2].clearDrawables();
            }
            if (this.composites[3] != null) {
                this.composites[3].clearDrawables();
            }
            if (this.dropShadowText != null) {
                this.dropShadowText.hide();
            }
            if (this.dropShadowImage != null) {
                this.dropShadowImage.hide();
            }
        }
    }

    public void setType(int n) {
        this.type = n;
    }

    public int getDisplayablePositionLandmarkX() {
        return 50;
    }

    public int getDisplayablePositionLandmarkY() {
        return 65;
    }
}

