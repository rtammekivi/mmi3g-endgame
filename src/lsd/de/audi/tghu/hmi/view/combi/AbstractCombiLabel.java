/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.modelaccess.MetricsModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.metrics.Metrics;
import de.audi.tghu.hmi.view.AbstractLabelWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import java.util.ArrayList;

public abstract class AbstractCombiLabel
extends AbstractLabelWidget {
    public static final String EMPTY_STRING = "";

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 4: 
            case 13: 
            case 14: {
                this.updateText();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                this.updateText();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractCombiLabel#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    protected void updateText() {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 3: {
                    this.text = ((LabelModelGUI)((Object)this.model)).getText();
                    break;
                }
                case 9: {
                    Metrics metrics = ((MetricsModelGUI)((Object)this.model)).getMetric();
                    this.text = this.getMetricsText(metrics);
                    break;
                }
                case 5: {
                    this.text = Integer.toString(((RangeModelGUI)this.model).getValue());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractCombiLabel#updateText unknown model type: %1", (long)this.model.getModelType());
                    break;
                }
            }
        } else if (this.textId >= 0) {
            this.text = this.screenFactory.getText(this.textId);
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractCombiLabel#updateText no model or textId configured.");
        }
        if (this.replacementIDs != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs);
        }
        this.numberOfRows = this.splitText();
    }

    private String getMetricsText(Metrics metrics) {
        StringBuffer stringBuffer = new StringBuffer();
        int n = this.model.getStatus();
        if (metrics instanceof Distance) {
            Distance distance = (Distance)metrics;
            if (n == 3) {
                stringBuffer.append(EMPTY_STRING);
            } else if (this.metricsFormat != -1) {
                stringBuffer.append(distance.format(Distance.getSystemUnit(), this.metricsFormat));
            } else {
                stringBuffer.append(distance.format());
            }
        } else if (metrics instanceof DateMetric) {
            DateMetric dateMetric = (DateMetric)metrics;
            if (n == 3) {
                stringBuffer.append(EMPTY_STRING);
            } else {
                stringBuffer.append(dateMetric.format(1));
                int n2 = dateMetric.getDecoration();
                switch (n2) {
                    case 1: {
                        stringBuffer.append(' ').append(CombiSignConverter.convertSign(14));
                        break;
                    }
                    case 2: {
                        stringBuffer.append(' ').append(CombiSignConverter.convertSign(15));
                        break;
                    }
                    default:
                }
            }
        } else if (metrics == null) {
            CombiUtil.getLogChannel().log(10000000, "AbstractCombiLabel#getMetricsText() - metrics is null! formatting empty string!");
            stringBuffer.append(EMPTY_STRING);
        } else if (this.metricsFormat != -1) {
            stringBuffer.append(metrics.format(this.metricsFormat));
        } else {
            stringBuffer.append(metrics.format());
        }
        return stringBuffer.toString();
    }

    protected int splitText() {
        if (this.text == null) {
            return 0;
        }
        if (!this.multiLine) {
            return 1;
        }
        this.multiLineParts = null;
        ArrayList arrayList = this.terminal.getStringUtility().wrapOnLineBreak(this.text, this.lineBreakSign);
        int n = arrayList.size();
        if (this.fixedNumberOfRows < 0) {
            this.numberOfRows = n;
        } else {
            this.numberOfRows = this.fixedNumberOfRows;
        }
        this.multiLineParts = new String[this.numberOfRows];
        if (n <= this.numberOfRows) {
            int n2;
            for (n2 = 0; n2 < n; ++n2) {
                this.multiLineParts[n2] = (String)arrayList.get(n2);
            }
            for (n2 = n; n2 < this.numberOfRows; ++n2) {
                this.multiLineParts[n2] = EMPTY_STRING;
            }
        } else {
            for (int i = 0; i < this.numberOfRows; ++i) {
                this.multiLineParts[i] = (String)arrayList.get(i);
            }
        }
        if (this.multiLineParts != null) {
            return this.multiLineParts.length;
        }
        CombiUtil.getLogChannel().log(10000, "AbstractCombiLabel#splitText text is null");
        return 0;
    }
}

