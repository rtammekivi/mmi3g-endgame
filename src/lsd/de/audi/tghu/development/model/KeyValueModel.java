/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.model;

import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.eis.EngineeringInfoService;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.renderer.ScreenRenderer;
import java.text.DecimalFormat;

public class KeyValueModel
extends ScreenElementModel {
    private static final int KEYINDEX_VALUE = 0;
    private String sValue;
    private int iValue;
    private double factor = 0.0;
    private String sFormat = null;
    DecimalFormat df = null;

    public KeyValueModel() {
        super((int)3, (int)1);
    }

    public void setValueInt(int n, int n2, long l) {
        this.dataSource = n;
        this.namespace = n2;
        this.keys[0] = l;
        this.isValueKeySet = true;
        this.dataType = 0;
    }

    public void setValueString(int n, int n2, long l) {
        this.dataSource = n;
        this.namespace = n2;
        this.keys[0] = l;
        this.isValueKeySet = true;
        this.dataType = 3;
    }

    public String getValue() {
        switch (this.dataType) {
            case 3: {
                if (this.sValue == null) {
                    return "";
                }
                return this.sValue;
            }
            case 0: {
                if (this.sFormat == null) {
                    return Integer.toString((int)this.iValue);
                }
                String string = null;
                if (this.sFormat.equals((Object)"hex")) {
                    int n;
                    int n2;
                    this.factor = Math.abs((double)this.factor);
                    if (this.factor > 7.0) {
                        this.factor = 7.0;
                    }
                    n = (int)Math.round(this.factor);
                    n2 = 1 << 4 * n;
                    if (n2 > this.iValue) {
                        string = Integer.toHexString(n2 | this.iValue).substring(1);
                    } else {
                        string = Integer.toHexString(this.iValue);
                    }
                    string = string.toUpperCase();
                } else {
                    if (this.df == null) {
                        this.df = new DecimalFormat((String)this.sFormat);
                    }
                    string = this.df.format((double)((double)this.iValue * this.factor));
                }
                return string;
            }
        }
        return "Error: unknown TYPE";
    }

    public void setValue(String string) {
        this.sValue = string;
    }

    public void setValue(int n) {
        this.iValue = n;
    }

    public void setFormat(double d, String string) {
        this.factor = d;
        this.sFormat = string;
    }

    public void performAction() throws EngineeringException {
        if (!this.isEditable()) {
            return;
        }
        switch (this.dataType) {
            case 0: {
                EngineeringInfoService.getInstance().storeInt((int)this.dataSource, (int)this.namespace, (long)this.keys[0], (int)this.iValue);
                break;
            }
            case 3: {
                EngineeringInfoService.getInstance().storeString((int)this.dataSource, (int)this.namespace, (long)this.keys[0], (String)this.sValue);
                break;
            }
            default: {
                LogMan.log((String)("KeyValueModel.storeValue(): unknown data type " + this.dataType));
                throw new EngineeringException((String)("KeyValueModel.storeValue(): unknown data type " + this.dataType));
            }
        }
    }

    public void updateData(int n, long l, Object object) {
        if (n != this.namespace) {
            return;
        }
        if (l != this.keys[0]) {
            return;
        }
        switch (this.dataType) {
            case 0:
                this.iValue = ((Integer)object).intValue();
                this.isValueValid = true;
                if (this.widget != null) {
                    this.widget.dataChanged();
                }
                break;
            case 3:
                this.sValue = (String)object;
                this.isValueValid = true;
                if (this.widget != null) {
                    this.widget.dataChanged();
                }
                break;
            default: {
                LogMan.log((String)("KeyValueModel.updateData(): invalid data type " + this.dataType));
                ScreenRenderer.getInstance().createErrorScreen((String)("KeyValueModel.updateData(): invalid data type " + this.dataType), null);
            }
        }
    }
}

