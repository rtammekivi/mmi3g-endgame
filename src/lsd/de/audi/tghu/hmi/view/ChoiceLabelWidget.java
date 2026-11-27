/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.modelaccess.SpellerModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.LabelWidget;

public class ChoiceLabelWidget
extends LabelWidget {
    private int[] textIds;
    private int[] mapping;
    private int selectedIndex = 0;
    private int modelType = 0;
    private boolean widthIsCurrentWidth = true;

    public ChoiceLabelWidget() {
    }

    public ChoiceLabelWidget(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public void setContent(int[] nArray, int[] nArray2) {
        this.textIds = nArray2;
        this.mapping = nArray;
    }

    public void setContent(int[] nArray) {
        this.setContent(null, nArray);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.model != null) {
            this.modelType = this.model.getModelType();
            this.updateText();
        }
        if (this.parent.role != 8192) {
            hMITerminalImpl.getAnimationController().registerWidget(this, 4);
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 14: {
                this.modelType = modelUpdateEvent.getModelType();
                this.updateText();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelWidgetClassic#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    public void setStatus(int n) {
        this.setValue(n);
        this.formatText();
    }

    protected void updateText() {
        if (this.model != null) {
            if (this.modelType == 2) {
                this.setValue(((ChoiceModelGUI)this.model).getValue());
            } else if (this.modelType == 6) {
                this.setValue(((SpellerModelGUI)this.model).getStatus());
            } else if (this.modelType == 4) {
                if (this.row >= 0 && this.column >= 0) {
                    ListModelGUI listModelGUI = (ListModelGUI)((Object)this.model);
                    int n = ((IntegerListCell)listModelGUI.getCell(this.row, this.column)).getValue();
                    this.setValue(n);
                } else {
                    AbstractWidget.logChannel.log(10000, "ChoiceLabelWidgetClassic#updateValue row or column index is negative.");
                }
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelWidgetClassic#updateValue unknown model type: %1 ", (long)this.modelType);
            }
        }
        this.formatText();
    }

    private void formatText() {
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
        this.numberOfRows = this.splitText();
        this.setCompositeDirty(0);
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
                    AbstractWidget.logChannel.log(10000, "ChoiceLabelWidget#setValue screenFactory is null or no textIds configured. ScreenFactory: %1 textId: %2", (Object)this.screenFactory, (Object)this.textIds);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelWidgetClassic#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else if (this.textIds != null && 0 <= n && n < this.textIds.length) {
            this.selectedIndex = n;
            if (this.screenFactory != null) {
                this.text = this.screenFactory.getText(this.textIds[this.selectedIndex]);
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelWidget#setValue screenFactory is null cannot get text for ID: %1", (long)this.textIds[this.selectedIndex]);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ChoiceLabelWidget#setValue invalid value: %1 ", (long)n);
        }
    }

    public void setWidthBehaviour(boolean bl) {
        this.widthIsCurrentWidth = bl;
    }
}

