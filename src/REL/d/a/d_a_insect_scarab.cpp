#include "d/a/d_a_insect_scarab.h"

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
#include "m/m3d/m3d.h"
#include "m/m_mtx.h"
#include "m/m_sphere.h"
#include "s/s_Math.h"

const f32 dAcInsectScarab_HIO_c::sWalkSpeed = 1.0f;
const s16 dAcInsectScarab_HIO_c::sEscapeTime = 120;
const f32 dAcInsectScarab_HIO_c::sEscapeSpeed = 12.0f;
const s16 dAcInsectScarab_HIO_c::sLastEscapeTime = 150;
const f32 dAcInsectScarab_HIO_c::sLastEscapeSpeed = 12.0f;
const f32 dAcInsectScarab_HIO_c::sFlySpeed = 20.0f;
const f32 dAcInsectScarab_HIO_c::sEscapeRadiusWalk = 120.0f;
const f32 dAcInsectScarab_HIO_c::sEscapeRadiusRun = 400.0f;
const f32 dAcInsectScarab_HIO_c::sBugNetRadius = 400.0f;
const f32 dAcInsectScarab_HIO_c::sScale = 1.7f;
const f32 dAcInsectScarab_HIO_c::sAttentionDist = 600.0f;
const s16 dAcInsectScarab_HIO_c::sEscapeTurnSpeed = 1500;
const s16 dAcInsectScarab_HIO_c::sWalkTurnSpeed = 800;
const f32 dAcInsectScarab_HIO_c::sRollCrashDist = 0.0f;

static const char *sArcNames[] = {"InsectScarab"};
static const char *sMdlNames[] = {"InsectScarab"};
static const char *sAnmNames[] = {"InsectScarab_walk", "InsectScarab_fly"};
static const char *sExcrementMdlNames[] = {"InsectScarab_Hun"};

SPECIAL_ACTOR_PROFILE(INSECT_SCARAB, dAcInsectScarab_c, fProfile::INSECT_SCARAB, 0x16F, 0, 3);

static dCcD_SrcSph sSphSrc = {
    /* mObjInf */
    {/* mObjAt */ {0, 0, {0, 0, 0}, 0, 0, 0, 0, CUT_DIR_NONE, 0},
     /* mObjTg */
     {~(AT_TYPE_WIND | AT_TYPE_0x8000 | AT_TYPE_GLITTERING_SPORES | AT_TYPE_0x200000 | AT_TYPE_BEETLE),
      0x111,
      {0, 1, 0x407},
      0,
      CUT_DIR_NONE},
     /* mObjCo */ {0xE9}},
    /* mSphInf */
    {15.0f},
};

STATE_DEFINE(dAcInsectScarab_c, Wait);
STATE_DEFINE(dAcInsectScarab_c, Walk);
STATE_DEFINE(dAcInsectScarab_c, Escape);
STATE_DEFINE(dAcInsectScarab_c, Fly);
STATE_DEFINE(dAcInsectScarab_c, Finalize);
STATE_DEFINE(dAcInsectScarab_c, Excrement);
STATE_DEFINE(dAcInsectScarab_c, Dead);

bool dAcInsectScarab_c::createHeap() {
    void *file = getOarcResFile(sArcNames[0]);
    if (!mMdl.create(file, sMdlNames[0], sAnmNames[0], &mAllocator, 0x130)) {
        return false;
    }
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mAnmIdx = 0;
    nw4r::g3d::ResFile resFile(file);
    nw4r::g3d::ResMdl resMdl = resFile.GetResMdl(sExcrementMdlNames[0]);
    return mExcrementMdl.create(resMdl, &mAllocator, 0x120, 1, nullptr);
}

int dAcInsectScarab_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectScarab_c, 0x1800);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(10.0f, 30.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = -1.0f;
    mMaxFallSpeed = -40.0f;
    mBoundingBox.Set(mVec3_c(-30.0f, -30.0f, -30.0f), mVec3_c(30.0f, 40.0f, 30.0f));
    if (!resetScale()) {
        return FAILED;
    }

    dAcBase_c *tag = mActorNode.get();
    if (tag == nullptr) {
        return FAILED;
    }
    mAreaCenter = tag->mPosition;
    mAreaRadius = dTgInsect_c::SCALE_X * tag->mScale.x;
    mHomePos = mAreaCenter;
    mHomeRadius = mAreaRadius;
    mEscapeCount = 0; // Overwritten at once, but changes the order of the stores
    mEscapeCount = 4;
    mIsAreaBlocked = false;
    mHasExcrement = false;

    mMdl.getModel().setScale(1.7f, 1.7f, 1.7f);
    mExcrementMdl.setScale(1.7f, 1.7f, 1.7f);
    s32 startState = getFromParams(0, 0xF);
    switch (startState) {
        case 0: mStateMgr.changeState(StateID_Wait); break;
        case 1:
            mInvincibleTimer = 5;
            mStateMgr.changeState(StateID_Escape);
            break;
    }
    mObjAcch.SetGndThinCellingOff();
    return SUCCEEDED;
}

int dAcInsectScarab_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectScarab_c::actorExecute() {
    checkArea();
    if (mStateMgr.isState(StateID_Excrement)) {
        mStateMgr.executeState();
        return SUCCEEDED;
    }

    if (checkHit(mCcSph) || checkTrampled()) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (
        mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) &&
        (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk))
    ) {
        mStateMgr.changeState(StateID_Escape);
    }

    updateBugNetSwing();
    mStateMgr.executeState();
    calcVelocity();
    mPosition += mVelocity;
    mPosition += mStts.GetCcMove();
    mObjAcch.CrrPos(*dBgS::GetInstance());

    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr) {
        if (tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
            if (!mObjAcch.ChkGndHit()) {
                unsetActorProperty(AC_PROP_0x1);
            } else {
                setActorProperty(AC_PROP_0x1);
            }
        } else if (mObjAcch.GetGroundH() == -1000000000.0f || mObjAcch.GetGroundH() < mPositionCopy.y - 2000.0f) {
            unsetActorProperty(AC_PROP_0x1);
        } else {
            setActorProperty(AC_PROP_0x1);
        }
    }

    checkBgDeath(mObjAcch);
    mCcSph.SetC(mPosition);
    dCcS::GetInstance()->Set(&mCcSph);
    updateMatrix();
    addAttentionTarget();
    return SUCCEEDED;
}

int dAcInsectScarab_c::draw() {
    if (!mIsOnlyExcrement) {
        drawModel(&mMdl.getModel());
    }
    if (mHasExcrement) {
        drawModel(&mExcrementMdl);
    }
    s32 zero = 0;
    f32 offsetY = 25.0f + zero;
    mSphere_c sph(mVec3_c(0.0f, offsetY, 0.0f), 15.0f + zero);
    drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y - mObjAcch.GetGroundH());
    return SUCCEEDED;
}

void dAcInsectScarab_c::initializeState_Wait() {
    playAnm(0, 4.0f);
    mMdl.setRate(0.0f);
    mSpeed = 0.0f;
    mTimer = cM::rndInt(30) + 60;
    mTargetAngle = mRotation.y;
}
void dAcInsectScarab_c::executeState_Wait() {
    if (mTimer > 0) {
        mTimer--;
    }
    searchSpore();
    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Escape);
    } else if (mTimer == 0 || mIsAttracted) {
        mStateMgr.changeState(StateID_Walk);
    }
    mMdl.play();
}
void dAcInsectScarab_c::finalizeState_Wait() {}

void dAcInsectScarab_c::initializeState_Walk() {
    playAnm(0, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = cM::rndInt(30) + 120;
    if (!mIsOutOfArea) {
        mTargetAngle = cM::rndInt(0x7FFF);
        mWanderTimer = 30;
    } else {
        mWanderTimer = 0;
    }
}
void dAcInsectScarab_c::executeState_Walk() {
    searchSpore();
    updateTargetAngle();
    sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 8, 800);
    mAngle.y = mRotation.y;

    f32 speed = 1.0f;
    if (mIsAttracted && !mIsInSporeRange) {
        speed *= 2.0f;
        mMdl.setRate(1.5f);
    } else {
        mMdl.setRate(1.0f);
    }
    sLib::addCalc(&mSpeed, speed, 0.2f, 5.0f, 1.0f);

    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Escape);
    } else if (mTimer > 0 && --mTimer == 0) {
        if (mSporeRef.get() != nullptr && !mIsInSporeRange) {
            mTimer = 1;
        } else {
            mStateMgr.changeState(StateID_Wait);
        }
    }

    if (mMdl.getAnm().checkFrame(2.0f) || mMdl.getAnm().checkFrame(22.0f) || mMdl.getAnm().checkFrame(42.0f)) {
        startSound(SE_Scarab_WALK);
    } else if (mMdl.getAnm().checkFrame(12.0f) || mMdl.getAnm().checkFrame(32.0f) || mMdl.getAnm().checkFrame(52.0f)) {
        startSound(SE_Scarab_WALK2);
    }
    mMdl.play();
}
void dAcInsectScarab_c::finalizeState_Walk() {}

void dAcInsectScarab_c::initializeState_Escape() {
    playAnm(0, 4.0f);
    mMdl.setRate(2.0f);
    if (mEscapeCount != 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = cM::rndInt(10) + 150;
        mEscapeSpeed = 12.0f;
    } else {
        mTimer = cM::rndInt(10) + 120;
        mEscapeSpeed = 12.0f;
    }
}
void dAcInsectScarab_c::executeState_Escape() {
    if (mObjAcch.ChkGndHit()) {
        updateTargetAngle();
        sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 4, 1500);
        mAngle.y = mRotation.y;
    }
    sLib::addCalc(&mSpeed, mEscapeSpeed, 0.2f, 5.0f, 1.0f);

    if (mTimer > 0 && --mTimer == 0) {
        do {
            if (mEscapeCount != 0) {
                // No code is generated for this, but it keeps the layout of the branches
                mSpeed = mSpeed;
            } else {
                mStateMgr.changeState(StateID_Fly);
                break;
            }
            if (mIsOutOfArea) {
                mVec3_c start = mPosition;
                mVec3_c end = mAreaCenter;
                start.y += 30.0f;
                end.y += 5.0f;
                if (dBgS_ObjLinChk::LineCross(&start, &end, this) && dBgS_ObjLinChk::ChkWall()) {
                    mIsAreaBlocked = true;
                }
            }
            mStateMgr.changeState(StateID_Wait);
        } while (false);
    }

    if (mObjAcch.ChkGndHit()) {
        if (mMdl.getAnm().checkFrame(2.0f) || mMdl.getAnm().checkFrame(22.0f) || mMdl.getAnm().checkFrame(42.0f)) {
            startSound(SE_Scarab_ESCAPE);
        } else if (
            mMdl.getAnm().checkFrame(12.0f) || mMdl.getAnm().checkFrame(32.0f) || mMdl.getAnm().checkFrame(52.0f)
        ) {
            startSound(SE_Scarab_ESCAPE2);
        }
        mMdl.play();
    }
}
void dAcInsectScarab_c::finalizeState_Escape() {}

void dAcInsectScarab_c::initializeState_Fly() {
    unsetActorProperty(AC_PROP_0x2);
    mHoldRotation = true;
    playAnm(1, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = 120;
    mAng angleToLink = getXZAngleToPlayer();
    s32 rnd = (s16)cM::rndFX(3641.0f);
    mTargetAngle = angleToLink + 0x7FFF + rnd;
    mFlyWallCheckTimer = 5;
    mGravity = 0.8f;
    mEscapeSpeed = 20.0f;
}
void dAcInsectScarab_c::executeState_Fly() {
    dropExcrement();
    if (mTimer > 0) {
        mTimer--;
    }
    if (mTimer == 0) {
        mStateMgr.changeState(StateID_Excrement);
    }
    if (mFlyWallCheckTimer > 0) {
        mFlyWallCheckTimer--;
    }
    if (mFlyWallCheckTimer == 0) {
        mVec3_c start(mPosition.x, 10.0f + mPosition.y, mPosition.z);
        mVec3_c end;
        cLib::offsetPos(end, start, mRotation.y, mVec3_c::Ez * 300.0f);
        if (dBgS_ObjLinChk::LineCross(&mPosition, &end, this) && dBgS_ObjLinChk::ChkWall()) {
            cM3dGPla pla;
            if (dBgS_ObjLinChk::GetTriPla(&pla)) {
                s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
                mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
            }
        }
        mFlyWallCheckTimer = 3;
    }
    static const f32 maxSpeedY = 6.0f;
    if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }
    sLib::addCalc(&mSpeed, mEscapeSpeed, 0.2f, 5.0f, 0.5f);
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 8, 0x640);
    mRotation.y = mAngle.y;
    holdSound(SE_Scarab_FLY_LV);
    mMdl.play();
}
void dAcInsectScarab_c::finalizeState_Fly() {}

void dAcInsectScarab_c::initializeState_Finalize() {
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(ITEM_ELDIN_ROLLER);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(ITEM_ELDIN_ROLLER);
        }
        tag->setCaught(this);
    }
}
void dAcInsectScarab_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectScarab_c::finalizeState_Finalize() {}

void dAcInsectScarab_c::initializeState_Excrement() {
    mIsOnlyExcrement = true;
    mWorldMtx.transS(mExcrementPos);
    mPosition = mExcrementPos;
    mGravity = 0.0f;
    mSpeed = 0.0f;
    mVelocity = mVec3_c::Zero;
    setActorProperty(AC_PROP_0x2);
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectScarab_c::executeState_Excrement() {
    if (mObjectActorFlags & 0x2) {
        deleteRequest();
    }
    static const f32 maxDistSq = 1000000.0f;
    if (dAcPy_c::LINK == nullptr ||
        (dAcPy_c::LINK != nullptr && mPosition.squareDistance(dAcPy_c::LINK->mPosition) > maxDistSq)) {
        deleteRequest();
    }
}
void dAcInsectScarab_c::finalizeState_Excrement() {}

void dAcInsectScarab_c::initializeState_Dead() {
    nw4r::g3d::ResMdl resMdl = mMdl.getModel().getResMdl();
    mMdl.getModel().setCullMode(m3d::getMatID(resMdl, "m_baba"), GX_CULL_ALL, false);
    dropExcrement();
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    mMdl.setAnm(sAnmNames[1], m3d::PLAY_MODE_4, 0.0f);
    mMdl.setRate(0.0f);
    if (mDeadCause == DEAD_CAUSE_HIT) {
        if (mCcSph.ChkTgHit()) {
            dAcObjBase_c *actor = mCcSph.GetTgActor();
            if (actor != nullptr) {
                s16 angle = (actor->mPosition - mPosition).atan2sX_Z();
                mAngle.y = angle + 0x7FFF + cM::rndInt(0x38E);
            }
            mSpeed = 4.0f;
            mVelocity.y = 10.0f;
            mGravity = -1.2f;
            mDeadStep = 0;
        }
    } else if (mDeadCause == DEAD_CAUSE_TRAMPLED) {
        mSpeed = 0.0f;
        mTimer = 10;
        mDeadStep = 10;
        startSound(SE_Insect_DEAD);
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectScarab_c::executeState_Dead() {
    switch (mDeadStep) {
        case 0:
            sLib::addCalc(&mHeightOffset, 20.0f, 0.1f, 1.0f, 0.1f);
            if (mObjAcch.ChkGroundLanding()) {
                mTimer = 30;
                mDeadStep = 1;
            }
            break;
        case 1: mSpeed *= 0.7f;
        case 10:
            if (mTimer > 0 && --mTimer == 0) {
                disappear();
            }
            break;
    }
}
void dAcInsectScarab_c::finalizeState_Dead() {}

void dAcInsectScarab_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfArea = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    mHoldRotation = false;
    if (mSporeRef.get() != nullptr) {
        if (!mIsOutOfArea) {
            mIsInSporeRange = 1;
        } else {
            mIsInSporeRange = 0;
        }
    }
}

void dAcInsectScarab_c::updateMatrix() {
    if (!mStateMgr.isState(StateID_Fly)) {
        mRotation.y += 0x7FFF;
    }

    mMtx_c mtx;
    PSMTXIdentity(mtx);
    bool isOnGround = false;
    if (mStateMgr.isState(StateID_Fly)) {
        mUpDir = mVec3_c::Ey;
        mForwardDir = mVec3_c::Ez;
        mForwardDir.rotY(mRotation.y);
        mSideDir = mUpDir.cross(mForwardDir);
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    } else if (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT) {
        mtx.ZXYrotS(mAng(-0x8000), mRotation.y, mAng(0));
    } else {
        cM3dGPla pla;
        if (mObjAcch.ChkGndHit() && dBgS::GetInstance()->GetTriPla(mObjAcch.mGnd, &pla) && calcSurfaceBasis(pla)) {
            mtx.setBase(0, mSideDir);
            mtx.setBase(1, mUpDir);
            mtx.setBase(2, mForwardDir);
        } else {
            mUpDir = mVec3_c::Ey;
            mForwardDir = mVec3_c::Ez;
            mForwardDir.rotY(mRotation.y);
            mSideDir = mUpDir.cross(mForwardDir);
            mtx.setBase(0, mSideDir);
            mtx.setBase(1, mUpDir);
            mtx.setBase(2, mForwardDir);
        }
        mMtx_c rot;
        rot.YrotS(-mRotation.y);
        MTXConcat(rot, mtx, mtx);
        isOnGround = true;
    }

    if (mHoldRotation || cM::isZero(mSpeed)) {
        mtx.fromQuat(mQuat);
    } else {
        EGG::Quatf q;
        mtx.toQuat(q);
        mQuat.slerpTo(q, 0.25f, mQuat);
        mtx.fromQuat(mQuat);
    }
    mWorldMtx.transS(mPosition.x, mPosition.y + mHeightOffset, mPosition.z);
    if (isOnGround) {
        mWorldMtx.YrotM(mRotation.y);
    }
    mWorldMtx += mtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);

    if (!mStateMgr.isState(StateID_Fly)) {
        mRotation.y -= 0x7FFF;
    }
}

bool dAcInsectScarab_c::calcSurfaceBasis(const cM3dGPla &pla) {
    mMtx_c mtx;
    mUpDir = pla.GetN();
    mtx.setAxisRotation(mVec3_c::Ey, mRotation.y.radian_c());
    mtx.multVecSR(mVec3_c::Ez, mForwardDir);
    mSideDir = mUpDir.cross(mForwardDir);
    mForwardDir = mSideDir.cross(mUpDir);
    return mUpDir.normalizeRS() && mForwardDir.normalizeRS() && mSideDir.normalizeRS();
}

bool dAcInsectScarab_c::shouldAddAttentionTarget() {
    if (dAcPy_c::LINK != nullptr && !dAcPy_c::LINK->isUsingBugnet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk) || mStateMgr.isState(StateID_Escape)) {
        return true;
    }
    return false;
}

bool dAcInsectScarab_c::checkTrampled() {
    if (mStateMgr.isState(StateID_Finalize) || mStateMgr.isState(StateID_Fly)) {
        return false;
    }
    return isTrampledByLink();
}

void dAcInsectScarab_c::updateTargetAngle() {
    if (mStateMgr.isState(StateID_Walk)) {
        if (mWanderTimer > 0) {
            mWanderTimer--;
        }
        if (mWanderTimer == 0) {
            if ((!mIsOutOfArea || mIsAreaBlocked) && !isHeadingToSpore()) {
                s16 prevAngle = mRotation.y;
                s32 rnd = (s16)cM::rndFX(7282.0f);
                s16 angle = mTargetAngle;
                mRotation.y = angle + rnd;
                cM3dGPla pla;
                if (checkWall(&pla, 50.0f)) {
                    mAng angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
                    mRotation.y = *angle.ref() + (s16)cM::rndFX(3641.0f);
                }
                mTargetAngle = mRotation.y;
                mRotation.y = prevAngle;
            } else {
                mAng angle = (mAreaCenter - mPosition).atan2sX_Z();
                mTargetAngle = *angle.ref() + (s16)cM::rndFX(1820.0f);
            }
            mWanderTimer = cM::rndInt(10) + 30;
        }
    }

    if (mWallCheckTimer > 0) {
        mWallCheckTimer--;
    }
    if (mWallCheckTimer == 0) {
        f32 distance = 100.0f;
        s16 prevAngle = mRotation.y;
        if (mStateMgr.isState(StateID_Escape)) {
            mRotation.y = getXZAngleToPlayer() + 0x7FFF;
            distance = 200.0f;
        }
        cM3dGPla pla;
        if (checkWall(&pla, distance)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
        } else if (mStateMgr.isState(StateID_Escape)) {
            mTargetAngle = mRotation.y;
        }
        mRotation.y = prevAngle;
        mWallCheckTimer = 8;
    }

    if (mTurnTimer > 0) {
        mTurnTimer--;
    }
    if (mTurnTimer == 0) {
        if (mStateMgr.isState(StateID_Escape)) {
            mTargetAngle += (s16)cM::rndFX(3641.0f);
            mTurnTimer = cM::rndInt(2) + 1;
        } else {
            if (!mIsOutOfArea) {
                mTargetAngle += (s16)cM::rndFX(2731.0f);
            }
            mTurnTimer = 4;
        }
    }
}

bool dAcInsectScarab_c::checkWall(cM3dGPla *pla, f32 distance) {
    mVec3_c start(mPosition.x, 30.0f + mPosition.y, mPosition.z);
    mVec3_c end;
    cLib::offsetPos(end, start, mRotation.y, mVec3_c::Ez * distance);
    if (dBgS_ObjLinChk::LineCross(&start, &end, this) && dBgS_ObjLinChk::ChkWall() && dBgS_ObjLinChk::GetTriPla(pla)) {
        return true;
    }
    return false;
}

void dAcInsectScarab_c::playAnm(s32 anmIdx, f32 blend) {
    if (mAnmIdx != anmIdx) {
        mAnmIdx = anmIdx;
        mMdl.setAnm(sAnmNames[anmIdx], m3d::PLAY_MODE_4, blend);
    }
}

void dAcInsectScarab_c::dropExcrement() {
    if (!mHasExcrement) {
        mMtx_c mtx;
        mMdl.getModel().getNodeWorldMtx(mMdl.getModel().getNodeID("hun"), mtx);
        mtx.getTranslation(mExcrementPos);
        mExcrementPos.y -= 11.0f;
        mtx.transS(mExcrementPos.x, mExcrementPos.y, mExcrementPos.z);
        mtx.YrotM(mRotation.y);
        mExcrementMdl.setLocalMtx(mtx);
        mHasExcrement = true;
    }
}
