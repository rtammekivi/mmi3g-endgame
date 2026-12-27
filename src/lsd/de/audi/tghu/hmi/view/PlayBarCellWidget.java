package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

public class PlayBarCellWidget extends AbstractRangeCellWidget {
    private static final int LEFT = 0;
    private static final int MIDDLE = 1;
    private static final int RIGHT = 2;
    private static final int FILL = 3;
    private final int barWidth;
    private int fillOffsetX;
    private int fillOffsetY;
    private int bitmapFormat = Bitmap.RGBA;
    private int barHeight;
    private Composite bar;
    private Composite frame;
    private Composite fillClip;
    private Composite fill;
    private final Bitmap[] bitmaps = new Bitmap[6];
    private final Composite[] parts = new Composite[6];

    public PlayBarCellWidget(int width) {
        this.barWidth = width;
    }

    public void setFillOffset(int x, int y) {
        this.fillOffsetX = x;
        this.fillOffsetY = y;
    }

    public void setBitmapFormat(int format) {
        this.bitmapFormat = format;
    }

    public int getContentWidth() {
        return this.barWidth;
    }

    public void connected(HMITerminalImpl terminal, AbstractScreenFactory screenFactory, boolean reinit) {
        this.initConnect(terminal, screenFactory);
        this.updateValue();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        this.updateValue();
        if (this.parent != null && this.parent.isInstance(32)) {
            ((ICellManager)((Object)this.parent)).cellChanged(this);
        }
    }

    private void updateValue() {
        if (this.model instanceof RangeModelGUI) {
            RangeModelGUI range = (RangeModelGUI)this.model;
            this.setLimits(range.getMinimum(), range.getMaximum(), range.getStep());
            this.setValue(range.getValue());
        }
    }

    public void render(RedrawContext redrawContext) {
        if (!this.checkComposites() || !this.isCompositeDirty()) {
            return;
        }
        if (this.bar == null) {
            this.createBar();
        }
        int color = redrawContext.getColor(this.getCurrentVisState());
        for (int i = 0; i < this.bitmaps.length; ++i) {
            this.bitmaps[i].setModulateColor(color);
        }
        int fillWidth = this.barWidth - 2 * this.fillOffsetX;
        int span = this.maximum - this.minimum;
        float part = span > 0 ? (float)(this.currentValue - this.minimum) / (float)span : 0.0f;
        int shift = (int)((float)fillWidth * (Math.max(0.0f, Math.min(1.0f, part)) - 1.0f));
        this.fillClip.setPosition(shift + this.fillOffsetX, this.fillOffsetY);
        this.fill.setPosition(-shift, 0);
        this.bar.setPosition(this.x + this.calculateXOffset(), this.y + (this.height - this.barHeight) / 2);
        this.composites[this.compositeIndex].addDrawable(this.bar, 0);
    }

    private void createBar() {
        HWGManager hwgManager = this.terminal.getHWGManager();
        int fillWidth = this.barWidth - 2 * this.fillOffsetX;
        this.barHeight = this.getBitmap(MIDDLE, this.bitmapFormat).getHeight();
        this.frame = this.createRow(LEFT, this.barWidth);
        this.fill = this.createRow(FILL, fillWidth);
        this.fillClip = hwgManager.getComposite(fillWidth, this.barHeight);
        this.fillClip.addDrawable(this.fill, 0);
        this.bar = hwgManager.getComposite(this.barWidth, this.barHeight);
        this.bar.addDrawable(this.fillClip, 0);
        this.bar.addDrawable(this.frame, -10);
    }

    private Composite createRow(int first, int rowWidth) {
        Composite row = this.terminal.getHWGManager().getComposite(rowWidth, this.barHeight);
        Composite left = this.createPart(first + LEFT);
        Composite middle = this.createPart(first + MIDDLE);
        Composite right = this.createPart(first + RIGHT);
        middle.setPosition(left.getWidth(), 0);
        right.setPosition(rowWidth - right.getWidth(), 0);
        row.addDrawable(left, 0);
        row.addDrawable(middle, 0);
        row.addDrawable(right, 0);
        return row;
    }

    private Composite createPart(int index) {
        Bitmap bitmap = this.getBitmap(index, this.bitmapFormat);
        this.parts[index] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
        this.parts[index].addDrawable(bitmap, 0);
        this.bitmaps[index] = bitmap;
        return this.parts[index];
    }

    protected void destroyHWGElements() {
        this.destroy(this.bar);
        this.destroy(this.fillClip);
        this.destroy(this.frame);
        this.destroy(this.fill);
        for (int i = 0; i < this.parts.length; ++i) {
            this.destroy(this.parts[i]);
            this.parts[i] = null;
            this.bitmaps[i] = null;
        }
        this.bar = null;
        this.fillClip = null;
        this.frame = null;
        this.fill = null;
    }

    private void destroy(Composite composite) {
        if (composite != null) {
            composite.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(composite);
        }
    }
}
