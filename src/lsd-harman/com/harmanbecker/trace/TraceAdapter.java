/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.trace;

import com.harmanbecker.mocca.trace.commands.FlashScopes;
import com.harmanbecker.mocca.trace.commands.GetProcessInfo;
import com.harmanbecker.mocca.trace.commands.GetScopeList;
import com.harmanbecker.mocca.trace.commands.SetScopeFilter;
import com.harmanbecker.mocca.trace.commands.SetScopeFilterRange;
import com.harmanbecker.mocca.trace.commands.SetSilentMode;
import com.harmanbecker.mocca.trace.common.Configuration;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.common.MessageCreator;
import com.harmanbecker.mocca.trace.common.SlogCapable;
import com.harmanbecker.mocca.trace.common.SystemUtil;
import com.harmanbecker.mocca.trace.common.TraceCommandReader;
import com.harmanbecker.mocca.trace.common.TraceServerConnection;
import com.harmanbecker.mocca.trace.scopes.BinaryPersistence;
import com.harmanbecker.mocca.trace.scopes.ScopeDefinition;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import com.harmanbecker.mocca.trace.scopes.TextualPersistence;
import com.harmanbecker.trace.IConfigurationListener;
import com.harmanbecker.trace.IConfigurationProvider;
import com.harmanbecker.trace.ITraceAdapter;

class TraceAdapter
extends SlogCapable
implements ITraceAdapter,
IConfigurationProvider {
    private final IMessageCreator msgCreator;
    private final ScopeManager scopeMgr;
    private final TraceServerConnection srv;
    private Thread worker;
    private boolean connected;
    private BinaryPersistence binary;
    private TextualPersistence textual;
    private static TraceAdapter instance;
    private static Object guard;
    private static final String noTraceProp = "notrace";
    private static boolean notrace;
    IConfigurationProvider config;

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static TraceAdapter getInstance() {
        synchronized (guard) {
            if (instance == null) {
                instance = new TraceAdapter();
                instance.connect();
            }
        }
        return instance;
    }

    private TraceAdapter() {
        String string = System.getProperty(noTraceProp);
        if (string != null) {
            notrace = true;
            this.msgCreator = null;
            this.scopeMgr = null;
            this.srv = null;
            this.binary = null;
            this.textual = null;
            this.config = null;
            return;
        }
        int n = SystemUtil.getProcessId();
        this.msgCreator = new MessageCreator(n);
        this.scopeMgr = new ScopeManager(n, "j9");
        this.srv = new TraceServerConnection(this.scopeMgr);
        this.textual = new TextualPersistence();
        this.binary = new BinaryPersistence(this.scopeMgr.getProcessName());
        this.config = new Configuration();
    }

    private void loadScopes() {
        int n = this.textual.loadPersistence(this.scopeMgr);
        int n2 = n >= 0 ? 257 : 259;
        this.msgCreator.createLogMessage((byte)64, n2, null).send(this.srv.getOutputStream());
        this.info("Java-Tracer: loaded scopes from textual persistence: " + n);
        n = this.binary.loadPersistence(this.scopeMgr);
        n2 = n >= 0 ? 257 : 259;
        this.msgCreator.createLogMessage((byte)64, n2, null).send(this.srv.getOutputStream());
        this.info("Java-Tracer: loaded scopes from binary persistence: " + n);
    }

    private boolean connect() {
        if (notrace) {
            return false;
        }
        try {
            this.info("Java-Tracer: connecting");
            this.srv.connect();
            this.info("Java-Tracer: connected");
            this.loadScopes();
        }
        catch (Exception exception) {
            this.error("Java-Tracer: cannot connect ", exception);
            return false;
        }
        TraceCommandReader traceCommandReader = new TraceCommandReader(this.srv.getInputStream(), this.srv.getOutputStream());
        traceCommandReader.addCommandHandler((byte)1, new GetProcessInfo(this.msgCreator, this.scopeMgr));
        traceCommandReader.addCommandHandler((byte)2, new GetScopeList(this.msgCreator, this.scopeMgr));
        traceCommandReader.addCommandHandler((byte)3, new SetScopeFilter(this.msgCreator, this.scopeMgr, this.config));
        traceCommandReader.addCommandHandler((byte)11, new SetScopeFilterRange(this.msgCreator, this.scopeMgr, this.config));
        traceCommandReader.addCommandHandler((byte)4, new SetSilentMode(this.scopeMgr, this.config));
        traceCommandReader.addCommandHandler((byte)13, new FlashScopes(this.msgCreator, this.scopeMgr));
        this.worker = new Thread(traceCommandReader);
        this.worker.setDaemon(true);
        this.worker.setName("TraceAdapter");
        this.worker.start();
        this.connected = true;
        return true;
    }

    public void disconnect() {
        if (notrace) {
            return;
        }
        this.connected = false;
        this.worker.interrupt();
    }

    public void trace(byte by, String string, String string2) {
        if (!this.connected) {
            return;
        }
        ScopeDefinition scopeDefinition = this.scopeMgr.getScopeDefinition(string);
        int n = 0;
        if (scopeDefinition == null) {
            scopeDefinition = new ScopeDefinition(string);
            n = this.scopeMgr.addScopeDefinition(scopeDefinition);
            this.sendScopeCreated(scopeDefinition);
        } else {
            n = scopeDefinition.getId();
        }
        if (!this.scopeMgr.isProcessSilent() && 0 != (scopeDefinition.getMessageFilter() & by)) {
            this.sendMessage(string2, by, n, scopeDefinition.getMediaFilter());
        }
    }

    private void sendMessage(String string, byte by, int n, byte by2) {
        if ((by2 & 8) != 0) {
            this.sendToConsole(string, by);
        }
        if ((by2 & 4) != 0) {
            this.sendToSlogger(string, by);
        }
        this.msgCreator.createDebugMessage(string, by, n).send(this.srv.getOutputStream());
    }

    private void sendToSlogger(String string, byte by) {
        switch (by) {
            case 64: {
                this.info(string);
                break;
            }
            case 2: {
                this.error(string, null);
                break;
            }
            case 32: {
                this.warn(string, null);
            }
        }
    }

    private void sendToConsole(String string, byte by) {
        if (by == 64) {
            System.out.println(string);
        } else {
            System.err.println(string);
        }
    }

    public boolean addConfigListener(IConfigurationListener iConfigurationListener) {
        boolean bl = this.config.addConfigListener(iConfigurationListener);
        if (bl) {
            iConfigurationListener.processConfigChanged(this.scopeMgr.isProcessSilent());
            ScopeDefinition[] scopeDefinitionArray = this.scopeMgr.getScopes();
            for (int i = 0; i < scopeDefinitionArray.length; ++i) {
                iConfigurationListener.scopeConfigChanged(scopeDefinitionArray[i].getName(), scopeDefinitionArray[i].getMessageFilter() & 0xFF);
            }
        }
        return bl;
    }

    public boolean removeConfigListener(IConfigurationListener iConfigurationListener) {
        return this.config.removeConfigListener(iConfigurationListener);
    }

    public void updateConfig(boolean bl) {
        this.config.updateConfig(bl);
    }

    public void updateConfig(String string, int n) {
        this.config.updateConfig(string, n);
    }

    public void announceScope(String string) {
        if (!this.connected) {
            return;
        }
        ScopeDefinition scopeDefinition = this.scopeMgr.getScopeDefinition(string);
        if (scopeDefinition != null) {
            return;
        }
        scopeDefinition = new ScopeDefinition(string);
        this.scopeMgr.addScopeDefinition(scopeDefinition);
        this.sendScopeCreated(scopeDefinition);
    }

    private void sendScopeCreated(ScopeDefinition scopeDefinition) {
        this.msgCreator.createScopeInfo((byte)1, scopeDefinition.getId(), scopeDefinition.getName(), scopeDefinition.getMessageFilter(), scopeDefinition.getMediaFilter()).send(this.srv.getOutputStream());
    }

    static {
        guard = new Object();
    }
}

