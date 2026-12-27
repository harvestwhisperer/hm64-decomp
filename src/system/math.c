#include "common.h"
#include <stdlib.h>

//INCLUDE_ASM("asm/nonmatchings/system/utility", func_80026850);

s32 getAbsoluteValue(s32 number) {
    
    s16 result = number;
    
    if (result < 0) {
        result = number * -1;
        return result;
    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/math", getRandomNumberInRange);

u16 getRandomNumberInRange(u16 min, u16 max) {
    
    int scaledRandom;

    rand();

    scaledRandom = (u16)rand() * (max - min + 1);
    
    if (scaledRandom < 0) {
        scaledRandom += RAND_MAX;
    }
    
    return (min + (scaledRandom >> 15));

}