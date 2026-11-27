/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractSideBarMenuWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class SideBarRangeActionWidget
extends AbstractWidget
implements SideBarItem,
Alignment {
    private static final char LINE_BREAK_SIGN = '\n';
    private int[] textLineCoordinates = null;
    private int[] bitmapCoordinates = null;
    private TextElement[] textElements = null;
    private int textId = 0;
    private String text = null;
    private TextElement currentTextElement = null;
    private boolean closedConsumer = false;
    private boolean consumeTurnEvent = false;
    private int step = 1;
    private int textAlignment = 1;
    private int visibilityType = 2;
    private int itemID = 0;
    private boolean directResponse = false;

    public SideBarRangeActionWidget() {
        this.role |= 0x800;
    }

    public SideBarRangeActionWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.model != null) {
            if (this.model.getModelType() == 5) {
                this.step = ((RangeModelGUI)this.model).getStep();
            }
            this.updateValue();
        } else {
            this.consumeTurnEvent = false;
        }
        this.text = abstractScreenFactory.getText(this.textId);
        int n = this.splitText();
        if (this.textLineCoordinates != null && this.textLineCoordinates.length != n << 1) {
            AbstractWidget.logChannel.log(1000000, "SideBarRangeActionWidgetEvolution#connected Configured line numbers: %1 doesn't match number of lines after split: %2", (long)this.textLineCoordinates.length, (long)(n << 1));
        }
        this.setCompositesDirty(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.textElements != null) {
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    hWGManager.destroyDrawable(this.textElements[i]);
                }
            }
            this.textElements = null;
        }
        if (this.currentTextElement != null) {
            hWGManager.destroyDrawable(this.currentTextElement);
            this.currentTextElement = null;
        }
        this.propagateDisconnecting();
    }

    public void setTextId(int n) {
        this.textId = n;
    }

    public void setTextPositions(int[] nArray) {
        this.textLineCoordinates = nArray;
    }

    public int getRightEdge() {
        return 0;
    }

    public void setBitmapPosition(int n, int n2) {
        if (this.bitmapCoordinates == null) {
            this.bitmapCoordinates = new int[2];
        }
        this.bitmapCoordinates[0] = n;
        this.bitmapCoordinates[1] = n2;
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            this.compositeID = redrawContext.getCompositeID();
            Composite composite = this.initializeDefaultComposite(redrawContext, 30);
            composite.clearDrawables();
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (this.textLineCoordinates != null) {
                if (this.textElements != null) {
                    int n = this.textLineCoordinates.length < this.textElements.length ? this.textLineCoordinates.length : this.textElements.length;
                    for (int i = 0; i < n; ++i) {
                        TextElement textElement = this.textElements[i];
                        composite.addDrawable(textElement, 0);
                        int n2 = this.textLineCoordinates[i << 1];
                        int n3 = this.textLineCoordinates[(i << 1) + 1];
                        textElement.setPosition(this.getTextXOffset(n2, textElement), n3);
                        textElement.setColor(redrawContext.getColor(this.getCurrentVisState()));
                    }
                } else {
                    if (this.currentTextElement == null) {
                        this.currentTextElement = hWGManager.getTextElement(redrawContext.getCurrentFont(), this.text, redrawContext.getColor(this.getCurrentVisState()));
                    }
                    composite.addDrawable(this.currentTextElement, 0);
                    this.currentTextElement.setPosition(this.getTextXOffset(this.textLineCoordinates[0], this.currentTextElement), this.textLineCoordinates[1]);
                    this.currentTextElement.setColor(redrawContext.getColor(this.getCurrentVisState()));
                }
            }
            if (this.bitmapCoordinates != null) {
                Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
                bitmap.setPosition(this.bitmapCoordinates[0], this.bitmapCoordinates[1]);
                composite.addDrawable(bitmap, 0);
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

    public void keyPressed(final KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.hasState(36)) {
            if (super.model != null) {
                switch (super.model.getModelType()) {
                    case 1:
                    case 5: {
                        final int keyCode = keyEvent.getKeyCode();
                        if (keyCode == 17) {
                            keyEvent.consume();
                            final ButtonModelGUI buttonModelGUI = (ButtonModelGUI)super.model;
                            buttonModelGUI.keyPressed();
                            buttonModelGUI.keyTyped();
                            if (this.directResponse) {
                                this.consumeTurnEvent = !this.consumeTurnEvent;
                                if (super.parent != null && super.parent.isInstance(4096)) {
                                    ((ISideBarMenuManager)super.parent).selectionChanged(this);
                                }
                            }
                        }
                        else {
                            if (this.consumeTurnEvent && keyCode == 15) {
                                keyEvent.consume();
                                final ButtonModelGUI buttonModelGUI = (ButtonModelGUI)super.model;
                                buttonModelGUI.keyReleased();
                                if (this.directResponse) {
                                    this.consumeTurnEvent = !this.consumeTurnEvent;
                                    if (super.parent != null && super.parent.isInstance(4096)) {
                                        ((ISideBarMenuManager)super.parent).selectionChanged(this);
                                    }
                                }
                            }
                        }
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "SideBarRangeActionWidgetEvolution#keyPressed unknown model type connected: %1", super.model.getModelType());
                        break;
                    }
                }
            }
            else {
                AbstractWidget.logChannel.log(10000, "SideBarRangeActionWidgetEvolution#keyPressed There's no model connceted");
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (((AbstractSideBarMenuWidget)this.parent).getOpenCloseBehavior() == 5) {
            this.keyPressed(keyEvent);
        } else if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            keyEvent.consume();
            AbstractWidget.logChannel.log(10000000, "SideBarRangeActionWidgetEvolution#keyReleased Event consumed - no further action");
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.consumeTurnEvent && !wheelButtonEvent.isConsumed() && this.hasState(36)) {
            wheelButtonEvent.consume();
            if (this.model != null) {
                if (this.model.getModelType() == 5) {
                    RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
                    int n = wheelButtonEvent.getDirection();
                    int n2 = wheelButtonEvent.getClickCount() * this.step;
                    if (n == 1) {
                        rangeModelGUI.decrement(n2);
                    } else {
                        rangeModelGUI.increment(n2);
                    }
                } else {
                    AbstractWidget.logChannel.log(10000, "SideBarRangeActionWidgetEvolution#keyTyped connected model type cannot process turn events. Connected model type: %1", (long)this.model.getModelType());
                }
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarRangeActionWidgetEvolution#keyPressed There's no model connceted");
            }
        }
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
        AbstractWidget.logChannel.log(10000, "SideBarRangeActionWidget#getTextXOffset unknown or unsupported alignment set: %1 - just horizontal alignments supported", (long)this.textAlignment);
        return 0;
    }

    public void setTextAlignment(int n) {
        this.textAlignment = n;
    }

    private int splitText() {
        if (this.text == null) {
            return 0;
        }
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        if (this.text.length() > 0) {
            while (n < this.text.length()) {
                if ((n2 = this.text.indexOf(10, n)) == -1) {
                    break;
                }
                n = n2 + 1;
                ++n3;
            }
        }
        if (n3 > 0) {
            this.textElements = new TextElement[n3 + 1];
        }
        n = 0;
        n2 = 0;
        if (this.textElements != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.textElements.length && n < this.text.length(); ++i) {
                n2 = this.text.indexOf(10, n);
                this.textElements[i] = hWGManager.getTextElement(this.getFont(0), "", 0);
                if (n2 == -1) {
                    this.textElements[i].setString(this.text.substring(n, this.text.length()));
                    break;
                }
                this.textElements[i].setString(this.text.substring(n, n2));
                n = n2 + 1;
            }
        }
        return n3 + 1;
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        this.processVisibility();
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

    public void setVisibility(int n) {
        this.visibilityType = n;
    }

    public int getVisibility() {
        return this.visibilityType;
    }

    public void setClosedConsumerActive(boolean bl) {
        this.consumeTurnEvent = bl;
    }

    public void setClosedConsumer(boolean bl) {
        this.closedConsumer = bl;
    }

    public boolean isClosedConsumer() {
        return this.closedConsumer;
    }

    public boolean isSelected() {
        return this.consumeTurnEvent;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                if (!(this.parent == null || !this.parent.isInstance(4096))) {
                    ((ISideBarMenuManager)((Object)this.parent)).selectionChanged(this);
                }
                break;
            }
            case 2: {
                AbstractWidget.logChannel.log(10000000, "SideBarRangeActionWidgetEvolution#processModelUpdateEvent status changed event received, do nothing");
                break;
            }
            default: {
                AbstractWidget.logChannel.log(100000, "SideBarRangeActionWidgetEvolution#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    private void updateValue() {
        if (this.model != null) {
            this.consumeTurnEvent = ((ButtonModelGUI)this.model).getPressed();
        }
    }

    public void setItemID(int n) {
        this.itemID = n;
    }

    public int getItemID() {
        return this.itemID;
    }

    public void itemFocused(int n) {
    }

    public void setDirectResponse(boolean bl) {
        this.directResponse = bl;
    }
}

