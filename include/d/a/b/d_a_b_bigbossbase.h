#ifndef D_A_B_BIGBOSSBASE_H
#define D_A_B_BIGBOSSBASE_H

#include "common.h"
#include "d/a/d_a_base.h"
#include "d/a/e/d_a_en_base.h"
#include "d/a/obj/d_a_obj_ground_cover.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/bg/d_bg_w.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_cc.h"
#include "d/d_shadow.h"
#include "m/m3d/m_anmchr.h"
#include "m/m3d/m_anmchrblend.h"
#include "m/m3d/m_anmmatclr.h"
#include "m/m3d/m_anmtexsrt.h"
#include "m/m3d/m_mdl.h"
#include "m/m3d/m_smdl.h"
#include "m/m_vec.h"
#include "toBeSorted/actor_event.h"
#include "toBeSorted/d_emitter.h"
#include "toBeSorted/d_flow_mgr.h"
#include "toBeSorted/d_path.h"
#include "toBeSorted/stage_render_stuff.h"

// Walks a position along an ActorOnRail3 path.
// vtable: lbl_120_data_25C
class dBigBossPath_c {
public:
    enum ExecuteResult_e {
        RESULT_MOVING = 1,
        RESULT_END = 2,
        RESULT_ERROR = 3,
    };

    dBigBossPath_c();
    virtual ~dBigBossPath_c() {}

    s32 execute(f32 radius, const mVec3_c *pPos);
    f32 getSegmentLength();
    bool getPoint(s32 idx, mVec3_c &out);
    void init(const mVec3_c *pPos);
    // inline initialiser used by the actors createHeap
    void setup(const mVec3_c *pPos, const mAng *pAngY, s32 pathIdx, s32 roomId) {
        mpPos = pPos;
        mPrevPoint = *pPos;
        mpAngY = pAngY;
        if (mRail.init(pathIdx, roomId, 2, 0, false)) {
            getPoint(0, mCurrentPoint);
        }
    }

    /* 0x04 */ ActorOnRail3 mRail;
    /* 0x28 */ const mVec3_c *mpPos; // followed position when none is passed explicitly
    /* 0x2C */ const mAng *mpAngY; // followed facing angle
    /* 0x30 */ mVec3_c mCurrentPoint;
    /* 0x3C */ mVec3_c mPrevPoint;
};

// Hit points of a breakable part, tied to its hurtbox
class dBigBossHitPart_c {
public:
    dBigBossHitPart_c() {}
    ~dBigBossHitPart_c() {}

    void init(dCcD_Cps *pCc, s16 hp);
    void reset();
    void damage(int amount);

    /* 0x00 */ dCcD_Cps *mpCc;
    /* 0x04 */ u8 _0x04[0x06 - 0x04];
    /* 0x06 */ s16 mMaxHp;
    /* 0x08 */ s16 mHp;
    /* 0x0A */ s16 field_0x0A;
};

// Step counter: every `mDelay` ticks, decrement `mCount`
// vtable: lbl_120_data_268
class dBigBossCounter_c {
public:
    dBigBossCounter_c();
    virtual ~dBigBossCounter_c() {}

    void set(u32 delay, u32 limit);
    void execute();

    bool isActive() const {
        return mCount != 0;
    }

    /* 0x04 */ u32 mCount;
    /* 0x08 */ u32 mTimer;
    /* 0x0C */ u32 mDelay;
    /* 0x10 */ u32 mLimit;
};

// From toBeSorted/bigboss_model_math_stuff.cpp (DOL). 0x10FC bytes: 7 elements of 0x1EC followed by 6 of 0x84.
// TODO: real layout; the element types have destructors (fn_121_1050 / fn_121_1010 are their weak copies).
// One of the 0x1EC-byte elements of dBigBossMdlMath_c (only the fields used here are known)
struct dBigBossMdlMathElem_c {
    /* 0x000 */ u8 _0x000[0x064];
    /* 0x064 */ mMtx_c mBaseMtx;
    /* 0x094 */ u8 _0x094[0x0C4 - 0x094];
    /* 0x0C4 */ mMtx_c mMtx;
    /* 0x0F4 */ u8 _0x0F4[0x124 - 0x0F4];
    /* 0x124 */ u8 field_0x124;
    /* 0x125 */ u8 field_0x125;
    /* 0x126 */ u8 _0x126[0x1EC - 0x126];
};

class dBigBossMdlMath_c {
public:
    dBigBossMdlMath_c();

    /* 0x000 */ dBigBossMdlMathElem_c mElems[7];
    /* 0xD74 */ u8 _0xD74[0x10FC - 0xD74];
};

// m3d::mdl_c::mdlCallback_c subclass allocated by dBigBossSubMdl_c::create (DOL vtable lbl_80510D48)
class dBigBossSubMdlCallback_c : public m3d::mdl_c::mdlCallback_c {
public:
    /* 0x30 */ u8 _0x30[0x38 - 0x30];
    /* 0x38 */ bool field_0x38;
    /* 0x39 */ u8 _0x39[0x48 - 0x39];
};

// m3d::mdl_c subclass from toBeSorted/bigboss_model_math_stuff.cpp (DOL); out-of-line dtor fn_800C3780.
// TODO: it overrides some virtuals (vtable near lbl_80510D10), not declared yet.
class dBigBossSubMdl_c : public m3d::mdl_c {
public:
    dBigBossSubMdl_c() {}

    // fn_800C2FA0
    bool create(
        const void *pTable0, const void *pTable1, dBigBossSubMdlCallback_c *pCallback, nw4r::g3d::ResMdl mdl,
        mAllocator_c *alloc, u32 bufferOption, int nView, u32 *pSize
    );
    void fn_800C35A0();
    void fn_800C3720(f32 x, f32 y, f32 z); // takes the actor's scale
    void fn_800C3500();
    void fn_800C3710();

    /* 0x24 */ dBigBossSubMdlCallback_c *mpSubCallback;
    /* 0x28 */ dBigBossMdlMath_c mMath;
};

// vtable: lbl_120_data_300
// Copies the sub model's world matrices into the shadow model (set on mSmdl's ScnMdlSimple)
// One toe of a B_BIGBOSS foot: a chain of three joints starting at mFirstNode.
// The B_BIGBOSS model keeps eight of these. ctor: weak copy in each actor (e.g. fn_121_1180)
class dBigBossToe_c {
public:
    mVec3_c *getVec_0x0B4(s16 node);                // fn_120_38F0
    mVec3_c *getVec_0x0FC(s16 node);                // fn_120_3920
    mVec3_c *getTargetPos(s16 node);                // fn_120_3950
    mAng3_c *getAng(s16 node);                      // fn_120_3980
    void setTargetPos(s16 node, const mVec3_c *pPos); // fn_120_39B0
    void setNodeMtx(s16 node, const mMtx_c *pMtx);    // fn_120_39F0
    void update();                                  // fn_120_17F0
    void fn_120_3410(s32, s32);

    void setRotation(mAng3_c rot) {
        mRotation = rot;
    }

    /* 0x000 */ mMtx_c mNodeMtx[3];
    /* 0x090 */ mVec3_c mNodePos[3];
    /* 0x0B4 */ mVec3_c field_0x0B4[3];
    /* 0x0D8 */ mVec3_c mTargetPos[3];
    /* 0x0FC */ mVec3_c field_0x0FC[3];
    /* 0x120 */ mVec3_c field_0x120[3];
    /* 0x144 */ mVec3_c field_0x144[3];
    /* 0x168 */ mAng3_c mAng[3];
    /* 0x17A */ u8 _0x17A[0x188 - 0x17A];
    /* 0x188 */ mAng3_c mRotation;
    /* 0x18E */ u8 _0x18E[0x194 - 0x18E];
    /* 0x194 */ s16 mFirstNode;
    /* 0x196 */ u8 _0x196[0x1A4 - 0x196];
};

class dAcBBigbossbase_c;

extern "C" dAcBase_c *getImprisonedPtr();

// Model callback shared by the B_BIGBOSS actors, linked to the Imprisoned actor. vtable: lbl_120_data_2E8.
// Its first four fields look like hair node ids (see dAcBBigBoss_c::HairCallback_c).
class dBigBossJointCallback_c : public m3d::callback_c {
public:
    dBigBossJointCallback_c(s16 node0, s16 node1, s16 node2, s16 node3, s16 node4)
        : mNode0(node0),
          mNode1(node1),
          mNode2(node2),
          mNode3(node3),
          field_0x1A(0),
          field_0x1C(0),
          field_0x1E(0),
          field_0x20(0),
          field_0x22(0),
          mNode4(node4),
          field_0x26(0),
          field_0x28(0),
          field_0x2A(0),
          field_0x2C(0),
          field_0x2E(0) {
        mOwner.link(getImprisonedPtr());
    }
    virtual ~dBigBossJointCallback_c() {}
    virtual void timingA(u32, nw4r::g3d::ChrAnmResult *, nw4r::g3d::ResMdl) override; // fn_120_6810

    /* 0x04 */ dAcRef_c<dAcBase_c> mOwner;
    /* 0x10 */ s16 mNode0;
    /* 0x12 */ s16 mNode1;
    /* 0x14 */ s16 mNode2;
    /* 0x16 */ s16 mNode3;
    /* 0x18 */ s16 field_0x18;
    /* 0x1A */ s16 field_0x1A;
    /* 0x1C */ s16 field_0x1C;
    /* 0x1E */ s16 field_0x1E;
    /* 0x20 */ s16 field_0x20;
    /* 0x22 */ s16 field_0x22;
    /* 0x24 */ s16 mNode4;
    /* 0x26 */ s16 field_0x26;
    /* 0x28 */ s16 field_0x28;
    /* 0x2A */ s16 field_0x2A;
    /* 0x2C */ s16 field_0x2C;
    /* 0x2E */ s16 field_0x2E;
};

class dBigBossMdlCallback_c : public nw4r::g3d::ICalcWorldCallback {
public:
    virtual ~dBigBossMdlCallback_c() {}
    virtual void ExecCallbackA(nw4r::g3d::ChrAnmResult *, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld *) override {}
    virtual void ExecCallbackB(nw4r::g3d::WorldMtxManip *, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld *) override {}
    virtual void ExecCallbackC(nw4r::math::MTX34 *pMtxArray, nw4r::g3d::ResMdl mdl, nw4r::g3d::FuncObjCalcWorld *) override;

    /* 0x4 */ m3d::bmdl_c *mpMdl;
};

// Model wrapper shared by the B_BIGBOSS actors. Animation "slots" 0/1 each play one of the mAnmChr.
// vtable: lbl_120_data_274. The actor's model pointer at 0x378 points to one of these.
class dBigBossMdlBase_c {
public:
    dBigBossMdlBase_c(dAcBase_c *owner) : mOwner(owner) {}
    /* vt 0x08 */ virtual ~dBigBossMdlBase_c() {}

    /* vt 0x0C */ virtual m3d::anmChr_c *getAnmChr(s32 slot);
    /* vt 0x10 */ virtual m3d::anmChr_c *getAnmChr2(s32 slot);
    /* vt 0x14 */ virtual bool setAnm(s32 slot, const char *name, m3d::playMode_e mode, f32 blend);
    /* vt 0x18 */ virtual void playAnm(s32 slot, s32 anm, m3d::playMode_e mode, f32 blend);
    /* vt 0x1C */ virtual void bindAnmChr(s32 idx);
    /* vt 0x20 */ virtual f32 vt_0x20();
    /* vt 0x24 */ virtual f32 vt_0x24();
    /* vt 0x28 */ virtual f32 vt_0x28();
    /* vt 0x2C */ virtual f32 vt_0x2C();
    /* vt 0x30 */ virtual f32 vt_0x30(s16 anm);
    /* vt 0x34 */ virtual f32 vt_0x34(s16 anm);
    /* vt 0x38 */ virtual f32 vt_0x38(s16 anm);
    /* vt 0x3C */ virtual f32 vt_0x3C(s16 anm);
    /* vt 0x40 */ virtual f32 vt_0x40(s32 slot, s16 anm);
    /* vt 0x44 */ virtual void onAnmChange(s32 slot, s16 anm);
    /* vt 0x48 */ virtual void vt_0x48(s32 slot, s32 anm);
    /* vt 0x4C */ virtual void vt_0x4C();
    /* vt 0x50 */ virtual u16 getAnmId(s32 slot);
    /* vt 0x54 */ virtual void vt_0x54(mVec3_c *pOut);
    /* vt 0x58 */ virtual void vt_0x58(mVec3_c *pOut);
    /* vt 0x5C */ virtual void vt_0x5C(dAcBBigbossbase_c *pOwner);
    /* vt 0x60 */ virtual void vt_0x60(dAcBBigbossbase_c *pOwner);
    /* vt 0x64 */ virtual void vt_0x64();
    /* vt 0x68 */ virtual u32 getNodeID(s16 id);
    /* vt 0x6C */ virtual bool vt_0x6C();
    /* vt 0x70 */ virtual void updateSoundSource();

    bool isAnmStopped() {
        return getAnmChr2(0)->isStop() && getAnmChr2(1)->isStop();
    }

    // Constants at the start of .rodata, also used by the B_BIGBOSS actors (meanings unknown)
    static const f32 sConst119; // lbl_120_rodata_0
    static const f32 sConst92;  // lbl_120_rodata_4
    static const s16 sConst3;   // lbl_120_rodata_8

    void setAnmNames(const char **pNames);  // fn_120_4580
    void playStoneAnmClr(s32 idx);          // fn_120_45A0
    void setAnmClr(const char *name);       // fn_120_4900
    void playAnmClr(s32 idx);               // fn_120_4980
    bool hasAnmClr(s32 anm);                // fn_120_49F0

    bool create(
        void *pResFile, const char *mdlName, const char *stoneMdlName, const char *anmName, const void *pTable0,
        const void *pTable1, u16 bindNode0, u16 bindNode1, u16 bindNode2, u16 stoneNode, mAllocator_c *alloc
    ); // fn_120_3E70
    bool createMdl(const void *pTable0, const void *pTable1, nw4r::g3d::ResMdl mdl, mAllocator_c *alloc); // fn_120_4110
    bool createShadowMdl(mAllocator_c *alloc);                                                               // fn_120_4180
    bool createAnmTexSrt(nw4r::g3d::ResMdl mdl, mAllocator_c *alloc);                                        // fn_120_4270
    bool createAnmMatClr(nw4r::g3d::ResMdl mdl, mAllocator_c *alloc);                                        // fn_120_4320
    bool createStoneMdl(const char *name, mAllocator_c *alloc, u16 node);                                    // fn_120_43D0

    void getNodePos(s16 id, mVec3_c *pOut);                              // fn_120_5D90
    void getNodeMtxOffset(s16 id, const mVec3_c *pOffset, mMtx_c *pOut); // fn_120_5E00
    void getNodePosOffset(s16 id, const mVec3_c *pOffset, mVec3_c *pOut); // fn_120_5E90
    void update();                                                       // fn_120_5F80
    void updateStoneMdl();                                               // fn_120_6720
    void fn_120_50C0();
    void fn_120_4C30(s32 anm, m3d::playMode_e mode, f32 blend);
    void playAnmIfChanged(s32 slot, s32 anm, m3d::playMode_e mode, f32 blend); // fn_120_4D10
    void fn_120_4D40(s32 anm, m3d::playMode_e mode, f32 blend); // plays anm on both slots?
    void fn_120_4E70(s32 anm, m3d::playMode_e mode, f32 blend);
    void fn_120_6480(s32 anm);
    f32 fn_120_57B0();                      // left foot, used by the foot tilt
    f32 fn_120_5A90();                      // right foot, used by the foot tilt
    bool getField_0x136F() const;           // fn_120_5D70
    bool getField_0x1370() const;           // fn_120_5D80

    /* 0x0004 */ dBigBossSubMdl_c mMdl;
    /* 0x1128 */ m3d::smdl_c mSmdl;
    /* 0x1144 */ m3d::mdl_c mMdl2;
    /* 0x1168 */ m3d::anmChrBlend_c mAnmChrBlend;
    /* 0x1190 */ m3d::anmChr_c mAnmChr[4];
    /* 0x1270 */ m3d::anmTexSrt_c mAnmTexSrt;
    /* 0x129C */ m3d::anmMatClr_c mAnmMatClr0;
    /* 0x12C8 */ m3d::anmMatClr_c mAnmMatClr1;
    /* 0x12F4 */ nw4r::g3d::ResFile mResFile;
    /* 0x12F8 */ nw4r::g3d::ResFile mStoneResFile;
    /* 0x12FC */ dAcRef_c<dAcBase_c> mOwner; // linked to the owning actor in the ctor
    /* 0x1308 */ const char **mpAnmNames; // indexed by animation id
    /* 0x130C */ dSoundSourceIf_c *mpSoundSource;
    /* 0x1310 */ dBigBossMdlCallback_c mCallback;
    /* 0x1318 */ UNKWORD field_0x1318;
    /* 0x131C */ mVec3_c field_0x131C;
    /* 0x1328 */ mVec3_c mStoneRotAxis;
    /* 0x1334 */ f32 mStoneScale;
    /* 0x1338 */ u8 _0x1338[0x1340 - 0x1338];
    /* 0x1340 */ f32 mBlendRate[2]; // per-slot cross-fade speed
    /* 0x1348 */ s16 mAnmId[2];     // current animation per slot
    /* 0x134C */ s16 mAnmChrIdx[2]; // which mAnmChr each slot uses
    /* 0x1350 */ s16 mPrevAnmChrIdx[2];
    /* 0x1354 */ s16 field_0x1354;
    /* 0x1356 */ s16 mAnmTexSrtId;
    /* 0x1358 */ s16 mStoneAnmMatClrId;
    /* 0x135A */ s16 mAnmMatClrId;
    /* 0x135C */ u16 mBindNodes[3];
    /* 0x1362 */ u16 mStoneNode;
    /* 0x1364 */ s16 field_0x1364; // 3 with a stone model, 0 without
    /* 0x1366 */ s16 mStoneRotAngle;
    /* 0x1368 */ s16 field_0x1368;
    /* 0x136A */ s16 field_0x136A;
    /* 0x136C */ u8 field_0x136C;
    /* 0x136D */ u8 field_0x136D;
    /* 0x136E */ u8 field_0x136E;
    /* 0x136F */ bool field_0x136F;
    /* 0x1370 */ bool field_0x1370;
    /* 0x1371 */ u8 _0x1371[0x1374 - 0x1371];
    /* 0x1374 */ f32 field_0x1374; // 1.0f
};

// fn_120_C10: ground height under pos (searched from 150 above)
bool getPathGroundHeight(const mVec3_c &pos, f32 *pOutHeight);
bool ignoreWindCoHit(dAcObjBase_c *, cCcD_Obj *, dAcObjBase_c *pOther, cCcD_Obj *);  // fn_120_13E0
bool ignoreItemAtHit(dAcObjBase_c *, cCcD_Obj *, dAcObjBase_c *pOther, cCcD_Obj *); // fn_120_1410
// fn_120_1500: true unless Link is in one of a set of actions (gates the controller rumble)
bool canStartPlayerRumble();
// fn_120_1440: sets a flag on every OBJ_WIND
void fn_120_1440();
// fn_120_1490: clears a flag on every OBJ_WIND (only unset ones when the arg is set?)
void fn_120_1490(bool);
// fn_120_1530: ground height and the ground's slope (as an angle relative to rotY) under pos.
// Always returns false.
bool getGroundSlope(const mVec3_c &pos, const mAng &rotY, mAng3_c *pOutAng, f32 *pOutHeight);
s16 fn_120_CC0(const mVec3_c &pos, s16 rotY);

// fn_120_1080: blends a dLightEnv_c parameter towards `value` over `frames` (name is a guess)
void setLightBlend(s16 value, s16 frames);

class dAcNpcOim_c;

class dAcBBigbossbase_c : public dAcEnBase_c {
public:
    dAcBBigbossbase_c() : mScnCallback0(this), mScnCallback1(this), mEvent(*this, nullptr) {}
    virtual ~dAcBBigbossbase_c() {}

    virtual int doDelete() override;        // fn_120_7D90
    virtual int preExecute() override;      // fn_120_7320
    virtual bool createHeap() override;     // fn_120_6E80
    virtual int actorCreate() override;     // fn_120_6E90
    virtual int actorPostCreate() override; // fn_120_7050

    // Virtuals introduced by the B_BIGBOSS base (meanings mostly unknown yet)
    /* vt 0x8C */ virtual bool vt_0x8C();
    /* vt 0x90 */ virtual bool vt_0x90();
    /* vt 0x94 */ virtual bool vt_0x94();
    /* vt 0x98 */ virtual void vt_0x98(mVec3_c *pOut);
    /* vt 0x9C */ virtual void vt_0x9C(mVec3_c *pOut);
    /* vt 0xA0 */ virtual void vt_0xA0(mVec3_c *pOut);
    /* vt 0xA4 */ virtual void vt_0xA4(mVec3_c *pOut);
    /* vt 0xA8 */ virtual void vt_0xA8(mVec3_c *pOut);
    /* vt 0xAC */ virtual bool vt_0xAC();
    /* vt 0xB0 */ virtual dSoundSourceIf_c *getSoundSource(s32 idx);
    /* vt 0xB4 */ virtual void vt_0xB4();
    /* vt 0xB8 */ virtual void vt_0xB8();
    /* vt 0xBC */ virtual void vt_0xBC();
    /* vt 0xC0 */ virtual s16 getWallAngleY();
    /* vt 0xC4 */ virtual void vt_0xC4();
    /* vt 0xC8 */ virtual void vt_0xC8();

    using dAcBase_c::getSoundSource;

    void startSourceSound(s32 idx, u32 soundId, s32 value); // fn_120_71E0
    void startToeSound(s32 idx, s32 type);                  // fn_120_72C0
    void holdSourceSound(s32 idx, u32 soundId, s32 value);  // fn_120_7250
    // fn_120_7C30: ground check at pos, then hands off to the linked ground-cover actors (mRefs)
    bool fn_120_7C30(const mVec3_c *pPos, u16 p2, s16 p3, f32 f1, f32 f2);
    void updateFootTilt();                                 // fn_120_88F0
    void fn_120_7130(f32);
    void manageFlagsDyingToImprisoned();
    void fn_120_7890(s32);
    void fn_120_8480(s16 angle, s16 step);
    void fn_120_9C90(f32 speed);
    bool fn_120_87D0();
    bool fn_120_8860();
    void fn_120_97B0(s32, f32);
    void resetTurn();             // fn_120_9BB0
    void fn_120_9BD0(f32 speed);
    void fn_120_9C20();
    void fn_120_9D80(f32, f32);
    void fn_120_9E70();
    bool fn_120_B2E0();
    bool fn_120_A510();
    void fn_120_7B00(s32);
    void fn_120_B570();
    bool fn_120_B6D0();
    void fn_120_B820(s32, s32 storyflag);
    void fn_120_CFA0();
    void fn_120_D5F0(s32);
    void fn_120_D720();
    // Hooks the B_BIGBOSS states call into (init / finalize of the shared walk, turn, ... behaviour)
    void finalizeWalk();       // fn_120_9C10
    void finalizeTurn();       // fn_120_9D70
    void finalizeAttack();     // fn_120_9EC0
    void finalizeStun();       // fn_120_B250
    void initImpaAdvice();     // fn_120_B260
    void finalizeImpaAdvice(); // fn_120_B560
    void initStoneWait();      // fn_120_B790
    void finalizeStoneWait();  // fn_120_CF90
    void finalizeSwordGameWait(); // fn_120_D240
    void fn_120_9EE0();
    void fn_120_D2F0();
    void fn_120_D360();
    void fn_120_D750();
    bool fn_120_D210();
    void fn_120_7480();
    void fn_120_7E30();
    void fn_120_7F90();
    void fn_120_8100(f32);
    void fn_120_8D10();
    void fn_120_D480();
    void fn_120_D7F0();

protected:
    friend class dBigBossMdlBase_c;

    /* 0x0378 */ dBigBossMdlBase_c *mpMdl; // Guess
    /* 0x037C */ dBigBossPath_c mPath;
    /* 0x03C4 */ dShadowCircle_c mShadow0;
    /* 0x03CC */ dShadowCircle_c mShadow1;
    /* 0x03D4 */ dShadowCircle_c mShadow2;
    /* 0x03DC */ dScnCallback_c mScnCallback0;
    /* 0x03E8 */ dScnCallback_c mScnCallback1;
    /* 0x03F4 */ dColliderLinkedList mColliderList;
    /* 0x0400 */ dBigBossCounter_c mCounter0;
    /* 0x0414 */ dBigBossCounter_c mCounter1;
    /* 0x0428 */ dBgW mBgW;
    /* 0x0638 */ ActorEventRelated mEvent;
    /* 0x0688 */ dBigBossHitPart_c mHitParts[9]; // one per mCps0 hurtbox
    /* 0x06F4 */ dCcD_Cps mCps0[9];
    /* 0x13E4 */ dCcD_Cps mCps1[3];
    /* 0x1834 */ dCcD_Cps mCps2[2];
    /* 0x1B14 */ dCcD_Sph mSph0[3];
    /* 0x1F04 */ dCcD_Cps mCps3[8];
    /* 0x2A84 */ dCcD_Cps mCps4[2];
    /* 0x2D64 */ dCcD_Sph mSph1[2];
    /* 0x3004 */ dCcD_Sph mSph2;
    /* 0x3154 */ dBgS_ObjAcch mAcch;
    /* 0x3504 */ dEmitter_c mEmitters[4];
    /* 0x35D4 */ dEmitter_c mEmitter;
    /* 0x3608 */ mMtx_c mStoneMtx; // world matrix of the stone node
    /* 0x3638 */ mVec3_c mAcchPos;
    /* 0x3644 */ mVec3_c mAcchOldPos;
    /* 0x3650 */ u8 _0x3650[0x3668 - 0x3650];
    /* 0x3668 */ mVec3_c field_0x3668[2];
    /* 0x3680 */ mVec3_c mPathEnd; // last point of the path
    /* 0x368C */ u8 _0x368C[0x36A4 - 0x368C];
    /* 0x36A4 */ mVec3_c field_0x36A4; // point in front of the boss, on the ground
    /* 0x36B0 */ mVec3_c field_0x36B0;
    /* 0x36BC */ u8 _0x36BC[0x36E0 - 0x36BC];
    /* 0x36E0 */ mVec3_c mLinkPos; // Link's position, recorded each frame of some states
    /* 0x36EC */ u8 _0x36EC[0x36F8 - 0x36EC];
    /* 0x36F8 */ s16 mTargetAngleY;
    /* 0x36FA */ s16 field_0x36FA; // spin angle of the stone while it is carried away
    /* 0x36FC */ s16 field_0x36FC;
    /* 0x36FE */ s16 field_0x36FE;
    /* 0x3700 */ s16 mFootTiltL; // copied to the model's field_0x1368
    /* 0x3702 */ s16 mFootTiltR; // copied to the model's field_0x136A
    /* 0x3704 */ mAng field_0x3704;
    /* 0x3706 */ s16 mStunAngleX; // pitch the stunned boss lies at
    /* 0x3708 */ s16 field_0x3708;
    /* 0x370A */ s16 field_0x370A;
    /* 0x370C */ f32 field_0x370C;
    /* 0x3710 */ f32 field_0x3710;
    /* 0x3714 */ f32 field_0x3714;
    /* 0x3718 */ f32 field_0x3718; // ground height for the left foot? (used by the model update)
    /* 0x371C */ f32 field_0x371C; // same, right foot
    /* 0x3720 */ f32 field_0x3720;
    /* 0x3724 */ u16 mTimer;
    /* 0x3726 */ s16 field_0x3726;
    /* 0x3728 */ u8 _0x3728[0x372A - 0x3728];
    /* 0x372A */ u16 field_0x372A;
    /* 0x372C */ s16 mTurnStep;
    /* 0x372E */ s16 field_0x372E;
    /* 0x3730 */ s16 field_0x3730; // > 0 while some toes are still intact?
    /* 0x3732 */ u8 _0x3732[0x373C - 0x3732];
    /* 0x373C */ mVec3_c mCamTarget; // event camera
    /* 0x3748 */ mVec3_c mCamEye;
    /* 0x3754 */ mVec3_c field_0x3754;
    /* 0x3760 */ mVec3_c field_0x3760;
    /* 0x376C */ u8 _0x376C[0x3784 - 0x376C];
    /* 0x3784 */ mVec3_c field_0x3784; // lip position when the camera follows the roar
    /* 0x3790 */ u8 _0x3790[0x3792 - 0x3790];
    /* 0x3792 */ mAng mCamEyeAngle; // event camera: eye angle around the target
    /* 0x3794 */ u8 _0x3794[0x379C - 0x3794];
    /* 0x379C */ f32 mCamFovy;
    /* 0x37A0 */ f32 field_0x37A0;
    /* 0x37A4 */ u8 _0x37A4[0x37A8 - 0x37A4];
    /* 0x37A8 */ f32 field_0x37A8;
    /* 0x37AC */ f32 field_0x37AC;
    /* 0x37B0 */ f32 field_0x37B0;
    /* 0x37B4 */ f32 field_0x37B4;
    /* 0x37B8 */ u8 _0x37B8[0x37CC - 0x37B8];
    /* 0x37CC */ dAcRef_c<dAcBase_c> mRef0;
    /* 0x37D8 */ dAcRef_c<dAcBase_c> mRef1;
    /* 0x37E4 */ dAcRef_c<dAcBase_c> mRef2;
    /* 0x37F0 */ dAcRef_c<dAcNpcOim_c> mImpa;
    /* 0x37FC */ dAcRef_c<dAcOgroundCover_c> mGroundCover;
    /* 0x3808 */ dAcRef_c<dAcBase_c> mRefs[2];
    /* 0x3820 */ s16 field_0x3820;
    /* 0x3822 */ s16 field_0x3822;
    /* 0x3824 */ s16 field_0x3824; // counts down to 0
    /* 0x3826 */ u8 _0x3826[0x3827 - 0x3826];
    /* 0x3827 */ u8 field_0x3827;
    /* 0x3828 */ u8 field_0x3828;
    /* 0x3829 */ u8 _0x3829[0x382B - 0x3829];
    /* 0x382B */ u8 field_0x382B;
    /* 0x382C */ u8 field_0x382C;
    /* 0x382D */ u8 _0x382D[0x382E - 0x382D];
    /* 0x382E */ u8 field_0x382E;
    /* 0x382F */ u8 field_0x382F;
    /* 0x3830 */ u8 field_0x3830;
    /* 0x3831 */ u8 field_0x3831; // skip the head-recover event
    /* 0x3832 */ u8 field_0x3832;
    /* 0x3833 */ u8 field_0x3833;
    /* 0x3834 */ u8 _0x3834[0x3837 - 0x3834];
    /* 0x3837 */ u8 field_0x3837;
    /* 0x3838 */ u8 _0x3838[0x3839 - 0x3838];
    /* 0x3839 */ u8 field_0x3839; // story flag 0x83 was set at creation
    /* 0x383A */ u8 _0x383A[0x383B - 0x383A];
    /* 0x383B */ u8 field_0x383B;
    /* 0x383C */ u8 field_0x383C;
    /* 0x383D */ u8 field_0x383D;
    /* 0x383E */ u8 _0x383E[0x3840 - 0x383E];
    /* 0x3840 */ dFlowMgr_c mFlowMgr;
};

#endif
