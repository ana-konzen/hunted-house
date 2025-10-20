#ifndef Util_h
#define Util_h
#include "Arduino.h"

class Util {
    public:
    Util(){}
    template<typename T>
    void printVal(const char* label, T val) {    
        Serial.print(label);
        Serial.print(": ");
        Serial.println(val);
    }
    bool arraysAreEqual(int arr1[], int arr2[], int len = NULL) {
        if (len == NULL) {
            len = sizeof(arr1) / sizeof(arr1[0]);
        }
        for (int i = 0; i < len; i++) {
            if (arr1[i] != arr2[i]) {
            // Serial.println("found differing element");
            // printVal("arr1", arr1[i]);
            // printVal("arr2", arr2[i]);
            return false;
            }
        }
        return true;
    }
    void clearArray(int arr[], int len = NULL) {
        if (len == NULL) {
            len = sizeof(arr) / sizeof(arr[0]);
        }
        for (int i = 0; i < len; i++) {
            arr[i] = 0;
        }
    }
    template<typename T>
    int mapConstrain(T x, T inMin, T inMax, T outMin, T outMax) {
        if (x < inMin) {
            return outMin;
        } else if (x > inMax) {
            return outMax;
        } else {
            return map(x, inMin, inMax, outMin, outMax);
        }
    }
    template<typename T>
    long mapConstrain(T x, T inMin, T inMax, T outMin, T outMax) {
        if (x < inMin) {
            return outMin;
        } else if (x > inMax) {
            return outMax;
        } else {
            return map(x, inMin, inMax, outMin, outMax);
        }
    }
};

#endif