/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.extension.mmecli;

import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.extension.mmecli.Commandline;
import de.audi.tghu.dsitrace.extension.mmecli.ExecException;
import de.audi.tghu.dsitrace.extension.mmecli.Execute;
import de.audi.tghu.dsitrace.extension.mmecli.ExecuteStreamHandler;
import de.audi.tghu.dsitrace.extension.mmecli.IMessageLineHandlerFactory;
import de.audi.tghu.dsitrace.extension.mmecli.Redirector;
import java.io.File;
import java.io.IOException;

public class ExecTask {
    public static final int MSG_ERR = 0;
    public static final int MSG_WARN = 1;
    public static final int MSG_INFO = 2;
    public static final int MSG_VERBOSE = 3;
    public static final int MSG_DEBUG = 4;
    private File dir;
    protected Redirector redirector = new Redirector(this);
    protected Commandline cmdl = new Commandline();
    protected boolean failOnError = false;
    private boolean spawn = false;
    private String executable;
    private IMessageLineHandlerFactory factory;

    public void setDir(File file) {
        this.dir = file;
    }

    public void setExecutable(String string) {
        this.executable = string;
        this.cmdl.setExecutable(string);
    }

    public void addArguments(String[] stringArray) {
        for (int i = 0; i < stringArray.length; ++i) {
            this.cmdl.createArgument().setValue(stringArray[i]);
        }
    }

    protected void checkConfiguration() throws ExecException {
        if (this.cmdl.getExecutable() == null) {
            throw new ExecException("no executable specified");
        }
        if (this.dir != null && !this.dir.exists()) {
            throw new ExecException("The directory you specified does not exist");
        }
        if (this.dir != null && !this.dir.isDirectory()) {
            throw new ExecException("The directory you specified is not a directory");
        }
        this.setupRedirector();
    }

    protected void setupRedirector() {
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void execute() throws ExecException {
        File file = this.dir;
        this.cmdl.setExecutable(this.executable);
        this.checkConfiguration();
        try {
            this.runExec(this.prepareExec());
        }
        finally {
            this.dir = file;
        }
    }

    protected void runExec(Execute execute) throws ExecException {
        this.log(this.cmdl.describeCommand(), 3);
        execute.setCommandline(this.cmdl.getCommandline());
        try {
            this.runExecute(execute);
        }
        catch (IOException iOException) {
            throw new ExecException("Execute failed: " + iOException.toString(), iOException);
        }
        finally {
            this.logFlush();
        }
    }

    protected final void runExecute(Execute execute) throws IOException {
        int n = -1;
        if (!this.spawn) {
            n = execute.execute();
            if (execute.killedProcess()) {
                String string = "Timeout: killed the sub-process";
                if (this.failOnError) {
                    throw new ExecException(string);
                }
                this.log(string, 1);
            }
            this.redirector.complete();
            if (Execute.isFailure(n)) {
                if (this.failOnError) {
                    throw new ExecException("Process returned: " + n);
                }
                this.log("Result: " + n, 0);
            }
        } else {
            Process process = execute.spawn();
            this.log("spawned process " + process.toString(), 3);
        }
    }

    protected void logFlush() {
    }

    protected Execute prepareExec() throws ExecException {
        if (this.dir == null) {
            this.dir = new File(".");
        }
        Execute execute = new Execute(this.createHandler());
        execute.setWorkingDirectory(this.dir);
        execute.setNewenvironment(true);
        return execute;
    }

    protected ExecuteStreamHandler createHandler() throws ExecException {
        return this.redirector.createHandler();
    }

    public void log(String string) {
        this.log(string, 2);
    }

    public void log(String string, int n) {
        if (n < 2) {
            TraceServerLog.error(string);
        } else {
            TraceServerLog.debug(string);
        }
    }

    public void setSpawn(boolean bl) {
        this.spawn = bl;
    }

    public void setMessageLineHandlerFactory(IMessageLineHandlerFactory iMessageLineHandlerFactory) {
        this.factory = iMessageLineHandlerFactory;
    }

    IMessageLineHandlerFactory getMessageLineHandlerFactory() {
        return this.factory;
    }
}

