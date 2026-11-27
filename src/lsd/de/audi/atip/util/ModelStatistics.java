/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.util;

import java.io.PrintStream;
import java.util.Iterator;
import java.util.SortedMap;
import java.util.TreeMap;

public class ModelStatistics {
    SortedMap data = new TreeMap();
    long started = System.currentTimeMillis();

    private ModelData getModelData(int n) {
        Integer n2 = new Integer(n);
        ModelData modelData = (ModelData)this.data.get(n2);
        if (modelData == null) {
            modelData = new ModelData(n);
            this.data.put(n2, modelData);
        }
        return modelData;
    }

    public synchronized void countValueChanged(int n) {
        ++this.getModelData((int)n).valueChanges;
    }

    public synchronized void countStateChanged(int n) {
        ++this.getModelData((int)n).stateChanges;
    }

    public synchronized void countUpdateEvent(int n, long l) {
        ++this.getModelData((int)n).events;
        this.getModelData((int)n).eventDispatchTime += l;
    }

    public synchronized void countRedraw(int n) {
        ++this.getModelData((int)n).redraws;
    }

    public synchronized void reset() {
        this.data = new TreeMap();
        this.started = System.currentTimeMillis();
    }

    public synchronized void dump(PrintStream printStream) {
        printStream.print("Statistik measured for: ");
        printStream.println(System.currentTimeMillis() - this.started);
        printStream.println("ModelId, valueChanged, stateChanged, events, redraws, dispatch time");
        Iterator iterator = this.data.keySet().iterator();
        while (iterator.hasNext()) {
            ((ModelData)this.data.get(iterator.next())).dump(printStream);
        }
    }

    private class ModelData {
        int modelId;
        int valueChanges = 0;
        int stateChanges = 0;
        int events = 0;
        int redraws = 0;
        long eventDispatchTime = 0L;

        ModelData(int n) {
            this.modelId = n;
        }

        void dump(PrintStream printStream) {
            printStream.print("ModelId: ");
            printStream.print(this.modelId);
            printStream.print(", ");
            printStream.print(this.valueChanges);
            printStream.print(", ");
            printStream.print(this.stateChanges);
            printStream.print(", ");
            printStream.print(this.events);
            printStream.print(", ");
            printStream.print(this.redraws);
            printStream.print(", ");
            printStream.println(this.eventDispatchTime);
        }
    }
}

