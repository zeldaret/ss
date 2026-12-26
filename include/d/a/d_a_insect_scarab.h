#ifndef D_A_INSECT_SCARAB_H
#define D_A_INSECT_SCARAB_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m3d/m_smdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// Only the radii and distances are read, the other values are repeated as literals
struct dAcInsectScarab_HIO_c {
    static const f32 sWalkSpeed;
    static const s16 sEscapeTime;
    static const f32 sEscapeSpeed;
    static const s16 sLastEscapeTime;
    static const f32 sLastEscapeSpeed;
    static const f32 sFlySpeed;
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const s16 sEscapeTurnSpeed;
    static const s16 sWalkTurnSpeed;
    static const f32 sRollCrashDist;
};

class dAcInsectScarab_c : public dAcOInsect_c {
public:
    dAcInsectScarab_c() : mStateMgr(*this) {}
    virtual ~dAcInsectScarab_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectScarab_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectScarab_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectScarab_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectScarab_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return 0.0f;
    }
    virtual bool shouldAddAttentionTarget() override;
    virtual bool checkTrampled() override;

    STATE_FUNC_DECLARE(dAcInsectScarab_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectScarab_c, Walk);
    STATE_FUNC_DECLARE(dAcInsectScarab_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectScarab_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectScarab_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectScarab_c, Excrement);
    STATE_FUNC_DECLARE(dAcInsectScarab_c, Dead);

private:
    void checkArea();
    void updateMatrix();
    bool calcSurfaceBasis(const cM3dGPla &pla);
    void updateTargetAngle();
    bool checkWall(cM3dGPla *pla, f32 distance);
    void playAnm(s32 anmIdx, f32 blend);
    void dropExcrement();

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ m3d::smdl_c mExcrementMdl;
    /* 0x4F4 */ dBgS_AcchCir mAcchCir;
    /* 0x550 */ dBgS_ObjAcch mObjAcch;
    /* 0x900 */ dCcD_Sph mCcSph;
    /* 0xA50 */ STATE_MGR_DECLARE(dAcInsectScarab_c);
    /* 0xA8C */ EGG::Quatf mQuat;
    /* 0xA9C */ s32 mTimer;
    /* 0xAA0 */ mAng mTargetAngle;
    /* 0xAA2 */ u8 mEscapeCount; // Flies away at 0
    /* 0xAA3 */ u8 mDeadStep;
    /* 0xAA4 */ u8 mIsAreaBlocked; // There is a wall between the scarab and its area
    /* 0xAA5 */ u8 mHoldRotation;  // Keeps the rotation for one frame, the model is flipped when it takes off
    /* 0xAA8 */ s32 mFlyWallCheckTimer;
    /* 0xAAC */ s32 mWanderTimer;
    /* 0xAB0 */ s32 mTurnTimer;
    /* 0xAB4 */ s32 mWallCheckTimer;
    /* 0xAB8 */ f32 mEscapeSpeed;
    /* 0xABC */ f32 mHeightOffset;
    /* 0xAC0 */ s32 mAnmIdx;
    /* 0xAC4 */ mVec3_c mExcrementPos;
    /* 0xAD0 */ u8 mHasExcrement;
    /* 0xAD1 */ u8 mIsOnlyExcrement; // The scarab itself is gone
};

#endif
