/*
 * Decompiled with CFR 0.152.
 */
package java.io;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import java.io.FilterOutputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.security.AccessController;

public class PrintStream
extends FilterOutputStream {
    private Object lock = new Object();
    boolean ioError = false;
    boolean autoflush = false;
    private final String lineSeparator = (String)AccessController.doPrivileged(new PriviAction("line.separator"));

    public PrintStream(OutputStream outputStream) {
        super(outputStream);
        if (outputStream == null) {
            throw new NullPointerException();
        }
    }

    public PrintStream(OutputStream outputStream, boolean bl) {
        super(outputStream);
        if (outputStream == null) {
            throw new NullPointerException();
        }
        this.autoflush = bl;
    }

    public boolean checkError() {
        if (this.out != null) {
            this.flush();
        }
        return this.ioError;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void close() {
        Object object = this.lock;
        synchronized (object) {
            this.flush();
            if (this.out != null) {
                try {
                    this.out.close();
                    this.out = null;
                }
                catch (IOException iOException) {
                    this.setError();
                }
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void flush() {
        Object object = this.lock;
        synchronized (object) {
            if (this.out != null) {
                try {
                    this.out.flush();
                    return;
                }
                catch (IOException iOException) {}
            }
        }
        this.setError();
    }

    private void newline() {
        this.print(this.lineSeparator);
    }

    public void print(char[] cArray) {
        this.print(new String(cArray, 0, cArray.length));
    }

    public void print(char c) {
        this.print(String.valueOf(c));
    }

    public void print(double d) {
        this.print(String.valueOf(d));
    }

    public void print(float f) {
        this.print(String.valueOf(f));
    }

    public void print(int n) {
        this.print(String.valueOf(n));
    }

    public void print(long l) {
        this.print(String.valueOf(l));
    }

    public void print(Object object) {
        this.print(String.valueOf(object));
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void print(String string) {
        Object object = this.lock;
        synchronized (object) {
            if (this.out == null) {
                this.setError();
                return;
            }
            if (string == null) {
                this.print("null");
                return;
            }
            try {
                this.write(string.getBytes());
            }
            catch (IOException iOException) {
                this.setError();
            }
        }
    }

    public void print(boolean bl) {
        this.print(String.valueOf(bl));
    }

    public void println() {
        this.newline();
    }

    public void println(char[] cArray) {
        this.println(new String(cArray, 0, cArray.length));
    }

    public void println(char c) {
        this.println(String.valueOf(c));
    }

    public void println(double d) {
        this.println(String.valueOf(d));
    }

    public void println(float f) {
        this.println(String.valueOf(f));
    }

    public void println(int n) {
        this.println(String.valueOf(n));
    }

    public void println(long l) {
        this.println(String.valueOf(l));
    }

    public void println(Object object) {
        this.println(String.valueOf(object));
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void println(String string) {
        Object object = this.lock;
        synchronized (object) {
            this.print(string);
            this.newline();
        }
    }

    public void println(boolean bl) {
        this.println(String.valueOf(bl));
    }

    protected void setError() {
        this.ioError = true;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void write(byte[] byArray, int n, int n2) {
        if (byArray != null) {
            if (n >= 0 && n <= byArray.length && n2 >= 0 && n2 <= byArray.length - n) {
                Object object = this.lock;
                synchronized (object) {
                    if (this.out == null) {
                        this.setError();
                        return;
                    }
                    try {
                        this.out.write(byArray, n, n2);
                        if (this.autoflush) {
                            this.flush();
                        }
                    }
                    catch (IOException iOException) {
                        this.setError();
                    }
                }
            }
            throw new ArrayIndexOutOfBoundsException(Msg.getString("K002f"));
        }
        throw new NullPointerException();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void write(int n) {
        Object object = this.lock;
        synchronized (object) {
            if (this.out == null) {
                this.setError();
                return;
            }
            try {
                this.out.write(n);
                if (this.autoflush && (n & 0xFF) == 10) {
                    this.flush();
                }
            }
            catch (IOException iOException) {
                this.setError();
            }
        }
    }
}

