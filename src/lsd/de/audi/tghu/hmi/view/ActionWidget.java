/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.TextToolExport;

public class ActionWidget
extends AbstractLineWidget
implements TextReplacement,
TextToolExport {
    public static final int ONE_COLUMN = 0;
    public static final int TWO_COLUMNS = 1;
    public static final int THREE_COLUMNS = 2;
    protected int labelId0 = -1;
    protected int labelId1 = -1;
    protected int labelId2 = -1;
    private int choiceIndex = -1;
    private int type = 0;
    private int value = -1;
    private int[] replacementIds;
    private static LineDescription[] lineDescriptions = null;

    protected void initializeLineDescriptions() {
        if (lineDescriptions == null) {
            this.buildLineDescriptions();
        }
    }

    public void setChoiceIndex(int n) {
        this.choiceIndex = n;
    }

    public void setLabelId0(int n) {
        this.labelId0 = n;
    }

    public void setLabelId1(int n) {
        this.labelId1 = n;
    }

    public void setLabelId2(int n) {
        this.labelId2 = n;
    }

    public int getSelected() {
        if (this.choiceIndex >= 0) {
            return 0 <= this.value && this.value == this.choiceIndex ? 0 : -1;
        }
        return super.getSelected();
    }

    public int getSizeForTabulator(int n) {
        int n2 = 0;
        if (this.cells != null) {
            if (this.cells.length > 0 && this.cells[0] != null) {
                if (n == 1) {
                    n2 = this.cells[0].getSize();
                }
                if (n == 2 && this.cells.length > 1 && this.cells[1] != null) {
                    n2 = this.cells[0].getSize() + this.currentLineDescription.cellSpaces[0] + this.cells[1].getSize();
                }
            }
            AbstractWidget.logChannel.log(100000000, "ActionWidget#getSizeForTabulator: tabulatorId: %1 tabulatorWidth: %2", (long)n, (long)n2);
        }
        return n2;
    }

    public void setType(int n) {
        this.type = n;
    }

    public void comboBoxOpened(boolean bl) {
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.initializeLineDescriptions();
        this.initializeCells(lineDescriptions);
        if (this.choiceIndex >= 0) {
            if (this.model != null && this.model.getModelType() == 2) {
                this.value = ((ChoiceModelGUI)this.model).getValue();
            } else {
                AbstractWidget.logChannel.log(10000, "ActionWidget#connected widget in choice mode but there's a wrong or no model connected");
            }
        }
        switch (this.type) {
            case 0: {
                this.type0();
                break;
            }
            case 1: {
                this.type1();
                break;
            }
            case 2: {
                this.type2();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "ActionWidget#connected unknown type: %1", (long)this.type);
                this.type0();
            }
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void keyPressed(KeyEvent keyEvent) {
        AbstractWidget.logChannel.log(10000000, "ActionWidget#keyPressed model: %1", (Object)this.model);
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                if (this.model.getModelType() == 1) {
                    keyEvent.consume();
                    ((ButtonModelGUI)this.model).keyPressed();
                    ((ButtonModelGUI)this.model).keyTyped();
                } else if (this.model.getModelType() == 2) {
                    keyEvent.consume();
                    ((ChoiceModelGUI)this.model).itemSelected(this.choiceIndex, this.terminal.getTerminalID());
                } else {
                    AbstractWidget.logChannel.log(10000, "ActionWidget#keyPressed unknown modelType %1", (long)this.model.getModelType());
                }
            } else if (this.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(0, this.event);
            } else {
                AbstractWidget.logChannel.log(1000000, "ActionWidget#keyPressed no model or event configured, keyPressed event is not processed and not consumed");
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                if (this.model.getModelType() == 1) {
                    ((ButtonModelGUI)this.model).keyReleased();
                } else if (this.model.getModelType() == 2) {
                    AbstractWidget.logChannel.log(10000000, "ActionWidget#keyReleased choice model connected, ignoring keyReleased event, event is not consumed");
                } else {
                    AbstractWidget.logChannel.log(10000, "ActionWidget#keyReleased unknown modelType %1", (long)this.model.getModelType());
                }
            } else {
                AbstractWidget.logChannel.log(1000000, "ActionWidget#keyReleased no model configured, keyReleased event is not processed and not consumed");
            }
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
                    AbstractWidget.logChannel.log(10000, "ActionWidget#processModelUpdateEvent: unknown updateType: %1 ", (long)modelUpdateEvent.getModelType());
                }
            }
            this.setCompositeDirty(0);
        }
    }

    public void type0() {
        super.setCurrentLineDescription(lineDescriptions[0]);
        LabelCellWidget labelCellWidget = (LabelCellWidget)this.cells[0];
        if (labelCellWidget != null) {
            labelCellWidget.setTextId(this.labelId0);
            labelCellWidget.setAlignment(1, 0, 0, -1);
            labelCellWidget.setReplacementIDs(this.replacementIds);
        }
    }

    public void type1() {
        super.setCurrentLineDescription(lineDescriptions[1]);
        LabelCellWidget labelCellWidget = (LabelCellWidget)this.cells[0];
        LabelCellWidget labelCellWidget2 = (LabelCellWidget)this.cells[1];
        if (labelCellWidget != null) {
            labelCellWidget.setTextId(this.labelId0);
            labelCellWidget.setAlignment(1, 0, 0, -1);
        }
        if (labelCellWidget2 != null) {
            labelCellWidget2.setTextId(this.labelId1);
            labelCellWidget2.setAlignment(1, 0, 0, -1);
        }
    }

    public void type2() {
        super.setCurrentLineDescription(lineDescriptions[2]);
        LabelCellWidget labelCellWidget = (LabelCellWidget)this.cells[0];
        LabelCellWidget labelCellWidget2 = (LabelCellWidget)this.cells[1];
        LabelCellWidget labelCellWidget3 = (LabelCellWidget)this.cells[2];
        if (labelCellWidget != null) {
            labelCellWidget.setTextId(this.labelId0);
            labelCellWidget.setAlignment(1, 0, 0, -1);
        }
        if (labelCellWidget2 != null) {
            labelCellWidget2.setTextId(this.labelId1);
            labelCellWidget2.setAlignment(1, 0, 0, -1);
        }
        if (labelCellWidget3 != null) {
            labelCellWidget3.setTextId(this.labelId2);
            labelCellWidget3.setAlignment(1, 0, 0, -1);
        }
    }

    protected void updateValue() {
        int n = ((ChoiceModelGUI)this.model).getValue();
        if ((this.value == this.choiceIndex && this.value != n || this.value != this.choiceIndex && this.value == n) && this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).selectionChanged(this, 0, 0);
        }
        this.value = n;
    }

    private void buildLineDescriptions() {
        LineDescription lineDescription = new LineDescription();
        lineDescription.evaluationDirection = 0;
        lineDescription.cellTypes = new int[]{1};
        lineDescription.cellAttributes = new int[1][8];
        int[] nArray = lineDescription.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        lineDescription.cellSpaces = new int[]{5};
        LineDescription lineDescription2 = new LineDescription();
        lineDescription2.evaluationDirection = 0;
        lineDescription2.cellTypes = new int[]{1, 1};
        lineDescription2.cellAttributes = new int[2][8];
        nArray = lineDescription2.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = 1;
        nArray[3] = 3;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray[7] = 1;
        nArray = lineDescription2.cellAttributes[1];
        nArray[0] = 0;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        lineDescription2.cellSpaces = new int[]{10};
        LineDescription lineDescription3 = new LineDescription();
        lineDescription3.evaluationDirection = 0;
        lineDescription3.cellTypes = new int[]{1, 1, 1};
        lineDescription3.cellAttributes = new int[3][8];
        nArray = lineDescription3.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = 1;
        nArray[3] = 3;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray[7] = 1;
        nArray = lineDescription3.cellAttributes[1];
        nArray[0] = 0;
        nArray[1] = 1;
        nArray[2] = 2;
        nArray[3] = 3;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray[7] = 2;
        nArray = lineDescription3.cellAttributes[2];
        nArray[0] = 0;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        lineDescription3.cellSpaces = new int[]{10, 10};
        lineDescriptions = new LineDescription[3];
        ActionWidget.lineDescriptions[0] = lineDescription;
        ActionWidget.lineDescriptions[1] = lineDescription2;
        ActionWidget.lineDescriptions[2] = lineDescription3;
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIds = nArray;
    }

    public void setReplacementTextIDs(int[] nArray) {
    }

    public void processTextReplacementUpdateEvent() {
        if (this.cells != null && this.cells.length > 0) {
            if (this.cells[0] != null) {
                ((LabelCellWidget)this.cells[0]).processTextReplacementUpdateEvent();
                this.setCompositeDirty(0);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ActionWidget#processTextReplacementUpdateEvent event received, but cell which processes event is null");
        }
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

