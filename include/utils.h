#pragma once

#include "main.h"


inline float sigmoid(float x){
    return 1.0f / (1.0f + exp(-x));
}

inline float relu(float x){
    return x > 0.0f ? x : 0.0f;
}
