/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.extension.mmecli;

import de.audi.tghu.dsitrace.extension.mmecli.ExecException;
import de.audi.tghu.dsitrace.extension.mmecli.ExecuteStreamHandler;
import de.audi.tghu.dsitrace.extension.mmecli.ProcessDestroyer;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.IOException;

public class Execute {
    public static final int INVALID = Integer.MAX_VALUE;
    private String[] cmdl = null;
    private String[] env = null;
    private int exitValue = Integer.MAX_VALUE;
    private ExecuteStreamHandler streamHandler;
    private File workingDirectory = null;
    private boolean newEnvironment = false;
    private static String currentWorkingDirectory = System.getProperty("user.dir");
    private static ProcessDestroyer processDestroyer = new ProcessDestroyer();

    public Execute(ExecuteStreamHandler executeStreamHandler) {
        this.setStreamHandler(executeStreamHandler);
    }

    public void setWorkingDirectory(File file) {
        if (file == null || file.getAbsolutePath().equals(currentWorkingDirectory)) {
            this.workingDirectory = null;
        }
        else {
            this.workingDirectory = file;
        }
    }

    public void setStreamHandler(ExecuteStreamHandler executeStreamHandler) {
        this.streamHandler = executeStreamHandler;
    }

    public boolean killedProcess() {
        return false;
    }

    private static Process launch(String[] stringArray, String[] stringArray2, File file) throws IOException {
        if (file != null && !file.exists()) {
            throw new ExecException(file + " doesn't exist.");
        }
        return Runtime.getRuntime().exec(stringArray, stringArray2, file);
    }

    public int execute() throws IOException {
        if (this.workingDirectory != null && !this.workingDirectory.exists()) {
            throw new ExecException(this.workingDirectory + " doesn't exist.");
        }
        Process process = Execute.launch(this.getCommandline(), this.getEnvironment(), this.workingDirectory);
        try {
            this.streamHandler.setProcessOutputStream(process.getInputStream());
            this.streamHandler.setProcessErrorStream(process.getErrorStream());
        }
        catch (IOException iOException) {
            process.destroy();
            throw iOException;
        }
        this.streamHandler.start();
        try {
            processDestroyer.add(process);
            this.waitFor(process);
            this.streamHandler.stop();
            Execute.closeStreams(process);
            return this.getExitValue();
        }
        catch (ThreadDeath threadDeath) {
            process.destroy();
            throw threadDeath;
        }
        finally {
            processDestroyer.remove(process);
        }
    }

    public String[] getCommandline() {
        return this.cmdl;
    }

    public void setCommandline(String[] stringArray) {
        this.cmdl = stringArray;
    }

    public void setNewenvironment(boolean bl) {
        this.newEnvironment = bl;
    }

    public String[] getEnvironment() {
        if (this.env == null || this.newEnvironment) {
            return this.env;
        }
        return this.env;
    }

    public void setEnvironment(String[] stringArray) {
        this.env = stringArray;
    }

    protected void waitFor(Process process) {
        try {
            process.waitFor();
            this.setExitValue(process.exitValue());
        }
        catch (InterruptedException interruptedException) {
            process.destroy();
        }
    }

    protected void setExitValue(int n) {
        this.exitValue = n;
    }

    public int getExitValue() {
        return this.exitValue;
    }

    public static void closeStreams(Process process) {
        try {
            process.getInputStream().close();
        }
        catch (IOException iOException) {
            // empty catch block
        }
        try {
            process.getOutputStream().close();
        }
        catch (IOException iOException) {
            // empty catch block
        }
        try {
            process.getErrorStream().close();
        }
        catch (IOException iOException) {
            // empty catch block
        }
    }

    public static String toString(ByteArrayOutputStream byteArrayOutputStream) {
        return byteArrayOutputStream.toString();
    }

    public static boolean isFailure(int n) {
        return n != 0;
    }

    public Process spawn() throws IOException {
        if (this.workingDirectory != null && !this.workingDirectory.exists()) {
            throw new ExecException(this.workingDirectory + " doesn't exist.");
        }
        Process process = Execute.launch(this.getCommandline(), this.getEnvironment(), this.workingDirectory);
        try {
            Thread.sleep(1000L);
        }
        catch (InterruptedException interruptedException) {
            // empty catch block
        }
        try {
            this.streamHandler.setProcessOutputStream(process.getInputStream());
            this.streamHandler.setProcessErrorStream(process.getErrorStream());
        }
        catch (IOException iOException) {
            process.destroy();
            throw iOException;
        }
        processDestroyer.add(process);
        this.streamHandler.start();
        return process;
    }
}

