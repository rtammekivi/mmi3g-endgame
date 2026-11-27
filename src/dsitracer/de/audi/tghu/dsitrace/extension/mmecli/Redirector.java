/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.extension.mmecli;

import de.audi.tghu.dsitrace.extension.mmecli.ExecException;
import de.audi.tghu.dsitrace.extension.mmecli.ExecTask;
import de.audi.tghu.dsitrace.extension.mmecli.ExecuteStreamHandler;
import de.audi.tghu.dsitrace.extension.mmecli.IMessageLineHandler;
import de.audi.tghu.dsitrace.extension.mmecli.PumpStreamHandler;
import java.io.IOException;

public class Redirector {
    private IMessageLineHandler outputStream = null;
    private IMessageLineHandler errorStream = null;
    private ExecTask owner;

    public Redirector(ExecTask execTask) {
        this.owner = execTask;
    }

    public synchronized void createStreams() {
        this.outputStream = this.owner.getMessageLineHandlerFactory().createHandler(3);
        this.errorStream = this.owner.getMessageLineHandlerFactory().createHandler(1);
    }

    public synchronized ExecuteStreamHandler createHandler() throws ExecException {
        this.createStreams();
        return new PumpStreamHandler(this.outputStream, this.errorStream);
    }

    public synchronized IMessageLineHandler getOutputStream() {
        return this.outputStream;
    }

    public synchronized IMessageLineHandler getErrorStream() {
        return this.errorStream;
    }

    public synchronized void complete() throws IOException {
        System.out.flush();
        System.err.flush();
        this.outputStream.handleFlush();
        this.errorStream.handleFlush();
        this.outputStream = null;
        this.errorStream = null;
    }
}

