/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sds;

import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import java.util.ArrayList;
import java.util.StringTokenizer;

public class GCFList {
    private int dimension;
    private int type = -1;
    private int[] elements = null;

    GCFList(int n, GCFConst gCFConst, GCFConst[] gCFConstArray) {
        this.dimension = n;
        if (gCFConst != null) {
            this.type = gCFConst.id;
        }
        if (gCFConstArray == null) {
            return;
        }
        int n2 = gCFConstArray.length;
        this.elements = new int[n2];
        for (int i = 0; i < n2; ++i) {
            this.elements[i] = gCFConstArray[i].id;
        }
    }

    GCFList(int n, GCFConst gCFConst) {
        this(n, gCFConst, null);
    }

    GCFList(int n, GCFConst[] gCFConstArray) {
        this(n, null, gCFConstArray);
    }

    GCFList(int n, int n2, int[] nArray) {
        this.dimension = n;
        this.type = n2;
        this.elements = nArray;
    }

    GCFList(int n, int n2) {
        this(n, n2, null);
    }

    GCFList(int n, int[] nArray) {
        this(n, -1, nArray);
    }

    boolean isBaseType() {
        return this.type > -1 && this.elements == null;
    }

    public static String arrayToString(Object[] objectArray, boolean bl) {
        int n = -1;
        try {
            n = objectArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return "[]";
        }
        if (n == -1) {
            return "[]";
        }
        String string = ", ";
        if (bl) {
            string = ",\n";
        }
        StringBuffer stringBuffer = new StringBuffer("[ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(GCFList.toString(objectArray[i])).append(string);
        }
        stringBuffer.append(GCFList.toString(objectArray[n])).append(" ]");
        return stringBuffer.toString();
    }

    private static String toString(Object object) {
        if (object != null) {
            return object.toString();
        }
        return "";
    }

    static String gcfArrayToString(GCFConst[] gCFConstArray) {
        if (gCFConstArray == null || gCFConstArray.length == 0) {
            return "[]";
        }
        String string = ", ";
        StringBuffer stringBuffer = new StringBuffer("[");
        int n = gCFConstArray.length - 1;
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(gCFConstArray[i].name).append(string);
        }
        stringBuffer.append(gCFConstArray[n].name).append("]");
        return stringBuffer.toString();
    }

    private static String gcfIndexArrayToString(int[] nArray) {
        if (nArray == null || nArray.length == 0) {
            return "[]";
        }
        String string = ", ";
        StringBuffer stringBuffer = new StringBuffer("[");
        int n = nArray.length - 1;
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(GCFConst.getGCFConst((int)nArray[i]).name).append(string);
        }
        stringBuffer.append(GCFConst.getGCFConst((int)nArray[n]).name).append("]");
        return stringBuffer.toString();
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer("LIST (");
        stringBuffer.append(this.dimension).append(") OF ");
        if (this.isBaseType()) {
            stringBuffer.append(GCFConst.getGCFConst((int)this.type).name);
        } else {
            stringBuffer.append(GCFList.gcfIndexArrayToString(this.elements));
        }
        return stringBuffer.toString();
    }

    public static StringBuffer arrayToGCFListStr(Object[] objectArray) {
        int n = -1;
        try {
            n = objectArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return new StringBuffer("{ }");
        }
        if (n == -1) {
            return new StringBuffer("{ }");
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(GCFConst.getString(objectArray[i])).append(", ");
        }
        stringBuffer.append(GCFConst.getString(objectArray[n])).append(" }");
        return stringBuffer;
    }

    public static StringBuffer intArrayToGCFList(int[] nArray) {
        int n = -1;
        try {
            n = nArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return new StringBuffer("{ }");
        }
        if (n == -1) {
            return new StringBuffer("{ }");
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(nArray[i]).append(", ");
        }
        stringBuffer.append(nArray[n]).append(" }");
        return stringBuffer;
    }

    public static StringBuffer longArrayToGCFList(long[] lArray) {
        int n = -1;
        try {
            n = lArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return new StringBuffer("{ }");
        }
        if (n == -1) {
            return new StringBuffer("{ }");
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(lArray[i]).append(", ");
        }
        stringBuffer.append(lArray[n]).append(" }");
        return stringBuffer;
    }

    public static StringBuffer shortArrayToGCFList(short[] sArray) {
        int n = -1;
        try {
            n = sArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return new StringBuffer("{ }");
        }
        if (n == -1) {
            return new StringBuffer("{ }");
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(sArray[i]).append(", ");
        }
        stringBuffer.append(sArray[n]).append(" }");
        return stringBuffer;
    }

    public static StringBuffer strArrayToGCFListStr(String[] stringArray) {
        int n = -1;
        try {
            n = stringArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return new StringBuffer("{ }");
        }
        if (n == -1) {
            return new StringBuffer("{ }");
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(GCFConst.addQuotes(stringArray[i])).append(", ");
        }
        stringBuffer.append(GCFConst.addQuotes(stringArray[n])).append(" }");
        return stringBuffer;
    }

    public static StringBuffer arrayListToGCFListStr(ArrayList arrayList) {
        return GCFList.arrayListToGCFListStr(arrayList, false);
    }

    public static StringBuffer arrayListToGCFListStr(ArrayList arrayList, boolean bl) {
        int n = -1;
        try {
            n = arrayList.size() - 1;
        }
        catch (NullPointerException nullPointerException) {
            return new StringBuffer("{ }");
        }
        if (n == -1) {
            return new StringBuffer("{ }");
        }
        String string = ", ";
        if (bl) {
            string = ",\n\t";
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(GCFConst.getString(arrayList.get(i))).append(string);
        }
        stringBuffer.append(GCFConst.getString(arrayList.get(n))).append(" }");
        return stringBuffer;
    }

    public static String[] gcfListStrToArray(String string) {
        if (string == null) {
            return null;
        }
        String string2 = string;
        if (string2.startsWith("{")) {
            string2 = string2.substring(1);
        }
        if (string2.endsWith("}")) {
            string2 = string2.substring(0, string2.length() - 1);
        }
        StringTokenizer stringTokenizer;
        int n;
        if ((n = (stringTokenizer = new StringTokenizer(string2, ",")).countTokens()) == 0) {
            return null;
        }
        String[] stringArray = new String[n];
        for (int i = 0; i < n; ++i) {
            stringArray[i] = stringTokenizer.nextToken();
        }
        return stringArray;
    }

    public static String[] removeQuotes(String[] stringArray) {
        if (stringArray == null) {
            return null;
        }
        int n = stringArray.length;
        String[] stringArray2 = new String[n];
        for (int i = 0; i < n; ++i) {
            stringArray2[i] = GCFConst.removeQuotes(stringArray[i]);
        }
        return stringArray2;
    }

    public static void main(String[] stringArray) {
        GCFConst[] objectArray = new GCFConst[]{GCFContainer.FILE_TYPE_SCL, GCFContainer.FILE_TYPE_SML, GCFContainer.FILE_TYPE_TEF, GCFContainer.FILE_TYPE_UNKNOWN};
        GCFList gCFList = new GCFList((int)1, (GCFConst)GCFContainer.FILE_TYPE, objectArray);
        GCFList gCFList2 = new GCFList((int)2, (GCFConst)GCFContainer.STRING);
        System.out.println((String)(gCFList + "\n" + gCFList2 + "\n" + GCFList.arrayToGCFListStr(objectArray)));
        String[] objectArray2 = new String[]{"de_DE", "en_EN"};
        System.out.println((Object)GCFList.arrayToGCFListStr(objectArray2));
        ArrayList arrayList = new ArrayList();
        arrayList.add((Object)"12");
        arrayList.add((Object)"34");
        System.out.println((Object)GCFList.arrayListToGCFListStr((ArrayList)arrayList));
        System.out.println((String)("result=" + GCFList.arrayToGCFListStr(new GCFConst[]{GCFContainer.NOT_FOUND, GCFContainer.FILE_TYPE_SCT, GCFContainer.FILE_TYPE_TEF}) + "!"));
    }
}

