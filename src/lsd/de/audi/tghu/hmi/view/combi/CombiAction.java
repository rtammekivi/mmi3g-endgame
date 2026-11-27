/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiAction
extends AbstractWidget
implements MenuItem,
CombiWidget,
TextReplacement {
    private boolean dirtyFlag = false;
    protected int visibleRowsPerPage;
    protected int lineOffset;
    protected int visibleRows;
    protected int pageLine;
    private int choiceIndex = -1;
    private int value = -1;
    protected String text = null;
    protected int textID = -1;
    protected int[] replacementIDs;
    protected int widgetID = -1;

    public CombiAction() {
        this.role |= 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.choiceIndex >= 0) {
            if (this.model != null && this.model.getModelType() == 2) {
                this.value = ((ChoiceModelGUI)this.model).getValue();
            } else {
                AbstractWidget.logChannel.log(10000, "CombiAction#connected widget in choice mode but there's a wrong or no model connected");
            }
        }
        this.updateText();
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
                    CombiUtil.getLogChannel().log(10000, "CombiAction#processModelUpdateEvent: unknown updateType: %1 ", (long)modelUpdateEvent.getModelType());
                }
            }
            this.setInvalid(true);
        }
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl) {
            super.setVisible(bl);
            if (this.parent != null && this.parent.isInstance(2)) {
                ((IMenuManager)((Object)this.parent)).visibilityChanged(this);
            }
        }
    }

    protected void updateValue() {
        int n = ((ChoiceModelGUI)this.model).getValue();
        if (this.choiceIndex == n && this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).selectionChanged(this, 0, 0);
        }
        this.value = n;
    }

    public void setChoiceIndex(int n) {
        this.choiceIndex = n;
    }

    public void setTextID(int n) {
        this.textID = n;
    }

    public void comboBoxOpened(boolean bl) {
    }

    public int getMaxNumberOfRows() {
        return 1;
    }

    public int getNumberOfRows() {
        return 1;
    }

    public int getRowsToFocus() {
        return 1;
    }

    public int getSelected() {
        return 0 <= this.value && this.value == this.choiceIndex ? 0 : -1;
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public int getWidgetID() {
        return this.widgetID;
    }

    public boolean isFocusable(int n) {
        return n >= 0;
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        CombiUtil.getLogChannel().log(10000000, "CombiAction#keyPressed model: %1", (Object)this.model);
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 20 && this.hasState(36)) {
            if (this.model != null) {
                if (this.model.getModelType() == 1) {
                    keyEvent.consume();
                    ((ButtonModelGUI)this.model).keyPressed();
                    ((ButtonModelGUI)this.model).keyTyped();
                } else if (this.model.getModelType() == 2) {
                    keyEvent.consume();
                    ((ChoiceModelGUI)this.model).itemSelected(this.choiceIndex, this.terminal.getTerminalID());
                } else {
                    CombiUtil.getLogChannel().log(10000, "CombiAction#keyPressed unknown modelType %1", (long)this.model.getModelType());
                }
            } else if (this.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(this.terminal.getTerminalID(), this.event);
            } else {
                CombiUtil.getLogChannel().log(1000000, "CombiAction#keyPressed no model or event configured, keyPressed event is not processed and not consumed");
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 20 && this.hasState(36)) {
            if (this.model != null) {
                if (this.model.getModelType() == 1) {
                    ((ButtonModelGUI)this.model).keyReleased();
                } else if (this.model.getModelType() == 2) {
                    CombiUtil.getLogChannel().log(10000, "CombiAction#keyReleased CHOICE_MODEL %1 event ignored!", (long)this.model.getID());
                } else {
                    CombiUtil.getLogChannel().log(10000, "CombiAction#keyReleased unknown modelType %1", (long)this.model.getModelType());
                }
            } else {
                CombiUtil.getLogChannel().log(1000000, "CombiAction#keyReleased no model configured, keyReleased event is not processed and not consumed");
            }
        }
    }

    public void notifyFocusedPosition(int n) {
    }

    public void pageFlipStopped() {
    }

    public void preparePageFlipAnimation(int n) {
    }

    public int releaseNextLine(int n) {
        return 0;
    }

    public int releasePreviousLine(int n) {
        return 0;
    }

    public void releaseStaticComposites() {
    }

    public void render(RedrawContext redrawContext) {
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        return 0;
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        return 0;
    }

    public void setHighlighted(int n) {
        this.setHighlighted(n >= 0);
        this.setInvalid(true);
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.lineOffset = n5;
        this.visibleRows = n6;
        this.pageLine = n7;
        if (n6 > 0) {
            this.setOnScreen(true);
            this.setInvalid(true);
        } else {
            this.setOnScreen(false);
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(bl);
        }
    }

    public void setVisibleRowsPerPage(int n) {
        this.visibleRowsPerPage = n;
    }

    public void setWidgetID(int n) {
        this.widgetID = n;
    }

    public void showToolTip(int n, int n2, boolean bl) {
    }

    public boolean supportsToolTip() {
        return false;
    }

    private void updateText() {
        if (this.textID >= 0) {
            this.text = this.screenFactory.getText(this.textID);
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiAction#updateText no textID configured. Textreplacement might not work correctly ");
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
    }

    public void processTextReplacementUpdateEvent() {
        if (this.replacementIDs != null) {
            this.updateText();
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiAction#processTextReplacementUpdateEvent event received, but there are no models configured at this widget: %1 which could have sent the event", (Object)this);
        }
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIDs = nArray;
    }

    public void setReplacementTextIDs(int[] nArray) {
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.isOnScreen() && !bl) {
            CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + this.pageLine);
            combiTextElement.setText(this.text);
            combiTextElement.setHighlighted(this.isHighlighted());
        }
    }

    public boolean isCell() {
        return true;
    }

    public boolean isFrame() {
        return false;
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }

    public void setLogicalWidgetID(int n) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }

    public void setSDSMode(boolean bl) {
    }
}

