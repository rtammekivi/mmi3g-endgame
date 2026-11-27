/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

interface Const {
    public static final String LOGCH_ACCESS = "Fw.Storage.Access";
    public static final String LOGCH_PROVIDER = "Fw.Storage.Provider";
    public static final String LOGCH_STORAGE = "Fw.Storage";
    public static final String LOGCH_DEFAULT = "Fw.Storage.DefaultSP";
    public static final String LOGCH_PERFORMANCE = "Fw.Storage.Performance";
    public static final int LL_EXC = 10000;
    public static final int LL_ERR = 10000;
    public static final int LL_WARN = 100000;
    public static final int LL_TRACKING = 1000000;
    public static final int LL_LISTENERMGMT = 1000000;
    public static final int LL_CALL = 10000000;
    public static final int LL_CALLBACK = 10000000;
    public static final int LL_LIFECYCLE = 10000000;
    public static final int LL_STRUCTURE = 10000000;
    public static final int LL_USRMGMT = 10000000;
    public static final int LL_VISITOR = 10000000;
    public static final boolean DEBUG_DEV = false;
    public static final boolean BENCHMARK = false;
    public static final String MOUNT_PROPERTY = "storageProvider.mountPath";
    public static final String PHYS_PROPERTY = "DefaultStorageProvider-PhysicalPath";
    public static final String LISTED_PROPERTY = "Storage-Providers";
    public static final String SEPARATOR = "/";
    public static final int[] ROOT = new int[0];
    public static final int[] DSI_ROOT = new int[]{1};
    public static final String[] EMPTY_STRING_ARRAY = new String[0];
    public static final Integer[] EMPTY_INTEGER_ARRAY = new Integer[0];
    public static final int[] EMPTY_INT_ARRAY = new int[0];
}

