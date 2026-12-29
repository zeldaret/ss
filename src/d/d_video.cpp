#include "d/d_video.h"

#include "d/d_sys.h"
#include "m/m_video.h"
#include "rvl/VI/vi.h"

namespace mVideo {

f32 l_fbAspect;

void create() {
    m_video = dSys_c::ms_configuration_p->mVideo;
    l_fbAspect = static_cast<f32>(m_video->pRenderMode->fbWidth) / static_cast<f32>(m_video->pRenderMode->efbHeight);
}

} // namespace mVideo

namespace dVideo {

void enableDimming(int enable) {
    VIEnableDimming(enable);
}

} // namespace dVideo
