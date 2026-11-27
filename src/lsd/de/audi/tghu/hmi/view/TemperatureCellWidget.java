/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.MetricsModelGUI;
import de.audi.atip.metrics.Metrics;
import de.audi.atip.metrics.Temperature;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.StringUtility;
import fi.hybrid.hwg.Font;

public class TemperatureCellWidget
extends LabelCellWidget {
    public static final int FORMAT_TEMP = 0;
    public static final int FORMAT_LO = 1;
    public static final int FORMAT_HI = 2;
    private static final String HI = "\ue03e";
    private static final String LO = "\ue03f";
    private static final String DEG_CELIUS = "\ue03b";
    private static final String DEG_FAHRENHEIT = "\ue03c";
    private static final String REFERENCE_STRING_CELSIUS = "\ue032\ue032\ue02c\ue035\ue03b";
    private static final String REFERENCE_STRING_CELSIUS_NOT_CONDENSED = "20,0\u00b0C";
    private static final String REFERENCE_STRING_FAHRENHEIT = "\ue03f\ue03c";
    private static final String REFERENCE_STRING_FAHRENHEIT_NOT_CONDENSED = "LO\u00b0F";
    protected static int celsiusCellWidth = 0;
    protected static int fahrenheitCellWidth = 0;
    private static int fontSizeCelsius = 0;
    private static int fontSizeFahrenheit = 0;
    private int formatMode = 0;

    public int getContentWidth() {
        int n = 0;
        Font font = this.getFont(this.fontIndex);
        switch (this.getUnit()) {
            default: {
                AbstractWidget.logChannel.log(10000, "TemperatureCellWidget#getContentWidth() unknown temperature system format: %1 - taking celsius unit", 1L);
            }
            case 1: {
                if (font != null && (celsiusCellWidth == 0 || font.getSize() != fontSizeCelsius)) {
                    this.elementReady = false;
                    fontSizeCelsius = font.getSize();
                    int n2 = SysConst.getSysConst(52);
                    if (n2 != 8 && n2 != 7 && n2 != 9) {
                        this.initializeTextElement(font, REFERENCE_STRING_CELSIUS);
                    } else {
                        this.initializeTextElement(font, REFERENCE_STRING_CELSIUS_NOT_CONDENSED);
                    }
                    celsiusCellWidth = this.textElement.getWidth();
                }
                n = celsiusCellWidth;
                break;
            }
            case 2: {
                if (font != null && (fahrenheitCellWidth == 0 || font.getSize() != fontSizeFahrenheit)) {
                    this.elementReady = false;
                    fontSizeFahrenheit = font.getSize();
                    int n3 = SysConst.getSysConst(52);
                    if (n3 != 8 && n3 != 7 && n3 != 9) {
                        this.initializeTextElement(font, REFERENCE_STRING_FAHRENHEIT);
                    } else {
                        this.initializeTextElement(font, REFERENCE_STRING_FAHRENHEIT_NOT_CONDENSED);
                    }
                    fahrenheitCellWidth = this.textElement.getWidth();
                }
                n = fahrenheitCellWidth;
            }
        }
        this.elementReady = false;
        super.getContentWidth();
        return n;
    }

    protected void updateValue() {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 9: {
                    Metrics metrics = ((MetricsModelGUI)((Object)this.model)).getMetric();
                    if (metrics instanceof Temperature) {
                        this.text = this.formatTemperature((Temperature)metrics);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "TemperatureCellWidget#updateValue() metrics model detected, contains unsupported metric: %1", (Object)metrics);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "TemperatureCellWidget#updateValue() unknown model type: %1", (long)this.model.getModelType());
                }
            }
        }
        if (this.replacementIDs != null && this.terminal != null) {
            this.text = this.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs, this.replacementTextIDs, 0);
        }
        this.textAbbreviated = false;
        this.elementReady = false;
    }

    private String formatTemperature(Temperature temperature) {
        StringBuffer stringBuffer = new StringBuffer(16);
        int n = this.getUnit();
        int n2 = SysConst.getSysConst(52);
        if (n2 != 8 && n2 != 7 && n2 != 9) {
            if (this.formatMode == 1) {
                stringBuffer.append(LO);
            } else if (this.formatMode == 2) {
                stringBuffer.append(HI);
            } else {
                stringBuffer.append(temperature.format(n, 3));
                StringUtility.replaceByCondensed(stringBuffer);
            }
        } else if (this.formatMode == 1) {
            stringBuffer.append("LO");
        } else if (this.formatMode == 2) {
            stringBuffer.append("HI");
        } else {
            stringBuffer.append(temperature.format(n, 3));
        }
        stringBuffer.append(this.getUnitString(n));
        return stringBuffer.toString();
    }

    private String getUnitString(int n) {
        switch (n) {
            default: {
                AbstractWidget.logChannel.log(10000, "TemperatureCellWidget#getUnitString() unknown temperature system format: %1 - taking celsius unit", (long)Temperature.getSystemUnit());
            }
            case 1: {
                return DEG_CELIUS;
            }
            case 2: {
                return DEG_FAHRENHEIT;
            }
            case 3: 
        }
        return " K";
    }

    private int getUnit() {
        int n = 1;
        if (this.model != null) {
            Temperature temperature = (Temperature)((MetricsModelGUI)((Object)this.model)).getMetric();
            n = temperature.getUnit();
        }
        return n;
    }

    public void setFormat(int n) {
        this.formatMode = n;
        this.updateValue();
        this.updateCellManager();
    }
}

