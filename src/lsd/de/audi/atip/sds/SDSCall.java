/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sds;

import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFList;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class SDSCall {
    public static final String PREFIX_ASIA = "Asia_";
    public static final String GCF_REG_START = "CTRL REGS SDSHMI GCF_VERSION='1.0' INFO='Speech Service of EBA' VERSION='1.0' CONFIG={}; ";
    public static final String GCF_REG_COMMAND = "CTRL REGC SDSHMI ";
    public static final String GCF_REG_END = "CTRL REGF SDSHMI;";
    private static final int NUM_ENTRIES = 50;
    private static int nextID = 0;
    private static List entries = new ArrayList(50);
    private static Map callMap = new HashMap(50);
    public final int id;
    public final String name;
    ArrayList paramKeys = new ArrayList();
    ArrayList paramValues = new ArrayList();
    ArrayList resultKeys = new ArrayList();
    ArrayList resultValues = new ArrayList();
    String dummyParameters = "";

    SDSCall(String string) {
        this.id = nextID++;
        entries.add(this.id, this);
        this.name = string;
        if (callMap.containsKey(this.name)) {
            throw new RuntimeException("Call name used twice: " + this.name);
        }
        callMap.put(this.name, this);
    }

    public boolean isAsiaCall() {
        return this.name != null && this.name.startsWith(PREFIX_ASIA);
    }

    public String getDummyParameters() {
        return this.dummyParameters;
    }

    public String toString() {
        return this.name;
    }

    public static int size() {
        return nextID;
    }

    public static String getName(int n) {
        return ((SDSCall)SDSCall.entries.get((int)n)).name;
    }

    public static SDSCall getCall(int n) {
        int n2 = entries.size();
        if (n >= n2) {
            return null;
        }
        return (SDSCall)entries.get(n);
    }

    public static int getID(String string) {
        Object object = callMap.get(string);
        return object != null ? ((SDSCall)object).id : -1;
    }

    public String getGCFCommandReg() {
        StringBuffer stringBuffer = new StringBuffer(GCF_REG_COMMAND);
        stringBuffer.append("CALL=").append(this.name).append(" PARAMS=").append(SDSCall.paramToString(this.paramKeys, this.paramValues)).append(" RESULTS=").append(SDSCall.paramToString(this.resultKeys, this.resultValues)).append(";\n");
        return stringBuffer.toString();
    }

    public String getGCFCommandRegShort() {
        StringBuffer stringBuffer = new StringBuffer(GCF_REG_COMMAND);
        stringBuffer.append("CALL=").append(this.name).append(";\n");
        return stringBuffer.toString();
    }

    private static String paramToString(ArrayList arrayList, ArrayList arrayList2) {
        if (arrayList == null || arrayList.isEmpty() || arrayList2 == null || arrayList2.isEmpty()) {
            return "{ }";
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        String string = ", ";
        int n = arrayList.size();
        for (int i = 0; i < n; ++i) {
            GCFConst gCFConst = (GCFConst)arrayList.get(i);
            stringBuffer.append(gCFConst.name).append(":");
            Object object = arrayList2.get(i);
            if (object instanceof String) {
                stringBuffer.append(object);
            } else if (object instanceof GCFConst[]) {
                stringBuffer.append(GCFList.gcfArrayToString((GCFConst[])(Object)object));
            } else if (object instanceof GCFConst) {
                stringBuffer.append(((GCFConst)object).name);
            } else if (object instanceof GCFList) {
                stringBuffer.append(((GCFList)object).toString());
            } else {
                System.err.println("paramToString: Object " + object + "' not supported!");
            }
            stringBuffer.append(string);
        }
        String string2 = stringBuffer.toString();
        if (string2.endsWith(string)) {
            string2 = string2.substring(0, string2.length() - string.length()) + " }";
        }
        return string2;
    }
}

