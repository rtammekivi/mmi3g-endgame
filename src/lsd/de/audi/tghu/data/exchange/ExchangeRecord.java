/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.data.exchange;

import de.audi.tghu.data.exchange.ExchangeRecordComparable;
import de.audi.tghu.data.exchange.WrongDataTypeException;

public class ExchangeRecord
implements ExchangeRecordComparable {
    public static final int TYPE_UNDEF = -1;
    public static final int TYPE_BOOLEAN = 0;
    public static final int TYPE_BYTE = 1;
    public static final int TYPE_SHORT = 2;
    public static final int TYPE_INTEGER = 3;
    public static final int TYPE_LONG = 4;
    public static final int TYPE_FLOAT = 5;
    public static final int TYPE_DOUBLE = 6;
    public static final int TYPE_STRING = 7;
    public static final int TYPE_STRING_NULL = 8;
    static final int COL_COUNT = 5;
    static final int COL_APP = 0;
    static final int COL_KEY = 1;
    static final int COL_VERSION = 2;
    static final int COL_TYPE = 3;
    static final int COL_VALUE = 4;
    final int app;
    final int key;
    final int version;
    final int datatype;
    final Object value;

    ExchangeRecord(String[] stringArray) throws IllegalArgumentException, WrongDataTypeException {
        if (stringArray.length != 5) {
            throw new IllegalArgumentException((String)("Expected 5 numer of values, but was " + stringArray.length));
        }
        this.app = Integer.valueOf((String)stringArray[0]).intValue();
        this.key = Integer.valueOf((String)stringArray[1]).intValue();
        this.version = Integer.valueOf((String)stringArray[2]).intValue();
        this.datatype = Integer.valueOf((String)stringArray[3]).intValue();
        String string = stringArray[4];
        try {
            switch (this.datatype) {
                case 0: {
                    this.value = Boolean.valueOf((String)string);
                    break;
                }
                case 1: {
                    this.value = Byte.valueOf((String)string);
                    break;
                }
                case 2: {
                    this.value = Short.valueOf((String)string);
                    break;
                }
                case 3: {
                    this.value = Integer.valueOf((String)string);
                    break;
                }
                case 4: {
                    this.value = Long.valueOf((String)string);
                    break;
                }
                case 5: {
                    this.value = Float.valueOf((String)string);
                    break;
                }
                case 6: {
                    this.value = Double.valueOf((String)string);
                    break;
                }
                case 7: {
                    this.value = string;
                    break;
                }
                case 8: {
                    this.value = null;
                    break;
                }
                default: {
                    throw new WrongDataTypeException((String)("Unknown data type " + this.datatype));
                }
            }
        }
        catch (NumberFormatException numberFormatException) {
            throw new WrongDataTypeException((int)this.datatype, (Object)string);
        }
    }

    private ExchangeRecord(int n, int n2, int n3, Object object, int n4) {
        this.app = n;
        this.key = n2;
        this.version = n3;
        this.value = object;
        this.datatype = n4;
    }

    ExchangeRecord(int n, int n2, int n3, boolean bl) {
        this((int)n, (int)n2, (int)n3, (Object)new Boolean((boolean)bl), (int)0);
    }

    ExchangeRecord(int n, int n2, int n3, byte by) {
        this((int)n, (int)n2, (int)n3, (Object)new Byte((byte)by), (int)1);
    }

    ExchangeRecord(int n, int n2, int n3, short s) {
        this((int)n, (int)n2, (int)n3, (Object)new Short((short)s), (int)2);
    }

    ExchangeRecord(int n, int n2, int n3, int n4) {
        this((int)n, (int)n2, (int)n3, (Object)new Integer((int)n4), (int)3);
    }

    ExchangeRecord(int n, int n2, int n3, long l) {
        this((int)n, (int)n2, (int)n3, (Object)new Long((long)l), (int)4);
    }

    ExchangeRecord(int n, int n2, int n3, float f) {
        this((int)n, (int)n2, (int)n3, (Object)new Float((float)f), (int)5);
    }

    ExchangeRecord(int n, int n2, int n3, double d) {
        this((int)n, (int)n2, (int)n3, (Object)new Double((double)d), (int)6);
    }

    ExchangeRecord(int n, int n2, int n3, String string) {
        this((int)n, (int)n2, (int)n3, (Object)string, (int)(string == null ? 8 : 7));
    }

    String[] toCSV() {
        String[] stringArray = new String[5];
        stringArray[0] = Integer.toString((int)this.app);
        stringArray[1] = Integer.toString((int)this.key);
        stringArray[2] = Integer.toString((int)this.version);
        stringArray[3] = Integer.toString((int)this.datatype);
        stringArray[4] = this.value == null ? "null" : this.value.toString();
        return stringArray;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)"app: ");
        stringBuffer.append((int)this.app);
        stringBuffer.append((String)" , key: ");
        stringBuffer.append((int)this.key);
        stringBuffer.append((String)" , value: ");
        stringBuffer.append((Object)this.value);
        stringBuffer.append((String)" , version: ");
        stringBuffer.append((int)this.version);
        stringBuffer.append((String)" , type: ");
        switch (this.datatype) {
            case 0: {
                stringBuffer.append((String)"Boolean");
                break;
            }
            case 1: {
                stringBuffer.append((String)"Byte");
                break;
            }
            case 2: {
                stringBuffer.append((String)"Short");
                break;
            }
            case 3: {
                stringBuffer.append((String)"Integer");
                break;
            }
            case 4: {
                stringBuffer.append((String)"Long");
                break;
            }
            case 5: {
                stringBuffer.append((String)"Float");
                break;
            }
            case 6: {
                stringBuffer.append((String)"Double");
                break;
            }
            case 7: {
                stringBuffer.append((String)"String");
                break;
            }
            case 8: {
                stringBuffer.append((String)"NULL-String");
                break;
            }
            default: {
                stringBuffer.append((String)"Unknown");
            }
        }
        stringBuffer.append((String)" (");
        stringBuffer.append((int)this.datatype);
        stringBuffer.append((String)")");
        return stringBuffer.toString();
    }

    public boolean equals(Object object) {
        try {
            return this.key == ((ExchangeRecord)object).key;
        }
        catch (Exception exception) {
            return false;
        }
    }

    public int hashCode() {
        return this.key;
    }

    public int compareTo(Object object) {
        int n = ((ExchangeRecordComparable)object).getKey();
        return this.key - n;
    }

    public int getKey() {
        return this.key;
    }
}

