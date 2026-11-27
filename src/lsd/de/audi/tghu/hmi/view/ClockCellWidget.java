/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.MetricsModel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.StringUtility;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import java.util.Calendar;
import fi.hybrid.hwg.Drawable;

public class ClockCellWidget
extends AbstractCellWidget {
    private static final int AM = 0;
    private static final int PM = 1;
    private static final String EMPTY_TIME = "--:--";
    private static final StringBuffer timeStringBuffer = new StringBuffer(5);
    private TextElement timeTextElement = null;
    private DateMetric metric;
    private int amPm = 0;
    private Composite amPmComposite = null;
    private boolean condensedMapping = true;

    public ClockCellWidget() {
        super(0);
    }

    public void disconnecting() {
        this.destroyHWGElements();
        super.disconnecting();
    }

    public void cleanUp(boolean bl) {
        if (bl) {
            this.destroyHWGElements();
        }
        this.metric = null;
        super.cleanUp(bl);
    }

    protected void destroyHWGElements() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.timeTextElement != null) {
            hWGManager.destroyDrawable(this.timeTextElement);
            this.timeTextElement = null;
        }
        if (this.amPmComposite != null) {
            this.amPmComposite.clearDrawables();
            hWGManager.destroyDrawable(this.amPmComposite);
            this.amPmComposite = null;
        }
    }

    public int getContentWidth() {
        int width = 0;
        DateMetric metric = this.metric;
        if (super.model != null) {
            metric = (DateMetric)((MetricsModel)super.model).getMetric();
        }
        if (metric != null && metric.getTimeFormat() == 11) {
            width = this.getBitmap(0).getWidth();
        }
        final int sysConst = SysConst.getSysConst(52);
        if (this.condensedMapping && sysConst != 8 && sysConst != 7 && sysConst != 9) {
            width = width + (super.terminal.getStringUtility().getStringWidth("\ue031\ue031\ue03a\ue031\ue031", this.getFont(0)) + 3);
        }
        else {
            width = width + (super.terminal.getStringUtility().getStringWidth("00:00", this.getFont(0)) + 7);
        }
        return width;
    }

    public void render(final RedrawContext redrawContext) {
        if (!this.checkComposites()) {
            return;
        }
        if (super.model == null && this.metric == null) {
            AbstractWidget.logChannel.log(10000, "ClockCellWidget#render no model and no externally metric set, showing %1 ", "--:--");
        }
        DateMetric metric = this.metric;
        if (super.model != null) {
            metric = (DateMetric)((MetricsModel)super.model).getMetric();
        }
        if (this.isCompositeDirty()) {
            if (super.compositeDirty[super.compositeIndex]) {
                final Font currentFont = redrawContext.getCurrentFont();
                if (this.timeTextElement == null) {
                    this.timeTextElement = super.terminal.getHWGManager().getTextElement(currentFont, "", redrawContext.getColor(this.getCurrentVisState()));
                }
                final int contentWidth = this.getContentWidth();
                String formattedTime;
                if (super.model != null && super.model.getStatus() == 3) {
                    formattedTime = "--:--";
                }
                else if (metric != null) {
                    formattedTime = this.getFormattedTime(metric);
                }
                else {
                    formattedTime = "--:--";
                }
                this.timeTextElement.setString(formattedTime);
                int width = this.timeTextElement.getWidth();
                super.composites[super.compositeIndex].addDrawable(this.timeTextElement, 0);
                if (metric != null && metric.getTimeFormat() == 11) {
                    Bitmap bitmap;
                    if (this.amPm == 0) {
                        bitmap = this.getBitmap(0);
                    }
                    else {
                        bitmap = this.getBitmap(1);
                    }
                    width += bitmap.getWidth();
                    if (this.amPmComposite == null) {
                        this.amPmComposite = super.terminal.getHWGManager().getComposite(50, 35);
                    }
                    this.amPmComposite.clearDrawables();
                    this.amPmComposite.setPosition(super.x + contentWidth - bitmap.getWidth(), super.y + (int)(super.height / 2.0f - bitmap.getHeight() / 2.0f));
                    this.amPmComposite.addDrawable(bitmap, 0);
                    super.composites[super.compositeIndex].addDrawable(this.amPmComposite, 0);
                }
                int n;
                switch (super.alignmentH) {
                    case 1: {
                        n = 0;
                        break;
                    }
                    case 2: {
                        n = super.x + super.width / 2 - width / 2;
                        break;
                    }
                    case 3:
                    default: {
                        n = super.x + contentWidth - width;
                        break;
                    }
                }
                this.timeTextElement.setPosition(n, super.y + super.terminal.getStringUtility().calculateBaselineY(super.height, currentFont, 5));
            }
        }
        else {
            AbstractWidget.logChannel.log(10000, "ClockCellWidget#render no compositeDirty array available composite: %1", super.composites);
        }
    }

    private String getFormattedTime(DateMetric dateMetric) {
        timeStringBuffer.delete(0, timeStringBuffer.length());
        Calendar calendar = Calendar.getInstance();
        calendar.setTime(dateMetric.getDate());
        int n = calendar.get(11);
        int n2 = calendar.get(12);
        if (dateMetric.getTimeFormat() == 11) {
            if (n == 0 || n == 12) {
                timeStringBuffer.append(12);
            } else {
                timeStringBuffer.append(n % 12);
            }
            this.amPm = n >= 12 ? 1 : 0;
        } else {
            timeStringBuffer.append(n);
        }
        timeStringBuffer.append(':');
        if (n2 < 10) {
            timeStringBuffer.append('0');
        }
        timeStringBuffer.append(n2);
        int n3 = SysConst.getSysConst(52);
        if (this.condensedMapping && n3 != 8 && n3 != 7 && n3 != 9) {
            StringUtility.replaceByCondensed(timeStringBuffer);
        }
        return timeStringBuffer.toString();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.model != null && modelUpdateEvent.getModelType() == 9) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: 
                case 13: {
                    if (this.parent != null && this.parent.isInstance(32)) {
                        ((ICellManager)((Object)this.parent)).cellChanged(this);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "ClockCellWidget#processModelUpdateEvent updateEvent received but parent is not a cell manager. this: %1 parent: %2", (Object)this, (Object)this.parent);
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "ClockCellWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    protected void setTime(DateMetric dateMetric) {
        this.metric = dateMetric;
    }

    public void setCondensedMappingActive(boolean bl) {
        this.condensedMapping = bl;
    }
}

