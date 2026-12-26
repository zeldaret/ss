#ifndef D_A_INSECT_BUTTERFLY_H
#define D_A_INSECT_BUTTERFLY_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// Only the radii and distances are read, the other values are repeated as literals
struct dAcInsectButterfly_HIO_c {
    static const f32 sMoveSpeed;
    static const f32 sEscapeSpeed;
    static const s16 sEscapeTime;
    static const f32 sLastEscapeSpeed;
    static const s16 sLastEscapeTime;
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const s16 sMoveTurnSpeed;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const f32 sRollCrashDist;
    static const f32 field_0x30;
    static const f32 field_0x34;
    static const f32 sFlyHeight;
};

class dAcInsectButterfly_c : public dAcOInsect_c {
public:
    dAcInsectButterfly_c() : mStateMgr(*this) {}
    virtual ~dAcInsectButterfly_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual void registerInEvent() override;
    virtual void unkVirtFunc_0x6C() override;

    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectButterfly_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectButterfly_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectButterfly_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectButterfly_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return 0.0f;
    }
    virtual bool shouldAddAttentionTarget() override;

    STATE_FUNC_DECLARE(dAcInsectButterfly_c, Move);
    STATE_FUNC_DECLARE(dAcInsectButterfly_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectButterfly_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectButterfly_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectButterfly_c, Dead);

    void setForceEscape() {
        mForceEscape = 1;
    }

private:
    void checkArea();
    void updateTargetAngle();
    bool checkWall(cM3dGPla *pla, f32 distance);
    void updateMatrix();
    void playAnm(s32 anmIdx, f32 blend);

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectButterfly_c);
    /* 0xA70 */ s32 mStep;
    /* 0xA74 */ s32 mTimer;
    /* 0xA78 */ u8 _0xA78[0xA7C - 0xA78];
    /* 0xA7C */ s32 field_0xA7C;
    /* 0xA80 */ s32 mWallCheckTimer;
    /* 0xA84 */ s32 mFleeTimer;
    /* 0xA88 */ s32 mTurnTimer;
    /* 0xA8C */ mAng mTargetAngle;
    /* 0xA8E */ mAng mTurnSpeed;
    /* 0xA90 */ u8 _0xA90[0xA94 - 0xA90];
    /* 0xA94 */ f32 mTagHeight;
    /* 0xA98 */ f32 mEscapeSpeed;
    /* 0xA9C */ f32 mHeightOffset;
    /* 0xAA0 */ u8 _0xAA0[0xAAC - 0xAA0];
    /* 0xAAC */ EGG::Quatf mQuat;
    /* 0xABC */ u8 mEscapeCount; // Flies away at 0
    /* 0xAC0 */ s32 mAnmIdx;
    /* 0xAC4 */ mAng mTargetPitch;
    /* 0xAC6 */ u8 mForceEscape; // Flies away, set by the tag (see WaitForceEscape)
};

#endif
