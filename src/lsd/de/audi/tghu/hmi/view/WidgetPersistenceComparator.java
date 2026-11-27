/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import java.util.Comparator;

public class WidgetPersistenceComparator
implements Comparator {
    public int compare(Object object, Object object2) {
        if (object == null) {
            return -1;
        }
        if (object2 == null) {
            return 1;
        }
        int[] nArray = (int[])(Object)object;
        int[] nArray2 = (int[])(Object)object2;
        int n = nArray.length < nArray2.length ? nArray.length : nArray2.length;
        for (int i = 0; i < n; ++i) {
            if (nArray[i] < nArray2[i]) {
                return -1;
            }
            if (!(nArray[i] <= nArray2[i])) {
                return 1;
            }
        }
        if (nArray.length < nArray2.length) {
            return -1;
        }
        if (nArray.length > nArray2.length) {
            return 1;
        }
        return 0;
    }
}

