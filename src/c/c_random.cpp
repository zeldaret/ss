#include "c/c_random.h"

// from NSMBW
namespace cRandom {

u32 l_RANDOM_MUL = 0x19660D;
u32 l_RANDOM_ADD = 0x3C6EF35F;

} // namespace cRandom

// This decompiled terribly but at least it matches
// Original algorithm: https://s3.amazonaws.com/nrbook.com/book_C210_pdf/chap07c.pdf (page 284-285)
// Unlike the original algorithm, the upper 32 bits of the 64-bit result are added to the lower 32 bits
inline u32 cRandom_c::ranqdStep() {

    // Variables must be declared in this order or there will be regswaps
    register u32 c, b, a, x;
    x = mSeed;
    a = cRandom::l_RANDOM_MUL;
    b = cRandom::l_RANDOM_ADD;

    // Longlong math needs to be done in asm in order to match...
    asm {
        mulhwu c, x, a
        mullw x, x, a
        addc x, x, b
        adde x, x, c
    }

    return x;
}

f32 cRandom_c::getRandomFByAsm() {
    mSeed = ranqdStep();
    u32 tmp = 0x3F800000 | (mSeed >> 9 & 0x7FFFFF);
    return *(f32 *)&tmp - 1.0f;
}
