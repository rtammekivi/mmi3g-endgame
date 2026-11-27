/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.combi.CombiMultiline;
import de.audi.tghu.hmi.view.combi.CombiUtil;

public class CombiMultilineChoiceLabel
extends CombiMultiline {
    private int[] textIds;
    private int[] mapping;
    private int selectedIndex = 0;

    public void setContent(int[] nArray, int[] nArray2) {
        this.textIds = nArray2;
        this.mapping = nArray;
    }

    public void setContent(int[] nArray) {
        this.setContent(null, nArray);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 14: {
                int n = this.numberOfRows;
                this.updateText();
                if (!(n == this.numberOfRows || this.parent == null || !this.parent.isInstance(2))) {
                    CombiUtil.getLogChannel().log(10000000, "CombiMultilineChoiceLabel#processModelUpdateEvent() - numberOfRows changed (%1 -> %2)", (long)n, (long)this.numberOfRows);
                    ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
                }
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                CombiUtil.getLogChannel().log(10000, "CombiMultilineChoiceLabel#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    protected void updateText() {
        if (this.model != null && this.model.getModelType() == 2) {
            int n = ((ChoiceModelGUI)this.model).getValue();
            this.setValue(n);
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
        this.numberOfRows = this.splitText();
        this.setInvalid(true);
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
                    CombiUtil.getLogChannel().log(10000, "CombiMultilineChoiceLabel#setValue screenFactory is null or no textIds configured. ScreenFactory: %1 textId: %2", (Object)this.screenFactory, (Object)this.textIds);
                }
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiMultilineChoiceLabel#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else if (this.textIds != null && 0 <= n && n < this.textIds.length) {
            this.selectedIndex = n;
            if (this.screenFactory != null) {
                this.text = this.screenFactory.getText(this.textIds[this.selectedIndex]);
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiMultilineChoiceLabel#setValue screenFactory is null cannot get text for ID: %1", (long)this.textIds[this.selectedIndex]);
            }
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiMultilineChoiceLabel#setValue invalid value: %1 ", (long)n);
        }
    }
}

