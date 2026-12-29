#include "c/c_counter.h"

s32 cCounter_c::m_gameFrame;
s32 cCounter_c::m_exeFrame;

void cCounter_c::clear() {
    m_gameFrame = 0;
    m_exeFrame = 0;
}
