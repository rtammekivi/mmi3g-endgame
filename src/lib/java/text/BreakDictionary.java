/*
 * Decompiled with CFR 0.152.
 */
package java.text;

import java.io.IOException;
import java.io.InputStream;
import java.io.ObjectInputStream;
import java.text.CompactByteArray;

class BreakDictionary {
    private CompactByteArray columnMap = null;
    private int numCols;
    private int numColGroups;
    private short[] table = null;
    private short[] rowIndex = null;
    private int[] rowIndexFlags = null;
    private short[] rowIndexFlagsIndex = null;
    private byte[] rowIndexShifts = null;

    public BreakDictionary(InputStream inputStream) throws IOException {
        this.readDictionaryFile(new ObjectInputStream(inputStream));
    }

    public void readDictionaryFile(ObjectInputStream objectInputStream) throws IOException {
        int n = objectInputStream.readInt();
        short[] sArray = new short[n];
        int n2 = 0;
        while (n2 < sArray.length) {
            sArray[n2] = objectInputStream.readShort();
            ++n2;
        }
        n = objectInputStream.readInt();
        byte[] byArray = new byte[n];
        int n3 = 0;
        while (n3 < byArray.length) {
            byArray[n3] = objectInputStream.readByte();
            ++n3;
        }
        this.columnMap = new CompactByteArray(sArray, byArray);
        this.numCols = objectInputStream.readInt();
        this.numColGroups = objectInputStream.readInt();
        n = objectInputStream.readInt();
        this.rowIndex = new short[n];
        n3 = 0;
        while (n3 < this.rowIndex.length) {
            this.rowIndex[n3] = objectInputStream.readShort();
            ++n3;
        }
        n = objectInputStream.readInt();
        this.rowIndexFlagsIndex = new short[n];
        n3 = 0;
        while (n3 < this.rowIndexFlagsIndex.length) {
            this.rowIndexFlagsIndex[n3] = objectInputStream.readShort();
            ++n3;
        }
        n = objectInputStream.readInt();
        this.rowIndexFlags = new int[n];
        n3 = 0;
        while (n3 < this.rowIndexFlags.length) {
            this.rowIndexFlags[n3] = objectInputStream.readInt();
            ++n3;
        }
        n = objectInputStream.readInt();
        this.rowIndexShifts = new byte[n];
        n3 = 0;
        while (n3 < this.rowIndexShifts.length) {
            this.rowIndexShifts[n3] = objectInputStream.readByte();
            ++n3;
        }
        n = objectInputStream.readInt();
        this.table = new short[n];
        n3 = 0;
        while (n3 < this.table.length) {
            this.table[n3] = objectInputStream.readShort();
            ++n3;
        }
        objectInputStream.close();
    }

    public final short at(int n, char c) {
        byte by = this.columnMap.elementAt(c);
        return this.at(n, by);
    }

    public final short at(int n, int n2) {
        if (this.cellIsPopulated(n, n2)) {
            return this.internalAt(this.rowIndex[n], n2 + this.rowIndexShifts[n]);
        }
        return 0;
    }

    private final boolean cellIsPopulated(int n, int n2) {
        if (this.rowIndexFlagsIndex[n] < 0) {
            return n2 == -this.rowIndexFlagsIndex[n];
        }
        int n3 = this.rowIndexFlags[this.rowIndexFlagsIndex[n] + (n2 >> 5)];
        return (n3 & 1 << (n2 & 0x1F)) != 0;
    }

    private final short internalAt(int n, int n2) {
        return this.table[n * this.numCols + n2];
    }
}

