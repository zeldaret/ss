#include "d/a/d_a_insect_butterfly.h"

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
#include "toBeSorted/event_manager.h"

const f32 dAcInsectButterfly_HIO_c::sMoveSpeed = 5.0f;
const f32 dAcInsectButterfly_HIO_c::sEscapeSpeed = 12.0f;
const s16 dAcInsectButterfly_HIO_c::sEscapeTime = 60;
const f32 dAcInsectButterfly_HIO_c::sLastEscapeSpeed = 17.0f;
const s16 dAcInsectButterfly_HIO_c::sLastEscapeTime = 150;
const f32 dAcInsectButterfly_HIO_c::sEscapeRadiusWalk = 100.0f;
const f32 dAcInsectButterfly_HIO_c::sEscapeRadiusRun = 400.0f;
const f32 dAcInsectButterfly_HIO_c::sBugNetRadius = 250.0f;
const s16 dAcInsectButterfly_HIO_c::sMoveTurnSpeed = 3000;
const f32 dAcInsectButterfly_HIO_c::sScale = 1.3f;
const f32 dAcInsectButterfly_HIO_c::sAttentionDist = 600.0f;
const f32 dAcInsectButterfly_HIO_c::sRollCrashDist = 0.0f;
const f32 dAcInsectButterfly_HIO_c::field_0x30 = 10.0f;
const f32 dAcInsectButterfly_HIO_c::field_0x34 = 0.0f;
const f32 dAcInsectButterfly_HIO_c::sFlyHeight = 150.0f;

static const char *sArcNames[] = {"InsectButterfly"};
static const char *sMdlNames[] = {"InsectButterfly"};
static const char *sAnmNames[] = {"InsectButterfly_wait", "InsectButterfly_fly"};

SPECIAL_ACTOR_PROFILE(INSECT_BUTTERFLY, dAcInsectButterfly_c, fProfile::INSECT_BUTTERFLY, 0x16E, 0, 3);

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

STATE_DEFINE(dAcInsectButterfly_c, Move);
STATE_DEFINE(dAcInsectButterfly_c, Escape);
STATE_DEFINE(dAcInsectButterfly_c, Fly);
STATE_DEFINE(dAcInsectButterfly_c, Finalize);
STATE_DEFINE(dAcInsectButterfly_c, Dead);

bool dAcInsectButterfly_c::createHeap() {
    void *file = getOarcResFile(sArcNames[0]);
    if (!mMdl.create(file, sMdlNames[0], sAnmNames[1], &mAllocator, 0x120)) {
        return false;
    }
    mMdl.setAnm(sAnmNames[1], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setFrame(cM::rndF(mMdl.getAnm().getEndFrame() - 1.0f));
    mMdl.setRate(1.0f);
    mAnmIdx = 1;
    return true;
}

int dAcInsectButterfly_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectButterfly_c, 0x1000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(0.0f, 30.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = 0.0f;
    mMaxFallSpeed = -40.0f;
    mStateMgr.changeState(StateID_Move);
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
    mTagHeight = tag->mPosition.y;
    mPosition.y = 30.0f + (150.0f + mTagHeight);
    mHomePos = mAreaCenter;
    mHomeRadius = radius;
    mEscapeCount = 4;
    field_0xA7C = 1;

    mMdl.getModel().setScale(1.3f, 1.3f, 1.3f);
    mObjAcch.SetGndThinCellingOff();
    mObjAcch.SetWaterNone();
    mViewClipIdx = getFromParams(0, 0xFF);
    return SUCCEEDED;
}

int dAcInsectButterfly_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectButterfly_c::actorExecute() {
    checkArea();
    if (checkHit(mCcSph)) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) && mStateMgr.isState(StateID_Move)) {
        mStateMgr.changeState(StateID_Escape);
    } else if (mForceEscape && (mStateMgr.isState(StateID_Move) || mStateMgr.isState(StateID_Escape))) {
        mStateMgr.changeState(StateID_Fly);
    } else if (mPosition.y < mAreaCenter.y - 10000.0f) {
        deleteRequest();
    }

    updateBugNetSwing();
    mStateMgr.executeState();
    mObjAcch.CrrPos(*dBgS::GetInstance());
    mGroundH = mObjAcch.GetGroundH();
    mCcSph.SetC(mPosition);
    dCcS::GetInstance()->Set(&mCcSph);
    addAttentionTarget();
    updateMatrix();
    return SUCCEEDED;
}

int dAcInsectButterfly_c::draw() {
    drawModel(&mMdl.getModel());
    if (mGroundH != -1000000000.0f) {
        mSphere_c sph(mVec3_c(0.0f, 25.0f, 0.0f), 25.0f);
        drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y - mGroundH);
    }
    return SUCCEEDED;
}

void dAcInsectButterfly_c::initializeState_Move() {
    playAnm(1, 4.0f);
    mMdl.setRate(1.3f);
    mTimer = cM::rndInt(30) + 120;
    mStep = 0;
    if (!mIsOutOfArea && cM::rnd() < 0.9f) {
        mTargetAngle = cM::rndFX(65535.0f);
    }
    cM3dGPla pla;
    if (checkWall(&pla, 100.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 8;
}
void dAcInsectButterfly_c::executeState_Move() {
    s32 zero = 0;
    mMdl.setRate(1.3f + 0.1f * zero);
    searchSpore();
    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Escape);
        return;
    }

    updateTargetAngle();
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
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 3000, 100);
    mRotation.y = mAngle.y;
    sLib::addCalcAngle(mAngle.x.ref(), mTargetPitch, 4, 0x1000);

    f32 speed = 5.0f;
    if (mIsAttracted && !mIsInSporeRange) {
        speed *= 2.0f;
        mMdl.setRate(1.5f);
    } else {
        mMdl.setRate(1.0f);
    }
    sLib::addCalc(&mSpeed, speed, 0.2f, 5.0f, 1.0f);

    mVec3_c move = mVec3_c::Ez * mSpeed;
    mMtx_c mtx;
    mtx.ZXYrotS(mAngle.x, mAngle.y, mAngle.z);
    mtx.multVec(move, move);
    mPosition += move;
    mMdl.play();
}
void dAcInsectButterfly_c::finalizeState_Move() {}

void dAcInsectButterfly_c::initializeState_Escape() {
    playAnm(1, 4.0f);
    mMdl.setRate(2.0f);
    mStep = 0;
    if (mEscapeCount != 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = 150;
        mEscapeSpeed = 17.0f;
    } else {
        mTimer = 60;
        mEscapeSpeed = 12.0f;
    }
    mAng angleToLink = getXZAngleToPlayer();
    s32 rnd = (s16)cM::rndFX(8192.0f);
    mTargetAngle = angleToLink + 0x7FFF + rnd;
    cM3dGPla pla;
    if (checkWall(&pla, 300.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 5;
    mTurnTimer = cM::rndInt(5);
    mFleeTimer = 40;
}
void dAcInsectButterfly_c::executeState_Escape() {
    updateTargetAngle();
    if (mWallCheckTimer > 0) {
        mWallCheckTimer--;
    }
    if (mWallCheckTimer == 0) {
        cM3dGPla pla;
        if (checkWall(&pla, 100.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
        }
        mWallCheckTimer = 5;
    }
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 2600, 100);
    mRotation.y = mAngle.y;
    sLib::addCalcAngle(mAngle.x.ref(), mTargetPitch, 4, 0x1000);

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
        case 3: mStateMgr.changeState(StateID_Move); break;
    }

    mVec3_c move = mVec3_c::Ez * mSpeed;
    mMtx_c mtx;
    mtx.ZXYrotS(mAngle.x, mAngle.y, mAngle.z);
    mtx.multVec(move, move);
    mPosition += move;
    mMdl.play();
}
void dAcInsectButterfly_c::finalizeState_Escape() {}

void dAcInsectButterfly_c::initializeState_Fly() {
    playAnm(1, 4.0f);
    mMdl.setRate(2.0f);
    mTimer = 120;
    mStep = 0;
    mTargetAngle = cM::rndFX(65535.0f);
    cM3dGPla pla;
    if (checkWall(&pla, 300.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 3;
    mGravity = 1.0f;
    mTurnSpeed = 0x300;
}
void dAcInsectButterfly_c::executeState_Fly() {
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
        if (checkWall(&pla, 500.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
            mTurnSpeed *= -1;
        }
        mWallCheckTimer = 3;
    }
    mTargetAngle += mTurnSpeed;
    static const f32 maxSpeedY = 10.0f;
    if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 2600, 100);
    mRotation.y = mAngle.y;
    sLib::addCalc(&mSpeed, mEscapeSpeed, 0.2f, 5.0f, 1.0f);

    mVec3_c move = mVec3_c::Ez * mSpeed;
    mMtx_c mtx;
    mtx.YrotS(mAngle.y);
    mtx.multVec(move, move);
    mVelocity.y += mGravity;
    mPosition += move;
    mPosition.y += mVelocity.y;
    mMdl.play();
}
void dAcInsectButterfly_c::finalizeState_Fly() {}

void dAcInsectButterfly_c::initializeState_Finalize() {
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(ITEM_BLESSED_BUTTERFLY);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(ITEM_BLESSED_BUTTERFLY);
        }
        tag->setCaught(this);
    }
}
void dAcInsectButterfly_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectButterfly_c::finalizeState_Finalize() {}

void dAcInsectButterfly_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    playAnm(1, 0.0f);
    mMdl.setFrame(4.0f);
    mMdl.setRate(0.0f);
    if (mCcSph.ChkTgHit()) {
        dAcObjBase_c *actor = mCcSph.GetTgActor();
        if (actor != nullptr) {
            s16 angle = (actor->mPosition - mPosition).atan2sX_Z();
            mAngle.y = angle + 0x7FFF + cM::rndInt(0x38E);
        }
        mSpeed = 5.0f;
        mVelocity.y = 4.0f;
        mGravity = -1.2f;
        mStep = 0;
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectButterfly_c::executeState_Dead() {
    switch (mStep) {
        case 0:
            sLib::addCalc(&mHeightOffset, 10.0f, 0.1f, 1.0f, 0.1f);
            if (mObjAcch.ChkGroundLanding()) {
                mTimer = 30;
                mStep = 10;
                mSpeed = 0.0f;
                mGravity = 0.0f;
                mVelocity.y = 0.0f;
            } else if (!mObjAcch.ChkGndHit()) {
                calcVelocity();
                mPosition += mVelocity;
                mPosition += mStts.GetCcMove();
            }
            break;
        case 10:
            if (mTimer > 0 && --mTimer == 0) {
                disappear();
            }
            break;
    }
}
void dAcInsectButterfly_c::finalizeState_Dead() {}

void dAcInsectButterfly_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfArea = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    if (mSporeRef.get() != nullptr) {
        if (!mIsOutOfArea) {
            mIsInSporeRange = 1;
        } else {
            mIsInSporeRange = 0;
        }
    }
}

void dAcInsectButterfly_c::updateTargetAngle() {
    bool isEscaping = mStateMgr.isState(StateID_Escape);
    if (mTurnTimer > 0) {
        mTurnTimer--;
    }
    if (mFleeTimer > 0) {
        mFleeTimer--;
    }
    if (mTurnTimer == 0) {
        if ((!mIsOutOfArea || isEscaping) && !isHeadingToSpore()) {
            s16 prevAngle = mRotation.y;
            if (isEscaping && mFleeTimer == 0) {
                mAng angleToLink = getXZAngleToPlayer();
                s32 rnd = (s16)cM::rndFX(8192.0f);
                mRotation.y = angleToLink + 0x7FFF + rnd;
                mFleeTimer = 40;
            } else {
                s32 rnd = (s16)cM::rndFX(7282.0f);
                s16 angle = mTargetAngle;
                mRotation.y = angle + rnd;
            }
            cM3dGPla pla;
            if (checkWall(&pla, 100.0f)) {
                mAng angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
                mRotation.y = *angle.ref() + (s16)cM::rndFX(3641.0f);
            }
            mTargetAngle = mRotation.y;
            mRotation.y = prevAngle;
        } else {
            mAng angle = (mAreaCenter - mPosition).atan2sX_Z();
            mTargetAngle = *angle.ref() + (s16)cM::rndFX(1820.0f);
        }

        if (isEscaping) {
            mTurnTimer = cM::rndInt(3) + 1;
        } else {
            mTurnTimer = cM::rndInt(15) + 1;
        }

        f32 minHeight = mAreaCenter.y;
        if (mGroundH > minHeight) {
            minHeight = mGroundH;
        }
        f32 height = 50.0f + minHeight + cM::rndF(150.0f) - mPosition.y;
        mTargetPitch = -cM::atan2s(height, cM::rndF(200.0f));
    }
}

bool dAcInsectButterfly_c::checkWall(cM3dGPla *pla, f32 distance) {
    mVec3_c start = mPosition;
    mVec3_c end;
    cLib::offsetPos(end, mPosition, mRotation.y, mVec3_c::Ez * distance);
    if (dBgS_ObjLinChk::LineCross(&start, &end, this) && dBgS_ObjLinChk::GetTriPla(pla)) {
        return true;
    }
    return false;
}

void dAcInsectButterfly_c::updateMatrix() {
    f32 rate = 0.25f;
    mMtx_c mtx;
    if (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT) {
        mtx.ZXYrotS(mAng(-0x8000), mRotation.y, mAng(0));
        rate = 0.1f;
    } else {
        mUpDir = mVec3_c::Ey;
        mForwardDir = mVec3_c::Ez;
        mForwardDir.rotY(mAngle.y);
        mSideDir = mUpDir.cross(mForwardDir);
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    }
    if (!cM::isZero(mSpeed)) {
        EGG::Quatf q;
        mtx.toQuat(q);
        mQuat.slerpTo(q, rate, mQuat);
        mtx.fromQuat(mQuat);
    }
    mWorldMtx.transS(mPosition.x, mPosition.y + mHeightOffset, mPosition.z);
    mWorldMtx += mtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);
}

bool dAcInsectButterfly_c::shouldAddAttentionTarget() {
    if (!isLinkUsingBugNet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Move) || mStateMgr.isState(StateID_Escape)) {
        return true;
    }
    return false;
}

void dAcInsectButterfly_c::playAnm(s32 anmIdx, f32 blend) {
    if (mAnmIdx != anmIdx) {
        mAnmIdx = anmIdx;
        mMdl.setAnm(sAnmNames[anmIdx], m3d::PLAY_MODE_4, blend);
    }
}

void dAcInsectButterfly_c::registerInEvent() {
    const char *eventName = EventManager::getCurrentEventName();
    if (eventName != nullptr && strncmp(eventName, "SDGateInOpen", 0x20) == 0) {
        setActorProperty(AC_PROP_0x4);
    }
}

void dAcInsectButterfly_c::unkVirtFunc_0x6C() {
    unsetActorProperty(AC_PROP_0x4);
}
