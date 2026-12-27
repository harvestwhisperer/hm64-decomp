#include "common.h"

#include "system/interpolation.h"

// forward declaration
void initializeInterpolator(Interpolator* interpolator, s16 rate, s16 frameCounter);

void setupInterpolator(Interpolator* interpolator, u32 currentValue, u32 targetValue, s16 rate, s16 frameCounter) {
    interpolator->currentValue = currentValue;
    interpolator->targetValue = targetValue;
    initializeInterpolator(interpolator, rate, frameCounter);
}

bool interpolateToTarget(Interpolator* interpolator) {

    bool result;
    s32 step;

    result = FALSE;

    step = calculateInterpolatorStep(interpolator);

    if (interpolator->currentValue < interpolator->targetValue) {

        interpolator->currentValue += step;

        if (interpolator->currentValue >= interpolator->targetValue) {

            interpolator->rate = 0;
            interpolator->currentValue = interpolator->targetValue;

        } else {
            result = TRUE;
        }

    }

    if (interpolator->currentValue > interpolator->targetValue) {

        interpolator->currentValue -= step;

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
    s16 frameCounter;
    s16 accumulatedValue;
} StepInterpolator;

void initializeInterpolator(Interpolator* interpolator, s16 rate, s16 frameCounter) {

    StepInterpolator* stepInterpolator = (StepInterpolator*)interpolator;

    stepInterpolator->rate = rate;
    stepInterpolator->frameCounter = frameCounter;
    stepInterpolator->accumulatedValue = 0;

}

s16 calculateInterpolatorStep(Interpolator* interpolator) {

    StepInterpolator* stepInterpolator = (StepInterpolator*)interpolator;

    // ??
    s16 step = (s16)interpolator;

    if (stepInterpolator->rate < 0) {
        step = (stepInterpolator->frameCounter % (~(stepInterpolator->rate) + 1)) == 0;
        stepInterpolator->frameCounter += 1;
    } else {
        step = stepInterpolator->rate;
    }

    stepInterpolator->accumulatedValue += step;

    return step;

}

// unused
// void setAccumulatedInterpolatorValue(Interpolator* interpolator, s16 value) {
//     interpolator->accumulatedValue = value;
// }

s16 getInterpolatorValue(Interpolator* interpolator) {
    return ((StepInterpolator*)interpolator)->accumulatedValue;
}