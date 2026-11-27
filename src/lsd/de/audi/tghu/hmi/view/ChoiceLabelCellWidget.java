/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.RedrawContext;

public class ChoiceLabelCellWidget
extends LabelCellWidget {
    private int[] textIds = null;
    private int[] mapping = null;
    private boolean widthIsCurrentWidth = false;
    private int count = 0;
    private int selectedIndex = 0;
    private int startIndex = 0;

    public ChoiceLabelCellWidget() {
        this.cellType = 2;
    }

    public void setContent(int[] nArray, int[] nArray2) {
        this.textIds = nArray2;
        this.mapping = nArray;
        this.startIndex = 0;
        this.count = nArray2 == null ? 0 : nArray2.length;
    }

    public void setContent(int[] nArray) {
        this.setContent(null, nArray);
    }

    public int getContentWidth() {
        int n = 0;
        if (this.textIds != null && this.screenFactory != null) {
            if (this.widthIsCurrentWidth) {
                n = super.getContentWidth();
            } else {
                String string = null;
                int n2 = 0;
                if (this.textElement == null) {
                    this.textElement = this.terminal.getHWGManager().getTextElement(this.getFont(this.fontIndex), "", 0);
                } else {
                    this.textElement.setFont(this.getFont(this.fontIndex));
                }
                for (int i = this.startIndex; i < this.count; ++i) {
                    string = this.screenFactory.getText(this.textIds[i]);
                    if (string != null) {
                        this.textElement.setString(string);
                        n2 = this.textElement.getWidth();
                    }
                    if (!(n2 <= n)) {
                        n = n2;
                    }
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ChoiceLabelCellWidget#getContentWidth content is %1", (Object)this.textIds);
        }
        return n;
    }

    public void setRange(int n, int n2) {
        this.startIndex = n;
        this.count = n2;
    }

    public void setValue(int n) {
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
                    AbstractWidget.logChannel.log(10000, "ChoiceLabelCellWidget#setValue screenFactory is null or no textIds configured. ScreenFactory: %1 textId: %2", (Object)this.screenFactory, (Object)this.textIds);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelCellWidget#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else if (this.textIds != null && 0 <= n && n < this.textIds.length) {
            this.selectedIndex = n;
            if (this.screenFactory != null) {
                this.text = this.screenFactory.getText(this.textIds[this.selectedIndex]);
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelCellWidget#setValue screenFactory is null cannot get text for ID: %1", (long)this.textIds[this.selectedIndex]);
            }
        } else {
            AbstractWidget.logChannel.log(100000, "ChoiceLabelCellWidget#setValue invalid value: %1 ", (long)n);
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
        this.textAbbreviated = false;
        this.elementReady = false;
    }

    public int getValue() {
        return this.selectedIndex;
    }

    public void setWidthBehaviour(boolean bl) {
        this.widthIsCurrentWidth = bl;
    }

    protected void updateValue() {
        if (this.model != null) {
            if (this.model.getModelType() == 2) {
                int n = ((ChoiceModelGUI)this.model).getValue();
                this.setValue(n);
                if (this.modelID == 30218) {
                    AbstractCellWidget.cellsLogChannel.log(10000000, "ChoiceLabelCellWidget#updateValue telephone title model - currentValue: %1", (long)n);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceLabelCellWidget#updateValue unsupported model type: %1", (long)this.model.getModelType());
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.modelID == 30218) {
            AbstractCellWidget.cellsLogChannel.log(10000000, "ChoiceLabelCellWidget#render telephone title model choice has value: %1", (long)this.selectedIndex);
        }
        super.render(redrawContext);
    }

    public void cleanUp(boolean bl) {
        this.setContent(null, null);
        this.widthIsCurrentWidth = false;
        this.selectedIndex = 0;
        super.cleanUp(bl);
    }
}

