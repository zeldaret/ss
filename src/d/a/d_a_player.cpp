#include "d/a/d_a_player.h"

#include "common.h"
#include "d/a/d_a_base.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/a/obj/d_a_obj_bomb.h"
#include "f/f_profile.h"
#include "f/f_profile_name.h"
#include "m/m3d/m_bline.h"
#include "toBeSorted/minigame_mgr.h"

#include <stddef.h>

SPECIAL_ACTOR_PROFILE(PLAYER, dAcPy_c, fProfile::PLAYER, 0x29, 0, 0x94);

dAcPy_c *dAcPy_c::LINK;

bool dAcPy_c::fn_801C5C80() {
    bool ret = false;
    if (mStamina == 0 && field_0x49C8 == 0 && (!isInEvent() || field_0x4118 == 0x12)) {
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

// TODO: Disable this pragma when the ctors are matching
#pragma dont_inline on
dAcPy_c::dAcPy_c() {}
#pragma dont_inline reset

dAcPy_c::~dAcPy_c() {}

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
    if (mCurrentAction == action && !checkFlags0x340(0x200) && mActionActor == ac) {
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
        return field_0x4C78;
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
    if (mCurrentAction == 0x66 && field_0x4A25 != 0) {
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
    return mTargetedActor1;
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
    if (checkActionFlagsCont(0x100) && field_0x4C00 == 2) {
        ret = true;
    }
    return ret;
}

const mAng3_c &dAcPy_c::getPointedAngle() const {
    return mPointedAngle;
}

const mVec3_c &dAcPy_c::getBellowsPosOrOtherVec3F() const {
    if (mCurrentItem == 5) {
        return field_0x4C48;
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
    return const_cast<dAcObjBase_c *>(mBeetleRef.get());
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
    if (mCurrentAction == 0x12 && field_0x4A24 == 0) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::didDiveSky_andNotOther() {
    bool ret = false;
    if (mCurrentAction == 0x12 && field_0x4A24 != 0) {
        ret = true;
    }
    return ret;
}

UNKWORD dAcPy_c::isLandingFromSailcloth() {
    return field_0x40FC == 0xEF;
}

bool dAcPy_c::isBeingPulledFromRightClawshot() {
    bool ret = false;
    if (mCurrentAction == 0x5A && field_0x4C0E == 1) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isBeingPulledByLeftClawshot() {
    bool ret = false;
    if (mCurrentAction == 0x5A && field_0x4C0E == 0) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isDashing() {
    return field_0x40FC == 0x14 || field_0x40FC == 0x15;
}

bool dAcPy_c::isSliding() {
    bool ret = false;
    if (mCurrentAction == 9 && field_0x4A24 != 0) {
        ret = true;
    }
    return ret;
}

bool dAcPy_c::isSlding2() {
    bool ret = false;
    if (mCurrentAction == 9 && field_0x4A24 == 0) {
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
        return mActionActor;
    }
    return nullptr;
}

UNKWORD dAcPy_c::vt_0x230() {
    bool ret = false;
    if (mCurrentAction == 0x8C && field_0x4A24 != 0) {
        ret = true;
    }
    return ret;
}

dAcBase_c *dAcPy_c::vt_0x234() {
    if (mCurrentAction == 0x8C) {
        return mActionActor;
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
        return mActionActor;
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
        return field_0x4C48;
    }
    return mTranslationHand[1];
}

bool dAcPy_c::isUsingBugnet1() {
    bool ret = false;
    if (mCurrentItem == 8 && field_0x4BFC != 0) {
        ret = true;
    }
    return ret;
}

mAng dAcPy_c::somethingSwitchDials() {
    if (mCurrentAction == 0x86) {
        return field_0x4A38;
    }
    return 0;
}

UNKWORD dAcPy_c::vt_0x298() {
    return field_0x4120 == 5 || field_0x4120 == 6;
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
    if (mCurrentAction == 0x1E && field_0x4A27 != 0) {
        ret = true;
    }
    return ret;
}

void dAcPy_c::vt_0x2AC() {
    if (isInEvent()) {
        field_0x4114 = 3;
    }
}

void dAcPy_c::vt_0x2B0() {
    if (field_0x4114 == 3) {
        field_0x4114 = 0;
    }
}

void dAcPy_c::unlinkActorRef9() {
    mActorRef9.unlink();
}

bool dAcPy_c::vt_0x2C0() {
    return (field_0x411C >> 18) & 1;
}

bool dAcPy_c::vt_0x2C4() {
    return field_0x411C & 1;
}

bool dAcPy_c::isRecovering() const {
    bool ret = false;
    if ((mCurrentAction == 0x37 && field_0x4A32 != 0) || checkFlags0x340(0x1000000)) {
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
    field_0x4A5C = f;
    field_0x4A4C = a;
    field_0x4A24 = 1;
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
    field_0x4A88 = v;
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
