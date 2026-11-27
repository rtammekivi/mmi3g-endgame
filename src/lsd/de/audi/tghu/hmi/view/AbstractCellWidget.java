/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Composite;

public abstract class AbstractCellWidget
extends AbstractWidget
implements Alignment {
    protected static final LogChannel cellsLogChannel = Framework.getLogChannel("Fw.Widgets.Cells");
    protected int alignmentH = 1;
    protected int alignmentV = -1;
    protected int cellEvaluationDirection = 0;
    protected int cellType = 0;
    protected int centerPosition = 0;
    protected int leftOffset = 0;
    protected int leftPosition = 0;
    protected int rightOffset = 0;
    protected int rightPosition = 0;
    protected int baseLineY = -1;
    protected int compositeIndex = 0;
    protected int fontIndex = 0;
    private boolean abbreviationAllowed = true;
    protected boolean isPooled = false;

    public AbstractCellWidget(int n) {
        this.cellType = n;
    }

    public abstract int getContentWidth();

    public void disconnecting() {
        this.propagateDisconnecting();
        if (!this.isPooled) {
            this.destroyHWGElements();
        }
    }

    public void setAlignment(int n, int n2, int n3, int n4) {
        this.alignmentH = n;
        this.leftOffset = n2;
        this.rightOffset = n3;
        this.centerPosition = n4;
    }

    public void setVerticalAlignment(int n, int n2) {
        this.alignmentV = n;
        this.baseLineY = n2;
    }

    public void setStandardComposite(Composite[] compositeArray, boolean[] blArray, int n) {
        this.composites = compositeArray;
        this.compositeDirty = blArray;
        this.compositeIndex = n;
    }

    public void initCell(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory) {
        this.terminal = hMITerminalImpl;
        this.screenFactory = abstractScreenFactory;
    }

    protected void afterPaint(RedrawContext redrawContext) {
    }

    public void setCellEvaluationDirection(int n) {
        this.cellEvaluationDirection = n;
    }

    public int getCellType() {
        return this.cellType;
    }

    public void setLeftPosition(int n) {
        this.leftPosition = n;
    }

    public int getLeftPosition() {
        return this.leftPosition;
    }

    public void setRightPosition(int n) {
        this.rightPosition = n;
    }

    public int getRightPosition() {
        return this.rightPosition;
    }

    public int getSize() {
        int n = this.getContentWidth();
        if (n == 0) {
            return 0;
        }
        return n + this.leftOffset + this.rightOffset;
    }

    protected int calculateXOffset() {
        int n;
        switch (this.alignmentH) {
            case 1: {
                n = this.leftOffset;
                break;
            }
            case 2: {
                if (this.centerPosition < 0) {
                    n = (this.width - this.getContentWidth()) / 2;
                    break;
                }
                if (this.cellEvaluationDirection == 0) {
                    n = this.centerPosition - this.getContentWidth() / 2;
                    break;
                }
                n = this.width - this.centerPosition - this.getContentWidth() / 2;
                break;
            }
            case 3: {
                n = this.width - this.getContentWidth() - this.rightOffset;
                break;
            }
            default: {
                n = 0;
            }
        }
        return n;
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (this.parent != null && this.parent.isInstance(32)) {
            ((ICellManager)((Object)this.parent)).cellChanged(this);
        }
    }

    public void cleanUp(boolean bl) {
        this.model = null;
        this.bitmapIndices = null;
        this.screenFactory = null;
        this.widgetState = 103;
        this.rightOffset = 0;
        this.leftOffset = 0;
        this.fontIndex = 0;
        this.alignmentH = 1;
        this.alignmentV = -1;
        this.baseLineY = -1;
        this.setStandardComposite(null, null, -1);
    }

    public void setFontIndex(int n) {
        this.fontIndex = n;
    }

    public void setPooled(boolean bl) {
        this.isPooled = bl;
    }

    protected void destroyHWGElements() {
        AbstractWidget.logChannel.log(10000000, "AbstractCellWidget#destroyHWGElements nothing is done if this method is not overwritten");
    }

    protected boolean checkComposites() {
        if (this.composites == null || this.composites.length <= this.compositeIndex || this.composites[this.compositeIndex] == null) {
            AbstractWidget.logChannel.log(100000, "AbstractCellWidget#checkComposites no composite to render to: %1", (Object)this);
            return false;
        }
        return true;
    }

    protected boolean isCompositeDirty() {
        return this.compositeDirty != null && this.compositeDirty.length > this.compositeIndex && this.compositeDirty[this.compositeIndex];
    }

    public boolean isAbbreviationAllowed() {
        return this.abbreviationAllowed;
    }

    public void setAbbreviationAllowed(boolean bl) {
        this.abbreviationAllowed = bl;
    }
}

