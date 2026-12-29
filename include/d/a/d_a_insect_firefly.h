#ifndef D_A_INSECT_FIREFLY_H
#define D_A_INSECT_FIREFLY_H

#include "d/a/d_a_insect.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_shadow.h"
#include "egg/math/eggQuat.h"
#include "m/m3d/m_anmmatclr.h"
#include "m/m3d/m_anmmdl.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"
#include "toBeSorted/d_emitter.h"

// Only the radii and distances are read, the other values are repeated as literals
struct dAcInsectFirefly_HIO_c {
    static const f32 sMoveSpeed;
    static const f32 sGlowMoveSpeed;
    static const f32 sEscapeSpeed;
    static const s16 sEscapeTime;
    static const f32 sLastEscapeSpeed;
    static const s16 sLastEscapeTime;
    static const f32 sEscapeRadiusWalk;
    static const f32 sEscapeRadiusRun;
    static const f32 sBugNetRadius;
    static const s16 sReturnTurnSpeed;
    static const s16 sMoveTurnSpeed;
    static const f32 sScale;
    static const f32 sAttentionDist;
    static const f32 sRollCrashDist;
    static const f32 field_0x34;
    static const f32 field_0x38;
    static const f32 field_0x3C;
    static const f32 field_0x40;
    static const f32 sFlyHeight;
};

class dAcInsectFirefly_c : public dAcOInsect_c {
public:
    dAcInsectFirefly_c() : mStateMgr(*this), field_0xB44(-1) {}
    virtual ~dAcInsectFirefly_c() {}

    virtual bool createHeap() override;
    virtual int create() override;
    virtual int doDelete() override;
    virtual int actorExecute() override;
    virtual int draw() override;
    virtual f32 getEscapeRadiusWalk() override {
        return dAcInsectFirefly_HIO_c::sEscapeRadiusWalk;
    }
    virtual f32 getEscapeRadiusRun() override {
        return dAcInsectFirefly_HIO_c::sEscapeRadiusRun;
    }
    virtual f32 getBugNetRadius() override {
        return dAcInsectFirefly_HIO_c::sBugNetRadius;
    }
    virtual f32 getAttentionDist() override {
        return dAcInsectFirefly_HIO_c::sAttentionDist;
    }
    virtual f32 getRollCrashDistSq() override {
        return 0.0f;
    }
    virtual bool shouldAddAttentionTarget() override;

    STATE_FUNC_DECLARE(dAcInsectFirefly_c, Move);
    STATE_FUNC_DECLARE(dAcInsectFirefly_c, Escape);
    STATE_FUNC_DECLARE(dAcInsectFirefly_c, Fly);
    STATE_FUNC_DECLARE(dAcInsectFirefly_c, Finalize);
    STATE_FUNC_DECLARE(dAcInsectFirefly_c, Dead);

private:
    void checkArea();
    void updateTargetAngle();
    bool checkWall(cM3dGPla *pla, f32 distance);
    f32 getMinHeight() const;
    f32 getMaxHeight() const;
    void updateMatrix();
    void playAnm(s32 anmIdx, f32 blend);
    s32 getGlowAlpha() const;

    /* 0x468 */ nw4r::g3d::ResFile mResFile;
    /* 0x46C */ m3d::mdlAnmChr mMdl;
    /* 0x4D4 */ m3d::anmMatClr_c mAnmClr;
    /* 0x500 */ dShadowCircle_c mShadow;
    /* 0x508 */ dBgS_AcchCir mAcchCir;
    /* 0x564 */ dBgS_ObjAcch mObjAcch;
    /* 0x914 */ dCcD_Sph mCcSph;
    /* 0xA64 */ STATE_MGR_DECLARE(dAcInsectFirefly_c);
    /* 0xAA0 */ s32 mStep;
    /* 0xAA4 */ s32 mTimer;
    /* 0xAA8 */ u8 _0xAA8[0xAAC - 0xAA8];
    /* 0xAAC */ s32 field_0xAAC;
    /* 0xAB0 */ s32 mWallCheckTimer;
    /* 0xAB4 */ s32 mTurnTimer;
    /* 0xAB8 */ s32 field_0xAB8;
    /* 0xABC */ s32 mGlowTimer;
    /* 0xAC0 */ u8 mIsGlowing;
    /* 0xAC2 */ mAng mTargetAngle;
    /* 0xAC4 */ u8 _0xAC4[0xACC - 0xAC4];
    /* 0xACC */ f32 mTagHeight;
    /* 0xAD0 */ f32 mTargetSpeed;
    /* 0xAD4 */ f32 mHeightOffset;
    /* 0xAD8 */ u8 _0xAD8[0xAE0 - 0xAD8];
    /* 0xAE0 */ f32 mTargetHeight;
    /* 0xAE4 */ u8 _0xAE4[0xAE8 - 0xAE4];
    /* 0xAE8 */ EGG::Quatf mQuat;
    /* 0xAF8 */ u8 mEscapeCount; // Flies away at 0
    /* 0xAF9 */ u8 mGlowDelay;
    /* 0xAFC */ s32 mAnmIdx;
    /* 0xB00 */ mAng mTargetPitch;
    /* 0xB04 */ dEmitter_c mGlowEffect;
    /* 0xB38 */ u8 _0xB38[0xB44 - 0xB38];
    /* 0xB44 */ s32 field_0xB44; // Never used, only set in the constructor
    /* 0xB48 */ u8 _0xB48[0xB54 - 0xB48];
};

#endif
