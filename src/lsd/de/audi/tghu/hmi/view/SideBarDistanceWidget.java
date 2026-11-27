/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.MetricsModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

public class SideBarDistanceWidget
extends AbstractWidget
implements SideBarItem,
Alignment,
ICellManager {
    public static final int STYLE_DISTANCE = 0;
    public static final int STYLE_HEIGHT = 1;
    public static final int STYLE_TOP_HEIGHT = 2;
    public static final int STYLE_DISTANCE_UNIT_IN_SAME_ROW = 3;
    private static final char LINE_BREAK_SIGN = ' ';
    private static final String NOT_AVAILABLE = "";
    private static final int COMPOSITE_STANDARD = 0;
    private static final int COMPOSITE_BITMAP = 1;
    private int[] textLineCoordinates = null;
    private int[] bitmapCoordinates = null;
    private int textAlignment = 1;
    private int renderStyle = 0;
    private String currentDistance = "";
    private String currentDistanceValue = "";
    private String currentDistanceUnit = "";
    private ClockCellWidget clockCell = null;
    private TextElement textElementLine1 = null;
    private TextElement textElementLine2 = null;
    private int visibilityType = 2;
    private int itemID = 0;

    public SideBarDistanceWidget() {
        this.role |= 0x820;
    }

    public SideBarDistanceWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 2;
    }

    public void add(AbstractWidget abstractWidget) {
        if (abstractWidget instanceof ClockCellWidget) {
            this.clockCell = (ClockCellWidget)abstractWidget;
        }
        super.add(abstractWidget);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.updateValue();
        if (this.clockCell != null) {
            this.clockCell.setAlignment(2, 0, 0, -1);
            this.clockCell.setStandardComposite(this.composites, this.compositeDirty, 0);
        }
        if (this.renderStyle == 1) {
            this.textAlignment = 2;
        }
        this.setCompositesDirty(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.textElementLine1 != null) {
            hWGManager.destroyDrawable(this.textElementLine1);
            this.textElementLine1 = null;
        }
        if (this.textElementLine2 != null) {
            hWGManager.destroyDrawable(this.textElementLine2);
            this.textElementLine2 = null;
        }
        this.currentDistance = NOT_AVAILABLE;
        this.currentDistanceValue = NOT_AVAILABLE;
        this.currentDistanceUnit = NOT_AVAILABLE;
        this.propagateDisconnecting();
    }

    public void setRenderStyle(int n) {
        this.renderStyle = n;
    }

    public void setTextPositions(int[] nArray) {
        this.textLineCoordinates = nArray;
    }

    public void setBitmapPosition(int n, int n2) {
        if (this.bitmapCoordinates == null) {
            this.bitmapCoordinates = new int[2];
        }
        this.bitmapCoordinates[0] = n;
        this.bitmapCoordinates[1] = n2;
    }

    public int getRightEdge() {
        int n = 0;
        int n2 = 0;
        if (this.textElementLine1 == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            Font font = this.getFont(0);
            this.textElementLine1 = hWGManager.getTextElement(font, this.currentDistanceValue, 0);
            this.textElementLine2 = hWGManager.getTextElement(font, this.currentDistanceUnit, 0);
        } else {
            this.textElementLine1.setString(this.currentDistanceValue);
            this.textElementLine2.setString(this.currentDistanceUnit);
        }
        if (this.textLineCoordinates != null && this.textLineCoordinates.length > 3) {
            n = this.textElementLine1.getWidth() + this.textLineCoordinates[0] + this.x;
            n2 = this.textElementLine2.getWidth() + this.textLineCoordinates[2] + this.x;
            if (n2 > n) {
                n = n2;
            }
        }
        if (this.bitmapCoordinates != null) {
            Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
            n2 = bitmap.getWidth() + this.bitmapCoordinates[0] + this.x;
            if (n2 > n) {
                n = n2;
            }
        }
        return n;
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            this.compositeID = redrawContext.getCompositeID();
            Composite composite = this.initializeDefaultComposite(redrawContext, 30);
            composite.clearDrawables();
            switch (this.renderStyle) {
                case 0: {
                    this.renderDistance(redrawContext);
                    break;
                }
                case 3: {
                    this.renderDistance(redrawContext);
                    break;
                }
                case 1: {
                    this.renderHeight(redrawContext);
                    break;
                }
                case 2: {
                    this.renderHeightTopBar(redrawContext);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "SideBarDistanceWidget#render unknown item type configured: %1", (long)this.renderStyle);
                }
            }
        }
    }

    private void renderDistance(RedrawContext redrawContext) {
        if (this.textLineCoordinates != null && this.textLineCoordinates.length > 3) {
            int n = redrawContext.getColor(this.getCurrentVisState());
            if (this.textElementLine1 == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                Font font = redrawContext.getCurrentFont();
                this.textElementLine1 = hWGManager.getTextElement(font, this.currentDistanceValue, n);
                this.textElementLine2 = hWGManager.getTextElement(font, this.currentDistanceUnit, n);
            } else {
                this.textElementLine1.setString(this.currentDistanceValue);
                this.textElementLine1.setColor(n);
                this.textElementLine2.setString(this.currentDistanceUnit);
                this.textElementLine2.setColor(n);
            }
            this.textElementLine1.setPosition(this.getTextXOffset(this.textLineCoordinates[0], this.textElementLine1), this.textLineCoordinates[1]);
            if (this.renderStyle == 3) {
                this.textElementLine2.setPosition(this.getTextXOffset(this.textLineCoordinates[0], this.textElementLine1) + this.textElementLine1.getWidth() + 5, this.textLineCoordinates[1]);
            } else {
                this.textElementLine2.setPosition(this.getTextXOffset(this.textLineCoordinates[2], this.textElementLine2), this.textLineCoordinates[3]);
            }
            this.composites[0].addDrawable(this.textElementLine1, 0);
            this.composites[0].addDrawable(this.textElementLine2, 0);
        }
        if (this.bitmapCoordinates != null) {
            Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
            bitmap.setPosition(this.bitmapCoordinates[0], this.bitmapCoordinates[1]);
            this.composites[0].addDrawable(bitmap, 0);
        }
    }

    private void renderHeight(RedrawContext redrawContext) {
        if (this.textLineCoordinates != null && this.textLineCoordinates.length > 3) {
            int n = 0;
            Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
            int n2 = redrawContext.getColor(this.getCurrentVisState());
            if (this.textElementLine1 == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                Font font = redrawContext.getCurrentFont();
                this.textElementLine1 = hWGManager.getTextElement(font, this.currentDistance, n2);
            } else {
                this.textElementLine1.setString(this.currentDistance);
                this.textElementLine1.setColor(n2);
            }
            int n3 = this.textElementLine1.getWidth();
            this.composites[0].addDrawable(this.textElementLine1, 0);
            if (n3 < this.width - 10) {
                this.textElementLine1.setPosition(this.getTextXOffset(this.textLineCoordinates[0], this.textElementLine1), this.textLineCoordinates[1]);
                n = this.width / 2 - bitmap.getWidth() / 2;
            } else {
                this.textElementLine1.setString(this.currentDistanceValue);
                this.textElementLine1.setPosition(this.getTextXOffset(this.textLineCoordinates[0], this.textElementLine1), this.textLineCoordinates[1]);
                if (this.textElementLine2 == null) {
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    this.textElementLine2 = hWGManager.getTextElement(redrawContext.getCurrentFont(), this.currentDistanceUnit, n2);
                } else {
                    this.textElementLine2.setString(this.currentDistanceUnit);
                    this.textElementLine2.setColor(n2);
                }
                int n4 = this.textElementLine2.getWidth();
                int n5 = this.width / 2 - (n4 + bitmap.getWidth()) / 2;
                this.textElementLine2.setPosition(n5, this.textLineCoordinates[3]);
                this.composites[0].addDrawable(this.textElementLine2, 0);
                n = n5 + n4;
            }
            if (this.composites[1] == null) {
                this.composites[1] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else {
                this.composites[1].clearDrawables();
            }
            this.composites[1].addDrawable(bitmap, 0);
            this.composites[1].setPosition(n, this.textLineCoordinates[3] - bitmap.getHeight());
            this.composites[0].addDrawable(this.composites[1], 0);
        }
    }

    private void renderHeightTopBar(RedrawContext redrawContext) {
        if (this.textLineCoordinates != null && this.textLineCoordinates.length > 1) {
            Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
            int n = redrawContext.getColor(this.getCurrentVisState());
            if (this.textElementLine1 == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                Font font = redrawContext.getCurrentFont();
                this.textElementLine1 = hWGManager.getTextElement(font, this.currentDistance, n);
            } else {
                this.textElementLine1.setString(this.currentDistance);
                this.textElementLine1.setColor(n);
            }
            int n2 = this.textElementLine1.getWidth();
            this.composites[0].addDrawable(this.textElementLine1, 0);
            if (n2 < this.width - 10) {
                this.textElementLine1.setPosition(this.textLineCoordinates[0], this.textLineCoordinates[1]);
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarDistanceWidget#renderHeightTopBar width too short - configuration error - should not happen");
            }
            if (this.composites[1] == null) {
                this.composites[1] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
            } else {
                this.composites[1].clearDrawables();
            }
            this.composites[1].addDrawable(bitmap, 0);
            this.composites[1].setPosition(this.bitmapCoordinates[0], this.bitmapCoordinates[1]);
            this.composites[0].addDrawable(this.composites[1], 0);
        }
    }

    public boolean isFocusable() {
        return true;
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl) {
            this.setCompositeDirty(0);
        }
        super.setEnabled(bl);
    }

    public void setHighlighted(boolean bl) {
        if (this.isHighlighted() != bl) {
            this.setCompositeDirty(0);
        }
        super.setHighlighted(bl);
    }

    private int getTextXOffset(int n, TextElement textElement) {
        int n2 = 0;
        switch (this.textAlignment) {
            case 1: {
                return n;
            }
            case 2: {
                n2 = textElement.getWidth();
                return this.width / 2 - n2 / 2;
            }
            case 3: {
                n2 = textElement.getWidth();
                return this.width - n2;
            }
        }
        AbstractWidget.logChannel.log(10000, "SideBarDistanceWidget#getTextXOffset unknown or unsupported alignment set: %1 - just horizontal alignments supported", (long)this.textAlignment);
        return 0;
    }

    private void splitText() {
        if (this.currentDistance == null) {
            return;
        }
        int n = 0;
        if (this.currentDistance.length() > 0) {
            n = this.currentDistance.indexOf(32);
            if (n == -1) {
                AbstractWidget.logChannel.log(10000, "SideBarDistanceWidget#splitText currentDistance doesn't contain any spaces - no line breaking possible - rendering errors can occur. currentDistance: %1", (Object)this.currentDistance);
                this.currentDistanceValue = this.currentDistance;
                this.currentDistanceUnit = NOT_AVAILABLE;
            } else {
                this.currentDistanceValue = this.currentDistance.substring(0, n);
                this.currentDistanceUnit = this.currentDistance.substring(n + 1);
            }
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 2: {
                this.updateValue();
                if (!(this.parent == null || this.parent.role != 4096)) {
                    ((ISideBarMenuManager)((Object)this.parent)).itemChanged(this);
                }
                break;
            }
            default:
        }
    }

    protected void updateValue() {
        if (this.model != null && this.model.getModelType() == 9) {
            Distance distance = (Distance)((MetricsModelGUI)((Object)this.model)).getMetric();
            switch (this.renderStyle) {
                case 0: {
                    this.currentDistance = distance.format(Distance.getSystemUnit(), 1);
                    break;
                }
                case 3: {
                    this.currentDistance = distance.format(Distance.getSystemUnit(), 1);
                    break;
                }
                case 1: 
                case 2: {
                    this.currentDistance = distance.format(Distance.getSystemUnit(), 2);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "SideBarDistanceWidget#render unknown item type configured: %1", (long)this.renderStyle);
                    this.currentDistance = distance.format();
                }
            }
            this.splitText();
            if (this.model.getStatus() == 3) {
                this.currentDistanceValue = "---";
                this.currentDistanceUnit = NOT_AVAILABLE;
                if (this.renderStyle == 1) {
                    this.currentDistance = this.currentDistanceValue + " " + this.currentDistanceUnit;
                }
            }
            this.setCompositeDirty(0);
        } else if (this.currentDistance == null) {
            AbstractWidget.logChannel.log(10000, "SideBarDistanceWidget#updateValue no model connected or unknown model type. Connected model is: %1", (Object)this.model);
        }
    }

    protected void setDistance(Distance distance) {
        if (distance != null) {
            switch (this.renderStyle) {
                case 0: {
                    this.currentDistance = distance.format(Distance.getSystemUnit(), 1);
                    break;
                }
                case 3: {
                    this.currentDistance = distance.format(Distance.getSystemUnit(), 1);
                    break;
                }
                case 1: 
                case 2: {
                    this.currentDistance = distance.format(Distance.getSystemUnit(), 2);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "SideBarDistanceWidgetEvolution#render unknown item type configured: %1", (long)this.renderStyle);
                    this.currentDistance = distance.format();
                    break;
                }
            }
        } else {
            this.currentDistance = "---";
        }
        this.splitText();
        this.setCompositeDirty(0);
    }

    protected void setTime(DateMetric dateMetric) {
        if (this.clockCell != null) {
            this.clockCell.setTime(dateMetric);
        }
    }

    public void setOnScreen(boolean bl) {
        super.setOnScreen(bl);
        this.processVisibility();
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        this.processVisibility();
    }

    private void processVisibility() {
        if (this.composites[0] != null) {
            if (this.hasState(3)) {
                this.terminal.getHWGManager().addDrawable(this.composites[0], 30, this.compositeID);
                this.setCompositeDirty(0);
            } else {
                this.terminal.getHWGManager().releaseDrawable(this.composites[0], this.compositeID);
            }
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (this.clockCell != null) {
            this.clockCell.setInvalid(bl);
        }
    }

    public void cellChanged(AbstractCellWidget abstractCellWidget) {
        this.setCompositeDirty(0);
    }

    public void setClosedConsumerActive(boolean bl) {
    }

    public void setClosedConsumer(boolean bl) {
    }

    public boolean isClosedConsumer() {
        return false;
    }

    public void setVisibility(int n) {
        this.visibilityType = n;
    }

    public int getVisibility() {
        return this.visibilityType;
    }

    public boolean isSelected() {
        return false;
    }

    public void setItemID(int n) {
        this.itemID = n;
    }

    public int getItemID() {
        return this.itemID;
    }

    public void itemFocused(int n) {
    }
}

