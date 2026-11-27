/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.SpellerModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Bitmap;

public class ChoiceImageWidget
extends DecoratorWidget {
    private int[] mapping;
    private int[] positions = null;
    private int[] rootPositions = null;
    private int rootPositionModelID = -1;
    private int rootPositionArrayIndex = 0;

    public ChoiceImageWidget() {
    }

    public ChoiceImageWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.parent.role != 8192) {
            hMITerminalImpl.getAnimationController().registerWidget(this, 4);
        }
        if (this.rootPositionModelID != -1 && this.rootPositions != null) {
            this.updateRootPosition();
        }
    }

    public void setStatus(int n) {
        this.setValue(n);
    }

    protected void updateValue() {
        if (this.model != null) {
            int n = this.model.getModelType();
            if (n == 2) {
                this.setValue(((ChoiceModelGUI)this.model).getValue());
            } else if (n == 6) {
                this.setValue(((SpellerModelGUI)this.model).getStatus());
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceImageWidgetClassic#updateValue unknown model type: %1 ", (long)n);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        this.compositeID = redrawContext.getCompositeID();
        if (this.positions == null) {
            super.render(redrawContext);
        }
        else {
            Bitmap currentBitmap = getCurrentBitmap();
            HWGManager hWGManager = this.terminal.getHWGManager();
            int width = currentBitmap.getWidth();
            int height = currentBitmap.getHeight();
            if (this.composites[0] != null) {
                this.composites[0].clearDrawables();
                int width2 = this.composites[0].getWidth();
                int height2 = this.composites[0].getHeight();
                if (width2 < width || height2 < height) {
                    hWGManager.releaseDrawable(this.composites[0], redrawContext.getCompositeID());
                    hWGManager.destroyDrawable(this.composites[0]);
                    this.composites[0] = null;
                }
            }
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(width, height);
                hWGManager.addDrawable(this.composites[0], this.depth, redrawContext.getCompositeID());
            }
            this.composites[0].addDrawable(currentBitmap, 10);
            this.composites[0].setOpacity(this.opacity);
            int i = this.x;
            int i2 = this.y;
            int i3 = this.selectedIndex << 1;
            if (i3 + 1 < this.positions.length) {
                i += this.positions[i3];
                i2 += this.positions[i3 + 1];
            } else {
                AbstractWidget.logChannel.log(10000, "ChoiceImageWidget#render There's no position information for index: %1 available. position array length: %2", this.selectedIndex, this.positions.length);
            }
            int i4 = this.rootPositionArrayIndex << 1;
            if (this.rootPositions != null && i4 + 1 < this.rootPositions.length) {
                i += this.rootPositions[i4];
                i2 += this.rootPositions[i4 + 1];
            }
            this.composites[0].setPosition(i, i2);
        }
    }

    public void setMapping(int[] nArray) {
        this.mapping = nArray;
    }

    public void setValue(int n) {
        if (this.mapping != null) {
            int n2 = -1;
            for (int i = 0; i < this.mapping.length; ++i) {
                if (n == this.mapping[i]) {
                    n2 = i;
                    break;
                }
            }
            if (n2 >= 0) {
                this.selectedIndex = n2;
            } else {
                AbstractWidget.logChannel.log(100000000, "ChoiceImageWidget#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else {
            this.selectedIndex = n;
        }
        this.setCompositeDirty(0);
    }

    public void setPositions(int[] nArray) {
        this.positions = nArray;
    }

    public void setRootPositions(int[] nArray) {
        this.rootPositions = nArray;
    }

    public void setRootPositionModelID(int n) {
        this.rootPositionModelID = n;
    }

    private void updateRootPosition() {
        HMIModel hMIModel = AbstractWidget.hmiService.getModel(this.rootPositionModelID);
        if (hMIModel != null && hMIModel.getModelType() == 2) {
            this.rootPositionArrayIndex = ((ChoiceModelGUI)((Object)hMIModel)).getValue();
        }
    }
}

