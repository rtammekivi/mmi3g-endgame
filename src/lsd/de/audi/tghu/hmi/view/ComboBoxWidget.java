/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractComboBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.TextToolExport;

public class ComboBoxWidget
extends AbstractLineWidget
implements TimerListener,
TextToolExport {
    protected static final long CLOSING_TIME = 5000L;
    protected Timer closingTimer = null;
    protected int focusedIndex = 0;
    protected int selectedIndex = 0;
    protected AbstractComboBoxCellWidget comboBoxCell = null;
    private LabelCellWidget labelCell = null;
    private int labelTextId = -1;
    protected int[] content = null;
    private boolean[] contentEnabled = null;
    private int[] mapping = null;
    protected boolean open = false;
    private boolean wasOpen = false;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        LineDescription[] lineDescriptionArray = hMITerminalImpl.getLayout().getLineDescription(2);
        this.initializeCells(lineDescriptionArray);
        this.setCurrentLineDescription(lineDescriptionArray[0]);
        if (this.model != null) {
            this.open = false;
            this.wasOpen = false;
            this.updateValue();
            if (this.closingTimer == null) {
                this.closingTimer = new Timer(5000L, true, new TimerSyncer(this));
            }
            if (this.comboBoxCell != null) {
                this.comboBoxCell.setOpen(this.open);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ComboBoxWidget#connected - no model present, model is null");
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.comboBoxCell != null) {
            this.comboBoxCell.setVisible(this.isVisible());
        }
    }

    public void disconnecting() {
        if (this.closingTimer != null) {
            this.closingTimer.cancel();
        }
        super.disconnecting();
    }

    public void setContent(int[] nArray, int[] nArray2) {
        this.mapping = nArray;
        this.content = nArray2;
    }

    public void setContent(int[] nArray) {
        this.content = nArray;
    }

    public void setContentEnabled(int n, boolean bl) {
        if (this.contentEnabled == null) {
            this.contentEnabled = new boolean[this.content.length];
            for (int i = 0; i < this.contentEnabled.length; ++i) {
                this.contentEnabled[i] = true;
            }
        }
        if (this.contentEnabled.length < this.content.length) {
            AbstractWidget.logChannel.log(1000000, "ComboBoxWidget#setContentEnabled contentEnbaled array has just %1 but should have %2 entries.", (long)this.contentEnabled.length, (long)this.content.length);
        }
        if (0 <= n && n < this.contentEnabled.length) {
            this.contentEnabled[n] = bl;
        }
    }

    public boolean isContentEnabled(int n) {
        if (this.contentEnabled == null || 0 < n || n >= this.contentEnabled.length) {
            return true;
        }
        return this.contentEnabled[n];
    }

    protected void setCurrentLineDescription(final LineDescription currentLineDescription) {
        super.setCurrentLineDescription(currentLineDescription);
        this.labelCell = (LabelCellWidget)super.cells[0];
        this.comboBoxCell = (AbstractComboBoxCellWidget)super.cells[1];
        if (this.labelCell != null) {
            this.labelCell.setTextId(this.labelTextId);
            this.labelCell.setAlignment(1, 0, 0, -1);
        }
        if (this.comboBoxCell != null) {
            if (super.multicolorBitmaps != null) {
                final int colorScheme = super.terminal.getRedrawContext().getColorScheme();
                if (super.multicolorBitmaps.length > colorScheme) {
                    super.bitmapIndices = super.multicolorBitmaps[colorScheme];
                }
            }
            this.comboBoxCell.setFontIndex(1);
            this.comboBoxCell.setBitmaps(super.bitmapIndices);
            this.comboBoxCell.setContent(this.content);
            this.updateValue();
        }
    }

    public void setLabelId(int n) {
        this.labelTextId = n;
    }

    public void setEnabled(boolean bl) {
        super.setEnabled(bl);
        if (!bl) {
            this.open = false;
            if (this.closingTimer != null) {
                this.closingTimer.cancel();
            }
            this.comboBoxClosing();
            if (this.comboBoxCell != null) {
                this.comboBoxCell.setOpen(false);
            }
        }
    }

    public int getSizeForTabulator(int n) {
        int n2 = 0;
        if (this.comboBoxCell != null && n == 3) {
            n2 = this.comboBoxCell.getSize();
        }
        AbstractWidget.logChannel.log(100000000, "ComboBoxWidget#getSizeForTabulator width: %1", (long)n2);
        return n2;
    }

    public void cancelTimer(Timer timer) {
    }

    public void comboBoxOpened(boolean bl) {
        if (bl) {
            if (this.open) {
                this.wasOpen = true;
            } else {
                this.setCompositeDirty(0);
            }
        } else if (this.wasOpen) {
            this.wasOpen = false;
        } else {
            this.setCompositeDirty(0);
        }
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.closingTimer)) {
            this.open = false;
            this.comboBoxClosing();
            this.comboBoxCell.setOpen(this.open);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.hasState(36)) {
            int n = keyEvent.getKeyCode();
            if (this.model != null && this.comboBoxCell != null && this.content != null && this.content.length > 0) {
                if (this.open) {
                    if (n == 17) {
                        if (this.isContentEnabled(this.focusedIndex)) {
                            if (this.mapping == null) {
                                ((ChoiceModelGUI)this.model).itemSelected(this.focusedIndex, this.terminal.getTerminalID());
                            } else {
                                ((ChoiceModelGUI)this.model).itemSelected(this.mapping[this.focusedIndex], this.terminal.getTerminalID());
                            }
                            this.open = false;
                            if (this.closingTimer != null) {
                                this.closingTimer.cancel();
                            }
                            this.comboBoxClosing();
                        } else if (this.closingTimer != null) {
                            this.closingTimer.restart();
                        }
                        keyEvent.consume();
                    } else if (n == 15) {
                        this.open = false;
                        if (this.closingTimer != null) {
                            this.closingTimer.cancel();
                        }
                        this.comboBoxClosing();
                        keyEvent.consume();
                    }
                } else if (n == 17) {
                    if (this.content != null && this.content.length > 1) {
                        this.open = true;
                        this.focusedIndex = this.selectedIndex;
                        this.comboBoxCell.setFocused(this.focusedIndex);
                        this.comboBoxOpenUp();
                        if (this.closingTimer != null) {
                            this.closingTimer.restart();
                        }
                    }
                    keyEvent.consume();
                }
                this.comboBoxCell.setOpen(this.open);
            } else {
                AbstractWidget.logChannel.log(10000, "ComboBoxWidget#keyPressed cannot process keyPressed event model: %1 comboBoxCell: %2 content: %3", (Object)this.model, (Object)this.comboBoxCell, (Object)this.content);
            }
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (this.comboBoxCell != null) {
            this.comboBoxCell.setVisible(bl);
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.open) {
            if (this.comboBoxCell.isOpening()) {
                wheelButtonEvent.consume();
                return;
            }
            if (this.content != null) {
                int n = wheelButtonEvent.getDirection();
                int n2 = wheelButtonEvent.getClickCount();
                if (n == 0) {
                    this.focusedIndex -= n2;
                    if (this.focusedIndex < 0) {
                        this.focusedIndex = 0;
                    }
                } else {
                    this.focusedIndex += n2;
                    if (this.focusedIndex >= this.content.length) {
                        this.focusedIndex = this.content.length - 1;
                    }
                }
                this.comboBoxCell.setFocused(this.focusedIndex);
                this.comboBoxCell.setScrollMarkers();
                this.comboBoxCell.setInvalid(true);
                if (this.closingTimer != null) {
                    this.closingTimer.restart();
                }
                wheelButtonEvent.consume();
            }
        } else if (this.comboBoxCell.isAnimating()) {
            wheelButtonEvent.consume();
            return;
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 2) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue();
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "ComboBoxWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
            this.setCompositeDirty(0);
        }
    }

    private void comboBoxClosing() {
        this.setCompositeDirty(0);
    }

    protected void comboBoxOpenUp() {
        this.setCompositeDirty(0);
    }

    private void updateValue() {
        if (this.model != null && this.comboBoxCell != null) {
            int n = ((ChoiceModelGUI)this.model).getValue();
            if (this.mapping != null) {
                int n2 = -1;
                for (int i = 0; i < this.mapping.length; ++i) {
                    if (n == this.mapping[i]) {
                        n2 = i;
                        break;
                    }
                }
                if (n2 >= 0) {
                    this.selectedIndex = n2;
                } else {
                    AbstractWidget.logChannel.log(100000000, "ComboBoxWidget#updateValue invalid mapping index: %1 ", (long)n2);
                }
            } else if (this.content != null && 0 <= n && n < this.content.length) {
                this.selectedIndex = n;
            } else {
                AbstractWidget.logChannel.log(100000000, "ComboBoxWidget#updateValue invalid value: %1 ", (long)n);
            }
            this.comboBoxCell.setSelectedIndex(this.selectedIndex);
            this.setCompositeDirty(0);
        }
    }

    protected void afterPaint(RedrawContext redrawContext) {
        super.afterPaint(redrawContext);
        if (this.comboBoxCell.isAnimating()) {
            this.setInvalid(true);
            if (!this.open) {
                this.setCompositeDirty(0);
            }
        }
    }

    public void setOpacity(float f) {
        if (this.open) {
            if (this.terminal.getAnimationController().isAnimationRunning(4)) {
                super.setOpacity(f);
                this.comboBoxCell.setOpacity(f);
            }
        } else if (this.comboBoxCell.isAnimating()) {
            if (this.terminal.getAnimationController().isAnimationRunning(4)) {
                super.setOpacity(f);
                this.comboBoxCell.setOpacity(f);
            }
        } else {
            super.setOpacity(f);
        }
    }

    protected void releaseCells() {
        super.releaseCells();
        this.labelCell = null;
        this.comboBoxCell = null;
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        int n4 = layout.getDistance(28);
        int n5 = layout.getDistance(31);
        int n6 = layout.getDistance(29);
        nArray[0] = n - n4 - n5 - 3 * n6;
        nArray[1] = nArray[0];
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 + n3 - n4 - n5 - 3 * n6;
        }
        return nArray;
    }
}

