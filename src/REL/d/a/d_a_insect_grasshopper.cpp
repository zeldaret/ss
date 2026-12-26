#include "d/a/d_a_insect_grasshopper.h"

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

const dAcInsectGrasshopper_HIO_c dAcInsectGrasshopper_HIO_c::sHio[2] = {
    {0.5f, 1, 0, 22.0f, 25.0f, 1, 0, 40.0f, 120.0f, 450.0f, 300.0f, 2.5f, 600.0f, 1200},
    {0.8f, 2, 0, 13.0f,  7.0f, 5, 0, 30.0f, 120.0f, 450.0f, 300.0f, 3.7f, 600.0f,  500},
};

static const char *sArcNames[] = {"InsectGrasshopper", "InsectKamakiri"};
static const char *sMdlNames[] = {"InsectGrasshopper", "InsectKamakiri"};
static const char *sGrasshopperAnmNames[] = {
    "InsectGrasshopper_walk",
    "InsectGrasshopper_jump",
    "InsectGrasshopper_fly",
};
static const char *sMantisAnmNames[] = {
    "InsectKamakiri_walk",
    "InsectKamakiri_jump",
    "InsectKamakiri_fly",
};

SPECIAL_ACTOR_PROFILE(INSECT_GRASSHOPPER, dAcInsectGrasshopper_c, fProfile::INSECT_GRASSHOPPER, 0x16B, 0, 3);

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

STATE_DEFINE(dAcInsectGrasshopper_c, Wait);
STATE_DEFINE(dAcInsectGrasshopper_c, Walk);
STATE_DEFINE(dAcInsectGrasshopper_c, Jump);
STATE_DEFINE(dAcInsectGrasshopper_c, Fly);
STATE_DEFINE(dAcInsectGrasshopper_c, Finalize);
STATE_DEFINE(dAcInsectGrasshopper_c, Dead);

bool dAcInsectGrasshopper_c::createHeap() {
    void *file = getOarcResFile(sArcNames[mActorSubtype]);
    if (!mMdl.create(file, sMdlNames[mActorSubtype], getAnmName(0), &mAllocator, 0x120)) {
        return false;
    }
    mMdl.setAnm(getAnmName(0), m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mAnmIdx = 0;
    return true;
}

int dAcInsectGrasshopper_c::create() {
    mActorSubtype = getFromParams(28, 0xF);
    CREATE_ALLOCATOR_SIZE(dAcInsectGrasshopper_c, 0x1000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(10.0f, 30.0f);
    mStts.SetRank(2);
    mCcSph.Set(sSphSrc);
    mCcSph.SetStts(mStts);
    mGravity = -1.0f;
    mMaxFallSpeed = -40.0f;
    mBoundingBox.Set(mVec3_c(-30.0f, -30.0f, -50.0f), mVec3_c(30.0f, 50.0f, 50.0f));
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
    mEscapeCount = 6;
    mIsAreaBlocked = false;

    mMdl.getModel().setScale(2.5f, 2.5f, 2.5f);
    mObjAcch.SetGndThinCellingOff();
    s32 startState = getFromParams(0, 0xF);
    switch (startState) {
        case 0: mStateMgr.changeState(StateID_Wait); break;
        case 1:
            mInvincibleTimer = 5;
            mStateMgr.changeState(StateID_Jump);
            break;
    }
    if (getType() == TYPE_MANTIS) {
        mTargetFiTextID = 0x305;
    } else {
        mTargetFiTextID = 0x304;
    }
    return SUCCEEDED;
}

int dAcInsectGrasshopper_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectGrasshopper_c::actorExecute() {
    checkArea();
    if (checkHit(mCcSph) || checkTrampled()) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (
        mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) &&
        (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk))
    ) {
        mStateMgr.changeState(StateID_Jump);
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

int dAcInsectGrasshopper_c::draw() {
    drawModel(&mMdl.getModel());
    s32 zero = 0;
    f32 offsetY = 25.0f + zero;
    mSphere_c sph(mVec3_c(0.0f, offsetY, 0.0f), 25.0f + zero);
    drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y - mObjAcch.GetGroundH());
    return SUCCEEDED;
}

void dAcInsectGrasshopper_c::initializeState_Wait() {
    playAnm(0, 4.0f, false);
    mMdl.setRate(0.0f);
    mSpeed = 0.0f;
    mTimer = cM::rndInt(30) + 60;
}
void dAcInsectGrasshopper_c::executeState_Wait() {
    if (mTimer > 0) {
        mTimer--;
    }
    searchSpore();
    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Jump);
        return;
    }
    if (mTimer == 0 || mIsAttracted) {
        mStateMgr.changeState(StateID_Walk);
    }
    mMdl.play();
}
void dAcInsectGrasshopper_c::finalizeState_Wait() {}

void dAcInsectGrasshopper_c::initializeState_Walk() {
    playAnm(0, 4.0f, false);
    mMdl.setRate(1.0f);
    if (getType() == TYPE_MANTIS) {
        mTimer = 120;
    } else {
        mTimer = cM::rndInt(20) + 60;
    }
    if (!mIsOutOfArea) {
        mTargetAngle = cM::rndInt(0x7FFF);
    }
}
void dAcInsectGrasshopper_c::executeState_Walk() {
    updateTargetAngle();
    searchSpore();
    if (checkEscape() && !mIsAttracted) {
        mStateMgr.changeState(StateID_Jump);
        return;
    }

    s32 turnSpeed = getTurnSpeed();
    sLib::addCalcAngle(mRotation.y.ref(), mTargetAngle, 4, turnSpeed);
    mAngle.y = mRotation.y;
    f32 speed = getWalkSpeed();
    if (mIsAttracted && !mIsInSporeRange) {
        speed *= 2.0f;
        mMdl.setRate(1.5f);
    } else {
        mMdl.setRate(1.0f);
    }
    sLib::addCalc(&mSpeed, speed, 0.2f, 5.0f, 1.0f);
    if (mTimer > 0 && --mTimer == 0) {
        if (mSporeRef.get() != nullptr && !mIsInSporeRange) {
            mTimer = 1;
        } else {
            mStateMgr.changeState(StateID_Wait);
        }
    }

    if (getType() == TYPE_GRASSHOPPER) {
        if (mMdl.getAnm().checkFrame(8.0f)) {
            startSound(SE_Grshpr_WALK);
        } else if (mMdl.getAnm().checkFrame(19.0f)) {
            startSound(SE_Grshpr_WALK2);
        }
    } else {
        if (mMdl.getAnm().checkFrame(8.0f)) {
            startSound(SE_Mantis_WALK);
        } else if (mMdl.getAnm().checkFrame(19.0f)) {
            startSound(SE_Mantis_WALK2);
        }
    }
    mMdl.play();
}
void dAcInsectGrasshopper_c::finalizeState_Walk() {}

void dAcInsectGrasshopper_c::initializeState_Jump() {
    playAnm(1, 4.0f, false);
    mMdl.setRate(1.0f);
    mAng angleToLink = getXZAngleToPlayer();
    s32 rnd = (s16)cM::rndFX(8192.0f);
    mRotation.y = angleToLink + 0x7FFF + rnd;
    cM3dGPla pla;
    if (checkWall(&pla, 400.0f)) {
        s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
        mRotation.y = angle + (s16)cM::rndFX(3641.0f);
    }
    mTargetAngle = mAngle.y = mRotation.y;
    mSpeed = 0.0f;
    mVelocity.y = 0.0f;
    mGravity = -1.5f;
    if (mEscapeCount != 0) {
        mEscapeCount--;
    }
    if (mEscapeCount == 0) {
        unsetActorProperty(AC_PROP_0x1);
        mTimer = getLastJumpTime();
        mJumpCount = getLastJumpCount();
    } else {
        s32 rnd = cM::rndInt(20);
        s32 time = getJumpTime();
        mTimer = time + rnd;
        mJumpCount = getJumpCount();
        if (getType() == TYPE_MANTIS) {
            mJumpCount += (u8)cM::rndInt(1);
        }
    }
    if (getType() == TYPE_GRASSHOPPER) {
        startSound(SE_Grshpr_JUMP);
    } else {
        startSound(SE_Mantis_JUMP);
    }
    mStep = 0;
    mIsJumping = false;
}
void dAcInsectGrasshopper_c::executeState_Jump() {
    if (mTimer > 0) {
        mTimer--;
    }
    if (mObjAcch.ChkGroundLanding()) {
        mSpeed = 0.0f;
        if (mIsJumping) {
            mIsJumping = false;
            mJumpCount--;
        }
        mStep = 0;
        if (mEscapeCount != 0 && mJumpCount == 0) {
            if (mIsOutOfArea) {
                mIsAreaBlocked = true;
            }
            mStateMgr.changeState(StateID_Wait);
        }
        if (getType() == TYPE_GRASSHOPPER) {
            startSound(SE_Grshpr_LAND);
        } else {
            startSound(SE_Mantis_LAND);
        }
    } else if (mObjAcch.ChkGndHit()) {
        switch (mStep) {
            case 0: {
                mAng angleToLink = getXZAngleToPlayer();
                s32 rnd = (s16)cM::rndFX(8192.0f);
                mRotation.y = angleToLink + 0x7FFF + rnd;
                cM3dGPla pla;
                if (checkWall(&pla, 400.0f)) {
                    s16 angle = cM::atan2s(pla.GetN().x, pla.GetN().z);
                    mRotation.y = angle + (s16)cM::rndFX(3641.0f);
                }
                mTargetAngle = mAngle.y = mRotation.y;
                mSnapRotation = true;
                playAnm(1, 4.0f, true);
                mMdl.setRate(1.0f);
                mStep = 1;
                break;
            }
            case 1:
                if (mMdl.getAnm().checkFrame(4.0f)) {
                    f32 rnd = cM::rndFX(0.2f * getJumpSpeed());
                    f32 speed = getJumpSpeed();
                    mSpeed = speed + rnd;
                    f32 rndY = cM::rndFX(0.2f * getJumpSpeedY());
                    f32 speedY = getJumpSpeedY();
                    mVelocity.y = speedY + rndY;
                    mIsJumping = true;
                    mStep = 2;
                }
                break;
        }
    }

    if (mJumpCount == 0 && mEscapeCount == 0) {
        mStateMgr.changeState(StateID_Fly);
    }
    mMdl.play();
}
void dAcInsectGrasshopper_c::finalizeState_Jump() {}

void dAcInsectGrasshopper_c::initializeState_Fly() {
    playAnm(2, 4.0f, false);
    mMdl.setRate(1.0f);
    mTimer = 120;
    mWallCheckTimer = 5;
    mGravity = 0.8f;
}
void dAcInsectGrasshopper_c::executeState_Fly() {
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
            mTargetAngle = angle + (s16)cM::rndFX(7282.0f);
        }
        mWallCheckTimer = 3;
    }
    static const f32 maxSpeedY = 6.0f;
    if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }
    sLib::addCalc(&mSpeed, getFlySpeed(), 0.2f, 5.0f, 1.0f);
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 8, 0x640);
    mRotation.y = mAngle.y;
    mMdl.play();
    if (getType() == TYPE_GRASSHOPPER) {
        holdSound(SE_Grshpr_FLY_LV);
    } else {
        holdSound(SE_Mantis_FLY_LV);
    }
}
void dAcInsectGrasshopper_c::finalizeState_Fly() {}

void dAcInsectGrasshopper_c::initializeState_Finalize() {
    s32 itemId;
    if (getType() == TYPE_GRASSHOPPER) {
        itemId = ITEM_FARON_GRASSHOPPER;
    } else {
        itemId = ITEM_SKYLOFT_MANTIS;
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
void dAcInsectGrasshopper_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectGrasshopper_c::finalizeState_Finalize() {}

void dAcInsectGrasshopper_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    playAnm(0, 4.0f, false);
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
            mStep = 0;
        }
    } else if (mDeadCause == DEAD_CAUSE_TRAMPLED) {
        mSpeed = 0.0f;
        mTimer = 10;
        mStep = 10;
        startSound(SE_Insect_DEAD);
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectGrasshopper_c::executeState_Dead() {
    f32 height;
    if (getType() == TYPE_MANTIS) {
        height = 20.0f;
    } else {
        height = 5.0f;
    }
    switch (mStep) {
        case 0:
            sLib::addCalc(&mHeightOffset, height, 0.1f, 1.0f, 0.1f);
            if (mObjAcch.ChkGroundLanding()) {
                mHeightOffset = height;
                mTimer = 30;
                mStep = 1;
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
void dAcInsectGrasshopper_c::finalizeState_Dead() {}

void dAcInsectGrasshopper_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfArea = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    mSnapRotation = false;
    if (mSporeRef.get() != nullptr) {
        if (!mIsOutOfArea) {
            mIsInSporeRange = 1;
        } else {
            mIsInSporeRange = 0;
        }
    }
}

void dAcInsectGrasshopper_c::updateTargetAngle() {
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
}

void dAcInsectGrasshopper_c::updateMatrix() {
    mMtx_c mtx;
    PSMTXIdentity(mtx);
    if (mStateMgr.isState(StateID_Dead) && mDeadCause == DEAD_CAUSE_HIT) {
        if (getType() == TYPE_MANTIS) {
            mtx.ZXYrotS(mAng(-0x8000), mRotation.y, mAng(0));
        } else {
            mtx.YrotS(mRotation.y);
            mtx.ZrotM(mAng(0x4000));
        }
    } else {
        cM3dGPla pla;
        if (mObjAcch.ChkGndHit() && dBgS::GetInstance()->GetTriPla(mObjAcch.mGnd, &pla)) {
            if (calcSurfaceBasis(pla)) {
                mtx.setBase(0, mSideDir);
                mtx.setBase(1, mUpDir);
                mtx.setBase(2, mForwardDir);
            }
        } else {
            mUpDir = mVec3_c::Ey;
            mForwardDir = mVec3_c::Ez;
            mForwardDir.rotY(mRotation.y);
            mSideDir = mUpDir.cross(mForwardDir);
            mtx.setBase(0, mSideDir);
            mtx.setBase(1, mUpDir);
            mtx.setBase(2, mForwardDir);
        }
    }

    if (mSnapRotation) {
        mtx.toQuat(mQuat);
    } else if (!cM::isZero(mSpeed)) {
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

bool dAcInsectGrasshopper_c::calcSurfaceBasis(const cM3dGPla &pla) {
    mMtx_c mtx;
    mUpDir = pla.GetN();
    mtx.setAxisRotation(mVec3_c::Ey, mRotation.y.radian_c());
    mtx.multVecSR(mVec3_c::Ez, mForwardDir);
    mSideDir = mUpDir.cross(mForwardDir);
    mForwardDir = mSideDir.cross(mUpDir);
    return mUpDir.normalizeRS() && mForwardDir.normalizeRS() && mSideDir.normalizeRS();
}

bool dAcInsectGrasshopper_c::shouldAddAttentionTarget() {
    if (dAcPy_c::LINK != nullptr && !dAcPy_c::LINK->isUsingBugnet()) {
        return false;
    }
    if (mStateMgr.isState(StateID_Wait) || mStateMgr.isState(StateID_Walk) || mStateMgr.isState(StateID_Jump)) {
        return true;
    }
    return false;
}

bool dAcInsectGrasshopper_c::checkTrampled() {
    if (mStateMgr.isState(StateID_Finalize) || mStateMgr.isState(StateID_Fly) || mStateMgr.isState(StateID_Jump)) {
        return false;
    }
    return isTrampledByLink();
}

bool dAcInsectGrasshopper_c::checkWall(cM3dGPla *pla, f32 distance) {
    mVec3_c start(mPosition.x, 50.0f + mPosition.y, mPosition.z);
    mVec3_c end;
    cLib::offsetPos(end, start, mRotation.y, mVec3_c::Ez * distance);
    if (dBgS_ObjLinChk::LineCross(&start, &end, this) && dBgS_ObjLinChk::ChkWall() && dBgS_ObjLinChk::GetTriPla(pla)) {
        return true;
    }
    return false;
}

void dAcInsectGrasshopper_c::playAnm(s32 anmIdx, f32 blend, bool force) {
    if (force || mAnmIdx != anmIdx) {
        mAnmIdx = anmIdx;
        mMdl.setAnm(getAnmName(anmIdx), m3d::PLAY_MODE_4, blend);
    }
}

const char *dAcInsectGrasshopper_c::getAnmName(s32 anmIdx) {
    if (getType() == TYPE_GRASSHOPPER) {
        return sGrasshopperAnmNames[anmIdx];
    }
    return sMantisAnmNames[anmIdx];
}

f32 dAcInsectGrasshopper_c::getEscapeRadiusWalk() {
    return 120.0f;
}

f32 dAcInsectGrasshopper_c::getEscapeRadiusRun() {
    return 450.0f;
}

f32 dAcInsectGrasshopper_c::getBugNetRadius() {
    return 300.0f;
}

f32 dAcInsectGrasshopper_c::getAttentionDist() {
    return 600.0f;
}

f32 dAcInsectGrasshopper_c::getWalkSpeed() {
    if (getType() == TYPE_GRASSHOPPER) {
        return 0.5f;
    }
    return 0.8f;
}

s32 dAcInsectGrasshopper_c::getJumpTime() {
    return 0;
}

s32 dAcInsectGrasshopper_c::getJumpCount() {
    return getType() == TYPE_GRASSHOPPER ? 1 : 2;
}

f32 dAcInsectGrasshopper_c::getJumpSpeed() {
    if (getType() == TYPE_GRASSHOPPER) {
        return 22.0f;
    }
    return 13.0f;
}

f32 dAcInsectGrasshopper_c::getJumpSpeedY() {
    if (getType() == TYPE_GRASSHOPPER) {
        return 25.0f;
    }
    return 7.0f;
}

s32 dAcInsectGrasshopper_c::getLastJumpCount() {
    if (getType() == TYPE_GRASSHOPPER) {
        return 1;
    }
    return 5;
}

s32 dAcInsectGrasshopper_c::getLastJumpTime() {
    return 0;
}

f32 dAcInsectGrasshopper_c::getFlySpeed() {
    if (getType() == TYPE_GRASSHOPPER) {
        return 40.0f;
    }
    return 30.0f;
}

s32 dAcInsectGrasshopper_c::getTurnSpeed() {
    if (getType() == TYPE_GRASSHOPPER) {
        return 1200;
    }
    return 500;
}

// Never read, probably the scale of the mantis
const f32 dAcInsectGrasshopper_HIO_c::field_0x60 = 3.7f;
