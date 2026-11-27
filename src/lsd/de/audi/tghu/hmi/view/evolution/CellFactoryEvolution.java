/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractComboBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractRangeCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.evolution.CheckBoxCellWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.ComboBoxCellWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryCellWidgetEvolution;

public class CellFactoryEvolution
extends AbstractCellFactory {
    protected CellFactoryEvolution(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
        this.initializeFactory();
    }

    public AbstractCheckBoxCellWidget getCheckBoxCell() {
        AbstractCheckBoxCellWidget abstractCheckBoxCellWidget = null;
        int n = this.checkBoxCellPool.size();
        if (n > 0) {
            abstractCheckBoxCellWidget = (AbstractCheckBoxCellWidget)this.checkBoxCellPool.get(n - 1);
            this.checkBoxCellPool.remove(n - 1);
        } else {
            abstractCheckBoxCellWidget = new CheckBoxCellWidgetEvolution();
            abstractCheckBoxCellWidget.setPooled(true);
        }
        return abstractCheckBoxCellWidget;
    }

    public AbstractComboBoxCellWidget getComboBoxCell() {
        AbstractComboBoxCellWidget abstractComboBoxCellWidget = null;
        int n = this.comboBoxCellPool.size();
        if (n > 0) {
            abstractComboBoxCellWidget = (AbstractComboBoxCellWidget)this.comboBoxCellPool.get(n - 1);
            this.comboBoxCellPool.remove(n - 1);
        } else {
            abstractComboBoxCellWidget = new ComboBoxCellWidgetEvolution();
            abstractComboBoxCellWidget.setPooled(true);
        }
        return abstractComboBoxCellWidget;
    }

    public AbstractRangeCellWidget getRangeCell() {
        AbstractRangeCellWidget abstractRangeCellWidget = null;
        int n = this.rangeCellPool.size();
        if (n > 0) {
            abstractRangeCellWidget = (AbstractRangeCellWidget)this.rangeCellPool.get(n - 1);
            this.rangeCellPool.remove(n - 1);
        } else {
            abstractRangeCellWidget = new RotaryCellWidgetEvolution();
            abstractRangeCellWidget.setPooled(true);
        }
        return abstractRangeCellWidget;
    }
}

