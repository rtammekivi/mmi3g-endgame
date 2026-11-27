/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.TextfieldModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractMultilineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageLabelCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.ToolTipWidget;

public abstract class AbstractTextfieldWidget
extends AbstractMultilineWidget {
    public static final int MODE_STANDARD = 0;
    public static final int MODE_POI = 1;
    protected static final int UPDATE_TEXT_1 = 1;
    protected static final int UPDATE_TEXT_2 = 2;
    protected static final int UPDATE_BITMAP = 4;
    protected static final int DESCRIPTION_POI = 1;
    protected LabelCellWidget labelCell0 = null;
    protected LabelCellWidget labelCell1 = null;
    protected LabelCellWidget textfieldCell0 = null;
    protected LabelCellWidget textfieldCell1 = null;
    protected ImageLabelCellWidget imageLabelCell0 = null;
    protected int labelTextId0 = -1;
    protected int labelTextId1 = -1;
    protected int textfieldLeftBounds = 8;
    protected int mode = 0;
    protected ToolTipWidget toolTip;

    public AbstractTextfieldWidget() {
        this.currentRows = 1;
        this.maxRows = 1;
        this.initializeLineDescriptions();
        this.setLineDescriptions(this.lineDescriptions);
    }

    public int getRowsToFocus() {
        return this.currentRows;
    }

    public void setCurrentLineDescription(int n) {
        if (this.mode == 1) {
            super.setCurrentLineDescription(0, 1);
            this.labelCell0 = (LabelCellWidget)this.cellWidgetTable[0][0];
            this.imageLabelCell0 = (ImageLabelCellWidget)this.cellWidgetTable[0][1];
            this.textfieldCell0 = (LabelCellWidget)this.cellWidgetTable[0][2];
        } else {
            super.setCurrentLineDescription(0, 0);
            this.labelCell0 = (LabelCellWidget)this.cellWidgetTable[0][0];
            this.textfieldCell0 = (LabelCellWidget)this.cellWidgetTable[0][1];
        }
        if (this.labelCell0 != null) {
            this.labelCell0.setTextId(this.labelTextId0);
            this.labelCell0.setAlignment(1, 0, 0, -1);
        }
        if (this.imageLabelCell0 != null) {
            this.imageLabelCell0.setAlignment(1, 10, 0, -1);
            this.updateValue(4);
        }
        if (this.textfieldCell0 != null) {
            this.textfieldCell0.setAlignment(1, this.textfieldLeftBounds, 0, -1);
            this.updateValue(1);
        }
        if (this.currentRows == 2) {
            super.setCurrentLineDescription(1, 0);
            this.labelCell1 = (LabelCellWidget)this.cellWidgetTable[1][0];
            this.textfieldCell1 = (LabelCellWidget)this.cellWidgetTable[1][1];
            if (this.labelCell1 != null) {
                this.labelCell1.setTextId(this.labelTextId1);
                this.labelCell1.setAlignment(1, 0, 0, -1);
            }
            if (this.textfieldCell1 != null) {
                this.textfieldCell1.setAlignment(1, this.textfieldLeftBounds, 0, -1);
                this.updateValue(2);
            }
        }
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl) {
            super.setEnabled(bl);
            if (this.cellWidgetTable != null) {
                this.setCellsEnabled(0, bl);
                if (this.currentRows == 2) {
                    this.setCellsEnabled(1, bl);
                }
                this.setCompositeDirty(0);
            }
        }
    }

    public boolean isFocusable(int n) {
        return n == 0;
    }

    public void setHighlighted(int n) {
        boolean bl = n >= 0;
        this.setHighlighted(bl);
        if (this.cellWidgetTable != null) {
            this.setCellsHighlighted(0, bl);
            if (this.currentRows == 2) {
                this.setCellsHighlighted(1, bl);
            }
            this.setCompositeDirty(0);
        }
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    public void setLabelId0(int n) {
        this.labelTextId0 = n;
    }

    public void setLabelId1(int n) {
        this.labelTextId1 = n;
    }

    public void setMode(int n) {
        if (0 <= n && n < 2) {
            this.mode = n;
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractTextfieldWidget#setMode unknown mode: %1", (long)n);
        }
    }

    public void setNumberOfLines(int n) {
        if (0 < n && n < 3) {
            this.maxRows = n;
            this.currentRows = n;
        } else {
            AbstractWidget.logChannel.log(10000, "TextfieldWidget#setNumberOfLines number of lines invalid: %1", (long)n);
        }
    }

    public int getSizeForTabulator(int n) {
        int n2 = 0;
        int n3 = 0;
        if (n == 4) {
            if (this.labelCell0 != null) {
                n2 = this.labelCell0.getSize();
            }
            if (this.labelCell1 != null && (n3 = this.labelCell1.getSize()) > n2) {
                n2 = n3;
            }
        }
        AbstractWidget.logChannel.log(100000000, "TextfieldWidget#getSizeForTabulator tabWidth: %1 ", (long)n2);
        return n2;
    }

    public void comboBoxOpened(boolean bl) {
        super.comboBoxOpened(bl);
        if (bl) {
            this.textfieldCell0.setVisible(false);
            if (this.textfieldCell1 != null) {
                this.textfieldCell1.setVisible(false);
            }
        } else {
            this.textfieldCell0.setVisible(true);
            if (this.textfieldCell1 != null) {
                this.textfieldCell1.setVisible(true);
            }
        }
        this.setCompositeDirty(0);
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        this.initializeCells();
        this.setCurrentLineDescription(0);
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.resetComposites();
        for (int i = 0; i < this.maxRows; ++i) {
            this.releaseCells(i);
        }
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                keyEvent.consume();
                if (this.model.getModelType() == 8) {
                    ((TextfieldModelGUI)this.model).keyPressed();
                    ((TextfieldModelGUI)this.model).keyTyped();
                }
            } else {
                AbstractWidget.logChannel.log(10000, "TextfieldWidget#keyPressed no model present.");
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 8) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue(modelUpdateEvent.getClientData1());
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "TextfieldWidget#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    protected void initializeCells() {
        if (this.cellWidgetTable == null || this.cellWidgetTable.length != this.maxRows) {
            this.cellWidgetTable = new AbstractCellWidget[this.maxRows][this.maxColumns];
            this.noOfCells = new int[this.maxRows];
            this.lineDescriptionIndex = new int[this.maxRows];
        }
    }

    protected void updateValue(int n) {
        if (this.model != null) {
            String string = null;
            TextfieldModelGUI textfieldModelGUI = (TextfieldModelGUI)this.model;
            if ((n & 1) != 0) {
                string = textfieldModelGUI.getText1();
                if (string == null) {
                    string = "";
                }
                this.textfieldCell0.setText(string);
            }
            if ((n & 2) != 0) {
                if (this.textfieldCell1 != null) {
                    string = textfieldModelGUI.getText2();
                    if (string == null) {
                        string = "";
                    }
                    this.textfieldCell1.setText(string);
                } else {
                    AbstractWidget.logChannel.log(100000, "AbstractTextfieldWidget#updateValue updateEvent received for line two, but there's just one line configured");
                }
            }
            if ((n & 4) != 0) {
                if (this.imageLabelCell0 != null) {
                    this.imageLabelCell0.setIconRessourceID(textfieldModelGUI.getBitmapRessourceID());
                    this.imageLabelCell0.setIconType(0);
                } else {
                    AbstractWidget.logChannel.log(100000, "AbstractTextfieldWidget#updateValue updateEvent received for bitmap, but widget is in mode: %1", (long)this.mode);
                }
            }
        }
    }

    protected abstract void initializeLineDescriptions();

    protected void releaseCells(int n) {
        super.releaseCells(n);
        this.labelCell0 = null;
        this.labelCell1 = null;
        this.textfieldCell0 = null;
        this.textfieldCell1 = null;
    }

    public boolean supportsToolTip() {
        return this.toolTip != null;
    }

    public void setToolTip(ToolTipWidget toolTipWidget) {
        this.toolTip = toolTipWidget;
        this.add(toolTipWidget);
    }

    public void showToolTip(int n, int n2, boolean bl) {
        if (this.toolTip != null) {
            if (bl) {
                this.toolTip.showTextFieldToolTip(this.textfieldCell0, this.textfieldCell1, n2, this.visibleRowsPerPage, this.y + (n2 - this.pageLine) * this.terminal.getLayout().getRowOverall());
            } else {
                this.toolTip.hide(this.model);
            }
        }
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }
}

