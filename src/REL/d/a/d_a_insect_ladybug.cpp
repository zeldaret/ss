#include "d/a/d_a_insect_ladybug.h"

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

const f32 dAcInsectLadybug_HIO_c::sWalkSpeed = 0.5f;
const f32 dAcInsectLadybug_HIO_c::sEscapeSpeed = 1.3f;
const s16 dAcInsectLadybug_HIO_c::sEscapeTime = 30;
const f32 dAcInsectLadybug_HIO_c::sLastEscapeSpeed = 1.3f;
const s16 dAcInsectLadybug_HIO_c::sLastEscapeTime = 180;
const f32 dAcInsectLadybug_HIO_c::sFlySpeed = 20.0f;
const s16 dAcInsectLadybug_HIO_c::sGetupTime = 150;
const f32 dAcInsectLadybug_HIO_c::sEscapeRadiusWalk = 120.0f;
const f32 dAcInsectLadybug_HIO_c::sEscapeRadiusRun = 400.0f;
const f32 dAcInsectLadybug_HIO_c::sBugNetRadius = 300.0f;
const f32 dAcInsectLadybug_HIO_c::sScale = 2.0f;
const f32 dAcInsectLadybug_HIO_c::sAttentionDist = 600.0f;
const f32 dAcInsectLadybug_HIO_c::sRollCrashDist = 500.0f;
const s16 dAcInsectLadybug_HIO_c::sTurnSpeed = 1200;
const f32 dAcInsectLadybug_HIO_c::field_0x38 = 10.0f;
const f32 dAcInsectLadybug_HIO_c::field_0x3C = 0.0f;

static const char *sArcNames[] = {"InsectLadybug"};
static const char *sMdlNames[] = {"InsectLadybug"};
static const char *sAnmNames[] = {"InsectLadybug_wait", "InsectLadybug_walk", "InsectLadybug_fly"};

SPECIAL_ACTOR_PROFILE(INSECT_LADYBUG, dAcInsectLadybug_c, fProfile::INSECT_LADYBUG, 0x168, 0, 3);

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
    {30.0f},
};

static mVec3_c sUp = mVec3_c::Ey;

STATE_DEFINE(dAcInsectLadybug_c, Wait);
STATE_DEFINE(dAcInsectLadybug_c, Walk);
STATE_DEFINE(dAcInsectLadybug_c, Escape);
STATE_DEFINE(dAcInsectLadybug_c, Fly);
STATE_DEFINE(dAcInsectLadybug_c, Finalize);
STATE_DEFINE(dAcInsectLadybug_c, Dead);

bool dAcInsectLadybug_c::createHeap() {
    void *file = getOarcResFile(sArcNames[0]);
    if (!mMdl.create(file, sMdlNames[0], sAnmNames[1], &mAllocator, 0x120)) {
        return false;
    }
    mMdl.setAnm(sAnmNames[1], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mAnmIdx = 1;
    return true;
}

int dAcInsectLadybug_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectLadybug_c, 0x3000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(50.0f, 50.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = -1.0f;
    mMaxFallSpeed = -40.0f;
    mStateMgr.changeState(StateID_Wait);
    mBoundingBox.Set(mVec3_c(-30.0f, -30.0f, -30.0f), mVec3_c(30.0f, 30.0f, 30.0f));
    if (!resetScale()) {
        return FAILED;
    }

    dAcBase_c *tag = mActorNode.get();
    if (tag == nullptr) {
        return FAILED;
    }
    mAreaCenter = tag->mPosition;
    mAreaRadius = dTgInsect_c::SCALE_X * tag->mScale.x;
    mAreaHeight = dTgInsect_c::SCALE_Y * tag->mScale.y;

    mVec3_c start(tag->mPosition.x, mPosition.y, tag->mPosition.z);
    mVec3_c end = mVec3_c::Ez;
    f32 rnd = cM::rndFX(5461.0f);
    s16 rot = tag->mRotation.y;
    end.rotY(mAng(rot + rnd));
    end *= dTgInsect_c::SCALE_X * tag->mScale.x;
    end += start;
    if (!attachToWall(start, end)) {
        return FAILED;
    }

    mEscapeCount = 3;
    mMdl.getModel().setScale(2.0f, 2.0f, 2.0f);
    mObjAcch.SetGndThinCellingOff();
    return SUCCEEDED;
}

int dAcInsectLadybug_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectLadybug_c::actorExecute() {
    checkArea();
    if (checkHit(mCcSph)) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (
        mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) &&
        (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk))
    ) {
        mStateMgr.changeState(StateID_Fly);
    } else if (mPosition.y < mAreaCenter.y - 10000.0f) {
        deleteRequest();
    }

    if (isCrawling()) {
        mIsBlocked = !moveOnSurface();
    } else if (!mStateMgr.isState(StateID_Dead)) {
        calcVelocity();
        mPosition += mVelocity;
        mPosition += mStts.GetCcMove();
    }

    mStateMgr.executeState();
    mCcSph.SetC(mPosition);
    dCcS::GetInstance()->Set(&mCcSph);
    updateMatrix();
    addAttentionTarget();
    return SUCCEEDED;
}

int dAcInsectLadybug_c::draw() {
    drawModel(&mMdl.getModel());
    return SUCCEEDED;
}

void dAcInsectLadybug_c::initializeState_Wait() {
    playAnm(1, 4.0f);
    mMdl.setRate(0.0f);
    mTimer = cM::rndInt(100) + 200;
    mStep = 0;
    mSpeed = 0.0f;
}
void dAcInsectLadybug_c::executeState_Wait() {
    if (mTimer > 0) {
        mTimer--;
    }
    switch (mStep) {
        case 0:
            if (mTimer == 80) {
                f32 rnd = cM::rnd();
                if (!mIsOutOfArea && rnd < 0.1f) {
                    mStep = 1;
                    mMdl.setRate(1.0f);
                    mTargetAngle += (s16)cM::rndFX(21845.0f);
                    if (rnd < 0.5f) {
                        mTurnSign = 1;
                    } else {
                        mTurnSign = -1;
                    }
                } else {
                    mStep = 2;
                }
            }
            break;
        case 1:
            if (sLib::addCalcAngle2(mRotation.y.ref(), mTargetAngle, mTurnSign * 150, 0x38E, 0xB6) == 0) {
                mTimer = 0;
                mStep = 2;
            }
            break;
    }

    if (checkFrontRollCrash()) {
        mStateMgr.changeState(StateID_Fly);
        return;
    }
    if (checkEscape()) {
        mStateMgr.changeState(StateID_Escape);
        return;
    }
    if (mTimer == 0) {
        mStateMgr.changeState(StateID_Walk);
    }
    mMdl.play();
}
void dAcInsectLadybug_c::finalizeState_Wait() {}

void dAcInsectLadybug_c::initializeState_Walk() {
    playAnm(1, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = cM::rndInt(80) + 80;
    mStep = 0;
}
void dAcInsectLadybug_c::executeState_Walk() {
    if (mIsBlocked) {
        mAng angle = mTargetAngle;
        mStateMgr.changeState(StateID_Wait);
        mTargetAngle = *angle.ref() + 0x31C7;
        mStep = 1;
        return;
    }

    updateTargetAngle();
    sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 15, 1200, 200);
    mAngle.y = mRotation.y;
    sLib::addCalc(&mSpeed, 0.5f, 0.2f, 5.0f, 1.0f);
    if (mTimer > 0 && --mTimer == 0) {
        mStateMgr.changeState(StateID_Wait);
    }
    if (checkFrontRollCrash()) {
        mStateMgr.changeState(StateID_Fly);
        return;
    }
    if (checkEscape()) {
        mStateMgr.changeState(StateID_Escape);
        return;
    }

    if (mMdl.getAnm().checkFrame(3.0f)) {
        startSound(SE_Ladybug_WALK);
    } else if (mMdl.getAnm().checkFrame(15.0f)) {
        startSound(SE_Ladybug_WALK2);
    }
    mMdl.play();
}
void dAcInsectLadybug_c::finalizeState_Walk() {}

void dAcInsectLadybug_c::initializeState_Escape() {
    playAnm(1, 4.0f);
    mMdl.setRate(2.0f);
    mStep = 0;
    if (mEscapeCount > 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = 180;
        mTargetSpeed = 1.3f;
    } else {
        mTimer = 30;
        mTargetSpeed = 1.3f;
    }
}
void dAcInsectLadybug_c::executeState_Escape() {
    updateTargetAngle();
    sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 8, 1200);
    mAngle.y = mRotation.y;

    switch (mStep) {
        case 0:
            if (cM::isZero(sLib::addCalc(&mSpeed, mTargetSpeed, 0.2f, 1.0f, 0.2f))) {
                mStep = 1;
            }
            break;
        case 1:
            if (mTimer > 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                mStep = 2;
            }
            break;
        case 2:
            if (cM::isZero(sLib::addCalc(&mSpeed, 0.0f, 0.2f, 1.0f, 0.2f))) {
                if (mEscapeCount == 0) {
                    mStateMgr.changeState(StateID_Fly);
                } else {
                    mSpeed = 0.0f;
                    mStateMgr.changeState(StateID_Wait);
                }
            }
            break;
    }

    if (checkFrontRollCrash()) {
        mStateMgr.changeState(StateID_Fly);
        return;
    }

    if (mMdl.getAnm().checkFrame(3.0f)) {
        startSound(SE_Ladybug_WALK);
    } else if (mMdl.getAnm().checkFrame(15.0f)) {
        startSound(SE_Ladybug_WALK2);
    }
    mMdl.play();
}
void dAcInsectLadybug_c::finalizeState_Escape() {}

void dAcInsectLadybug_c::initializeState_Fly() {
    playAnm(2, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = 120;
    s16 angle = cM::atan2s(mSurfacePlane.GetN().x, mSurfacePlane.GetN().z);
    mRotation.y = mTargetAngle = mAngle.y = angle + (s16)cM::rndFX(7282.0f);
    mWallCheckTimer = 5;
    mGravity = 0.8f;
    mTargetSpeed = 20.0f;
}
void dAcInsectLadybug_c::executeState_Fly() {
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
        mVec3_c start(mPosition.x, 10.0f + mPosition.y, mPosition.z);
        mVec3_c end;
        cLib::offsetPos(end, start, mTargetAngle, mVec3_c::Ez * 300.0f);
        if (dBgS_ObjLinChk::LineCross(&mPosition, &end, this) && dBgS_ObjLinChk::ChkWall()) {
            cM3dGPla pla;
            if (dBgS_ObjLinChk::GetTriPla(&pla)) {
                s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
                mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
            }
        }
        mWallCheckTimer = 3;
    }

    static const f32 maxSpeedY = 6.0f;
    if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }
    sLib::addCalc(&mSpeed, mTargetSpeed, 0.2f, 5.0f, 0.5f);
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 8, 0x640);
    mRotation.y = mAngle.y;
    holdSound(SE_Ladybug_FLY_LV);
    mMdl.play();
}
void dAcInsectLadybug_c::finalizeState_Fly() {}

void dAcInsectLadybug_c::initializeState_Finalize() {
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(ITEM_VOLCANIC_LADYBUG);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(ITEM_VOLCANIC_LADYBUG);
        }
        tag->setCaught(this);
    }
}
void dAcInsectLadybug_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectLadybug_c::finalizeState_Finalize() {}

void dAcInsectLadybug_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    playAnm(1, 4.0f);
    mMdl.setRate(0.0f);
    if (mCcSph.ChkTgHit()) {
        dAcObjBase_c *actor = mCcSph.GetTgActor();
        if (actor != nullptr) {
            s16 angle = cM::atan2s(mSurfacePlane.GetN().x, mSurfacePlane.GetN().z);
            mAngle.y = angle + cM::rndInt(0x71C);
        }
        mSpeed = 3.5f;
        mVelocity.y = 0.0f;
        mGravity = -1.2f;
        mStep = 0;
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectLadybug_c::executeState_Dead() {
    switch (mStep) {
        case 0:
            sLib::addCalc(&mHeightOffset, 10.0f, 0.1f, 1.0f, 0.1f);
            calcVelocity();
            mPosition += mVelocity;
            mPosition += mStts.GetCcMove();
            mObjAcch.CrrPos(*dBgS::GetInstance());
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
void dAcInsectLadybug_c::finalizeState_Dead() {}

void dAcInsectLadybug_c::updateMatrix() {
    f32 rate = 0.25f;
    mMtx_c mtx;
    PSMTXIdentity(mtx);
    if (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT) {
        mtx.ZXYrotS(mAng(-0x8000), mRotation.y, mAng(0));
        rate = 0.1f;
    } else if (mStateMgr.isState(StateID_Fly)) {
        mUpDir = mVec3_c::Ey;
        mForwardDir = mVec3_c::Ez;
        mForwardDir.rotY(mAngle.y);
        mSideDir = mUpDir.cross(mForwardDir);
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    } else {
        if (mUpDir.normalizeRS() && mForwardDir.normalizeRS() && mSideDir.normalizeRS()) {
            mtx.setBase(0, mSideDir);
            mtx.setBase(1, mUpDir);
            mtx.setBase(2, mForwardDir);
        }
        mMtx_c baseMtx;
        if (mBaseUpDir.normalizeRS() && mBaseForwardDir.normalizeRS() && mBaseSideDir.normalizeRS()) {
            baseMtx.setBase(0, mBaseSideDir);
            baseMtx.setBase(1, mBaseUpDir);
            baseMtx.setBase(2, mBaseForwardDir);
        }
        mSurfaceMtx.transS(mPosition);
        mSurfaceMtx += baseMtx;
    }

    if (!cM::isZero(mSpeed) || mRotation.y != mTargetAngle) {
        EGG::Quatf q;
        mtx.toQuat(q);
        mQuat.slerpTo(q, rate, mQuat);
        mtx.fromQuat(mQuat);
    } else {
        mtx.fromQuat(mQuat);
    }
    mWorldMtx.transS(mPosition.x, mPosition.y + mHeightOffset, mPosition.z);
    mWorldMtx += mtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);
}

bool dAcInsectLadybug_c::attachToWall(const mVec3_c &start, const mVec3_c &end) {
    mVec3_c lineStart = end;
    mVec3_c lineEnd = start;
    if (!dBgS_ObjLinChk::LineCross(&lineStart, &lineEnd, this)) {
        mVec3_c step = start - end;
        step.normalizeRS();
        bool found = false;
        step *= 50.0f;
        for (int i = 0; i < 2; i++) {
            lineStart = lineEnd;
            lineEnd = lineEnd + step;
            if (dBgS_ObjLinChk::LineCross(&lineStart, &lineEnd, this)) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }

    cM3dGPla pla;
    if (!dBgS_ObjLinChk::GetTriPla(&pla)) {
        return false;
    }
    mMaterial = dBgS_ObjLinChk::GetMaterial();
    mPosition = dBgS_ObjLinChk::GetInstance().GetLinEnd();
    mSurfacePlane = pla;
    mUpDir = pla.GetN();

    mMtx_c mtx;
    mtx.setAxisRotation(mUpDir, mRotation.y.radian_c());
    mtx.multVecSR(sUp, mForwardDir);
    mSideDir = mUpDir.cross(mForwardDir);
    mForwardDir = mSideDir.cross(mUpDir);
    if (mUpDir.normalizeRS() && mForwardDir.normalizeRS() && mSideDir.normalizeRS()) {
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    } else {
        return false;
    }
    mtx.toQuat(mQuat);
    mLineStart = start;
    mLineEnd = end;
    mWallPos = mPosition;
    return true;
}

void dAcInsectLadybug_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfAreaRadius = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    mIsOutOfAreaHeight = mPosition.y > mAreaCenter.y + mAreaHeight || mPosition.y < mAreaCenter.y;
    mIsOutOfArea = mIsOutOfAreaRadius || mIsOutOfAreaHeight;
    if (!mIsOutOfArea) {
        mIsReturning = 0;
    }
}

void dAcInsectLadybug_c::updateTargetAngle() {
    if (mIsOutOfArea) {
        if (getReturnAngle(mTargetAngle)) {
            mIsReturning = true;
            mWanderTimer = 150;
        }
    } else {
        if (mWanderTimer > 0) {
            mWanderTimer--;
        }
        if (mWanderTimer == 0) {
            mWanderTimer = cM::rndInt(50) + 100;
            mTargetAngle = cM::rndFX(-182.0f);
        }
    }

    if (!mIsOutOfArea) {
        if (mTurnTimer > 0) {
            mTurnTimer--;
        }
        if (mTurnTimer == 0) {
            if (mStateMgr.isState(StateID_Escape)) {
                mTargetAngle += (s16)cM::rndFX(3641.0f);
                mTurnTimer = 3;
            } else {
                mTargetAngle += (s16)cM::rndFX(2731.0f);
                mTurnTimer = 10;
            }
        }
    }
}

bool dAcInsectLadybug_c::isCrawling() {
    if (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk) || mStateMgr.isState(StateID_Escape)) {
        return true;
    }
    return false;
}

void dAcInsectLadybug_c::playAnm(s32 anmIdx, f32 blend) {
    if (mAnmIdx != anmIdx) {
        mAnmIdx = anmIdx;
        mMdl.setAnm(sAnmNames[anmIdx], m3d::PLAY_MODE_4, blend);
    }
}

void dAcInsectLadybug_c::preAttention() {
    mPositionCopy2 = mPosition;
    mPositionCopy3 = mPosition;
    mPositionCopy3 += mSurfacePlane.GetN() * 10.0f;
}

bool dAcInsectLadybug_c::shouldAddAttentionTarget() {
    if (!isLinkUsingBugNet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Fly) || mStateMgr.isState(StateID_Finalize) || mStateMgr.isState(StateID_Dead)) {
        return false;
    }
    return true;
}
