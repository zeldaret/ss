#ifndef D_A_PLAYER_H
#define D_A_PLAYER_H

#include "common.h"
#include "d/a/d_a_base.h"
#include "d/a/d_a_item.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/col/c/c_bg_s_poly_info.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/d_player_mdl.h"
#include "m/m_angle.h"
#include "m/m_color.h"
#include "m/m_mtx.h"
#include "m/m_sphere.h"
#include "nw4r/g3d/res/g3d_resfile.h"
#include "toBeSorted/file_manager.h"
#include "toBeSorted/minigame_mgr.h"

namespace m3d {
class blineMat_c;
} // namespace m3d

// See Below for some info
// https://github.com/lepelog/skywardsword-tools/wiki/Player-Actor

class dAcPy_c : public daPlayerModelBase_c {
public:
    dAcPy_c();
    virtual ~dAcPy_c();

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
    bool fn_80209DD0();
    static bool isBow(u16);
    static bool IsGroundTypeVoid(u32);
    void fn_801E4C60();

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
    /* 0x157C */ u8 _0x157C[0x169C - 0x157C];
    /* 0x169C */ m3d::smdl_c mMdl_0x169C;
    /* 0x16B8 */ m3d::smdl_c mMdl_0x16B8;
    /* 0x16D4 */ m3d::smdl_c mMdl_0x16D4;
    /* 0x16F0 */ nw4r::g3d::ResFile mHeldResFile;
    /* 0x16F4 */ u8 _0x16F4[0x2654 - 0x16F4];
    /* 0x2654 */ dBgS_LinkAcch mAcch;
    /* 0x2A04 */ u8 _0x2A04[0x37B0 - 0x2A04];
    /* 0x37B0 */ dAcRef_c<dAcObjBase_c> mActorRef_0x37B0;
    /* 0x37BC */ dAcRef_c<dAcObjBase_c> mActorRef1;
    /* 0x37C8 */ dAcRef_c<dAcObjBase_c> mBeetleRef; // TODO - different template type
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
    /* 0x38AC */ u8 _0x38AC[0x40FC - 0x38AC];
    /* 0x40FC */ s32 field_0x40FC;
    /* 0x4100 */ u8 _0x4100[0x4114 - 0x4100];
    /* 0x4114 */ s32 field_0x4114;
    /* 0x4118 */ s32 field_0x4118;
    /* 0x411C */ u32 field_0x411C;
    /* 0x4120 */ s32 field_0x4120;
    /* 0x4124 */ u8 _0x4124[0x434E - 0x4124];
    /* 0x434E */ u8 field_0x434E;
    /* 0x434F */ u8 _0x434F[0x435E - 0x434F];
    /* 0x435E */ u8 field_0x435E;
    /* 0x435F */ u8 _0x435F[0x4364 - 0x435F];
    /* 0x4364 */ u8 field_0x4364;
    /* 0x4365 */ u8 _0x4365[0x436F - 0x4365];
    /* 0x436F */ u8 field_0x436F[8]; // indexed by pouch slot
    /* 0x4377 */ u8 _0x4377[0x437B - 0x4377];
    /* 0x437B */ u8 field_0x437B;
    /* 0x437C */ u8 _0x437C[0x4391 - 0x437C];
    /* 0x4391 */ u8 field_0x4391;
    /* 0x4392 */ u8 _0x4392[0x439C - 0x4392];
    /* 0x439C */ u8 field_0x439C;
    /* 0x439D */ u8 field_0x439D;
    /* 0x439E */ u8 _0x439E[0x439F - 0x439E];
    /* 0x439F */ u8 field_0x439F;
    /* 0x43A0 */ u8 _0x43A0[0x43CA - 0x43A0];
    /* 0x43CA */ u16 mCurrentItem; // 5: Gust Bellows, 6: Whip, 7: Mitts, 8: Bug Net, 9: Harp, 0xD: Bottle, 0x11: Sword
    /* 0x43CC */ u16 field_0x43CC;
    /* 0x43CE */ u8 _0x43CE[0x43DA - 0x43CE];
    /* 0x43DA */ s16 field_0x43DA;
    /* 0x43DC */ s16 field_0x43DC;
    /* 0x43DE */ s16 field_0x43DE;
    /* 0x43E0 */ u8 _0x43E0[0x43E2 - 0x43E0];
    /* 0x43E2 */ s16 field_0x43E2;
    /* 0x43E4 */ u8 _0x43E4[0x43EA - 0x43E4];
    /* 0x43EA */ s16 mSmellyTimer;
    /* 0x43EC */ u16 mBurningTimer;
    /* 0x43EE */ u8 _0x43EE[0x43F0 - 0x43EE];
    /* 0x43F0 */ u16 mCursedTimer;
    /* 0x43F2 */ u16 mShockedTimer;
    /* 0x43F4 */ u8 _0x43F4[0x4432 - 0x43F4];
    /* 0x4432 */ mAng field_0x4432;
    /* 0x4434 */ mAng field_0x4434;
    /* 0x4436 */ u8 _0x4436[0x4448 - 0x4436];
    /* 0x4448 */ mAng field_0x4448;
    /* 0x444A */ u8 _0x444A[0x444C - 0x444A];
    /* 0x444C */ mAng field_0x444C;
    /* 0x444E */ u8 _0x444E[0x4456 - 0x444E];
    /* 0x4456 */ mAng field_0x4456[2];
    /* 0x445A */ u8 _0x445A[0x4462 - 0x445A];
    /* 0x4462 */ mAng field_0x4462;
    /* 0x4464 */ u8 _0x4464[0x4480 - 0x4464];
    /* 0x4480 */ u32 mGroundType;
    /* 0x4484 */ u8 _0x4484[0x4498 - 0x4484];
    /* 0x4498 */ u32 mStamina; // 0 - STAMINA_MAX
    /* 0x449C */ u8 _0x449C[0x44A4 - 0x449C];
    /* 0x44A4 */ f32 field_0x44A4;
    /* 0x44A8 */ f32 field_0x44A8;
    /* 0x44AC */ u8 _0x44AC[0x44B8 - 0x44AC];
    /* 0x44B8 */ f32 field_0x44B8;
    /* 0x44BC */ u8 _0x44BC[0x44C8 - 0x44BC];
    /* 0x44C8 */ f32 field_0x44C8;
    /* 0x44CC */ u8 _0x44CC[0x44E0 - 0x44CC];
    /* 0x44E0 */ f32 field_0x44E0;
    /* 0x44E4 */ u8 _0x44E4[0x44F4 - 0x44E4];
    /* 0x44F4 */ f32 field_0x44F4;
    /* 0x44F8 */ u8 _0x44F8[0x4500 - 0x44F8];
    /* 0x4500 */ f32 field_0x4500;
    /* 0x4504 */ f32 field_0x4504;
    /* 0x4508 */ u8 _0x4508[0x450C - 0x4508];
    /* 0x450C */ f32 field_0x450C;
    /* 0x4510 */ u8 _0x4510[0x4564 - 0x4510];
    /* 0x4564 */ f32 field_0x4564;
    /* 0x4568 */ u8 _0x4568[0x459C - 0x4568];
    /* 0x459C */ mVec3_c field_0x459C;
    /* 0x45A8 */ mVec3_c field_0x45A8;
    /* 0x45B4 */ u8 _0x45B4[0x46A4 - 0x45B4];
    /* 0x46A4 */ mVec3_c mSwordPos;
    /* 0x46B0 */ mVec3_c field_0x46B0;
    /* 0x46BC */ u8 _0x46BC[0x4740 - 0x46BC];
    /* 0x4740 */ mVec3_c field_0x4740;
    /* 0x474C */ u8 _0x474C[0x47C4 - 0x474C];
    /* 0x47C4 */ mVec3_c field_0x47C4;
    /* 0x47D0 */ u8 _0x47D0[0x47DC - 0x47D0];
    /* 0x47DC */ mVec3_c field_0x47DC;
    /* 0x47E8 */ u8 _0x47E8[0x49C4 - 0x47E8];
    /* 0x49C4 */ dAcEnBase_c *mTargetedActor1;
    /* 0x49C8 */ s32 field_0x49C8;
    /* 0x49CC */ u8 _0x49CC[0x4A24 - 0x49CC];
    /* 0x4A24 */ u8 field_0x4A24;
    /* 0x4A25 */ u8 field_0x4A25;
    /* 0x4A26 */ u8 _0x4A26[0x4A27 - 0x4A26];
    /* 0x4A27 */ u8 field_0x4A27;
    /* 0x4A28 */ u8 _0x4A28[0x4A32 - 0x4A28];
    /* 0x4A32 */ s16 field_0x4A32;
    /* 0x4A34 */ u8 _0x4A34[0x4A38 - 0x4A34];
    /* 0x4A38 */ mAng field_0x4A38;
    /* 0x4A3A */ s16 field_0x4A3A;
    /* 0x4A3C */ u8 _0x4A3C[0x4A4C - 0x4A3C];
    /* 0x4A4C */ s32 field_0x4A4C;
    /* 0x4A50 */ u8 _0x4A50[0x4A58 - 0x4A50];
    /* 0x4A58 */ u32 field_0x4A58;
    /* 0x4A5C */ f32 field_0x4A5C;
    /* 0x4A60 */ u8 _0x4A60[0x4A88 - 0x4A60];
    /* 0x4A88 */ mVec3_c field_0x4A88;
    /* 0x4A94 */ u8 _0x4A94[0x4AC0 - 0x4A94];
    /* 0x4AC0 */ dAcBase_c *mActionActor;
    /* 0x4AC4 */ u8 _0x4AC4[0x4BFC - 0x4AC4];
    /* 0x4BFC */ u8 field_0x4BFC;
    /* 0x4BFD */ u8 _0x4BFD[0x4C00 - 0x4BFD];
    /* 0x4C00 */ s16 field_0x4C00;
    /* 0x4C02 */ u8 _0x4C02[0x4C0A - 0x4C02];
    /* 0x4C0A */ s16 field_0x4C0A;
    /* 0x4C0C */ u8 _0x4C0C[0x4C0E - 0x4C0C];
    /* 0x4C0E */ s16 field_0x4C0E;
    /* 0x4C10 */ u8 _0x4C10[0x4C18 - 0x4C10];
    /* 0x4C18 */ mAng3_c mPointedAngle;
    /* 0x4C1E */ u8 _0x4C1E[0x4C48 - 0x4C1E];
    /* 0x4C48 */ mVec3_c field_0x4C48;
    /* 0x4C54 */ u8 _0x4C54[0x4C60 - 0x4C54];
    /* 0x4C60 */ mVec3_c mWindMillPos;
    /* 0x4C6C */ u8 _0x4C6C[0x4C78 - 0x4C6C];
    /* 0x4C78 */ f32 field_0x4C78;
    /* 0x4C7C */ u8 _0x4C7C[0x4C98 - 0x4C7C];
    /* 0x4C98 */ dAcObjBase_c *field_0x4C98; // whipped or clawshot target
    /* 0x4C9C */ u8 _0x4C9C[0x5000 - 0x4C9C];
    /* 0x5000 */ m3d::blineMat_c *mWhipLine;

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
