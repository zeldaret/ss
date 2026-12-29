#ifndef D_A_INSECT_CICADA_H
#define D_A_INSECT_CICADA_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// Only the radii are read
struct dAcInsectCicada_HIO_c {
    static const f32 sFlySpeed;
    static const f32 field_0x04;
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const f32 sRollCrashDist;
    static const f32 field_0x20;
    static const f32 field_0x24;
    static const f32 field_0x28;
};

class dAcInsectCicada_c : public dAcOInsect_c {
public:
    dAcInsectCicada_c() : mStateMgr(*this) {}
    virtual ~dAcInsectCicada_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;

    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectCicada_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectCicada_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectCicada_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectCicada_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return dAcInsectCicada_HIO_c::sRollCrashDist * dAcInsectCicada_HIO_c::sRollCrashDist;
    }
    virtual bool shouldAddAttentionTarget() override;
    virtual void preAttention() override;

    STATE_FUNC_DECLARE(dAcInsectCicada_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectCicada_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectCicada_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectCicada_c, Dead);

private:
    void updateMatrix();
    bool attachToWall(const mVec3_c &start, const mVec3_c &end);
    void checkArea();
    bool isWaiting();

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectCicada_c);
    /* 0xA70 */ EGG::Quatf mQuat;
    /* 0xA80 */ mAng mTargetAngle;
    /* 0xA82 */ u8 _0xA82[0xA88 - 0xA82];
    /* 0xA88 */ s32 mTimer;
    /* 0xA8C */ u8 _0xA8C[0xA94 - 0xA8C];
    /* 0xA94 */ s32 mWallCheckTimer;
    /* 0xA98 */ f32 mTargetSpeed;
    /* 0xA9C */ f32 mHeightOffset;
    /* 0xAA0 */ s32 mStep;
    /* 0xAA4 */ u8 mIsReturning;
    /* 0xAA5 */ u8 _0xAA5[0xAB0 - 0xAA5];
    /* 0xAB0 */ mVec3_c mLineStart;
    /* 0xABC */ mVec3_c mLineEnd;
    /* 0xAC8 */ mVec3_c mWallPos;
    /* 0xAD4 */ u8 _0xAD4[0xAE0 - 0xAD4];
};

#endif
