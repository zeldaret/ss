#include "d/a/d_a_insect_cicada.h"

#include "c/c_lib.h"
#include "c/c_math.h"
#include "d/a/d_a_player.h"
#include "d/a/npc/d_a_npc_insect_capture_game_kobun.h"
#include "d/col/bg/d_bg_s.h"
#include "d/col/bg/d_bg_s_lin_chk.h"
#include "d/col/cc/d_cc_s.h"
#include "d/d_sc_game.h"
#include "d/snd/d_snd_wzsound.h"
#include "d/t/d_t_insect.h"
#include "f/f_manager.h"
#include "m/m_mtx.h"
#include "m/m_sphere.h"
#include "s/s_Math.h"

const f32 dAcInsectCicada_HIO_c::sFlySpeed = 15.0f;
const f32 dAcInsectCicada_HIO_c::field_0x04 = 0.0f;
const f32 dAcInsectCicada_HIO_c::sEscapeRadiusWalk = 90.0f;
const f32 dAcInsectCicada_HIO_c::sEscapeRadiusRun = 300.0f;
const f32 dAcInsectCicada_HIO_c::sBugNetRadius = 200.0f;
const f32 dAcInsectCicada_HIO_c::sScale = 4.0f;
const f32 dAcInsectCicada_HIO_c::sAttentionDist = 600.0f;
const f32 dAcInsectCicada_HIO_c::sRollCrashDist = 500.0f;
const f32 dAcInsectCicada_HIO_c::field_0x20 = 0.0f;
const f32 dAcInsectCicada_HIO_c::field_0x24 = 10.0f;
const f32 dAcInsectCicada_HIO_c::field_0x28 = 0.0f;

static const char *sArcNames[] = {"InsectCicada"};
static const char *sMdlNames[] = {"InsectCicada"};
static const char *sAnmNames[] = {"InsectCicada_chirp", "InsectCicada_fly"};

SPECIAL_ACTOR_PROFILE(INSECT_CICADA, dAcInsectCicada_c, fProfile::INSECT_CICADA, 0x16C, 0, 2);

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

STATE_DEFINE(dAcInsectCicada_c, Wait);
STATE_DEFINE(dAcInsectCicada_c, Fly);
STATE_DEFINE(dAcInsectCicada_c, Finalize);
STATE_DEFINE(dAcInsectCicada_c, Dead);

bool dAcInsectCicada_c::createHeap() {
    void *file = getOarcResFile(sArcNames[0]);
    TRY_CREATE(mMdl.create(file, sMdlNames[0], sAnmNames[0], &mAllocator, 0x120));
    return true;
}

int dAcInsectCicada_c::create() {
    CREATE_ALLOCATOR_SIZE(dAcInsectCicada_c, 0x1000);

    mObjAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(50.0f, 50.0f);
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
        return FAILED;
    }
    mAreaCenter = tag->mPosition;
    mAreaRadius = dTgInsect_c::SCALE_X * tag->mScale.x;
    mAreaHeight = dTgInsect_c::SCALE_Y * tag->mScale.y;

    mVec3_c start = mPosition;
    mVec3_c end = mVec3_c::Ez;
    end.rotY(tag->mRotation.y);
    end *= dTgInsect_c::SCALE_X * tag->mScale.x;
    end += start;
    if (!attachToWall(start, end)) {
        return FAILED;
    }

    mMdl.getModel().setScale(4.0f, 4.0f, 4.0f);
    mObjAcch.SetGndThinCellingOff();
    mObjAcch.SetWaterNone();
    return SUCCEEDED;
}

int dAcInsectCicada_c::doDelete() {
    return SUCCEEDED;
}

int dAcInsectCicada_c::actorExecute() {
    checkArea();
    if (checkHit(mCcSph)) {
        mStateMgr.changeState(StateID_Dead);
    } else if (checkCaught(mCcSph)) {
        mStateMgr.changeState(StateID_Finalize);
    } else if (mCcSph.ChkTgHit() && mCcSph.ChkTgAtHitType(AT_TYPE_BELLOWS) && mStateMgr.isState(StateID_Wait)) {
        mStateMgr.changeState(StateID_Fly);
    } else if (mPosition.y < mAreaCenter.y - 10000.0f) {
        deleteRequest();
    }

    bool waiting = isWaiting();
    if (waiting && checkFrontRollCrash()) {
        mStateMgr.changeState(StateID_Fly);
    }

    updateBugNetSwing();
    mSurfaceChanged = 0;
    if (waiting) {
        moveOnSurface();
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

int dAcInsectCicada_c::draw() {
    drawModel(&mMdl.getModel());
    if (shouldDrawShadow()) {
        s32 zero = 0;
        f32 y = 25.0f + zero;
        mSphere_c sph(mVec3_c(0.0f, y, 0.0f), 25.0f + zero);
        drawShadow(mShadow, nullptr, mWorldMtx, sph, -1, -1, -1, -1, -1, mPosition.y - mObjAcch.GetGroundH());
    }
    return SUCCEEDED;
}

void dAcInsectCicada_c::initializeState_Wait() {
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    mStep = 0;
    mSpeed = 0.0f;
}
void dAcInsectCicada_c::executeState_Wait() {
    if (checkEscape()) {
        mStateMgr.changeState(StateID_Fly);
        return;
    }
    holdSound(SE_Cicada_CHIRP_LV);
    mMdl.play();
}
void dAcInsectCicada_c::finalizeState_Wait() {}

void dAcInsectCicada_c::initializeState_Fly() {
    mMdl.setAnm(sAnmNames[1], m3d::PLAY_MODE_4, 1.0f);
    mMdl.setRate(1.0f);
    if (dScGame_c::isCurrentStage("F302")) {
        mTimer = 180;
    } else {
        mTimer = 120;
    }
    s16 angle = cM::atan2s(mSurfacePlane.GetN().x, mSurfacePlane.GetN().z);
    mRotation.y = mTargetAngle = mAngle.y = angle + (s16)cM::rndFX(7282.0f);
    mWallCheckTimer = 5;
    mGravity = 0.0f;
    mTargetSpeed = 15.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectCicada_c::executeState_Fly() {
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

    static const f32 maxSpeedY = 25.0f;
    if (dScGame_c::isCurrentStage("F302")) {
        mVec3_c exitPos(-8622.0f, -500.0f, -3104.0f);
        if (exitPos.squareDistanceToXZ(mPosition) < 250000.0f) {
            if (mVelocity.y > maxSpeedY) {
                mVelocity.y = maxSpeedY;
            }
        } else if (mVelocity.y > 2.5f) {
            mVelocity.y = 2.5f;
        }
        if (mWallCheckTimer == 3) {
            s16 angle = (exitPos - mPosition).atan2sX_Z();
            mTargetAngle = angle + (s16)cM::rndFX(7282.0f);
        }
    } else if (mVelocity.y > maxSpeedY) {
        mVelocity.y = maxSpeedY;
    }

    sLib::addCalc(&mSpeed, mTargetSpeed, 0.2f, 5.0f, 1.0f);
    sLib::addCalc(&mGravity, 1.5f, 0.1f, 0.4f, 0.1f);
    sLib::addCalcAngle(mAngle.y.ref(), mTargetAngle, 8, 0x640);
    mRotation.y = mAngle.y;
    holdSound(SE_Cicada_FLY_LV);
    mMdl.play();
}
void dAcInsectCicada_c::finalizeState_Fly() {}

void dAcInsectCicada_c::initializeState_Finalize() {
    if (dAcPy_c::LINK != nullptr) {
        dAcPy_c::LINK->bugNetCollectTreasure(ITEM_SAND_CICADA);
    }
    dTgInsect_c *tag = static_cast<dTgInsect_c *>(mActorNode.get());
    if (tag != nullptr && tag->isSpawnSubtype(dTgInsect_c::SPAWN_BUG_MINIGAME)) {
        dAcNpcIcgKobun_c *kobun =
            static_cast<dAcNpcIcgKobun_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_ICGK, nullptr));
        if (kobun != nullptr) {
            kobun->fn_66_30C0(ITEM_SAND_CICADA);
        }
        tag->setCaught(this);
    }
}
void dAcInsectCicada_c::executeState_Finalize() {
    deleteRequest();
}
void dAcInsectCicada_c::finalizeState_Finalize() {}

void dAcInsectCicada_c::initializeState_Dead() {
    mCcSph.ClrTgSet();
    mCcSph.ClrCoSet();
    mMdl.setAnm(sAnmNames[0], m3d::PLAY_MODE_4, 0.0f);
    mMdl.setRate(0.0f);
    if (mCcSph.ChkTgHit()) {
        dAcObjBase_c *actor = mCcSph.GetTgActor();
        if (actor != nullptr) {
            s16 angle = cM::atan2s(mSurfacePlane.GetN().x, mSurfacePlane.GetN().z);
            mAngle.y = angle + cM::rndInt(0x71C);
        }
        mSpeed = 3.5f;
        mVelocity.y = 0.0f;
        mGravity = -1.3f;
        mStep = 0;
    }
    mHeightOffset = 0.0f;
    unsetActorProperty(AC_PROP_0x1);
}
void dAcInsectCicada_c::executeState_Dead() {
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
void dAcInsectCicada_c::finalizeState_Dead() {}

void dAcInsectCicada_c::updateMatrix() {
    mMtx_c mtx;
    PSMTXIdentity(mtx);
    f32 rate = 0.25f;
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
    } else if (mUpDir.normalizeRS() && mForwardDir.normalizeRS() && mSideDir.normalizeRS()) {
        mtx.setBase(0, mSideDir);
        mtx.setBase(1, mUpDir);
        mtx.setBase(2, mForwardDir);
    }

    EGG::Quatf q;
    mtx.toQuat(q);
    mQuat.slerpTo(q, rate, mQuat);
    mtx.fromQuat(mQuat);
    mWorldMtx.transS(mPosition.x, mPosition.y + mHeightOffset, mPosition.z);
    mWorldMtx += mtx;
    mMdl.getModel().setLocalMtx(mWorldMtx);
    mMdl.getModel().calc(false);
}

bool dAcInsectCicada_c::attachToWall(const mVec3_c &start, const mVec3_c &end) {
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
    mRotation.y = cM::rndFX(1820.0f);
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

void dAcInsectCicada_c::checkArea() {
    f32 maxDistSq = square(0.8f * mAreaRadius);
    mIsOutOfAreaRadius = mAreaCenter.squareDistanceToXZ(mPosition) > maxDistSq;
    mIsOutOfAreaHeight = mPosition.y > mAreaCenter.y + mAreaHeight || mPosition.y < mAreaCenter.y;
    mIsOutOfArea = mIsOutOfAreaRadius || mIsOutOfAreaHeight;
    if (!mIsOutOfArea) {
        mIsReturning = 0;
    }
}

void dAcInsectCicada_c::preAttention() {
    mPositionCopy2 = mPosition;
    mPositionCopy3 = mPosition;
    mPositionCopy3 += mSurfacePlane.GetN() * 10.0f;
}

bool dAcInsectCicada_c::shouldAddAttentionTarget() {
    if (!isLinkUsingBugNet()) {
        return false;
    }
    return mStateMgr.isState(StateID_Wait);
}

bool dAcInsectCicada_c::isWaiting() {
    return mStateMgr.isState(StateID_Wait);
}
