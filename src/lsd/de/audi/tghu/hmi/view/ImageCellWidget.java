/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;

public class ImageCellWidget
extends AbstractCellWidget {
    public static final int STATE_NO_CHANGE = 0;
    public static final int STATE_IMAGE_CHANGE = 1;
    public static final int STATE_COLOR_CHANGE = 2;
    protected int processStateChange = 0;
    protected int bitmapIndex = 0;
    protected int bitmapID = -1;
    protected String bitmapPath = null;
    protected Composite imageComposite;
    private int modulateColor = -1;
    private int bitmapFormat = 1;

    public ImageCellWidget() {
        super(3);
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        if (super.model != null) {
            this.updateValue();
        }
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }

    public int getContentWidth() {
        if (!this.checkParameters()) {
            return 0;
        }
        return this.getCurrentBitmap().getWidth();
    }

    protected boolean checkParameters() {
        if (this.bitmapID == -1 && this.bitmapPath == null && this.bitmapIndex == -1) {
            return false;
        }
        if (this.bitmapID == -1 && this.bitmapPath == null) {
            if (this.bitmapIndices == null || this.bitmapIndex < 0) {
                return false;
            }
            if (this.processStateChange == 1) {
                if (this.bitmapIndex + this.getCurrentVisState() >= this.bitmapIndices.length) {
                    return false;
                }
                if (this.bitmapIndices[this.bitmapIndex + this.getCurrentVisState()] == -1) {
                    return false;
                }
            } else {
                if (this.bitmapIndex >= this.bitmapIndices.length) {
                    return false;
                }
                if (this.bitmapIndices[this.bitmapIndex] == -1) {
                    return false;
                }
            }
        }
        return true;
    }

    public void setProcessStateChange(boolean bl) {
        this.processStateChange = bl ? 1 : 0;
    }

    public void setColorStateChange() {
        this.processStateChange = STATE_COLOR_CHANGE;
    }

    public void setBitmapFormat(int n) {
        this.bitmapFormat = n;
    }

    public void setValue(int n) {
        this.bitmapIndex = n;
    }

    public void render(RedrawContext redrawContext) {
        if (!this.checkParameters()) {
            return;
        }
        if (!this.checkComposites()) {
            return;
        }
        if (this.isCompositeDirty()) {
            Bitmap bitmap = this.getCurrentBitmap();
            if (this.modulateColor != -1) {
                bitmap.setModulateColor(this.modulateColor);
            }
            if (this.imageComposite == null) {
                this.imageComposite = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else if (this.imageComposite.getWidth() != bitmap.getWidth() || this.imageComposite.getHeight() != bitmap.getHeight()) {
                AbstractWidget.logChannel.log(10000000, "ImageCellWidget#render changing composite size, destroy current one, create new one");
                HWGManager hWGManager = this.terminal.getHWGManager();
                try {
                    this.imageComposite.clearDrawables();
                    hWGManager.destroyDrawable(this.imageComposite);
                    this.imageComposite = null;
                }
                catch (RuntimeException runtimeException) {
                    AbstractWidget.logChannel.log(1000, "ImageCellWidget#renderBitmap exception occured composite which couldn't been destroyed: %1\n", (Object)this.imageComposite, (Throwable)runtimeException);
                    AbstractWidget.logChannel.log(10000, "ImageCellWidget#renderBitmap tries to render on composite: %1", (long)this.compositeIndex);
                    hWGManager.clearAllMenuLines();
                    AbstractWidget.logChannel.log(10000, "ImageCellWidget#renderBitmap cleared all menulines - try to destroy composite again");
                    hWGManager.destroyDrawable(this.imageComposite);
                    this.imageComposite = null;
                }
                this.imageComposite = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else {
                this.imageComposite.clearDrawables();
            }
            int n = this.calculateXOffset();
            int n2 = this.calculateYOffset(bitmap);
            this.imageComposite.setPosition(this.x + n, this.y + n2);
            bitmap.setPosition(0, 0);
            if (this.processStateChange == 2) {
                bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState()));
            }
            this.imageComposite.addDrawable(bitmap, 0);
            this.composites[this.compositeIndex].addDrawable(this.imageComposite, 0);
        }
    }

    private int calculateYOffset(Bitmap bitmap) {
        if (this.alignmentV == 7) {
            return this.baseLineY - bitmap.getHeight();
        }
        return (this.height - bitmap.getHeight()) / 2;
    }

    private Bitmap getCurrentBitmap() {
        if (AbstractWidget.hmiService != null) {
            if (this.bitmapPath != null) {
                return (Bitmap)AbstractWidget.hmiService.getImage(this.bitmapPath, this.terminal.getTerminalID(), 1);
            }
            if (this.bitmapID >= 0) {
                return this.terminal.getHWGManager().getBitmap(this.bitmapID, 1);
            }
        } else {
            AbstractWidget.logChannel.log(100000, "ImageCellWidget#render hmiService is %1 (null), returned bitmap may be wrong.", (Object)AbstractWidget.hmiService);
        }
        if (this.processStateChange == 1) {
            return this.getBitmap(this.bitmapIndex + this.getCurrentVisState());
        }
        return this.getBitmap(this.bitmapIndex, this.bitmapFormat);
    }

    protected void destroyHWGElements() {
        if (this.imageComposite != null) {
            this.imageComposite.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.imageComposite);
            this.imageComposite = null;
        }
    }

    public void setBitmapID(int n) {
        this.bitmapID = n;
    }

    public void setBitmapPath(String string) {
        this.bitmapPath = string;
    }

    public void setModulateColor(int n) {
        this.modulateColor = n;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 3) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: 
                case 14: {
                    this.updateValue();
                    if (this.parent != null && this.parent.isInstance(32)) {
                        ((ICellManager)((Object)this.parent)).cellChanged(this);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "ImageCellWidget#processModelUpdateEvent updateEvent received but parent is not a cell manager. this: %1 parent: %2", (Object)this, (Object)this.parent);
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "ImageCellWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    protected void updateValue() {
        if (this.model != null) {
            this.setBitmapPath(((LabelModelGUI)((Object)this.model)).getText());
        }
    }

    public void cleanUp(boolean bl) {
        this.bitmapIndex = 0;
        this.processStateChange = 0;
        this.bitmapID = -1;
        this.bitmapPath = null;
        if (this.imageComposite != null) {
            this.imageComposite.clearDrawables();
            this.destroyHWGElements();
        }
        super.cleanUp(bl);
    }
}

