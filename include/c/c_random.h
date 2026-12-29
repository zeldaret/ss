#ifndef C_RANDOM_H
#define C_RANDOM_H

#include "common.h"

// from NSMBW
class cRandom_c {
public:
    cRandom_c(u32 seed) : mSeed(seed) {}

    f32 getRandomFByAsm();

    /* 0x00 */ u32 mSeed;

private:
    inline u32 ranqdStep();
};

#endif
