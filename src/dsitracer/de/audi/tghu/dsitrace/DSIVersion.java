/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import java.lang.reflect.Field;

public class DSIVersion {
    public static final int UNKNOWN = -1;
    private static final String FIELD_MAJOR = "VERSION_MAJOR";
    private static final String FIELD_MINOR = "VERSION_MINOR";
    private static final String FIELD_REVISION = "VERSION_BUILD";
    private static final char _DOT = '.';
    private static final String FIELD_GENERATOR_MAJOR = "GENERATOR_MAJOR";
    private static final String FIELD_GENERATOR_MINOR = "GENERATOR_MINOR";
    private static final String FIELD_GENERATOR_PATCH = "GENERATOR_PATCH";

    private DSIVersion() {
    }

    public static final int getVersion(Class clazz) {
        try {
            Field field = clazz.getField(FIELD_MAJOR);
            Field field2 = clazz.getField(FIELD_MINOR);
            return field.getInt(null) * 1000 + field2.getInt(null);
        }
        catch (Throwable throwable) {
            return -1;
        }
    }

    public static final int getGeneratorVersion(Class clazz) {
        try {
            Field field = clazz.getField(FIELD_GENERATOR_MAJOR);
            Field field2 = clazz.getField(FIELD_GENERATOR_MINOR);
            return field.getInt(null) * 1000 + field2.getInt(null);
        }
        catch (Throwable throwable) {
            return -1;
        }
    }

    public static final int getRevision(Class clazz) {
        try {
            Field field = clazz.getField(FIELD_REVISION);
            return field.getInt(null);
        }
        catch (Throwable throwable) {
            return -1;
        }
    }

    public static final int getGeneratorRevision(Class clazz) {
        try {
            Field field = clazz.getField(FIELD_GENERATOR_PATCH);
            return field.getInt(null);
        }
        catch (Throwable throwable) {
            return -1;
        }
    }

    public static final String asString(Class clazz) {
        StringBuffer stringBuffer = new StringBuffer(60);
        String string = clazz.getName();
        string = string.substring(string.lastIndexOf(46) + 1);
        stringBuffer.append(string);
        int n = DSIVersion.getVersion(clazz);
        int n2 = DSIVersion.getRevision(clazz);
        int n3 = DSIVersion.getGeneratorVersion(clazz);
        int n4 = DSIVersion.getGeneratorRevision(clazz);
        stringBuffer.append("-");
        if (n == -1 || n2 == -1) {
            stringBuffer.append("Unknown");
        } else {
            stringBuffer.append(n / 1000);
            stringBuffer.append('.');
            stringBuffer.append(n % 1000);
            stringBuffer.append('.');
            stringBuffer.append(n2);
            if (n3 != -1) {
                stringBuffer.append("G");
                stringBuffer.append(n3 / 1000);
                stringBuffer.append('.');
                stringBuffer.append(n3 % 1000);
                stringBuffer.append('.');
                stringBuffer.append(n4);
            }
        }
        return stringBuffer.toString();
    }

    public static final int[] asIntArray(Class clazz) {
        int[] nArray = new int[4];
        nArray[0] = DSIVersion.getVersion(clazz);
        nArray[1] = DSIVersion.getRevision(clazz);
        nArray[2] = DSIVersion.getGeneratorVersion(clazz);
        nArray[3] = DSIVersion.getGeneratorRevision(clazz);
        return nArray;
    }

    public static final String parseVersionInfo(int[] nArray, String string) {
        if (string == null || string.length() == 0) {
            return null;
        }
        int n = string.indexOf(45);
        if (n != -1) {
            try {
                String string2 = string.substring(0, n);
                int n2 = string.indexOf(46, n + 1);
                String string3 = string.substring(n + 1, n2);
                n = n2;
                n2 = string.indexOf(46, n + 1);
                String string4 = string.substring(n + 1, n2);
                n = n2;
                n2 = string.indexOf(71, n + 1);
                String string5 = string.substring(n + 1, n2);
                n = n2;
                n2 = string.indexOf(46, n + 1);
                String string6 = string.substring(n + 1, n2);
                n = n2;
                n2 = string.indexOf(46, n + 1);
                String string7 = string.substring(n + 1, n2);
                String string8 = string.substring(n2 + 1);
                nArray[0] = Integer.parseInt(string3) * 1000 + Integer.parseInt(string4);
                nArray[1] = Integer.parseInt(string5);
                nArray[2] = Integer.parseInt(string6) * 1000 + Integer.parseInt(string7);
                nArray[3] = Integer.parseInt(string8);
                return string2;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        return null;
    }

    public static final boolean equalsVersion(Class clazz, int[] nArray) {
        int[] nArray2 = DSIVersion.asIntArray(clazz);
        try {
            for (int i = 0; i < nArray2.length; ++i) {
                if (nArray2[i] != nArray[i]) {
                    return false;
                }
            }
            return true;
        }
        catch (Throwable throwable) {
            return false;
        }
    }

    public static final boolean equalsVersion(int[] nArray, int[] nArray2) {
        try {
            for (int i = 0; i < nArray.length; ++i) {
                if (nArray[i] != nArray2[i]) {
                    return false;
                }
            }
            return true;
        }
        catch (Throwable throwable) {
            return false;
        }
    }

    public static final String asString(int[] nArray, String string, boolean bl) {
        StringBuffer stringBuffer = new StringBuffer(60);
        if (string != null) {
            String string2 = string;
            if (bl) {
                string2 = string2.substring(string2.lastIndexOf(46) + 1);
            }
            stringBuffer.append(string2);
            stringBuffer.append("-");
        }
        int n = nArray[0];
        int n2 = nArray[1];
        int n3 = nArray[2];
        int n4 = nArray[3];
        if (n == -1 || n2 == -1) {
            stringBuffer.append("Unknown");
        } else {
            stringBuffer.append(n / 1000);
            stringBuffer.append('.');
            stringBuffer.append(n % 1000);
            stringBuffer.append('.');
            stringBuffer.append(n2);
            if (n3 != -1) {
                stringBuffer.append("G");
                stringBuffer.append(n3 / 1000);
                stringBuffer.append('.');
                stringBuffer.append(n3 % 1000);
                stringBuffer.append('.');
                stringBuffer.append(n4);
            }
        }
        return stringBuffer.toString();
    }
}

