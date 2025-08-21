#include <jni.h>
#include "com_openacc_bindings_MatrixOperations.h"
#include <vector>

extern void multiplyMatrices(const float* a, const float* b, float* result, int n);

JNIEXPORT jobjectArray JNICALL Java_com_openacc_bindings_MatrixOperations_multiply
  (JNIEnv *env, jobject obj, jobjectArray ja, jobjectArray jb) {

    jint n = env->GetArrayLength(ja); // detecta dinamicamente a dimensão

    std::vector<float> a(n*n);
    std::vector<float> b(n*n);
    std::vector<float> res(n*n);

    for (int i = 0; i < n; i++) {
        jfloatArray row = (jfloatArray) env->GetObjectArrayElement(ja, i);
        jfloat* elems = env->GetFloatArrayElements(row, NULL);
        for (int j = 0; j < n; j++) {
            a[i*n + j] = elems[j];
        }
        env->ReleaseFloatArrayElements(row, elems, 0);
    }

    for (int i = 0; i < n; i++) {
        jfloatArray row = (jfloatArray) env->GetObjectArrayElement(jb, i);
        jfloat* elems = env->GetFloatArrayElements(row, NULL);
        for (int j = 0; j < n; j++) {
            b[i*n + j] = elems[j];
        }
        env->ReleaseFloatArrayElements(row, elems, 0);
    }

    multiplyMatrices(a.data(), b.data(), res.data(), n);

    jclass floatArrClass = env->FindClass("[F");
    jobjectArray result = env->NewObjectArray(n, floatArrClass, NULL);

    for (int i=0; i<n; i++) {
        jfloatArray row = env->NewFloatArray(n);
        env->SetFloatArrayRegion(row, 0, n, res.data() + i*n);
        env->SetObjectArrayElement(result, i, row);
        env->DeleteLocalRef(row);
    }

    return result;
}
