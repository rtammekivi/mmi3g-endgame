/*
 * Decompiled with CFR 0.152.
 */
package de.dreisoft.lsd;

import de.dreisoft.lsd.BundleInfo;
import de.dreisoft.lsd.IServiceDelegateConfigurator;
import de.dreisoft.lsd.IServiceDelegator;
import de.dreisoft.lsd.ServiceInfo;
import java.util.Dictionary;
import org.osgi.framework.ServiceRegistration;

public class ServiceDelegator
implements IServiceDelegator {
    private BundleInfo m_BundleInfo = null;
    public static final String PROP_KEY_DELEGATE_CONFIGURATOR = "de.audi.tghu.serviceDelegateConfigurator";
    private static final String DEFAULT_CONFIGURATOR_CLASS = "de.audi.tghu.dsitrace.TraceConfigurator";
    private static IServiceDelegateConfigurator CONFIGURATOR = null;

    public static ServiceInfo getServiceInfo(BundleInfo bundleInfo, String string, Object object, Dictionary dictionary) {
        return ServiceDelegator.getServiceInfo(bundleInfo, new String[]{string}, object, dictionary);
    }

    public static ServiceInfo getServiceInfo(BundleInfo bundleInfo, String[] stringArray, Object object, Dictionary dictionary) {
        ServiceRegistration serviceRegistration;
        if (CONFIGURATOR != null && (serviceRegistration = CONFIGURATOR.getServiceRegistration(new ServiceDelegator(bundleInfo), stringArray, object, dictionary)) != null) {
            return (ServiceInfo)serviceRegistration;
        }
        return new ServiceInfo(bundleInfo, stringArray, object, dictionary);
    }

    private ServiceDelegator(BundleInfo bundleInfo) {
        this.m_BundleInfo = bundleInfo;
    }

    public ServiceRegistration createServiceRegistration(String string, Object object, Dictionary dictionary) {
        return new ServiceInfo(this.m_BundleInfo, string, object, dictionary);
    }

    public ServiceRegistration createServiceRegistration(String[] stringArray, Object object, Dictionary dictionary) {
        return new ServiceInfo(this.m_BundleInfo, stringArray, object, dictionary);
    }

    private static void openConfigurator() {
        String string = System.getProperty(PROP_KEY_DELEGATE_CONFIGURATOR, DEFAULT_CONFIGURATOR_CLASS);
        if (string != null) {
            try {
                Class clazz = Class.forName(string);
                if (clazz != null && (de.dreisoft.lsd.IServiceDelegateConfigurator.class).isAssignableFrom(clazz)) {
                    Object object = clazz.newInstance();
                    IServiceDelegateConfigurator iServiceDelegateConfigurator = (IServiceDelegateConfigurator)object;
                    iServiceDelegateConfigurator.initConfigurator();
                    CONFIGURATOR = iServiceDelegateConfigurator;
                }
            }
            catch (Throwable throwable) {
                CONFIGURATOR = null;
            }
        }
    }

    static {
        ServiceDelegator.openConfigurator();
    }
}

