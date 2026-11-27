/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.Utilities;

public class SwdlMedium
extends SwdlItem {
    private SelectionManager selectionManager;
    private boolean isSourceMedium = true;

    public SwdlMedium(SelectionManager selectionManager, SwdlItem swdlItem, int n, boolean bl) {
        super(swdlItem, n, Utilities.getMediumNameById(n));
        this.selectionManager = selectionManager;
        this.isSourceMedium = bl;
    }

    SelectionManager getSelectionManager() {
        return this.selectionManager;
    }

    public void select(int n) {
        if (this.isSourceMedium) {
            this.getSelectionManager().doSelectSourceMediumIndex(n);
        } else {
            this.getSelectionManager().doSelectDestinationMediumIndex(n);
        }
    }

    public String toString() {
        return "SwdlMedium( " + this.getId() + ", " + this.getName() + " )";
    }
}

