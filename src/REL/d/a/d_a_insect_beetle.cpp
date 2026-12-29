#include "d/a/d_a_insect_beetle.h"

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

const dAcInsectBeetle_HIO_c dAcInsectBeetle_HIO_c::sHio[2] = {
    {0.5f, 1.3f,  30, 1.3f, 180, 20.0f, 150, 120.0f, 400.0f, 300.0f, 2.8f, 600.0f, 500.0f, 300},
    {0.8f, 2.5f, 120, 2.5f, 180, 15.0f, 120, 180.0f, 500.0f, 400.0f, 3.0f, 600.0f, 500.0f, 300},
};
const f32 dAcInsectBeetle_HIO_c::field_0x70 = 0.0f;
const f32 dAcInsectBeetle_HIO_c::field_0x74 = 10.0f;
const f32 dAcInsectBeetle_HIO_c::field_0x78 = 0.0f;

static const char *sArcNames[] = {"InsectBeetle", "InsectKuwagata"};
static const char *sMdlNames[] = {"InsectBeetle", "InsectKuwagata"};
static const char *sRhinoAnmNames[] = {"InsectBeetle_walk", "InsectBeetle_fly"};
static const char *sStagAnmNames[] = {"InsectKuwagata_walk", "InsectKuwagata_fly"};

SPECIAL_ACTOR_PROFILE(INSECT_BEETLE, dAcInsectBeetle_c, fProfile::INSECT_BEETLE, 0x16A, 0, 3);

static dCcD_SrcSph sSphSrc = {
    /* mObjInf */
    {/* mObjAt */ {0, 0, {0, 0, 0}, 0, 0, 0, 0, CUT_DIR_NONE, 0},
     /* mObjTg */
     {~(AT_TYPE_WIND | AT_TYPE_0x8000 | AT_TYPE_GLITTERING_SPORES | AT_TYPE_0x200000 | AT_TYPE_BEETLE),
      0x111,
      {0, 1, 0x407},
      0,
      CUT_DIR_NONE},
     /* mObjCo */ {0xE8}},
    /* mSphInf */
    {30.0f},
};

static mVec3_c sUp = mVec3_c::Ey;
static mVec3_c sBugKidTreePos(-3040.0f, 320.0f, -1526.0f);

STATE_DEFINE(dAcInsectBeetle_c, Wait);
STATE_DEFINE(dAcInsectBeetle_c, Walk);
STATE_DEFINE(dAcInsectBeetle_c, Escape);
STATE_DEFINE(dAcInsectBeetle_c, Fly);
STATE_DEFINE(dAcInsectBeetle_c, Fall);
STATE_DEFINE(dAcInsectBeetle_c, Getup);
STATE_DEFINE(dAcInsectBeetle_c, Finalize);
STATE_DEFINE(dAcInsectBeetle_c, Dead);
STATE_DEFINE(dAcInsectBeetle_c, EscapeChild);

bool dAcInsectBeetle_c::createHeap() {
    mActorSubtype = getType();
    void *file = getOarcResFile(sArcNames[getType()]);
    if (!mMdl.create(file, sMdlNames[mActorSubtype], getAnmName(0), &mAllocator, 0x120)) {
        return false;
    }
    mMdl.setAnm(getAnmName(0), m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mAnmIdx = 0;
    return true;
}

int dAcInsectBeetle_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectBeetle_c, 0x1000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(20.0f, 30.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = 0.0f;
    mMaxFallSpeed = -40.0f;
    mStateMgr.changeState(StateID_Wait);
    mBoundingBox.Set(mVec3_c(-30.0f, -30.0f, -30.0f), mVec3_c(30.0f, 30.0f, 30.0f));
    if (!resetScale()) {
        return FAILED;
    }

    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag == nullptr) {
        return NOT_READY;
    }
    mAreaCenter = tag->mPosition;
    mAreaRadius = dTgInsect_c::SCALE_X * tag->mScale.x;
    mAreaHeight = dTgInsect_c::SCALE_Y * tag->mScale.y;
    mIsOnBugKidTree = tag->isSpawnSubtype(dTgInsect_c::SPAWN_SKYLOFT_BUGKID_TREE);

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
    f32 scale = getScale();
    mMdl.getModel().setScale(scale, scale, scale);
    if (mIsOnBugKidTree) {
        setObjectProperty(OBJ_PROP_0x200);
    }
    if (getType() == TYPE_STAG_BEETLE) {
        mTargetFiTextID = 0x303;
    } else {
        mTargetFiTextID = 0x300;
    }
    return SUCCEEDED;
}

int dAcInsectBeetle_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectBeetle_c::actorExecute() {
    checkArea();
    if (!mIsOnBugKidTree) {
        if (checkHit(mCcSph) || checkTrampled()) {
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
    }

    bool crawling = isCrawling();
    if (crawling && checkFrontRollCrash()) {
        mStateMgr.changeState(StateID_Fall);
    }
    updateBugNetSwing();
    mSurfaceChanged = false;
    if (crawling) {
        mIsBlocked = !moveOnSurface();
    } else if (
        !mStateMgr.isState(StateID_Fall) && !mStateMgr.isState(StateID_Dead) && !mStateMgr.isState(StateID_EscapeChild)
    ) {
        calcVelocity();
        mPosition += mVelocity;
        mPosition += mStts.GetCcMove();
    }

    mStateMgr.executeState();
    if (!mIsOnBugKidTree) {
        mCcSph.SetC(mPosition);
        dCcS::GetInstance()->Set(&mCcSph);
    }
    updateMatrix();
    addAttentionTarget();
    return SUCCEEDED;
}

int dAcInsectBeetle_c::draw() {
    drawModel(&mMdl.getModel());
    if (shouldDrawShadow()) {
        s32 zero = 0;
        f32 offsetY = 25.0f + zero;
        mSphere_c sph(mVec3_c(0.0f, offsetY, 0.0f), 25.0f + zero);
        drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y - mObjAcch.GetGroundH());
    }
    return SUCCEEDED;
}

void dAcInsectBeetle_c::initializeState_Wait() {
    playAnm(0, 4.0f);
    mMdl.setRate(0.0f);
    mTimer = cM::rndInt(100) + 200;
    mStep = 0;
    mSpeed = 0.0f;
    mTargetAngle = mRotation.y;
}
void dAcInsectBeetle_c::executeState_Wait() {
    if (mTimer > 0) {
        mTimer--;
    }
    switch (mStep) {
        case 0:
            if (mTimer == 80) {
                f32 rnd = cM::rnd();
                if (!mIsOutOfArea) {
                    if (!(rnd < 0.1f)) {
                        mSpeed = mSpeed; // Does nothing, but changes the branches
                    } else {
                        mStep = 1;
                        mMdl.setRate(1.0f);
                        mTargetAngle += (s16)cM::rndFX(21845.0f);
                        if (rnd < 0.5f) {
                            mTurnSign = 1;
                        } else {
                            mTurnSign = -1;
                        }
                        break;
                    }
                }
                mStep = 2;
            }
            break;
        case 1: {
            s32 turnSpeed = getTurnSpeed();
            if (sLib::addCalcAngle2(mRotation.y.ref(), mTargetAngle, mTurnSign * 60, turnSpeed, 0xB6) == 0) {
                mTimer = 0;
                mStep = 2;
            }
            break;
        }
    }

    if (!mIsOnBugKidTree && checkEscape()) {
        mStateMgr.changeState(StateID_Escape);
        return;
    }
    if (mTimer == 0 && mStep == 2) {
        mStateMgr.changeState(StateID_Walk);
    }
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_Wait() {}

void dAcInsectBeetle_c::initializeState_Walk() {
    playAnm(0, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = cM::rndInt(80) + 80;
    mStep = 0;
}
void dAcInsectBeetle_c::executeState_Walk() {
    if (!mIsOnBugKidTree && checkEscape()) {
        mStateMgr.changeState(StateID_Escape);
        return;
    }
    if (mIsBlocked) {
        mAng angle = mTargetAngle;
        mStateMgr.changeState(StateID_Wait);
        mTargetAngle = *angle.ref() + 0x31C7;
        mStep = 1;
        return;
    }

    updateTargetAngle();
    s32 turnSpeed = getTurnSpeed();
    sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 15, turnSpeed, 200);
    mAngle.y = mRotation.y;
    sLib::addCalc(&mSpeed, getWalkSpeed(), 0.2f, 5.0f, 1.0f);
    if (mTimer > 0 && --mTimer == 0) {
        mStateMgr.changeState(StateID_Wait);
    }

    if (mMdl.getAnm().checkFrame(3.0f)) {
        startSound(SE_Beetle_WALK);
    } else if (mMdl.getAnm().checkFrame(16.0f)) {
        startSound(SE_Beetle_WALK2);
    }
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_Walk() {}

void dAcInsectBeetle_c::initializeState_Escape() {
    playAnm(0, 4.0f);
    mMdl.setRate(2.0f);
    mStep = 0;
    if (mEscapeCount > 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = getLastEscapeTime();
        mTargetSpeed = getLastEscapeSpeed();
    } else {
        mTimer = getEscapeTime();
        mTargetSpeed = getEscapeSpeed();
    }
}
void dAcInsectBeetle_c::executeState_Escape() {
    updateTargetAngle();
    s32 turnSpeed = getTurnSpeed();
    sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 4, turnSpeed);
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

    if (mMdl.getAnm().checkFrame(3.0f)) {
        startSound(SE_Beetle_WALK);
    } else if (mMdl.getAnm().checkFrame(16.0f)) {
        startSound(SE_Beetle_WALK2);
    }
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_Escape() {}

void dAcInsectBeetle_c::initializeState_Fly() {
    playAnm(1, 4.0f);
    mMdl.setRate(1.0f);
    mTimer = 120;
    if (mIsOnBugKidTree) {
        mTargetAngle = -0x2000;
    } else {
        s16 angle = cM::atan2s(mSurfacePlane.GetN().x, mSurfacePlane.GetN().z);
        mTargetAngle = angle + (s16)cM::rndFX(7282.0f);
    }
    mWallCheckTimer = 5;
    mGravity = 0.8f;
    mTargetSpeed = getFlySpeed();
}
void dAcInsectBeetle_c::executeState_Fly() {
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
        cLib::offsetPos(end, start, mRotation.y, mVec3_c::Ez * 300.0f);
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
    holdSound(SE_Beetle_FLY_LV);
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_Fly() {}

void dAcInsectBeetle_c::initializeState_Fall() {
    s32 zero = 0;
    mFlipRate = 0.0f;
    mFlipRateSpeed = 0.0f;
    mSpeed = 0.0f;
    mVelocity.x = 3.0f * mSurfacePlane.GetN().x;
    mVelocity.z = 3.0f * mSurfacePlane.GetN().z;
    mGravity = -1.7f - 0.1f * zero;
    playAnm(0, 4.0f);
    mMdl.setRate(0.0f);
    mTimer = cM::rndInt(3);
    if (mIsOnBugKidTree) {
        mTreeFallTimer = 7;
        mTimer = 0;
        mStep = 10;
        unsetObjectProperty(OBJ_PROP_0x200);
    } else {
        mTreeFallTimer = 0;
        mStep = 0;
    }
}
void dAcInsectBeetle_c::executeState_Fall() {
    switch (mStep) {
        case 0:
            if (mTimer > 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                s32 zero = 0;
                mFlipRateSpeed += 0.015f + 0.001f * zero;
                mFlipRate += mFlipRateSpeed;
                if (mFlipRate > 1.0f) {
                    mFlipRate = 1.0f;
                }
                mVelocity.y += mGravity;
                if (mVelocity.y < -40.0f) {
                    mVelocity.y = -40.0f;
                }
                mVelocity.x *= 0.98f;
                mVelocity.z *= 0.98f;
                mPosition += mVelocity;
                sLib::addCalc(&mHeightOffset, 10.0f, 0.2f, 1.0f, 0.1f);
                mObjAcch.CrrPos(*dBgS::GetInstance());
                checkBgDeath(mObjAcch);
                if (mObjAcch.ChkGroundLanding()) {
                    mMdl.setRate(2.0f);
                    mSpinSpeed = 768.0f + cM::rndFX(256.0f);
                    mTimer = getGetupTime();
                    mStep = 1;
                    mCcSph.OnCoSet();
                    mCcSph.SetCoGrp(0x2);
                }
            }
            break;
        case 1:
            mRotation.y += mSpinSpeed;
            if (mTimer > 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                s32 zero = 0;
                mGravity = -1.8f - 0.1f * zero;
                mVelocity.y = 9.0f + 0.1f * zero;
                mVelocity.x = 5.0f * mSurfacePlane.GetN().x;
                mVelocity.z = 5.0f * mSurfacePlane.GetN().z;
                mStateMgr.changeState(StateID_Getup);
            }
            break;
        case 10: {
            if (mTreeFallTimer > 0 && --mTreeFallTimer == 0) {
                mStateMgr.changeState(StateID_EscapeChild);
            }
            s32 zero = 0;
            mFlipRateSpeed += 0.015f + 0.001f * zero;
            mFlipRate += mFlipRateSpeed;
            if (mFlipRate > 1.0f) {
                mFlipRate = 1.0f;
            }
            mVelocity.y += mGravity;
            if (mVelocity.y < -40.0f) {
                mVelocity.y = -40.0f;
            }
            mVelocity.x *= 0.98f;
            mVelocity.z *= 0.98f;
            mPosition += mVelocity;
            break;
        }
    }
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_Fall() {}

void dAcInsectBeetle_c::initializeState_Getup() {
    mFlipRate = 0.0f;
    mFlipRateSpeed = 0.0f;
    mStep = 0;
}
void dAcInsectBeetle_c::executeState_Getup() {
    switch (mStep) {
        case 0: {
            s32 zero = 0;
            mFlipRateSpeed += 0.015f + 0.001f * zero;
            mFlipRate += mFlipRateSpeed;
            if (mFlipRate > 1.0f) {
                mFlipRate = 1.0f;
            }
            sLib::addCalc(&mHeightOffset, 0.0f, 0.2f, 1.0f, 0.2f);
            mObjAcch.CrrPos(*dBgS::GetInstance());
            if (mObjAcch.ChkGndHit() && cM::isZero(mHeightOffset)) {
                mGravity = 0.0f;
                mVelocity.y = 0.0f;
                mTimer = cM::rndInt(10) + 30;
                playAnm(1, 4.0f);
                mMdl.setRate(1.0f);
                mStep = 1;
            }
            break;
        }
        case 1:
            if (mTimer > 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                mCcSph.ClrCoSet();
                mStateMgr.changeState(StateID_Fly);
            }
            break;
    }
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_Getup() {}

void dAcInsectBeetle_c::initializeState_Finalize() {
    s32 itemId = ITEM_SKY_STAG_BEETLE;
    if (getType() == TYPE_RHINO_BEETLE) {
        itemId = ITEM_WOODLAND_RHINO_BEETLE;
    }
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(itemId);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(itemId);
        }
        tag->setCaught(this);
    }
}
void dAcInsectBeetle_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectBeetle_c::finalizeState_Finalize() {}

void dAcInsectBeetle_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    playAnm(0, 4.0f);
    mMdl.setRate(0.0f);
    if (mDeadCause == DEAD_CAUSE_HIT) {
        if (mCcSph.ChkTgHit()) {
            dAcObjBase_c *actor = mCcSph.GetTgActor();
            if (actor != nullptr) {
                if (*mStateMgr.getOldStateID() == StateID_Wait || *mStateMgr.getOldStateID() == StateID_Walk ||
                    *mStateMgr.getOldStateID() == StateID_Escape) {
                    s16 angle = cM::atan2s(mSurfacePlane.GetN().x, mSurfacePlane.GetN().z);
                    mAngle.y = angle + cM::rndInt(0x38E);
                    mVelocity.y = 0.0f;
                    mSpeed = 3.5f;
                } else {
                    s16 angle = (actor->mPosition - mPosition).atan2sX_Z();
                    mAngle.y = angle + 0x7FFF + cM::rndInt(0x38E);
                    mVelocity.y = 8.0f;
                    mSpeed = 5.0f;
                }
            }
            mGravity = -1.4f;
            mStep = 0;
        }
    } else if (mDeadCause == DEAD_CAUSE_TRAMPLED) {
        mSpeed = 0.0f;
        mTimer = 30;
        mStep = 10;
        startSound(SE_Insect_DEAD);
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectBeetle_c::executeState_Dead() {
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
void dAcInsectBeetle_c::finalizeState_Dead() {}

void dAcInsectBeetle_c::initializeState_EscapeChild() {
    playAnm(1, 4.0f);
    mMdl.setRate(1.0f);
    s32 zero = 0;
    mSpeed = 13.0f + 0.1f * zero;
    mAngle.y = (mPosition - sBugKidTreePos).atan2sX_Z();
    mIsTreeFlightDone = false;
    mSwaySign = 1;
}
void dAcInsectBeetle_c::executeState_EscapeChild() {
    mTimer++;
    // Circles around the tree, between 280 and 320 units
    f32 minDist = 280.0f;
    f32 maxDist = 320.0f;
    mVec3_c dir = mPosition - sBugKidTreePos;
    if (sBugKidTreePos.squareDistanceToXZ(mPosition) < minDist * minDist) {
        dir.rotY(mAng(0x3C00));
    } else if (sBugKidTreePos.squareDistanceToXZ(mPosition) > maxDist * maxDist) {
        dir.rotY(mAng(0x4400));
    }
    dir.atan2sX_Z();
    sLib::addCalcAngle(mAngle.y.ref(), dir.atan2sX_Z(), 4, 0x800);
    mVelocity.x = mSpeed * mAng(mAngle.y).sin();
    mVelocity.z = mSpeed * mAng(mAngle.y).cos();
    s32 zero = 0;
    mVelocity.y = (2.3f + 0.1f * zero) * (mAng(mTimer * 3000).sin() + mAng(mTimer * 1800).sin());
    mPosition += mVelocity;
    if (mIsTreeFlightDone) {
        mStateMgr.changeState(StateID_Fly);
    }
    holdSound(SE_Beetle_FLY_LV);
    mMdl.play();
}
void dAcInsectBeetle_c::finalizeState_EscapeChild() {}

void dAcInsectBeetle_c::updateMatrix() {
    mMtx_c mtx;
    PSMTXIdentity(mtx);
    mMtx_c swayMtx;
    PSMTXIdentity(swayMtx);
    f32 rate = 0.15f;
    if (mStateMgr.isState(StateID_Fly) || mStateMgr.isState(StateID_EscapeChild)) {
        mUpDir = mVec3_c::Ey;
        mForwardDir = mVec3_c::Ez;
        mForwardDir.rotY(mAngle.y);
        mSideDir = mUpDir.cross(mForwardDir);
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    } else if (mStateMgr.isState(StateID_Fall) || (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT)) {
        mtx.ZXYrotS(mAng(-0x8000), mAng(mRotation.y + 0x8000), mAng(0));
    } else if (mStateMgr.isState(StateID_Getup)) {
        PSMTXIdentity(mtx);
        mtx.YrotM(mAngle.y);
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
        rate = 0.25f;
    }

    if (mStateMgr.isState(StateID_EscapeChild)) {
        mSwayDir += 0x400;
        sLib::addCalcAngle(mSwayAngle.ref(), mTargetSwayAngle, 10, 0x200, 0x40);
        if (mSwayAngle == mTargetSwayAngle) {
            static mAng sSwayAmplitude = 0x500;
            s32 range = 2500;
            mAng rnd = cM::rndFX(range);
            if (mSwaySign > 0) {
                mTargetSwayAngle = sSwayAmplitude + *rnd.ref();
            } else {
                mTargetSwayAngle = *rnd.ref() - sSwayAmplitude;
            }
            mSwaySign *= -1;
        }
        swayMtx.YrotS(-mSwayDir);
        swayMtx.XrotM(mSwayAngle);
        swayMtx.YrotM(mSwayDir);
    }

    EGG::Quatf q;
    if (mStateMgr.isState(StateID_Fall) || mStateMgr.isState(StateID_Getup)) {
        mtx.toQuat(q);
        if (mFlipRate == 1.0f) {
            mQuat.v = q.v;
            mQuat.w = q.w;
        } else {
            mQuat.slerpTo(q, mFlipRate, q);
        }
        mtx.fromQuat(q);
    } else if (!cM::isZero(mSpeed) || mRotation.y != mTargetAngle) {
        mtx.toQuat(q);
        mQuat.slerpTo(q, rate, mQuat);
        mtx.fromQuat(mQuat);
    } else {
        mtx.fromQuat(mQuat);
    }
    mWorldMtx.transS(mPosition.x, mPosition.y + mHeightOffset, mPosition.z);
    mWorldMtx += mtx;
    mWorldMtx += swayMtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);
}

bool dAcInsectBeetle_c::attachToWall(const mVec3_c &start, const mVec3_c &end) {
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

void dAcInsectBeetle_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfAreaRadius = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    mIsOutOfAreaHeight = mPosition.y > mAreaCenter.y + mAreaHeight || mPosition.y < mAreaCenter.y;
    mIsOutOfArea = mIsOutOfAreaRadius || mIsOutOfAreaHeight;
    if (!mIsOutOfArea) {
        mIsReturning = 0;
    }
}

void dAcInsectBeetle_c::updateTargetAngle() {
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

void dAcInsectBeetle_c::preAttention() {
    mPositionCopy2 = mPosition;
    mPositionCopy3 = mPosition;
    mPositionCopy3 += mSurfacePlane.GetN() * 10.0f;
}

bool dAcInsectBeetle_c::shouldAddAttentionTarget() {
    if (mIsOnBugKidTree) {
        return false;
    }
    if (!isLinkUsingBugNet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Fly) || mStateMgr.isState(StateID_Finalize) ||
        mStateMgr.isState(StateID_EscapeChild)) {
        return false;
    }
    return true;
}

bool dAcInsectBeetle_c::checkTrampled() {
    if (mStateMgr.isState(StateID_Finalize) || mStateMgr.isState(StateID_Fly) || mStateMgr.isState(StateID_Fall) ||
        mStateMgr.isState(StateID_Getup) || mStateMgr.isState(StateID_EscapeChild)) {
        return false;
    }
    return isTrampledByLink();
}

s32 dAcInsectBeetle_c::shouldDrawShadow() {
    if (mStateMgr.isState(StateID_Fall) || mStateMgr.isState(StateID_Getup)) {
        return 1;
    }
    return 0;
}

bool dAcInsectBeetle_c::isCrawling() {
    if (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk) || mStateMgr.isState(StateID_Escape)) {
        return true;
    }
    return false;
}

void dAcInsectBeetle_c::playAnm(s32 anmIdx, f32 blend) {
    if (mAnmIdx != anmIdx) {
        mAnmIdx = anmIdx;
        mMdl.setAnm(getAnmName(anmIdx), m3d::PLAY_MODE_4, blend);
    }
}

const char *dAcInsectBeetle_c::getAnmName(s32 anmIdx) {
    if (getType() == TYPE_RHINO_BEETLE) {
        return sRhinoAnmNames[anmIdx];
    }
    return sStagAnmNames[anmIdx];
}

bool dAcInsectBeetle_c::isOnBack() {
    if ((mStateMgr.isState(StateID_Fall) && mStep == 1) || mStateMgr.isState(StateID_Getup)) {
        return true;
    }
    return false;
}

bool dAcInsectBeetle_c::checkCaught(cCcD_Obj &col) {
    if (dAcOInsect_c::checkCaught(col)) {
        return true;
    }
    // Can be picked up by touching it
    if (isOnBack() && col.ChkCoHit()) {
        dAcObjBase_c *actor = col.GetCoActor();
        if (actor != nullptr && actor->mProfileName == fProfile::PLAYER) {
            return true;
        }
    }
    return false;
}

f32 dAcInsectBeetle_c::getEscapeRadiusWalk() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 120.0f;
    }
    return 180.0f;
}

f32 dAcInsectBeetle_c::getEscapeRadiusRun() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 400.0f;
    }
    return 500.0f;
}

f32 dAcInsectBeetle_c::getBugNetRadius() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 300.0f;
    }
    return 400.0f;
}

f32 dAcInsectBeetle_c::getAttentionDist() {
    return 600.0f;
}

f32 dAcInsectBeetle_c::getRollCrashDistSq() {
    return 500.0f * 500.0f;
}

f32 dAcInsectBeetle_c::getWalkSpeed() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 0.5f;
    }
    return 0.8f;
}

f32 dAcInsectBeetle_c::getEscapeSpeed() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 1.3f;
    }
    return 2.5f;
}

s32 dAcInsectBeetle_c::getEscapeTime() {
    return getType() == TYPE_RHINO_BEETLE ? 30 : 120;
}

f32 dAcInsectBeetle_c::getLastEscapeSpeed() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 1.3f;
    }
    return 2.5f;
}

s32 dAcInsectBeetle_c::getLastEscapeTime() {
    return 180;
}

f32 dAcInsectBeetle_c::getFlySpeed() {
    return 20.0f;
}

s32 dAcInsectBeetle_c::getGetupTime() {
    return 150;
}

f32 dAcInsectBeetle_c::getScale() {
    if (getType() == TYPE_RHINO_BEETLE) {
        return 2.8f;
    }
    return 3.0f;
}

s32 dAcInsectBeetle_c::getTurnSpeed() {
    return 300;
}

void dAcInsectBeetle_c::registerInEvent() {
    const char *eventName = EventManager::getCurrentEventName();
    if (eventName != nullptr && strncmp(eventName, "RegretRival", 0x20) == 0) {
        setObjectProperty(OBJ_PROP_0x200);
    }
}

void dAcInsectBeetle_c::unkVirtFunc_0x6C() {
    unsetObjectProperty(OBJ_PROP_0x200);
}
