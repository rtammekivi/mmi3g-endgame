/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractComboBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractRangeCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public class CellFactoryCombi
extends AbstractCellFactory {
    public CellFactoryCombi(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
        this.initializeFactory();
    }

    public AbstractCheckBoxCellWidget getCheckBoxCell() {
        return null;
    }

    public AbstractComboBoxCellWidget getComboBoxCell() {
        return null;
    }

    public AbstractRangeCellWidget getRangeCell() {
        return null;
    }
}

