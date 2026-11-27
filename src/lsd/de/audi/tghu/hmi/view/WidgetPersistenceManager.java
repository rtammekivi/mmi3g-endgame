/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.WidgetPersistenceComparator;
import de.audi.tghu.hmi.view.WidgetStorageObject;
import java.util.TreeMap;

public class WidgetPersistenceManager {
    private TreeMap persistenceMap = null;

    public WidgetPersistenceManager() {
        this.persistenceMap = new TreeMap(new WidgetPersistenceComparator());
    }
    private int[] states;
    private WidgetStorageObject lastEntryPointer;

    public void setScreenState(int[] nArray) {
        this.states = nArray;
        this.lastEntryPointer = null;
        if (nArray == null) {
            AbstractWidget.logChannel.log(100000, "WidgetPersistence#setScreenState screen state null is set - nothing can be stored or read for this screen");
        }
    }

    public WidgetStorageObject read() {
        WidgetStorageObject widgetStorageObject = null;
        if (this.lastEntryPointer == null) {
            widgetStorageObject = (WidgetStorageObject)this.persistenceMap.get(this.states);
        } else {
            widgetStorageObject = this.lastEntryPointer.getNext();
        }
        if (widgetStorageObject != null) {
            this.lastEntryPointer = widgetStorageObject;
            return widgetStorageObject;
        }
        return null;
    }

    public WidgetStorageObject getStorageObject() {
        if (this.lastEntryPointer == null) {
            return (WidgetStorageObject)this.persistenceMap.get(this.states);
        }
        return this.lastEntryPointer.getNext();
    }

    public void storeBegin() {
        this.lastEntryPointer = null;
    }

    public void store(WidgetStorageObject widgetStorageObject) {
        if (this.states != null) {
            if (this.lastEntryPointer == null) {
                this.persistenceMap.put(this.states, widgetStorageObject);
            } else {
                this.lastEntryPointer.setNext(widgetStorageObject);
            }
            this.lastEntryPointer = widgetStorageObject;
        } else {
            AbstractWidget.logChannel.log(100000, "WidgetPersistence#store cannot store data because states are null");
        }
    }
}

