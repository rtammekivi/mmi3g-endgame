/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;

public abstract class AbstractLineWidget
extends AbstractWidget
implements MenuItem {
    protected static final int DESCRIPTION_STANDARD = 0;
    protected LineDescription currentLineDescription = null;
    protected AbstractCellWidget[] cells = null;
    protected boolean focusable = true;
    protected int lineOffset = 0;
    protected int noOfCells = 0;
    protected int staticCompositeCount = 0;
    protected int pageLine = 0;
    protected int visibleRows = 0;
    protected int visibleRowsPerPage = 5;
    protected int widgetID = -1;
    private int selectionValue = -1;

    public AbstractLineWidget() {
        this.role |= 1;
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void setFocusable(boolean bl) {
        this.focusable = bl;
    }

    public boolean isFocusable(int n) {
        if (n >= 0) {
            return this.focusable;
        }
        AbstractWidget.logChannel.log(100000000, "AbstractLineWidget#isFocusable called with parameter: %1", (long)n);
        return false;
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

    public void preparePageFlipAnimation(int n) {
    }

    public void pageFlipStopped() {
        AbstractWidget.logChannel.log(100000000, "AbstractLineWidget#pageflipStopped called");
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        this.width = n3;
        this.height = n4;
        return this.renderLine(n, n2);
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        this.width = n3;
        this.height = n4;
        return this.renderLine(n, n2 - n5);
    }

    private int renderLine(int n, int n2) {
        this.composites[0] = this.terminal.getHWGManager().getMenuLine();
        this.composites[0].setPosition(0, n2);
        this.setCompositeDirty(0);
        this.setOnScreen(true);
        AbstractCellWidget abstractCellWidget;
        for (int i = 0; i < this.noOfCells; ++i) {
            abstractCellWidget = this.cells[i];
            abstractCellWidget.setOnScreen(true);
            abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, 0);
        }
        return 1;
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        if (n6 > 0) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.setBounds(n, n2, n3, n4);
            this.setOnScreen(true);
            this.lineOffset = n5;
            this.visibleRows = n6;
            this.pageLine = n7;
            this.composites[0] = hWGManager.getMenuLine();
            ++this.staticCompositeCount;
            this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
            this.setCompositeDirty(0);
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.noOfCells; ++i) {
                abstractCellWidget = this.cells[i];
                abstractCellWidget.setOnScreen(true);
                abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, 0);
            }
        } else {
            this.setOnScreen(false);
        }
    }

    public int getSelected() {
        return this.selectionValue;
    }

    public void setVisibleRows(int n) {
        this.visibleRows = n;
    }

    public void setVisibleRowsPerPage(int n) {
        this.visibleRowsPerPage = n;
    }

    public abstract void comboBoxOpened(boolean var1);

    public void setEnabled(boolean bl) {
        super.setEnabled(bl);
        for (int i = 0; i < this.noOfCells; ++i) {
            this.cells[i].setEnabled(bl);
        }
        this.setCompositeDirty(0);
    }

    public void setSelected(boolean bl) {
        this.selectionValue = bl ? 0 : -1;
    }

    public void setHighlighted(int n) {
        AbstractWidget.logChannel.log(10000000, "AbstractLineWidget#setHighlighted called, lineNumber: %1", (long)n);
        this.setHighlighted(n >= 0);
    }

    public void setHighlighted(boolean bl) {
        super.setHighlighted(bl);
        for (int i = 0; i < this.noOfCells; ++i) {
            this.cells[i].setHighlighted(bl);
        }
        this.setCompositeDirty(0);
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        for (int i = 0; i < this.noOfCells; ++i) {
            this.cells[i].setInvalid(bl);
        }
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl) {
            super.setVisible(bl);
            if (this.parent != null && this.parent.isInstance(2)) {
                ((IMenuManager)((Object)this.parent)).visibilityChanged(this);
            }
        }
    }

    public void disconnecting() {
        this.resetComposites();
        this.propagateDisconnecting();
        this.releaseCells();
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        this.keyPressed(keyEvent);
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() == 17 && !keyEvent.isConsumed() && this.hasState(36) && this.event != 0) {
            keyEvent.consume();
            this.fireSMEvent(0, this.event);
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
        this.keyReleased(keyEvent);
    }

    public void notifyFocusedPosition(int n) {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 1) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "LineWidget#processModelUpdateEvent unknown updateType:: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        AbstractWidget.logChannel.log(100000000, "AbstractLineWidget#render is called  - width: %1", (long)this.width);
        if (this.compositeDirty[0]) {
            if (this.composites[0] != null) {
                this.composites[0].setOpacity(this.opacity);
                if (this.currentLineDescription != null && this.noOfCells > 0) {
                    LineEngine lineEngine = LineEngine.getInstance();
                    lineEngine.initializeEngine(this.currentLineDescription, this.cells, this.noOfCells, this.width);
                    lineEngine.evaluatePositions();
                    this.composites[0].clearDrawables();
                    for (int i = 0; i < this.noOfCells; ++i) {
                        AbstractCellWidget abstractCellWidget = this.cells[i];
                        if (abstractCellWidget != null) {
                            abstractCellWidget.setBounds(abstractCellWidget.getLeftPosition(), 0, abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1, this.height);
                        }
                    }
                } else {
                    AbstractWidget.logChannel.log(10000, "AbstractLineWidget#render currentLineDescription: %1 noOfCells: %2", (Object)this.currentLineDescription, (long)this.noOfCells);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "AbstractLineWidget#render composites[0]: " + this.composites[0]);
            }
        }
    }

    public void releaseStaticComposites() {
        this.releaseLine(0);
        this.staticCompositeCount = 0;
    }

    public int releasePreviousLine(int n) {
        return this.releaseLine(n);
    }

    public int releaseNextLine(int n) {
        return this.releaseLine(n);
    }

    private int releaseLine(int n) {
        this.setOnScreen(false);
        if (this.composites[0] != null) {
            this.terminal.getHWGManager().releaseMenuLine(this.composites[0]);
            this.composites[0] = null;
            return 1;
        }
        AbstractWidget.logChannel.log(10000000, "AbstractLineWidget#releaseLine - no layer available for line number: %1", (long)n);
        return 0;
    }

    protected void setCurrentLineDescription(LineDescription lineDescription) {
        if (lineDescription != null) {
            if (this.noOfCells > 0) {
                this.releaseCells();
            }
            this.currentLineDescription = lineDescription;
            this.assignCells();
        } else {
            AbstractWidget.logChannel.log(10000, "LineWidget#setCurrentLineDescription - lineDescription is null:  %1", (Object)lineDescription);
        }
    }

    protected void initializeCells(LineDescription[] lineDescriptionArray) {
        if (lineDescriptionArray != null) {
            int n = 0;
            AbstractWidget.logChannel.log(100000000, "LineDescriptions.length: %1", (long)lineDescriptionArray.length);
            for (int i = 0; i < lineDescriptionArray.length; ++i) {
                if (!(n >= lineDescriptionArray[i].cellTypes.length)) {
                    n = lineDescriptionArray[i].cellTypes.length;
                }
            }
            if (this.cells == null || n < this.cells.length) {
                this.cells = new AbstractCellWidget[n];
            }
        }
    }

    protected void releaseCells() {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        AbstractCellWidget abstractCellWidget;
        for (int i = 0; i < this.noOfCells; ++i) {
            abstractCellWidget = this.cells[i];
            this.remove(abstractCellWidget);
            abstractCellFactory.releaseCell(abstractCellWidget);
            this.cells[i] = null;
        }
        this.noOfCells = 0;
    }

    protected void assignCells() {
        if (this.currentLineDescription.cellTypes != null) {
            this.noOfCells = this.currentLineDescription.cellTypes.length;
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.noOfCells; ++i) {
                switch (this.currentLineDescription.cellTypes[i]) {
                    case 1: {
                        abstractCellWidget = abstractCellFactory.getLabelCell();
                        ((LabelCellWidget)abstractCellWidget).setInversePaint(false);
                        break;
                    }
                    case 2: {
                        abstractCellWidget = abstractCellFactory.getChoiceLabelCell();
                        break;
                    }
                    case 3: {
                        abstractCellWidget = abstractCellFactory.getImageCell();
                        ((ImageCellWidget)abstractCellWidget).processStateChange = 0;
                        break;
                    }
                    case 4: {
                        abstractCellWidget = abstractCellFactory.getChoiceImageCell();
                        break;
                    }
                    case 5: {
                        abstractCellWidget = abstractCellFactory.getCheckBoxCell();
                        break;
                    }
                    case 6: {
                        abstractCellWidget = abstractCellFactory.getComboBoxCell();
                        break;
                    }
                    case 7: {
                        abstractCellWidget = abstractCellFactory.getRangeCell();
                        break;
                    }
                    case 10: {
                        abstractCellWidget = abstractCellFactory.getImageLabelCell();
                        break;
                    }
                    case 9: {
                        abstractCellWidget = abstractCellFactory.getImageCell();
                        ((ImageCellWidget)abstractCellWidget).processStateChange = 1;
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "LineWidget#assignCell unknown cell type:  %1", (long)this.currentLineDescription.cellTypes[i]);
                        abstractCellWidget = null;
                    }
                }
                if (abstractCellWidget != null) {
                    this.add(abstractCellWidget);
                    abstractCellWidget.setEnabled(this.isEnabled());
                    abstractCellWidget.setHighlighted(this.isHighlighted());
                    abstractCellWidget.setInvalid(true);
                    abstractCellWidget.setCellEvaluationDirection(this.currentLineDescription.cellAttributes[i][6]);
                    abstractCellWidget.terminal = this.terminal;
                    this.cells[i] = abstractCellWidget;
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "LineWidget#assignCells, currentLineDescription.cellTypes is null");
        }
    }

    public boolean supportsToolTip() {
        return false;
    }

    public void showToolTip(int n, int n2, boolean bl) {
        AbstractWidget.logChannel.log(10000000, "AbstractLineWidget#showToolTip method must be overwritten to show tooltip");
    }

    public void setWidgetID(int n) {
        this.widgetID = n;
    }

    public int getWidgetID() {
        return this.widgetID;
    }

    public int getVisibleRowsPerPage() {
        return this.visibleRowsPerPage;
    }

    public int getPageLine() {
        return this.pageLine;
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }
}

