/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.model;

import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.eis.EngineeringInfoService;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.model.ScreenElementModel;

public class ChoiceModel
extends ScreenElementModel {
    private static final int KEYINDEX_VALUE = 0;
    private boolean checked;

    public ChoiceModel() {
        super((int)1, (int)1);
    }

    public void setKeyValue(int n, int n2, long l) {
        this.dataSource = n;
        this.namespace = n2;
        this.keys[0] = l;
        this.isValueKeySet = true;
    }

    public boolean isChecked() {
        return this.checked;
    }

    public void setChecked(boolean bl) {
        this.checked = bl;
    }

    public void performAction() throws EngineeringException {
        if (!this.isEditable()) {
            return;
        }
        int n = this.checked ? 1 : 0;
        switch (this.dataType) {
            case 0: {
                EngineeringInfoService.getInstance().storeInt((int)this.dataSource, (int)this.namespace, (long)this.keys[0], (int)n);
                break;
            }
            default: {
                LogMan.log((String)("ChoiceModel.storeValue(): invalid data type " + this.dataType));
                throw new EngineeringException((String)("ChoiceModel.storeValue(): unknown data type " + this.dataType));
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
            case 0: {
                this.checked = ((Integer)object).intValue() != 0;
                this.isValueValid = true;
                if (this.widget != null) {
                    this.widget.dataChanged();
                }
                break;
            }
            default: {
                LogMan.log((String)("ChoiceModel.updateData(): invalid data type " + this.dataType));
            }
        }
    }
}

