// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.eis;

import de.audi.tghu.development.model.TLVDecoder;
import de.audi.tghu.development.model.TLVEncoder;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import de.audi.tghu.development.model.ScreenElementModel;
import java.io.IOException;
import java.io.File;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.model.DecoderConsumer;
import de.audi.tghu.development.eis.EISException;
import de.audi.tghu.development.eis.EngineeringInfoService;

public class SystemAccessor implements DecoderConsumer
{
    private EngineeringInfoService.CallbackHandler callbackHandler;
    private static final int NAMESPACE_SYSTEM = 1;
    private static final int SYSTEM_FREEMEMORY = 1;
    private static final int SYSTEM_TOTALMEMORY = 2;
    private static final int SYSTEM_GC = 3;
    private static final int SYSTEM_SHELLEXEC = 256;
    private static final long SYSTEM_DECODERTEST = 512L;
    
    public SystemAccessor(final EngineeringInfoService.CallbackHandler callbackHandler) {
        this.callbackHandler = callbackHandler;
    }
    
    private void getFreeMemory() {
        int n = (int)Runtime.getRuntime().freeMemory();
        this.callbackHandler.updateInt(1, 1, 1L, n);
    }
    
    private void getTotalMemory() {
        int n = (int)Runtime.getRuntime().totalMemory();
        this.callbackHandler.updateInt(1, 1, 2L, n);
    }
    
    private void runGC() {
        Runtime.getRuntime().gc();
    }
    
    private int execScript(final String s) {
        final String[] scriptName = new String[1];
        scriptName[0] = s;
        boolean b = false;
        if (System.getProperty("os.name").indexOf("QNX") != -1) {
            b = true;
        }
        LogMan.log("exec script " + s);
        final int[] result = new int[1];
        if (b) {
            try {
                LogMan.log("delete old fifo");
                Process process;
                (process = Runtime.getRuntime().exec("rm script.fifo", null, new File("/scripts"))).waitFor();
            }
            catch (final IOException ex) {
                ex.printStackTrace();
            }
            catch (final InterruptedException ex2) {
                ex2.printStackTrace();
            }
            try {
                LogMan.log("create new fifo");
                Process process;
                (process = Runtime.getRuntime().exec("mkfifo script.fifo", null, new File("/scripts"))).waitFor();
            }
            catch (final IOException ex3) {
                ex3.printStackTrace();
            }
            catch (final InterruptedException ex4) {
                ex4.printStackTrace();
            }
            Thread thread;
            (thread = new Thread() {
                public void run() {
                    try {
                        File file;
                        if ((file = new File(scriptName[0])).exists()) {
                            final String[] cmd = { "/bin/ksh", "-c", scriptName[0] + " >/scripts/script.fifo" };
                            final Process process = Runtime.getRuntime().exec(cmd);
                            result[0] = process.waitFor();
                            SystemAccessor.this.callbackHandler.updateInt(1, 1, 256L, 1);
                        }
                        else {
                            final String[] cmd = { "/bin/ksh", "-c", "echo \"Script not found!\" >/scripts/script.fifo" };
                            Runtime.getRuntime().exec(cmd);
                        }
                    }
                    catch (final IOException ex) {
                        ex.printStackTrace();
                    }
                    catch (final InterruptedException ex2) {
                        ex2.printStackTrace();
                    }
                }
            }).start();
        }
        else {
            Thread thread;
            (thread = new Thread() {
                public void run() {
                    try {
                        final String[] cmd = { "cmd", "/c", scriptName[0] + " >C:/output.txt" };
                        final Process process = Runtime.getRuntime().exec(cmd);
                        result[0] = process.waitFor();
                        SystemAccessor.this.callbackHandler.updateInt(1, 1, 256L, 1);
                    }
                    catch (final IOException ex) {
                        ex.printStackTrace();
                    }
                    catch (final InterruptedException ex2) {
                        ex2.printStackTrace();
                    }
                }
            }).start();
        }
        return result[0];
    }
    
    private void pollInt(final int n, final long n2) {
        if (n != 1) {
            this.callbackHandler.handleError(1, n, n2, "SystemAccessor.pollInt(): invalid namespace specified.");
            return;
        }
        if (n2 == 1L) {
            this.getFreeMemory();
        }
        else if (n2 == 2L) {
            this.getTotalMemory();
        }
        else {
            this.callbackHandler.handleError(1, n, n2, "SystemAccessor.pollInt(): undefined integer ns=" + n + ", key=" + n2);
        }
    }
    
    private void pollString(final int n, final long n2) {
        if (n != 1) {
            this.callbackHandler.handleError(1, n, n2, "SystemAccessor.pollString(): invalid namespace specified.");
            return;
        }
        this.callbackHandler.handleError(1, n, n2, "SystemAccessor.pollString(): undefined string ns=" + n + ", key=" + n2);
    }
    
    public void pollModel(final ScreenElementModel screenElementModel) throws EISException {
        final int dataType = screenElementModel.getDataType();
        final int namespace = screenElementModel.getNamespace();
        final long[] keys = screenElementModel.getKeys();
        for (int i = 0; i < keys.length; ++i) {
            switch (dataType) {
                case 0: {
                    this.pollInt(namespace, keys[i]);
                    break;
                }
                case 3: {
                    this.pollString(namespace, keys[i]);
                    break;
                }
                default: {
                    throw new EISException(1, namespace, keys[i], "SystemAccessor.pollModel(): invalid data type " + dataType);
                }
            }
        }
    }
    
    public void storeInt(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        if (n != 1) {
            this.callbackHandler.handleError(1, n, l, "SystemAccessor.storeInt(): invalid namespace specified.");
            return;
        }
    }
    
    public void storeString(final int n, final long n2, final String s) throws DSINonFatalException, DSIFatalException {
        if (n != 1) {
            this.callbackHandler.handleError(1, n, n2, "SystemAccessor.storeString(): invalid namespace specified.");
            return;
        }
        if (n2 == 3L) {
            this.runGC();
        }
        else if (n2 == 256L) {
            final int execScript = this.execScript(s);
            if (execScript != 0) {
                this.callbackHandler.handleError(1, n, n2, "SystemAccessor.shellExec() returned with error code " + execScript);
            }
        }
        if (n2 == 512L) {
            final DecoderConsumer consumer = this;
            new Thread() {

                public void run() {
                    final byte[][] array = new byte[50][];
                    for (int i = 0; i < 50; ++i) {
                        final TLVEncoder tlvEncoder = new TLVEncoder();
                        for (int j = 0; j < 20; ++j) {
                            tlvEncoder.encodeString(j + "11" + j);
                        }
                        array[i] = tlvEncoder.getResult();
                        tlvEncoder.terminate();
                    }
                    while (true) {
                        for (int k = 0; k < 50; ++k) {
                            TLVDecoder tlvDecoder;
                            (tlvDecoder = new TLVDecoder(array[k], consumer)).decode();
                        }
                        try {
                            Thread.sleep(1000L);
                        }
                        catch (final InterruptedException ex) {
                            ex.printStackTrace();
                        }
                    }
                }
            }.start();
        }
        else {
            this.callbackHandler.handleError(1, n, n2, "SystemAccessor.storeString(): undefined string ns=" + n + ", key=" + n2);
        }
    }
    
    public void consumeElement(final int n, final Object o) {
    }
}
