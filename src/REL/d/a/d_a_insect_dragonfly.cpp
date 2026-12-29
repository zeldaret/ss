#include "d/a/d_a_insect_dragonfly.h"

#include "c/c_lib.h"
#include "c/c_math.h"
#include "d/a/d_a_player.h"
#include "d/a/npc/d_a_npc_insect_capture_game_kobun.h"
#include "d/col/bg/d_bg_s.h"
#include "d/col/bg/d_bg_s_lin_chk.h"
#include "d/col/cc/d_cc_s.h"
#include "d/snd/d_snd_wzsound.h"
#include "d/t/d_t_insect.h"
#include "f/f_manager.h"
#include "m/m_mtx.h"
#include "m/m_sphere.h"
#include "s/s_Math.h"

const f32 dAcInsectDragonfly_HIO_c::sMoveSpeed = 5.0f;
const f32 dAcInsectDragonfly_HIO_c::sEscapeSpeed = 30.0f;
const s16 dAcInsectDragonfly_HIO_c::sEscapeTime = 15;
const f32 dAcInsectDragonfly_HIO_c::sLastEscapeSpeed = 22.0f;
const s16 dAcInsectDragonfly_HIO_c::sLastEscapeTime = 180;
const f32 dAcInsectDragonfly_HIO_c::sEscapeRadiusWalk = 100.0f;
const f32 dAcInsectDragonfly_HIO_c::sEscapeRadiusRun = 400.0f;
const f32 dAcInsectDragonfly_HIO_c::sBugNetRadius = 250.0f;
const f32 dAcInsectDragonfly_HIO_c::sScale = 1.3f;
const f32 dAcInsectDragonfly_HIO_c::sAttentionDist = 600.0f;
const f32 dAcInsectDragonfly_HIO_c::sRollCrashDist = 0.0f;
const f32 dAcInsectDragonfly_HIO_c::field_0x2C = 10.0f;
const f32 dAcInsectDragonfly_HIO_c::field_0x30 = 0.0f;
const f32 dAcInsectDragonfly_HIO_c::sFlyHeight = 150.0f;

static const char *sArcNames[] = {"InsectDragonfly"};
static const char *sMdlNames[] = {"InsectDragonfly"};
static const char *sAnmNames[] = {"InsectDragonfly_fly"};

SPECIAL_ACTOR_PROFILE(INSECT_DRAGONFLY, dAcInsectDragonfly_c, fProfile::INSECT_DRAGONFLY, 0x169, 0, 3);

static dCcD_SrcSph sSphSrc = {
    /* mObjInf */
    {/* mObjAt */ {0, 0, {0, 0, 0}, 0, 0, 0, 0, CUT_DIR_NONE, 0},
     /* mObjTg */
     {~(AT_TYPE_WIND | AT_TYPE_0x8000 | AT_TYPE_GLITTERING_SPORES | AT_TYPE_0x200000 | AT_TYPE_BEETLE),
      0x200111,
      {0, 1, 0x407},
      0,
      CUT_DIR_NONE},
     /* mObjCo */ {0xE9}},
    /* mSphInf */
    {30.0f},
};

STATE_DEFINE(dAcInsectDragonfly_c, Wait);
STATE_DEFINE(dAcInsectDragonfly_c, Move);
STATE_DEFINE(dAcInsectDragonfly_c, Escape);
STATE_DEFINE(dAcInsectDragonfly_c, Fly);
STATE_DEFINE(dAcInsectDragonfly_c, Finalize);
STATE_DEFINE(dAcInsectDragonfly_c, Dead);

bool dAcInsectDragonfly_c::createHeap() {
    void *file = getOarcResFile(sArcNames[0]);
    return mMdl.create(file, sMdlNames[0], sAnmNames[0], &mAllocator, 0x120);
}

int dAcInsectDragonfly_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectDragonfly_c, 0x1000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(0.0f, 40.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = 0.0f;
    mMaxFallSpeed = -40.0f;
    mStateMgr.changeState(StateID_Wait);
    mBoundingBox.Set(mVec3_c(-40.0f, -150.0f, -40.0f), mVec3_c(40.0f, 40.0f, 40.0f));
    if (!resetScale()) {
        return FAILED;
    }
    mObjAcch.SetRoofNone();
    mObjAcch.SetWaterNone();
    mObjAcch.CrrPos(*dBgS::GetInstance());
    mGroundH = mObjAcch.GetGroundH();

    dAcBase_c *tag = mActorNode.get();
    if (tag == nullptr) {
        return FAILED;
    }
    mAreaCenter = tag->mPosition;
    f32 radius = dTgInsect_c::SCALE_X * tag->mScale.x;
    mAreaRadius = radius;
    mAreaHeight = dTgInsect_c::SCALE_Y * tag->mScale.y;
    mPosition.y = 30.0f + (150.0f + tag->mPosition.y);
    mTargetBobSpeed = 1.2f;
    mHomePos = mAreaCenter;
    mHomeRadius = radius;
    mEscapeCount = 4;

    mMdl.getModel().setScale(1.3f, 1.3f, 1.3f);
    mObjAcch.SetGndThinCellingOff();
    return SUCCEEDED;
}

int dAcInsectDragonfly_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectDragonfly_c::actorExecute() {
    checkArea();
    if (checkHit(mCcSph)) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (
        mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) &&
        (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Move))
    ) {
        mStateMgr.changeState(StateID_Escape);
    } else if (mPosition.y < mAreaCenter.y - 10000.0f) {
        deleteRequest();
    }

    updateBugNetSwing();
    mPrevRotY = mRotation.y;
    mStateMgr.executeState();
    if (!mStateMgr.isState(StateID_Finalize) && !mStateMgr.isState(StateID_Dead)) {
        f32 groundH = mObjAcch.GetGroundH();
        if (groundH < mAreaCenter.y) {
            groundH = mAreaCenter.y;
        }
        if (groundH == -1000000000.0f) {
            mBaseHeight = mAreaCenter.y;
        } else {
            mBaseHeight = groundH;
        }

        s32 zero = 0;
        f32 unused = 10.0f + zero;
        f32 bobSpeed = 1.2f + 0.1f * zero;
        f32 ratio = 0.1f + 0.01f * zero;
        f32 maxStep = 0.15f + 0.01f * zero;
        f32 minStep = 0.03f + 0.01f * zero;
        if (mBobOffset > 15.0f) {
            bobSpeed *= -1.0f;
            mTargetBobSpeed = bobSpeed;
        } else if (mBobOffset < -15.0f) {
            mTargetBobSpeed = bobSpeed;
        }
        sLib::addCalc(&mBobSpeed, mTargetBobSpeed, ratio, maxStep, minStep);
        mBobOffset += mBobSpeed;
        sLib::addCalc(&mPosition.y, 150.0f + mBaseHeight, 0.05f, 5.0f, 0.5f);
    }

    calcVelocity();
    mPosition += mVelocity;
    mPosition += mStts.GetCcMove();
    mObjAcch.CrrPos(*dBgS::GetInstance());
    mGroundH = mObjAcch.GetGroundH();
    mVec3_c center(mPosition.x, mPosition.y + mBobOffset, mPosition.z);
    mCcSph.SetC(mPosition);
    dCcS::GetInstance()->Set(&mCcSph);
    addAttentionTarget();
    updateMatrix();
    return SUCCEEDED;
}

int dAcInsectDragonfly_c::draw() {
    drawModel(&mMdl.getModel());
    if (mGroundH != -1000000000.0f) {
        s32 zero = 0;
        f32 offsetY = 25.0f + zero;
        mSphere_c sph(mVec3_c(0.0f, offsetY, 0.0f), 25.0f + zero);
        drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y + mBobOffset - mGroundH);
    }
    return SUCCEEDED;
}

void dAcInsectDragonfly_c::initializeState_Wait() {
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mTimer = cM::rndInt(100) + 200;
}
void dAcInsectDragonfly_c::executeState_Wait() {
    searchSpore();
    if (mTimer > 0) {
        mTimer--;
    }
    mMdl.play();
    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Escape);
    } else if (mTimer == 0 || mIsAttracted) {
        mStateMgr.changeState(StateID_Move);
    }
}
void dAcInsectDragonfly_c::finalizeState_Wait() {}

void dAcInsectDragonfly_c::initializeState_Move() {
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mTimer = cM::rndInt(20) + 100;
    mStep = 0;
    if (!mIsFarFromArea && cM::rnd() < 0.9f) {
        mTargetAngle = cM::rndFX(65535.0f);
    }
    cM3dGPla pla;
    if (checkWall(&pla, 100.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 8;
}
void dAcInsectDragonfly_c::executeState_Move() {
    searchSpore();
    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Escape);
        return;
    }

    if (mWallCheckTimer > 0) {
        mWallCheckTimer--;
    }
    if (mWallCheckTimer == 0) {
        cM3dGPla pla;
        if (checkWall(&pla, 100.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
            mTimer = cM::rndInt(20) + 100;
        }
        mWallCheckTimer = 8;
    }
    updateTargetAngle();
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 2600, 100);
    mRotation.y = mAngle.y;

    switch (mStep) {
        case 0: {
            f32 speed = 5.0f;
            if (mIsAttracted && !mIsInSporeRange) {
                speed *= 2.0f;
                mMdl.setRate(1.5f);
            } else {
                mMdl.setRate(1.0f);
            }
            if (cM::isZero(sLib::addCalc(&mSpeed, speed, 0.2f, 5.0f, 1.0f))) {
                mStep = 1;
            }
            break;
        }
        case 1:
            if (mTimer > 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                mStep = 2;
            }
            break;
        case 2:
            if (cM::isZero(sLib::addCalc(&mSpeed, 0.0f, 0.1f, 1.5f, 0.3f))) {
                mStep = 3;
            }
            break;
        case 3:
            mSpeed = 0.0f;
            mStateMgr.changeState(StateID_Wait);
            break;
    }
    mMdl.play();
}
void dAcInsectDragonfly_c::finalizeState_Move() {}

void dAcInsectDragonfly_c::initializeState_Escape() {
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mStep = 0;
    if (mEscapeCount != 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = 180;
        mEscapeSpeed = 22.0f;
    } else {
        mTimer = 15;
        mEscapeSpeed = 30.0f;
    }
    mAng angleToLink = getXZAngleToPlayer();
    s32 rnd = (s16)cM::rndFX(8192.0f);
    mTargetAngle = angleToLink + 0x7FFF + rnd;
    cM3dGPla pla;
    if (checkWall(&pla, 300.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 8;
    mTurnTimer = 40;
}
void dAcInsectDragonfly_c::executeState_Escape() {
    if (mTurnTimer > 0) {
        mTurnTimer--;
    }
    if (mTurnTimer == 0) {
        mAng angleToLink = getXZAngleToPlayer();
        s32 rnd = (s16)cM::rndFX(8192.0f);
        mTargetAngle = angleToLink + 0x7FFF + rnd;
        mTurnTimer = 40;
    }
    if (mWallCheckTimer > 0) {
        mWallCheckTimer--;
    }
    if (mWallCheckTimer == 0) {
        cM3dGPla pla;
        if (checkWall(&pla, 300.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
        }
        mWallCheckTimer = 3;
    }
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 2600, 100);
    mRotation.y = mAngle.y;

    switch (mStep) {
        case 0:
            if (cM::isZero(sLib::addCalc(&mSpeed, mEscapeSpeed, 0.2f, 5.0f, 1.0f))) {
                mStep = 1;
            }
            break;
        case 1:
            if (mTimer > 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                if (mEscapeCount == 0) {
                    mStateMgr.changeState(StateID_Fly);
                } else {
                    mStep = 2;
                }
            }
            break;
        case 2:
            if (cM::isZero(sLib::addCalc(&mSpeed, 0.0f, 0.1f, 1.5f, 0.3f))) {
                mStep = 3;
            }
            break;
        case 3:
            mSpeed = 0.0f;
            mStateMgr.changeState(StateID_Wait);
            break;
    }
    mMdl.play();
}
void dAcInsectDragonfly_c::finalizeState_Escape() {}

void dAcInsectDragonfly_c::initializeState_Fly() {
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mTimer = 120;
    mStep = 0;
    mTargetAngle = cM::rndFX(65535.0f);
    cM3dGPla pla;
    if (checkWall(&pla, 300.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 8;
    mGravity = 1.0f;
}
void dAcInsectDragonfly_c::executeState_Fly() {
    if (mTimer > 0) {
        mTimer--;
    }
    if (mTimer == 0) {
        deleteRequest();
    }
    if (mWallCheckTimer > 0) {
        mWallCheckTimer--;
    }
    if (mWallCheckTimer == 0) {
        cM3dGPla pla;
        if (checkWall(&pla, 300.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
        }
        mWallCheckTimer = 8;
    }
    static const f32 maxSpeedY = 10.0f;
    if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 2600, 100);
    mRotation.y = mAngle.y;
    sLib::addCalc(&mSpeed, mEscapeSpeed, 0.2f, 5.0f, 1.0f);
    mMdl.play();
}
void dAcInsectDragonfly_c::finalizeState_Fly() {}

void dAcInsectDragonfly_c::initializeState_Finalize() {
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(ITEM_GERUDO_DRAGONFLY);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(ITEM_GERUDO_DRAGONFLY);
        }
        tag->setCaught(this);
    }
}
void dAcInsectDragonfly_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectDragonfly_c::finalizeState_Finalize() {}

void dAcInsectDragonfly_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(0.0f);
    if (mCcSph.ChkTgHit()) {
        dAcObjBase_c *actor = mCcSph.GetTgActor();
        if (actor != nullptr) {
            s16 angle = (actor->mPosition - mPosition).atan2sX_Z();
            mAngle.y = angle + 0x7FFF + cM::rndInt(0x38E);
        }
        mSpeed = 4.0f;
        mVelocity.y = 8.0f;
        mGravity = -1.2f;
        mStep = 0;
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectDragonfly_c::executeState_Dead() {
    switch (mStep) {
        case 0:
            sLib::addCalc(&mHeightOffset, 10.0f, 0.1f, 1.0f, 0.1f);
            if (mObjAcch.ChkGroundLanding()) {
                mTimer = 30;
                mStep = 10;
                mSpeed = 0.0f;
                mGravity = 0.0f;
                mVelocity.y = 0.0f;
            }
            break;
        case 10:
            if (mTimer > 0 && --mTimer == 0) {
                disappear();
            }
            break;
    }
}
void dAcInsectDragonfly_c::finalizeState_Dead() {}

void dAcInsectDragonfly_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsFarFromArea = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    if (mSporeRef.get() != nullptr) {
        if (!mIsFarFromArea) {
            mIsInSporeRange = 1;
        } else {
            mIsInSporeRange = 0;
        }
    }
}

void dAcInsectDragonfly_c::updateTargetAngle() {
    if (mStateMgr.isState(StateID_Move)) {
        if (mTurnTimer > 0) {
            mTurnTimer--;
        }
        if (mTurnTimer == 0) {
            if (!mIsFarFromArea && !isHeadingToSpore()) {
                s16 prevAngle = mRotation.y;
                s32 rnd = (s16)cM::rndFX(7282.0f);
                s16 angle = mTargetAngle;
                mRotation.y = angle + rnd;
                cM3dGPla pla;
                if (checkWall(&pla, 100.0f)) {
                    s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
                    mRotation.y = angle + (s16)cM::rndFX(3641.0f);
                }
                mTargetAngle = mRotation.y;
                mRotation.y = prevAngle;
                mWallCheckTimer = 8;
            } else {
                s16 angle = (mAreaCenter - mPosition).atan2sX_Z();
                mTargetAngle = angle + (s16)cM::rndFX(1820.0f);
            }
            mTurnTimer = 40;
        }
    }
}

bool dAcInsectDragonfly_c::checkWall(cM3dGPla *pla, f32 distance) {
    mVec3_c start(mPosition.x, mPosition.y + mBobOffset, mPosition.z);
    mVec3_c end;
    mWorldMtx.multVec(mVec3_c::Ez * distance, end);
    if (dBgS_ObjLinChk::LineCross(&start, &end, this) && dBgS_ObjLinChk::GetTriPla(pla)) {
        return true;
    }
    return false;
}

void dAcInsectDragonfly_c::updateMatrix() {
    f32 rate = 0.25f;
    mMtx_c mtx;
    mMtx_c sway;
    if (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT) {
        mtx.ZXYrotS(mAng(-0x8000), mRotation.y, mAng(0));
        PSMTXIdentity(sway);
        rate = 0.1f;
    } else {
        mUpDir = mVec3_c::Ey;
        mForwardDir = mVec3_c::Ez;
        mForwardDir.rotY(mAngle.y);

        // Leans into the turns
        static f32 sLeanRatio = 1.5f;
        mMtx_c leanMtx;
        mAng diff = mRotation.y - mPrevRotY;
        diff *= sLeanRatio;
        leanMtx.setAxisRotation(mForwardDir, -diff.radian_c());
        leanMtx.multVec(mUpDir, mUpDir);
        leanMtx.multVec(mForwardDir, mForwardDir);
        mSideDir = mUpDir.cross(mForwardDir);

        mSwayDir += 0x400;
        sLib::addCalcAngle(mSwayAngle.ref(), mTargetSwayAngle, 10, 0x200, 0x40);
        if (mSwayAngle == mTargetSwayAngle) {
            static mAng sSwayAmplitude = 0x500;
            s32 range = 0x200;
            s32 rnd = cM::rndFX(range);
            if (mSwaySign > 0) {
                mTargetSwayAngle = sSwayAmplitude + mAng(rnd);
            } else {
                mTargetSwayAngle = mAng(rnd) - sSwayAmplitude;
            }
            mSwaySign *= -1;
        }
        sway.YrotS(-mSwayDir);
        sway.XrotM(mSwayAngle);
        sway.YrotM(mSwayDir);
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    }
    EGG::Quatf q;
    mtx.toQuat(q);
    mQuat.slerpTo(q, rate, mQuat);
    mtx.fromQuat(mQuat);
    mWorldMtx.transS(mPosition.x, mBobOffset + (mPosition.y + mHeightOffset), mPosition.z);
    mWorldMtx += sway;
    mWorldMtx += mtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);
}

bool dAcInsectDragonfly_c::shouldAddAttentionTarget() {
    if (!isLinkUsingBugNet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Move) || mStateMgr.isState(StateID_Escape)) {
        return true;
    }
    return false;
}

void dAcInsectDragonfly_c::preAttention() {
    mPositionCopy2 = mPosition;
    mPositionCopy2.y += 20.0f + mBobOffset;
    mPositionCopy3 = mPositionCopy2;
}
