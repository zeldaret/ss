#include "d/a/d_a_insect_firefly.h"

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

const f32 dAcInsectFirefly_HIO_c::sMoveSpeed = 2.0f;
const f32 dAcInsectFirefly_HIO_c::sGlowMoveSpeed = 4.0f;
const f32 dAcInsectFirefly_HIO_c::sEscapeSpeed = 6.0f;
const s16 dAcInsectFirefly_HIO_c::sEscapeTime = 90;
const f32 dAcInsectFirefly_HIO_c::sLastEscapeSpeed = 8.0f;
const s16 dAcInsectFirefly_HIO_c::sLastEscapeTime = 150;
const f32 dAcInsectFirefly_HIO_c::sEscapeRadiusWalk = 100.0f;
const f32 dAcInsectFirefly_HIO_c::sEscapeRadiusRun = 400.0f;
const f32 dAcInsectFirefly_HIO_c::sBugNetRadius = 250.0f;
const s16 dAcInsectFirefly_HIO_c::sReturnTurnSpeed = 2000;
const s16 dAcInsectFirefly_HIO_c::sMoveTurnSpeed = 500;
const f32 dAcInsectFirefly_HIO_c::sScale = 1.3f;
const f32 dAcInsectFirefly_HIO_c::sAttentionDist = 600.0f;
const f32 dAcInsectFirefly_HIO_c::sRollCrashDist = 0.0f;
const f32 dAcInsectFirefly_HIO_c::field_0x34 = 0.0f;
const f32 dAcInsectFirefly_HIO_c::field_0x38 = 0.0f;
const f32 dAcInsectFirefly_HIO_c::field_0x3C = 10.0f;
const f32 dAcInsectFirefly_HIO_c::field_0x40 = 0.0f;
const f32 dAcInsectFirefly_HIO_c::sFlyHeight = 150.0f;

static const char *sArcNames[] = {"InsectFirefly"};
static const char *sMdlNames[] = {"InsectFirefly"};
static const char *sAnmClrNames[] = {"InsectFirefly_switch"};
static const char *sAnmNames[] = {"InsectFirefly_walk", "InsectFirefly_fly"};

SPECIAL_ACTOR_PROFILE(INSECT_FIREFLY, dAcInsectFirefly_c, fProfile::INSECT_FIREFLY, 0x170, 0, 3);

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

STATE_DEFINE(dAcInsectFirefly_c, Move);
STATE_DEFINE(dAcInsectFirefly_c, Escape);
STATE_DEFINE(dAcInsectFirefly_c, Fly);
STATE_DEFINE(dAcInsectFirefly_c, Finalize);
STATE_DEFINE(dAcInsectFirefly_c, Dead);

bool dAcInsectFirefly_c::createHeap() {
    void *file = getOarcResFile(sArcNames[0]);
    if (!mMdl.create(file, sMdlNames[0], sAnmNames[1], &mAllocator, 0x120)) {
        return false;
    }
    mResFile = nw4r::g3d::ResFile(file);
    nw4r::g3d::ResMdl resMdl = mResFile.GetResMdl(sMdlNames[0]);
    nw4r::g3d::ResAnmClr resAnmClr = mResFile.GetResAnmClr(sAnmClrNames[0]);
    if (!mAnmClr.create(resMdl, resAnmClr, &mAllocator, nullptr, 1)) {
        return false;
    }
    mAnmClr.setRate(1.0f, 0);
    mMdl.setAnm(sAnmNames[1], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setFrame(cM::rndF(mMdl.getAnm().getEndFrame() - 1.0f));
    mMdl.setRate(1.0f);
    mMdl.getModel().setAnm(mAnmClr);
    mAnmIdx = 1;
    return true;
}

int dAcInsectFirefly_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectFirefly_c, 0x2000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(0.0f, 30.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = 0.0f;
    mMaxFallSpeed = -40.0f;
    mStateMgr.changeState(StateID_Move);
    mBoundingBox.Set(mVec3_c(-40.0f, -150.0f, -40.0f), mVec3_c(40.0f, 40.0f, 40.0f));
    mGlowEffect.init(this);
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
    mAreaRadius = dTgInsect_c::SCALE_X * tag->mScale.x;
    mAreaHeight = dTgInsect_c::SCALE_Y * tag->mScale.y;
    mTagHeight = tag->mPosition.y;
    mPosition.y = 30.0f + (150.0f + mTagHeight);
    mTargetHeight = mPosition.y;
    mHomePos = mAreaCenter;
    mHomeRadius = mAreaRadius;
    mEscapeCount = 4;
    field_0xAAC = 1;
    mGlowDelay = cM::rndInt(45);

    mMdl.getModel().setScale(1.3f, 1.3f, 1.3f);
    mObjAcch.SetGndThinCellingOff();
    mObjAcch.SetWaterNone();
    return SUCCEEDED;
}

int dAcInsectFirefly_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectFirefly_c::actorExecute() {
    checkArea();
    if (checkHit(mCcSph)) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) && mStateMgr.isState(StateID_Move)) {
        mStateMgr.changeState(StateID_Escape);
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
    if (mGlowDelay == 0) {
        if (mGlowEffect.hasEmitters() || mAnmClr.checkFrame(0.0f, 0)) {
            if (mGlowEffect.holdEffect(PARTICLE_RESOURCE_ID_MAPPING_396_, mWorldMtx, nullptr, nullptr)) {
                s32 alpha = getGlowAlpha();
                mGlowEffect.setGlobalAlpha(alpha);
            }
        }
        mAnmClr.play();
    }
    return SUCCEEDED;
}

int dAcInsectFirefly_c::draw() {
    drawModel(&mMdl.getModel());
    if (mGroundH != -1000000000.0f) {
        s32 zero = 0;
        f32 offsetY = 25.0f + zero;
        mSphere_c sph(mVec3_c(0.0f, offsetY, 0.0f), 25.0f + zero);
        drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y - mGroundH);
    }
    return SUCCEEDED;
}

void dAcInsectFirefly_c::initializeState_Move() {
    playAnm(1, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = cM::rndInt(30) + 120;
    mStep = 0;
    if (!mIsOutOfArea && cM::rnd() < 0.9f) {
        mTargetAngle = cM::rndFX(65535.0f);
    }
    cM3dGPla pla;
    if (checkWall(&pla, 200.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
    }
    mWallCheckTimer = 8;
    mIsGlowing = false;
    mGlowTimer = cM::rndInt(60);
}
void dAcInsectFirefly_c::executeState_Move() {
    if (mGlowTimer > 0) {
        mGlowTimer--;
    }
    if (mGlowTimer == 0) {
        if (mIsGlowing) {
            mIsGlowing = false;
            mGlowTimer = cM::rndInt(45) + 90;
            mAnmClr.setRate(1.0f, 0);
        } else {
            mIsGlowing = true;
            mGlowTimer = cM::rndInt(10) + 45;
            mAnmClr.setRate(1.0f, 0);
        }
    }
    if (mIsGlowing) {
        if (mAnmClr.checkFrame(0.0f, 0)) {
            mAnmClr.setRate(0.0f, 0);
        }
    } else {
        if (mAnmClr.checkFrame(30.0f, 0)) {
            mAnmClr.setRate(0.0f, 0);
        }
    }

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
        if (checkWall(&pla, 200.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mTargetAngle = angle + (s16)cM::rndFX(3641.0f);
            mTimer = cM::rndInt(20) + 100;
        }
        mWallCheckTimer = 8;
    }
    if (mIsOutOfArea) {
        sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 6, 2000, 100);
    } else {
        sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 50, 500, 10);
    }
    mRotation.y = mAngle.y;
    sLib::addCalcAngle(mAngle.x.ref(), mTargetPitch, 30, 0x200);

    if (mIsGlowing) {
        mTargetSpeed = 4.0f;
    } else {
        mTargetSpeed = 2.0f;
    }
    if (mIsAttracted && !mIsInSporeRange) {
        mTargetSpeed *= 2.0f;
        mMdl.setRate(1.5f);
    } else {
        mMdl.setRate(1.0f);
    }
    sLib::addCalc(&mSpeed, mTargetSpeed, 0.1f, 2.0f, 0.2f);

    mVec3_c move = mVec3_c::Ez * mSpeed;
    mMtx_c mtx;
    mtx.ZXYrotS(mAngle.x, mAngle.y, mAngle.z);
    mtx.multVec(move, move);
    mPosition += move;
    mMdl.play();
}
void dAcInsectFirefly_c::finalizeState_Move() {}

void dAcInsectFirefly_c::initializeState_Escape() {
    playAnm(1, 4.0f);
    mMdl.setRate(1.0f);
    mStep = 0;
    if (mEscapeCount != 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = 150;
        mTargetSpeed = 8.0f;
    } else {
        mTimer = 90;
        mTargetSpeed = 6.0f;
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
    field_0xAB8 = 0;
    mTurnTimer = 40;
    mAnmClr.setRate(1.0f, 0);
}
void dAcInsectFirefly_c::executeState_Escape() {
    updateTargetAngle();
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
    sLib::addCalcAngle(mAngle.x.ref(), mTargetPitch, 4, 0x1000);

    switch (mStep) {
        case 0:
            if (cM::isZero(sLib::addCalc(&mSpeed, mTargetSpeed, 0.2f, 5.0f, 0.5f))) {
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
                    mStateMgr.changeState(StateID_Move);
                }
            }
            break;
    }

    mVec3_c move = mVec3_c::Ez * mSpeed;
    mMtx_c mtx;
    mtx.ZXYrotS(mAngle.x, mAngle.y, mAngle.z);
    mtx.multVec(move, move);
    mPosition += move;
    mMdl.play();
}
void dAcInsectFirefly_c::finalizeState_Escape() {}

void dAcInsectFirefly_c::initializeState_Fly() {
    playAnm(1, 4.0f);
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
    mGravity = 0.8f;
}
void dAcInsectFirefly_c::executeState_Fly() {
    if (mAnmClr.checkFrame(30.0f, 0)) {
        mAnmClr.setRate(0.0f, 0);
    }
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
        }
        mWallCheckTimer = 8;
    }
    static const f32 maxSpeedY = 10.0f;
    if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 4, 2600, 100);
    mRotation.y = mAngle.y;
    sLib::addCalc(&mSpeed, mTargetSpeed, 0.2f, 5.0f, 1.0f);

    mVec3_c move = mVec3_c::Ez * mSpeed;
    mMtx_c mtx;
    mtx.YrotS(mAngle.y);
    mtx.multVec(move, move);
    mVelocity.y += mGravity;
    mPosition += move;
    mPosition.y += mVelocity.y;
    mMdl.play();
}
void dAcInsectFirefly_c::finalizeState_Fly() {}

void dAcInsectFirefly_c::initializeState_Finalize() {
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(ITEM_STARRY_FIREFLY);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(ITEM_STARRY_FIREFLY);
        }
        tag->setCaught(this);
    }
}
void dAcInsectFirefly_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectFirefly_c::finalizeState_Finalize() {}

void dAcInsectFirefly_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    playAnm(0, 0.0f);
    mMdl.setRate(0.0f);
    if (mCcSph.ChkTgHit()) {
        dAcObjBase_c *actor = mCcSph.GetTgActor();
        if (actor != nullptr) {
            s16 angle = (actor->mPosition - mPosition).atan2sX_Z();
            mAngle.y = angle + 0x7FFF + cM::rndInt(0x38E);
        }
        mSpeed = 6.0f;
        mVelocity.y = 4.0f;
        mGravity = -1.3f;
        mStep = 0;
    }
    mHeightOffset = 0.0f;
    mAnmClr.setFrame(30.0f, 0);
    mAnmClr.setRate(0.0f, 0);
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectFirefly_c::executeState_Dead() {
    switch (mStep) {
        case 0:
            sLib::addCalc(&mHeightOffset, 8.0f, 0.1f, 1.0f, 0.1f);
            calcVelocity();
            mPosition += mVelocity;
            mPosition += mStts.GetCcMove();
            if (mObjAcch.ChkGroundLanding()) {
                mTimer = 30;
                mStep = 10;
            }
            break;
        case 10:
            if (mTimer > 0 && --mTimer == 0) {
                disappear();
            }
            break;
    }
}
void dAcInsectFirefly_c::finalizeState_Dead() {}

void dAcInsectFirefly_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfArea = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    if (mGlowDelay != 0) {
        mGlowDelay--;
    }
    if (mSporeRef.get() != nullptr) {
        if (!mIsOutOfArea) {
            mIsInSporeRange = 1;
        } else {
            mIsInSporeRange = 0;
        }
    }
}

void dAcInsectFirefly_c::updateTargetAngle() {
    bool isEscaping = mStateMgr.isState(StateID_Escape);
    if (mTurnTimer > 0) {
        mTurnTimer--;
    }
    bool hasTurned = false;
    if (mTurnTimer == 0) {
        s16 prevAngle = mRotation.y;
        if (isEscaping && !isHeadingToSpore()) {
            mAng angleToLink = getXZAngleToPlayer();
            s32 rnd = (s16)cM::rndFX(8192.0f);
            mRotation.y = angleToLink + 0x7FFF + rnd;
        } else if (!mIsOutOfArea && !isHeadingToSpore()) {
            s32 rnd = (s16)cM::rndFX(-29127.0f);
            s16 angle = mTargetAngle;
            mRotation.y = angle + rnd;
        } else {
            s16 angle = (mAreaCenter - mPosition).atan2sX_Z();
            mRotation.y = angle + (s16)cM::rndFX(1820.0f);
        }
        cM3dGPla pla;
        if (checkWall(&pla, 200.0f)) {
            s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
            mRotation.y = angle + (s16)cM::rndFX(3641.0f);
        }
        mTargetAngle = mRotation.y;
        mRotation.y = prevAngle;
        mWallCheckTimer = 8;
        if (isEscaping) {
            mTurnTimer = 40;
        } else {
            mTurnTimer = cM::rndInt(10) + 45;
        }
        hasTurned = true;
    }

    f32 minHeight = getMinHeight();
    f32 maxHeight = getMaxHeight();
    bool isTooLow = false;
    bool isTooHigh = false;
    if (mPosition.y < getMinHeight()) {
        isTooLow = true;
    } else if (mPosition.y > getMaxHeight()) {
        isTooHigh = true;
    }

    if (hasTurned || isTooHigh || isTooLow) {
        f32 height;
        if (isTooHigh) {
            height = maxHeight - (30.0f + cM::rndF(10.0f));
        } else if (isTooLow) {
            height = minHeight + (30.0f + cM::rndF(10.0f));
        } else if (isEscaping) {
            height = mTargetHeight + cM::rndFX(10.0f);
        } else {
            height = 50.0f + mAreaCenter.y + cM::rndF(150.0f);
            if (height > 20.0f + mTargetHeight) {
                height = 20.0f + mTargetHeight;
            } else if (height < mTargetHeight - 20.0f) {
                height = mTargetHeight - 20.0f;
            }
        }
        if (height < minHeight) {
            height = minHeight;
        }
        if (height > maxHeight) {
            height = maxHeight;
        }
        mTargetPitch = -cM::atan2s(height - mPosition.y, mGlowTimer * mTargetSpeed);
        mTargetHeight = height;
    }
}

bool dAcInsectFirefly_c::checkWall(cM3dGPla *pla, f32 distance) {
    mVec3_c start = mPosition;
    mVec3_c end;
    cLib::offsetPos(end, mPosition, mRotation.y, mVec3_c::Ez * distance);
    if (dBgS_ObjLinChk::LineCross(&start, &end, this) && dBgS_ObjLinChk::GetTriPla(pla)) {
        return true;
    }
    return false;
}

f32 dAcInsectFirefly_c::getMinHeight() const {
    f32 groundH = mGroundH;
    if (groundH == -1000000000.0f) {
        groundH = mAreaCenter.y;
    }
    f32 minHeight = 75.0f + mAreaCenter.y;
    if (groundH > minHeight) {
        minHeight = 75.0f + groundH;
    }
    return minHeight;
}

f32 dAcInsectFirefly_c::getMaxHeight() const {
    return 150.0f + getMinHeight();
}

void dAcInsectFirefly_c::updateMatrix() {
    mMtx_c mtx;
    if (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT) {
        mtx.ZXYrotS(mAng(-0x8000), mRotation.y, mAng(0));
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
        mQuat.slerpTo(q, 0.25f, mQuat);
        mtx.fromQuat(mQuat);
    }
    mWorldMtx.transS(mPosition.x, mPosition.y + mHeightOffset, mPosition.z);
    mWorldMtx += mtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);
}

bool dAcInsectFirefly_c::shouldAddAttentionTarget() {
    if (!isLinkUsingBugNet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Move) || mStateMgr.isState(StateID_Escape)) {
        return true;
    }
    return false;
}

void dAcInsectFirefly_c::playAnm(s32 anmIdx, f32 blend) {
    if (mAnmIdx != anmIdx) {
        mAnmIdx = anmIdx;
        mMdl.setAnm(sAnmNames[anmIdx], m3d::PLAY_MODE_4, blend);
    }
}

s32 dAcInsectFirefly_c::getGlowAlpha() const {
    f32 maxFrame = mAnmClr.getFrameMax(0) - 1.0f;
    mAng angle = 65536.0f * mAnmClr.getFrame(0) / maxFrame;
    return 255.0f * (0.5f * fabsf(1.0f + angle.cos()));
}
