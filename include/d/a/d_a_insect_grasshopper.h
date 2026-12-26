#ifndef D_A_INSECT_GRASSHOPPER_H
#define D_A_INSECT_GRASSHOPPER_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// One set per species. Never read, the values are repeated as literals
struct dAcInsectGrasshopper_HIO_c {
    f32 mWalkSpeed;
    s16 mJumpCount;
    s16 mJumpTime;
    f32 mJumpSpeed;
    f32 mJumpSpeedY;
    s16 mLastJumpCount;
    s16 mLastJumpTime;
    f32 mFlySpeed;
    f32 mEscapeRadiusWalk;
    f32 mEscapeRadiusRun;
    f32 mBugNetRadius;
    f32 mScale;
    f32 mAttentionDist;
    s16 mTurnSpeed;

    static const dAcInsectGrasshopper_HIO_c sHio[2];
    static const f32 field_0x60;
};

class dAcInsectGrasshopper_c : public dAcOInsect_c {
public:
    dAcInsectGrasshopper_c() : mStateMgr(*this) {}
    virtual ~dAcInsectGrasshopper_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual f32 getEscapeRadiusWalk() override;
    virtual f32 getEscapeRadiusRun() override;
    virtual f32 getBugNetRadius() override;
    virtual f32 getAttentionDist() override;
    virtual f32 getRollCrashDistSq() override {
        return 0.0f;
    }
    virtual bool shouldAddAttentionTarget() override;
    virtual bool checkTrampled() override;

    STATE_FUNC_DECLARE(dAcInsectGrasshopper_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectGrasshopper_c, Walk);
    STATE_FUNC_DECLARE(dAcInsectGrasshopper_c, Jump);
    STATE_FUNC_DECLARE(dAcInsectGrasshopper_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectGrasshopper_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectGrasshopper_c, Dead);

private:
    enum Type_e {
        TYPE_GRASSHOPPER,
        TYPE_MANTIS,
    };

    Type_e getType() {
        return (Type_e)getFromParams(28, 0xF);
    }

    void checkArea();
    void updateTargetAngle();
    void updateMatrix();
    bool calcSurfaceBasis(const cM3dGPla &pla);
    bool checkWall(cM3dGPla *pla, f32 distance);
    void playAnm(s32 anmIdx, f32 blend, bool force);
    const char *getAnmName(s32 anmIdx);
    f32 getWalkSpeed();
    s32 getJumpTime();
    s32 getJumpCount();
    f32 getJumpSpeed();
    f32 getJumpSpeedY();
    s32 getLastJumpCount();
    s32 getLastJumpTime();
    f32 getFlySpeed();
    s32 getTurnSpeed();

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectGrasshopper_c);
    /* 0xA70 */ EGG::Quatf mQuat;
    /* 0xA80 */ s32 mTimer;
    /* 0xA84 */ mAng mTargetAngle;
    /* 0xA86 */ u8 mJumpCount;
    /* 0xA87 */ u8 mEscapeCount; // Flies away at 0
    /* 0xA88 */ u8 mStep;
    /* 0xA8C */ s32 mWallCheckTimer;
    /* 0xA90 */ s32 mWanderTimer;
    /* 0xA94 */ u8 mIsAreaBlocked;
    /* 0xA95 */ u8 mIsJumping;
    /* 0xA96 */ u8 mSnapRotation; // Turns at once instead of blending, for one frame
    /* 0xA98 */ s32 mAnmIdx;
    /* 0xA9C */ f32 mHeightOffset;
};

#endif
