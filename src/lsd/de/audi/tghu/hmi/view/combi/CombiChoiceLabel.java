/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.AbstractCombiLabel;
import de.audi.tghu.hmi.view.combi.CombiController;
import de.audi.tghu.hmi.view.combi.CombiTitle;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiChoiceLabel
extends AbstractCombiLabel
implements CombiWidget,
CombiTitle {
    private int[] textIds;
    private int[] mapping;
    private int selectedIndex = 0;
    private int logicalID = -1;
    protected boolean dirtyFlag = false;
    private int type;
    private CombiController combiController;

    public void render(RedrawContext redrawContext) {
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(true);
        }
    }

    public void setContent(int[] nArray, int[] nArray2) {
        this.textIds = nArray2;
        this.mapping = nArray;
    }

    public void setContent(int[] nArray) {
        this.setContent(null, nArray);
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        this.setInvalid(true);
    }

    public void setActive(boolean bl) {
        super.setActive(bl);
        this.setInvalid(true);
    }

    public void setHighlighted(boolean bl) {
        super.setHighlighted(bl);
        this.setInvalid(true);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 14: {
                this.updateText();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                CombiUtil.getLogChannel().log(10000, "CombiChoiceLabel#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    protected void updateText() {
        if (this.model != null && this.model.getModelType() == 2) {
            int n = ((ChoiceModelGUI)this.model).getValue();
            this.setValue(n);
            this.notifyCombiController(n);
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
        this.numberOfRows = this.splitText();
        this.setInvalid(true);
    }

    private void notifyCombiController(int n) {
        CombiUtil.getLogChannel().log(10000000, "CombiChoiceLabel#notifyCombiController() - type: %1, status: %2", (long)this.type, (long)n);
        if (this.type != 0 && this.combiController != null) {
            this.combiController.combiTitleStatusChanged(this.type, n);
        }
    }

    private void setValue(int n) {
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
                if (this.textIds != null && this.screenFactory != null) {
                    this.text = this.screenFactory.getText(this.textIds[this.selectedIndex]);
                } else {
                    CombiUtil.getLogChannel().log(10000, "CombiChoiceLabel#setValue screenFactory is null or no textIds configured. ScreenFactory: %1 textId: %2", (Object)this.screenFactory, (Object)this.textIds);
                }
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiChoiceLabel#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else if (this.textIds != null && 0 <= n && n < this.textIds.length) {
            this.selectedIndex = n;
            if (this.screenFactory != null) {
                this.text = this.screenFactory.getText(this.textIds[this.selectedIndex]);
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiChoiceLabel#setValue screenFactory is null cannot get text for ID: %1", (long)this.textIds[this.selectedIndex]);
            }
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiChoiceLabel#setValue invalid value: %1 ", (long)n);
        }
    }

    public int getType() {
        return this.type;
    }

    public void setType(int n) {
        this.type = n;
    }

    public int getStatus() {
        int n = 0;
        if (this.model != null && this.model.getModelType() == 2) {
            n = ((ChoiceModelGUI)this.model).getValue();
        }
        return n;
    }

    public void setCombiController(CombiController combiController) {
        this.combiController = combiController;
    }

    public void keyPressed(KeyEvent keyEvent) {
        CombiUtil.getLogChannel().log(10000000, "CombiChoiceLabel#keyPressed() - active: %1, type: %2", this.isActive(), (long)this.type);
        if (this.isActive() && this.type == 2) {
            if (this.model != null && this.model.getModelType() == 2) {
                ((ChoiceModelGUI)this.model).keyPressed();
                ((ChoiceModelGUI)this.model).keyTyped();
            } else {
                CombiUtil.getLogChannel().log(100000, "CombiChoiceLabel#keyPressed() - TA-PTY mode active but no choice model configured!");
            }
            keyEvent.consume();
        } else {
            super.keyPressed(keyEvent);
        }
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.isVisible() && this.isActive()) {
            CombiTextElement combiTextElement = combiElementBank.getTextElementAt(this.logicalID);
            combiTextElement.setText(this.text);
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
        this.logicalID = n;
    }
}

