/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlItem;

public class SwdlRelease
extends SwdlItem {
    private SelectionManager selectionManager;

    public SwdlRelease(SelectionManager selectionManager, SwdlItem swdlItem, int n, String string) {
        super(swdlItem, n, string);
        this.selectionManager = selectionManager;
    }

    SelectionManager getSelectionManager() {
        return this.selectionManager;
    }

    public void select(int n) {
        this.getSelectionManager().doSelectRelease(n);
    }

    public String toString() {
        return "SwdlRelease( " + this.getId() + ", " + this.getName() + " )";
    }
}

