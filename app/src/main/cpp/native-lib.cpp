#include <jni.h>
#include <string>
#include <opencv2/opencv.hpp>
#include <android/log.h>
#include "../../gl/GLRenderer.hpp"

#define TAG "NativeLib"

static GLRenderer* gRenderer = nullptr;

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_flamapp_MainActivity_processFrame(JNIEnv* env, jobject instance, jbyteArray data, jint width, jint height) {
    jbyte* pData = env->GetByteArrayElements(data, NULL);
    cv::Mat yuv(height + height / 2, width, CV_8UC1, pData);
    cv::Mat rgb;
    cv::cvtColor(yuv, rgb, cv::COLOR_YUV2RGBA_NV21, 4);

    cv::Mat gray;
    cv::cvtColor(rgb, gray, cv::COLOR_RGBA2GRAY);

    cv::Mat edges;
    cv::Canny(gray, edges, 50, 150);

    // Convert processed Mat back to byte array
    int size = edges.total() * edges.elemSize();
    jbyteArray result = env->NewByteArray(size);
    env->SetByteArrayRegion(result, 0, size, (jbyte*)edges.data);

    env->ReleaseByteArrayElements(data, pData, JNI_ABORT);

    return result;
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flamapp_MainActivity_nativeOnSurfaceCreated(JNIEnv* env, jobject instance) {
    if (gRenderer == nullptr) {
        gRenderer = new GLRenderer();
    }
    gRenderer->onSurfaceCreated();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flamapp_MainActivity_nativeOnSurfaceChanged(JNIEnv* env, jobject instance, jint width, jint height) {
    if (gRenderer != nullptr) {
        gRenderer->onSurfaceChanged(width, height);
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flamapp_MainActivity_nativeOnDrawFrame(JNIEnv* env, jobject instance) {
    if (gRenderer != nullptr) {
        gRenderer->onDrawFrame();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flamapp_MainActivity_nativeUpdateTexture(JNIEnv* env, jobject instance, jint width, jint height, jbyteArray data) {
    if (gRenderer != nullptr) {
        jbyte* pData = env->GetByteArrayElements(data, NULL);
        gRenderer->updateTexture(width, height, pData);
        env->ReleaseByteArrayElements(data, pData, JNI_ABORT);
    }
}

// Example stringFromJNI, kept for compilation reference (can be removed later)
extern "C" JNIEXPORT jstring JNICALL
Java_com_example_flamapp_MainActivity_stringFromJNI(JNIEnv* env, jobject /* this */) {
    std::string hello = "Hello from C++";
    cv::Mat image(100, 100, CV_8UC3, cv::Scalar(0, 0, 255)); // A 100x100 blue image
    __android_log_print(ANDROID_LOG_INFO, TAG, "OpenCV Mat created: rows=%d, cols=%d", image.rows, image.cols);
    return env->NewStringUTF(hello.c_str());
}