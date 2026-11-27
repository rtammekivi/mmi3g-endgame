#ifndef JNI_H
#define JNI_H

typedef unsigned char jboolean;
typedef struct _jobject *jobject;
typedef jobject jclass;
typedef jobject jstring;

struct JNINativeInterface_;
typedef const struct JNINativeInterface_ *JNIEnv;

struct JNINativeInterface_ {
	void *reserved[169];
	const char *(*GetStringUTFChars)(JNIEnv *env, jstring str, jboolean *isCopy);
	void (*ReleaseStringUTFChars)(JNIEnv *env, jstring str, const char *chars);
};

#endif
