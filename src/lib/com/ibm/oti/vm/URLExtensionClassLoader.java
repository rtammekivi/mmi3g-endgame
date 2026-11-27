/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.vm;

import com.ibm.oti.net.www.protocol.jxe.Handler;
import com.ibm.oti.vm.Jxe;
import com.ibm.oti.vm.JxeException;
import com.ibm.oti.vm.URLSystemClassLoader;
import java.io.File;
import java.io.IOException;
import java.net.MalformedURLException;
import java.net.URL;

public final class URLExtensionClassLoader
extends URLSystemClassLoader {
    private static final URL[] classPath = URLExtensionClassLoader.getClassPath();

    public URLExtensionClassLoader() {
        this((ClassLoader)null);
    }

    URLExtensionClassLoader(ClassLoader classLoader) {
        super(classPath, classLoader);
    }

    static URL[] getClassPath() {
        int n;
        int n2 = 0;
        String string = System.getProperty("java.ext.dirs");
        if (string == null) {
            String string2 = System.getProperty("java.home", "");
            File file = new File(string2, "lib/ext");
            string = file.getPath();
            System.setProperty("java.ext.dirs", string);
        }
        int n3 = 0;
        int n4 = 0;
        int n5 = string.length();
        while (n3 < n5) {
            n = string.indexOf(File.pathSeparatorChar, n3);
            if (n == -1) {
                n = n5;
            }
            if (n - n3 > 0) {
                ++n4;
            }
            n3 = n + 1;
        }
        String[][] stringArray = new String[n4][];
        String[] stringArray2 = new String[n4];
        n4 = 0;
        n3 = 0;
        while (n3 < n5) {
            n = string.indexOf(File.pathSeparatorChar, n3);
            if (n == -1) {
                n = n5;
            }
            if (n - n3 > 0) {
                String string3 = string.substring(n3, n);
                File file = new File(string3);
                stringArray[n4] = file.list();
                if (stringArray[n4] != null) {
                    n2 += stringArray[n4].length;
                    stringArray2[n4++] = String.valueOf(file.getPath()) + File.separatorChar;
                }
            }
            n3 = n + 1;
        }
        URL[] uRLArray = new URL[n2];
        if (stringArray != null) {
            int n6 = 0;
            int n7 = 0;
            while (n7 < stringArray.length) {
                if (stringArray[n7] != null) {
                    int n8 = 0;
                    while (n8 < stringArray[n7].length) {
                        block22: {
                            boolean bl;
                            String string4;
                            String string5;
                            block21: {
                                string5 = stringArray[n7][n8];
                                string4 = null;
                                bl = false;
                                if (string5.length() > 4 && string5.substring(string5.length() - 4).equalsIgnoreCase(".jxe")) {
                                    try {
                                        Jxe jxe = Jxe.fromFile(new File(String.valueOf(stringArray2[n7]) + string5));
                                        if (jxe == null) break block21;
                                        uRLArray[n6] = new URL("jxe", jxe.getUuid(), -1, "/", new Handler(jxe));
                                        ++n6;
                                        break block22;
                                    }
                                    catch (IOException iOException) {
                                    }
                                    catch (JxeException jxeException) {
                                    }
                                    catch (UnsatisfiedLinkError unsatisfiedLinkError) {}
                                }
                            }
                            if (!bl) {
                                string4 = "file:" + stringArray2[n7] + string5;
                            }
                            try {
                                uRLArray[n6] = new URL(string4);
                                ++n6;
                            }
                            catch (MalformedURLException malformedURLException) {}
                        }
                        ++n8;
                    }
                }
                ++n7;
            }
            if (n6 < uRLArray.length) {
                URL[] uRLArray2 = new URL[n6];
                System.arraycopy((Object)uRLArray, 0, (Object)uRLArray2, 0, n6);
                uRLArray = uRLArray2;
            }
        }
        return uRLArray;
    }

    boolean addExitPermission() {
        return false;
    }
}

