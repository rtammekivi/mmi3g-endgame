/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Composite;
import java.util.ArrayList;
import java.util.Collection;
import fi.hybrid.hwg.Drawable;

public class ContainerCellWidget
extends AbstractCellWidget
implements ICellManager {
    private int cellSpacing = 10;
    private int lastFittingCell = 0;

    public ContainerCellWidget() {
        super(8);
        this.role |= 0xA0;
    }

    public ContainerCellWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        if (super.children == null) {
            AbstractWidget.logChannel.log(10000000, "ContainerCellWidget#connected No children in ContainerCell");
            return;
        }
        AbstractCellWidget abstractCellWidget;
        for (int size = super.children.size(), i = 0; i < size; ++i) {
            abstractCellWidget = (AbstractCellWidget)super.children.get(i);
            if (abstractCellWidget.getCellType() == 2) {
                ((ChoiceLabelCellWidget)abstractCellWidget).setWidthBehaviour(true);
            }
            else if (abstractCellWidget.getCellType() == 4) {
                ((ChoiceImageCellWidget)abstractCellWidget).setWidthBehaviour(true);
            }
        }
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
        if (!super.parent.isInstance(32)) {
            super.compositeIndex = 0;
            hmiTerminalImpl.getAnimationController().registerWidget(this, 4);
            if (super.composites == null || super.composites[super.compositeIndex] == null) {
                super.composites = new Composite[1];
                super.compositeDirty = new boolean[1];
            }
            this.setCompositeDirty(super.compositeIndex);
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (this.parent != null && !this.parent.isInstance(32)) {
            if (bl) {
                this.setCompositesDirty(true);
            } else if (this.composites != null && this.composites[this.compositeIndex] != null) {
                this.composites[this.compositeIndex].clearDrawables();
            }
        }
    }

    public void disconnecting() {
        if (!this.parent.isInstance(32)) {
            this.freeComposites();
        }
        this.propagateDisconnecting();
    }

    public void setCellSpacing(int n) {
        this.cellSpacing = n;
    }

    public void render(RedrawContext redrawContext) {
        if (this.children != null && this.composites != null && this.compositeIndex < this.composites.length && this.compositeDirty != null && this.compositeDirty[this.compositeIndex]) {
            if (!this.parent.isInstance(32)) {
                if (this.composites[this.compositeIndex] == null) {
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    this.composites[this.compositeIndex] = hWGManager.getComposite(this.width, this.height);
                    this.composites[this.compositeIndex].setPosition(this.x, this.y);
                    hWGManager.addDrawable(this.composites[this.compositeIndex], 40, redrawContext.getCompositeID());
                    this.composites[this.compositeIndex].setOpacity(this.opacity);
                    this.setStandardComposite(this.composites, this.compositeDirty, this.compositeIndex);
                }
                this.composites[this.compositeIndex].clearDrawables();
            } else if (this.composites[this.compositeIndex] == null) {
                AbstractWidget.logChannel.log(10000, "ContainerCellWidget#render no composite to render to, parent is cellmanager");
                return;
            }
            this.computeCellBounds();
        }
    }

    protected void afterPaint(RedrawContext redrawContext) {
        if (!this.parent.isInstance(32)) {
            this.setCompositesDirty(false);
        }
    }

    private void computeCellBounds() {
        int n3 = 0;
        int n4 = 0;
        int n5 = this.children.size();
        this.lastFittingCell = n5 - 1;
        int n6 = 0;
        int n2;
        AbstractCellWidget abstractCellWidget;
        for (n2 = 0; n2 < n5; ++n2) {
            abstractCellWidget = (AbstractCellWidget)this.children.get(n2);
            if (abstractCellWidget.hasState(3)) {
                n4 = abstractCellWidget.getSize();
                if (n3 + n4 > this.width) {
                    this.lastFittingCell = n2 - 1;
                    if (this.width - n3 < n4) {
                        n4 = this.width - n3;
                    }
                    n6 = n4;
                    n3 += n4 + this.cellSpacing;
                    break;
                }
                n3 += n4 + this.cellSpacing;
            }
        }
        n3 -= this.cellSpacing;
        int n7 = this.getStartPosition(n3);
        int n;
        for (n2 = 0; n2 <= this.lastFittingCell; ++n2) {
            abstractCellWidget = (AbstractCellWidget)this.children.get(n2);
            if (abstractCellWidget.hasState(3)) {
                abstractCellWidget.setHeight(this.height);
                n = this.calculateYOffset(abstractCellWidget);
                n4 = abstractCellWidget.getSize();
                abstractCellWidget.setBounds(n7, n, n4, this.height);
                n7 += n4 + this.cellSpacing;
                abstractCellWidget.setInvalid(true);
            }
        }
        for (n2 = this.lastFittingCell + 1; n2 < n5; ++n2) {
            abstractCellWidget = (AbstractCellWidget)this.children.get(n2);
            n = this.calculateYOffset(abstractCellWidget);
            abstractCellWidget.setBounds(this.leftPosition + this.width, n, 0, this.height);
            abstractCellWidget.setInvalid(false);
        }
        if (n6 > 0) {
            abstractCellWidget = (AbstractCellWidget)this.children.get(this.lastFittingCell + 1);
            abstractCellWidget.setHeight(this.height);
            n = this.calculateYOffset(abstractCellWidget);
            abstractCellWidget.setBounds(n7, n, n6, this.height);
            abstractCellWidget.setInvalid(true);
        }
        this.doAbbreviationCheck();
    }

    private void doAbbreviationCheck() {
        int i;
        int n = this.children.size();
        for (i = n - 1; i >= 0; --i) {
            AbstractCellWidget abstractCellWidget = (AbstractCellWidget)this.children.get(i);
            if (abstractCellWidget.hasState(3) && !abstractCellWidget.isAbbreviationAllowed() && abstractCellWidget.getSize() > abstractCellWidget.width) {
                int n2 = abstractCellWidget.getSize() - abstractCellWidget.getWidth();
                abstractCellWidget.setWidth(abstractCellWidget.getSize());
                abstractCellWidget.setInvalid(true);
                if (abstractCellWidget.getX() - n2 >= 0) {
                    abstractCellWidget.setX(abstractCellWidget.getX() - n2);
                } else {
                    abstractCellWidget.setX(0);
                }
                if (i > 0) {
                    for (int j = i - 1; j >= 0; --j) {
                        abstractCellWidget = (AbstractCellWidget)this.children.get(j);
                        if (abstractCellWidget.hasState(3)) {
                            if (abstractCellWidget.getWidth() - n2 >= 0) {
                                abstractCellWidget.setWidth(abstractCellWidget.getWidth() - n2);
                                abstractCellWidget.setInvalid(true);
                                break;
                            }
                            n2 -= abstractCellWidget.getWidth();
                            abstractCellWidget.setWidth(0);
                            abstractCellWidget.setInvalid(false);
                        }
                    }
                }
            }
        }
    }

    private int calculateYOffset(AbstractCellWidget abstractCellWidget) {
        if (this.alignmentV == 7) {
            return this.baseLineY - abstractCellWidget.getHeight();
        }
        if (this.alignmentV == 5) {
            return (this.height - abstractCellWidget.getHeight()) / 2;
        }
        return 0;
    }

    public void cellChanged(AbstractCellWidget abstractCellWidget) {
        AbstractWidget.logChannelEvent.log(10000000, "ContainerCellWidget#cellChanged called");
        if (this.parent.isInstance(32)) {
            ((ICellManager)((Object)this.parent)).cellChanged(this);
        } else {
            this.setInvalid(true);
        }
    }

    public void setInvalid(final boolean b) {
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setInvalid(b);
            }
            if (!super.parent.isInstance(32) && super.compositeDirty != null && super.compositeDirty.length > super.compositeIndex) {
                super.compositeDirty[super.compositeIndex] = b;
            }
        }
        super.setInvalid(b);
    }

    public void setStandardComposite(Composite[] compositeArray, boolean[] blArray, int n) {
        super.setStandardComposite(compositeArray, blArray, n);
        if (this.children != null) {
            int n2 = this.children.size();
            for (int i = 0; i < n2; ++i) {
                ((AbstractCellWidget)this.children.get(i)).setStandardComposite(compositeArray, this.compositeDirty, this.compositeIndex);
            }
        }
    }

    private int getStartPosition(int n) {
        switch (this.alignmentH) {
            case 1: {
                return this.leftPosition;
            }
            case 2: {
                return this.leftPosition + (this.width - n) / 2;
            }
            case 3: {
                return this.leftPosition + (this.width - n);
            }
        }
        return this.leftPosition + (this.width - n) / 2;
    }

    int getVisibleWidth() {
        int n = 0;
        for (int i = 0; i < this.children.size(); ++i) {
            AbstractCellWidget abstractCellWidget = (AbstractCellWidget)this.children.get(i);
            if (abstractCellWidget.hasState(3)) {
                n += abstractCellWidget.getSize() + this.cellSpacing;
            }
        }
        return Math.max(0, n - this.cellSpacing);
    }

    public int getContentWidth() {
        int n = 0;
        if (this.children != null) {
            int n2 = this.children.size();
            for (int i = 0; i < n2; ++i) {
                n += ((AbstractCellWidget)this.children.get(i)).getSize();
            }
            if (n2 > 0) {
                n += (n2 - 1) * this.cellSpacing;
            }
        }
        return n;
    }

    public void cleanUp(final boolean b) {
        if (super.children != null) {
            final AbstractCellFactory cellFactory = super.terminal.getCellFactory();
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                cellFactory.releaseCell((AbstractCellWidget)super.children.get(i));
            }
            super.children.clear();
        }
        this.cellSpacing = 10;
        this.lastFittingCell = 0;
        super.cleanUp(b);
    }

    public boolean areAllCellsFittingIn() {
        if (this.children == null) {
            return true;
        }
        this.computeCellBounds();
        return this.lastFittingCell + 1 == this.children.size();
    }

    public int getNoOfChildren() {
        if (this.children == null) {
            return 0;
        }
        return this.children.size();
    }

    public ArrayList removeNotFittingCells() {
        if (this.children != null) {
            if (this.areAllCellsFittingIn()) {
                return null;
            }
            int n = this.children.size();
            ArrayList arrayList = new ArrayList(n - (this.lastFittingCell + 1));
            AbstractCellWidget abstractCellWidget;
            for (int i = this.lastFittingCell + 1; i < n; ++i) {
                abstractCellWidget = (AbstractCellWidget)this.children.get(i);
                arrayList.add(abstractCellWidget);
            }
            this.children.removeAll(arrayList);
            return arrayList;
        }
        return null;
    }

    public int getSizeForNextCell() {
        if (this.children == null) {
            return this.width;
        }
        this.computeCellBounds();
        if (this.lastFittingCell >= 0 && this.lastFittingCell < this.children.size()) {
            AbstractCellWidget abstractCellWidget = (AbstractCellWidget)this.children.get(this.lastFittingCell);
            if (abstractCellWidget != null) {
                int n = this.leftPosition + this.width - (this.cellSpacing + abstractCellWidget.getX() + abstractCellWidget.getSize());
                if (n < 0) {
                    n = 0;
                }
                return n;
            }
            return 0;
        }
        return this.width;
    }
}

