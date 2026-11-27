/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import java.util.ArrayList;
import fi.hybrid.hwg.Drawable;

public class MultilineLabelWidget
extends LabelWidget
implements MenuItem {
    private ArrayList pageFlipComposites;
    private int lineOffset = 0;
    private int visibleRows = 3;
    private int visibleRowsPerPage = 5;
    protected int noOfComposites = 0;
    protected int widgetID = -1;
    protected boolean eventReceivedWhilePageFlip = false;

    public MultilineLabelWidget() {
        this.role |= 1;
        this.multiLine = true;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.updateText();
        if (this.fixedNumberOfRows > 0) {
            this.initializeComposites(this.fixedNumberOfRows);
        } else {
            this.initializeComposites(this.visibleRowsPerPage);
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    private void initializeComposites(int n) {
        this.composites = new Composite[n];
        this.compositeDirty = new boolean[n];
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.resetComposites();
        this.freeTextElements();
    }

    public boolean isFocusable(int n) {
        return false;
    }

    public void setHighlighted(int n) {
        this.setHighlighted(n >= 0);
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    public int getMaxNumberOfRows() {
        return this.numberOfRows;
    }

    public int getNumberOfRows() {
        return this.numberOfRows;
    }

    public int getRowsToFocus() {
        return this.numberOfRows;
    }

    public void releaseStaticComposites() {
        if (this.noOfComposites > 0 && this.composites != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    hWGManager.releaseMenuLine(this.composites[i]);
                    this.composites[i] = null;
                }
            }
            this.noOfComposites = 0;
        }
    }

    public int releasePreviousLine(int n) {
        if (this.composites != null && this.composites.length > 0) {
            this.terminal.getHWGManager().releaseMenuLine((Composite)this.pageFlipComposites.get(0));
            this.pageFlipComposites.remove(0);
            ++this.lineOffset;
        }
        return 1;
    }

    public int releaseNextLine(int n) {
        if (this.composites != null && this.composites.length > 0) {
            int n2 = this.pageFlipComposites.size() - 1;
            this.terminal.getHWGManager().releaseMenuLine((Composite)this.pageFlipComposites.get(n2));
            this.pageFlipComposites.remove(n2);
        }
        return 1;
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.setBounds(n, n2, n3, n4);
        this.lineOffset = n5;
        this.visibleRows = n6;
        this.setOnScreen(n6 > 0);
        if (this.composites != null && this.composites.length >= n6) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n8 = hWGManager.getLayout().getRowOverall();
            for (int i = 0; i < n6; ++i) {
                this.composites[i] = hWGManager.getMenuLine();
                ++this.noOfComposites;
                this.composites[i].setOpacity(this.opacity);
                this.composites[i].setPosition(0, n2 - hWGManager.getMenuClippingY() + i * n8);
                this.compositeDirty[i] = true;
            }
            this.setInvalid(true);
        } else {
            AbstractWidget.logChannel.log(10000, "MultilineLabelWidget#setPaintArea no composites assigned or composite array too short. composites: %1, visibleRows: %2", (Object)this.composites, (long)n6);
        }
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        this.width = n3;
        this.height = n4;
        this.visibleRows = 1;
        if (this.composites != null && this.composites.length > 0) {
            this.composites[0] = this.terminal.getHWGManager().getMenuLine();
            this.composites[0].setOpacity(this.opacity);
            this.composites[0].setPosition(0, n2);
            if (this.pageFlipComposites == null) {
                this.pageFlipComposites = new ArrayList(this.visibleRowsPerPage);
            }
            this.pageFlipComposites.add(this.pageFlipComposites.size(), this.composites[0]);
            this.lineOffset = n;
            this.setOnScreen(true);
            this.setCompositeDirty(0);
        }
        return 1;
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        this.width = n3;
        this.height = n4;
        this.visibleRows = 1;
        if (this.composites != null && this.composites.length > 0) {
            this.composites[0] = this.terminal.getHWGManager().getMenuLine();
            this.composites[0].setOpacity(this.opacity);
            this.composites[0].setPosition(0, n2 - n5);
            if (this.pageFlipComposites == null) {
                this.pageFlipComposites = new ArrayList(this.visibleRowsPerPage);
            }
            this.pageFlipComposites.add(0, this.composites[0]);
            this.lineOffset = n;
            this.setOnScreen(true);
            this.setCompositeDirty(0);
        }
        return 1;
    }

    public void render(RedrawContext redrawContext) {
        if (this.textElements != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            Font font = redrawContext.getCurrentFont();
            int n = this.terminal.getStringUtility().calculateBaselineY(this.terminal.getLayout().getRowHeight(), font, 5);
            int n2 = redrawContext.getColor(this.getCurrentVisState());
            TextElement textElement;
            int n3 = 0;
            String string = this.text;
            for (int i = this.lineOffset; i < this.textElements.length && i < this.lineOffset + this.visibleRows; ++i) {
                if (this.compositeDirty[n3]) {
                    this.composites[n3].clearDrawables();
                    if (this.multiLineParts != null) {
                        string = this.multiLineParts[i];
                    }
                    if (string == null) {
                        string = "";
                    }
                    if (this.textElements[i] == null) {
                        textElement = this.textElements[i] = hWGManager.getTextElement(font, string, n2);
                    } else {
                        textElement = this.textElements[i];
                        if (textElement.getFont() != font) {
                            textElement.setFont(font);
                        }
                        textElement.setString(string);
                        textElement.setColor(n2);
                    }
                    if (textElement.getWidth() > this.width) {
                        this.terminal.getStringUtility().abbreviateText(string, textElement, this.width);
                    } else {
                        textElement.enableFade(false);
                    }
                    textElement.setPosition(0, n);
                    this.composites[n3].addDrawable(textElement, 0);
                    ++n3;
                }
            }
        }
    }

    public int getSelected() {
        return -1;
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public void setVisibleRowsPerPage(int n) {
        this.visibleRowsPerPage = n;
    }

    public void comboBoxOpened(boolean bl) {
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void preparePageFlipAnimation(int n) {
        if (this.composites != null && this.composites.length >= n) {
            if (this.pageFlipComposites == null) {
                this.pageFlipComposites = new ArrayList(n);
            }
            for (int i = 0; i < n; ++i) {
                if (this.composites[i] != null) {
                    this.pageFlipComposites.add(this.composites[i]);
                    this.composites[i] = null;
                }
            }
        }
        this.eventReceivedWhilePageFlip = false;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.terminal.getAnimationController().isAnimationRunning(0)) {
            this.eventReceivedWhilePageFlip = true;
            if (this.parent != null && this.parent.isInstance(2)) {
                AbstractWidget.logChannel.log(10000000, "MultilineLabel#processModelUpdateEvent calling sizeChanged at menu");
                ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
            }
        } else {
            super.processModelUpdateEvent(modelUpdateEvent);
        }
    }

    public void processTextReplacementUpdateEvent() {
        if (this.terminal.getAnimationController().isAnimationRunning(0)) {
            this.eventReceivedWhilePageFlip = true;
            if (this.parent != null && this.parent.isInstance(2)) {
                AbstractWidget.logChannel.log(10000000, "MultilineLabel#processModelUpdateEvent calling sizeChanged at menu");
                ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
            }
        } else {
            super.processTextReplacementUpdateEvent();
        }
    }

    public void notifyFocusedPosition(int n) {
    }

    public void pageFlipStopped() {
        if (this.pageFlipComposites != null) {
            int n = this.pageFlipComposites.size();
            Composite composite;
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < n; ++i) {
                composite = (Composite)this.pageFlipComposites.get(n - 1 - i);
                if (composite != null) {
                    hWGManager.releaseMenuLine(composite);
                }
            }
            this.pageFlipComposites.clear();
        }
        if (this.composites != null && this.composites.length > 0) {
            this.composites[0] = null;
        }
        if (this.eventReceivedWhilePageFlip) {
            this.updateText(false);
            this.eventReceivedWhilePageFlip = false;
        }
    }

    protected void updateText() {
        this.updateText(true);
    }

    private void updateText(boolean bl) {
        int n = this.numberOfRows;
        super.updateText();
        if (this.textElements != null) {
            for (int i = 1; i < this.textElements.length; ++i) {
                this.setCompositeDirty(i);
            }
        }
        if (bl && n != this.numberOfRows) {
            AbstractWidget.logChannel.log(10000000, "MultilineLabel#updateText calling sizeChanged at menu, numberOfRows: %1 numberOfRowsBefore: %2", (long)this.numberOfRows, (long)n);
            ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
        }
    }

    public void setOpacity(final float n) {
        super.setOpacity(n);
        if (this.pageFlipComposites != null && this.pageFlipComposites.size() > 0) {
            for (int size = this.pageFlipComposites.size(), i = 0; i < size; ++i) {
                ((Composite)this.pageFlipComposites.get(i)).setOpacity(n);
            }
        }
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl) {
            AbstractWidget.logChannel.log(10000000, "MultilineLabel#setVisible visibility changes visible: %1", bl);
            super.setVisible(bl);
            if (this.parent != null && this.parent.isInstance(2)) {
                ((IMenuManager)((Object)this.parent)).visibilityChanged(this);
            }
        }
    }

    public boolean supportsToolTip() {
        return false;
    }

    public void showToolTip(int n, int n2, boolean bl) {
        AbstractWidget.logChannel.log(10000000, "MultilinLabelWidget#showToolTip method must be overwritten to show tooltip");
    }

    public void setWidgetID(int n) {
        this.widgetID = n;
    }

    public int getWidgetID() {
        return this.widgetID;
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        nArray[0] = n;
        nArray[1] = nArray[0];
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 + n3;
        }
        return nArray;
    }
}

