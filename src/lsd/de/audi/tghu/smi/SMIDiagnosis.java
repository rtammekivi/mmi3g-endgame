/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.smi.SMI;
import de.audi.tghu.smi.StateMachine;
import java.util.ArrayList;
import java.util.NoSuchElementException;
import java.util.StringTokenizer;

public class SMIDiagnosis
implements SwDiagnosisGateway {
    private static final String KEY_HMI_SERVICE_REGISTERED = "HMIServiceRegistered";
    private static final String KEY_MAX_STATEMACHINES = "maxStateMachines";
    private static final String KEY_REGISTERED_STATEMACHINES = "registeredStateMachines";
    private static final String SM_KEY_PFX = "SM-";
    private static final String SM_KEY_SFX_TERMINAL_ID = "_terminalID";
    private static final String SM_KEY_SFX_SM_NAME = "_smName";
    private static final String SM_KEY_SFX_SM_INITIALISED = "_initialised";
    private static final String SM_KEY_SFX_SM_STARTED = "_started";
    private static final String SM_KEY_SFX_SM_ACTIVE_SCREEN_STATE = "_activeScreenState";
    public static final String CMD_PROCESS_EVENT = "processEvent";
    public static final String[] smiCmds = new String[]{"processEvent"};
    private ArrayList keyList;
    private String[] keys;
    private boolean[] smRegistered;
    private SMI smi;

    public SMIDiagnosis(SMI sMI) {
        this.smi = sMI;
        this.keyList = new ArrayList(32);
        this.keyList.add(KEY_HMI_SERVICE_REGISTERED);
        this.keyList.add(KEY_MAX_STATEMACHINES);
        this.keyList.add(KEY_REGISTERED_STATEMACHINES);
        this.keys = new String[this.keyList.size()];
        this.keys = (String[])(Object)this.keyList.toArray(this.keys);
        this.smRegistered = new boolean[4];
        for (int i = 0; i < this.smRegistered.length; ++i) {
            this.smRegistered[i] = false;
        }
    }

    public int getId() {
        return 103;
    }

    public String getName() {
        return "FwSMI";
    }

    public String[] getKeys() {
        boolean bl = false;
        for (int i = 0; i < this.smRegistered.length; ++i) {
            if (!(this.smi.getSM(i) != null == this.smRegistered[i])) {
                this.smRegistered[i] = this.smi.getSM(i) != null;
                bl = true;
                this.keyList.add(SM_KEY_PFX + i + SM_KEY_SFX_SM_NAME);
                this.keyList.add(SM_KEY_PFX + i + SM_KEY_SFX_SM_INITIALISED);
                this.keyList.add(SM_KEY_PFX + i + SM_KEY_SFX_SM_STARTED);
                this.keyList.add(SM_KEY_PFX + i + SM_KEY_SFX_SM_ACTIVE_SCREEN_STATE);
            }
        }
        if (bl) {
            if (this.keys == null || this.keys.length != this.keyList.size()) {
                this.keys = new String[this.keyList.size()];
            }
            this.keys = (String[])(Object)this.keyList.toArray(this.keys);
        }
        return this.keys;
    }

    public Object getValue(String string) {
        if (string.equals(KEY_HMI_SERVICE_REGISTERED)) {
            return new Boolean(this.smi.hasHMIService());
        }
        if (string.equals(KEY_MAX_STATEMACHINES)) {
            return new Integer(4);
        }
        if (string.equals(KEY_REGISTERED_STATEMACHINES)) {
            ArrayList arrayList = new ArrayList(4);
            String string2;
            StateMachine stateMachine;
            for (int i = 0; i < 4; ++i) {
                stateMachine = this.smi.getSM(i);
                if (stateMachine == null) {
                    arrayList.add("-");
                    continue;
                }
                string2 = stateMachine.getTerminalName();
                if (string2 == null) {
                    arrayList.add(SM_KEY_PFX + i);
                    continue;
                }
                arrayList.add(string2);
            }
            return arrayList;
        }
        if (string.startsWith(SM_KEY_PFX)) {
            int n;
            try {
                n = Integer.parseInt(string.substring(SM_KEY_PFX.length(), string.indexOf("_")));
            }
            catch (IndexOutOfBoundsException indexOutOfBoundsException) {
                return null;
            }
            catch (NumberFormatException numberFormatException) {
                return null;
            }
            try {
                if (string.endsWith(SM_KEY_SFX_TERMINAL_ID)) {
                    return new Integer(this.smi.getSM(n).getTerminalID());
                }
                if (string.endsWith(SM_KEY_SFX_SM_NAME)) {
                    return this.smi.getSM(n).getTerminalName();
                }
                if (string.endsWith(SM_KEY_SFX_SM_INITIALISED)) {
                    return new Boolean(this.smi.getSM(n).isInitialised());
                }
                if (string.endsWith(SM_KEY_SFX_SM_STARTED)) {
                    return new Boolean(this.smi.getSM(n).isStarted());
                }
                if (string.endsWith(SM_KEY_SFX_SM_ACTIVE_SCREEN_STATE)) {
                    return new Integer(this.smi.getSM(n).getActiveScreenState());
                }
            }
            catch (NullPointerException nullPointerException) {
                return null;
            }
        }
        return null;
    }

    public String[] getCommands() {
        return smiCmds;
    }

    public int processCommand(final String s, final Object o) {
        if (s.equalsIgnoreCase("processEvent")) {
            StringTokenizer stringTokenizer;
            try {
                stringTokenizer = new StringTokenizer((String)o);
            }
            catch (final ClassCastException ex) {
                return -3;
            }
            String nextToken;
            String nextToken2;
            try {
                nextToken = stringTokenizer.nextToken();
                nextToken2 = stringTokenizer.nextToken();
            }
            catch (final NoSuchElementException ex2) {
                return -3;
            }
            int int1;
            int int2;
            try {
                int1 = Integer.parseInt(nextToken);
                int2 = Integer.parseInt(nextToken2);
            }
            catch (final NumberFormatException ex3) {
                return -3;
            }
            Framework.getHMIService().fireSMEvent(int1, int2);
            return 0;
        }
        return -10;
    }
}

