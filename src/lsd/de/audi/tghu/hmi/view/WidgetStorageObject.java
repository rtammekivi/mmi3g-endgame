/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

public class WidgetStorageObject {
    protected int value;
    protected String string;
    private WidgetStorageObject next = null;

    public WidgetStorageObject(int n) {
        this.value = n;
    }

    public WidgetStorageObject(String string) {
        this.string = string;
    }

    public WidgetStorageObject(String string, int n) {
        this.value = n;
        this.string = string;
    }

    public void setValue(int n) {
        this.value = n;
    }

    public int getValue() {
        return this.value;
    }

    public void setString(String string) {
        this.string = string;
    }

    public String getString() {
        return this.string;
    }

    public void setNext(WidgetStorageObject widgetStorageObject) {
        this.next = widgetStorageObject;
    }

    public WidgetStorageObject getNext() {
        return this.next;
    }

    public boolean hasNext() {
        return this.next != null;
    }
}

