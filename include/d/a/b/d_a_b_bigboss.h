#ifndef D_A_B_BIGBOSS_H
#define D_A_B_BIGBOSS_H

#include "common.h"
#include "d/a/b/d_a_b_bigbossbase.h"
#include "d/a/d_a_player.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_cc.h"
#include "m/m_vec.h"
#include "s/s_State.hpp"
#include "toBeSorted/d_flow_mgr.h"
#include "toBeSorted/d_path.h"
#include "toBeSorted/minigame_mgr.h"
#include "toBeSorted/raii_ptr.h"

int hitPartToToe(s16 part);

class dAcBBigBoss_c : public dAcBBigbossbase_c {
public:
    enum Node_e {
        NODE_NW4R_ROOT = 0x00,
        NODE_BIGBOSSA_ARM = 0x01,
        NODE_BIGBOSSA_TAIL = 0x02,
        NODE_CENTER = 0x03,
        NODE_BACKBONE = 0x04,
        NODE_ARM_L01 = 0x05,
        NODE_ARM_L02 = 0x06,
        NODE_ARM_L03 = 0x07,
        NODE_HAND_L = 0x08,
        NODE_FINGER_L01 = 0x09,
        NODE_FINGER_L02 = 0x0A,
        NODE_FINGER_L03 = 0x0B,
        NODE_FINGER_L04 = 0x0C,
        NODE_FINGER_L05 = 0x0D,
        NODE_FINGER_L06 = 0x0E,
        NODE_FINGER_L07 = 0x0F,
        NODE_FINGER_L08 = 0x10,
        NODE_FINGER_L09 = 0x11,
        NODE_ARM_R01 = 0x12,
        NODE_ARM_R02 = 0x13,
        NODE_ARM_R03 = 0x14,
        NODE_HAND_R = 0x15,
        NODE_FINGER_R01 = 0x16,
        NODE_FINGER_R02 = 0x17,
        NODE_FINGER_R03 = 0x18,
        NODE_FINGER_R04 = 0x19,
        NODE_FINGER_R05 = 0x1A,
        NODE_FINGER_R06 = 0x1B,
        NODE_FINGER_R07 = 0x1C,
        NODE_FINGER_R08 = 0x1D,
        NODE_FINGER_R09 = 0x1E,
        NODE_BREAST = 0x1F,
        NODE_HAIR_03 = 0x20,
        NODE_HEAD = 0x21,
        NODE_HAIR_01 = 0x22,
        NODE_HAIR_02 = 0x23,
        NODE_JAW = 0x24,
        NODE_LIP02 = 0x25,
        NODE_MOUTH_02 = 0x26,
        NODE_THROAT = 0x27,
        NODE_LIP01 = 0x28,
        NODE_MOUTH_01 = 0x29,
        NODE_STONEB = 0x2A,
        NODE_STONEA = 0x2B,
        NODE_WAIST = 0x2C,
        NODE_HAIR_04 = 0x2D,
        NODE_LEG_L01 = 0x2E,
        NODE_LEG_L02 = 0x2F,
        NODE_ANKLE_L = 0x30,
        NODE_TIPTOE_L = 0x31,
        NODE_TOE_L01 = 0x32,
        NODE_TOE_L02 = 0x33,
        NODE_TOE_L03 = 0x34,
        NODE_TOE_L04 = 0x35,
        NODE_TOE_L05 = 0x36,
        NODE_TOE_L06 = 0x37,
        NODE_TOE_L07 = 0x38,
        NODE_TOE_L08 = 0x39,
        NODE_TOE_L09 = 0x3A,
        NODE_TOE_L10 = 0x3B,
        NODE_TOE_L11 = 0x3C,
        NODE_TOE_L12 = 0x3D,
        NODE_LEG_R01 = 0x3E,
        NODE_LEG_R02 = 0x3F,
        NODE_ANKLE_R = 0x40,
        NODE_TIPTOE_R = 0x41,
        NODE_TOE_R01 = 0x42,
        NODE_TOE_R02 = 0x43,
        NODE_TOE_R03 = 0x44,
        NODE_TOE_R04 = 0x45,
        NODE_TOE_R05 = 0x46,
        NODE_TOE_R06 = 0x47,
        NODE_TOE_R07 = 0x48,
        NODE_TOE_R08 = 0x49,
        NODE_TOE_R09 = 0x4A,
        NODE_TOE_R10 = 0x4B,
        NODE_TOE_R11 = 0x4C,
        NODE_TOE_R12 = 0x4D,
        NODE_TAIL_01 = 0x4E,
        NODE_HAIR_05 = 0x4F,
        NODE_TAIL_02 = 0x50,
        NODE_HAIR_06 = 0x51,
        NODE_TAIL_03 = 0x52,
        NODE_HAIR_07 = 0x53,
        NODE_TAIL_04 = 0x54,
        NODE_HAIR_08 = 0x55,
        NODE_MAX = 0x56,
    };

    // Function-local static in getHairCallback (fn_121_14F0). vtable: lbl_121_data_EE0, dtor fn_121_1600
    class HairCallback_c : public dBigBossJointCallback_c {
    public:
        HairCallback_c()
            : dBigBossJointCallback_c(NODE_HAIR_01, NODE_HAIR_04, NODE_HAIR_02, NODE_HAIR_03, NODE_FINGER_R09),
              field_0x34(0),
              field_0x36(0),
              field_0x38(0),
              field_0x3A(0),
              field_0x3C(0) {}
        virtual ~HairCallback_c() {}

        void setField_0x68(bool v) {
            field_0x68 = v;
        }
        void setField_0x64(s16 v) {
            field_0x64 = v;
        }
        virtual void timingA(u32, nw4r::g3d::ChrAnmResult *, nw4r::g3d::ResMdl) override;  // fn_121_4F30
        virtual void timingB(u32, nw4r::g3d::WorldMtxManip *, nw4r::g3d::ResMdl) override; // fn_121_5110

        /* 0x30 */ s16 field_0x30;
        /* 0x32 */ s16 field_0x32;
        /* 0x34 */ s16 field_0x34;
        /* 0x36 */ s16 field_0x36;
        /* 0x38 */ s16 field_0x38;
        /* 0x3A */ s16 field_0x3A;
        /* 0x3C */ s16 field_0x3C;
        /* 0x3E */ u8 _0x3E[0x64 - 0x3E];
        /* 0x64 */ s16 field_0x64;
        /* 0x66 */ u8 _0x66[0x68 - 0x66];
        /* 0x68 */ bool field_0x68;
        /* 0x69 */ u8 _0x69[0x8C - 0x69];
    };

    // ctor fn_121_E60, vtable lbl_121_data_E68
    class mdl_c : public dBigBossMdlBase_c {
    public:
        mdl_c(dAcBase_c *owner);
        virtual ~mdl_c();

        bool create(void *pResFile, mAllocator_c *alloc); // fn_121_1480
        HairCallback_c &getHairCallback();                 // fn_121_14F0

        virtual f32 vt_0x20() override;
        virtual f32 vt_0x24() override;
        virtual f32 vt_0x28() override;
        virtual f32 vt_0x2C() override;
        virtual f32 vt_0x30(s16 anm) override;
        virtual f32 vt_0x34(s16 anm) override;
        virtual f32 vt_0x38(s16 anm) override;
        virtual f32 vt_0x3C(s16 anm) override;
        virtual f32 vt_0x40(s32 slot, s16 anm) override;
        virtual void onAnmChange(s32 slot, s16 anm) override;
        virtual void vt_0x48(s32 slot, s32 anm) override;
        virtual void vt_0x4C() override;
        virtual void vt_0x54(mVec3_c *pOut) override;
        virtual void vt_0x58(mVec3_c *pOut) override;
        virtual void vt_0x5C(dAcBBigbossbase_c *pOwner) override;
        virtual void vt_0x60(dAcBBigbossbase_c *pOwner) override;
        virtual void vt_0x64() override;
        virtual u32 getNodeID(s16 id) override;
        virtual bool vt_0x6C() override;

        bool checkField_0x1364() const; // fn_121_21A0
        void getNodeMtx(s32 id, mMtx_c *pMtx);
        bool isAnm1InSet() const; // slot 1 animation is one of a fixed set
        void fn_121_1670();
        void fn_121_21C0();
        void setStoneLocalMtx(const mMtx_c &mtx) {
            mMdl2.setLocalMtx(mtx);
        }

        /* 0x1378 */ dBigBossToe_c mToes[8];
    };

    dAcBBigBoss_c() : mMdl(this), mStateMgr(*this) {}
    virtual ~dAcBBigBoss_c() {}

    virtual int doDelete() override;
    virtual int preDelete() override;
    virtual int draw() override;
    virtual bool createHeap() override;
    virtual int actorCreate() override;
    virtual int actorPostCreate() override;
    virtual int actorExecute() override;
    virtual int actorExecuteInEvent() override;

    virtual bool vt_0x90() override; // in Stun during an event
    virtual void vt_0x98(mVec3_c *pOut) override;
    virtual void vt_0x9C(mVec3_c *pOut) override;
    virtual void vt_0xA0(mVec3_c *pOut) override;
    virtual void vt_0xA4(mVec3_c *pOut) override;
    virtual void vt_0xA8(mVec3_c *pOut) override;
    virtual dSoundSourceIf_c *getSoundSource(s32 idx) override;
    virtual void vt_0xB4() override;
    virtual void vt_0xB8() override;
    virtual void vt_0xBC() override;
    virtual s16 getWallAngleY() override;

    void fn_121_91B0();
    bool fn_121_4CE0();
    bool fn_121_7A00();
    void fn_121_7120();
    void fn_121_9A90();
    void fn_121_C560();
    void fn_121_CC80();
    f32 fn_121_EA90();
    void fn_121_ECA0();
    void fn_121_EDC0();
    void fn_121_EEB0();
    void fn_121_FD10();
    void fn_121_12D00();
    void fn_121_12BE0(s16 angle); // walk unless fn_121_138C0 changed state (angle is unused)
    bool fn_121_13800();
    bool fn_121_138C0();
    void setWalkAnm(); // fn_121_14700
    bool fn_121_FCE0();
    void fn_121_13D20();
    void resetHitPart(s16 part) {
        mHitParts[part].reset();
        mMdl.mToes[hitPartToToe(part)].fn_120_3410(3, 0);
    }
    bool isFootDown() const {
        return mpMdl->getField_0x136F() || mpMdl->getField_0x1370();
    }
    void setAnmRate(f32 rate) {
        for (int i = 0; i < 2; i++) {
            mMdl.getAnmChr(i)->setRate(rate);
        }
    }

    bool checkState(const sStateIDIf_c &id) const {
        return mStateMgr.isState(id);
    }
    void executeStateMgr() {
        mStateMgr.executeState();
    }
    void decField_0x3824() {
        if (field_0x3824 > 0) {
            field_0x3824--;
        }
    }
    bool fn_121_83E0(s32 side, s32 p2, s32 p3, f32 f1, f32 f2); // foot touches the ground cover
    void fn_121_B930(u16 anm, s32 side, f32 frame); // foot collision cylinder
    void fn_121_BB60(s32 p1, f32 frame);            // leg collision capsules
    void fn_121_9240(s32 anm);
    virtual void vt_0xC4() override;
    virtual void vt_0xC8() override;

    // Stunned, or in one of the states that follow from it
    bool isStunned() const {
        return mStateMgr.isState(StateID_Stun) || mStateMgr.isState(StateID_StunWait) ||
               mStateMgr.isState(StateID_StunPain) || mStateMgr.isState(StateID_StunDamage) ||
               mStateMgr.isState(StateID_StunRecover) || mStateMgr.isState(StateID_FootRecover);
    }
    bool isFalling() const {
        return mStateMgr.isState(StateID_Rush) || mStateMgr.isState(StateID_FrontFall) ||
               mStateMgr.isState(StateID_Rise);
    }
    bool checkField_0x3820() const {
        return field_0x3820 != 0 && !mStateMgr.isState(StateID_Reach);
    }

    static bool isInBossRush() {
        return MinigameManager::GetInstance() != nullptr && MinigameManager::GetInstance()->checkInBossRush();
    }

    STATE_FUNC_DECLARE(dAcBBigBoss_c, AppearWait);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, AppearDemo);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Wait);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Walk);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Reach);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Turn);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, ImpaAdvice);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, ShakeHead);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, HeadDamage);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, HeadDamageThrow);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, HeadPain);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, StunPain);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, HeadRecover);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Attack);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, FrontFall);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Rush);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Rise);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Tied);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, LevelUp);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, FootBroken);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, FootRecover);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Stun);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, StunWait);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, StunRecover);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, StunDamage);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, StunFrontFall);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, Evacuation);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, StoneWait);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, SwordGameWait);
    STATE_FUNC_DECLARE(dAcBBigBoss_c, SwordGameEnd);

private:
    /* 0x38FC */ mdl_c mMdl;
    /* 0x5994 */ RaiiPtr<dSoundSourceIf_c> mSoundSources[4];
    /* 0x59A4 */ mVec3_c field_0x59A4[4];
    /* 0x59D4 */ dBgS_AcchCir mAcchCir[3];
    /* 0x5AE8 */ dCcD_Linked<dCcD_Cps> mLinkedCps[8];
    /* 0x66E8 */ dCcD_Linked<dCcD_Sph> mLinkedSph[3];
    /* 0x6B08 */ dCcD_Cyl mCyl0;
    /* 0x6C58 */ dCcD_Cyl mCyl1;
    /* 0x6DA8 */ dCcD_Cps mCps5[3];
    /* 0x71F8 */ dCcD_Cps mCps6;
    /* 0x7368 */ dCcD_Sph mSph3;
    /* 0x74B8 */ dCcD_Cps mCps7[2];
    /* 0x7798 */ STATE_MGR_DECLARE(dAcBBigBoss_c);
    /* 0x77D4 */ dPath_c mPath2;
    /* 0x77E4 */ mMtx_c mHeadMtx; // collision ("HeadJamp") follows the head node

    /* 0x7814 */ f32 field_0x7814[4][3]; // four vectors, not constructed in the ctor
    /* 0x7844 */ f32 field_0x7844[4][3];
    /* 0x7874 */ mVec3_c field_0x7874;
    /* 0x7880 */ mVec3_c field_0x7880; // camera eye after sliding off a wall
    /* 0x788C */ s32 field_0x788C;
    /* 0x7890 */ s32 field_0x7890;
    /* 0x7894 */ s32 field_0x7894;
    /* 0x7898 */ u32 mStunStartHp; // hit points of the head when the stun started?
    /* 0x789C */ s16 field_0x789C; // stone spin speed
    /* 0x789E */ s16 mFallAngleX;
    /* 0x78A0 */ mAng mWallCamAngle;
    /* 0x78A2 */ s16 mWallCamAngleTarget;
    /* 0x78A4 */ s16 field_0x78A4;
    /* 0x78A6 */ s16 mStunTimer;
    /* 0x78A8 */ u8 _0x78A8[0x78AA - 0x78A8];
    /* 0x78AA */ s16 mAttackCount;
    /* 0x78AC */ s16 mToeRecoverDelay[8];
    /* 0x78BC */ s8 mTurnDir;
    /* 0x78BD */ u8 field_0x78BD;
    /* 0x78BE */ u8 _0x78BE[0x78C1 - 0x78BE];
    /* 0x78C1 */ u8 mCamHitWall;
    /* 0x78C2 */ u8 _0x78C2[0x78C4 - 0x78C2];
    /* 0x78C4 */ dFlowMgr_c mFlowMgr2;
};

#endif
