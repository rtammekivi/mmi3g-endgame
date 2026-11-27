/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.storage.Statistic;
import de.audi.tghu.storage.StorageManagerImpl;
import java.util.Iterator;
import java.util.List;
import java.util.StringTokenizer;

public class StorageManagerDiag
implements SwDiagnosisGateway {
    private static final String MOUNT_PATHES = "MountManger Roots";
    private static final String STATISTICS = "Statistik";
    private static final String[] KEYS = new String[]{"MountManger Roots", "Statistik"};
    private static final String TEST_INT = "test_int";
    private static final String TEST_LONG = "test_long";
    private static final String TEST_FLOAT = "test_float";
    private static final String TEST_DOUBLE = "test_double";
    private static final String TEST_STRING = "test_string";
    private static final String TEST_OBJECT = "test_object";
    private static final String TEST_INT_ARRAY = "test_int_array";
    private static final String TEST_INT_SET = "test_int_set";
    private static final String TEST_STRING_ARRAY = "test_string_array";
    private static final String STATISTIC_RESET = "StatistikReset";
    private static final String FLUSH_PERSISTENCE = "SyncPersistence";
    private static final String[] COMMANDS = new String[]{"test_int", "test_long", "test_float", "test_double", "test_string", "test_object", "test_int_array", "test_int_set", "test_string_array", "StatistikReset", "SyncPersistence"};
    private static final String ERROR_MANAGER_DIAG_NAME = "StorageManager";

    public int getId() {
        return 817;
    }

    public String[] getKeys() {
        return KEYS;
    }

    public String getName() {
        return ERROR_MANAGER_DIAG_NAME;
    }

    public Object getValue(String string) {
        if (MOUNT_PATHES.equals((Object)string)) {
            String string2 = "(( ";
            StringBuffer stringBuffer = new StringBuffer();
            List list = StorageManagerImpl.diag.getMountManager().getPaths();
            Iterator iterator = list.iterator();
            while (iterator.hasNext()) {
                int[] nArray = (int[])(Object)iterator.next();
                stringBuffer.append((String)string2).append((String)StorageUtils.addressToString(nArray));
                stringBuffer.append((String)" -> ").append((Object)StorageManagerImpl.diag.getMountManager().getStorageProvider(nArray));
                string2 = "), (";
            }
            stringBuffer.append((String)"))");
            return stringBuffer.toString();
        }
        if (STATISTICS.equals((Object)string)) {
            return Statistic.dump();
        }
        return null;
    }

    public String[] getCommands() {
        return COMMANDS;
    }

    private int[] getKey(Object object, int[] nArray) {
        int[] nArray2 = nArray;
        if (object != null && !"".equals((Object)object)) {
            try {
                StringTokenizer stringTokenizer = new StringTokenizer((String)((String)object), (String)",");
                nArray2 = new int[stringTokenizer.countTokens()];
                for (int i = 0; stringTokenizer.hasMoreTokens() && i < nArray2.length; ++i) {
                    nArray2[i] = Integer.parseInt((String)stringTokenizer.nextToken());
                }
            }
            catch (Exception exception) {
                nArray2 = nArray;
            }
        }
        return nArray2;
    }

    public int processCommand(String string, Object object) {
            try {
                if (string.equals((Object)TEST_INT)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 3});
                    Framework.getStorageManager().setInt(nArray, (int)0);
                    int n = Framework.getStorageManager().getInt(nArray);
                    if (n != 0) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setInt(nArray, (int)1);
                    n = Framework.getStorageManager().getInt(nArray);
                    if (n != 1) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_LONG)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 4});
                    Framework.getStorageManager().setLong(nArray, (long)0L);
                    long l = Framework.getStorageManager().getLong(nArray);
                    if (l != 0L) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setLong(nArray, (long)1L);
                    l = Framework.getStorageManager().getLong(nArray);
                    if (l != 1L) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_FLOAT)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 14});
                    Framework.getStorageManager().setFloat(nArray, (float)1.0f);
                    float f = Framework.getStorageManager().getFloat(nArray);
                    if (f < 0.99999f || f > 1.00001f) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setFloat(nArray, (float)3.14f);
                    f = Framework.getStorageManager().getFloat(nArray);
                    if (f < 3.13999f || f > 3.14001f) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_DOUBLE)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 15});
                    Framework.getStorageManager().setDouble(nArray, (double)1.0);
                    double d = Framework.getStorageManager().getDouble(nArray);
                    if (d < 0.99999999 || d > 1.00000001) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setDouble(nArray, (double)3.14);
                    d = Framework.getStorageManager().getDouble(nArray);
                    if (d < 3.13999999 || d > 3.14000001) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_STRING)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 5});
                    Framework.getStorageManager().setString(nArray, (String)"abc");
                    String string2 = Framework.getStorageManager().getString(nArray);
                    if (!"abc".equals((Object)string2)) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setString(nArray, (String)"xyz");
                    string2 = Framework.getStorageManager().getString(nArray);
                    if (!"xyz".equals((Object)string2)) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_OBJECT)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 16});
                    Framework.getStorageManager().set(nArray, (Object)new Integer((int)1));
                    Object object2 = Framework.getStorageManager().get(nArray);
                    if (!(object2 instanceof Integer) || 1 != ((Integer)object2).intValue()) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().set(nArray, (Object)new Integer((int)5));
                    object2 = Framework.getStorageManager().get(nArray);
                    if (!(object2 instanceof Integer) || 5 != ((Integer)object2).intValue()) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_INT_ARRAY)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 6});
                    Framework.getStorageManager().setIntArray(nArray, new int[]{3, 4, 5, 6});
                    int[] nArray2 = Framework.getStorageManager().getIntArray(nArray);
                    if (nArray2 == null || nArray2.length != 4 || nArray2[0] != 3 || nArray2[1] != 4 || nArray2[2] != 5 || nArray2[3] != 6) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setIntArray(nArray, new int[]{7, 15, 11});
                    nArray2 = Framework.getStorageManager().getIntArray(nArray);
                    if (nArray2 == null || nArray2.length != 3 || nArray2[0] != 7 || nArray2[1] != 15 || nArray2[2] != 11) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_INT_SET)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 26});
                    Framework.getStorageManager().setIntSet(nArray, (int)4, new int[]{3, 4, 5, 6});
                    int[] nArray3 = Framework.getStorageManager().getIntSet(nArray, (int)4);
                    if (nArray3 == null || nArray3.length != 4 || nArray3[0] != 3 || nArray3[1] != 4 || nArray3[2] != 5 || nArray3[3] != 6) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    nArray3 = Framework.getStorageManager().getIntSet(nArray, (int)2);
                    if (nArray3 == null || nArray3.length != 2 || nArray3[0] != 3 || nArray3[1] != 4) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    try {
                        nArray3 = Framework.getStorageManager().getIntSet(nArray, (int)100);
                        throw new RuntimeException((String)"Expected NoSuchDataException!");
                    }
                    catch (NoSuchDataException noSuchDataException) {
                        nArray3 = new int[]{};
                    }
                    catch (Exception exception) {
                        throw new RuntimeException((String)("got an unexpected Exception " + exception));
                    }
                    Framework.getStorageManager().setIntSet(nArray, (int)3, new int[]{7, 15, 11});
                    nArray3 = Framework.getStorageManager().getIntSet(nArray, (int)3);
                    if (nArray3 == null || nArray3.length != 3 || nArray3[0] != 7 || nArray3[1] != 15 || nArray3[2] != 11) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (string.equals((Object)TEST_STRING_ARRAY)) {
                    int[] nArray = this.getKey((Object)object, new int[]{256, 99, 17});
                    Framework.getStorageManager().setStringArray(nArray, new String[]{"eins", "zwei", "drei"});
                    String[] stringArray = Framework.getStorageManager().getStringArray(nArray);
                    if (!(stringArray != null && stringArray.length == 3 && "eins".equals((Object)stringArray[0]) && "zwei".equals((Object)stringArray[1]) && "drei".equals((Object)stringArray[2]))) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                    Framework.getStorageManager().setStringArray(nArray, new String[]{"vier", "f\u00fcnf"});
                    stringArray = Framework.getStorageManager().getStringArray(nArray);
                    if (stringArray == null || stringArray.length != 2 || !"vier".equals((Object)stringArray[0]) || !"f\u00fcnf".equals((Object)stringArray[1])) {
                        throw new RuntimeException((String)"got a value differing from the one stored!");
                    }
                } else if (STATISTIC_RESET.equals((Object)string)) {
                    Statistic.resetAll();
                } else if (FLUSH_PERSISTENCE.equals((Object)string)) {
                    Framework.getStorageManager().flush();
                } else {
                    return -10;
                }
            }
            catch (Exception exception) {
                return -1;
            }
        return 0;
    }
}

