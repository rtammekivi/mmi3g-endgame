/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.data.exchange;

import de.audi.tghu.data.exchange.ExchangeRecord;
import de.audi.tghu.data.exchange.ExchangeRecordComparable;
import de.audi.tghu.data.exchange.ExportData;
import de.audi.tghu.data.exchange.ImportData;
import de.audi.tghu.data.exchange.KeyNotFoundException;
import de.audi.tghu.data.exchange.UnsupportedVersionException;
import de.audi.tghu.data.exchange.WrongDataTypeException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class ExchangeData
implements ImportData,
ExportData {
    final int app;
    private final ArrayList recordList = new ArrayList((int)200);
    private final RecordKey recordKey = new RecordKey();

    ExchangeData(int n) {
        this.app = n;
    }

    ExchangeRecord[] getSortedRecords() {
        ExchangeRecord[] objectArray = new ExchangeRecord[this.recordList.size()];
        this.recordList.toArray(objectArray);
        Arrays.sort(objectArray);
        return objectArray;
    }

    int size() {
        return this.recordList.size();
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        ExchangeRecord[] exchangeRecordArray = this.getSortedRecords();
        int n = 0;
        while (n < exchangeRecordArray.length) {
            stringBuffer.append((String)"\n");
            stringBuffer.append((Object)exchangeRecordArray[n]);
            ++n;
        }
        return stringBuffer.toString();
    }

    void add(ExchangeRecord exchangeRecord) {
        this.recordList.add((Object)exchangeRecord);
    }

    public void add(int n, int n2, boolean bl) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (boolean)bl));
    }

    public void add(int n, int n2, byte by) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (byte)by));
    }

    public void add(int n, int n2, short s) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (short)s));
    }

    public void add(int n, int n2, int n3) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (int)n3));
    }

    public void add(int n, int n2, long l) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (long)l));
    }

    public void add(int n, int n2, float f) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (float)f));
    }

    public void add(int n, int n2, double d) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (double)d));
    }

    public void add(int n, int n2, String string) {
        this.add((ExchangeRecord)new ExchangeRecord((int)this.app, (int)n, (int)n2, (String)string));
    }

    public boolean getBoolean(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)0);
        return ((Boolean)object).booleanValue();
    }

    public byte getByte(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)1);
        return ((Byte)object).byteValue();
    }

    public short getShort(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)2);
        return ((Short)object).shortValue();
    }

    public int getInteger(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)3);
        return ((Integer)object).intValue();
    }

    public long getLong(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)4);
        return ((Long)object).longValue();
    }

    public float getFloat(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)5);
        return ((Float)object).floatValue();
    }

    public double getDouble(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        Object object = this.get((int)n, (int)n2, (int)6);
        return ((Double)object).doubleValue();
    }

    public String getString(int n, int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        return (String)this.get((int)n, (int)n2, (int)7);
    }

    private Object get(final int key, final int n, final int n2) throws KeyNotFoundException, UnsupportedVersionException, WrongDataTypeException {
        this.recordKey.setKey(key);
        final int binarySearch = Collections.binarySearch(this.recordList, this.recordKey);
        if (binarySearch < 0) {
            throw new KeyNotFoundException(key);
        }
        final ExchangeRecord exchangeRecord = (ExchangeRecord)this.recordList.get(binarySearch);
        if (exchangeRecord.version != n) {
            throw new UnsupportedVersionException(exchangeRecord.version, n);
        }
        if (exchangeRecord.datatype != n2 && n2 != 7 && exchangeRecord.datatype != 8) {
            throw new WrongDataTypeException(exchangeRecord.datatype, n2);
        }
        return exchangeRecord.value;
    }

    private static class RecordKey
    implements ExchangeRecordComparable {
        private int key;

        private RecordKey() {
        }

        void setKey(int n) {
            this.key = n;
        }

        public int compareTo(Object object) {
            int n = ((ExchangeRecord)object).key;
            return this.key - n;
        }

        public int getKey() {
            return this.key;
        }
    }
}

