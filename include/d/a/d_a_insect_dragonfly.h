#ifndef D_A_INSECT_DRAGONFLY_H
#define D_A_INSECT_DRAGONFLY_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// Only the radii and distances are read, the other values are repeated as literals
struct dAcInsectDragonfly_HIO_c {
    static const f32 sMoveSpeed;
    static const f32 sEscapeSpeed;
    static const s16 sEscapeTime;
    static const f32 sLastEscapeSpeed;
    static const s16 sLastEscapeTime;
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const f32 sRollCrashDist;
    static const f32 field_0x2C;
    static const f32 field_0x30;
    static const f32 sFlyHeight;
};

class dAcInsectDragonfly_c : public dAcOInsect_c {
public:
    dAcInsectDragonfly_c() : mStateMgr(*this) {}
    virtual ~dAcInsectDragonfly_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectDragonfly_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectDragonfly_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectDragonfly_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectDragonfly_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return 0.0f;
    }
    virtual bool shouldAddAttentionTarget() override;
    virtual void preAttention() override;

    STATE_FUNC_DECLARE(dAcInsectDragonfly_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectDragonfly_c, Move);
    STATE_FUNC_DECLARE(dAcInsectDragonfly_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectDragonfly_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectDragonfly_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectDragonfly_c, Dead);

private:
    void checkArea();
    void updateTargetAngle();
    bool checkWall(cM3dGPla *pla, f32 distance);
    void updateMatrix();

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectDragonfly_c);
    /* 0xA70 */ s32 mStep;
    /* 0xA74 */ s32 mTimer;
    /* 0xA78 */ s32 mWallCheckTimer;
    /* 0xA7C */ u8 _0xA7C[0xA80 - 0xA7C];
    /* 0xA80 */ s32 mTurnTimer;
    /* 0xA84 */ mAng mTargetAngle;
    /* 0xA86 */ u8 mIsFarFromArea;
    /* 0xA88 */ mAng mPrevRotY;
    /* 0xA8A */ mAng mSwayAngle;
    /* 0xA8C */ mAng mTargetSwayAngle;
    /* 0xA8E */ mAng mSwayDir;
    /* 0xA90 */ u8 _0xA90[0xA92 - 0xA90];
    /* 0xA92 */ s8 mSwaySign;
    /* 0xA94 */ f32 mTargetBobSpeed;
    /* 0xA98 */ f32 mBaseHeight;
    /* 0xA9C */ f32 mEscapeSpeed;
    /* 0xAA0 */ f32 mHeightOffset;
    /* 0xAA4 */ f32 mBobSpeed;
    /* 0xAA8 */ f32 mBobOffset;
    /* 0xAAC */ EGG::Quatf mQuat;
    /* 0xABC */ u8 mEscapeCount; // Flies away at 0
};

#endif
