/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.RedrawContext;
import java.util.Arrays;
import java.util.List;
import fi.hybrid.hwg.Composite;

public class GroupWidget
extends AbstractWidget
implements ICellManager,
Alignment {
    public static final int CELL_OMISSION_LEFT = 0;
    public static final int CELL_OMISSION_RIGHT = 1;
    private static final int[] FIRST_CELL = new int[8];
    private static final int[] MULTI_CELL = new int[8];
    private LineDescription lineDescription;
    private AbstractCellWidget[] containedCells;
    private int cellOmissionType;
    private int cellOmissionOffset;
    private int cellSpacing;
    protected int alignmentH;
    protected int alignmentV;

    public GroupWidget() {
        GroupWidget.FIRST_CELL[0] = -1;
        GroupWidget.FIRST_CELL[1] = 0;
        GroupWidget.FIRST_CELL[2] = -1;
        GroupWidget.FIRST_CELL[3] = 1;
        GroupWidget.FIRST_CELL[4] = -1;
        GroupWidget.FIRST_CELL[5] = 1;
        GroupWidget.FIRST_CELL[6] = 0;
        GroupWidget.MULTI_CELL[0] = -1;
        GroupWidget.MULTI_CELL[1] = 1;
        GroupWidget.MULTI_CELL[2] = -1;
        GroupWidget.MULTI_CELL[3] = 1;
        GroupWidget.MULTI_CELL[4] = -1;
        GroupWidget.MULTI_CELL[5] = 1;
        GroupWidget.MULTI_CELL[6] = 0;
        this.lineDescription = null;
        this.cellOmissionType = -1;
        this.cellOmissionOffset = 0;
        this.cellSpacing = 5;
        this.alignmentH = 1;
        this.alignmentV = 4;
        this.role |= 0xA0;
    }

    public GroupWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        hMITerminalImpl.getAnimationController().registerWidget(this, 4);
        this.initializeDefaultComposite(hMITerminalImpl.getRedrawContext(), 40);
        this.setCompositesDirty(true);
        if (this.children != null) {
            if (this.lineDescription == null) {
                this.initializeLineDescription();
            }
            this.containedCells = new AbstractCellWidget[this.children.size()];
            this.children.toArray(this.containedCells);
            for (int i = 0; i < this.containedCells.length; ++i) {
                this.containedCells[i].setStandardComposite(this.composites, this.compositeDirty, 0);
            }
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        this.propagateDisconnecting();
    }

    private void initializeLineDescription() {
        this.lineDescription = new LineDescription();
        this.lineDescription.evaluationDirection = 0;
        int n = this.children.size();
        this.lineDescription.cellAttributes = new int[n][];
        this.lineDescription.cellTypes = new int[n];
        this.lineDescription.cellSpaces = new int[n];
        AbstractCellWidget abstractCellWidget = null;
        if (n > 0) {
            abstractCellWidget = (AbstractCellWidget)this.children.get(0);
            this.lineDescription.cellTypes[0] = abstractCellWidget.getCellType();
            this.lineDescription.cellSpaces[0] = this.cellSpacing;
            this.lineDescription.cellAttributes[0] = FIRST_CELL;
        }
        for (int i = 1; i < n; ++i) {
            abstractCellWidget = (AbstractCellWidget)this.children.get(i);
            this.lineDescription.cellTypes[i] = abstractCellWidget.getCellType();
            this.lineDescription.cellSpaces[i] = this.cellSpacing;
            this.lineDescription.cellAttributes[i] = MULTI_CELL;
        }
    }

    public void setLineDescription(LineDescription lineDescription) {
        this.lineDescription = lineDescription;
    }

    public void render(RedrawContext redrawContext) {
        if (this.containedCells != null) {
            LineEngine lineEngine = LineEngine.getInstance();
            lineEngine.initializeEngine((LineDescription)this.lineDescription, this.containedCells, (int)this.containedCells.length, (int)this.width);
            lineEngine.evaluatePositions();
            if (this.cellOmissionType != -1 && !this.areAllCellsFittingIn()) {
                this.removeNotFittingCells();
            }
            if (this.composites[0] != null) {
                this.composites[0].clearDrawables();
                AbstractCellWidget abstractCellWidget = null;
                int n = this.calculateXOffset();
                for (int i = 0; i < this.containedCells.length; ++i) {
                    abstractCellWidget = this.containedCells[i];
                    abstractCellWidget.setBounds((int)(abstractCellWidget.getLeftPosition() + n), (int)0, (int)(abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1), (int)this.height);
                    abstractCellWidget.setOnScreen((boolean)true);
                    abstractCellWidget.setHighlighted((boolean)this.isHighlighted());
                }
            }
        }
    }

    private boolean areAllCellsFittingIn() {
        if (super.children == null) {
            return true;
        }
        return this.containedCells[this.containedCells.length - 1].getRightPosition() < super.width - 2;
    }

    private void removeNotFittingCells() {
        if (this.cellOmissionType == 0) {
            LineEngine lineEngine = LineEngine.getInstance();
            while (this.containedCells.length - 1 > this.cellOmissionOffset && this.containedCells[this.containedCells.length - 1].getRightPosition() >= this.width - 2) {
                List list = Arrays.asList(this.containedCells);
                this.containedCells = new AbstractCellWidget[this.containedCells.length - 1];
                int n;
                for (n = 0; n < this.cellOmissionOffset; ++n) {
                    this.containedCells[n] = (AbstractCellWidget)list.get(n);
                }
                ((AbstractCellWidget)list.get(this.cellOmissionOffset)).setOnScreen(false);
                for (n = this.cellOmissionOffset; n < this.containedCells.length; ++n) {
                    this.containedCells[n] = (AbstractCellWidget)list.get(n + 1);
                }
                lineEngine.initializeEngine(this.lineDescription, this.containedCells, this.containedCells.length, this.width);
                lineEngine.evaluatePositions();
            }
        } else if (this.cellOmissionType == 1) {
            LineEngine lineEngine = LineEngine.getInstance();
            while (this.containedCells.length > this.cellOmissionOffset && this.containedCells[this.containedCells.length - 1].getRightPosition() >= this.width - 1) {
                List list = Arrays.asList(this.containedCells);
                this.containedCells = new AbstractCellWidget[this.containedCells.length - 1];
                for (int i = 0; i < this.containedCells.length; ++i) {
                    this.containedCells[i] = (AbstractCellWidget)list.get(i);
                }
                ((AbstractCellWidget)list.get(list.size() - 1)).setOnScreen(false);
                lineEngine.initializeEngine(this.lineDescription, this.containedCells, this.containedCells.length, this.width);
                lineEngine.evaluatePositions();
            }
        }
    }

    public void cellChanged(AbstractCellWidget abstractCellWidget) {
        for (int i = 0; i < this.containedCells.length; ++i) {
            this.containedCells[i].setInvalid(true);
        }
        this.setCompositeDirty(0);
    }

    public void setCellOmissionType(int n) {
        this.cellOmissionType = n;
    }

    public void setCellOmissionOffset(int n) {
        this.cellOmissionOffset = n;
    }

    public void setCellSpacing(int n) {
        this.cellSpacing = n;
    }

    public void setAlignment(int n, int n2) {
        this.alignmentH = n;
        this.alignmentV = n2;
    }

    protected int calculateXOffset() {
        int n;
        switch (this.alignmentH) {
            case 1: {
                n = 0;
                break;
            }
            case 2: {
                n = (this.width - this.getContentWidth()) / 2;
                break;
            }
            case 3: {
                n = this.width - this.getContentWidth();
                break;
            }
            default: {
                n = 0;
            }
        }
        return n;
    }

    private int getContentWidth() {
        return this.containedCells[this.containedCells.length - 1].getRightPosition() - this.containedCells[0].getLeftPosition();
    }
}

