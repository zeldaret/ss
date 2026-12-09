#ifndef D_A_PLAYER_H
#define D_A_PLAYER_H

#include "common.h"
#include "d/a/d_a_base.h"
#include "d/a/d_a_item.h"
#include "d/a/npc/d_a_npc.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/col/c/c_bg_s_poly_info.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/bg/d_bg_s_gnd_chk.h"
#include "d/col/bg/d_bg_s_lin_chk.h"
#include "d/col/bg/d_bg_s_roof_chk.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_jnt_col.h"
#include "d/d_player_mdl.h"
#include "d/d_rumble.h"
#include "d/d_shadow.h"
#include "m/m2d.h"
#include "m/m3d/m_bline.h"
#include "m/m3d/m_proc.h"
#include "m/m3d/m_shadow.h"
#include "m/m_allocator.h"
#include "m/m_angle.h"
#include "m/m_color.h"
#include "m/m_mtx.h"
#include "m/m_sphere.h"
#include "nw4r/g3d/res/g3d_resfile.h"
#include "toBeSorted/actor_event.h"
#include "toBeSorted/d_emitter.h"
#include "toBeSorted/d_emitter_callbacks.h"
#include "toBeSorted/d_flow_mgr.h"
#include "toBeSorted/d_path.h"
#include "toBeSorted/file_manager.h"
#include "toBeSorted/minigame_mgr.h"
#include "toBeSorted/raii_ptr.h"
#include "toBeSorted/sound_info.h"


class cM3dGPla;
class dAcBoomerang_c;
class dAcPy_c;

// The classes below are only known from dAcPy_c's members. All names are placeholders.

class dAcPyProcBase_c : public m3d::proc_c {
public:
    virtual ~dAcPyProcBase_c() {}
};

/** Size 0x3C */
class dAcPyProc_c : public dAcPyProcBase_c {
public:
    dAcPyProc_c() : field_0x18(0), field_0x1C(0), field_0x28(1) {}
    virtual ~dAcPyProc_c() {}
    virtual void drawOpa() override;
    virtual void drawXlu() override;

    /* 0x18 */ u32 field_0x18;
    /* 0x1C */ u32 field_0x1C;
    /* 0x20 */ u8 _0x20[0x28 - 0x20];
    /* 0x28 */ u32 field_0x28;
    /* 0x2C */ u8 _0x2C[0x3C - 0x2C];
};

/** Size 0x14 */
class dAcPyParticleCallbackA_c : public dParticleCallback_c {
public:
    virtual ~dAcPyParticleCallbackA_c() {}
    virtual void execute(JPABaseEmitter *, JPABaseParticle *) override;

    /* 0x10 */ u32 field_0x10;
};

/** Size 0x1C */
class dAcPyParticleCallbackB_c : public dParticleCallback_c {
public:
    virtual ~dAcPyParticleCallbackB_c() {}
    virtual void execute(JPABaseEmitter *, JPABaseParticle *) override;
    virtual void create(JPABaseEmitter *) override;

    /* 0x10 */ u8 _0x10[0x1C - 0x10];
};

/** Size 0x14 */
class dAcPyParticleCallbackC_c : public dParticleCallback_c {
public:
    virtual ~dAcPyParticleCallbackC_c() {}
    virtual void execute(JPABaseEmitter *, JPABaseParticle *) override;

    /* 0x10 */ f32 field_0x10;
};

/** Size 0x48 */
class dAcPyEffectCallback_c {
public:
    dAcPyEffectCallback_c() : mEmitterCallback(&mParticleCallback, 1.0f, 0.0f) {}
    dAcPyEffectCallback_c(f32 a, f32 b) : mEmitterCallback(&mParticleCallback, a, b) {}

    /* 0x00 */ dEmitterCallbackUnk_c mEmitterCallback;
    /* 0x28 */ dParticleCallbackUnk_c mParticleCallback;
    /* 0x38 */ u8 _0x38[0x44 - 0x38];

    /* 0x44 vtable */
    virtual ~dAcPyEffectCallback_c() {}
};

/** Size 0x2C */
struct dAcPyTimer_c {
    dAcPyTimer_c() : field_0x00(0xFFFF), field_0x04(600), field_0x08(0), field_0x0C(0) {}

    /* 0x00 */ u32 field_0x00;
    /* 0x04 */ u32 field_0x04;
    /* 0x08 */ u32 field_0x08;
    /* 0x0C */ u32 field_0x0C;
    /* 0x10 */ u8 _0x10[0x2C - 0x10];
};

/** Size 0xA8 */
struct dAcPyUnkA8_c {
    dAcPyUnkA8_c() {}
    ~dAcPyUnkA8_c() {}

    /* 0x00 */ u8 _0x00[0xA8];
};

/** Size 0x14 */
class dAcPyUnk14_c {
public:
    dAcPyUnk14_c() : field_0x08(0xFFFFFF), field_0x0C(0), field_0x10(0) {}
    virtual ~dAcPyUnk14_c() {}

    /* 0x04 */ u32 field_0x04;
    /* 0x08 */ u32 field_0x08;
    /* 0x0C */ u32 field_0x0C;
    /* 0x10 */ u32 field_0x10;
};

/** Size 0x24 */
class dAcPyScreenOverlay_c : public m2d::Base_c {
public:
    dAcPyScreenOverlay_c(mColor color, u8 priority, f32 top, f32 bottom, f32 left, f32 right);

    /* 0x10 */ f32 mTop;
    /* 0x14 */ f32 mBottom;
    /* 0x18 */ f32 mLeft;
    /* 0x1C */ f32 mRight;
    /* 0x20 */ mColor mColor;
};

/** Size 0x24 */
struct dAcPyPath_c {
    dAcPyPath_c() : field_0x10(0), field_0x14(0) {}

    /* 0x00 */ dPath_c mPath;
    /* 0x10 */ u16 field_0x10;
    /* 0x14 */ u32 field_0x14;
    /* 0x18 */ u8 _0x18[0x24 - 0x18];
};

/** Size 0x30 */
class dAcPyAnmCallback_c {
public:
    dAcPyAnmCallback_c(dAcPy_c *owner)
        : field_0x04(0),
          mpOwner(owner),
          field_0x0C(0),
          field_0x10(0),
          field_0x14(0),
          field_0x18(0),
          field_0x1C(0),
          field_0x20(0x49),
          field_0x26(0),
          field_0x2C(-1.0f) {}
    virtual ~dAcPyAnmCallback_c() {}
    virtual void vt_0x0C();
    virtual void relatedToApplyingAnimsMaybe();

    /* 0x04 */ u32 field_0x04;
    /* 0x08 */ dAcPy_c *mpOwner;
    /* 0x0C */ u32 field_0x0C;
    /* 0x10 */ u32 field_0x10;
    /* 0x14 */ u32 field_0x14;
    /* 0x18 */ u32 field_0x18;
    /* 0x1C */ u32 field_0x1C;
    /* 0x20 */ u32 field_0x20;
    /* 0x24 */ u8 _0x24[0x26 - 0x24];
    /* 0x26 */ u16 field_0x26;
    /* 0x28 */ u16 field_0x28;
    /* 0x2A */ u8 _0x2A[0x2C - 0x2A];
    /* 0x2C */ f32 field_0x2C;
};

/** Size 0xB4 */
struct dAcPyEventState_c {
    dAcPyEventState_c(dAcPy_c *owner);

    /* 0x00 */ s32 field_0x00;
    /* 0x04 */ s32 field_0x04;
    /* 0x08 */ u32 field_0x08;
    /* 0x0C */ s32 field_0x0C;
    /* 0x10 */ u8 _0x10[0x34 - 0x10];
    /* 0x34 */ ActorEventRelated mEvent;
    /* 0x84 */ dAcPyAnmCallback_c mAnmCallback;
};

/** Size 0x2C */
struct dAcPyActorTracker_c {
    dAcPyActorTracker_c(dAcPy_c *owner) : mpOwner(owner) {}
    ~dAcPyActorTracker_c() {
        mpOwner = nullptr;
    }

    /* 0x00 */ dAcRef_c<dAcObjBase_c> mRef;
    /* 0x0C */ u32 field_0x0C;
    /* 0x10 */ dAcPy_c *mpOwner;
    /* 0x14 */ u8 _0x14[0x2C - 0x14];
};

/** Size 0x1D8 */
struct dAcPySubState_c {
    dAcPySubState_c() {}

    /* 0x000 */ u8 field_0x00;
    /* 0x001 */ u8 field_0x01;
    /* 0x002 */ u8 _0x02[0x03 - 0x02];
    /* 0x003 */ u8 field_0x03;
    /* 0x004 */ s16 field_0x04;
    /* 0x006 */ u8 _0x06[0x0E - 0x06];
    /* 0x00E */ s16 field_0x0E;
    /* 0x010 */ u8 _0x10[0x12 - 0x10];
    /* 0x012 */ s16 field_0x12;
    /* 0x014 */ mAng field_0x14;
    /* 0x016 */ s16 field_0x16;
    /* 0x018 */ u8 _0x18[0x1C - 0x18];
    /* 0x01C */ mAng3_c field_0x1C;
    /* 0x022 */ u8 _0x22[0x28 - 0x22];
    /* 0x028 */ s32 field_0x28;
    /* 0x02C */ u8 _0x2C[0x34 - 0x2C];
    /* 0x034 */ u32 field_0x34;
    /* 0x038 */ f32 field_0x38;
    /* 0x03C */ u8 _0x3C[0x4C - 0x3C];
    /* 0x04C */ mVec3_c field_0x4C;
    /* 0x058 */ mVec3_c field_0x58;
    /* 0x064 */ mVec3_c field_0x64;
    /* 0x070 */ u8 _0x70[0x7C - 0x70];
    /* 0x07C */ f32 field_0x7C;
    /* 0x080 */ u8 _0x80[0x94 - 0x80];
    /* 0x094 */ dAcRef_c<dAcObjBase_c> mActorRef;
    /* 0x0A0 */ dAcRef_c<dAcObjBase_c> mActorRef2;
    /* 0x0AC */ dRumbleIdx_c mRumble;
    /* 0x0B0 */ dAcPyTimer_c mTimer1;
    /* 0x0DC */ dAcPyTimer_c mTimer2;
    /* 0x108 */ dEmitter_c mEmitter0;
    /* 0x13C */ dEmitter_c mEmitter1;
    /* 0x170 */ dEmitter_c mEmitter2;
    /* 0x1A4 */ dEmitter_c mEmitter3;
};

/** Size 0x68 */
struct dAcPyEmitterPair_c {
    dAcPyEmitterPair_c() {}
    ~dAcPyEmitterPair_c() {}

    /* 0x00 */ dEmitter_c mEmitter1;
    /* 0x34 */ dEmitter_c mEmitter2;
};

// See Below for some info
// https://github.com/lepelog/skywardsword-tools/wiki/Player-Actor

class dAcPy_c : public daPlayerModelBase_c {
public:
    dAcPy_c();
    virtual ~dAcPy_c();

    /* vt 0x054 */ virtual int actorExecute() override;

    // argument is always false in existing code, true doesn't seem to make a difference
    void bonk(bool unk = false);
    bool fn_80202D90(bool);
    void fn_80202E00(cBgS_PolyInfo *, f32, f32);

    dAcItem_c *getWhippedItem();

    /* vt 0x014 */ virtual int doDelete() override;
    /* vt 0x030 */ virtual int preDraw() override;

    /* vt 0x080 */ virtual UNKWORD IfCurrentActionToActor(dAcBase_c *ac, UNKWORD action) override;
    /* vt 0x084 */ virtual UNKWORD vt_0x084(dAcBase_c *ac, UNKWORD action) override;
    /* vt 0x088 */ virtual void set0x439F(dAcBase_c *ac, UNKWORD) override;
    /* vt 0x08C */ virtual void set0x43DE(s16) override;
    /* vt 0x090 */ virtual f32 vt_0x090() override;
    /* vt 0x094 */ virtual void relatedToUsingItem0x11() override;
    /* vt 0x09C */ virtual bool isLiftingObject() override;
    /* vt 0x0A0 */ virtual bool isThrowingOrRollingItem() override;
    /* vt 0x0A4 */ virtual bool canThrowObject() override;
    /* vt 0x0A8 */ virtual bool canRollObject() override;
    /* vt 0x0AC */ virtual mVec3_c *vt_0x0AC() override;
    /* vt 0x0B0 */ virtual bool isCarryingBomb() override;
    /* vt 0x0B4 */ virtual bool isPullingOutBomb() override;
    /* vt 0x0B8 */ virtual bool isUsingHarp() override;
    /* vt 0x0BC */ virtual void finishPlayingHarp(UNKWORD, f32) override;
    /* vt 0x0C0 */ virtual bool isUsingWhip() const override;
    /* vt 0x0C4 */ virtual const mVec3_c *anotherThingWithWhip() override;
    /* vt 0x0C8 */ virtual mVec3_c *somethingWithWHip() override;
    /* vt 0x0D0 */ virtual bool tryGrabItemWithWhip(dAcObjBase_c *) override;
    /* vt 0x0D4 */ virtual f32 someFloatWithWhip() override;
    /* vt 0x0D8 */ virtual UNKWORD getItemFromClawshotsMaybe(dAcObjBase_c *, UNKWORD) override;
    /* vt 0x0E0 */ virtual bool isUsingBomb() override;
    /* vt 0x0F8 */ virtual mAng vt_0x0F8() override;
    /* vt 0x0FC */ virtual mAng vt_0x0FC() override;
    /* vt 0x100 */ virtual bool isCrawling() override;
    /* vt 0x104 */ virtual bool isUsingSword() override;
    /* vt 0x108 */ virtual bool isUsingMitts() override;
    /* vt 0x10C */ virtual bool isUsingShield() override;
    /* vt 0x110 */ virtual dAcEnBase_c *getTargetedActor1() const override;
    /* vt 0x11C */ virtual dAcObjBase_c *checkBeetleActorReferences(s32) override;
    /* vt 0x120 */ virtual s32 getBeetleActorReferencesSize() override;
    /* vt 0x124 */ virtual UNKWORD vt_0x124() override;
    /* vt 0x128 */ virtual UNKWORD vt_0x128() override;
    /* vt 0x12C */ virtual UNKWORD vt_0x12C() override;
    /* vt 0x130 */ virtual bool isBurning() override;
    /* vt 0x134 */ virtual bool isShocked() override;
    /* vt 0x138 */ virtual bool isCursed() override;
    /* vt 0x13C */ virtual bool isSmelly() override;
    /* vt 0x140 */ virtual void store2Floats0x4500(f32, f32) override;
    /* vt 0x148 */ virtual void applyDamageWithIFrames(dAcObjBase_c *, u8, UNKWORD) override;
    /* vt 0x150 */ virtual bool hasLessThanQuarterHealth(bool) override;
    /* vt 0x154 */ virtual UNKWORD vt_0x154() override;
    /* vt 0x158 */ virtual cBgS_PolyInfo *vt_0x158() override;
    /* vt 0x15C */ virtual const dAcObjBase_c *vt_0x15C() override;
    /* vt 0x160 */ virtual f32 getYPos() override;
    /* vt 0x164 */ virtual f32 vt_0x164() override;
    /* vt 0x168 */ virtual f32 getCurrentAnimFrame() const override;
    /* vt 0x16C */ virtual f32 getFloatIfStruggling() override;
    /* vt 0x170 */ virtual bool isSwimming() override;
    /* vt 0x174 */ virtual bool isGustBellowsBeingBlown() override;
    /* vt 0x178 */ virtual const mAng3_c &getPointedAngle() const override;
    /* vt 0x17C */ virtual const mVec3_c &getBellowsPosOrOtherVec3F() const override;
    /* vt 0x180 */ virtual void setWindMillPos(mVec3_c *position) const override;
    /* vt 0x184 */ virtual bool isOffeset0x435eEqual0x20() override;
    /* vt 0x1A0 */ virtual f32 vt_0x1A0() override;
    /* vt 0x1A4 */ virtual const mVec3_c &vt_0x1A4() override;
    /* vt 0x1A8 */ virtual f32 vt_0x1A8() override;
    /* vt 0x1AC */ virtual f32 vt_0x1AC() override;
    /* vt 0x1B4 */ virtual bool isByte0x434eEqual7() override;
    /* vt 0x1B8 */ virtual void canHandleGameOver(u8, u8, bool) override;
    /* vt 0x1C0 */ virtual dAcObjBase_c *getBeetleInFlight() const override;
    /* vt 0x1C4 */ virtual dAcObjBase_c *getActorInActorRef1() override;
    /* vt 0x1C8 */ virtual bool doesActorRef1Exist() override;
    /* vt 0x1CC */ virtual void unlinkActorRef1() override;
    /* vt 0x1D0 */ virtual bool ifHasHealthAndSomethingElse() override;
    /* vt 0x1D4 */ virtual bool isChargingWeapon() override;
    /* vt 0x1D8 */ virtual bool isWeaponChargedFully() override;
    /* vt 0x1E0 */ virtual UNKWORD vt_0x1E0() override;
    /* vt 0x1E4 */ virtual dAcObjBase_c *checkRefArrayAtIndex(s32) override;
    /* vt 0x1E8 */ virtual s32 sizeOfActorRefs_16() override;
    /* vt 0x1F0 */ virtual UNKWORD vt_0x1F0() override;
    /* vt 0x1F4 */ virtual UNKWORD didDiveSky_and_other() override;
    /* vt 0x1F8 */ virtual UNKWORD didDiveSky_andNotOther() override;
    /* vt 0x1FC */ virtual UNKWORD isLandingFromSailcloth() override;
    /* vt 0x200 */ virtual bool isBeingPulledFromRightClawshot() override;
    /* vt 0x204 */ virtual bool isBeingPulledByLeftClawshot() override;
    /* vt 0x208 */ virtual bool isDashing() override;
    /* vt 0x20C */ virtual bool isSliding() override;
    /* vt 0x210 */ virtual bool isSlding2() override;
    /* vt 0x214 */ virtual UNKWORD vt_0x214() override;
    /* vt 0x218 */ virtual bool isinMpPosePower() override;
    /* vt 0x21C */ virtual bool isPushingBlock() override;
    /* vt 0x220 */ virtual dAcObjBase_c *getRidingActor() override;
    /* vt 0x228 */ virtual dAcObjBase_c *getRidingMinecartActor() const override;
    /* vt 0x22C */ virtual dAcBase_c *getTurnableSwitch() override;
    /* vt 0x230 */ virtual UNKWORD vt_0x230() override;
    /* vt 0x234 */ virtual dAcBase_c *vt_0x234() override;
    /* vt 0x238 */ virtual void setVecIfInFreeFall(const mVec3_c &) override;
    /* vt 0x23C */ virtual void setActorRef10(dAcBase_c *, const mVec3_c &) override;
    /* vt 0x240 */ virtual f32 vt_0x240() override;
    /* vt 0x254 */ virtual bool isAttackingUnderground() override;
    /* vt 0x258 */ virtual mAng vt_0x258() const override;
    /* vt 0x25C */ virtual UNKWORD vt_0x25C() override;
    /* vt 0x260 */ virtual f32 vt_0x260() const override;
    /* vt 0x264 */ virtual dAcBase_c *getGroosenatorIfIn() override;
    /* vt 0x268 */ virtual void setActorRef11(dAcObjBase_c *) override;
    /* vt 0x26C */ virtual bool doesGameOver(s32) override;
    /* vt 0x274 */ virtual mAng vt_0x274() override;
    /* vt 0x278 */ virtual const mVec3_c &vt_0x278() const override;
    /* vt 0x27C */ virtual const mVec3_c &getSwordPos() const override;
    /* vt 0x280 */ virtual UNKWORD vt_0x280() override;
    /* vt 0x284 */ virtual bool isUsingBugnet() const override;
    /* vt 0x288 */ virtual const mVec3_c &getBugNetPos() const override;
    /* vt 0x28C */ virtual bool isUsingBugnet1() override;
    /* vt 0x294 */ virtual mAng somethingSwitchDials() override;
    /* vt 0x298 */ virtual UNKWORD vt_0x298() override;
    /* vt 0x29C */ virtual UNKWORD getDieLargeDamageDir() override;
    /* vt 0x2A0 */ virtual void doGameOver() override;
    /* vt 0x2A4 */ virtual bool isRunningUpWall() override;
    /* vt 0x2AC */ virtual void vt_0x2AC() override;
    /* vt 0x2B0 */ virtual void vt_0x2B0() override;
    /* vt 0x2B8 */ virtual void setActorRef9(dAcObjBase_c *) override;
    /* vt 0x2BC */ virtual void unlinkActorRef9() override;
    /* vt 0x2C0 */ virtual bool vt_0x2C0() override;
    /* vt 0x2C4 */ virtual bool vt_0x2C4() override;
    /* vt 0x2C8 */ virtual bool isRecovering() const override;
    /* vt 0x2CC */ virtual bool isDrinkingPotion() override;
    /* vt 0x2D0 */ virtual bool isHealingShield() override;
    /* vt 0x2D4 */ virtual bool isBottleOut() override;
    /* vt 0x2D8 */ virtual bool isUsingBottle() const override;
    /* vt 0x2DC */ virtual f32 getShieldRegenProgressMaybe(s32) override;
    /* vt 0x2E0 */ virtual void transformBackbone1(nw4r::g3d::WorldMtxManip *) override;
    /* vt 0x2F0 */ virtual bool isMPPose() override;
    /* vt 0x2F4 */ virtual bool isOnTightRope() override;
    /* vt 0x2F8 */ virtual bool isOnVines() override;
    /* vt 0x300 */ virtual bool canBlockAttack() override;
    /* vt 0x304 */ virtual const mVec3_c &vt_0x304() const override;
    /* vt 0x308 */ virtual mAng getArmZRot(s32 which) override;
    /* vt 0x30C */ virtual void vt_0x30C(mVec3_c &res) override;

    /* vt 0x310 */ virtual UNKWORD vt_0x310();
    /* vt 0x314 */ virtual UNKWORD vt_0x314();
    /* vt 0x318 */ virtual UNKWORD vt_0x318();

    bool isPushSpeedAboveThreshold() const {
        return field_0x44A4 > 0.05f;
    }
    static bool isHealthZero() {
        return FileManager::GetInstance()->getCurrentHealth() == 0;
    }
    bool isDeadOrIncapacitated() const {
        return isHealthZero() || checkFlags0x340(0x14);
    }
    bool isVineClimbAnimA() const {
        return field_0x40FC == 0xAE || field_0x40FC == 0xAF;
    }
    bool isVineClimbAnimB() const {
        return field_0x40FC == 0xB2 || field_0x40FC == 0xB3;
    }
    bool isSwimAnim() const {
        return field_0x40FC == 0x7B || field_0x40FC == 0x7C;
    }
    bool isDrinkAnim() const {
        return mAnimations[5] == 0x1B3 || mAnimations[5] == 0x1B4;
    }

    bool isInPickingUpAnimation();
    void handleGameover(s32, s32);
    void applyDamage(dAcObjBase_c *, u8, UNKWORD, UNKWORD, UNKWORD);
    bool isInTakingOutAnim();
    bool isInThrowingAnimation();
    bool isRollingItem();
    s32 getHeightStateForHeldItem(f32);
    void grabWhippedObject(dAcObjBase_c *);
    void somethingAttachedClaws(dAcObjBase_c *);
    void fn_801F8590(UNKWORD);
    void doRoll(s32);
    void useItem(s32, s32);
    bool fn_8023B4B0();
    bool fn_8023B4C0();
    s32 fn_80201B10();
    bool fn_801DCF20() const;
    bool isNotUsingTwoHandedItem();
    bool isItemInOneHandMaybe(s32);
    void applyDamageOrHeal(s32 amount, bool, bool);

    // Called from actorExecute
    void fn_801E67C0();
    void fn_8023B140();
    static bool fn_801DCF80(const cBgS_PolyInfo &);
    static u16 fn_801DF8A0(const cBgS_PolyInfo &);
    void fn_80242630(s32, s32, s32);
    void findActorsToInteract();
    void handlesEvents();
    void handlesInputMaybe();
    bool fn_80240010();
    void handlePotionEffects();
    void handleStatusEffects();
    void fn_8021BB20();
    bool fn_801E3870();
    void fn_802039E0(s32);
    void fn_801CC360();
    void handleLowHealth();
    bool onVoidoutOrLeaveRelated();
    bool shouldDieFromHealth(s32);
    void fn_801ED890();
    bool fn_80216850(s32);
    void handlesBeingDealtDamage();
    void updateBeetle();
    void fn_801C6C70();
    void fn_801C6100();
    void fn_801E7360();
    void dealsWithShield();
    void fn_8021BF20();
    void fn_8023D990();
    void fn_80215A00(f32);
    dAcBase_c *fn_8022E990();
    void fn_801DCE20();
    void fn_801DEB40();
    void fn_801DE080();
    bool fn_802159C0();
    void fn_802174D0();
    void fn_801D19F0();
    void relatedToSilentRealmSpawnMaybe();
    bool restartFromFall();
    void somethingChangeScenes();
    void fn_801CDBD0();
    mAng fn_801DAFA0(const mVec3_c &, s32);
    void fn_801DB170(s32);
    void fn_8023CAA0();
    void fn_80243E30();
    void fn_801D8700();
    void fn_801D8D40();
    void fn_801DD150();
    void fn_801DD9D0();
    void fn_801C81A0();
    void fn_801D9C50();
    void fn_8021C6B0();
    void fn_8023C8B0();
    void fn_801F2F60();
    void updatesColliderFlagsMaybe();
    void dealsWithSkywardStrikeStuff();
    void fn_801D9ED0();
    void fn_801ED530();
    void fn_801ED690();
    void fn_8020D4C0();
    void fn_80218500();
    void handlesHoldingItemMaybe();
    void fn_80205670();
    void fn_80213660(s32);
    bool fn_801CF360();
    bool fn_801DF730(cM3dGPla *, s32);
    void handlesGettingItemFromBugnet();
    void setVoidoutRespawnPos(const mVec3_c &, const mAng &, s8, s32, s32, s32);
    void fn_801DC3F0();
    void fn_80242C60();
    static void handleHotPumpkinSoup();
    bool fn_80209DD0();
    static bool isBow(u16);
    static bool IsGroundTypeVoid(u32);
    void fn_801E4C60();

    typedef void (dAcPy_c::*ActionFunc)();

    struct BugNetItem {
        /* 0x0 */ s32 mId;
        /* 0x4 */ s32 mCount;
    };

    struct ObjectArray {
        static const size_t sNumObjects = 16;

        bool insert(dAcObjBase_c *);
        void execute();
        dAcObjBase_c *get(s32 index);
        void removeBombs();

        dAcObjRef_c mObjs[sNumObjects];
        u32 mCounter[sNumObjects];
    };

protected:
    /* 0x137C */ ObjectArray mOwnedObjects;
    /* 0x147C */ ObjectArray mOwnedProjectiles;
    /* 0x157C */ dNpcMdlCallbackEye_c mEyeCallback;
    /* 0x15AC */ mHeapAllocator_c mAllocator_0x15AC;
    /* 0x15C8 */ RaiiPtr<m3d::anmTexSrt_c> mpAnmTexSrt0;
    /* 0x15CC */ RaiiPtr<m3d::anmTexSrt_c> mpAnmTexSrt1;
    /* 0x15D0 */ RaiiPtr<m3d::anmTexSrt_c> mpAnmTexSrt2;
    /* 0x15D4 */ u8 _0x15D4[0x1660 - 0x15D4];
    /* 0x1660 */ dAcPyProc_c mProc;
    /* 0x169C */ m3d::smdl_c mMdl_0x169C;
    /* 0x16B8 */ m3d::smdl_c mMdl_0x16B8;
    /* 0x16D4 */ m3d::smdl_c mMdl_0x16D4;
    /* 0x16F0 */ nw4r::g3d::ResFile mHeldResFile;
    /* 0x16F4 */ nw4r::g3d::ResFile mResFile_0x16F4;
    /* 0x16F8 */ dAcPyParticleCallbackA_c mParticleCallbackA;
    /* 0x170C */ dAcPyParticleCallbackB_c mParticleCallbackB;
    /* 0x1728 */ dEmitter_c mEmitter_0x1728;
    /* 0x175C */ dEmitter_c mEmitter_0x175C;
    /* 0x1790 */ dEmitter_c mEmitter_0x1790;
    /* 0x17C4 */ dEmitter_c mEmitter_0x17C4;
    /* 0x17F8 */ dEmitter_c mEmitter_0x17F8;
    /* 0x182C */ dEmitter_c mEmitter_0x182C;
    /* 0x1860 */ dEmitter_c mEmitter_0x1860;
    /* 0x1894 */ dEmitter_c mEmitter_0x1894;
    /* 0x18C8 */ dEmitter_c mEmitter_0x18C8;
    /* 0x18FC */ dEmitter_c mEmitter_0x18FC;
    /* 0x1930 */ dEmitter_c mEmitter_0x1930;
    /* 0x1964 */ dEmitter_c mEmitter_0x1964;
    /* 0x1998 */ dEmitter_c mEmitter_0x1998;
    /* 0x19CC */ dEmitter_c mEmitter_0x19CC;
    /* 0x1A00 */ dEmitter_c mEmitter_0x1A00;
    /* 0x1A34 */ dEmitter_c mEmitter_0x1A34;
    /* 0x1A68 */ dEmitter_c mEmitters_0x1A68[4];
    /* 0x1B38 */ dAcPyEffectCallback_c mEffectCallbacks_0x1B38[4];
    /* 0x1C58 */ dAcPyEffectCallback_c mEffectCallback_0x1C58;
    /* 0x1CA0 */ dEmitter_c mEmitter_0x1CA0;
    /* 0x1CD4 */ dAcPyEffectCallback_c mEffectCallback_0x1CD4;
    /* 0x1D1C */ dEmitter_c mEmitter_0x1D1C;
    /* 0x1D50 */ dEmitter_c mEmitter_0x1D50;
    /* 0x1D84 */ dAcPyEffectCallback_c mEffectCallbacks_0x1D84[4];
    /* 0x1EA4 */ dAcPyParticleCallbackC_c mParticleCallbackC;
    /* 0x1EB8 */ dEmitter_c mEmitters_0x1EB8[2];
    /* 0x1F20 */ dEmitter_c mEmitters_0x1F20[26];
    /* 0x2468 */ dEmitter_c mEmitters_0x2468[2];
    /* 0x24D0 */ u8 _0x24D0[0x24DC - 0x24D0];
    /* 0x24DC */ ActionFunc mFunc_0x24DC;
    /* 0x24E8 */ dShadowCircle_c mShadowCircle;
    /* 0x24F0 */ m3d::mCustomShadow_c mCustomShadow;
    /* 0x2540 */ dBgS_AcchCir mAcchCir[3];
    /* 0x2654 */ dBgS_LinkAcch mAcch;
    /* 0x2A04 */ dCcD_Cyl mCcCyl[3];
    /* 0x2DF4 */ dCcD_Cps mCcCps_0x2DF4;
    /* 0x2F64 */ dCcD_Cps mCcCps_0x2F64;
    /* 0x30D4 */ dJntCol_c mJntCol;
    /* 0x30E8 */ dBgS_LinkLinChk mLinkLinChk;
    /* 0x3180 */ dBgS_LinkGndChk mLinkGndChk;
    /* 0x3210 */ dBgS_LinkRoofChk mLinkRoofChk;
    /* 0x32A0 */ dBgS_ObjLinChk mObjLinChk_0x32A0;
    /* 0x3338 */ dBgS_ObjLinChk mObjLinChk_0x3338;
    /* 0x33D0 */ dBgS_ObjGndChk mObjGndChk;
    /* 0x3460 */ dBgS_ClawshotLinChk mClawshotLinChk;
    /* 0x34F8 */ dBgS_BeetleLinChk mBeetleLinChk;
    /* 0x3590 */ dBgS_GustBellowsLinChk mGustBellowsLinChk;
    /* 0x3628 */ dBgS_WhipLinChk mWhipLinChk;
    /* 0x36C0 */ dBgS_ArrowLinChk mArrowLinChk;
    /* 0x3758 */ dAcPyTimer_c mTimer_0x3758;
    /* 0x3784 */ dAcPyTimer_c mTimer_0x3784;
    /* 0x37B0 */ dAcRef_c<dAcObjBase_c> mActorRef_0x37B0;
    /* 0x37BC */ dAcRef_c<dAcObjBase_c> mActorRef1;
    /* 0x37C8 */ dAcRef_c<dAcBoomerang_c> mBeetleRef;
    /* 0x37D4 */ dAcRef_c<dAcObjBase_c> mActorRef_0x37D4;
    /* 0x37E0 */ dAcRef_c<dAcObjBase_c> mActorRef_0x37E0;
    /* 0x37EC */ dAcRef_c<dAcObjBase_c> mActorRef_0x37EC;
    /* 0x37F8 */ dAcRef_c<dAcObjBase_c> mActorRef_0x37F8;
    /* 0x3804 */ dAcRef_c<dAcObjBase_c> mRidingActorRef;
    /* 0x3810 */ dAcRef_c<dAcObjBase_c> mActorRef_0x3810;
    /* 0x381C */ dAcRef_c<dAcObjBase_c> mActorRef_0x381C;
    /* 0x3828 */ dAcRef_c<dAcObjBase_c> mActorRef_0x3828;
    /* 0x3834 */ dAcRef_c<dAcObjBase_c> mActorRef_0x3834;
    /* 0x3840 */ dAcRef_c<dAcObjBase_c> mActorRef_0x3840;
    /* 0x384C */ dAcRef_c<dAcObjBase_c> mActorRef9;
    /* 0x3858 */ dAcRef_c<dAcBase_c> mActorRef_0x3858; // TODO - different type
    /* 0x3864 */ dAcRef_c<dAcBase_c> mActorRef10; // TODO - different type
    /* 0x3870 */ dAcRef_c<dAcObjBase_c> mActorRef11;
    /* 0x387C */ dAcRef_c<dAcObjBase_c> mActorRef_0x387C;
    /* 0x3888 */ dAcRef_c<dAcObjBase_c> mActorRef_0x3888;
    /* 0x3894 */ dAcRef_c<dAcObjBase_c> mActorRef_0x3894;
    /* 0x38A0 */ dAcRef_c<dAcObjBase_c> mActorRef_0x38A0;
    /* 0x38AC */ dAcPyUnkA8_c field_0x38AC[2];
    /* 0x39FC */ dAcPyUnkA8_c field_0x39FC[2];
    /* 0x3B4C */ dCcD_Sph mCcSph[4];
    /* 0x408C */ u8 _0x408C[0x4090 - 0x408C];
    /* 0x4090 */ ActionFunc mActionFunc;
    /* 0x409C */ dAcPyUnk14_c field_0x409C;
    /* 0x40B0 */ dAcPyScreenOverlay_c mScreenOverlay;
    /* 0x40D4 */ dAcPyPath_c mPath;
    /* 0x40F8 */ u32 field_0x40F8;
    /* 0x40FC */ s32 field_0x40FC;
    /* 0x4100 */ u8 _0x4100[0x4114 - 0x4100];
    /* 0x4114 */ dAcPyEventState_c mEventState;
    /* 0x41C8 */ dRumbleIdx_c mRumble_0x41C8;
    /* 0x41CC */ dRumbleIdx_c mRumble_0x41CC;
    /* 0x41D0 */ dFlowMgr_c mFlowMgr;
    /* 0x428C */ dAcPyActorTracker_c mActorTracker;
    /* 0x42B8 */ SoundInfo mSoundInfo0;
    /* 0x42D0 */ SoundInfo mSoundInfo1;
    /* 0x42E8 */ SoundInfo mSoundInfo2;
    /* 0x4300 */ SoundInfo mSoundInfo3;
    /* 0x4318 */ SoundInfo mSoundInfo4;
    /* 0x4330 */ SoundInfo mSoundInfo5;
    /* 0x4348 */ u32 field_0x4348;
    /* 0x434C */ u8 field_0x434C;
    /* 0x434D */ u8 _0x434D[0x434E - 0x434D];
    /* 0x434E */ u8 field_0x434E;
    /* 0x434F */ u8 field_0x434F;
    /* 0x4350 */ u8 _0x4350[0x4353 - 0x4350];
    /* 0x4353 */ u8 field_0x4353;
    /* 0x4354 */ u8 _0x4354[0x435E - 0x4354];
    /* 0x435E */ u8 field_0x435E;
    /* 0x435F */ u8 _0x435F[0x4360 - 0x435F];
    /* 0x4360 */ u8 field_0x4360;
    /* 0x4361 */ u8 _0x4361[0x4364 - 0x4361];
    /* 0x4364 */ u8 field_0x4364;
    /* 0x4365 */ u8 _0x4365[0x436A - 0x4365];
    /* 0x436A */ u8 field_0x436A;
    /* 0x436B */ u8 _0x436B[0x436F - 0x436B];
    /* 0x436F */ u8 field_0x436F[8]; // indexed by pouch slot
    /* 0x4377 */ u8 field_0x4377;
    /* 0x4378 */ u8 field_0x4378;
    /* 0x4379 */ u8 _0x4379[0x437B - 0x4379];
    /* 0x437B */ u8 field_0x437B;
    /* 0x437C */ u8 field_0x437C;
    /* 0x437D */ u8 _0x437D[0x437E - 0x437D];
    /* 0x437E */ u8 field_0x437E;
    /* 0x437F */ u8 _0x437F[0x4380 - 0x437F];
    /* 0x4380 */ u8 field_0x4380;
    /* 0x4381 */ u8 _0x4381[0x4382 - 0x4381];
    /* 0x4382 */ u8 field_0x4382;
    /* 0x4383 */ u8 field_0x4383;
    /* 0x4384 */ u8 _0x4384[0x4389 - 0x4384];
    /* 0x4389 */ u8 field_0x4389;
    /* 0x438A */ u8 field_0x438A;
    /* 0x438B */ u8 field_0x438B;
    /* 0x438C */ u8 _0x438C[0x438E - 0x438C];
    /* 0x438E */ u8 field_0x438E;
    /* 0x438F */ u8 field_0x438F;
    /* 0x4390 */ u8 field_0x4390;
    /* 0x4391 */ u8 field_0x4391;
    /* 0x4392 */ u8 _0x4392[0x4397 - 0x4392];
    /* 0x4397 */ u8 field_0x4397;
    /* 0x4398 */ u8 field_0x4398;
    /* 0x4399 */ u8 field_0x4399;
    /* 0x439A */ u8 _0x439A[0x439C - 0x439A];
    /* 0x439C */ u8 field_0x439C;
    /* 0x439D */ u8 field_0x439D;
    /* 0x439E */ u8 field_0x439E;
    /* 0x439F */ u8 field_0x439F;
    /* 0x43A0 */ u8 _0x43A0[0x43A8 - 0x43A0];
    /* 0x43A8 */ u8 field_0x43A8;
    /* 0x43A9 */ u8 field_0x43A9;
    /* 0x43AA */ u8 field_0x43AA;
    /* 0x43AB */ u8 _0x43AB[0x43AF - 0x43AB];
    /* 0x43AF */ u8 field_0x43AF;
    /* 0x43B0 */ u8 field_0x43B0;
    /* 0x43B1 */ s8 field_0x43B1;
    /* 0x43B2 */ u8 field_0x43B2;
    /* 0x43B3 */ u8 field_0x43B3;
    /* 0x43B4 */ u8 field_0x43B4;
    /* 0x43B5 */ u8 field_0x43B5;
    /* 0x43B6 */ u8 field_0x43B6;
    /* 0x43B7 */ u8 field_0x43B7;
    /* 0x43B8 */ u8 field_0x43B8;
    /* 0x43B9 */ u8 _0x43B9[0x43BC - 0x43B9];
    /* 0x43BC */ u8 field_0x43BC;
    /* 0x43BD */ u8 field_0x43BD;
    /* 0x43BE */ u8 _0x43BE[0x43CA - 0x43BE];
    /* 0x43CA */ u16 mCurrentItem; // 5: Gust Bellows, 6: Whip, 7: Mitts, 8: Bug Net, 9: Harp, 0xD: Bottle, 0x11: Sword
    /* 0x43CC */ u16 field_0x43CC;
    /* 0x43CE */ u16 field_0x43CE;
    /* 0x43D0 */ u8 _0x43D0[0x43D6 - 0x43D0];
    /* 0x43D6 */ u16 field_0x43D6;
    /* 0x43D8 */ u16 field_0x43D8;
    /* 0x43DA */ s16 field_0x43DA;
    /* 0x43DC */ s16 field_0x43DC;
    /* 0x43DE */ s16 field_0x43DE;
    /* 0x43E0 */ u16 field_0x43E0;
    /* 0x43E2 */ s16 field_0x43E2;
    /* 0x43E4 */ u8 _0x43E4[0x43EA - 0x43E4];
    /* 0x43EA */ s16 mSmellyTimer;
    /* 0x43EC */ u16 mBurningTimer;
    /* 0x43EE */ u8 _0x43EE[0x43F0 - 0x43EE];
    /* 0x43F0 */ u16 mCursedTimer;
    /* 0x43F2 */ u16 mShockedTimer;
    /* 0x43F4 */ u8 _0x43F4[0x43FA - 0x43F4];
    /* 0x43FA */ s16 field_0x43FA;
    /* 0x43FC */ s16 field_0x43FC;
    /* 0x43FE */ s16 field_0x43FE;
    /* 0x4400 */ s16 field_0x4400;
    /* 0x4402 */ s16 field_0x4402;
    /* 0x4404 */ s16 field_0x4404;
    /* 0x4406 */ s16 field_0x4406;
    /* 0x4408 */ s16 field_0x4408;
    /* 0x440A */ s16 field_0x440A;
    /* 0x440C */ s16 field_0x440C;
    /* 0x440E */ s16 field_0x440E;
    /* 0x4410 */ s16 field_0x4410;
    /* 0x4412 */ s16 field_0x4412;
    /* 0x4414 */ s16 field_0x4414;
    /* 0x4416 */ u8 _0x4416[0x441A - 0x4416];
    /* 0x441A */ s16 field_0x441A;
    /* 0x441C */ u8 _0x441C[0x441E - 0x441C];
    /* 0x441E */ mAng field_0x441E;
    /* 0x4420 */ mAng field_0x4420;
    /* 0x4422 */ mAng field_0x4422;
    /* 0x4424 */ mAng field_0x4424;
    /* 0x4426 */ mAng field_0x4426;
    /* 0x4428 */ mAng field_0x4428;
    /* 0x442A */ mAng field_0x442A;
    /* 0x442C */ mAng field_0x442C;
    /* 0x442E */ mAng field_0x442E;
    /* 0x4430 */ mAng field_0x4430;
    /* 0x4432 */ mAng field_0x4432;
    /* 0x4434 */ mAng field_0x4434;
    /* 0x4436 */ mAng field_0x4436;
    /* 0x4438 */ mAng field_0x4438;
    /* 0x443A */ mAng field_0x443A;
    /* 0x443C */ mAng field_0x443C;
    /* 0x443E */ mAng field_0x443E;
    /* 0x4440 */ mAng field_0x4440;
    /* 0x4442 */ mAng field_0x4442;
    /* 0x4444 */ mAng field_0x4444;
    /* 0x4446 */ mAng field_0x4446;
    /* 0x4448 */ mAng field_0x4448;
    /* 0x444A */ mAng field_0x444A;
    /* 0x444C */ mAng field_0x444C;
    /* 0x444E */ mAng field_0x444E;
    /* 0x4450 */ mAng field_0x4450;
    /* 0x4452 */ mAng field_0x4452;
    /* 0x4454 */ mAng field_0x4454;
    /* 0x4456 */ mAng field_0x4456[2];
    /* 0x445A */ s16 field_0x445A;
    /* 0x445C */ s16 field_0x445C;
    /* 0x445E */ mAng field_0x445E;
    /* 0x4460 */ mAng field_0x4460;
    /* 0x4462 */ mAng field_0x4462;
    /* 0x4464 */ mAng field_0x4464;
    /* 0x4466 */ mAng field_0x4466;
    /* 0x4468 */ mAng field_0x4468;
    /* 0x446A */ mAng field_0x446A;
    /* 0x446C */ mAng field_0x446C;
    /* 0x446E */ mAng field_0x446E;
    /* 0x4470 */ mAng field_0x4470;
    /* 0x4472 */ mAng field_0x4472;
    /* 0x4474 */ mAng field_0x4474;
    /* 0x4476 */ mAng3_c field_0x4476;
    /* 0x447C */ u8 _0x447C[0x4480 - 0x447C];
    /* 0x4480 */ u32 mGroundType;
    /* 0x4484 */ u32 mPrevGroundType;
    /* 0x4488 */ u8 _0x4488[0x4498 - 0x4488];
    /* 0x4498 */ u32 mStamina; // 0 - STAMINA_MAX
    /* 0x449C */ u32 field_0x449C;
    /* 0x44A0 */ f32 field_0x44A0;
    /* 0x44A4 */ f32 field_0x44A4;
    /* 0x44A8 */ f32 field_0x44A8;
    /* 0x44AC */ u8 _0x44AC[0x44B8 - 0x44AC];
    /* 0x44B8 */ f32 field_0x44B8;
    /* 0x44BC */ u8 _0x44BC[0x44C8 - 0x44BC];
    /* 0x44C8 */ f32 field_0x44C8;
    /* 0x44CC */ u8 _0x44CC[0x44DC - 0x44CC];
    /* 0x44DC */ f32 field_0x44DC;
    /* 0x44E0 */ f32 field_0x44E0;
    /* 0x44E4 */ u8 _0x44E4[0x44F4 - 0x44E4];
    /* 0x44F4 */ f32 field_0x44F4;
    /* 0x44F8 */ u8 _0x44F8[0x4500 - 0x44F8];
    /* 0x4500 */ f32 field_0x4500;
    /* 0x4504 */ f32 field_0x4504;
    /* 0x4508 */ u8 _0x4508[0x450C - 0x4508];
    /* 0x450C */ f32 field_0x450C;
    /* 0x4510 */ f32 field_0x4510;
    /* 0x4514 */ f32 field_0x4514;
    /* 0x4518 */ u8 _0x4518[0x4528 - 0x4518];
    /* 0x4528 */ f32 field_0x4528;
    /* 0x452C */ u8 _0x452C[0x454C - 0x452C];
    /* 0x454C */ f32 field_0x454C;
    /* 0x4550 */ f32 field_0x4550;
    /* 0x4554 */ f32 field_0x4554;
    /* 0x4558 */ u8 _0x4558[0x4564 - 0x4558];
    /* 0x4564 */ f32 field_0x4564;
    /* 0x4568 */ u8 _0x4568[0x458C - 0x4568];
    /* 0x458C */ mVec2_c field_0x458C;
    /* 0x4594 */ mVec2_c field_0x4594;
    /* 0x459C */ mVec3_c field_0x459C[2];
    /* 0x45B4 */ mVec3_c field_0x45B4;
    /* 0x45C0 */ mVec3_c field_0x45C0;
    /* 0x45CC */ mVec3_c field_0x45CC;
    /* 0x45D8 */ mVec3_c field_0x45D8;
    /* 0x45E4 */ mVec3_c field_0x45E4;
    /* 0x45F0 */ mVec3_c field_0x45F0;
    /* 0x45FC */ mVec3_c field_0x45FC;
    /* 0x4608 */ mVec3_c field_0x4608;
    /* 0x4614 */ mVec3_c field_0x4614;
    /* 0x4620 */ mVec3_c field_0x4620;
    /* 0x462C */ mVec3_c field_0x462C;
    /* 0x4638 */ mVec3_c field_0x4638;
    /* 0x4644 */ mVec3_c field_0x4644;
    /* 0x4650 */ mVec3_c field_0x4650;
    /* 0x465C */ mVec3_c field_0x465C;
    /* 0x4668 */ mVec3_c field_0x4668;
    /* 0x4674 */ mVec3_c field_0x4674;
    /* 0x4680 */ mVec3_c field_0x4680[2];
    /* 0x4698 */ mVec3_c field_0x4698;
    /* 0x46A4 */ mVec3_c mSwordPos;
    /* 0x46B0 */ mVec3_c field_0x46B0;
    /* 0x46BC */ mVec3_c field_0x46BC;
    /* 0x46C8 */ mVec3_c field_0x46C8;
    /* 0x46D4 */ mVec3_c field_0x46D4;
    /* 0x46E0 */ mVec3_c field_0x46E0;
    /* 0x46EC */ mVec3_c field_0x46EC;
    /* 0x46F8 */ mVec3_c field_0x46F8;
    /* 0x4704 */ mVec3_c field_0x4704;
    /* 0x4710 */ mVec3_c field_0x4710;
    /* 0x471C */ mVec3_c field_0x471C;
    /* 0x4728 */ mVec3_c field_0x4728;
    /* 0x4734 */ mVec3_c field_0x4734;
    /* 0x4740 */ mVec3_c field_0x4740;
    /* 0x474C */ mVec3_c field_0x474C;
    /* 0x4758 */ mVec3_c field_0x4758;
    /* 0x4764 */ mVec3_c field_0x4764;
    /* 0x4770 */ mVec3_c field_0x4770;
    /* 0x477C */ mVec3_c field_0x477C;
    /* 0x4788 */ mVec3_c field_0x4788;
    /* 0x4794 */ mVec3_c field_0x4794;
    /* 0x47A0 */ mVec3_c field_0x47A0[3];
    /* 0x47C4 */ mVec3_c field_0x47C4;
    /* 0x47D0 */ mVec3_c field_0x47D0;
    /* 0x47DC */ mVec3_c field_0x47DC;
    /* 0x47E8 */ mVec3_c field_0x47E8[4];
    /* 0x4818 */ mVec3_c field_0x4818[4];
    /* 0x4848 */ mVec3_c field_0x4848[4];
    /* 0x4878 */ mVec3_c field_0x4878;
    /* 0x4884 */ mVec3_c field_0x4884;
    /* 0x4890 */ mVec3_c field_0x4890;
    /* 0x489C */ mVec3_c field_0x489C;
    /* 0x48A8 */ mVec3_c field_0x48A8;
    /* 0x48B4 */ mVec3_c field_0x48B4;
    /* 0x48C0 */ mVec3_c field_0x48C0;
    /* 0x48CC */ mVec3_c field_0x48CC;
    /* 0x48D8 */ mVec3_c field_0x48D8[4];
    /* 0x4908 */ mVec3_c field_0x4908;
    /* 0x4914 */ mVec3_c field_0x4914;
    /* 0x4920 */ mVec3_c field_0x4920;
    /* 0x492C */ mVec3_c field_0x492C;
    /* 0x4938 */ mVec3_c field_0x4938;
    /* 0x4944 */ mVec3_c field_0x4944;
    /* 0x4950 */ mVec3_c field_0x4950;
    /* 0x495C */ mMtx_c field_0x495C;
    /* 0x498C */ mMtx_c field_0x498C;
    /* 0x49BC */ dAcRef_c<dAcObjBase_c> mTargetedActorRef;
    /* 0x49C8 */ s32 field_0x49C8;
    /* 0x49CC */ u8 _0x49CC[0x49D8 - 0x49CC];
    /* 0x49D8 */ dAcObjBase_c *field_0x49D8;
    /* 0x49DC */ u8 _0x49DC[0x49E0 - 0x49DC];
    /* 0x49E0 */ u32 field_0x49E0;
    /* 0x49E4 */ BugNetItem mBugNetItems[8];
    /* 0x4A24 */ dAcPySubState_c mActionState;
    /* 0x4BFC */ dAcPySubState_c mItemState;
    /* 0x4DD4 */ dAcPyEmitterPair_c mEmitterPairs[5];
    /* 0x4FDC */ u8 _0x4FDC[0x5000 - 0x4FDC];
    /* 0x5000 */ RaiiPtr<m3d::blineMat_c> mWhipLine;

public:
    static const u32 STAMINA_MAX = 1000000;

    // Stamina Functions [0x801C5C80 - 0x801C6B70]
    bool fn_801C5C80();
    void depleteStamina(s32 amount, s32, s32);
    bool isSprintingFast();
    void depleteStaminaFromHeavyObject();
    void fn_801C68E0();
    void refillStamina();
    bool fn_801C69A0();
    void restoreStamina();
    void fn_801C6A10(s32 amount, bool);
    void addStamina(s32 amount);
    f32 getStaminaRatio() const;
    void restoreStaminaWheelGraphic();

    void fn_802159B0();
    void fn_80218AF0();

    // Bomb Function [0x80202CA0 - 0x80202DF0?]
    static f32 getBombDistanceUnknown0();
    static s32 getBombExplodeTimer();
    static f32 getBombAcceleration();
    static f32 getBombMaxSpeed();
    static f32 getBombUnknown0_0();
    static f32 getBombUnknown0_1();
    static f32 getBombUnknown1_0();
    static f32 getBombUnknown1_1();
    static f32 getBombAcceleration_1();
    static f32 getBombMaxSpeed_1();
    static f32 getBombBounceSpeed();
    static f32 getBombParticleScale();
    static f32 getBombExplodeRadius();
    static f32 getBombStopSpeedY();
    static f32 getBombMaxSpeedY();

    // Beetle Functions [0x8021AA70 - 0x8021BE20]
    s16 getBeetleFlightTime();
    mAng getBeetleAngle0();
    mAng getBeetleAngle1();
    f32 getBeetleWingAngleActive();
    f32 getBeetleWingAngleInactive();
    f32 getBeetleNormalSpeed();
    f32 getBeetleQuickSpeed();
    f32 getBeetleMaxRange();
    f32 getBeetleLargeRadius();
    f32 getBeetleSmallRadius();
    f32 getBeetleMaxHeightOffset();
    mAng getBeetleSmallAngle0();
    mAng getBeetleSmallAngle1();
    mAng getBeetleBonkRecoilAngle();
    mAng getBeetleSmallAngle2();
    void setBeetleFlashClr(const mColor &);
    void setBeetleBackAnim();
    s32 getBeetleWarningTimeLeft();
    void setBeetleReleasedObject(dAcObjBase_c *pObj);

    // Item select/equip/use functions [0x801E3160 - 0x801E7AD0] ?
    static s32 calcItemWheelSelection(bool reset, s32 numOptions);

    static void addDigInteractionTarget(dAcBase_c *, f32);
    static void fn_801E2FC0(const mVec3_c &v1, cBgS_PolyInfo &, f32);

    // Slingshot, Bow functions [0x80208CA0 - 0x8020AC30]
    mAng fn_80208CA0();
    f32 fn_80208CE0(); // 50.0f
    f32 fn_80208CF0(); // 3.0f
    void fn_80209700(f32 &, f32 &, bool);
    const mVec3_c *fn_802097E0(mAng &, mAng &);
    f32 fn_802097B0(); // 50.0f
    f32 fn_802097C0(); // 1000.0f
    f32 fn_802097D0(); // 4000.0f

    // Minigame Functions [0x8023BB60 - 0x8023BDD0]
    static bool isInMinigameInsectCapture();
    static bool isInMinigamePumpkinCarry();
    static bool isInMinigameBambooCutting();
    static bool isInMinigameThrillDigger();
    static bool isInMinigameFunFunIsland();
    static bool isInMinigameHouseCleaning();
    static bool isInMinigameTrialTimeAttack();
    static bool isInMinigameBossRush();
    static bool isInMinigamePumpkinArchery();
    static bool isInMinigameHarpPlaying();
    static bool isInMinigameRollerCoaster();
    static bool isInMinigameSprialChargeTutorial();

    bool updateShadow(const m3d::smdl_c &mdl);
    bool updateShadow(const mSphere_c &sph, const mMtx_c &mtx);

public:
    f32 getField_0x4564() const {
        return field_0x4564;
    }

    f32 getSwordAnmFrame() const {
        return mSwordAnmMatClr.getFrame(0);
    }

    nw4r::g3d::ResFile getSwordResFile() const {
        return mSwordRes;
    }
    nw4r::g3d::ResFile getHeldResFile() const {
        return mHeldResFile;
    }

    inline bool isAffectedByStaminaPotion() const {
        return FileManager::GetInstance()->hasStaminaPotionNormal() && getRidingActorType() != RIDING_BOAT;
    }

    inline bool isAffectedByStaminaPotionPlus() const {
        return FileManager::GetInstance()->hasStaminaPotionPlus() && getRidingActorType() != RIDING_BOAT;
    }

    static const dAcPy_c *GetLink() {
        return LINK;
    }

    static dAcPy_c &GetLinkRM() {
        return *LINK;
    }
    static const dAcPy_c &GetLinkR() {
        return *LINK;
    }
    static dAcPy_c *GetLinkM() {
        return LINK;
    }

    static dAcPy_c *GetLink2() {
        return LINK2;
    }

    static bool insertOwnedObject(dAcObjBase_c *pObj) {
        return LINK2->mOwnedObjects.insert(pObj);
    }

    ObjectArray &getOwnedObjects() {
        return mOwnedObjects;
    }

    void onShieldUpdate();

    static dAcPy_c *LINK;
    static dAcPy_c *LINK2;

    static s32 getCurrentBowType();
    static s32 getCurrentSlingshotType();
    static s32 getCurrentBeetleType();
    static bool hasBeetleVariantOrBetter(s32 variant) {
        return getCurrentBeetleType() >= variant;
    }
    static s32 getCurrentBugNetType();

    static bool isItemRestrictedByBokoBase(ITEM_ID item);

    static u32 getCurrentHealthCapacity();

    bool canDowseProbably() const;

    mAng fn_8023B520() const;
    mAng fn_8023B590() const;
};

#endif
