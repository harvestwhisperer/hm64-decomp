#include "common.h"

#include "system/interpolation.h"

// forward declaration
void initializeInterpolator(Interpolator* interpolator, s16 rate, s16 frameCount);     

void setupInterpolator(Interpolator* interpolator, u32 currentValue, u32 max, s16 rate, s16 frameRate) {
    interpolator->currentValue = currentValue;
    interpolator->targetValue = max;
    initializeInterpolator(interpolator, rate, frameRate);
}

bool interpolateToTarget(Interpolator* interpolator) {

    bool result;
    s32 temp;

    result = FALSE;
    
    temp = calculateInterpolatorStep(interpolator);

    if (interpolator->currentValue < interpolator->targetValue) {
        
        interpolator->currentValue += temp;

        if (interpolator->currentValue >= interpolator->targetValue) {

            interpolator->rate = 0;
            interpolator->currentValue = interpolator->targetValue;

        } else {
            result = TRUE;
        }

    }

    if (interpolator->currentValue > interpolator->targetValue) {

        interpolator->currentValue -= temp;

        if (!(interpolator->targetValue < interpolator->currentValue)) {

            interpolator->rate = 0;
            interpolator->currentValue = interpolator->targetValue;

        } else {
            result = TRUE;
        }

    }

    return result;

}

// Message boxes pass interpolators that only have these three fields and are only
// 2-byte aligned (MessageBoxInterpolator). Interpolator is 4-byte aligned, so using it
// here lets modern GCC merge two s16 accesses into one misaligned 32-bit access.
typedef struct {
    s16 rate;
    s16 frameRate;
    s16 accumulatedValue;
} StepInterpolator;

void initializeInterpolator(Interpolator* interpolator, s16 rate, s16 frameRate) {

    StepInterpolator* step = (StepInterpolator*)interpolator;

    step->rate = rate;
    step->frameRate = frameRate;
    step->accumulatedValue = 0;

}

s16 calculateInterpolatorStep(Interpolator* interpolator) {

    StepInterpolator* step = (StepInterpolator*)interpolator;

    // ??
    s16 temp = (s16)interpolator;
    
    if (step->rate < 0) {
        temp = (step->frameRate % (~(step->rate) + 1)) == 0;
        step->frameRate += 1;
    } else {
        temp = step->rate;
    }
    
    step->accumulatedValue += temp;
    
    return temp;
    
}

// unused
// void setAccumulatedInterpolatorValue(Interpolator* interpolator, s16 value) {
//     interpolator->accumulatedValue = value;
// }

s16 getInterpolatorValue(Interpolator* interpolator) {
    return ((StepInterpolator*)interpolator)->accumulatedValue;
}