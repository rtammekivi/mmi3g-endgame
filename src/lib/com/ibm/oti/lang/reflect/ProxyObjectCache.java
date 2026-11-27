/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.lang.reflect;

class ProxyObjectCache {
    Object[] keyTable;
    int[] valueTable;
    int elementSize;
    int threshold;

    ProxyObjectCache(int n) {
        if (n < 13) {
            n = 13;
        }
        this.elementSize = 0;
        this.threshold = (int)((float)n * 0.66f);
        this.keyTable = new Object[n];
        this.valueTable = new int[n];
    }

    int get(Object object) {
        int n = this.hashCode(object);
        while (this.keyTable[n] != null) {
            if (this.keyTable[n].equals(object)) {
                return this.valueTable[n];
            }
            n = (n + 1) % this.keyTable.length;
        }
        return -1;
    }

    int hashCode(Object object) {
        return (object.hashCode() & Integer.MAX_VALUE) % this.keyTable.length;
    }

   	int put(Object key, int value) {
   		int index = hashCode(key);
   		while (keyTable[index] != null) {
   			if (keyTable[index].equals(key))
   				return valueTable[index] = value;
   			index = (index + 1) % keyTable.length;
   		}
   		keyTable[index] = key;
   		valueTable[index] = value;
   
   		// assumes the threshold is never equal to the size of the table
   		if (++elementSize > threshold)
   			rehash();
   		return value;
   	}

    private void rehash() {
        ProxyObjectCache proxyObjectCache = new ProxyObjectCache(this.keyTable.length << 1);
        int n = this.keyTable.length;
        while (--n >= 0) {
            if (this.keyTable[n] == null) continue;
            proxyObjectCache.put(this.keyTable[n], this.valueTable[n]);
        }
        this.keyTable = proxyObjectCache.keyTable;
        this.valueTable = proxyObjectCache.valueTable;
        this.threshold = proxyObjectCache.threshold;
    }

    int size() {
        return this.elementSize;
    }

    public String toString() {
        int n = this.size();
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("{");
        int n2 = 0;
        while (n2 < n) {
            if (this.keyTable[n2] != null) {
                stringBuffer.append(this.keyTable[n2]).append("->").append(this.valueTable[n2]);
            }
            if (n2 < n) {
                stringBuffer.append(", ");
            }
            ++n2;
        }
        stringBuffer.append("}");
        return stringBuffer.toString();
    }
}

