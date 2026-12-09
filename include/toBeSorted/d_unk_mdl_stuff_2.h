#ifndef D_UNK_MDL_STUFF_2_H
#define D_UNK_MDL_STUFF_2_H

#include "common.h"
#include "m/m3d/m_proc.h"
#include "m/m3d/m_smdl.h"
#include "m/m_allocator.h"
#include "m/m_mtx.h"
#include "m/m_vec.h"
#include "nw4r/g3d/res/g3d_resmat.h"
#include "nw4r/g3d/res/g3d_resmdl.h"
#include "nw4r/g3d/res/g3d_resshp.h"
#include "toBeSorted/raii_ptr.h"

/** a process for drawing shapes directly */
class dShpProcBase_c : public m3d::proc_c {
public:
    dShpProcBase_c() : mLightSetId(1) {}
    virtual ~dShpProcBase_c() {}

    void setResMat(nw4r::g3d::ResMat mat);
    void setResShp(nw4r::g3d::ResShp shp) {
        mShp = shp;
    }

    void setupLight();
    void draw(mVec3_c *pos);
    void setAllFlags();
    void doEntry(s32 lightSetId);

    bool init(nw4r::g3d::ResMat mat, nw4r::g3d::ResShp shp, s32 count, bool xlu, u32 *pSize);

    bool isDrawDisabled(s32 idx) const {
        return mpFlags[idx];
    }

    void setDrawDisabled(s32 idx, bool val) {
        mpFlags[idx] = val;
    }

protected:
    /* 0x18 */ nw4r::g3d::ResMat mMat;
    /* 0x1C */ nw4r::g3d::ResShp mShp;
    /* 0x20 */ bool *mpFlags;
    /* 0x24 */ s32 mCount;
    /* 0x28 */ s32 mLightSetId;
    /* 0x2C */ u8 field_0x2C;
};

class dShpProc1_c : public dShpProcBase_c {
public:
    virtual ~dShpProc1_c() {}
    /* vt 0x18 */ virtual void drawOpa() override {
        draw();
    }
    /* vt 0x1C */ virtual void drawXlu() override {
        draw();
    };

    void clearTransforms() {
        mpTransforms = nullptr;
    }

    bool create(nw4r::g3d::ResMat mat, nw4r::g3d::ResShp shp, s32 count, mHeapAllocator_c *alloc, bool xlu, u32 *pSize);
    bool create(nw4r::g3d::ResMdl mdl, s32 count, mHeapAllocator_c *alloc, bool xlu, u32 *pSize) {
        return create(mdl.GetResMat(0), mdl.GetResShp(0), count, alloc, xlu, pSize);
    }
    void draw();

    void setTransform(s32 idx, const mMtx_c &transform) {
        mpTransforms[idx].copyFrom(transform);
    }

protected:
    /* 0x30 */ mMtx_c *mpTransforms;
};

// Draws each instance of the shape at its own position, rotation and scale. The name is a placeholder.
class dShpProc2_c : public dShpProcBase_c {
public:
    virtual ~dShpProc2_c() {}
    /* vt 0x18 */ virtual void drawOpa() override {
        draw();
    }
    /* vt 0x1C */ virtual void drawXlu() override {
        draw();
    }

    void draw();

protected:
    /* 0x30 */ mVec3_c *mpPositions;
    /* 0x34 */ mAng3_c *mpRotations;
    /* 0x38 */ mVec3_c *mpScales;
};

class dLOD_c {
public:
    class mdl_c {
    public:
        mdl_c() : mLODDistance(0.0f) {}

        RaiiPtr<m3d::smdl_c> mMdl;
        f32 mLODDistance;
    };

    void setLODDistance(s32 idx, f32 dist);
    m3d::smdl_c *getMdl(m3d::smdl_c &parent);

    // 0 - _M (Medium Detail ?)
    // 1 - _L (Low Detail ?)
    mdl_c mMdls[2];
};

class dMdlLOD_c : public m3d::smdl_c {
public:
    dMdlLOD_c() {}
    virtual ~dMdlLOD_c() {}

    bool create(void *res, const char *mdlName, mHeapAllocator_c *alloc, u32 bufferOption);
    m3d::smdl_c *getMdl() {
        return mLod.getMdl(*this);
    }
    void setLODDistance(s32 idx, f32 dist) {
        mLod.setLODDistance(idx, dist);
    }
    dLOD_c mLod;
};

#endif
