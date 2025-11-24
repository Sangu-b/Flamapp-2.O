#include <jni.h>
#include <string>
#include <opencv2/opencv.hpp> // Include necessary OpenCV headers
#include <android/log.h>

#define TAG "NativeLib"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_flamapp_MainActivity_stringFromJNI(JNIEnv* env, jobject /* this */) {
    std::string hello = "Hello from C++";

    // Example OpenCV usage: Create a Mat object
    cv::Mat image(100, 100, CV_8UC3, cv::Scalar(0, 0, 255)); // A 100x100 blue image
    __android_log_print(ANDROID_LOG_INFO, TAG, "OpenCV Mat created: rows=%d, cols=%d", image.rows, image.cols);

    return env->NewStringUTF(hello.c_str());
}
