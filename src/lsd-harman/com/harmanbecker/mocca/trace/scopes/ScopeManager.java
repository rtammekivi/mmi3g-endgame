/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.scopes;

import com.harmanbecker.mocca.trace.common.SlogCapable;
import com.harmanbecker.mocca.trace.scopes.ScopeDefinition;
import java.io.BufferedReader;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.HashMap;

public class ScopeManager
extends SlogCapable {
    private final ArrayList mScopeList;
    private final HashMap mScopesByName;
    private final String mProcessName;
    private boolean mProcessSilent;
    private final int mProcessID;
    private static final String MAGIC_STRING = "scopes";
    private static final String J9MAGIC_STRING = "j9_hb_tracescopes";
    private static final int VERSION = 1;

    public ScopeManager(int n, String string) {
        this.mProcessID = n;
        this.mProcessName = string;
        this.mScopeList = new ArrayList();
        this.mScopesByName = new HashMap();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getScopeCount() {
        synchronized (this.mScopeList) {
            return this.mScopeList.size();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ScopeDefinition[] getScopes() {
        synchronized (this.mScopeList) {
            return (ScopeDefinition[])this.mScopeList.toArray(new ScopeDefinition[this.mScopeList.size()]);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int addScopeDefinition(ScopeDefinition scopeDefinition) {
        synchronized (this.mScopeList) {
            if (this.mScopesByName.containsKey(scopeDefinition.getName())) {
                ScopeDefinition scopeDefinition2 = (ScopeDefinition)this.mScopesByName.get(scopeDefinition.getName());
                if (scopeDefinition2 != null) {
                    return scopeDefinition2.getId();
                }
                this.mScopesByName.remove(scopeDefinition.getName());
            }
            int n = this.mScopeList.size();
            scopeDefinition.setId(n);
            this.mScopeList.add(n, scopeDefinition);
            this.mScopesByName.put(scopeDefinition.getName(), scopeDefinition);
            return n;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ScopeDefinition getScopeDefinition(String string) {
        synchronized (this.mScopeList) {
            return (ScopeDefinition)this.mScopesByName.get(string);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ScopeDefinition getScopeDefinition(int n) {
        synchronized (this.mScopeList) {
            return (ScopeDefinition)this.mScopeList.get(n);
        }
    }

    public String getProcessName() {
        return this.mProcessName;
    }

    public boolean isProcessSilent() {
        return this.mProcessSilent;
    }

    public void setProcessSilent(boolean bl) {
        this.mProcessSilent = bl;
    }

    public int getProcessID() {
        return this.mProcessID;
    }

    public boolean storeBinaryPersistence(OutputStream outputStream) {
        if (outputStream == null) {
            System.err.println(">>JTRace: error storing scopes, output stream is null");
            return false;
        }
        ScopeDefinition[] scopeDefinitionArray = this.getScopes();
        DataOutputStream dataOutputStream = new DataOutputStream(outputStream);
        int n = scopeDefinitionArray.length;
        try {
            dataOutputStream.writeUTF(MAGIC_STRING);
            dataOutputStream.writeInt(1);
            dataOutputStream.writeBoolean(this.mProcessSilent);
            dataOutputStream.writeInt(n);
            ScopeDefinition scopeDefinition = null;
            for (int i = 0; i < n; ++i) {
                scopeDefinition = scopeDefinitionArray[i];
                if (scopeDefinition != null) {
                    dataOutputStream.writeByte(scopeDefinition.getMessageFilter());
                    dataOutputStream.writeByte(scopeDefinition.getMediaFilter());
                    dataOutputStream.writeByte(0);
                    dataOutputStream.writeUTF(scopeDefinition.getName());
                }
            }
        }
        catch (IOException iOException) {
            this.warn("Java-Tracer: error storing scopes :", iOException);
            return false;
        }
        return true;
    }

    public int loadBinaryPersistence(InputStream inputStream) {
        if (inputStream == null) {
            this.error("Java-Tracer error loading scopes, input stream is null", null);
            return -1;
        }
        DataInputStream dataInputStream = new DataInputStream(inputStream);
        int n = 0;
        try {
            String string = dataInputStream.readUTF();
            int n2 = dataInputStream.readInt();
            if (!string.equals(MAGIC_STRING)) {
                this.warn("Java-Tracer.loadBinaryPersistence: persistent scopes file MAGIC is wrong", null);
                return -1;
            }
            if (n2 != 1) {
                this.warn("Java-Tracer.loadBinaryPersistence: persistent scopes file version is wrong (expected:1/actual:" + n2 + ")", null);
                return -1;
            }
            this.mProcessSilent = dataInputStream.readBoolean();
            n = dataInputStream.readInt();
            ScopeDefinition scopeDefinition = null;
            byte by = 0;
            byte by2 = 0;
            String string2 = null;
            int n3 = 0;
            for (int i = 0; i < n; ++i) {
                by = dataInputStream.readByte();
                by2 = dataInputStream.readByte();
                dataInputStream.readByte();
                string2 = dataInputStream.readUTF();
                n3 = this.mScopeList.size();
                if (i >= n3) {
                    scopeDefinition = new ScopeDefinition(string2, by, by2);
                    scopeDefinition.setId(i);
                    this.mScopeList.add(i, scopeDefinition);
                    this.mScopesByName.put(scopeDefinition.getName(), scopeDefinition);
                    continue;
                }
                scopeDefinition = (ScopeDefinition)this.mScopeList.get(i);
                if (scopeDefinition == null) continue;
                scopeDefinition.setMessageFilter(by);
                scopeDefinition.setMediaFilter(by2);
                scopeDefinition.setName(string2);
            }
        }
        catch (IOException iOException) {
            this.warn("Java-Tracer: error loading scopes :", iOException);
            return -1;
        }
        return n;
    }

    public int loadTextualPersistence(InputStream inputStream) {
        if (inputStream == null) {
            System.err.println("Java-Tracer error loading Textscopes, input stream is null");
            this.error("Java-Tracer error loading Textscopes, input stream is null", null);
            return -1;
        }
        BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(inputStream));
        try {
            String string = bufferedReader.readLine();
            if (!string.startsWith(J9MAGIC_STRING)) {
                this.warn("Java-Tracer.loadTextualPersistence: persistent scopes file MAGIC is wrong", null);
                System.err.println("Java-Tracer.loadTextualPersistence: persistent scopes file MAGIC is wrong");
                return -1;
            }
            ScopeDefinition scopeDefinition = null;
            byte by = 0;
            byte by2 = 0;
            String string2 = null;
            int n = 0;
            String string3 = null;
            String[] stringArray;
            int n2 = 0;
            while ((string3 = bufferedReader.readLine()) != null) {
                if (!(string3.startsWith("#") || string3.startsWith("*") || (stringArray = this.splitBlank(string3)).length != 3)) {
                    string2 = stringArray[0];
                    by = Integer.valueOf(stringArray[1], 16).byteValue();
                    by2 = Integer.valueOf(stringArray[2], 16).byteValue();
                    n = this.mScopeList.size();
                    if (n2 >= n) {
                        scopeDefinition = new ScopeDefinition(string2, by, by2);
                        scopeDefinition.setId(n2);
                        this.mScopeList.add(n2, scopeDefinition);
                        this.mScopesByName.put(scopeDefinition.getName(), scopeDefinition);
                    } else {
                        scopeDefinition = (ScopeDefinition)this.mScopeList.get(n2);
                        if (scopeDefinition == null) continue;
                        scopeDefinition.setMessageFilter(by);
                        scopeDefinition.setMediaFilter(by2);
                        scopeDefinition.setName(string2);
                    }
                    ++n2;
                }
            }
            return n2;
        }
        catch (IOException iOException) {
            this.warn("Java-Tracer: error loading scopes :", iOException);
            return -1;
        }
    }

    public String[] splitBlank(String string) throws IOException {
        int n = 50;
        String[] stringArray = new String[n];
        string = string.trim();
        stringArray[0] = "";
        String string2 = string;
        int n2 = 1;
        int n3 = 0;
        for (int n4 = 0; n2 < n; ) {
            string2 = string2.substring(stringArray[n4].length(), string2.length()).trim();
            for (n3 = 0; string2.charAt(n3) != ' ' && string2.charAt(n3) != '\t' && n3 < string2.length() - 1; ++n3) {
            }
            if (n3 + 1 >= string2.length()) {
                stringArray[n2 - 1] = string2;
                break;
            }
            stringArray[n2 - 1] = string2.substring(0, n3);
            n4 = n2++ - 1;
        }
        String[] stringArray2 = new String[n2];
        System.arraycopy((Object)stringArray, 0, (Object)stringArray2, 0, n2);
        return stringArray2;
    }
}

