#ifndef D_A_INSECT_BEETLE_H
#define D_A_INSECT_BEETLE_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"

// One set per species. Never read, the values are repeated as literals
struct dAcInsectBeetle_HIO_c {
    f32 mWalkSpeed;
    f32 mEscapeSpeed;
    s16 mEscapeTime;
    f32 mLastEscapeSpeed;
    s16 mLastEscapeTime;
    f32 mFlySpeed;
    s16 mGetupTime;
    f32 mEscapeRadiusWalk;
    f32 mEscapeRadiusRun;
    f32 mBugNetRadius;
    f32 mScale;
    f32 mAttentionDist;
    f32 mRollCrashDist;
    s16 mTurnSpeed;

    static const dAcInsectBeetle_HIO_c sHio[2];
    static const f32 field_0x70;
    static const f32 field_0x74;
    static const f32 field_0x78;
};

class dAcInsectBeetle_c : public dAcOInsect_c {
public:
    dAcInsectBeetle_c() : mStateMgr(*this) {}
    virtual ~dAcInsectBeetle_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual void registerInEvent() override;
    virtual void unkVirtFunc_0x6C() override;
    virtual f32 getEscapeRadiusWalk() override;
    virtual f32 getEscapeRadiusRun() override;
    virtual f32 getBugNetRadius() override;
    virtual f32 getAttentionDist() override;
    virtual f32 getRollCrashDistSq() override;
    virtual bool shouldAddAttentionTarget() override;
    virtual void preAttention() override;
    virtual s32 shouldDrawShadow() override;
    virtual bool checkTrampled() override;
    virtual bool checkCaught(cCcD_Obj &col) override;

    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Wait);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Walk);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Fall);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Getup);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, Dead);
    STATE_FUNC_DECLARE(dAcInsectBeetle_c, EscapeChild);

private:
    enum Type_e {
        TYPE_RHINO_BEETLE,
        TYPE_STAG_BEETLE,
    };

    Type_e getType() {
        return (Type_e)getFromParams(28, 0xF);
    }

    void updateMatrix();
    bool attachToWall(const mVec3_c &start, const mVec3_c &end);
    void checkArea();
    void updateTargetAngle();
    bool isCrawling();
    void playAnm(s32 anmIdx, f32 blend);
    const char *getAnmName(s32 anmIdx);
    bool isOnBack();
    f32 getWalkSpeed();
    f32 getEscapeSpeed();
    s32 getEscapeTime();
    f32 getLastEscapeSpeed();
    s32 getLastEscapeTime();
    f32 getFlySpeed();
    s32 getGetupTime();
    f32 getScale();
    s32 getTurnSpeed();

    /* 0x468 */ m3d::mdlAnmChr mMdl;
    /* 0x4D0 */ dShadowCircle_c mShadow;
    /* 0x4D8 */ dBgS_AcchCir mAcchCir;
    /* 0x534 */ dBgS_ObjAcch mObjAcch;
    /* 0x8E4 */ dCcD_Sph mCcSph;
    /* 0xA34 */ STATE_MGR_DECLARE(dAcInsectBeetle_c);
    /* 0xA70 */ EGG::Quatf mQuat;
    /* 0xA80 */ f32 mFlipRate; // Turns over while falling and getting up
    /* 0xA84 */ f32 mFlipRateSpeed;
    /* 0xA88 */ f32 mHeightOffset;
    /* 0xA8C */ mAng mSpinSpeed;
    /* 0xA8E */ mAng mTargetAngle;
    /* 0xA90 */ s8 mTurnSign;
    /* 0xA94 */ s32 mTimer;
    /* 0xA98 */ s32 mWanderTimer;
    /* 0xA9C */ s32 mTurnTimer;
    /* 0xAA0 */ s32 mWallCheckTimer;
    /* 0xAA4 */ f32 mTargetSpeed;
    /* 0xAA8 */ s32 mStep;
    /* 0xAAC */ u8 mIsReturning;
    /* 0xAB0 */ s32 mEscapeCount; // Flies away at 0
    /* 0xAB4 */ u8 field_0xAB4;
    /* 0xAB5 */ bool mIsBlocked; // Could not move further along the surface
    /* 0xAB8 */ s32 mAnmIdx;
    /* 0xABC */ bool mIsOnBugKidTree;
    /* 0xAC0 */ s32 mTreeFallTimer;
    /* 0xAC4 */ mAng mSwayAngle;
    /* 0xAC6 */ mAng mTargetSwayAngle;
    /* 0xAC8 */ mAng mSwayDir;
    /* 0xACA */ mAng field_0xACA;
    /* 0xACC */ s8 mSwaySign;
    /* 0xACD */ bool mIsTreeFlightDone; // Never set
    /* 0xAD0 */ mVec3_c mLineStart;
    /* 0xADC */ mVec3_c mLineEnd;
    /* 0xAE8 */ mVec3_c mWallPos;
};

#endif
