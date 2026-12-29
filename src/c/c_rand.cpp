#include "c/c_math.h"
#include "c/c_random.h"

static cRandom_c s_rnd(100);

namespace cM {

void initRnd(s32 seed) {
    s_rnd.mSeed = seed;
}

f32 rnd() {
    return s_rnd.getRandomFByAsm();
}

int rndInt(int max) {
    return max * rnd();
}

f32 rndF(f32 max) {
    return max * rnd();
}

f32 rndFX(f32 amp) {
    return (rnd() - 0.5f) * amp * 2.0f;
}

} // namespace cM
