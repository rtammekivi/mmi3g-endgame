/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Resource;
import fi.hybrid.hwg.TextElement;

public class SideBarChoiceWidget
extends AbstractWidget
implements SideBarItem,
Alignment {
    private int[] textLineCoordinates = null;
    private int[] bitmapPositions = null;
    private int[] textIDs = null;
    private int textAlignment = 2;
    private int selectedIndex = 0;
    private String currentText = "";
    private TextElement textElement = null;
    private int visibilityType = 2;
    private int itemID = 0;
    private static final int COMPOSITE_BITMAP = 1;
    private boolean processStateChange = false;

    public SideBarChoiceWidget() {
        this.role |= 0x800;
    }

    public SideBarChoiceWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 2;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.model != null && this.model.getModelType() == 2) {
            this.updateValue(this.model.getModelType());
        }
        this.setCompositesDirty(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        if (this.textElement != null) {
            this.terminal.getHWGManager().destroyDrawable(this.textElement);
            this.textElement = null;
        }
        this.propagateDisconnecting();
    }

    public int getRightEdge() {
        return 0;
    }

    public void setContent(int[] nArray) {
        this.textIDs = nArray;
    }

    public void setTextPositions(int[] nArray) {
        this.textLineCoordinates = nArray;
    }

    public void setBitmapPositions(int[] nArray) {
        this.bitmapPositions = nArray;
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            int i = this.selectedIndex << 1;
            this.compositeID = redrawContext.getCompositeID();
            Composite compositeInitializeDefaultComposite = initializeDefaultComposite(redrawContext, 30);
            if (this.textLineCoordinates != null) {
                Font currentFont = redrawContext.getCurrentFont();
                if (this.textElement == null) {
                    this.textElement = this.terminal.getHWGManager().getTextElement(currentFont, this.currentText, redrawContext.getColor(getCurrentVisState()));
                    compositeInitializeDefaultComposite.addDrawable(this.textElement, 0);
                } else {
                    this.textElement.setColor(redrawContext.getColor(getCurrentVisState()));
                    this.textElement.setString(this.currentText);
                }
                this.textElement.setPosition(getTextXOffset(this.textLineCoordinates[0], this.textElement), this.textLineCoordinates[1]);
            }
            if (this.bitmapIndices != null && this.selectedIndex < this.bitmapIndices.length) {
                Bitmap bitmap;
                if (this.processStateChange) {
                    bitmap = getBitmap((this.selectedIndex << 2) + getCurrentVisState());
                } else {
                    bitmap = getBitmap(this.selectedIndex);
                }
                HWGManager hWGManager = this.terminal.getHWGManager();
                int width = bitmap.getWidth();
                int height = bitmap.getHeight();
                if (this.composites[1] != null) {
                    this.composites[1].clearDrawables();
                    int width2 = this.composites[1].getWidth();
                    int height2 = this.composites[1].getHeight();
                    if (width2 < width || height2 < height) {
                        this.composites[0].removeDrawable(this.composites[1]);
                        hWGManager.destroyDrawable(this.composites[1]);
                        this.composites[1] = null;
                    }
                }
                if (this.composites[1] == null) {
                    this.composites[1] = hWGManager.getComposite(width, height);
                    this.composites[0].addDrawable(this.composites[1], 0);
                }
                this.composites[1].addDrawable(bitmap, 0);
                this.composites[1].setOpacity(this.opacity);
                if (i + 1 < this.bitmapPositions.length) {
                    this.composites[1].setPosition(this.bitmapPositions[i], this.bitmapPositions[i + 1]);
                }
            }
        }
    }

    public boolean isFocusable() {
        return true;
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl) {
            this.setCompositeDirty(0);
        }
        super.setEnabled(bl);
    }

    public void setHighlighted(boolean bl) {
        if (this.isHighlighted() != bl) {
            this.setCompositeDirty(0);
        }
        super.setHighlighted(bl);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 14: {
                if (this.model != null) {
                    this.updateValue(modelUpdateEvent.getModelType());
                    break;
                }
                AbstractWidget.logChannel.log(10000, "SideBarChoiceWidgetEvolution#processModelUpdateEvent no model connected but updateEvent received");
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                this.setCompositeDirty(0);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "SideBarChoiceWidgetEvolution#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    private void updateValue(int n) {
        if (this.model.getModelType() == 2) {
            this.selectedIndex = ((ChoiceModelGUI)this.model).getValue();
            if (0 <= this.selectedIndex && this.selectedIndex < this.textIDs.length) {
                this.currentText = this.screenFactory.getText(this.textIDs[this.selectedIndex]);
            } else {
                this.currentText = "";
            }
        } else {
            this.currentText = "";
            AbstractWidget.logChannel.log(10000, "SideBarChoiceWidgetEvolution#updateValue wrong model type connected. ModeType must be %1 but is %2", 2L, (long)this.model.getModelType());
        }
        this.setCompositeDirty(0);
    }

    private int getTextXOffset(int n, TextElement textElement) {
        int n2 = 0;
        switch (this.textAlignment) {
            case 1: {
                return n;
            }
            case 2: {
                n2 = textElement.getWidth();
                return this.width / 2 - n2 / 2;
            }
            case 3: {
                n2 = textElement.getWidth();
                return this.width - n2;
            }
        }
        AbstractWidget.logChannel.log(10000, "SideBarChoiceWidget#getTextXOffset unknown or unsupported alignment set: %1 - just horizontal alignments supported", (long)this.textAlignment);
        return 0;
    }

    public void setTextAlignment(int n) {
        this.textAlignment = n;
    }

    public void setActive(boolean bl) {
        super.setActive(bl);
        if (this.hasState(3)) {
            this.setCompositeDirty(0);
        }
    }

    public void setOnScreen(boolean bl) {
        super.setOnScreen(bl);
        this.processVisibility();
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        this.processVisibility();
    }

    private void processVisibility() {
        if (this.composites[0] != null) {
            if (this.hasState(3)) {
                this.terminal.getHWGManager().addDrawable(this.composites[0], 30, this.compositeID);
                this.setCompositeDirty(0);
            } else {
                this.terminal.getHWGManager().releaseDrawable(this.composites[0], this.compositeID);
            }
        }
    }

    public void setClosedConsumerActive(boolean bl) {
    }

    public void setClosedConsumer(boolean bl) {
    }

    public boolean isClosedConsumer() {
        return false;
    }

    public void setVisibility(int n) {
        this.visibilityType = n;
    }

    public int getVisibility() {
        return this.visibilityType;
    }

    public boolean isSelected() {
        return false;
    }

    public void setItemID(int n) {
        this.itemID = n;
    }

    public int getItemID() {
        return this.itemID;
    }

    public void itemFocused(int n) {
    }

    public void setProcessStateChange(boolean bl) {
        this.processStateChange = bl;
    }
}

