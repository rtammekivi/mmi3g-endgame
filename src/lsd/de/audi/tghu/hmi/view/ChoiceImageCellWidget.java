/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import fi.hybrid.hwg.Bitmap;

public class ChoiceImageCellWidget
extends ImageCellWidget {
    private int[] mapping;
    private boolean widthIsCurrentWidth = false;
    private int count = 0;
    private int startIndex = 0;

    public ChoiceImageCellWidget() {
        this.cellType = 4;
    }

    public void setBitmaps(int[] nArray) {
        super.setBitmaps(nArray);
        this.startIndex = 0;
        this.count = nArray == null ? 0 : nArray.length;
    }

    public void setMulticolorBitmaps(int[][] nArray) {
        this.count = nArray == null || nArray[0] == null ? 0 : nArray[0].length;
        super.setMulticolorBitmaps(nArray);
    }

    public int getContentWidth() {
        int n = 0;
        if (this.widthIsCurrentWidth) {
            n = super.getContentWidth();
        } else {
            Bitmap bitmap = null;
            int n2 = 0;
            for (int i = this.startIndex; i < this.count; ++i) {
                if (!(this.bitmapIndices[i] == -1)) {
                    bitmap = this.getBitmap(i);
                    if (bitmap != null) {
                        n2 = bitmap.getWidth();
                    }
                    if (!(n2 <= n)) {
                        n = n2;
                    }
                }
            }
        }
        return n;
    }

    public void setMapping(int[] nArray) {
        this.mapping = nArray;
    }

    public void setRange(int n, int n2) {
        this.startIndex = n;
        this.count = n2;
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
                this.bitmapIndex = n2;
            } else {
                AbstractWidget.logChannel.log(100000000, "ChoiceImageCellWidget#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else {
            this.bitmapIndex = n;
        }
    }

    public int getValue() {
        return this.bitmapIndex;
    }

    public void setWidthBehaviour(boolean bl) {
        this.widthIsCurrentWidth = bl;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 2) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: 
                case 14: {
                    this.updateValue();
                    if (this.parent != null && this.parent.isInstance(32)) {
                        ((ICellManager)((Object)this.parent)).cellChanged(this);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "ChoiceImageCellWidget#processModelUpdateEvent updateEvent received but parent is not a cell manager. this: %1 parent: %2", (Object)this, (Object)this.parent);
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "ChoiceImageCellWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    protected void updateValue() {
        int n = ((ChoiceModelGUI)this.model).getValue();
        if (this.processStateChange == 1) {
            n <<= 2;
        }
        this.setValue(n);
    }

    public void cleanUp(boolean bl) {
        this.widthIsCurrentWidth = false;
        this.startIndex = 0;
        this.count = 0;
        this.mapping = null;
        super.cleanUp(bl);
    }
}

