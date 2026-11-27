/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractTextfieldWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.TextToolExport;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;

public class TextfieldWidget
extends AbstractTextfieldWidget
implements TextToolExport {
    private Bitmap textfieldTexture;
    private static final int COMPOSITE_WIDTH = 350;
    private static final int COMPOSITE_COUNT = 2;
    private Composite[] bitmapComposites = null;
    private Composite[] textfieldComposites = null;

    public TextfieldWidget() {
        this.textfieldComposites = new Composite[2];
        this.compositeDirty = new boolean[2];
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.bitmapComposites == null || this.bitmapComposites.length < this.currentRows) {
            this.bitmapComposites = new Composite[this.currentRows];
        }
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        final HWGManager hwgManager = super.terminal.getHWGManager();
        if (this.textfieldComposites[0] != null) {
            hwgManager.releaseDrawableMenuLine(this.textfieldComposites[0]);
            this.textfieldComposites[0].clearDrawables();
            hwgManager.destroyDrawable(this.textfieldComposites[0]);
            this.textfieldComposites[0] = null;
        }
        if (this.textfieldComposites[1] != null) {
            hwgManager.releaseDrawableMenuLine(this.textfieldComposites[1]);
            this.textfieldComposites[1].clearDrawables();
            hwgManager.destroyDrawable(this.textfieldComposites[1]);
            this.textfieldComposites[1] = null;
        }
        if (this.bitmapComposites != null) {
            for (int i = 0; i < this.bitmapComposites.length; ++i) {
                if (this.bitmapComposites[i] != null) {
                    this.bitmapComposites[i].clearDrawables();
                    hwgManager.destroyDrawable(this.bitmapComposites[i]);
                    this.bitmapComposites[i] = null;
                }
            }
        }
        if (this.textfieldTexture != null) {
            hwgManager.destroyDrawable(this.textfieldTexture);
            this.textfieldTexture = null;
        }
        for (int j = 0; j < super.maxRows; ++j) {
            this.releaseCells(j);
        }
        super.labelCell0 = null;
        super.labelCell1 = null;
        super.textfieldCell0 = null;
        super.textfieldCell1 = null;
    }

    public void setCurrentLineDescription(int n) {
        super.setCurrentLineDescription(0);
        if (this.textfieldCell0 != null) {
            this.textfieldCell0.setInversePaint(true);
            this.textfieldCell0.setFontIndex(1);
        }
        if (this.textfieldCell1 != null) {
            this.textfieldCell1.setInversePaint(true);
            this.textfieldCell1.setFontIndex(1);
        }
    }

    public void preparePageFlipAnimation(int n) {
    }

    public void releaseStaticComposites() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        for (int i = 0; i < this.textfieldComposites.length; ++i) {
            if (this.textfieldComposites[i] != null) {
                hWGManager.releaseDrawableMenuLine(this.textfieldComposites[i]);
            }
        }
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        if (this.staticCompositeCount > 0) {
            AbstractWidget.logChannel.log(10000, "TextfieldWidget#setPaintArea ERROR: There must not be any composites assigned when setPaintArea is called. Number of composites is: %1", (long)this.staticCompositeCount);
        }
        if (n6 > 0) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.setBounds(n, n2, n3, n4);
            this.setOnScreen(true);
            this.lineOffset = n5;
            this.visibleRows = n6;
            this.pageLine = n7;
            if (this.textfieldComposites[0] == null) {
                this.textfieldComposites[0] = hWGManager.getComposite(350, this.terminal.getLayout().getRowOverall());
            }
            hWGManager.addDrawableMenuLine(this.textfieldComposites[0]);
            this.textfieldComposites[0].setOpacity(this.opacity);
            this.textfieldComposites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
            this.setStandardComposite(0, this.textfieldComposites, this.compositeDirty, 0);
            this.setCompositeDirty(0);
            if (n6 >= 2) {
                if (this.textfieldComposites[1] == null) {
                    this.textfieldComposites[1] = hWGManager.getComposite(350, this.terminal.getLayout().getRowOverall());
                }
                hWGManager.addDrawableMenuLine(this.textfieldComposites[1]);
                this.textfieldComposites[1].setOpacity(this.opacity);
                this.textfieldComposites[1].setPosition(0, this.textfieldComposites[0].getPosY() + this.terminal.getLayout().getRowOverall());
                this.setStandardComposite(1, this.textfieldComposites, this.compositeDirty, 1);
                this.setCompositeDirty(1);
                if (n6 > 2) {
                    AbstractWidget.logChannel.log(10000, "TextfieldWidget#setPaintArea Error: more than 2 visibleRows. VisibleRows: %1", (long)n6);
                }
            }
            int n8;
            for (n8 = 0; n8 < n6; ++n8) {
                this.setCellsOnScreen(n8, true);
            }
            for (n8 = n6; n8 < this.maxRows; ++n8) {
                this.setCellsOnScreen(n8, false);
            }
        } else {
            this.setOnScreen(false);
        }
    }

    protected int releaseLine(int n) {
        if (n < this.currentRows && this.textfieldComposites[n] != null) {
            this.terminal.getHWGManager().releaseDrawableMenuLine(this.textfieldComposites[n]);
            return 1;
        }
        AbstractWidget.logChannel.log(10000, "TextfieldWidget#releaseLine no composites to release for line %1", (long)n);
        return 0;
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
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.currentRows <= 2) {
            this.visibleRows = this.currentRows;
            if (this.textfieldComposites[n] == null) {
                this.textfieldComposites[n] = hWGManager.getComposite(350, hWGManager.getLayout().getRowOverall());
            }
            hWGManager.addDrawableMenuLine(this.textfieldComposites[n]);
            this.textfieldComposites[n].setOpacity(this.opacity);
        } else {
            AbstractWidget.logChannel.log(10000, "TextfieldWidget#renderLine Error: more than 2 visibleRows. VisibleRows: %1", (long)this.visibleRows);
        }
        this.textfieldComposites[n].setPosition(0, n2);
        this.setOnScreen(true);
        if (this.cellWidgetTable != null) {
            this.setCellsOnScreen(n, true);
            this.setStandardComposite(n, this.textfieldComposites, this.compositeDirty, n);
            this.setCompositeDirty(n);
        }
        return 1;
    }

    public void render(RedrawContext redrawContext) {
        AbstractWidget.logChannel.log(100000000, "TextfieldWidget#render this: %1 width: %2", (Object)this, (long)this.width);
        Layout layout = this.terminal.getLayout();
        int n = layout.getRowHeight();
        int n2 = layout.getRowOverall();
        if (this.textfieldTexture == null) {
            this.textfieldTexture = this.terminal.getHWGManager().getBitmap(1, 350, this.currentRows * n2 - (n2 - n));
        }
        if (this.compositeDirty[0]) {
            if (this.textfieldComposites[0] != null) {
                this.renderRow(0);
                Graphics2D graphics2D = Graphics2D.getInstance();
                graphics2D.bindTarget(this.textfieldTexture);
                graphics2D.clear(redrawContext.getColor(this.getCurrentVisState()));
                graphics2D.releaseTarget();
                this.textfieldComposites[0].clearDrawables();
                if (this.bitmapComposites[0] == null) {
                    this.bitmapComposites[0] = this.terminal.getHWGManager().getComposite(350, n2);
                }
                this.bitmapComposites[0].clearDrawables();
                this.bitmapComposites[0].addDrawable(this.textfieldTexture, 10);
                if (this.mode == 1) {
                    this.bitmapComposites[0].setPosition(this.imageLabelCell0.getLeftPosition(), 0);
                } else {
                    this.bitmapComposites[0].setPosition(this.textfieldCell0.getLeftPosition(), 0);
                }
                this.textfieldComposites[0].addDrawable(this.bitmapComposites[0], 61);
            } else {
                AbstractWidget.logChannel.log(1000000, "TextfieldWidget#render no composite to render to for row [0]");
            }
        }
        if (this.compositeDirty[1]) {
            if (this.textfieldComposites[1] != null) {
                if (this.currentRows == 2) {
                    this.renderRow(1);
                    this.textfieldComposites[1].clearDrawables();
                    if (this.bitmapComposites[1] == null) {
                        this.bitmapComposites[1] = this.terminal.getHWGManager().getComposite(350, 2 * n2);
                    }
                    this.bitmapComposites[1].clearDrawables();
                    this.bitmapComposites[1].addDrawable(this.textfieldTexture, 10);
                    this.bitmapComposites[1].setPosition(this.textfieldCell1.getLeftPosition(), -n2);
                    this.textfieldComposites[1].addDrawable(this.bitmapComposites[1], 61);
                }
            } else {
                AbstractWidget.logChannel.log(1000000, "TextfieldWidget#render no composite to render to for row [1]");
            }
        }
    }

    private void renderRow(int n) {
        Layout layout = this.terminal.getLayout();
        int n2 = layout.getRowHeight();
        LineEngine lineEngine = LineEngine.getInstance();
        AbstractCellWidget[] abstractCellWidgetArray = null;
        AbstractCellWidget abstractCellWidget = null;
        LineDescription lineDescription;
        if (this.mode == 1 && n == 0) {
            lineDescription = this.lineDescriptions[1];
        } else {
            lineDescription = this.lineDescriptions[0];
        }
        abstractCellWidgetArray = this.cellWidgetTable[n];
        int n3 = this.noOfCells[n];
        lineEngine.initializeEngine((LineDescription)lineDescription, abstractCellWidgetArray, (int)n3, (int)this.width);
        if (lineDescription != null && n3 > 0) {
            lineEngine.evaluatePositions();
            for (int i = 0; i < n3; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setBounds((int)abstractCellWidget.getLeftPosition(), (int)0, (int)(abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1), (int)n2);
                }
            }
        }
    }

    public void pageFlipStopped() {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        super.processModelUpdateEvent(modelUpdateEvent);
        if (modelUpdateEvent.getModelType() == 8) {
            for (int i = 0; i < this.visibleRows; ++i) {
                this.setRowDirty(i);
            }
        }
    }

    protected void initializeLineDescriptions() {
        LineDescription lineDescription = new LineDescription();
        lineDescription.evaluationDirection = 0;
        lineDescription.cellTypes = new int[]{1, 1};
        lineDescription.cellAttributes = new int[2][8];
        int[] nArray = lineDescription.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = 4;
        nArray[3] = 3;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[1];
        nArray[0] = 0;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        lineDescription.cellSpaces = new int[]{14};
        LineDescription lineDescription2 = new LineDescription();
        lineDescription2.evaluationDirection = 0;
        lineDescription2.cellTypes = new int[]{1, 10, 1};
        lineDescription2.cellAttributes = new int[3][8];
        nArray = lineDescription2.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = 4;
        nArray[3] = 3;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription2.cellAttributes[1];
        nArray[0] = 0;
        nArray[1] = 1;
        nArray[2] = 0;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription2.cellAttributes[2];
        nArray[0] = 0;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        lineDescription2.cellSpaces = new int[]{14, 0};
        this.lineDescriptions = new LineDescription[]{lineDescription, lineDescription2};
    }

    public void setOpacity(float f) {
        super.setOpacity(f);
        for (int i = 0; i < this.textfieldComposites.length; ++i) {
            if (this.textfieldComposites[i] != null) {
                this.textfieldComposites[i].setOpacity(f);
            }
        }
        if (this.toolTip != null) {
            this.toolTip.setOpacity(f);
        }
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        int n4 = layout.getDistance(28);
        int n5 = layout.getDistance(35);
        nArray[0] = n - n4 - n5;
        nArray[1] = nArray[0];
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 - n4 - n5 + n3;
        }
        return nArray;
    }
}

