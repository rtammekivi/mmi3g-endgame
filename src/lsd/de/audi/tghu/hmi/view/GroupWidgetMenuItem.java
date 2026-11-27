/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.TextToolExport;

public class GroupWidgetMenuItem
extends AbstractLineWidget
implements MenuItem,
ICellManager,
TextToolExport {
    private LineDescription[] lineDescriptions;
    private int value = 0;

    public GroupWidgetMenuItem() {
        this.role |= 0x20;
    }

    public GroupWidgetMenuItem(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.lineDescriptions != null) {
            this.initializeCells(this.lineDescriptions);
            this.setCurrentLineDescription(this.lineDescriptions[0]);
        }
        this.updateValue();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void keyPressed(KeyEvent keyEvent) {
        AbstractWidget.logChannel.log(10000000, "GroupWidgetMenuItem#keyPressed model: %1", (Object)this.model);
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                if (this.model.getModelType() == 1) {
                    keyEvent.consume();
                    ((ButtonModelGUI)this.model).keyPressed();
                    ((ButtonModelGUI)this.model).keyTyped();
                } else if (this.model.getModelType() == 2) {
                    keyEvent.consume();
                    ((ChoiceModelGUI)this.model).itemSelected(this.value, this.terminal.getTerminalID());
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
                    AbstractWidget.logChannel.log(10000, "GroupWidgetMenuItem#processModelUpdateEvent: unknown updateType: %1 ", (long)modelUpdateEvent.getModelType());
                }
            }
        }
    }

    protected void updateValue() {
        if (this.model != null && this.model.getModelType() == 2) {
            this.value = ((ChoiceModelGUI)this.model).getValue();
        }
    }

    public void setLineDescriptions(ListLineDescription[] listLineDescriptionArray) {
        this.lineDescriptions = listLineDescriptionArray;
        this.noOfCells = 0;
        this.cells = null;
    }

    public void comboBoxOpened(boolean bl) {
    }

    protected void releaseCells() {
        if (this.cells != null) {
            for (int i = 0; i < this.cells.length; ++i) {
                this.cells[i] = null;
            }
            this.noOfCells = 0;
        }
    }

    public void setInvalid(final boolean b) {
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setInvalid(b);
            }
        }
        super.setInvalid(b);
    }

    public void cellChanged(final AbstractCellWidget abstractCellWidget) {
        this.setCompositeDirty(0);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setInvalid(true);
            }
        }
    }

    protected void assignCells() {
        if (this.currentLineDescription.cellTypes != null) {
            this.noOfCells = this.currentLineDescription.cellTypes.length;
            if (this.children.size() < this.noOfCells) {
                this.noOfCells = this.children.size();
            }
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.noOfCells; ++i) {
                abstractCellWidget = (AbstractCellWidget)this.children.get(i);
                try {
                    switch (this.currentLineDescription.cellTypes[i]) {
                        case 1: {
                            ((LabelCellWidget)abstractCellWidget).setInversePaint(false);
                            break;
                        }
                        case 3: {
                            ((ImageCellWidget)abstractCellWidget).processStateChange = 0;
                            break;
                        }
                        case 9: {
                            ((ImageCellWidget)abstractCellWidget).processStateChange = 1;
                            break;
                        }
                        default: {
                            AbstractWidget.logChannel.log(10000000, "GroupWidgetMenuitem#assignCell no extra configuration needed for cell type:  %1", (long)this.currentLineDescription.cellTypes[i]);
                            break;
                        }
                    }
                }
                catch (ClassCastException classCastException) {
                    AbstractWidget.logChannel.log(10000, "GroupWidgetMenuItem#assignCells mismatch of celltypes at position: %1", (long)i);
                }
                abstractCellWidget.setEnabled(this.isEnabled());
                abstractCellWidget.setHighlighted(this.isHighlighted());
                abstractCellWidget.setInvalid(true);
                abstractCellWidget.setCellEvaluationDirection(this.currentLineDescription.cellAttributes[i][6]);
                abstractCellWidget.terminal = this.terminal;
                this.cells[i] = abstractCellWidget;
            }
        } else {
            AbstractWidget.logChannel.log(10000, "GroupWidgetMenuItem#assignCells, currentLineDescription.cellTypes is null");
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

