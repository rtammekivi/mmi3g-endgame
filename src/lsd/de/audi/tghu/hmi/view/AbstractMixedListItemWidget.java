/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Drawable;

public abstract class AbstractMixedListItemWidget
extends AbstractWidget {
    protected static final int COMPOSITE_BACKGROUND = 0;
    protected static final int HORIZONTAL_OFFSET = 9;
    protected static final int MIXED_LIST_ROW_HEIGHT_TOP = 34;
    protected static final int MIXED_LIST_ROW_HEIGHT_CENTER = 31;
    protected static final int MIXED_LIST_ROW_HEIGHT_BOTTOM = 33;
    protected static final int BORDER_WIDTH = 2;
    private static byte[] roundRectCmds;
    private static float[] roundRectPoly;
    private static Path roundRectPath;
    protected AbstractCellWidget[][] cellTable;
    protected ListLineDescription[] currentLineDescriptions;
    protected int containercompositeID = -1;

    public void setX(int n) {
        super.setX(n);
        if (this.composites[0] != null) {
            this.composites[0].setPosition(n, this.y);
        }
    }

    public void setY(int n) {
        super.setY(n);
        if (this.composites[0] != null) {
            this.composites[0].setPosition(this.x, n);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.terminal = hMITerminalImpl;
        if (this.model != null) {
            this.readModelData();
        }
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.destroyHWGElements();
        super.disconnecting();
        this.releaseCells();
    }

    public void render(RedrawContext redrawContext) {
        AbstractWidget.logChannel.log(10000000, "AbstractMixedListItemWidget#render %1", (Object)this);
        if (this.composites != null && this.compositeDirty != null && this.compositeDirty[0]) {
            AbstractWidget.logChannel.log(10000000, "AbstractMixedListItemWidget#render x: %1, y: %2, opacity: %3 ", (double)this.x, (double)this.y, (double)this.opacity);
            this.initializeComposites(redrawContext);
            this.evaluateCellPositions();
        }
    }

    protected int getCompositeCount() {
        return 1;
    }

    protected abstract void readModelData();

    protected void releaseCells() {
        if (super.children != null) {
            final AbstractCellFactory cellFactory = super.terminal.getCellFactory();
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                if (super.children.get(i) != null) {
                    cellFactory.releaseCell((AbstractCellWidget)super.children.get(i));
                }
            }
            super.children.clear();
        }
        if (this.cellTable != null) {
            for (int j = 0; j < this.cellTable.length; ++j) {
                for (int k = 0; k < this.cellTable[j].length; ++k) {
                    this.cellTable[j][k] = null;
                }
            }
        }
    }

    protected void clearLineDescriptions() {
        this.currentLineDescriptions = null;
    }

    private void destroyHWGElements() {
        if (this.composites != null && this.composites.length > 0 && this.composites[0] != null) {
            this.composites[0].clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.composites[0]);
            this.composites[0] = null;
        }
    }

    private void evaluateCellPositions() {
        if (this.currentLineDescriptions != null && this.cellTable != null && this.currentLineDescriptions.length == this.cellTable.length) {
            LineEngine lineEngine = LineEngine.getInstance();
            ListLineDescription listLineDescription;
            AbstractCellWidget[] abstractCellWidgetArray;
            for (int i = 0; i < this.currentLineDescriptions.length; ++i) {
                listLineDescription = this.currentLineDescriptions[i];
                abstractCellWidgetArray = this.cellTable[i];
                if (!(listLineDescription == null || abstractCellWidgetArray == null)) {
                    lineEngine.initializeEngine(listLineDescription, abstractCellWidgetArray, listLineDescription.cellTypes.length, this.width - 4 - 18);
                    lineEngine.evaluatePositions();
                    AbstractCellWidget abstractCellWidget;
                    for (int j = 0; j < listLineDescription.cellTypes.length; ++j) {
                        abstractCellWidget = abstractCellWidgetArray[j];
                        if (abstractCellWidget != null) {
                            abstractCellWidget.setX(11 + abstractCellWidget.getLeftPosition());
                            abstractCellWidget.setWidth(abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1);
                        }
                    }
                }
            }
        }
    }

    private void initializeComposites(RedrawContext redrawContext) {
        this.containercompositeID = redrawContext.getCompositeID();
        if (this.composites[0] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[0] = hWGManager.getComposite(this.width + 1, this.height + 1);
            this.composites[0].setPosition(this.x, this.y);
            hWGManager.addDrawable(this.composites[0], 10, this.containercompositeID);
        }
        this.composites[0].clearDrawables();
        if (this.children != null && this.children.size() > 0 && this.bitmapIndices != null && this.bitmapIndices.length >= 1) {
            this.composites[0].addDrawable(this.getBitmap(this.bitmapIndices.length - 1), 0);
        }
    }

    private static void initializePaths() {
        if (roundRectPath == null || roundRectCmds == null || roundRectPoly == null) {
            roundRectPath = new Path(10, 30);
            roundRectCmds = new byte[]{2, 4, 20, 4, 20, 4, 20, 4, 20, 0};
            roundRectPoly = new float[30];
            roundRectPath.append(roundRectCmds, roundRectPoly);
        }
    }

    static {
        AbstractMixedListItemWidget.initializePaths();
    }
}

