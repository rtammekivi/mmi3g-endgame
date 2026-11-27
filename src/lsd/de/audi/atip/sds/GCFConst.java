/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sds;

import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSCall;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class GCFConst {
    public static final String ENCODING_CHARSET = "UTF-8";
    public static String GCFCONST_FILE_NAME = "gcfconst.properties";
    public static final String DELIM = " \t\n\r";
    public static final char END = ';';
    public static final String EVENT_TAG = "EVNT GDM NAME=";
    public static final String RESP_TAG = "RESP ";
    private static final int NUM_ENTRIES = 200;
    private static int nextID = 0;
    private static List entries = new ArrayList(200);
    private static Map nameMap = new HashMap(400);
    private static Map indexMap = new HashMap();
    public final int id = nextID++;
    public final String name;

    GCFConst() {
        entries.add(this.id, this);
        this.name = null;
    }

    GCFConst(String string) {
        entries.add(this.id, this);
        this.name = string;
        if (nameMap.containsKey(this.name)) {
            System.err.println("GCFConst#GCFConst: GCF name '" + this.name + "' used twice!");
        }
        nameMap.put(this.name, this);
    }

    void addReference(SDSCall sDSCall, GCFConst gCFConst) {
        Integer n = new Integer(100 * sDSCall.id + gCFConst.id);
        if (indexMap.containsKey(n)) {
            System.err.println("GCFConst#addReference: GCF index " + n + " used twice, gcfName=" + this.name + "!");
        }
        indexMap.put(n, this);
    }

    public String toString() {
        if (this.name == null) {
            throw new NullPointerException("GCFConst#toString: No string defined in this GCFConst!");
        }
        return this.name;
    }

    static int getID(String string) {
        Object object = nameMap.get(string);
        return object != null ? ((GCFConst)object).id : 0;
    }

    private String getName(int n) {
        if (this.name != null) {
            return this.name;
        }
        Integer n2 = new Integer(100 * n + this.id);
        GCFConst gCFConst = (GCFConst)indexMap.get(n2);
        return gCFConst != null ? gCFConst.name : null;
    }

    public static GCFConst getGCFConst(int n) {
        return (GCFConst)entries.get(n);
    }

    public static GCFConst getGCFConst(String string) {
        int n = GCFConst.getID(string);
        if (n == 0) {
            System.err.println("GCFConst#getGCFConst: No ID found for '" + string + "'!");
        }
        return GCFConst.getGCFConst(n);
    }

    public static String getName(int n, int n2) {
        return GCFConst.getGCFConst(n2).getName(n);
    }

    public static String[] parseText(String string, String string2) {
        if (string == null || string2 == null) {
            System.err.println("GCFConst#parseText: No text or no delimiter given!");
            return null;
        }
        ArrayList arrayList = new ArrayList();
        int n = 0;
        int n2 = string.length();
        while (n < n2) {
            int n3 = string.indexOf(string2, n);
            if (n3 == -1) {
                n3 = n2;
            }
            arrayList.add(string.substring(n, n3));
            n = n3 + string2.length();
        }
        return (String[])(Object)arrayList.toArray(new String[arrayList.size()]);
    }

    public StringBuffer appendObject(StringBuffer stringBuffer, Object object) {
        stringBuffer.append(this.name).append('=').append(object).append(' ');
        return stringBuffer;
    }

    public StringBuffer appendString(StringBuffer stringBuffer, String string) {
        return this.appendObject(stringBuffer, GCFConst.addQuotes(string));
    }

    public GCFConst getValue(String string) {
        String string2 = this.searchValue(string);
        Object object = nameMap.get(string2);
        return object != null ? (GCFConst)object : GCFContainer.NOT_FOUND;
    }

    public int getInteger(String string) throws NumberFormatException {
        String string2 = this.searchValue(string);
        return Integer.parseInt(string2);
    }

    public String getString(String string) {
        int n = this.skipToValue(string);
        if (n == -1) {
            System.err.println("GCFConst#getString: Value not found!");
            return null;
        }
        if ((n = string.indexOf("'", n)) == -1) {
            System.err.println("GCFConst#getString: String not started correctly!");
            return null;
        }
        int n2 = n;
        boolean bl = false;
        StringBuffer stringBuffer = new StringBuffer();
        while (!bl) {
            int n3 = string.indexOf("'", n2 + 1);
            if (n3 == -1) {
                System.err.println("GCFConst#getString: String not terminated correctly!");
                return null;
            }
            if (string.charAt(n3 - 1) == '\\') {
                stringBuffer.append(string.substring(n2 + 1, n3 - 1)).append("'");
            } else {
                stringBuffer.append(string.substring(n2 + 1, n3));
                bl = true;
            }
            n2 = n3;
        }
        return stringBuffer.toString();
    }

    public String[] getList(final String s) {
        final String searchValue = this.searchValue(s);
        int n = 0;
        if (searchValue.charAt(n) != '{') {
            return null;
        }
        ++n;
        n = skipSeparators(searchValue, n);
        if (searchValue.charAt(n) == '}') {
            return new String[0];
        }
        final java.util.List list = new ArrayList();
        int length = searchValue.length();
        int skipListEntry;
        while (n < length) {
            n = skipListSeparator(searchValue, n);
            skipListEntry = skipListEntry(searchValue, n);
            if (skipListEntry <= n) {
                break;
            }
            list.add(searchValue.substring(n, skipListEntry));
            n = skipListEntry;
        }
        if (list.isEmpty() || searchValue.charAt(length - 1) != '}') {
            return null;
        }
        return (String[])(Object)list.toArray(new String[list.size()]);
    }

    public GCFConst[] getEnumList(String string) {
        String[] stringArray = this.getList(string);
        Object object;
        if (stringArray == null) {
            return null;
        }
        GCFConst[] gCFConstArray = new GCFConst[stringArray.length];
        for (int i = 0; i < stringArray.length; ++i) {
            object = nameMap.get(stringArray[i]);
            gCFConstArray[i] = object != null ? (GCFConst)object : GCFContainer.NOT_FOUND;
        }
        return gCFConstArray;
    }

    private int skipToValue(String string) {
        if (this.name == null) {
            return -1;
        }
        int n = this.indexOf(string);
        if (n == -1) {
            return -1;
        }
        n += this.name.length();
        if ((n = GCFConst.skipSeparators(string, n)) >= string.length() || string.charAt(n) != '=') {
            return -1;
        }
        return n;
    }

    private String searchValue(String string) {
        int n = this.skipToValue(string);
        if (n == -1) {
            return null;
        }
        if ((n = GCFConst.skipSeparators(string, n + 1)) >= string.length()) {
            return null;
        }
        int n2 = GCFConst.skipExpression(string, n);
        if (n2 == n) {
            return null;
        }
        return string.substring(n, n2);
    }

    private int indexOf(String string) {
        if (string == null) {
            System.err.println("GCFConst#findIndex: No parameters given!");
            return -1;
        }
        int n = string.length();
        int n2 = this.name.length();
        int n3 = 0;
        while (n3 < n) {
            int n4 = string.indexOf("'", n3);
            int n5 = -1;
            if (n4 != -1) {
                n5 = string.indexOf("'", n4 + 1);
            }
            n3 = string.indexOf(this.name, n3);
            if (n5 > n4 && n3 > n4 && n3 < n5) {
                n3 = n5 + 1;
                continue;
            }
            if (n3 == -1) {
                System.err.println("GCFConst#indexOf: Name '" + this.name + "' not found!");
                return -1;
            }
            int n6 = GCFConst.skipSeparators(string, n3 + n2);
            if (n6 >= n) {
                System.err.println("GCFConst#indexOf: No more characters after separators!");
                return -1;
            }
            if (string.charAt(n6) == '=') {
                return n3;
            }
            ++n3;
        }
        return -1;
    }

    private static int skipSeparators(String string, int n, String string2) {
        int n2;
        int n3 = string.length();
        for (n2 = n; n2 < n3; ++n2) {
            if (!GCFConst.isSeparator(string.charAt(n2), string2)) {
                break;
            }
        }
        return n2;
    }

    private static int skipSeparators(String string, int n) {
        return GCFConst.skipSeparators(string, n, DELIM);
    }

    private static int skipListSeparator(String string, int n) {
        return GCFConst.skipSeparators(string, n, " \t\n\r,");
    }

    private static int skipExpression(final String s, final int n, final String s2) {
        final char[] charArray = s.toCharArray();
        int n2 = 0;
        int n3 = 0;
        int n4 = 0;
        int length;
        int i;
        for (length = charArray.length, i = n; i < length; ++i) {
            final char c = charArray[i];
            if (n3 != 0) {
                if (n4 != 0) {
                    n4 = 0;
                }
                else if (c == '|') {
                    n4 = 1;
                }
                else if (c == '\'') {
                    n3 = 0;
                }
            }
            if (c == '\'') {
                n3 = 1;
            }
            if (c == '{') {
                ++n2;
            }
            else if (c == '}') {
                if (n2 <= 1) {
                    if (n2 == 1) {
                        ++i;
                        break;
                    }
                    break;
                }
                else {
                    --n2;
                }
            }
            else if (n2 == 0 && isSeparator(c, s2)) {
                break;
            }
        }
        return i;
    }

    private static int skipExpression(String string, int n) {
        return GCFConst.skipExpression(string, n, DELIM);
    }

    private static int skipListEntry(String string, int n) {
        int n2 = GCFConst.skipExpression(string, n, ",");
        if (n2 == n) {
            return n2;
        }
        --n2;
        while (n2 >= 0) {
            if (!GCFConst.isSeparator(string.charAt(n2))) {
                break;
            }
            --n2;
        }
        return ++n2;
    }

    private static boolean isSeparator(char c, String string) {
        return string.indexOf(c) > -1;
    }

    private static boolean isSeparator(char c) {
        return GCFConst.isSeparator(c, DELIM);
    }

    public static String removeQuotes(String string) {
        String string2 = string.trim();
        if (string2.startsWith("'") || string2.startsWith("\"")) {
            string2 = string2.substring(1);
        }
        if (string2.endsWith("'") || string2.endsWith("\"")) {
            string2 = string2.substring(0, string2.length() - 1);
        }
        return string2;
    }

    static String addQuotes(String string) {
        if (string == null) {
            return "''";
        }
        return "'" + string + "'";
    }

    public static String getString(Object object) {
        String string = "";
        try {
            string = object.toString();
        }
        catch (NullPointerException nullPointerException) {
            System.err.println("GCFConst#getString: Object is null, no string found!");
        }
        return string;
    }

    public static String removeSuffix(String string, String string2) {
        if (string == null || string2 == null) {
            return string;
        }
        if (!string.endsWith(string2)) {
            return string;
        }
        return string.substring(0, string.length() - string2.length());
    }

    public static String escapeString(final String s) {
        if (s == null) {
            return "";
        }
        final StringBuffer sb = new StringBuffer();
        for (int length = s.length(), i = 0; i < length; ++i) {
            final String substring = s.substring(i, i + 1);
            if (substring.equals("'")) {
                sb.append("\\");
            }
            sb.append(substring);
        }
        return sb.toString();
    }

    public static void main(String[] stringArray) {
        String string = "Verkehrsfunk ein-/ausschalten<br>Verkehrsfunk vorlesen<br>Radiotext";
        System.out.println(GCFList.arrayToString(GCFConst.parseText(string, "<br>"), false));
        String string2 = "CALL GDM:157 System_TextDisplay text_type=TEXT_TYPE_TUNER_HELP headline='Verkehrsfunk/Radiotext' text='" + string + "';";
        System.out.println("Call: " + string2 + "\nText: '" + GCFContainer.TEXT.getString(string2) + "'");
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_NUMBER_DIAL_RESULT.appendObject(stringBuffer, GCFContainer.PHONE_RESULT_OK);
        stringBuffer.append("@@@KeepEntertainmentOff@@@");
        System.out.println("sdsData: " + stringBuffer + "; stripped sdsData: " + GCFConst.removeSuffix(stringBuffer.toString(), "@@@KeepEntertainmentOff@@@"));
        System.out.println(GCFConst.escapeString("McDonald's"));
    }
}

