/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;

public class ImageLabelCellWidget
extends LabelCellWidget {
    private static final int DISTANCE_TEXT_TO_BORDER = 3;
    private static final int DSI_NOT_WORKING_ID = 100000001;
    private static final int DSI_NOT_WORKING_IMAGE_ID = 8002;
    protected int iconType = -1;
    protected int iconRessourceID = -1;
    protected String iconResourcePath = null;
    protected int bitmapHeight = -1;
    protected int bitmapWidth = -1;
    protected int fontReference = -1;
    protected int fontSize = -1;
    protected int textColor = -1;
    protected int deltaX = -1;
    protected int deltaY = -1;
    protected Composite imageComposite;
    protected Composite textClippingComposite;
    private static final LogChannel logCh = Framework.getLogChannel("Fw.Widgets.icon");

    public ImageLabelCellWidget() {
        this.cellType = 10;
    }

    public int getContentWidth() {
        if (this.iconRessourceID < 0 && this.iconResourcePath == null) {
            this.bitmapWidth = 0;
            this.bitmapHeight = 0;
            return 0;
        }
        Bitmap bitmap = this.getRessourceBitmap();
        if (bitmap != null) {
            this.bitmapWidth = bitmap.getWidth();
            this.bitmapHeight = bitmap.getHeight();
        } else {
            this.bitmapWidth = 0;
            this.bitmapHeight = 0;
        }
        return this.bitmapWidth;
    }

    private Bitmap getRessourceBitmap() {
        boolean bl;
        if (this.iconResourcePath != null) {
            logCh.log(10000000, "ImageLabelCellWidget#getRessourceBitmap trying to get bitmap for ressourcePath %1", (Object)this.iconResourcePath);
            return this.terminal.getHWGManager().getResourceIconViaPath(this.iconResourcePath, 1);
        }
        bl = System.getProperty("UseIconExtractor") != null;
        if (bl) {
            if (this.iconRessourceID != -1 && this.iconRessourceID != 100000001) {
                logCh.log(10000000, "ImageLabelCellWidget#getRessourceBitmap trying to get bitmap for ressourceID %1", (long)this.iconRessourceID);
                return this.terminal.getHWGManager().getResourceIconViaExtractor(this.iconRessourceID, 1);
            }
            logCh.log(10000000, "ImageLabelCellWidget#getRessourceBitmap invalid ressourceID %1", (long)this.iconRessourceID);
            return (Bitmap)this.terminal.getImageLoader().getHybridErrorImage();
        }
        logCh.log(10000000, "ImageLabelCellWidget#getRessourceBitmap not using iconextractor, loading ?-icon instead");
        return this.terminal.getHWGManager().getBitmap(8002, 1);
    }

    public void initializeFromIconCell(IconCell iconCell) {
        this.iconType = iconCell.getType();
        if (iconCell.loadIconViaPath()) {
            this.iconResourcePath = iconCell.getResourcePath();
            this.iconRessourceID = -1;
            logCh.log(10000000, "ImageLabelCell#initializeFromIconCell: icon resource path: %1, icon type: %2", (Object)this.iconResourcePath, (long)this.iconType);
        } else {
            this.iconRessourceID = iconCell.getResourceId();
            this.iconResourcePath = null;
            logCh.log(10000000, "ImageLabelCell#initializeFromIconCell: icon resource ID: %1, icon type: %2", (long)this.iconRessourceID, (long)this.iconType);
        }
        if (this.iconType == 1) {
            this.setText(iconCell.getIconText());
            this.fontReference = iconCell.getFontReference();
            logCh.log(10000000, "ImageLabelCell#initializeFromIconCell: font size in pixel requested via DSI: %1", (long)iconCell.getFontSize());
            if (iconCell.getFontSizeType() == 1) {
                this.fontSize = this.terminal.getLayout().getMappedFontSize(iconCell.getFontSize(), 1);
            } else {
                this.fontSize = iconCell.getFontSize();
            }
            this.textColor = iconCell.getTextColor();
            this.deltaX = iconCell.getDeltaX();
            this.deltaY = iconCell.getDeltaY();
            logCh.log(10000000, "ImageLabelCell#initializeFromIconCell: font reference: %1, font size: %2, text color: %3", (long)this.fontReference, (long)this.fontSize, (long)this.textColor);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.model != null) {
            this.updateFromModel();
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 2 || modelUpdateEvent.getModelType() == 3) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: 
                case 14: {
                    this.updateFromModel();
                    if (this.parent != null && this.parent.isInstance(32)) {
                        ((ICellManager)((Object)this.parent)).cellChanged(this);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "ImageLabelCellWidget#processModelUpdateEvent updateEvent received but parent is not a cell manager. this: %1 parent: %2", (Object)this, (Object)this.parent);
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "ImageLabelCellWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    private void updateFromModel() {
        if (this.model.getModelType() == 2) {
            this.iconRessourceID = ((ChoiceModelGUI)this.model).getValue();
            this.iconResourcePath = null;
            this.iconType = 0;
        } else if (this.model.getModelType() == 3) {
            this.iconResourcePath = ((LabelModelGUI)((Object)this.model)).getText();
            this.iconRessourceID = -1;
            this.iconType = 0;
        }
    }

    public void cleanUp(boolean bl) {
        this.iconRessourceID = -1;
        this.iconResourcePath = null;
        this.fontReference = -1;
        this.deltaX = 0;
        this.deltaY = 0;
        this.bitmapHeight = -1;
        this.bitmapWidth = -1;
        this.fontSize = -1;
        this.textColor = -1;
        this.fonts = null;
        this.iconType = -1;
        if (this.imageComposite != null) {
            this.imageComposite.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.imageComposite);
            this.imageComposite = null;
        }
        if (this.textClippingComposite != null) {
            this.textClippingComposite.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.textClippingComposite);
            this.textClippingComposite = null;
        }
        super.cleanUp(bl);
    }

    public void render(RedrawContext redrawContext) {
        if (this.iconResourcePath != null) {
            logCh.log(10000000, "ImageLabelCell#render started for icon resource path: %1, icon type: %2", (Object)this.iconResourcePath, (long)this.iconType);
        } else {
            logCh.log(10000000, "ImageLabelCell#render started for icon resource ID: %1, icon type: %2", (long)this.iconRessourceID, (long)this.iconType);
        }
        if (!this.checkComposites()) {
            return;
        }
        if (!this.checkParameters()) {
            return;
        }
        if (this.isCompositeDirty()) {
            this.renderBitmap();
            if (this.iconType == 1 && this.imageComposite.getWidth() > 6) {
                this.renderText(redrawContext);
            }
        }
        if (this.iconResourcePath != null) {
            logCh.log(10000000, "ImageLabelCell#render finished for icon resource path: %1, icon type: %2", (Object)this.iconResourcePath, (long)this.iconType);
        } else {
            logCh.log(10000000, "ImageLabelCell#render finished for icon resource ID: %1, icon type: %2", (long)this.iconRessourceID, (long)this.iconType);
        }
    }

    private boolean checkParameters() {
        if (this.iconRessourceID < 0 && this.iconResourcePath == null) {
            logCh.log(10000000, "ImageLabelCell#checkParameters iconRessourceID is: %1 , iconResourcePath is null, not rendering anything", (long)this.iconRessourceID);
            return false;
        }
        if (this.fontSize <= 0 && this.iconType == 1) {
            logCh.log(10000000, "ImageLabelCell#checkParameters fontSize is: %1 , not rendering anything", (long)this.fontSize);
            return false;
        }
        return true;
    }

    private void renderText(RedrawContext redrawContext) {
        Font font = this.terminal.getFontLoader().getATIPFont(this.fontReference, this.fontSize).getFont();
        logCh.log(100000000, "ImageLabelCellWidget#renderText DrawText: %1", (Object)this.text);
        Bitmap bitmap = this.getRessourceBitmap();
        if (bitmap != null) {
            int n = bitmap.getWidth() - 6;
            if (this.textClippingComposite != null && this.textClippingComposite.getWidth() != n) {
                try {
                    this.textClippingComposite.clearDrawables();
                    this.terminal.getHWGManager().destroyDrawable(this.textClippingComposite);
                    this.textClippingComposite = null;
                }
                catch (RuntimeException runtimeException) {
                    AbstractWidget.logChannel.log(1000, "ImageLabelCellWidget#renderText exception occured composite which couldn't been destroyed: %1\n", (Object)this.textClippingComposite, (Throwable)runtimeException);
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    AbstractWidget.logChannel.log(10000, "ImageLabelCellWidget#renderText tries to render on composite: %1", (long)this.compositeIndex);
                    hWGManager.clearAllMenuLines();
                    AbstractWidget.logChannel.log(10000, "ImageLabelCellWidget#renderText cleared all menulines - try to destroy composite again");
                    hWGManager.destroyDrawable(this.textClippingComposite);
                    this.textClippingComposite = null;
                }
            }
            if (this.textClippingComposite == null) {
                this.textClippingComposite = this.terminal.getHWGManager().getComposite(n, bitmap.getHeight());
            } else {
                this.textClippingComposite.clearDrawables();
            }
            if (this.textElement == null) {
                this.textElement = this.terminal.getHWGManager().getTextElement(font, this.text, this.textColor);
            } else if (this.textElement.getFont() != font) {
                this.textElement.setFont(font);
            }
            if (this.inverse) {
                this.textElement.setColor(-16777216);
            } else {
                this.textElement.setColor(this.textColor);
            }
            this.textElement.setString(this.text);
            this.textClippingComposite.setPosition(this.imageComposite.getPosX() + 3, this.y);
            this.textClippingComposite.addDrawable(this.textElement, 0);
            this.composites[this.compositeIndex].addDrawable(this.textClippingComposite, -10);
            this.textElement.setPosition(this.calculateXOffsetText(), this.calculateYOffsetText(font));
        }
    }

    private void renderBitmap() {
        Bitmap bitmap = this.getRessourceBitmap();
        if (bitmap != null) {
            if (this.imageComposite != null && (this.imageComposite.getWidth() != bitmap.getWidth() || this.imageComposite.getHeight() != bitmap.getHeight())) {
                try {
                    this.imageComposite.clearDrawables();
                    this.terminal.getHWGManager().destroyDrawable(this.imageComposite);
                    this.imageComposite = null;
                }
                catch (RuntimeException runtimeException) {
                    AbstractWidget.logChannel.log(1000, "ImageLabelCellWidget#renderBitmap exception occured composite which couldn't been destroyed: %1\n", (Object)this.imageComposite, (Throwable)runtimeException);
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    AbstractWidget.logChannel.log(10000, "ImageLabelCellWidget#renderBitmap tries to render on composite: %1", (long)this.compositeIndex);
                    hWGManager.clearAllMenuLines();
                    AbstractWidget.logChannel.log(10000, "ImageLabelCellWidget#renderBitmap cleared all menulines - try to destroy composite again");
                    hWGManager.destroyDrawable(this.imageComposite);
                    this.imageComposite = null;
                }
            }
            if (this.imageComposite == null) {
                this.imageComposite = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else {
                this.imageComposite.clearDrawables();
            }
            this.getContentWidth();
            this.imageComposite.setPosition(this.x + this.calculateXOffset(), this.y + this.calculateYOffsetBitmap());
            bitmap.setPosition(0, 0);
            this.imageComposite.addDrawable(bitmap, 0);
            this.composites[this.compositeIndex].addDrawable(this.imageComposite, -1);
        } else {
            logCh.log(10000000, "ImageLabelCellWidget#paint no image to draw currentImage is null");
        }
    }

    protected int calculateXOffsetText() {
        int n = 0;
        if (this.textElement != null) {
            n = this.textElement.getWidth();
        }
        int n2 = this.calculateXOffset() + (this.bitmapWidth / 2 + this.deltaX) - n / 2 - 3;
        return n2;
    }

    protected int calculateYOffsetText(Font font) {
        int n = this.terminal.getStringUtility().calculateBaselineY(this.bitmapHeight, font, 5);
        return n + this.deltaY + this.calculateYOffsetBitmap();
    }

    protected int calculateYOffsetBitmap() {
        if (this.alignmentV == 7) {
            return this.baseLineY - this.bitmapHeight;
        }
        return (this.height - this.bitmapHeight) / 2;
    }

    public void setIconRessourceID(int n) {
        this.iconRessourceID = n;
        this.iconResourcePath = null;
    }

    public void setIconRessourcePath(String string) {
        this.iconResourcePath = string;
        this.iconRessourceID = -1;
    }

    public void setIconType(int n) {
        this.iconType = n;
    }
}

