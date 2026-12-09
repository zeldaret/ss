#include "d/a/d_a_player.h"

#include "c/c_math.h"
#include "common.h"
#include "d/a/d_a_base.h"
#include "d/a/e/d_a_en_base.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/a/obj/d_a_obj_bomb.h"
#include "d/a/obj/d_a_obj_boomerang.h"
#include "d/col/bg/d_bg_s.h"
#include "d/col/c/c_m3d_g_pla.h"
#include "d/d_cs_game.h"
#include "d/d_gfx.h"
#include "d/d_sc_game.h"
#include "d/lyt/meter/d_lyt_meter.h"
#include "f/f_profile.h"
#include "f/f_profile_name.h"
#include "m/m3d/m_bline.h"
#include "s/s_Math.h"
#include "toBeSorted/minigame_mgr.h"

#include <stddef.h>

SPECIAL_ACTOR_PROFILE(PLAYER, dAcPy_c, fProfile::PLAYER, 0x29, 0, 0x94);

dAcPy_c *dAcPy_c::LINK;

bool dAcPy_c::fn_801C5C80() {
    bool ret = false;
    if (mStamina == 0 && field_0x49C8 == 0 && (!isInEvent() || mEventState.field_0x04 == 0x12)) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isSprintingFast() {
    bool ret = false;
    if (checkSwordAndMoreStates(SPRINTING) && field_0x44A8 > 33.5f) {
        ret = true;
    }
    return ret;
}

void dAcPy_c::depleteStaminaFromHeavyObject() {
    dAcObjBase_c *pCarried = mCarriedActorRef.get();
    if (pCarried != nullptr && mCurrentAction != 0x3F && !checkFlags0x350(0x8000) &&
        pCarried->mLinkage.checkFlag(0x4)) {
        s32 amount = 1500;
        if (checkActionFlags(FLG0_STATIONARY)) {
            amount = 600;
        }
        depleteStamina(amount, 1, 0);
    }
}

void dAcPy_c::fn_801C68E0() {
    if (!checkFlags0x340(0x100)) {
        depleteStamina(200, 1, 2);
        if (mStamina == 0) {
            if (field_0x437B == 0) {
                fn_80218AF0();
            } else {
                field_0x437B--;
            }
        }
    } else {
        fn_802159B0();
    }
}

void dAcPy_c::refillStamina() {
    if (mStamina == STAMINA_MAX) {
        return;
    }
    if (mStamina == 0) {
        onModelUpdateFlag(0x400);
    }
    mStamina = STAMINA_MAX;
    field_0x43DC = 0;
    field_0x43DA = 0;
}

bool dAcPy_c::fn_801C69A0() {
    return mStamina == 0 || checkModelUpdateFlag(0x400);
}

void dAcPy_c::restoreStamina() {
    refillStamina();
    restoreStaminaWheelGraphic();
}

void dAcPy_c::fn_801C6A10(s32 amount, bool b) {
    // NONMATCHING - regalloc / scheduling
    s32 stamina = amount * 100;
    s32 mode = 0;
    if (b) {
        mode = 2;
    }
    depleteStamina(stamina, 30, mode);
}

void dAcPy_c::addStamina(s32 amount) {
    u32 prev = mStamina;
    if (prev >= STAMINA_MAX) {
        return;
    }
    mStamina = prev + amount * 100;
    if (mStamina >= STAMINA_MAX) {
        mStamina = STAMINA_MAX;
        if (prev == 0) {
            onModelUpdateFlag(0x400);
        }
    }
    field_0x43DC = 0;
    restoreStaminaWheelGraphic();
}

f32 dAcPy_c::getStaminaRatio() const {
    return 0.000001f * mStamina;
}

static mColor sScreenOverlayColor(0xFF, 0x00, 0x00, 0x40);

inline dAcPyEventState_c::dAcPyEventState_c(dAcPy_c *owner)
    : field_0x08(0x10), mEvent(*owner, nullptr), mAnmCallback(owner) {}

#pragma dont_inline on
dAcPy_c::dAcPy_c()
    : mpAnmTexSrt0(nullptr),
      mpAnmTexSrt1(nullptr),
      mpAnmTexSrt2(nullptr),
      mHeldResFile(nullptr),
      mResFile_0x16F4(nullptr),
      mEmitter_0x1728(this),
      mEmitter_0x175C(this),
      mEmitter_0x1790(this),
      mEmitter_0x17C4(this),
      mEmitter_0x17F8(this),
      mEmitter_0x182C(this),
      mEmitter_0x1860(this),
      mEmitter_0x1894(this),
      mEmitter_0x18C8(this),
      mEmitter_0x18FC(this),
      mEmitter_0x1930(this),
      mEmitter_0x1964(this),
      mEmitter_0x1998(this),
      mEmitter_0x19CC(this),
      mEmitter_0x1A00(this),
      mEmitter_0x1A34(this),
      mEffectCallback_0x1C58(0.7f, 0.8f),
      mEmitter_0x1CA0(this),
      mEffectCallback_0x1CD4(0.7f, 0.8f),
      mEmitter_0x1D1C(this),
      mEmitter_0x1D50(this),
      mScreenOverlay(
          sScreenOverlayColor, 0xFF, dGfx_c::getCurrentScreenTopF(), dGfx_c::getCurrentScreenBottomF(),
          dGfx_c::getWidth4x3LeftF(), dGfx_c::getWidth4x3RightF()
      ),
      field_0x40F8(0),
      mEventState(this),
      mActorTracker(this),
      mSoundInfo0(this),
      mSoundInfo1(this),
      mSoundInfo2(this),
      mSoundInfo3(this),
      mSoundInfo4(this),
      mSoundInfo5(this),
      field_0x4348(0xD2),
      field_0x435E(0x24),
      field_0x436A(0x7E),
      field_0x4377(0x5E),
      field_0x4378(1),
      field_0x437E(5),
      field_0x4389(0xFF),
      field_0x438A(0xFF),
      field_0x438E(2),
      field_0x438F(6),
      field_0x4397(0xFF),
      field_0x4398(0xFF),
      field_0x43AF(8),
      field_0x43B1(-1),
      field_0x43B2(8),
      field_0x43BD(0xFF),
      mCurrentItem(0xB),
      field_0x43CC(0xB),
      field_0x43CE(0xB),
      field_0x43E0(0xB),
      field_0x43FA(0),
      field_0x43FC(0),
      field_0x43FE(-1),
      field_0x4400(-1),
      field_0x4402(-1),
      field_0x4404(-1),
      field_0x4406(-1),
      field_0x4408(-1),
      field_0x440A(-1),
      field_0x440C(-1),
      field_0x440E(-1),
      field_0x4410(-1),
      field_0x4412(-1),
      field_0x4414(-1),
      field_0x4446(mRotation.y),
      field_0x4462(mRotation.y),
      field_0x4470(mRotation.y),
      mStamina(STAMINA_MAX),
      field_0x449C(0x98),
      field_0x44B8(-1000000000.0f),
      field_0x4510(-1000000000.0f),
      field_0x4514(-1000000000.0f),
      field_0x4528(-5000.0f),
      field_0x45B4(mVec3_c::Ex),
      field_0x45C0(mVec3_c::Ey),
      field_0x45CC(mVec3_c::Ez),
      field_0x45D8(mVec3_c::Ex),
      field_0x45E4(mVec3_c::Ey),
      field_0x45F0(mVec3_c::Ez),
      field_0x4794(mPosition),
      field_0x47D0(mPosition),
      field_0x4890(mVec3_c::Ez),
      mWhipLine(nullptr) {
    LINK2 = this;
}
#pragma dont_inline reset

static bool sUnkFlag_805757BC;

dAcPy_c::~dAcPy_c() {
    s32 item;
    if (field_0x4353 == 0xE) {
        item = 0x11;
    } else if (isItemInOneHandMaybe(1) && !checkFlags0x340(0x200) && !isDeadOrIncapacitated() &&
               !checkFlags0x340(0x2) && !isInMinigameBambooCutting() && mCurrentItem != 7) {
        item = mCurrentItem;
    } else {
        if (field_0x4353 == 7) {
            applyDamageOrHeal(getCurrentHealthCapacity(), true, true);
        }
        item = -1;
    }
    LINK2 = nullptr;
    dScGame_c::GetInstance()->saveLinkState(
        nw4r::math::FAbs(mSpeed), checkFlags0x340(0x200) ? STAMINA_MAX : mStamina, item, mCurrentAction
    );
    sUnkFlag_805757BC = false;
}

namespace {
bool isProfile(dAcBase_c *pActor, ProfileName profile) {
    return pActor && pActor->mProfileName == profile;
}
} // namespace

bool dAcPy_c::ObjectArray::insert(dAcObjBase_c *pObj) {
    for (size_t i = 0; i < sNumObjects; ++i) {
        if (mObjs[i].get() != pObj) {
            continue;
        }

        if (isProfile(pObj, fProfile::BOMB)) {
            mCounter[i] = MAX(0, static_cast<dAcBomb_c *>(pObj)->getFuseTimer()) + 3;
        } else {
            mCounter[i] = 90;
        }
        return true;
    }

    for (size_t i = 0; i < sNumObjects; ++i) {
        if (mObjs[i].get() != nullptr) {
            continue;
        }

        mObjs[i].link(pObj);

        if (isProfile(pObj, fProfile::BOMB)) {
            mCounter[i] = MAX(0, static_cast<dAcBomb_c *>(pObj)->getFuseTimer()) + 3;
        } else {
            mCounter[i] = 90;
        }
        return true;
    }

    return false;
}

void dAcPy_c::ObjectArray::execute() {
    // Unlink Object as needed
    for (int i = 0; i < sNumObjects; ++i) {
        dAcObjBase_c *pObj = mObjs[i].get();
        if (isProfile(pObj, fProfile::BOMB)) {
            if (static_cast<dAcBomb_c *>(pObj)->isState(dAcBomb_c::StateID_Explode)) {
                mObjs[i].unlink();
                mCounter[i] = 0;
            }
        } else {
            if (--mCounter[i] == 0) {
                mObjs[i].unlink();
            }
        }
    }

    // Try to bubble objects left
    // This seems buggy if multiple objects arent link consecutively
    int lastOccupiedObject = sNumObjects;
    for (int i = sNumObjects - 1; i >= 0; --i) {
        // Skip Occupied objects
        if (mObjs[i].isLinked()) {
            lastOccupiedObject = i;
            continue;
        }

        if (lastOccupiedObject != sNumObjects) {
            mObjs[i].link(mObjs[lastOccupiedObject].get());
            mCounter[i] = mCounter[lastOccupiedObject];
            mObjs[lastOccupiedObject].unlink();

            lastOccupiedObject = sNumObjects;
        }
    }
}

dAcObjBase_c *dAcPy_c::ObjectArray::get(s32 index) {
    if (index >= sNumObjects) {
        return nullptr;
    }

    return mObjs[index].get();
}

void dAcPy_c::ObjectArray::removeBombs() {
    for (int i = 0; i < sNumObjects; ++i) {
        dAcObjBase_c *pObj = get(i);
        if (pObj != nullptr) {
            if (pObj->mProfileName == fProfile::BOMB) {
                dAcBomb_c *pBomb = static_cast<dAcBomb_c *>(pObj);
                pBomb->deleteRequest();
                pBomb->mEffect1.remove(true);
                pBomb->mEffect2.remove(true);
            }
        }
    }
}

bool dAcPy_c::isInMinigameInsectCapture() {
    return MinigameManager::GetInstance()->checkInInsectCapture();
}
bool dAcPy_c::isInMinigamePumpkinCarry() {
    return MinigameManager::GetInstance()->checkInPumpkinCarry();
}
bool dAcPy_c::isInMinigameBambooCutting() {
    return MinigameManager::GetInstance()->checkInBambooCutting();
}
bool dAcPy_c::isInMinigameThrillDigger() {
    return MinigameManager::GetInstance()->checkInThrillDigger();
}
bool dAcPy_c::isInMinigameFunFunIsland() {
    return MinigameManager::GetInstance()->checkInFunFunIsland();
}
bool dAcPy_c::isInMinigameHouseCleaning() {
    return MinigameManager::GetInstance()->checkInHouseCleaning();
}
bool dAcPy_c::isInMinigameTrialTimeAttack() {
    return MinigameManager::GetInstance()->checkInTrialTimeAttack();
}
bool dAcPy_c::isInMinigameBossRush() {
    return MinigameManager::GetInstance()->checkInBossRush();
}
bool dAcPy_c::isInMinigamePumpkinArchery() {
    return MinigameManager::GetInstance()->checkInPumpkinArchery();
}
bool dAcPy_c::isInMinigameHarpPlaying() {
    return MinigameManager::GetInstance()->checkInHarpPlaying();
}
bool dAcPy_c::isInMinigameRollerCoaster() {
    return MinigameManager::GetInstance()->checkInRollerCoaster();
}
bool dAcPy_c::isInMinigameSprialChargeTutorial() {
    return MinigameManager::GetInstance()->checkInSprialChargeTutorial();
}

// Virtual overrides

int dAcPy_c::doDelete() {
    fn_801E4C60();
    LINK = nullptr;
    return SUCCEEDED;
}

int dAcPy_c::preDraw() {
    offModelUpdateFlag(0x4000000);
    return dAcObjBase_c::preDraw() != NOT_READY;
}

UNKWORD dAcPy_c::IfCurrentActionToActor(dAcBase_c *ac, UNKWORD action) {
    bool ret = false;
    if (mCurrentAction == action && !checkFlags0x340(0x200) && mActionState.mActorRef.get() == ac) {
        ret = true;
    }
    return ret;
}

void dAcPy_c::set0x439F(dAcBase_c *ac, UNKWORD value) {
    if (field_0x439F != 0) {
        return;
    }
    if (value >= 11) {
        return;
    }
    field_0x439F = value;
    mActorRef_0x3810.link(static_cast<dAcObjBase_c *>(ac));
}

bool dAcPy_c::isLiftingObject() {
    return isInPickingUpAnimation();
}

bool dAcPy_c::isCarryingBomb() {
    return isProfile(mCarriedActorRef.get(), fProfile::BOMB);
}

bool dAcPy_c::isUsingHarp() {
    return mCurrentItem == 9;
}

bool dAcPy_c::isUsingWhip() const {
    return mCurrentItem == 6;
}

f32 dAcPy_c::someFloatWithWhip() {
    if (mCurrentItem == 6) {
        return mItemState.field_0x7C;
    }
    return 0.0f;
}

mAng dAcPy_c::vt_0x0F8() {
    return field_0x4432;
}

mAng dAcPy_c::vt_0x0FC() {
    return field_0x4434;
}

bool dAcPy_c::isCrawling() {
    bool ret = false;
    if (mCurrentAction == 0x66 && mActionState.field_0x01 != 0) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isUsingSword() {
    return mCurrentItem == 0x11;
}

bool dAcPy_c::isUsingMitts() {
    return mCurrentItem == 7;
}

dAcEnBase_c *dAcPy_c::getTargetedActor1() const {
    return static_cast<dAcEnBase_c *>(const_cast<dAcObjBase_c *>(mTargetedActorRef.get()));
}

dAcObjBase_c *dAcPy_c::checkBeetleActorReferences(s32 idx) {
    return mOwnedObjects.get(idx);
}

s32 dAcPy_c::getBeetleActorReferencesSize() {
    return ObjectArray::sNumObjects;
}

bool dAcPy_c::isBurning() {
    return mBurningTimer != 0;
}

bool dAcPy_c::isShocked() {
    return mShockedTimer != 0;
}

bool dAcPy_c::isCursed() {
    return mCursedTimer != 0;
}

bool dAcPy_c::isSmelly() {
    return mSmellyTimer != 0;
}

f32 dAcPy_c::getCurrentAnimFrame() const {
    return mAnmChrs[0].getFrame();
}

f32 dAcPy_c::getFloatIfStruggling() {
    if (field_0x40FC == 0x18C) {
        return mAnmChrs[0].getFrame();
    }
    return 0.0f;
}

bool dAcPy_c::isSwimming() {
    // NONMATCHING - field_0x40FC should only be loaded once
    return isSwimAnim() || field_0x40FC == 0x7A;
}

bool dAcPy_c::isGustBellowsBeingBlown() {
    bool ret = false;
    if (checkActionFlagsCont(0x100) && mItemState.field_0x04 == 2) {
        ret = true;
    }
    return ret;
}

const mAng3_c &dAcPy_c::getPointedAngle() const {
    return mItemState.field_0x1C;
}

const mVec3_c &dAcPy_c::getBellowsPosOrOtherVec3F() const {
    if (mCurrentItem == 5) {
        return mItemState.field_0x4C;
    }
    return mTranslationHand[1];
}

bool dAcPy_c::isOffeset0x435eEqual0x20() {
    return field_0x435E == 0x20;
}

f32 dAcPy_c::vt_0x1A0() {
    return mWorldMtx.m[1][3] - mPosition.y;
}

const mVec3_c &dAcPy_c::vt_0x1A4() {
    return field_0x47C4;
}

f32 dAcPy_c::vt_0x1A8() {
    return field_0x44C8;
}

f32 dAcPy_c::vt_0x1AC() {
    return mPosition.y - field_0x44B8;
}

bool dAcPy_c::isByte0x434eEqual7() {
    return field_0x434E == 7;
}

dAcObjBase_c *dAcPy_c::getBeetleInFlight() const {
    return const_cast<dAcBoomerang_c *>(mBeetleRef.get());
}

dAcObjBase_c *dAcPy_c::getActorInActorRef1() {
    return mActorRef1.get();
}

bool dAcPy_c::doesActorRef1Exist() {
    return field_0x43E2 != 0;
}

void dAcPy_c::unlinkActorRef1() {
    mActorRef1.unlink();
    field_0x43E2 = 0;
}

bool dAcPy_c::isChargingWeapon() {
    return mAnimations[5] == 0x19F;
}

bool dAcPy_c::isWeaponChargedFully() {
    return mAnimations[5] == 0x1A1;
}

s32 dAcPy_c::sizeOfActorRefs_16() {
    return ObjectArray::sNumObjects;
}

UNKWORD dAcPy_c::vt_0x1F0() {
    bool ret = false;
    if (checkActionFlags(FLG0_IN_WATER) && checkFlags0x340(0x100) && mActorRef_0x381C.get() != nullptr) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::didDiveSky_and_other() {
    bool ret = false;
    if (mCurrentAction == 0x12 && mActionState.field_0x00 == 0) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::didDiveSky_andNotOther() {
    bool ret = false;
    if (mCurrentAction == 0x12 && mActionState.field_0x00 != 0) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::isLandingFromSailcloth() {
    return field_0x40FC == 0xEF;
}

bool dAcPy_c::isBeingPulledFromRightClawshot() {
    bool ret = false;
    if (mCurrentAction == 0x5A && mItemState.field_0x12 == 1) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isBeingPulledByLeftClawshot() {
    bool ret = false;
    if (mCurrentAction == 0x5A && mItemState.field_0x12 == 0) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isDashing() {
    return field_0x40FC == 0x14 || field_0x40FC == 0x15;
}

bool dAcPy_c::isSliding() {
    bool ret = false;
    if (mCurrentAction == 9 && mActionState.field_0x00 != 0) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isSlding2() {
    bool ret = false;
    if (mCurrentAction == 9 && mActionState.field_0x00 == 0) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::vt_0x214() {
    return 0;
}

bool dAcPy_c::isinMpPosePower() {
    return mAnimations[1] == 0x123;
}

dAcObjBase_c *dAcPy_c::getRidingActor() {
    return mRidingActorRef.get();
}

dAcBase_c *dAcPy_c::getTurnableSwitch() {
    if (mCurrentAction == 0x86) {
        return mActionState.mActorRef.get();
    }
    return nullptr;
}

UNKWORD dAcPy_c::vt_0x230() {
    bool ret = false;
    if (mCurrentAction == 0x8C && mActionState.field_0x00 != 0) {
        ret = true;
    }
    return ret;
}

dAcBase_c *dAcPy_c::vt_0x234() {
    if (mCurrentAction == 0x8C) {
        return mActionState.mActorRef.get();
    }
    return nullptr;
}

f32 dAcPy_c::vt_0x240() {
    return field_0x44E0 - mPosition.y;
}

bool dAcPy_c::isAttackingUnderground() {
    return (s32)mAnimations[5] == 0x159 || (s32)mAnimations[5] == 0x158;
}

mAng dAcPy_c::vt_0x258() const {
    return field_0x444C;
}

f32 dAcPy_c::vt_0x260() const {
    f32 ratio = 0.000025f * (mPosition.y - -20000.0f);
    if (ratio < 0.0f) {
        return 0.0f;
    }
    if (ratio > 1.0f) {
        return 1.0f;
    }
    return ratio;
}

dAcBase_c *dAcPy_c::getGroosenatorIfIn() {
    if (mCurrentAction == 0x95) {
        return mActionState.mActorRef.get();
    }
    return nullptr;
}

mAng dAcPy_c::vt_0x274() {
    return field_0x4462;
}

const mVec3_c &dAcPy_c::vt_0x278() const {
    return field_0x46B0;
}

const mVec3_c &dAcPy_c::getSwordPos() const {
    return mSwordPos;
}

UNKWORD dAcPy_c::vt_0x280() {
    return field_0x4391 != 0;
}

bool dAcPy_c::isUsingBugnet() const {
    return mCurrentItem == 8;
}

const mVec3_c &dAcPy_c::getBugNetPos() const {
    if (mCurrentItem == 8) {
        return mItemState.field_0x4C;
    }
    return mTranslationHand[1];
}

bool dAcPy_c::isUsingBugnet1() {
    bool ret = false;
    if (mCurrentItem == 8 && mItemState.field_0x00 != 0) {
        ret = true;
    }
    return ret;
}

mAng dAcPy_c::somethingSwitchDials() {
    if (mCurrentAction == 0x86) {
        return mActionState.field_0x14;
    }
    return 0;
}

UNKWORD dAcPy_c::vt_0x298() {
    return mEventState.field_0x0C == 5 || mEventState.field_0x0C == 6;
}

UNKWORD dAcPy_c::getDieLargeDamageDir() {
    // NONMATCHING - last comparison should branch
    if (field_0x40FC == 0x6F) {
        return 1;
    }
    if (field_0x40FC == 0x72) {
        return 2;
    }
    if (field_0x40FC == 0x71) {
        return 3;
    }
    return 0;
}

void dAcPy_c::doGameOver() {
    someFlags_0x340 |= 0x4;
    handleGameover(0, 0);
}

bool dAcPy_c::isRunningUpWall() {
    bool ret = false;
    if (mCurrentAction == 0x1E && mActionState.field_0x03 != 0) {
        ret = true;
    }
    return ret;
}

void dAcPy_c::vt_0x2AC() {
    if (isInEvent()) {
        mEventState.field_0x00 = 3;
    }
}

void dAcPy_c::vt_0x2B0() {
    if (mEventState.field_0x00 == 3) {
        mEventState.field_0x00 = 0;
    }
}

void dAcPy_c::unlinkActorRef9() {
    mActorRef9.unlink();
}

bool dAcPy_c::vt_0x2C0() {
    return (mEventState.field_0x08 >> 18) & 1;
}

bool dAcPy_c::vt_0x2C4() {
    return mEventState.field_0x08 & 1;
}

bool dAcPy_c::isRecovering() const {
    bool ret = false;
    if ((mCurrentAction == 0x37 && mActionState.field_0x0E != 0) || checkFlags0x340(0x1000000)) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isDrinkingPotion() {
    // NONMATCHING - mAnimations[5] should only be loaded once
    return isDrinkAnim() || mAnimations[5] == 0x1B5;
}

bool dAcPy_c::isHealingShield() {
    return mAnimations[5] == 0x1BA;
}

bool dAcPy_c::isBottleOut() {
    return mAnimations[5] == 0x127;
}

bool dAcPy_c::isUsingBottle() const {
    return mCurrentItem == 0xD;
}

void dAcPy_c::transformBackbone1(nw4r::g3d::WorldMtxManip *) {}

bool dAcPy_c::isMPPose() {
    return (s32)mAnimations[5] == 0x1A9 || (s32)mAnimations[5] == 0x1AC;
}

const mVec3_c &dAcPy_c::vt_0x304() const {
    if (field_0x360 & 0x400) {
        return field_0x47DC;
    }
    return mVec3_c::Zero;
}

mAng dAcPy_c::getArmZRot(s32 which) {
    if (field_0x360 & 0x400) {
        if (which == 2) {
            return field_0x4448;
        }
        return field_0x4456[which];
    }
    return 0;
}

UNKWORD dAcPy_c::vt_0x310() {
    return 0;
}

UNKWORD dAcPy_c::vt_0x314() {
    return 0;
}

UNKWORD dAcPy_c::vt_0x318() {
    return 0;
}

void dAcPy_c::set0x43DE(s16 value) {
    field_0x43DE = value;
}

void dAcPy_c::finishPlayingHarp(UNKWORD a, f32 f) {
    if (mCurrentAction != 0xB8) {
        return;
    }
    mActionState.field_0x38 = f;
    mActionState.field_0x28 = a;
    mActionState.field_0x00 = 1;
}

mVec3_c *dAcPy_c::somethingWithWHip() {
    if (mCurrentItem == 6) {
        return mWhipLine->getLine(0)->mpPathArr;
    }
    return nullptr;
}

void dAcPy_c::store2Floats0x4500(f32 a, f32 b) {
    field_0x4500 = a;
    field_0x4504 = b;
}

void dAcPy_c::applyDamageWithIFrames(dAcObjBase_c *pActor, u8 amount, UNKWORD c) {
    applyDamage(pActor, amount, c, 1, 0);
}

void dAcPy_c::canHandleGameOver(u8 a, u8 b, bool immediate) {
    if (checkFlags0x340(0x4000)) {
        return;
    }
    field_0x439C = a;
    field_0x439D = b;
    if (immediate) {
        handleGameover(1, b);
    } else {
        onForceOrPreventActionFlags(0x1000000);
    }
}

dAcObjBase_c *dAcPy_c::checkRefArrayAtIndex(s32 idx) {
    return mOwnedProjectiles.get(idx);
}

void dAcPy_c::setVecIfInFreeFall(const mVec3_c &v) {
    if (mCurrentAction != 0x13) {
        return;
    }
    mActionState.field_0x64 = v;
}

void dAcPy_c::setActorRef10(dAcBase_c *pActor, const mVec3_c &v) {
    field_0x4740 = v;
    mActorRef10.link(pActor);
}

void dAcPy_c::setActorRef11(dAcObjBase_c *pActor) {
    mActorRef11.link(pActor);
}

void dAcPy_c::setActorRef9(dAcObjBase_c *pActor) {
    mActorRef9.link(pActor);
}

f32 dAcPy_c::getShieldRegenProgressMaybe(s32 slot) {
    return 1.0f - (1.0f / 90.0f) * field_0x436F[slot];
}

UNKWORD dAcPy_c::vt_0x084(dAcBase_c *ac, UNKWORD action) {
    if (mActorRef_0x3810.get() == ac) {
        field_0x439F = 0;
        mActorRef_0x3810.unlink();
        return 1;
    }
    if (IfCurrentActionToActor(ac, action)) {
        mActionState.field_0x28 = -1;
        return 1;
    }
    return 0;
}

void dAcPy_c::relatedToUsingItem0x11() {
    mSwordAndMoreStates &= ~0x10000;
    if (!isInEvent()) {
        doRoll(0);
    }
    useItem(0x11, 0);
}

bool dAcPy_c::isThrowingOrRollingItem() {
    bool ret = false;
    if (isInThrowingAnimation() || isRollingItem()) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::canThrowObject() {
    bool ret = false;
    if (mCarriedActorRef.get() != nullptr && getHeightStateForHeldItem(field_0x44F4) == 0) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::canRollObject() {
    bool ret = false;
    if (mCarriedActorRef.get() != nullptr && getHeightStateForHeldItem(field_0x44F4) == 2) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isPullingOutBomb() {
    bool ret = false;
    if (isInTakingOutAnim() && field_0x43CC == 0) {
        ret = true;
    }
    return ret;
}

const mVec3_c *dAcPy_c::anotherThingWithWhip() {
    if (mCurrentItem == 6) {
        return &mWhipLine->getLine(0)->mpPathArr[99];
    }
    return nullptr;
}

bool dAcPy_c::tryGrabItemWithWhip(dAcObjBase_c *pObj) {
    if (mCurrentItem == 6 && mItemState.mActorRef.get() == nullptr && pObj != nullptr) {
        grabWhippedObject(pObj);
        return true;
    }
    return false;
}

UNKWORD dAcPy_c::getItemFromClawshotsMaybe(dAcObjBase_c *pObj, UNKWORD arg) {
    if ((s32)mCurrentItem == 2 && mItemState.field_0x0E == 6 && mItemState.mActorRef.get() == pObj) {
        somethingAttachedClaws(pObj);
        fn_801F8590(arg);
        return 1;
    }
    return 0;
}

bool dAcPy_c::isUsingShield() {
    bool ret = false;
    if (mCurrentAction == 0x49 || canBlockAttack()) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::vt_0x124() {
    // NONMATCHING - regalloc
    return fn_8023B4C0() || ((field_0x4364 >> 2) & 1) || nw4r::math::VEC3LenSq(field_0x459C[0]) > 4.0f;
}

UNKWORD dAcPy_c::vt_0x128() {
    // NONMATCHING - regalloc
    return fn_8023B4B0() || nw4r::math::VEC3LenSq(field_0x459C[1]) > 4.0f;
}

UNKWORD dAcPy_c::vt_0x12C() {
    UNKWORD count = 0;
    if (vt_0x128()) {
        count = 1;
    }
    if (vt_0x124()) {
        count++;
    }
    return count;
}

UNKWORD dAcPy_c::vt_0x154() {
    bool ret = false;
    if (mAcch.ChkGndHit() && !IsGroundTypeVoid(mGroundType)) {
        ret = true;
    }
    return ret;
}

cBgS_PolyInfo *dAcPy_c::vt_0x158() {
    return &static_cast<cBgS_PolyInfo &>(mAcch.GetGnd());
}

const dAcObjBase_c *dAcPy_c::vt_0x15C() {
    if (fn_801DCF20()) {
        return dBgS::GetInstance()->GetActorPointer(mAcch.GetGnd());
    }
    return nullptr;
}

f32 dAcPy_c::getYPos() {
    return mAcch.GetGroundH();
}

f32 dAcPy_c::vt_0x164() {
    if (checkActionFlags(FLG0_SWING_ROPE | FLG0_HANGING_LEDGE)) {
        return field_0x450C;
    }
    return mAcch.GetGroundH();
}

void dAcPy_c::setWindMillPos(mVec3_c *position) const {
    if (mCurrentItem != 5) {
        return;
    }
    if (!checkActionFlagsCont(0x100)) {
        return;
    }
    dAcPy_c *self = const_cast<dAcPy_c *>(this);
    self->mItemState.field_0x64 = *position;
    self->field_0x360 |= 0x1000;
    self->field_0x44A8 = 0.0f;
}

UNKWORD dAcPy_c::vt_0x1E0() {
    bool ret = false;
    if (isBow(mCurrentItem) && mItemState.field_0x0E == 0 && fn_80209DD0()) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isPushingBlock() {
    bool ret = false;
    bool pushing = false;
    if (mCurrentAction == 0x6C && isPushSpeedAboveThreshold()) {
        pushing = true;
    }
    if (pushing && fn_80201B10() != 1) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::vt_0x25C() {
    bool ret = false;
    if (fn_801DCF20() && dBgS::GetInstance()->ChkMoveBG(mAcch.GetGnd(), true)) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::doesGameOver(s32 arg) {
    if (!checkFlags0x340(0x4000)) {
        someFlags_0x340 |= 0x2;
        handleGameover(0, arg);
    }
    return true;
}

bool dAcPy_c::isOnTightRope() {
    // NONMATCHING - regalloc
    bool onRope = false;
    bool notMounting = false;
    bool ret = false;
    if (checkActionFlags(FLG0_TIGHT_ROPE) && checkActionFlags(FLG0_HANGING_ITEM)) {
        onRope = true;
    }
    if (onRope && field_0x40FC != 0x16A) {
        notMounting = true;
    }
    if (notMounting && field_0x40FC != 0x16B) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::canBlockAttack() {
    bool ret = false;
    if (checkSwordAndMoreStates(SHIELD_OUT) && !isInEvent() && !(field_0x360 & 0x4) && mCurrentAction != 0x48 &&
        mCurrentAction != 0x33) {
        ret = true;
    }
    return ret;
}

void dAcPy_c::vt_0x30C(mVec3_c &res) {
    if (someFlags_0x358 & 0x8) {
        res.set(1.3f, 0.0f, 0.3f);
    } else {
        res.set(1.0f, 0.0f, 0.3f);
    }
}

f32 dAcPy_c::vt_0x090() {
    if (checkActionFlagsCont(0x200000)) {
        f32 ratio = mActionState.field_0x28 * (1.0f / mActionState.field_0x34);
        return cM::minMaxLimit(ratio, 0.0f, 1.0f);
    }
    return 0.0f;
}

mVec3_c *dAcPy_c::vt_0x0AC() {
    static mVec3_c sPos;
    if (checkFlags0x354(0x40)) {
        const nw4r::math::MTX34 *mtx = mMdl_0x16D4.getLocalMtx();
        sPos.x = mtx->_03;
        sPos.y = mtx->_13;
        sPos.z = mtx->_23;
        return &sPos;
    }
    if (checkFlags0x354(0x8000)) {
        const nw4r::math::MTX34 *mtx = mMdl_0x169C.getLocalMtx();
        sPos.x = mtx->_03;
        sPos.y = mtx->_13;
        sPos.z = mtx->_23;
        return &sPos;
    }
    return nullptr;
}

bool dAcPy_c::isUsingBomb() {
    bool ret = false;
    if (isNotUsingTwoHandedItem() || (isCarryingBomb() && (isLiftingObject() || isThrowingOrRollingItem()))) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::hasLessThanQuarterHealth(bool ignoreEvent) {
    // NONMATCHING - regalloc
    if (!ignoreEvent && isInEvent()) {
        return false;
    }
    if ((s32)dScGame_c::currentSpawnInfo.trial == 1 || isInMinigameSprialChargeTutorial()) {
        return false;
    }
    s32 health = FileManager::GetInstance()->getCurrentHealth();
    if (health > 0) {
        return health <= (s32)((getCurrentHealthCapacity() / 4 + 3) & ~3);
    }
    return false;
}

bool dAcPy_c::ifHasHealthAndSomethingElse() {
    // NONMATCHING - regalloc
    bool ret = false;
    bool canRetrieve = false;
    if (checkModelUpdateFlag(UPDATE_MODEL_BEETLE)) {
        if (!isDeadOrIncapacitated()) {
            canRetrieve = true;
        }
    }
    if (canRetrieve && !isInEvent()) {
        ret = true;
    }
    return ret;
}

dAcObjBase_c *dAcPy_c::getRidingMinecartActor() const {
    // NONMATCHING - regalloc
    if (fn_801DCF20() && mCurrentAction != 0x88) {
        dAcObjBase_c *pActor = const_cast<dAcObjBase_c *>(dBgS::GetInstance()->GetActorPointer(mAcch.GetGnd()));
        if (isProfile(pActor, fProfile::OBJ_TROLLEY)) {
            s32 type = pActor->mParams >> 28;
            bool ok = false;
            if (type != 2 && type != 1) {
                ok = true;
            }
            if (ok) {
                return pActor;
            }
        }
    }
    return nullptr;
}

bool dAcPy_c::isOnVines() {
    return (mCurrentAction == 0x27 && isVineClimbAnimA()) || (mCurrentAction == 0x28 && isVineClimbAnimB());
}

static inline bool hasEventNumber(ActorEventRelated &event) {
    return event.getSomeEventRelatedNumber() != -1;
}

int dAcPy_c::actorExecute() {
    field_0x49E0 = 0;
    if (checkModelUpdateFlag(0x80)) {
        fn_801E67C0();
    } else if (checkModelUpdateFlag(0x10000)) {
        fn_801E4C60();
    }
    updateSwordShieldModelsIfNeeded(&mEyeCallback);
    field_0x434F = 0;
    dLytMeter_c::setItemSelect0x75A2(false);
    dLytMeter_c::setField_0x13B58(8);
    dLytMeter_c::setMinusBtnField_0x4EB8(0);
    dLytMeter_c::GetInstance()->fn_800D9710();
    dLytMeter_c::setDowsingField_0x5505(0);
    if (checkActionFlags(0x30000)) {
        mRotation.y = field_0x4428;
    }
    dCsGame_c::GetInstance()->offNextCursor();
    fn_8023B140();
    field_0x4638 = mPosition;

    if (((mCurrentAction != 0x7B && !checkActionFlags(0xC30802)) || mCurrentAction == 0x1F) &&
        mAcch.GetGroundH() != -1000000000.0f && fn_801DCF80(static_cast<const dBgS_Acch &>(mAcch).GetGnd())) {
        bool gndHit = mAcch.ChkGndHit();
        f32 prevY = mPosition.y;
        dBgS::GetInstance()->MoveBgCrrPos(mAcch.GetGnd(), gndHit, &mPosition, &mAngle, &mRotation, false, false);
        f32 dy = mPosition.y - prevY;
        field_0x47E8[0].y += dy;
        field_0x47E8[1].y += dy;
        field_0x47E8[2].y += dy;
        field_0x47E8[3].y += dy;
    }

    if (checkActionFlags(0xC70C52)) {
        someFlags_0x354 |= 0x10000;
    }

    field_0x4614 = mOldPosition;
    field_0x4424 = mRotation.y;
    field_0x4422 = field_0x441E;
    field_0x44A0 = field_0x44A4;
    field_0x46EC = field_0x46E0;
    field_0x4550 = field_0x454C;
    field_0x454C = mMainMdl.getCalcRatio0x10();
    if (checkFaceUpdateFlags(0x4000)) {
        mAttackDirection = 0;
        mSpecificAttackDirection = 0;
        offFaceUpdateFlags(0x4000);
    }

    field_0x43D8 = field_0x43D6;
    field_0x43D6 = 0;
    field_0x438E = 2;
    field_0x43B0 = mPolyAttr0;
    field_0x4400 = field_0x43FE;
    field_0x43FE = -1;
    field_0x4404 = field_0x4402;
    field_0x4402 = -1;
    field_0x4408 = field_0x4406;
    field_0x4406 = -1;
    field_0x440C = field_0x440A;
    field_0x440A = -1;
    field_0x4410 = field_0x440E;
    field_0x440E = -1;
    field_0x4414 = field_0x4412;
    field_0x4412 = -1;
    field_0x435E = 0x24;
    fn_80242630(1, 0x5E, 0);
    field_0x4390 = field_0x434C;
    field_0x434C = 0;
    findActorsToInteract();
    handlesEvents();
    handlesInputMaybe();
    if (fn_80240010()) {
        field_0x4426 = mRotation.y;
    }
    field_0x43B4 = field_0x43B3;
    field_0x43B3 = 0;
    field_0x43B6 = field_0x43B5;
    field_0x43B5 = 0;
    field_0x43B8 = field_0x43B7;
    field_0x43B7 = 0;
    if (field_0x4380 != 0) {
        field_0x4380--;
    } else {
        field_0x4380 = 10;
    }
    handlePotionEffects();
    handleStatusEffects();
    fn_8021BB20();
    if (field_0x439E != 0) {
        field_0x439E--;
    }
    if (field_0x4382 != 0) {
        field_0x4382--;
        if (field_0x4382 == 0) {
            mActorRef_0x3828.unlink();
        }
    }
    if (field_0x43BC != 0) {
        field_0x43BC--;
    }
    if (field_0x4360 != 0) {
        field_0x4360--;
    }
    if (field_0x437C != 0) {
        field_0x437C--;
    }
    if (field_0x438B != 0) {
        field_0x438B--;
    }
    if (!isInEvent()) {
        if (field_0x43A9 != 0) {
            field_0x43A9--;
        }
        if (field_0x43A8 != 0) {
            field_0x43A8--;
        }
        if (field_0x43AA != 0) {
            int numNotHit = 0;
            for (int i = 0; i < 3; i++) {
                if (!mCcCyls[i].ChkCoHit()) {
                    numNotHit++;
                }
            }
            if (numNotHit == 3) {
                field_0x43AA = 0;
            } else {
                field_0x43AA--;
            }
        }
    }
    if (field_0x4383 != 0 && !fn_801E3870()) {
        field_0x4383--;
    }

    dAcObjBase_c *carried = mCarriedActorRef.get();
    if ((carried != nullptr &&
         (!carried->mLinkage.checkConnection(dLinkage_c::CONNECTION_1) || (fn_801DCF20() && field_0x434E == 0x10))) ||
        (carried == nullptr && isLiftingObject()) || (mForceOrPreventActionFlags & 0x4000)) {
        fn_802039E0(0);
    }

    if (!(mEventState.mAnmCallback.field_0x28 & 1) || !(mActorProperties & 0x10000000)) {
        fn_801CC360();
        handleLowHealth();
        if (!onVoidoutOrLeaveRelated() && !shouldDieFromHealth(0)) {
            fn_801ED890();
        }
        if (fn_80216850(0) && (checkActionFlags(0x40000) || checkFlags0x340(0x800000))) {
            field_0x4554 = field_0x44B8;
        }
        handlesBeingDealtDamage();
        updateBeetle();
        offFaceUpdateFlags(0x20);
        fn_801C6C70();
        fn_801C6100();
        if (mSmellyTimer != 0 && checkModelUpdateFlag(0x400)) {
            mSmellyTimer = -1;
        }
        fn_801E7360();
        dealsWithShield();
        fn_8021BF20();
        (this->*mActionFunc)();

        mVec3_c posBefore = mPosition;
        fn_8023D990();
        if (checkActionFlags(0x40000)) {
            fn_80215A00(120.0f);
        }
        mVec3_c posBeforeCrr = mPosition;
        if (mCurrentAction == 0x7B) {
            mPosition.y += field_0x44DC;
        }
        field_0x4644 = mVelocity;
        mAcch.i_ClrGroundHit();
        mAcch.CrrPos(*dBgS::GetInstance());
        field_0x492C = field_0x4920;
        field_0x4920 = mVec3_c::Zero;
        if (fn_801DCF20() && fn_801DF8A0(mAcch.GetGnd()) == 0x17) {
            field_0x4920 = mPosition - posBeforeCrr;
        }
        if (!mAcch.ChkGndHit() && !mAcch.ChkRoofHit() && isSwimming()) {
            mPosition.y = posBeforeCrr.y;
        }
        fn_801DCE20();
        if (mCurrentAction != 0x7B) {
            fn_801DEB40();
            fn_801DE080();
        }

        if (checkFlags0x340(0x800000) || (fn_802159C0() && !checkFlags0x340(0x100))) {
            f32 y;
            if (mCurrentAction == 0x5A) {
                y = mPosition.y - 90.0f;
            } else if (checkActionFlagsCont(0x10000000) && !checkActionFlags(0x10000)) {
                y = (-65.0f + mPosition.y) - 135.0f;
            } else {
                y = mPosition.y;
            }
            if (!checkFlags0x340(0x80) || field_0x44B8 - y <= 135.0f) {
                fn_802174D0();
            }
        }

        if (mCurrentAction == 0x7B) {
            fn_801D19F0();
        } else if (checkModelUpdateFlag(0x8000000)) {
            mPosition.y = posBeforeCrr.y;
        } else if (checkActionFlags(0x400) || fn_8022E990() == this) {
            mPosition = posBefore;
        } else if (getRidingMinecartActor() != nullptr) {
            mPosition.x = posBefore.x;
            mPosition.z = posBefore.z;
            if (checkActionFlagsCont(0x8)) {
                mPosition += field_0x4914;
            }
        } else {
            if (mCurrentAction == 0x5A || mCurrentAction == 0x89 || (mCurrentAction == 0x87 && checkActionFlags(0x2)) ||
                (mCurrentAction == 0x88 && checkActionFlags(0x2)) || (checkActionFlags(0xC30800) && mCurrentAction != 0x27)) {
                mPosition = posBeforeCrr;
            } else if (checkActionFlags(0x4000) || (mEventState.field_0x08 & 0x400000)) {
                mPosition.x = posBeforeCrr.x;
                mPosition.z = posBeforeCrr.z;
                if ((mCurrentAction == 0x6E && !fn_801DCF20()) || checkActionFlagsCont(0x1000) ||
                    mCurrentAction == 0x7D) {
                    mPosition.y = posBefore.y;
                }
            } else if (mCurrentAction != 0xC || cM::isZero(mActionState.field_0x38)) {
                if ((mCurrentAction == 0xC && checkFlags0x350(0x4000000)) ||
                    (((checkActionFlags(0x1000000) && mCurrentAction != 0x64 && !checkActionFlagsCont(0x400000)) ||
                      mCurrentAction == 0xC) &&
                     mAcchCir[0].ChkWallHit() && dBgS::GetInstance()->GetWallCode(mAcchCir[0]) == 6)) {
                    mAng ang;
                    if (mCurrentAction == 0xC && checkFlags0x350(0x4000000)) {
                        ang = mActionState.field_0x14;
                    } else {
                        ang = mAcchCir[0].GetWallAngleY();
                    }
                    mVec3_c delta = mPosition - posBeforeCrr;
                    delta.rotY(-ang);
                    delta.z = 0.0f;
                    delta.rotY(ang);
                    mPosition.x = posBeforeCrr.x + delta.x;
                    mPosition.z = posBeforeCrr.z + delta.z;
                }
            }
        }

        if (mEventState.mAnmCallback.field_0x26 != 0) {
            f32 gndH = mAcch.GetGroundH();
            if (gndH != -1000000000.0f) {
                if (mCurrentAction == 0x7B) {
                    f32 dy = mPosition.y - gndH;
                    mActionState.field_0x58.y -= dy;
                    mActionState.field_0x64.y -= dy;
                }
                mPosition.y = mAcch.GetGroundH();
            }
        }
        if (checkActionFlags(0x2)) {
            if (mPosition.y > field_0x44E0) {
                field_0x44E0 = mPosition.y;
            }
        } else {
            field_0x44E0 = mPosition.y;
            field_0x462C.y = mPosition.y;
        }
        mPrevGroundType = mGroundType;
        relatedToSilentRealmSpawnMaybe();
        if (!restartFromFall() && !isDeadOrIncapacitated()) {
            somethingChangeScenes();
        }

        if (!checkActionFlagsCont(0x2000000)) {
            fn_801CDBD0();
            if (mActorRef_0x3888.get() != nullptr) {
                if (mCurrentAction != 0x47) {
                    sLib::addCalcAngle(&field_0x1268.mVal, field_0x444E, 2, 0x2000, 0x800);
                    s16 target = field_0x4450 + 0x8000 - mRotation.y;
                    sLib::addCalcAngle(&field_0x126A.mVal, cM::minMaxLimit<s16>(target, -0x2EE0, 0x2EE0), 2, 0x2000, 0x800);
                }
            } else {
                if (mCurrentItem == 8 && isMPPose() && field_0x49D8 != nullptr) {
                    sLib::addCalcAngle(&field_0x1268.mVal, fn_801DAFA0(field_0x49D8->mPositionCopy2, 1), 4, 0xC00, 0x180);
                } else if (isMPPose() && field_0x49C8 != 0) {
                    fn_801DB170(1);
                } else if (!checkActionFlags(0x20000000)) {
                    if (canBlockAttack()) {
                        fn_801DB170(0);
                    } else if (!isNotUsingTwoHandedItem()) {
                        sLib::addCalcAngle(&field_0x1268.mVal, 0, 4, 0xC00, 0x180);
                    }
                }
                if (!checkActionFlags(0x40000000)) {
                    sLib::addCalcAngle(&field_0x126A.mVal, 0, 4, 0xC00, 0x180);
                }
            }
        }

        fn_8023CAA0();
        fn_80243E30();
        fn_801D8700();
        fn_801D8D40();
        fn_801DD150();
        fn_801DD9D0();
        fn_801C81A0();
        fn_801D9C50();
        fn_8021C6B0();
        setTransformAndCalc(mMainMdl, nullptr);
        syncSoundWithAnim();
        updateCachedPositions();
        fn_8023C8B0();
        fn_801F2F60();
        if (field_0x44B8 > field_0x4510) {
            mParticleCallbackC.field_0x10 = field_0x44B8;
        } else {
            mParticleCallbackC.field_0x10 = field_0x4510;
        }
        updatesColliderFlagsMaybe();
        dealsWithSkywardStrikeStuff();
        fn_801D9ED0();
        if (mFunc_0x24DC) {
            (this->*mFunc_0x24DC)();
        }
        fn_801ED530();
        fn_801ED690();
        fn_8020D4C0();
        fn_80218500();
        field_0x4397 = 0xFF;
        field_0x4399 = 0;
        handlesHoldingItemMaybe();
        fn_80205670();
        if (!checkFlags0x340(0x8)) {
            fn_80213660(1);
        }
        if (fn_801CF360()) {
            onModelUpdateFlag(0x2000);
            cM3dGPla pla;
            if (fn_801DCF20() && !checkActionFlags(0x1000000) &&
                (!fn_801DF730(&pla, 0) || (s32)dScGame_c::currentSpawnInfo.trial == 1)) {
                onModelUpdateFlag(0x20000000);
            } else {
                offModelUpdateFlag(0x20000000);
            }
        } else {
            offModelUpdateFlag(0x20002000);
        }
        if (fn_801DCF20()) {
            offFaceUpdateFlags(0x10);
        }
        if (isInEvent() && hasEventNumber(mEventState.mEvent) && (mEventState.field_0x08 & 1)) {
            mEventState.mEvent.advanceNext();
        }
        depleteStaminaFromHeavyObject();
        if (field_0x438F == 6) {
            mSwordAndMoreStates &= ~0x20000000;
        } else {
            field_0x438F = 6;
            mSwordAndMoreStates |= 0x20000000;
        }
        mOwnedObjects.execute();
        mOwnedProjectiles.execute();
        field_0x441A = 0;
        if (mBugNetItems[0].mId != -1 && !isUsingBugnet1() && mCurrentAction != 0x94 && mCurrentAction != 0xD &&
            !isInEvent()) {
            handlesGettingItemFromBugnet();
        }
        if (checkFlags0x350(0x20000)) {
            onModelUpdateFlag(0x100000);
        } else {
            offModelUpdateFlag(0x300000);
        }
        if (mForceOrPreventActionFlags & 0x40) {
            onModelUpdateFlag(0x1);
        } else {
            offModelUpdateFlag(0x1);
        }
    }

    field_0x4620 = mOldPosition;
    field_0x4428 = mRotation.y;
    mActorRef_0x3810.unlink();
    mActorRef_0x3858.unlink();
    mActorRef11.unlink();
    setVoidoutRespawnPos(mPosition, mAng(mRotation.y), mRoomID, 0x7E, 0, 0);
    field_0x436A = 0x7F;
    field_0x439F = 0;
    field_0x437E = 5;
    if (checkActionFlags(0x30000)) {
        field_0x4428 = mRotation.y;
        mRotation.y += field_0x442C;
    }
    fn_801DC3F0();
    fn_80242C60();
    mActorRef10.unlink();
    handleHotPumpkinSoup();
    shouldDieFromHealth(0);
    return SUCCEEDED;
}
