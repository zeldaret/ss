#ifndef D_A_INSECT_ANT_H
#define D_A_INSECT_ANT_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// Only the radii and distances are read, the other values are repeated as literals
struct dAcInsectAnt_HIO_c {
    static const f32 sWalkSpeed;
    static const s16 sEscapeTime;
    static const f32 sEscapeSpeed;
    static const s16 sLastEscapeTime;
    static const f32 sLastEscapeSpeed;
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const s16 sEscapeTurnSpeed;
    static const s16 sWalkTurnSpeed;
    static const f32 sRollCrashDist;
};

class dAcInsectAnt_c : public dAcOInsect_c {
public:
    dAcInsectAnt_c() : mStateMgr(*this) {}
    virtual ~dAcInsectAnt_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;

    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectAnt_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectAnt_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectAnt_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectAnt_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return 0.0f;
    }
    virtual bool shouldAddAttentionTarget() override;
    virtual s32 shouldDrawShadow() override;
    virtual bool checkTrampled() override;

    STATE_FUNC_DECLARE(dAcInsectAnt_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectAnt_c, Walk);
    STATE_FUNC_DECLARE(dAcInsectAnt_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectAnt_c, Dig);
    STATE_FUNC_DECLARE(dAcInsectAnt_c, Dead);
    STATE_FUNC_DECLARE(dAcInsectAnt_c, Finalize);

private:
    void checkArea();
    void updateMatrix();
    bool calcSurfaceBasis(const cM3dGPla &pla);
    void updateTargetAngle();
    bool checkWall(cM3dGPla *pla, f32 distance);

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectAnt_c);
    /* 0xA70 */ EGG::Quatf mQuat;
    /* 0xA80 */ s32 mTimer;
    /* 0xA84 */ mAng mTargetAngle;
    /* 0xA86 */ u8 mEscapeCount; // Digs into the ground at 0
    /* 0xA87 */ u8 mDeadStep;
    /* 0xA88 */ u8 mIsAreaBlocked; // There is a wall between the ant and its area
    /* 0xA8C */ u8 _0xA8C[0xA90 - 0xA8C];
    /* 0xA90 */ s32 mWanderTimer;
    /* 0xA94 */ s32 mTurnTimer;
    /* 0xA98 */ s32 mWallCheckTimer;
    /* 0xA9C */ f32 mEscapeSpeed;
    /* 0xAA0 */ f32 mHeightOffset;
};

#endif
