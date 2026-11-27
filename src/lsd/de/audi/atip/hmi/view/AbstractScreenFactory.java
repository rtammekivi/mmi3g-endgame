// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.view;

import java.io.IOException;
import java.io.InputStream;
import de.audi.atip.util.ByteArrayData;
import de.audi.atip.i18n.I18NTarget;

public abstract class AbstractScreenFactory implements I18NTarget
{
    public static final int ID_MULTIPLIER = 10000;
    public static final int TEXT_ID_OFFSET = 7000;
    public static final int IMG_ID_OFFSET = 8000;
    private static int defaultLanguage;
    protected int moduleID;
    protected int currentLanguage;
    private ByteArrayData stringResources;
    protected Screen[] screens;
    private static final boolean MEASURE_CREATESCREEN = false;
    
    protected AbstractScreenFactory(final int moduleID, final int n) {
        this.currentLanguage = -1;
        this.stringResources = null;
        this.moduleID = moduleID;
        this.screens = new Screen[n];
        this.setLanguage(getDefaultLanguage());
    }
    
    private static final int getDefaultLanguage() {
        return AbstractScreenFactory.defaultLanguage;
    }
    
    public static final void setDefaultLanguage(final int defaultLanguage) {
        AbstractScreenFactory.defaultLanguage = defaultLanguage;
    }
    
    public Screen getScreen(final int n) {
        final int n2 = n / 10000;
        if (n2 != this.moduleID) {
            throw new IllegalArgumentException("wrong module id " + n2);
        }
        final int n3 = n % 10000;
        if (n3 > this.screens.length) {
            return this.createDefaultScreen(n);
        }
        if (this.screens[n3] == null) {
            this.screens[n3] = this.createScreen(n);
        }
        return this.screens[n3];
    }
    
    protected abstract Screen createScreen(final int p0);
    
    protected abstract Screen createDefaultScreen(final int p0);
    
    public abstract String getName();
    
    protected ClassLoader getResourceClassLoader() {
        return (this.getClass().getClassLoader() != null) ? this.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }
    
    public String getText(final int n) {
        try {
            return this.stringResources.getString(n - this.moduleID * 10000 - 7000);
        }
        catch (final Exception ex) {
            return "";
        }
    }
    
    public InputStream getImageInputStream(final int n) {
        try {
            return this.getResourceClassLoader().getResource("images/" + this.getName() + "/" + n + ".png").openStream();
        }
        catch (final Exception ex) {
            System.out.println("Error getting image input stream for image id " + n + ": " + ex.getMessage());
            ex.printStackTrace();
            return null;
        }
    }
    
    public InputStream getImageInputStream(final int n, final int n2) {
        return this.getImageInputStream(n);
    }
    
    public String getImagePath(final int n, final int n2) {
        return this.getName() + "/" + n + ".png";
    }
    
    public void setLanguage(int n) {
        if (n != this.currentLanguage) {
            String string = "" + AbstractScreenFactory.getDefaultLanguage();
            string = I18NTarget.LANGUAGES[n].gethmiCode();
            if (string == null) {
                string = I18NTarget.LANGUAGES[n].getCode();
            }
            InputStream inputStream = null;
            try {
                ClassLoader classLoader = this.getResourceClassLoader();
                inputStream = classLoader.getResourceAsStream("resources/" + this.getName() + "/strings_" + string + ".data");
                if (inputStream == null) {
                    inputStream = classLoader.getResourceAsStream("resources/" + this.getName() + "/strings_" + AbstractScreenFactory.getDefaultLanguage() + ".data");
                }
                if (inputStream == null) {
                    inputStream = classLoader.getResourceAsStream("resources/" + this.getName() + "/strings.data");
                }
                if (inputStream != null) {
                    this.stringResources = new ByteArrayData(inputStream);
                }
                this.currentLanguage = n;
            }
            catch (IOException iOException) {
                this.stringResources = null;
                iOException.printStackTrace();
            }
            catch (RuntimeException runtimeException) {
                this.stringResources = null;
                runtimeException.printStackTrace();
                throw runtimeException;
            }
            finally {
                if (inputStream != null) {
                    try {
                        inputStream.close();
                    }
                    catch (IOException iOException) {
                        iOException.printStackTrace();
                    }
                }
            }
        }
    }
    
    public int getLanguage() {
        return this.currentLanguage;
    }
    
    public void executeCondition(final int n, final int n2, final HMIView[] array) {
    }
    
    static {
        AbstractScreenFactory.defaultLanguage = 0;
    }
}
