#include "d/d_sys_init.h"

#include "d/d_base.h"
#include "d/d_dylink.h"
#include "f/f_profile_name.h"

// from NSMBW
namespace {

sPhase_c::METHOD_RESULT_e myDylinkInitPhase_0(void *) {
    dDyl::InitAsync();
    return sPhase_c::OK;
}

sPhase_c::METHOD_RESULT_e myDylinkInitPhase_1(void *) {
    return dDyl::InitAsyncIsDone() ? sPhase_c::OK : sPhase_c::WAIT;
}

sPhase_c::METHOD_RESULT_e myDylinkInitPhase_2(void *) {
    return dDyl::LinkASync(fProfile::GAME) == 1 ? sPhase_c::OK : sPhase_c::WAIT;
}

sPhase_c::METHOD_RESULT_e myDylinkInitPhase_3(void *) {
    return dDyl::LinkASync(fProfile::BOOT) == 1 ? sPhase_c::OK : sPhase_c::WAIT;
}

sPhase_c::METHOD_RESULT_e myDylinkInitPhase_4(void *) {
    dBase_c::initLoader();
    return sPhase_c::OK;
}

sPhase_c::phaseMethod *myDylinkInitPhaseMethod[] = {
    myDylinkInitPhase_0, myDylinkInitPhase_1, myDylinkInitPhase_2, myDylinkInitPhase_3, myDylinkInitPhase_4, nullptr,
};

} // namespace

namespace dSystem {

sPhase_c myDylinkInitPhase(myDylinkInitPhaseMethod, 5);

} // namespace dSystem
