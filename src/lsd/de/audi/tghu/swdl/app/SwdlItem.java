/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;

public class SwdlItem {
    private int id;
    private String name;
    private SwdlItem parent;
    private SwdlItem[] children;

    public SwdlItem(SwdlItem swdlItem, int n, String string) {
        this.parent = swdlItem;
        this.setId(n);
        this.setName(string);
        this.children = null;
    }

    int getId() {
        return this.id;
    }

    private void setId(int n) {
        this.id = n;
    }

    public SwdlItem getParent() {
        return this.parent;
    }

    public SwdlItem[] getChildren() {
        return this.children;
    }

    public void setChildren(SwdlItem[] swdlItemArray) {
        this.children = swdlItemArray;
    }

    public SwdlItem getChild(int n) {
        try {
            return this.getChildren()[n];
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            return null;
        }
        catch (NullPointerException nullPointerException) {
            return null;
        }
    }

    String getName() {
        return this.name;
    }

    public String getExpandedName() {
        if (this.parent == null) {
            return "";
        }
        if (this.parent.getExpandedName().length() == 0) {
            return this.getName();
        }
        return this.parent.getExpandedName() + " - " + this.getName();
    }

    private void setName(String string) {
        this.name = string;
    }

    public ListCell[] toListRow(ListCell[] listCellArray) {
        return this.toListRow(listCellArray, 0);
    }

    public ListCell[] toListRow(ListCell[] listCellArray, int n) {
        ((TextListCell)listCellArray[0]).setText(this.getName());
        ((IntegerListCell)listCellArray[listCellArray.length - 1]).setValue(this.getId());
        return listCellArray;
    }

    public String toString() {
        return "SwdlItem( " + this.getId() + ", " + this.getName() + " )";
    }

    public void select(int n) {
    }
}

