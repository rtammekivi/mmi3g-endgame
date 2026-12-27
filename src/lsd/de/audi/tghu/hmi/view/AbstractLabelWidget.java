/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.modelaccess.MetricsModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.metrics.Metrics;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.TextReplacement;
import fi.hybrid.hwg.TextElement;
import java.util.ArrayList;

public abstract class AbstractLabelWidget
extends AbstractWidget
implements Alignment,
TextReplacement {
    protected char lineBreakSign = (char)10;
    protected String text = null;
    protected String[] multiLineParts = null;
    protected TextElement[] textElements = null;
    protected int numberOfRows = 0;
    protected int fixedNumberOfRows = -1;
    protected int[] replacementIDs = null;
    protected int[] replacementTextIDs = null;
    protected boolean multiLine = false;
    protected boolean autoWrap = false;
    protected boolean wordWrap = false;
    protected int emptyTextId = -1;
    protected int alignmentH = 1;
    protected int alignmentV = 4;
    protected int textId = -1;
    protected int metricsFormat = -1;
    private int[] textPattern = null;
    protected int column;
    protected int row;
    protected boolean useSelectedRow;
    protected int fontIndex = 0;

    public void setAlignment(int n, int n2) {
        this.alignmentH = n;
        this.alignmentV = n2;
    }

    public void setMultiline(boolean bl) {
        this.multiLine = bl;
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIDs = nArray;
    }

    public void setReplacementTextIDs(int[] nArray) {
        this.replacementTextIDs = nArray;
    }

    public int[] getReplacementIDs() {
        return this.replacementIDs;
    }

    public void setText(String string) {
        this.text = string;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.parent.role != 8192) {
            hMITerminalImpl.getAnimationController().registerWidget(this, 4);
        }
        this.freeNativeResources();
        this.updateText();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.freeNativeResources();
    }

    private void freeNativeResources() {
        this.freeComposites();
        this.freeTextElements();
    }

    protected void freeTextElements() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.textElements != null) {
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    hWGManager.destroyDrawable(this.textElements[i]);
                }
            }
            this.textElements = null;
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 14: {
                this.updateText();
                break;
            }
            case 4: 
            case 13: {
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    public void setMetricsFormat(int n) {
        this.metricsFormat = n;
    }

    public void setTextId(int n) {
        this.textId = n;
    }

    public void processTextReplacementUpdateEvent() {
        if (this.replacementIDs != null) {
            this.updateText();
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#processTextReplacementUpdateEvent event received, but there are no models configured at this widget: %1 which could have sent the event", (Object)this);
        }
    }

    protected int splitText() {
        if (this.text == null) {
            AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#splitText text is null");
            return 0;
        }
        if (!this.multiLine) {
            if (this.textElements == null) {
                this.textElements = new TextElement[1];
            }
            return 1;
        }
        this.clearArrays();
        if (this.autoWrap) {
            this.doAutoWrap();
        } else {
            this.wrapOnLineBreak();
        }
        if (this.fixedNumberOfRows >= 0) {
            return this.fixedNumberOfRows;
        }
        if (this.multiLineParts != null) {
            return this.multiLineParts.length;
        }
        AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#splitText text is null");
        return 0;
    }

    private void doAutoWrap() {
        if (this.parent != null && this.parent.role == 2) {
            this.width = ((IMenuManager)((Object)this.parent)).getPaintAreaWidth();
        }
        this.multiLineParts = this.terminal.getStringUtility().wrapText(this.text, this.getFont(0), this.width, this.width);
        this.textElements = new TextElement[this.multiLineParts.length];
    }

    private void wrapOnLineBreak() {
        ArrayList arrayList = this.terminal.getStringUtility().wrapOnLineBreak(this.text, this.lineBreakSign);
        if (this.wordWrap && this.parent != null && this.parent.role == 2) {
            this.width = ((IMenuManager)((Object)this.parent)).getPaintAreaWidth();
        }
        if (this.wordWrap && this.width > 0 && this.fixedNumberOfRows > arrayList.size()) {
            int n3 = this.fixedNumberOfRows - arrayList.size();
            ArrayList arrayList2 = new ArrayList(this.fixedNumberOfRows);
            for (int i = 0; i < arrayList.size(); ++i) {
                String[] stringArray = this.terminal.getStringUtility().wrapText((String)arrayList.get(i), this.getFont(0), this.width, this.width);
                int n2 = stringArray.length - 1 < n3 ? stringArray.length : n3 + 1;
                n3 -= n2 - 1;
                for (int j = 0; j < n2 - 1; ++j) {
                    arrayList2.add(stringArray[j]);
                }
                StringBuffer stringBuffer = new StringBuffer(n2 > 0 ? stringArray[n2 - 1] : "");
                for (int j = n2; j < stringArray.length; ++j) {
                    stringBuffer.append(' ').append(stringArray[j]);
                }
                arrayList2.add(stringBuffer.toString());
            }
            arrayList = arrayList2;
        }
        int n = arrayList.size();
        if (this.fixedNumberOfRows < 0) {
            this.numberOfRows = n;
        } else {
            this.formatText(arrayList);
            n = arrayList.size();
            this.numberOfRows = this.fixedNumberOfRows;
        }
        this.multiLineParts = new String[this.numberOfRows];
        if (n <= this.numberOfRows) {
            int n2;
            for (n2 = 0; n2 < n; ++n2) {
                this.multiLineParts[n2] = (String)arrayList.get(n2);
            }
            for (n2 = n; n2 < this.numberOfRows; ++n2) {
                this.multiLineParts[n2] = "";
            }
        } else {
            for (int i = 0; i < this.numberOfRows; ++i) {
                this.multiLineParts[i] = (String)arrayList.get(i);
            }
        }
        this.textElements = new TextElement[this.numberOfRows];
    }

    private void formatText(ArrayList arrayList) {
        int[] nArray = this.textPattern;
        if (nArray == null) {
            nArray = this.terminal.getLayout().getTextPattern(this.fixedNumberOfRows);
        }
        if (nArray != null) {
            int n2 = arrayList.size();
            int n = 0;
            int n3 = n2 - 1;
            int n4 = 0;
            int n5 = 0;
            for (; n < n2 && arrayList.get(n).equals(""); ++n) {
            }
            if (n == n2) {
                AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#formatText text only consists of empty lines");
                return;
            }
            while (n3 >= 0 && arrayList.get(n3).equals("")) {
                --n3;
            }
            n4 = n3 - n + 1;
            if (n4 - 1 < nArray.length) {
                n5 = nArray[n4 - 1];
                if (n < n5) {
                    for (int i = n; i < n5; ++i) {
                        arrayList.add(0, "");
                    }
                } else {
                    for (int i = n5; i < n; ++i) {
                        arrayList.remove(0);
                    }
                }
            } else {
                AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#formatText pattern length to small for raw text size");
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#formatText couldn't get pattern to format text, fixedNumberOfRows = %1", (long)this.fixedNumberOfRows);
        }
    }

    private void clearArrays() {
        if (this.textElements != null) {
            if (this.composites != null) {
                for (int i = 0; i < this.composites.length; ++i) {
                    if (this.composites[i] != null) {
                        this.composites[i].clearDrawables();
                    }
                }
            }
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    hWGManager.destroyDrawable(this.textElements[i]);
                }
            }
            this.textElements = null;
        }
        this.multiLineParts = null;
    }

    protected void updateText() {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 3: {
                    this.text = ((LabelModelGUI)((Object)this.model)).getText();
                    if (this.emptyTextId >= 0 && this.text != null && this.text.length() == 0) {
                        this.text = this.screenFactory.getText(this.emptyTextId);
                    }
                    break;
                }
                case 9:
                    Metrics metrics = ((MetricsModelGUI)((Object)this.model)).getMetric();
                    if (this.metricsFormat == -1) {
                        this.text = metrics.format();
                        break;
                    }
                    if (metrics instanceof Distance) {
                        this.text = ((Distance)metrics).format(Distance.getSystemUnit(), this.metricsFormat);
                        break;
                    }
                    if (metrics instanceof DateMetric) {
                        this.text = ((DateMetric)metrics).format(this.metricsFormat);
                        break;
                    }
                    this.text = metrics.format(this.metricsFormat);
                    break;
                case 5: {
                    this.text = Integer.toString(((RangeModelGUI)this.model).getValue());
                    break;
                }
                case 4: {
                    ListModelGUI listModelGUI = (ListModelGUI)((Object)this.model);
                    if (this.useSelectedRow) {
                        this.text = ((TextListCell)listModelGUI.getCell(listModelGUI.getSelected(), this.column)).getText();
                        break;
                    }
                    this.text = ((TextListCell)listModelGUI.getCell(this.row, this.column)).getText();
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#updateText unknown model type: %1", (long)this.model.getModelType());
                    break;
                }
            }
        } else if (this.textId >= 0) {
            this.text = this.screenFactory.getText(this.textId);
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractLabelWidget#updateText no model or textId configured. Text is possibly set with deprecated accessor - textreplacement might not work correctly ");
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
        this.numberOfRows = this.splitText();
    }

    public void setLineBreakSign(char c) {
        this.lineBreakSign = c;
    }

    public void setWordWrap(boolean bl) {
        this.wordWrap = bl;
    }

    public void setEmptyTextId(int n) {
        this.emptyTextId = n;
    }

    public void setAutoWrap(boolean bl) {
        this.autoWrap = bl;
    }

    public void setTextPattern(int[] nArray) {
        this.textPattern = nArray;
    }

    public void setColumn(int n) {
        if (this.column < 0) {
            AbstractWidget.logChannel.log(10000, "LabelWidget#setColumn column number is negative. Now default column 0 is used.");
            this.column = 0;
        }
        this.column = n;
    }

    public int getColumn() {
        return this.column;
    }

    public void setRow(int n) {
        if (n < 0) {
            AbstractWidget.logChannel.log(10000, "LabelWidget#setRow row number is negative. Now default row 0 is used.");
            n = 0;
        }
        this.row = n;
    }

    public int getRow() {
        return this.row;
    }

    public void setSelectedRowUsed(boolean bl) {
        this.useSelectedRow = bl;
    }

    public boolean isSelectedRowUsed() {
        return this.useSelectedRow;
    }

    public void setFixedNumberOfRows(int n) {
        this.fixedNumberOfRows = n;
    }
}

