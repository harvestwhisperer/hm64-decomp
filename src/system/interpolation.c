#include "common.h"

#include "system/interpolation.h"

// forward declaration
void initializeInterpolator(Interpolator* interpolator, s16 rate, s16 frameCounter);     

//INCLUDE_ASM("asm/nonmatchings/system/interpolator", setupInterpolator);

void setupInterpolator(Interpolator* interpolator, u32 currentValue, u32 targetValue, s16 rate, s16 frameCounter) {
    interpolator->currentValue = currentValue;
    interpolator->targetValue = targetValue;
    initializeInterpolator(interpolator, rate, frameCounter);
}

//INCLUDE_ASM("asm/nonmatchings/system/interpolator", interpolateToTarget);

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

//INCLUDE_ASM("asm/nonmatchings/system/interpolator", initializeInterpolator);

void initializeInterpolator(Interpolator* interpolator, s16 rate, s16 frameCounter) {
    interpolator->rate = rate;
    interpolator->frameCounter = frameCounter;
    interpolator->accumulatedValue = 0;
}

//INCLUDE_ASM("asm/nonmatchings/system/interpolator", calculateInterpolatorStep);

s16 calculateInterpolatorStep(Interpolator* interpolator) {

    // ??
    s16 step = (s16)interpolator;
    
    if (interpolator->rate < 0) {
        step = (interpolator->frameCounter % (~(interpolator->rate) + 1)) == 0;
        interpolator->frameCounter += 1;
    } else {
        step = interpolator->rate;
    }
    
    interpolator->accumulatedValue += step;
    
    return step;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/interpolator", setAccumulatedInterpolatorValue);

// unused
void setAccumulatedInterpolatorValue(Interpolator* interpolator, s16 value) {
    interpolator->accumulatedValue = value;
}

//INCLUDE_ASM("asm/nonmatchings/system/interpolator", getInterpolatorValue);

s16 getInterpolatorValue(Interpolator* interpolator) {
    return interpolator->accumulatedValue;
}