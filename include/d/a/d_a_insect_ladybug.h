#ifndef D_A_INSECT_LADYBUG_H
#define D_A_INSECT_LADYBUG_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// Only the radii and distances are read, the other values are repeated as literals
struct dAcInsectLadybug_HIO_c {
    static const f32 sWalkSpeed;
    static const f32 sEscapeSpeed;
    static const s16 sEscapeTime;
    static const f32 sLastEscapeSpeed;
    static const s16 sLastEscapeTime;
    static const f32 sFlySpeed;
    static const s16 sGetupTime; // The ladybug has no Getup state, same layout as the beetle
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const f32 sRollCrashDist;
    static const s16 sTurnSpeed;
    static const f32 field_0x38;
    static const f32 field_0x3C;
};

class dAcInsectLadybug_c : public dAcOInsect_c {
public:
    dAcInsectLadybug_c() : mStateMgr(*this) {}
    virtual ~dAcInsectLadybug_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectLadybug_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectLadybug_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectLadybug_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectLadybug_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return dAcInsectLadybug_HIO_c::sRollCrashDist * dAcInsectLadybug_HIO_c::sRollCrashDist;
    }
    virtual bool shouldAddAttentionTarget() override;
    virtual void preAttention() override;
    virtual bool checkTrampled() override {
        return false;
    }

    STATE_FUNC_DECLARE(dAcInsectLadybug_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectLadybug_c, Walk);
    STATE_FUNC_DECLARE(dAcInsectLadybug_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectLadybug_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectLadybug_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectLadybug_c, Dead);

private:
    void updateMatrix();
    bool attachToWall(const mVec3_c &start, const mVec3_c &end);
    void checkArea();
    void updateTargetAngle();
    bool isCrawling();
    void playAnm(s32 anmIdx, f32 blend);

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectLadybug_c);
    /* 0xA70 */ EGG::Quatf mQuat;
    /* 0xA80 */ bool mIsBlocked; // Could not move further along the surface
    /* 0xA81 */ u8 mIsReturning;
    /* 0xA84 */ s32 mTimer;
    /* 0xA88 */ s32 mStep;
    /* 0xA8C */ mAng mTargetAngle;
    /* 0xA8E */ s8 mTurnSign;
    /* 0xA90 */ s32 mTurnTimer;
    /* 0xA94 */ s32 mWanderTimer;
    /* 0xA98 */ s32 mWallCheckTimer;
    /* 0xA9C */ f32 mTargetSpeed;
    /* 0xAA0 */ f32 mHeightOffset;
    /* 0xAA4 */ s32 mEscapeCount; // Flies away at 0
    /* 0xAA8 */ s32 mAnmIdx;
    /* 0xAAC */ mVec3_c mLineStart;
    /* 0xAB8 */ mVec3_c mLineEnd;
    /* 0xAC4 */ mVec3_c mWallPos;
};

#endif
