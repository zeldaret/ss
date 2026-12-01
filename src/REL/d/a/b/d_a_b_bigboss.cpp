#include "d/a/b/d_a_b_bigboss.h"

// Zero-initialized statics are placed in .data in this file
#pragma explicit_zero_data on

#include "d/col/cc/d_cc_s.h"
#include "d/d_rumble.h"
#include "d/a/d_a_player.h"
#include "toBeSorted/d_emitter.h"
#include "toBeSorted/event_manager.h"
#include "s/s_Math.h"
#include "c/c_lib.h"
#include "d/flag/storyflag_manager.h"
#include "d/flag/sceneflag_manager.h"
#include "d/d_base.h"
#include "d/col/bg/d_bg_s_gnd_chk.h"
#include "f/f_manager.h"
#include "d/a/npc/d_a_npc_old_impa.h"
#include "toBeSorted/event.h"
#include "toBeSorted/d_camera_game.h"
#include "d/d_camera.h"
#include "d/d_sc_game.h"
#include "d/snd/d_snd_bgm_mgr.h"
#include "d/col/bg/d_bg_s_lin_chk.h"
#include "d/d_stage_mgr.h"
#include "d/lyt/meter/d_lyt_meter.h"
#include "d/lyt/d_lyt_boss_caption.h"
#include "d/a/obj/d_a_obj_ground_cover.h"
#include "toBeSorted/d_flow_mgr.h"

extern "C" dAcBase_c *getCurrentEventActorBasedOnGroup(s32 group);

// Table handed to dBigBossSubMdl_c::create (layout and meaning unknown)
static const u32 sSubMdlTable0[86] = {
    0x00000204, 0x00000200, 0x00000204, 0x00000200, 0x00000200, 0x00000400, 0x00000005, 0x00000005,
    0x00000005, 0x00000005, 0x00000004, 0x00000301, 0x00000200, 0x00000204, 0x00000204, 0x00000200,
    0x00000200, 0x00000400, 0x00000005, 0x00000005, 0x00000005, 0x00000005, 0x00000004, 0x00000301,
    0x00000200, 0x00000204, 0x00000204, 0x00000200, 0x00000200, 0x00000400, 0x00000005, 0x00000005,
    0x00000005, 0x00000005, 0x00000004, 0x00000301, 0x00000200, 0x00000204, 0x00000204, 0x00000200,
    0x00000200, 0x00000400, 0x00000005, 0x00000005, 0x00000005, 0x00000005, 0x00010301, 0x01000300,
    0x02020100, 0x00000101, 0x00000204, 0x00000204, 0x00000200, 0x00000200, 0x00000400, 0x00000005,
    0x00000005, 0x00000005, 0x00000005, 0x00000004, 0x00000301, 0x00000005, 0x00010301, 0x01000300,
    0x02020100, 0x00000101, 0x00000204, 0x00000204, 0x00000200, 0x00000200, 0x00000400, 0x00000005,
    0x00000005, 0x00000005, 0x00000005, 0x00000004, 0x00000301, 0x00000200, 0x00000200, 0x00000400,
    0x00000005, 0x00000005, 0x00000005, 0x00000005, 0x00000005, 0x00000005,
};

// Second table handed to dBigBossSubMdl_c::create. Starts with a list of nodes;
// the rest is mostly floats but its layout is unknown.
struct SubMdlTable1_c {
    u8 mNodes[8];
    union {
        u32 mData[172];
        f32 mParams[172];
    };
};

static const SubMdlTable1_c sSubMdlTable1 = {
    {0x21, 0x04, 0x2C, 0x08, 0x15, 0x30, 0x40, 0x00},
    {
        0x44FA0000, 0x43FA0000, 0x44110000, 0x42A00000, 0x00000000, 0x44138000, 0x00000000, 0xC1C80000,
        0x00000000, 0x442F0000, 0x42480000, 0x41F00000, 0x00000000, 0x43960000, 0x00000000, 0x42200000,
        0x40200000, 0x43D20000, 0x00000000, 0x42200000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x42200000, 0x00000000, 0x00000000, 0x42200000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x43960000, 0x00000000, 0x42B40000, 0x00000000, 0x00000000, 0x42B40000, 0x00000000,
        0x439B0000, 0x42C80000, 0xC2960000, 0x00000000, 0x42C80000, 0xC2960000, 0x00000000, 0x41200000,
        0x00000000, 0x40000000, 0x41200000, 0x00000000, 0xC0000000, 0x00000000, 0xC0D00000, 0x40200000,
        0x00000000, 0xC0D00000, 0xC0200000, 0x00000000, 0x40C00000, 0x40200000, 0x00000000, 0x40E00000,
        0xC0200000, 0x40000000, 0x3F800000, 0xC0400000, 0x00000000, 0x3F800000, 0xC0400000, 0x00000000,
        0xBF800000, 0x40200000, 0x00000000, 0x40400000, 0xC0200000, 0x40400000, 0x40C00000, 0x40200000,
        0x00000000, 0x40E00000, 0xC0200000, 0x43200000, 0x42FA0000, 0x43960000, 0x44098000, 0x432F0000,
        0x0000000F, 0x0000000F, 0x43960000, 0x441B0000, 0x42700000, 0xC2FA0000, 0x00000000, 0x42700000,
        0xC2FA0000, 0x00000000, 0x43DA8000, 0x43DA8000, 0x44480000, 0x43DA8000, 0x43520000, 0x43740000,
        0x43740000, 0x44160000, 0x44048000, 0x42C80000, 0x00000000, 0x443B8000, 0x00000000, 0xC1C80000,
        0x00000000, 0x445E8000, 0x430C0000, 0x41F00000, 0x00000000, 0x43F50000, 0x4421FDE3, 0x42A49206,
        0x00000000, 0x430C0000, 0xC329EC08, 0x00000000, 0x44458000, 0x42200000, 0x00000000, 0x00000000,
        0x4447F333, 0x41F00000, 0x00000000, 0x41F00000, 0x42A00000, 0x432F0000, 0x00000960, 0x0138012C,
        0x003C0000, 0x42200000, 0x42480000, 0x3FC00000, 0x44629000, 0x449C4000, 0x4441C000, 0x42FA0000,
        0x441C4000, 0x4516C000, 0x42700000, 0x43FA0000, 0x443B8000, 0x44A0F000, 0x4504D000, 0x00000000,
        0x00000000, 0x44278000, 0x43E50000, 0x44278000, 0x44160000, 0x00000014, 0x0000012C, 0x000001C2,
        0x00000014, 0x44160000, 0x0000001E, 0x42A00000, 0x420C0000, 0x00000348, 0x00000348, 0x00000001,
        0x447A0000, 0x43AF0000, 0x44834000, 0x43960000,
    },
};

// Tuning values stored in the second table (read directly by the actor code)
static inline f32 getTableParam(int idx) {
    return ((const f32 *)sSubMdlTable1.mData)[idx];
}

static const char *sNodeNames[] = {
    "nw4r_root",
    "BigBossA_arm",
    "BigBossA_tail",
    "center",
    "backbone",
    "arm_L01",
    "arm_L02",
    "arm_L03",
    "hand_L",
    "finger_L01",
    "finger_L02",
    "finger_L03",
    "finger_L04",
    "finger_L05",
    "finger_L06",
    "finger_L07",
    "finger_L08",
    "finger_L09",
    "arm_R01",
    "arm_R02",
    "arm_R03",
    "hand_R",
    "finger_R01",
    "finger_R02",
    "finger_R03",
    "finger_R04",
    "finger_R05",
    "finger_R06",
    "finger_R07",
    "finger_R08",
    "finger_R09",
    "breast",
    "hair_03",
    "head",
    "hair_01",
    "hair_02",
    "jaw",
    "lip02",
    "mouth_02",
    "throat",
    "lip01",
    "mouth_01",
    "stoneB",
    "stoneA",
    "waist",
    "hair_04",
    "leg_L01",
    "leg_L02",
    "ankle_L",
    "tiptoe_L",
    "toe_L01",
    "toe_L02",
    "toe_L03",
    "toe_L04",
    "toe_L05",
    "toe_L06",
    "toe_L07",
    "toe_L08",
    "toe_L09",
    "toe_L10",
    "toe_L11",
    "toe_L12",
    "leg_R01",
    "leg_R02",
    "ankle_R",
    "tiptoe_R",
    "toe_R01",
    "toe_R02",
    "toe_R03",
    "toe_R04",
    "toe_R05",
    "toe_R06",
    "toe_R07",
    "toe_R08",
    "toe_R09",
    "toe_R10",
    "toe_R11",
    "toe_R12",
    "tail_01",
    "hair_05",
    "tail_02",
    "hair_06",
    "tail_03",
    "hair_07",
    "tail_04",
    "hair_08",
};

static dCcD_SrcCps sCcSrcLinkedCps = {
    {{0x400, 0x22003E, {0, 0, 0x0}, 4, 0, 0, 0, 0, 0},
     {0xFEB77DFD, 0x303, {0, 2, 0x407}, 0, 0},
     {0xE5}},
    {2000.0f},
};

static dCcD_SrcSph sCcSrcSph0 = {
    {{0x0, 0x0, {0, 0, 0x0}, 0, 0, 0, 0, 0, 0},
     {0xFEB77DFF, 0x0, {0, 2, 0x407}, 0, 0},
     {0x1}},
    {2000.0f},
};

static dCcD_SrcCps sCcSrcCps3 = {
    {{0x0, 0x0, {0, 0, 0x0}, 0, 0, 0, 0, 0, 0},
     {0xFEB77DFF, 0x0, {0, 2, 0x407}, 0, 0},
     {0x1}},
    {2000.0f},
};

static dCcD_SrcCps sCcSrcCps0 = {
    {{0x0, 0x0, {0, 0, 0x0}, 0, 0, 0, 0, 0, 0},
     {0xFEB77DFF, 0x303, {0, 0, 0x407}, 0, 0},
     {0xE5}},
    {2000.0f},
};

static dCcD_SrcCps sCcSrcCps1 = {
    {{0x0, 0x0, {0, 0, 0x0}, 0, 0, 0, 0, 0, 0},
     {0xFEB77DFF, 0x0, {0, 0, 0x407}, 0, 0},
     {0x4489}},
    {2000.0f},
};

static dCcD_SrcSph sCcSrcLinkedSph = {
    {{0x400, 0x22003E, {0, 0, 0x0}, 4, 0, 0, 0, 0, 0},
     {0xFEB77DFD, 0x303, {0, 2, 0x407}, 0, 0},
     {0xE5}},
    {500.0f},
};

static dCcD_SrcCyl sCcSrcCyl0 = {
    {{0x400, 0x21003F, {0, 0, 0x0}, 4, 0, 0, 0, 0, 0},
     {0x0, 0x0, {0, 0, 0x407}, 0, 0},
     {0x0}},
    {1000.0f, 200.0f},
};

static dCcD_SrcCps sCcSrcCps2 = {
    {{0x80, 0x11, {0, 0, 0x0}, 0, 0, 0, 0, 0, 0},
     {0x0, 0x0, {0, 0, 0x407}, 0, 0},
     {0x0}},
    {1000.0f},
};

static dCcD_SrcCps sCcSrcCps5 = {
    {{0x400, 0x1000D, {0, 0, 0x0}, 4, 0, 0, 0, 0, 0},
     {0x0, 0x0, {0, 0, 0x407}, 0, 0},
     {0x0}},
    {1000.0f},
};

static dCcD_SrcSph sCcSrcSph1 = {
    {{0x0, 0x0, {0, 0, 0x0}, 0, 0, 0, 0, 0, 0},
     {0xFEB77DFF, 0x0, {0, 2, 0x407}, 0, 0},
     {0x25}},
    {800.0f},
};


SPECIAL_ACTOR_PROFILE(B_BIGBOSS, dAcBBigBoss_c, fProfile::B_BIGBOSS, 0xA0, 0, 0);

// Hit points of the nine mCps0 hurtboxes (initialised at load time, since sConst3 lives in the base REL)
static const s16 sHitPartHp[9] = {dBigBossMdlBase_c::sConst3, 12, 12, 12, 12, 12, 12, 12, 12};

STATE_DEFINE(dAcBBigBoss_c, AppearWait);
STATE_DEFINE(dAcBBigBoss_c, AppearDemo);
STATE_DEFINE(dAcBBigBoss_c, Wait);
STATE_DEFINE(dAcBBigBoss_c, Walk);
STATE_DEFINE(dAcBBigBoss_c, Reach);
STATE_DEFINE(dAcBBigBoss_c, Turn);
STATE_DEFINE(dAcBBigBoss_c, ImpaAdvice);
STATE_DEFINE(dAcBBigBoss_c, ShakeHead);
STATE_DEFINE(dAcBBigBoss_c, HeadDamage);
STATE_DEFINE(dAcBBigBoss_c, HeadDamageThrow);
STATE_DEFINE(dAcBBigBoss_c, HeadPain);
STATE_DEFINE(dAcBBigBoss_c, StunPain);
STATE_DEFINE(dAcBBigBoss_c, HeadRecover);
STATE_DEFINE(dAcBBigBoss_c, Attack);
STATE_DEFINE(dAcBBigBoss_c, FrontFall);
STATE_DEFINE(dAcBBigBoss_c, Rush);
STATE_DEFINE(dAcBBigBoss_c, Rise);
STATE_DEFINE(dAcBBigBoss_c, Tied);
STATE_DEFINE(dAcBBigBoss_c, LevelUp);
STATE_DEFINE(dAcBBigBoss_c, FootBroken);
STATE_DEFINE(dAcBBigBoss_c, FootRecover);
STATE_DEFINE(dAcBBigBoss_c, Stun);
STATE_DEFINE(dAcBBigBoss_c, StunWait);
STATE_DEFINE(dAcBBigBoss_c, StunRecover);
STATE_DEFINE(dAcBBigBoss_c, StunDamage);
STATE_DEFINE(dAcBBigBoss_c, StunFrontFall);
STATE_DEFINE(dAcBBigBoss_c, Evacuation);
STATE_DEFINE(dAcBBigBoss_c, StoneWait);
STATE_DEFINE(dAcBBigBoss_c, SwordGameWait);
STATE_DEFINE(dAcBBigBoss_c, SwordGameEnd);

// fn_121_BE60 (an out-of-line copy is emitted for actorExecute)
inline void addPolarXZ(mVec3_c &v, const mAng &ang, f32 dist) {
    v.x += dist * ang.sin();
    v.z += dist * ang.cos();
}

static inline f32 getDistance(const mVec3_c &a, const mVec3_c &b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 z = a.z - b.z;
    return EGG::Math<f32>::sqrt(x * x + y * y + z * z);
}

// fn_121_B20: rumble for a stomp, weaker the further away the player is
const dRumbleEntry_c &getStompRumble(u16 anm, f32 dist) {
    switch (anm) {
        case 0x17: return dRumble_c::sRumblePreset5;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (dist < 6000.0f) {
                return dRumble_c::sRumblePreset5;
            } else if (dist < 9000.0f) {
                return dRumble_c::sRumblePreset4;
            } else if (dist < 13000.0f) {
                return dRumble_c::sRumblePreset3;
            } else if (dist < 18000.0f) {
                return dRumble_c::sRumblePreset2;
            } else if (dist < 24000.0f) {
                return dRumble_c::sRumblePreset1;
            } else {
                return dRumble_c::sRumblePreset0;
            }
        case 0xC: return dRumble_c::sRumblePreset7;
        case 0x11:
            if (dist < 8000.0f) {
                return dRumble_c::sRumblePreset7;
            } else if (dist < 12000.0f) {
                return dRumble_c::sRumblePreset6;
            } else if (dist < 16000.0f) {
                return dRumble_c::sRumblePreset5;
            } else if (dist < 20000.0f) {
                return dRumble_c::sRumblePreset4;
            } else if (dist < 28000.0f) {
                return dRumble_c::sRumblePreset3;
            } else if (dist < 34000.0f) {
                return dRumble_c::sRumblePreset2;
            } else if (dist < 44000.0f) {
                return dRumble_c::sRumblePreset1;
            } else {
                return dRumble_c::sRumblePreset0;
            }
        default: return dRumble_c::sRumblePreset0;
    }
}

// fn_121_CB0: the second rumble of a stomp
const dRumbleEntry_c &getStompRumble2(u16 anm, f32 dist) {
    switch (anm) {
        case 0x17: return dRumble_c::sRumblePreset2;
        case 1:
        case 3:
        case 4:
        case 5:
            if (dist < 6000.0f) {
                return dRumble_c::sRumblePreset2;
            } else if (dist < 9000.0f) {
                return dRumble_c::sRumblePreset1;
            } else {
                return dRumble_c::sRumblePreset0;
            }
        case 2:
        case 6:
        case 7:
            if (dist < 6000.0f) {
                return dRumble_c::sRumblePreset3;
            } else if (dist < 9000.0f) {
                return dRumble_c::sRumblePreset2;
            } else if (dist < 13000.0f) {
                return dRumble_c::sRumblePreset1;
            } else {
                return dRumble_c::sRumblePreset0;
            }
        case 0xC: return dRumble_c::sRumblePreset7;
        case 0x11:
            if (dist < 8000.0f) {
                return dRumble_c::sRumblePreset7;
            } else if (dist < 12000.0f) {
                return dRumble_c::sRumblePreset6;
            } else if (dist < 16000.0f) {
                return dRumble_c::sRumblePreset5;
            } else if (dist < 20000.0f) {
                return dRumble_c::sRumblePreset4;
            } else if (dist < 28000.0f) {
                return dRumble_c::sRumblePreset3;
            } else if (dist < 34000.0f) {
                return dRumble_c::sRumblePreset2;
            } else if (dist < 44000.0f) {
                return dRumble_c::sRumblePreset1;
            } else {
                return dRumble_c::sRumblePreset0;
            }
        default: return dRumble_c::sRumblePreset0;
    }
}

// fn_121_E40: hurtboxes 1..8 sit on the eight toes
int hitPartToToe(s16 part) {
    int toe = part - 1;
    if ((u16)toe > 7) {
        return -1;
    }
    return toe;
}

dAcBBigBoss_c::mdl_c::mdl_c(dAcBase_c *owner) : dBigBossMdlBase_c(owner) {}

dAcBBigBoss_c::mdl_c::~mdl_c() {}

bool dAcBBigBoss_c::mdl_c::checkField_0x1364() const {
    return field_0x1364 == -2;
}

f32 dAcBBigBoss_c::mdl_c::vt_0x38(s16 anm) {
    switch (anm) {
        case 1:  return 80.0f;
        case 2:  return 119.0f;
        case 3:  return 76.0f;
        case 4:  return 56.0f;
        case 5:  return 142.0f;
        case 6:  return 18.0f;
        case 8:  return 1.0f;
        default: return -1.0f;
    }
}

f32 dAcBBigBoss_c::mdl_c::vt_0x30(s16 anm) {
    switch (anm) {
        case 1:  return 1.0f;
        case 2:  return 1.0f;
        case 3:  return 114.0f;
        case 4:  return 140.0f;
        case 5:  return 26.0f;
        case 6:  return 144.0f;
        case 8:  return 23.0f;
        default: return -1.0f;
    }
}

f32 dAcBBigBoss_c::mdl_c::vt_0x3C(s16 anm) {
    switch (anm) {
        case 1:  return 17.0f;
        case 2:  return 29.0f;
        case 3:  return 17.0f;
        case 4:  return 142.0f;
        case 5:  return 56.0f;
        case 7:  return 18.0f;
        case 9:  return 1.0f;
        default: return -1.0f;
    }
}

f32 dAcBBigBoss_c::mdl_c::vt_0x34(s16 anm) {
    switch (anm) {
        case 1:  return 62.0f;
        case 2:  return 92.0f;
        case 3:  return 55.0f;
        case 4:  return 27.0f;
        case 5:  return 140.0f;
        case 7:  return 144.0f;
        case 9:  return 23.0f;
        default: return -1.0f;
    }
}

f32 dAcBBigBoss_c::mdl_c::vt_0x20() {
    return vt_0x30(mAnmId[1]);
}

f32 dAcBBigBoss_c::mdl_c::vt_0x24() {
    return vt_0x34(mAnmId[1]);
}

f32 dAcBBigBoss_c::mdl_c::vt_0x28() {
    return vt_0x38(mAnmId[1]);
}

f32 dAcBBigBoss_c::mdl_c::vt_0x2C() {
    return vt_0x3C(mAnmId[1]);
}

u32 dAcBBigBoss_c::mdl_c::getNodeID(s16 id) {
    nw4r::g3d::ResNode node = mMdl.getResMdl().GetResNode(sNodeNames[id]);
    return node.GetID();
}

// TODO: target keeps a separate flag for the inlined isAnmStopped() result
bool dAcBBigBoss_c::mdl_c::vt_0x6C() {
    return mAnmId[0] == 12 && isAnmStopped();
}

bool dAcBBigBoss_c::mdl_c::isAnm1InSet() const {
    switch (mAnmId[1]) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 14:
        case 16:
        case 19:
        case 20:
        case 21:
        case 24:
        case 25: return true;
        default: return false;
    }
}

void dAcBBigBoss_c::mdl_c::vt_0x58(mVec3_c *pOut) {
    switch (mAnmId[1]) {
        case 1:
        case 2:  pOut->set(-1053.2346f, 0.0f, 408.031f); break;
        case 3:  pOut->set(-870.72455f, 0.0f, 405.5785f); break;
        case 4:  pOut->set(-870.4352f, 0.0f, 423.62515f); break;
        case 5:  pOut->set(-872.8801f, 0.0f, 410.69025f); break;
        case 7:  pOut->set(-903.7939f, 0.0f, 0.213135f); break;
        default: pOut->set(0.0f, 0.0f, 0.0f); break;
    }
}

void dAcBBigBoss_c::mdl_c::vt_0x54(mVec3_c *pOut) {
    switch (mAnmId[1]) {
        case 1:
        case 2:
        case 3:  pOut->set(1053.6011f, 0.0f, 425.35013f); break;
        case 4:  pOut->set(873.01843f, 0.0f, 410.85126f); break;
        case 5:  pOut->set(874.49805f, 0.0f, 518.67804f); break;
        case 6:  pOut->set(903.7189f, 0.0f, 0.217651f); break;
        default: pOut->set(0.0f, 0.0f, 0.0f); break;
    }
}

void dAcBBigBoss_c::mdl_c::getNodeMtx(s32 id, mMtx_c *pMtx) {
    mMdl.getNodeWorldMtx(getNodeID(id), *pMtx);
}

bool dAcBBigBoss_c::mdl_c::create(void *pResFile, mAllocator_c *alloc) {
    return dBigBossMdlBase_c::create(
        pResFile, "BigBossA", "WhiteStone", "Wait", sSubMdlTable0, &sSubMdlTable1, NODE_CENTER, NODE_BACKBONE,
        NODE_WAIST, NODE_STONEA, alloc
    );
}

dAcBBigBoss_c::HairCallback_c &dAcBBigBoss_c::mdl_c::getHairCallback() {
    static HairCallback_c sCallback;
    return sCallback;
}

// TODO
void dAcBBigBoss_c::HairCallback_c::timingA(u32, nw4r::g3d::ChrAnmResult *, nw4r::g3d::ResMdl) {}

// TODO
void dAcBBigBoss_c::HairCallback_c::timingB(u32, nw4r::g3d::WorldMtxManip *, nw4r::g3d::ResMdl) {}

void dAcBBigBoss_c::mdl_c::vt_0x48(s32 slot, s32 anm) {
    dAcBBigBoss_c *pOwner = static_cast<dAcBBigBoss_c *>(mOwner.get());
    if (pOwner == nullptr) {
        return;
    }
    pOwner->fn_121_91B0();
    if (slot == 0) {
        if ((anm >= 12 && anm <= 19) || (anm >= 21 && anm <= 23) || anm == 26) {
            getHairCallback().setField_0x68(true);
        } else {
            getHairCallback().setField_0x68(false);
        }
    }
    if (slot == 1) {
        if (anm == 4) {
            field_0x136D = true;
            field_0x136E = false;
        } else if (anm == 5) {
            field_0x136D = false;
            field_0x136E = true;
        } else if (anm == 9) {
            field_0x136D = true;
            field_0x136E = false;
        } else if (anm == 8) {
            field_0x136D = false;
            field_0x136E = true;
        } else if (anm == 7) {
            field_0x136D = true;
            field_0x136E = false;
        } else if (anm == 6) {
            field_0x136D = false;
            field_0x136E = true;
        }
    }
    if (slot != 1) {
        if (getAnmId(1) == 6) {
            return;
        }
        if (getAnmId(1) == 7) {
            return;
        }
    }
    if (hasAnmClr(anm)) {
        setAnmClr(mpAnmNames[anm]);
        mAnmMatClr0.setRate(1.0f, 0);
        mAnmMatClrId = 7;
        return;
    }
    if (slot == 1) {
        switch (anm) {
            case 6:
            case 7:
                playAnmClr(3);
                mAnmMatClr0.setRate((1.0f / 128.0f) * sConst119, 0);
                mAnmMatClr0.play();
                break;
            case 12: break;
            default:
                playAnmClr(0);
                mAnmMatClr0.setRate(1.0f, 0);
                break;
        }
    } else {
        switch (anm) {
            case 12:
                if (mAnmMatClrId == 3) {
                    mAnmMatClr0.setRate(-1.0f, 0);
                } else if (mAnmMatClrId != 5) {
                    playAnmClr(0);
                    mAnmMatClr0.setRate(1.0f, 0);
                }
                break;
            case 15:
                playAnmClr(1);
                mAnmMatClr0.setRate(1.0f, 0);
                break;
            case 26:
                playAnmClr(1);
                mAnmMatClr0.setRate(1.0f, 0);
                break;
            default:
                playAnmClr(0);
                mAnmMatClr0.setRate(1.0f, 0);
                break;
        }
    }
}

void dAcBBigBoss_c::mdl_c::vt_0x4C() {
    if (field_0x1364 == -2) {
        return;
    }
    dAcBBigBoss_c *pOwner = static_cast<dAcBBigBoss_c *>(mOwner.get());
    if (pOwner == nullptr) {
        return;
    }

    if (getAnmChr2(1)->getRate() > 0.0f) {
        f32 frame = getAnmChr2(1)->getFrame();
        switch (mAnmId[1]) {
            case 6:
                if (frame < 160.0f && mAnmMatClr0.checkFrame(sConst119 - 1.0f, 0)) {
                    mAnmMatClr0.setRate(0.0f, 0);
                }
                if (getAnmChr2(1)->checkFrame(160.0f)) {
                    playAnmClr(5);
                    mAnmMatClr0.setRate(sConst92 / 71.0f, 0);
                }
                break;
            case 7:
                if (frame < 160.0f && mAnmMatClr0.checkFrame(sConst119 - 1.0f, 0)) {
                    mAnmMatClr0.setRate(0.0f, 0);
                }
                if (getAnmChr2(1)->checkFrame(160.0f)) {
                    playAnmClr(5);
                    mAnmMatClr0.setRate(sConst92 / 71.0f, 0);
                }
                break;
        }
    }

    if (getAnmChr2(0)->getRate() >= 0.0f) {
        f32 frame = getAnmChr2(0)->getFrame();
        switch (mAnmId[0]) {
            case 12:
                if ((mAnmMatClrId == 3 && mAnmMatClr0.checkFrame(0.0f, 0)) ||
                    (mAnmMatClrId == 5 && mAnmMatClr0.checkFrame(sConst92 - 1.0f, 0))) {
                    playAnmClr(0);
                    mAnmMatClr0.setRate(1.0f, 0);
                }
                break;
            case 13:
            case 15: pOwner->fn_121_9240(0); break;
            case 17: break;
            case 26:
                if (getAnmChr2(0)->checkFrame(130.0f)) {
                    playAnmClr(3);
                    mAnmMatClr0.play();
                    mAnmMatClr0.setRate(sConst119 / 93.0f, 0);
                }
                break;
            case 22:
                if (frame > 510.0f) {
                    mAnmTexSrt.setRate((571.0f - frame) / 61.0f, 0);
                }
                break;
            default: pOwner->fn_121_9240(0); break;
        }
    }
}

void dAcBBigBoss_c::mdl_c::vt_0x5C(dAcBBigbossbase_c *pOwner) {
    if (field_0x1364 == -2) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        mToes[i].update();
    }
    mToes[0].setRotation(pOwner->mRotation);
    mToes[1].setRotation(pOwner->mRotation);
    mToes[2].setRotation(pOwner->mRotation);
    mToes[3].setRotation(pOwner->mRotation);
    mToes[4].setRotation(pOwner->mRotation);
    mToes[5].setRotation(pOwner->mRotation);
    mToes[6].setRotation(pOwner->mRotation);
    mToes[7].setRotation(pOwner->mRotation);

    mVec3_c pos;
    if (field_0x1374 > 0.0f) {
        mVec3_c delta = pOwner->mPosition - pOwner->mOldPosition;
        for (s32 node = NODE_TOE_L01; node <= NODE_TOE_L03; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[0].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_L04; node <= NODE_TOE_L06; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[1].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_L07; node <= NODE_TOE_L09; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[2].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_L10; node <= NODE_TOE_L12; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[3].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R01; node <= NODE_TOE_R03; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[4].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R04; node <= NODE_TOE_R06; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[5].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R07; node <= NODE_TOE_R09; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[6].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R10; node <= NODE_TOE_R12; node++) {
            getNodePos(node, &pos);
            pos += delta;
            mToes[7].setTargetPos(node, &pos);
        }
    } else {
        for (s32 node = NODE_TOE_L01; node <= NODE_TOE_L03; node++) {
            getNodePos(node, &pos);
            mToes[0].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_L04; node <= NODE_TOE_L06; node++) {
            getNodePos(node, &pos);
            mToes[1].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_L07; node <= NODE_TOE_L09; node++) {
            getNodePos(node, &pos);
            mToes[2].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_L10; node <= NODE_TOE_L12; node++) {
            getNodePos(node, &pos);
            mToes[3].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R01; node <= NODE_TOE_R03; node++) {
            getNodePos(node, &pos);
            mToes[4].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R04; node <= NODE_TOE_R06; node++) {
            getNodePos(node, &pos);
            mToes[5].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R07; node <= NODE_TOE_R09; node++) {
            getNodePos(node, &pos);
            mToes[6].setTargetPos(node, &pos);
        }
        for (s32 node = NODE_TOE_R10; node <= NODE_TOE_R12; node++) {
            getNodePos(node, &pos);
            mToes[7].setTargetPos(node, &pos);
        }
    }
    getHairCallback().setField_0x64(1);
}


// Foot tilt, stomp rumble and stomp effects
void dAcBBigBoss_c::mdl_c::vt_0x60(dAcBBigbossbase_c *pOwner) {
    if (field_0x1364 == -2) {
        return;
    }
    getHairCallback().setField_0x64(0);
    if (pOwner == nullptr) {
        return;
    }
    dAcBBigBoss_c *pBoss = static_cast<dAcBBigBoss_c *>(pOwner);

    if (!pBoss->isStunned() && !pBoss->isFalling() && !pBoss->mStateMgr.isState(StateID_Reach) &&
        !(pBoss->mStateMgr.isState(StateID_AppearDemo) && pBoss->field_0x788C < 9)) {
        s16 prevTiltL = field_0x1368;
        s16 prevTiltR = field_0x136A;
        mMtx_c mtxL;
        mMtx_c mtxR;
        mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_L), mtxL);
        mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_R), mtxR);
        mAng3_c angL;
        mAng3_c angR;
        mtxL.ZrotM(mAng(-field_0x1368));
        mtxL.toRot(angL);
        mtxR.ZrotM(mAng(-field_0x136A));
        mtxR.toRot(angR);

        mVec3_c posL;
        mVec3_c posR;
        getNodePos(NODE_TIPTOE_L, &posL);
        getNodePos(NODE_TIPTOE_R, &posR);

        mMtx_c toeMtxL;
        mMtx_c toeMtxR;
        mMtx_c trans;
        trans.transS(mVec3_c(270.0f, 0.0f, 0.0f));
        for (int i = 0; i < 12; i++) {
            toeMtxL(i) = mtxL(i);
        }
        for (int i = 0; i < 12; i++) {
            toeMtxR(i) = mtxR(i);
        }
        PSMTXConcat(toeMtxL, trans, toeMtxL);
        PSMTXConcat(toeMtxR, trans, toeMtxR);

        mVec3_c toeL;
        mVec3_c toeR;
        toeMtxL.getTranslation(toeL);
        toeMtxR.getTranslation(toeR);
        f32 toeYL = toeL.y;
        f32 toeYR = toeR.y;

        mVec3_c gndL = posL;
        getPathGroundHeight(gndL, &gndL.y);

        toeL.y += 800.0f;
        toeR.y += 800.0f;
        getPathGroundHeight(toeL, &toeL.y);
        mVec3_c upL(0.0f, 55.0f, 0.0f);
        mVec3_c upR(0.0f, 55.0f, 0.0f);
        getPathGroundHeight(toeR, &toeR.y);
        PSMTXMultVecSR(mtxL, upL, upL);
        PSMTXMultVecSR(mtxR, upR, upR);

        if (toeYL < toeL.y + upL.y) {
            toeL.y = toeL.y + upL.y;
            s32 slope = cM::atan2s(toeL.y - posL.y, toeL.absXZTo(posL));
            int tilt = (s16)(slope - angL.z) * 2 / 3;
            if (prevTiltL < (s16)tilt) {
                field_0x1368 = tilt;
            } else {
                sLib::chaseAngle(&field_0x1368, tilt, 0x5B);
            }
            if (field_0x1368 < 0) {
                static s32 sMinTiltL = 0;
                field_0x1368 = sMinTiltL;
            }
        } else {
            sLib::chaseAngle(&field_0x1368, 0, 0x5B);
        }

        if (toeYR < toeR.y + upR.y) {
            toeR.y = toeR.y + upR.y;
            s32 slope = cM::atan2s(toeR.y - posR.y, toeR.absXZTo(posR));
            int tilt = (s16)(slope - angR.z) * 2 / 3;
            if (prevTiltR < (s16)tilt) {
                field_0x136A = tilt;
            } else {
                sLib::chaseAngle(&field_0x136A, tilt, 0x5B);
            }
            if (field_0x136A < 0) {
                static s32 sMinTiltR = 0;
                field_0x136A = sMinTiltR;
            }
        } else {
            sLib::chaseAngle(&field_0x136A, 0, 0x5B);
        }
    } else {
        pOwner->updateFootTilt();
    }

    getHairCallback().field_0x22 = field_0x136A;
    getHairCallback().field_0x20 = field_0x1368;

    if (getAnmChr2(1)->getRate() > 0.0f) {
        f32 frame = getAnmChr2(1)->getFrame();
        switch (mAnmId[1]) {
            case 0x17:
                if (getAnmChr2(1)->checkFrame(79.0f)) {
                    dRumble_c::start(getStompRumble(mAnmId[1], 0.0f), 1);
                    dRumble_c::start(getStompRumble2(mAnmId[1], 0.0f), 0x10);
                    mVec3_c pos;
                    mVec3_c scale(1.0f, 1.0f, 1.0f);
                    mAng3_c rot(0, pOwner->mRotation.y, 0);
                    getNodePos(NODE_TIPTOE_R, &pos);
                    pos.y = 7600.0f;
                    dJEffManager_c::spawnEffect(
                        PARTICLE_RESOURCE_ID_MAPPING_636_, pos, &rot, &scale, nullptr, nullptr, 0, 0
                    );
                }
                break;
            case 1:
                if (getField_0x136F() || getField_0x1370()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (EventManager::isInEvent()) {
                        dist = 0.0f;
                    }
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (dist < 12000.0f) {
                        dRumble_c::start(getStompRumble2(mAnmId[1], dist), 0x10);
                    }
                    mVec3_c pos;
                    mVec3_c scale(1.0f, 1.0f, 1.0f);
                    mAng3_c ang;
                    if (getField_0x136F()) {
                        getNodePos(NODE_TIPTOE_L, &pos);
                        getGroundSlope(pos, pOwner->mRotation.y, &ang, &pos.y);
                    } else {
                        getNodePos(NODE_TIPTOE_R, &pos);
                        getGroundSlope(pos, pOwner->mRotation.y, &ang, &pos.y);
                    }
                    dJEffManager_c::spawnEffect(
                        PARTICLE_RESOURCE_ID_MAPPING_636_, pos, &ang, &scale, nullptr, nullptr, 0, 0
                    );
                }
                if (54.0f <= frame && frame <= 61.0f) {
                    pBoss->fn_121_B930(mAnmId[1], 1, frame);
                }
                if (116.0f <= frame) {
                    pBoss->fn_121_B930(mAnmId[1], 0, frame);
                }
                break;
            case 2:
                if (getField_0x136F() || getField_0x1370()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (EventManager::isInEvent()) {
                        dist = 0.0f;
                    }
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (dist < 18000.0f) {
                        dRumble_c::start(getStompRumble2(mAnmId[1], dist), 0x10);
                    }
                }
                if (getField_0x136F()) {
                    pBoss->fn_121_83E0(0, 0xF, 0, 300.0f, 620.0f);
                } else if (getField_0x1370()) {
                    pBoss->fn_121_83E0(1, 0xF, 0, 300.0f, 620.0f);
                }
                if (field_0x136D) {
                    mMtx_c mtx;
                    mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_R), mtx);
                    pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_634_, mtx, nullptr, nullptr);
                    pOwner->holdSourceSound(1, 0x8A6, 0);
                } else if (field_0x136E) {
                    mMtx_c mtx;
                    mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_L), mtx);
                    pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_634_, mtx, nullptr, nullptr);
                    pOwner->holdSourceSound(0, 0x8A6, 0);
                }
                if (84.0f <= frame && frame <= 91.0f) {
                    pBoss->fn_121_B930(mAnmId[1], 1, frame);
                }
                if (176.0f <= frame) {
                    pBoss->fn_121_B930(mAnmId[1], 0, frame);
                }
                break;
            case 3:
                if (pBoss->checkField_0x3820()) {
                    if (field_0x136D) {
                        mMtx_c mtx;
                        mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_R), mtx);
                        pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_634_, mtx, nullptr, nullptr);
                        pOwner->holdSourceSound(1, 0x8A6, 0);
                    } else if (field_0x136E) {
                        mMtx_c mtx;
                        mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_L), mtx);
                        pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_634_, mtx, nullptr, nullptr);
                        pOwner->holdSourceSound(0, 0x8A6, 0);
                    }
                }
                if (getField_0x136F() || getField_0x1370()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (EventManager::isInEvent()) {
                        dist = 0.0f;
                    }
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (pBoss->checkField_0x3820()) {
                        if (getField_0x136F()) {
                            pBoss->fn_121_83E0(0, 0xF, 0, 300.0f, 620.0f);
                        } else if (getField_0x1370()) {
                            pBoss->fn_121_83E0(1, 0xF, 0, 300.0f, 620.0f);
                        }
                        if (dist < 18000.0f) {
                            dRumble_c::start(getStompRumble2(2, dist), 0x10);
                        }
                    } else {
                        mVec3_c pos;
                        mVec3_c scale(1.0f, 1.0f, 1.0f);
                        mAng3_c ang;
                        if (getField_0x136F()) {
                            getNodePos(NODE_TIPTOE_L, &pos);
                            getGroundSlope(pos, pOwner->mRotation.y, &ang, &pos.y);
                        } else {
                            getNodePos(NODE_TIPTOE_R, &pos);
                            getGroundSlope(pos, pOwner->mRotation.y, &ang, &pos.y);
                        }
                        dJEffManager_c::spawnEffect(
                            PARTICLE_RESOURCE_ID_MAPPING_636_, pos, &ang, &scale, nullptr, nullptr, 0, 0
                        );
                        if (dist < 12000.0f) {
                            dRumble_c::start(getStompRumble2(1, dist), 0x10);
                        }
                    }
                }
                if (48.0f <= frame && frame <= 55.0f) {
                    pBoss->fn_121_B930(mAnmId[1], 1, frame);
                }
                if (110.0f <= frame) {
                    pBoss->fn_121_B930(mAnmId[1], 0, frame);
                }
                break;
            case 4:
                if (pBoss->checkField_0x3820() && field_0x136D) {
                    mMtx_c mtx;
                    mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_R), mtx);
                    pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_634_, mtx, nullptr, nullptr);
                    pOwner->holdSourceSound(1, 0x8A6, 0);
                }
                if (getField_0x1370()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (pBoss->checkField_0x3820()) {
                        pBoss->fn_121_83E0(1, 0xF, 0, 300.0f, 620.0f);
                        if (dist < 18000.0f) {
                            dRumble_c::start(getStompRumble2(2, dist), 0x10);
                        }
                    } else {
                        mVec3_c pos;
                        mVec3_c scale(1.0f, 1.0f, 1.0f);
                        mAng3_c ang;
                        getNodePos(NODE_TIPTOE_R, &pos);
                        getGroundSlope(pos, pOwner->mRotation.y, &ang, &pos.y);
                        dJEffManager_c::spawnEffect(
                            PARTICLE_RESOURCE_ID_MAPPING_636_, pos, &ang, &scale, nullptr, nullptr, 0, 0
                        );
                        if (dist < 12000.0f) {
                            dRumble_c::start(getStompRumble2(1, dist), 0x10);
                        }
                    }
                }
                break;
            case 5:
                if (pBoss->checkField_0x3820() && field_0x136E) {
                    mMtx_c mtx;
                    mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_L), mtx);
                    pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_634_, mtx, nullptr, nullptr);
                    pOwner->holdSourceSound(0, 0x8A6, 0);
                }
                if (getField_0x136F()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (pBoss->checkField_0x3820()) {
                        pBoss->fn_121_83E0(0, 0xF, 0, 300.0f, 620.0f);
                        if (dist < 18000.0f) {
                            dRumble_c::start(getStompRumble2(2, dist), 0x10);
                        }
                    } else {
                        if (dist < 12000.0f) {
                            dRumble_c::start(getStompRumble2(1, dist), 0x10);
                        }
                        mVec3_c pos;
                        mVec3_c scale(1.0f, 1.0f, 1.0f);
                        mAng3_c ang;
                        getNodePos(NODE_TIPTOE_L, &pos);
                        getGroundSlope(pos, pOwner->mRotation.y, &ang, &pos.y);
                        dJEffManager_c::spawnEffect(
                            PARTICLE_RESOURCE_ID_MAPPING_636_, pos, &ang, &scale, nullptr, nullptr, 0, 0
                        );
                    }
                }
                break;
            case 6:
                if (getField_0x136F()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (dist < 18000.0f) {
                        dRumble_c::start(getStompRumble2(mAnmId[1], dist), 0x10);
                    }
                    pBoss->fn_121_83E0(0, 0xF, 1, 300.0f, 550.0f);
                }
                if (0.0f <= frame && frame <= vt_0x30(6)) {
                    mMtx_c mtx;
                    mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_L), mtx);
                    pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_627_, mtx, nullptr, nullptr);
                    pOwner->holdSourceSound(0, 0x8A6, 0);
                }
                if (134.0f <= frame && frame <= 144.0f) {
                    pBoss->fn_121_B930(mAnmId[1], 0, frame);
                }
                break;
            case 7:
                if (getField_0x1370()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (canStartPlayerRumble() && dist < 30000.0f) {
                        dRumble_c::start(getStompRumble(mAnmId[1], dist), 1);
                    }
                    if (dist < 18000.0f) {
                        dRumble_c::start(getStompRumble2(mAnmId[1], dist), 0x10);
                    }
                    pBoss->fn_121_83E0(1, 0xF, 1, 300.0f, 550.0f);
                }
                if (0.0f <= frame && frame <= vt_0x34(7)) {
                    mMtx_c mtx;
                    mMdl.getNodeWorldMtx(getNodeID(NODE_TIPTOE_R), mtx);
                    pBoss->mEmitters[0].holdEffect(PARTICLE_RESOURCE_ID_MAPPING_627_, mtx, nullptr, nullptr);
                    pOwner->holdSourceSound(1, 0x8A6, 0);
                }
                if (134.0f <= frame && frame <= 144.0f) {
                    pBoss->fn_121_B930(mAnmId[1], 1, frame);
                }
                break;
            case 0x12:
                pBoss->mEmitters[0].holdEffect(
                    PARTICLE_RESOURCE_ID_MAPPING_635_, pOwner->mPosition, &pOwner->mRotation, nullptr, nullptr, nullptr
                );
                break;
        }
    }

    if (getAnmChr2(0)->getRate() >= 0.0f) {
        f32 frame = getAnmChr2(0)->getFrame();
        switch (mAnmId[0]) {
            case 0xC: {
                f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                if (getAnmChr2(0)->checkFrame(127.0f)) {
                    dRumble_c::start(getStompRumble(mAnmId[0], dist), 0x10);
                    dRumble_c::start(getStompRumble(mAnmId[0], dist), 1);
                    mVec3_c pos = pOwner->mPosition;
                    mAng3_c rot = pOwner->mRotation;
                    mVec3_c scale(1.0f, 1.0f, 1.0f);
                    dJEffManager_c::spawnEffect(
                        PARTICLE_RESOURCE_ID_MAPPING_630_, pos, &rot, &scale, nullptr, nullptr, 0, 0
                    );
                }
                break;
            }
            case 0x11:
                pBoss->fn_121_BB60(0, frame);
                if (canStartPlayerRumble()) {
                    f32 dist = getDistance(pOwner->mPosition, dAcPy_c::LINK->mPosition);
                    if (getAnmChr2(0)->checkFrame(72.0f)) {
                        mVec3_c pos = pOwner->mPosition;
                        mAng3_c rot = pOwner->mRotation;
                        mVec3_c scale(1.0f, 1.0f, 1.0f);
                        dJEffManager_c::spawnEffect(
                            PARTICLE_RESOURCE_ID_MAPPING_631_, pos, &rot, &scale, nullptr, nullptr, 0, 0
                        );
                        dRumble_c::start(getStompRumble(mAnmId[0], dist), 0x10);
                        dRumble_c::start(getStompRumble(mAnmId[0], dist), 1);
                    }
                }
                break;
            case 0x1A:
                if (getAnmChr2(0)->checkFrame(190.0f)) {
                    mVec3_c pos = pOwner->mPosition;
                    mAng3_c rot = pOwner->mRotation;
                    mVec3_c scale(1.0f, 1.0f, 1.0f);
                    dJEffManager_c::spawnEffect(
                        PARTICLE_RESOURCE_ID_MAPPING_631_, pos, &rot, &scale, nullptr, nullptr, 0, 0
                    );
                    dRumble_c::start(dRumble_c::sRumblePreset7, 1);
                    dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
                }
                break;
        }
    }
}

f32 dAcBBigBoss_c::mdl_c::vt_0x40(s32 slot, s16 anm) {
    s32 a = anm;
    if (slot == 1 && ((a >= 1 && a <= 2) || (a >= 4 && a <= 5))) {
        if (getField_0x1370() || field_0x136E) {
            f32 v = vt_0x34(anm);
            if (v >= 0.0f) {
                return v;
            }
            return 0.0f;
        }
        if (getField_0x136F() || field_0x136D) {
            f32 v = vt_0x30(anm);
            if (v >= 0.0f) {
                return v;
            }
            return 0.0f;
        }
    }
    return 0.0f;
}

void dAcBBigBoss_c::mdl_c::onAnmChange(s32 slot, s16 anm) {
    mMdl.fn_800C3710();
    if (slot == 1) {
        switch (anm) {
            case 12:
            case 13:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 21:
            case 26: field_0x1374 = 0.0f; break;
            case 14: field_0x1374 = 0.0f; break;
            default: field_0x1374 = 1.0f; break;
        }
    }
}

void dAcBBigBoss_c::mdl_c::vt_0x64() {
    s32 anm = getAnmId(1);
    if (anm == 0x13) {
        f32 frame = getAnmChr2(1)->getFrame();
        if (frame <= 23.0f) {
            f32 remaining = 23.0f - frame;
            if (remaining < 1.0f) {
                remaining = 1.0f;
            }
            sLib::chase(&field_0x1374, 1.0f, (1.0f - field_0x1374) / remaining);
        }
    }
}

static const char *sSoundSourceNames[] = {"BBsFootL", "BBsFootR", "BBsMouth", "BBsMane"};

bool dAcBBigBoss_c::createHeap() {
    dAcBBigbossbase_c::createHeap();
    if (!mMdl.create(getOarcResFile("BigBossA"), &mAllocator)) {
        return true;
    }
    mPath.setup(&mPosition, &mAngle.y, mParams & 0xFF, mRoomID);
    void *dzb = getOarcFile("BigBossA", "dzb/HeadJamp.dzb");
    void *plc = getOarcFile("BigBossA", "dat/HeadJamp.plc");
    updateMatrix();
    mMdl.mMdl.setLocalMtx(mWorldMtx);
    mMdl.update();
    mMdl.mMdl.getNodeWorldMtx(mMdl.getNodeID(NODE_HEAD), mHeadMtx);
    if (mBgW.Set((cBgD_t *)dzb, (PLC *)plc, cBgW::MOVE_BG_e, &mHeadMtx, nullptr)) {
        return true;
    }
    for (int i = 0; i < 4; i++) {
        mSoundSources[i] = dSoundSourceIf_c::create(0x19, this, sSoundSourceNames[i], 0);
    }
    mMdl.mpSoundSource = getSoundSource(0x63);
    return true;
}

int dAcBBigBoss_c::actorCreate() {
    CREATE_ALLOCATOR(dAcBBigBoss_c);
    if (!dAcBBigbossbase_c::actorCreate()) {
        return FAILED;
    }
    if (StoryflagManager::sInstance->getFlag(0x83)) {
        field_0x3839 = true;
    }
    field_0x3827 = true;
    mAcchPos = mPosition;
    mAcchOldPos = mOldPosition;
    mAcch.Set(&mAcchPos, &mAcchOldPos, this, 3, mAcchCir, &mVelocity, &mAngle, &mRotation);
    mAcch.SetWaterNone();
    mAcchCir[0].SetWall(1250.0f, 906.25f);
    mAcchCir[1].SetWall(125.0f, 775.0f);
    mAcchCir[2].SetWall(2412.0f, 625.0f);
    mStts.SetRank(0xD);

    for (int i = 0; i < 11; i++) {
        // TODO: the target jumps to the loop test first and indexes by offset rather than pointer
        if (i < 8) {
            dCcD_Linked<dCcD_Cps> &cps = mLinkedCps[i];
            cps.cM3dGLin::Set(mPosition, mPosition);
            mColliderList.addCc(cps, sCcSrcLinkedCps);
            cps.SetTgShieldType(0x2000);
            cps.mTg.field_0x50 = -1;
        } else {
            dCcD_Linked<dCcD_Sph> &sph = mLinkedSph[i - 8];
            sph.SetC(mPosition);
            sph.SetTgShieldType(0x2000);
            mColliderList.addCc(sph, sCcSrcLinkedSph);
        }
        switch (i) {
            case 8:
                mLinkedSph[i - 8].SetR(500.0f);
                mLinkedSph[i - 8].ClrCoSet();
                mLinkedSph[i - 8].mCo.OnSPrm(0x4000);
                break;
            case 9:
                mLinkedSph[i - 8].SetR(590.0f);
                mLinkedSph[i - 8].mCo.OnSPrm(0x4000);
                break;
            case 10:
                mLinkedSph[i - 8].SetR(700.0f);
                mLinkedSph[i - 8].mCo.OnSPrm(0x4000);
                break;
            case 0:
                mLinkedCps[i].SetR(300.0f);
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 4:
                mLinkedCps[i].SetR(300.0f);
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 1:
                mLinkedCps[i].SetR(420.0f);
                mLinkedCps[i].mFlags |= 3;
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 5:
                mLinkedCps[i].SetR(420.0f);
                mLinkedCps[i].mFlags |= 3;
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 2:
                mLinkedCps[i].SetR(300.0f);
                mLinkedCps[i].mFlags |= 2;
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 6:
                mLinkedCps[i].SetR(300.0f);
                mLinkedCps[i].mFlags |= 2;
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 3:
                mLinkedCps[i].SetR(310.0f);
                mLinkedCps[i].mFlags |= 3;
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
            case 7:
                mLinkedCps[i].SetR(310.0f);
                mLinkedCps[i].mFlags |= 3;
                mLinkedCps[i].mCo.OnSPrm(0x4000);
                break;
        }
    }
    mColliderList.SetStts(mStts);

    mCyl0.Set(sCcSrcCyl0);
    mCyl0.SetStts(mStts);
    mCps5[0].Set(sCcSrcCps5);
    mCps5[0].SetStts(mStts);
    mCps5[1].Set(sCcSrcCps5);
    mCps5[1].SetStts(mStts);
    mCps5[2].Set(sCcSrcCps5);
    mCps5[2].SetStts(mStts);

    for (int i = 0; i < 3; i++) {
        mCps1[i].Set(sCcSrcCps1);
        mCps1[i].SetCoCallback(ignoreWindCoHit);
        mCps1[i].SetStts(mStts);
    }

    mCps2[0].Set(sCcSrcCps2);
    mCps2[0].SetR(320.0f);
    mCps2[0].mFlags |= 3;
    mCps2[0].SetAtCallback(ignoreItemAtHit);
    mCps2[0].SetStts(mStts);
    mCps2[1].Set(sCcSrcCps2);
    mCps2[1].SetR(320.0f);
    mCps2[1].mFlags |= 3;
    mCps2[1].SetAtCallback(ignoreItemAtHit);
    mCps2[1].SetStts(mStts);

    mCps6.Set(sCcSrcLinkedCps);
    mCps6.SetR(500.0f);
    mCps6.SetStts(mStts);
    mCps6.ClrTgSet();

    static const f32 sSph0Radius[] = {890.0f, 750.0f, 600.0f, 0.0f};
    for (int i = 0; i < 3; i++) {
        mSph0[i].Set(sCcSrcSph0);
        mSph0[i].SetR(sSph0Radius[i]);
        mSph0[i].SetStts(mStts);
    }
    static const f32 sCps3Radius[] = {315.0f, 420.0f, 300.0f, 310.0f, 315.0f, 420.0f, 300.0f, 310.0f};
    f32 scale = 1.1f;
    for (int i = 0; i < 8; i++) {
        mCps3[i].Set(sCcSrcCps3);
        mCps3[i].SetR(scale * sCps3Radius[i]);
        mCps3[i].SetStts(mStts);
        switch (i) {
            case 1:
            case 5:
            case 3:
            case 7: mCps3[i].mFlags |= 3; break;
            case 2:
            case 6: mCps3[i].mFlags |= 2; break;
        }
    }
    mCps4[0].Set(sCcSrcCps3);
    mCps4[0].SetStts(mStts);
    mCps4[1].Set(sCcSrcCps3);
    mCps4[1].SetStts(mStts);
    mSph1[0].Set(sCcSrcSph1);
    mSph1[0].SetStts(mStts);
    mSph1[1].Set(sCcSrcSph1);
    mSph1[1].SetStts(mStts);
    mCps7[0].Set(sCcSrcLinkedCps);
    mCps7[0].SetStts(mStts);
    mCps7[1].Set(sCcSrcLinkedCps);
    mCps7[1].SetStts(mStts);
    mSph3.Set(sCcSrcLinkedSph);
    mSph3.SetStts(mStts);
    mCps7[0].ClrTgSet();
    mCps7[1].ClrTgSet();
    mSph3.ClrTgSet();
    mSph2.Set(sCcSrcSph0);
    mSph2.SetStts(mStts);

    field_0x382E = false;
    const Vec *pEnd = mPath.mRail.getPath().getPoint((u16)((u8)mPath.mRail.getPath().getNumPoints() - 1));
    mPathEnd.set(pEnd->x, pEnd->y, pEnd->z);
    field_0x788C = -1;
    mMdl.fn_121_1670();
    field_0x3831 = false;
    mCounter1.set(20, 450);
    mMdl.mMdl.fn_800C3720(mScale.x, mScale.y, mScale.z);
    field_0x78BD = false;
    mpMdl = &mMdl;

    for (s16 i = 0; i < 9; i++) {
        dCcD_Cps &cps = mCps0[i];
        cps.Set(sCcSrcCps0);
        if (i == 0) {
            cps.SetR(30.0f);
            cps.SetTgCutDir(0x17C);
        } else {
            cps.SetR(80.0f);
        }
        cps.SetStts(mStts);
        mHitParts[i].init(&cps, sHitPartHp[i]);
        if (i == 0) {
            cps.SetTgShieldType(-3);
        }
    }
    field_0x372A = 0;
    field_0x382B = true;
    dBase_c::createBase((ProfileName)0x2AB, this, 0, 0);
    if (isInBossRush()) {
        SceneflagManager::sInstance->unsetFlag(mRoomID, 0x2B);
        SceneflagManager::sInstance->setFlag(mRoomID, 0x9);
        SceneflagManager::sInstance->setFlag(mRoomID, 0xA);
        SceneflagManager::sInstance->unsetFlag(mRoomID, 0xD);
        SceneflagManager::sInstance->setFlag(mRoomID, 0x8D);
    }
    return SUCCEEDED;
}

int dAcBBigBoss_c::actorPostCreate() {
    dAcBBigbossbase_c::actorPostCreate();
    if (!isInBossRush() && StoryflagManager::sInstance->getCounterOrFlag(0x83)) {
        setLightBlend(0, 1);
    } else {
        setLightBlend(1, 1);
        if (mGroundCover.get() != nullptr) {
            mGroundCover.get()->field_0x686 = 1;
        }
    }

    if (isInBossRush()) {
        mStateMgr.changeState(StateID_SwordGameWait);
    } else {
        mStateMgr.changeState(StateID_AppearWait);
    }
    return SUCCEEDED;
}

int dAcBBigBoss_c::doDelete() {
    return dAcBBigbossbase_c::doDelete();
}

int dAcBBigBoss_c::preDelete() {
    int ret = SUCCEEDED;
    if (dAcBBigbossbase_c::preDelete() == NOT_READY) {
        ret = NOT_READY;
    }
    if (checkActorProperty(AC_PROP_0x800) || !checkActorProperty(AC_PROP_0x10000000) ||
        fBase_c::getConnectParent()->mLifecycleState == TO_BE_DELETED) {
        for (int i = 0; i < 4; i++) {
            if (mSoundSources[i].get() != nullptr) {
                mSoundSources[i].get()->stopAllSound(0);
            }
        }
    }
    if (ret == NOT_READY) {
        return NOT_READY;
    }
    for (int i = 0; i < 4; i++) {
        if (mSoundSources[i].get() != nullptr) {
            mSoundSources[i].get()->shutdown();
            if (mSoundSources[i].get()->hasPlayingSounds()) {
                return NOT_READY;
            }
        }
    }
    return SUCCEEDED;
}

bool dAcBBigBoss_c::vt_0x90() {
    bool ret = false;
    if (mStateMgr.isState(StateID_Stun) && EventManager::isInEvent()) {
        ret = true;
    }
    return ret;
}

void dAcBBigBoss_c::vt_0xA0(mVec3_c *pOut) {
    mMdl.getNodePos(0x24, pOut);
}

int dAcBBigBoss_c::actorExecuteInEvent() {
    switch (mEvent.getCurrentEventCommand()) {
        case 'jmap':
            mEvent.advanceNext();
            break;
        default:
            mEvent.advanceNext();
            if (getCurrentEventActorBasedOnGroup(2) == this) {
                dAcBBigbossbase_c::actorExecuteInEvent();
            }
            break;
    }
    return SUCCEEDED;
}

// Inlining is off here: every inline helper it uses is called out-of-line
#pragma push
#pragma dont_inline on
int dAcBBigBoss_c::actorExecute() {
    decField_0x3824();
    executeStateMgr();
    if (checkState(StateID_ImpaAdvice)) {
        return SUCCEEDED;
    }
    mMdl.fn_120_50C0();
    if (mMdl.checkField_0x1364()) {
        fn_120_7F90();
        updateMatrix();
        mMdl.setStoneLocalMtx(mWorldMtx);
        mMdl.update();
        fn_120_7E30();
        if (checkState(StateID_StoneWait)) {
            fn_120_D480();
        }
        field_0x3828 = false;
        dLytMeter_c::GetInstance()->setMainField_0x13781(false);
        return SUCCEEDED;
    }
    if (!fn_121_7A00() && !fn_121_4CE0() && !checkState(StateID_AppearWait)) {
        fn_120_8100(600.0f);
    }
    fn_121_12D00();
    fn_120_7480();
    fn_120_D7F0();
    mMdl.update();
    mMdl.fn_121_21C0();
    mMdl.getNodeMtx(NODE_HEAD, &mHeadMtx);
    mBgW.Move();
    mMdl.getNodeMtx(NODE_STONEA, &mStoneMtx);
    mEmitter.setTransform(mStoneMtx);
    fn_121_ECA0();
    if (!fn_121_7A00() && !checkState(StateID_AppearWait)) {
        fn_121_FD10();
        if (field_0x3828 && field_0x372A != 0 && field_0x372A < 0xFFFF) {
            field_0x372A++;
        } else {
            field_0x372A = 0;
        }
        if (!fn_121_4CE0() && !field_0x3828) {
            field_0x382F = false;
        }
    }
    fn_120_8D10();
    fn_121_EDC0();
    if (field_0x382E) {
        fn_121_9A90();
        fn_121_C560();
        fn_121_7120();
        fn_121_CC80();
    }
    fn_121_EEB0();
    f32 rate = fn_121_EA90() / 0.96f;
    dLytMeter_c::GetInstance()->mainFn_800D5630(rate);
    if (fn_121_7A00()) {
        if (dLytMeter_c::GetInstance()->getMainField_0x13781()) {
            dLytMeter_c::GetInstance()->setMainField_0x13781(false);
        }
    } else {
        if (!dLytMeter_c::GetInstance()->getMainField_0x13781()) {
            dLytMeter_c::GetInstance()->setMainField_0x13781(true);
        }
        fn_120_7130(rate);
    }
    vt_0x98(&field_0x3668[0]);
    vt_0x9C(&field_0x3668[1]);
    mMdl.getNodePosOffset(3, &mVec3_c(0.0f, 750.0f, 0.0f), &field_0x36B0);
    field_0x36A4 = mPosition;
    addPolarXZ(field_0x36A4, mAngle.y, 1200.0f);
    field_0x36A4.y += 700.0f;
    getPathGroundHeight(field_0x36A4, &field_0x36A4.y);
    field_0x3828 = false;
    return SUCCEEDED;
}
#pragma pop

int dAcBBigBoss_c::draw() {
    if (!field_0x382E) {
        return SUCCEEDED;
    }
    if (mMdl.field_0x1364 != -2) {
        drawModel(&mMdl.mMdl);
        bool reaching = mStateMgr.isState(StateID_Reach) && (field_0x788C == 3 || field_0x788C == 4);
        s32 extra = 0;
        if (!reaching) {
            mVec3_c ground = mPosition;
            ground.y += 120.0f;
            if (!getPathGroundHeight(ground, &ground.y)) {
                ground.y = mPosition.y;
            }
            f32 minHeight = 100.0f + extra;
            if (isStunned()) {
                minHeight = 320.0f + extra;
            }
            f32 height = minHeight + (mPosition.y - ground.y);
            if (height < minHeight) {
                height = minHeight;
            }
            if (isStunned()) {
                mSphere_c sph(mVec3_c(0.0f, 1000.0f, 0.0f), 5000.0f);
                drawShadow(mShadow0, mMdl.mSmdl, sph, -1, -1, height);
            } else {
                mSphere_c sph(mVec3_c(0.0f, 1000.0f, 0.0f), 5000.0f);
                drawShadow(mShadow0, mMdl.mSmdl, sph, -1, -1, height);
            }
        if (!isStunned() && (!isFalling() || (mStateMgr.isState(StateID_Rise) && mMdl.getAnmChr2(0)->getFrame() >= 35.0f)) &&
            !mStateMgr.isState(StateID_Evacuation)) {
            mVec3_c pos;
            mMdl.getNodePosOffset(NODE_TIPTOE_L, &mVec3_c(field_0x7844[0][0] - 100.0f + extra, field_0x7844[0][1], field_0x7844[0][2]), &pos);
            mMtx_c mtx;
            mMdl.getNodeMtxOffset(NODE_TIPTOE_L, &mVec3_c(field_0x7844[0][0] - 100.0f, field_0x7844[0][1], field_0x7844[0][2]), &mtx);
            f32 groundY = pos.y;
            pos.y += 500.0f;
            getPathGroundHeight(pos, &groundY);
            pos.y -= 500.0f;
            f32 footY = pos.y;
            pos -= mPosition;
            pos.y = 0.0f;
            pos.rotY(mAng(-mRotation.y));
            pos.y += 360.0f;
            f32 height = 100.0f + (footY - groundY);
            if (height < 100.0f) {
                height = 100.0f;
            }
            mSphere_c sph(mVec3_c(0.0f, 40.0f, 0.0f), 360.0f);
            drawShadow(
                mShadow1, dStageMgr_c::GetInstance()->getShadowTex(), mtx, sph, -1,
                0xFF, -1, -1, -1, height
            );
        }
    }
    if (!isStunned() && (!isFalling() || (mStateMgr.isState(StateID_Rise) && mMdl.getAnmChr2(0)->getFrame() >= 23.0f)) &&
        !mStateMgr.isState(StateID_Evacuation)) {
        mVec3_c pos;
        mMdl.getNodePosOffset(NODE_TIPTOE_R, &mVec3_c(field_0x7814[0][0] - 100.0f + extra, field_0x7814[0][1], field_0x7814[0][2]), &pos);
        mMtx_c mtx;
        mMdl.getNodeMtxOffset(NODE_TIPTOE_R, &mVec3_c(field_0x7814[0][0] - 100.0f, field_0x7814[0][1], field_0x7814[0][2]), &mtx);
        f32 groundY = pos.y;
        pos.y += 500.0f;
        getPathGroundHeight(pos, &groundY);
        pos.y -= 500.0f;
        f32 footY = pos.y;
        pos -= mPosition;
        pos.y = 0.0f;
        pos.rotY(mAng(-mRotation.y));
        pos.y += 360.0f;
        f32 height = 50.0f + (footY - groundY);
        if (height < 50.0f) {
            height = 50.0f;
        }
        mSphere_c sph(mVec3_c(0.0f, 40.0f, 0.0f), 360.0f);
        drawShadow(
            mShadow2, dStageMgr_c::GetInstance()->getShadowTex(), mtx, sph, -1,
            0xFF, -1, -1, -1, height
        );
    }
    }
    drawModel(&mMdl.mMdl2);
    return SUCCEEDED;
}

dSoundSourceIf_c *dAcBBigBoss_c::getSoundSource(s32 idx) {
    if (idx < 0 || idx >= 4) {
        if (idx == 99) {
            return dAcBase_c::getSoundSource();
        }
        return nullptr;
    }
    return mSoundSources[idx].get();
}

void dAcBBigBoss_c::vt_0x98(mVec3_c *pOut) {
    mMdl.getNodePos(0x30, pOut);
}

void dAcBBigBoss_c::vt_0x9C(mVec3_c *pOut) {
    mMdl.getNodePos(0x40, pOut);
}

void dAcBBigBoss_c::vt_0xA4(mVec3_c *pOut) {
    mMdl.getNodePos(0x31, pOut);
}

void dAcBBigBoss_c::vt_0xA8(mVec3_c *pOut) {
    mMdl.getNodePos(0x41, pOut);
}

s16 dAcBBigBoss_c::getWallAngleY() {
    if (mAcchCir[0].ChkWallHit()) {
        return mAcchCir[0].GetWallAngleY();
    }
    if (mAcchCir[1].ChkWallHit()) {
        return mAcchCir[1].GetWallAngleY();
    }
    return mAcchCir[2].GetWallAngleY();
}

void dAcBBigBoss_c::initializeState_AppearWait() {
    mMdl.field_0x1364 = -2;
    mPosition.set(0.0f, -12.0f, 0.0f);
    mRotation.y.set(0x5777);
    updateMatrix();
    mMdl.mMdl2.setLocalMtx(mWorldMtx);
    mMdl.update();
    dBgS::GetInstance()->Release(&mBgW);
    field_0x382E = true;
}
void dAcBBigBoss_c::executeState_AppearWait() {
    if (SceneflagManager::sInstance->checkBoolFlag(mRoomID, 0xA) && !StoryflagManager::sInstance->getFlag(0x83)) {
        mStateMgr.changeState(StateID_AppearDemo);
    }
}
void dAcBBigBoss_c::finalizeState_AppearWait() {}
void dAcBBigBoss_c::initializeState_AppearDemo() {
    field_0x383C = true;
    mSpeed = 0.0f;
    mCamFovy = 70.0f;
    mGravity = 0.0f;
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBossAppear", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    field_0x3726 = 0;
    mTimer = 40;
    StoryflagManager::sInstance->setFlag(0x88);
    fn_120_1440();
    SceneflagManager::sInstance->setFlag(mRoomID, 9);
    field_0x3832 = false;
    field_0x3833 = true;
    mImpa.link(static_cast<dAcNpcOim_c *>(fManager_c::searchBaseByProfName(fProfile::NPC_OIM, nullptr)));
    dAcObjBase_c *pObj = dAcObjBase_c::create((fProfile::PROFILE_NAME_e)0x147, mRoomID, 0, &mPosition, &mRotation, nullptr, -1);
    pObj->mTargetFiTextID = mTargetFiTextID;
    mRefs[0].link(pObj);
    pObj = dAcObjBase_c::create((fProfile::PROFILE_NAME_e)0x147, mRoomID, 0, &mPosition, &mRotation, nullptr, -1);
    pObj->mTargetFiTextID = mTargetFiTextID;
    mRefs[1].link(pObj);
    field_0x788C = 0;
}
extern "C" void attachSkipEvent(dAcBase_c *, s32, Event *, void *);
extern "C" void fn_800A0550(dAcBase_c *);
extern "C" void fn_82_1AF0(dAcNpcOim_c *, const mVec3_c &, const mAng3_c &);
extern "C" void fn_408_18F0(dAcOgroundCover_c *, f32);
extern "C" void fn_127_140D0(dAcBase_c *, s32);
extern "C" void fn_800C3E60(dFlowMgr_c *);
void dAcBBigBoss_c::executeState_AppearDemo() {
    f32 frame = mMdl.getAnmChr2(0)->getFrame();
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBossAppear")) {
                attachSkipEvent(this, 0x67, EventManager::getSkipOnlyEvent(), nullptr);
                dAcPy_c *link = dAcPy_c::LINK;
                link->vt_0x2AC();
                link->triggerMoveEventMaybe(1, 1, 0, nullptr, mAng(0), 0, 0);
                mCamTarget.set(0.0f, 110.0f, 0.0f);
                mCamEye.set(0.0f, 70.3125f, 500.0f);
                mCamEye.rotY(mAng(-0x2889));
                mCamEye += mCamTarget;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                mVec3_c linkPos(-1690.43f, 100000.0f, 1035.64f);
                getPathGroundHeight(linkPos, &linkPos.y);
                mAng3_c linkAng(0, cLib::targetAngleY(linkPos, mPosition), 0);
                dAcPy_c::LINK->setPosRot(&linkPos, &linkAng, true, 0, 0);
                mTimer = 60;
                if (mGroundCover.get() != nullptr) {
                    fn_408_18F0(mGroundCover.get(), 61.0f);
                }
                SceneflagManager::sInstance->setFlag(mRoomID, 0xCD);
                field_0x788C = 1;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBossAppear", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1:
            if (mTimer > 30) {
                fn_120_7B00(0);
            }
            if (--mTimer == 0) {
                field_0x788C = 2;
            }
            break;
        case 2:
            if (mGroundCover.get() != nullptr) {
                mGroundCover.get()->field_0x681 = 1;
                mGroundCover.get()->field_0x684 = 1;
            }
            mTimer = 320;
            field_0x788C = 3;
            break;
        case 3:
            if (mTimer > 15) {
                if (0x47 < mTimer && mTimer <= 0xFB) {
                    setLightBlend(2, mTimer - 0x47);
                }
                if (mTimer <= 0xF6) {
                    fn_120_7B00(1);
                    s32 extra = 0;
                    mPosition.set(0.0f, -12.0f, 0.0f);
                    f32 shake = mAng(mTimer * (16384.0f + 0.1f * extra)).sin() * (1.2f + 0.1f * extra);
                    addPolarXZ(mPosition, mAng(mRotation.y + 0x4000), shake);
                }
                if (dAcPy_c::LINK->vt_0x2C4()) {
                    dAcPy_c::LINK->triggerMoveEventMaybe(1, 1, 0, nullptr, mAng(0), 0, 0);
                }
                if (0x47 < mTimer && mTimer < 0xC1) {
                    mVec3_c dir(-0.984951f, 0.036072f, -0.16903f);
                    if (mTimer > 0x50) {
                        field_0x37AC = 10.162162f;
                    } else {
                        field_0x37AC *= 0.8f;
                    }
                    if (0x83 < mTimer && mTimer <= 0x8D) {
                        mMdl.mMdl2.setScale((mTimer - 0x83) / 5.0f, 2.0f, (mTimer - 0x83) / 5.0f);
                    }
                    if (mTimer == 0x83) {
                        field_0x382E = false;
                        mPosition.y = 0.0f;
                        field_0x3718 = 0.0f;
                        field_0x371C = 0.0f;
                        static s32 sAppearAngle = -0x2889;
                        mRotation.y = mAngle.y = sAppearAngle;
                        mMdl.mMdl2.setScale(2.0f, 2.0f, 2.0f);
                        mMdl.field_0x1364 = 3;
                    }
                    mCamEye += dir * field_0x37AC;
                    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                }
                if (--mTimer == 15) {
                    field_0x382E = true;
                    mMdl.fn_120_4D40(0x15, m3d::PLAY_MODE_4, 0.0f);
                    mMdl.fn_120_6480(0x15);
                }
            } else {
                if (29.0f <= frame && frame < 35.0f) {
                    dRumble_c::start(dRumble_c::sRumblePreset7, 1);
                    dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
                }
                if (29.0f <= frame && frame < 50.0f) {
                    f32 rest = 50.0f - frame;
                    f32 t = 1.0f;
                    if (rest < 1.0f) {
                        rest = 1.0f;
                    }
                    if (rest < 12.0f) {
                        t = rest / 12.0f;
                    }
                    mCamTarget.y += 76.129036f * t;
                    addPolarXZ(mCamEye, mAng(cLib::targetAngleY(mCamEye, mCamTarget)), 12.903226f * t);
                    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                } else if (50.0f <= frame && frame <= 80.0f) {
                    f32 rest = 80.0f - frame;
                    f32 t = 1.0f;
                    if (rest < 1.0f) {
                        rest = 1.0f;
                    }
                    if (rest < 12.0f) {
                        t = rest / 12.0f;
                    } else if (frame < 57.0f) {
                        t = (frame - 49.0f) * 0.125f;
                    }
                    mCamTarget.y += -4.7619047f * t;
                    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                }
                if (mMdl.getAnmChr2(0)->checkFrame(80.0f)) {
                    mTimer = 30;
                    if (mGroundCover.get() != nullptr) {
                        mGroundCover.get()->field_0x682 = 1;
                    }
                    field_0x788C = 4;
                }
            }
            break;
        case 4: {
            if (mTimer != 0) {
                mTimer--;
            }
            f32 f = mMdl.getAnmChr2(0)->getFrame();
            if (111.0f < f && f < 178.0f) {
                mCamTarget.y += 10.0f;
            } else if (178.0f <= f && f <= 188.0f) {
                mCamTarget.y += 10.0f - (f - 178.0f);
            }
            if (f == 215.0f) {
                SceneflagManager::sInstance->unsetFlag(mRoomID, 0xCD);
                field_0x3754 = mCamTarget;
                field_0x3760 = mCamEye;
            }
            mVec3_c stone;
            mMdl.getNodePos(NODE_STONEA, &stone);
            stone.y -= 300.0f;
            dAcPy_c::LINK->lookTowardItem(stone, 1, mAng(-0x8000), 100000.0f, 10000.0f, 10000.0f);
            if (215.0f <= f && f < 250.0f) {
                f32 rest = 250.0f - f;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                f32 t = 1.0f / 23.5f;
                if (f < 225.0f) {
                    t = (f - 214.0f) / 10.0f / 23.5f;
                }
                if (rest < 15.0f) {
                    t = rest / 15.0f / 23.5f;
                }
                mVec3_c eye(-1997.574f, 73.063f, 836.616f);
                mVec3_c target(-276.302f, 1329.405f, 782.801f);
                mCamEye += (eye - field_0x3760) * t;
                mCamTarget += (target - field_0x3754) * t;
            }
            if (mMdl.getAnmChr2(0)->checkFrame(270.0f)) {
                dAcPy_c::LINK->triggerMoveEventMaybe(0xD, 1, 1, nullptr, mAng(0), 0, 0);
            }
            if (f > 270.0f && dAcPy_c::LINK->vt_0x2C4()) {
                dAcPy_c::LINK->triggerMoveEventMaybe(1, 1, 0, nullptr, mAng(0), 0, 0);
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(363.0f)) {
                field_0x3754 = mCamTarget;
                field_0x3760 = mCamEye;
                field_0x788C = 5;
            }
            break;
        }
        case 5: {
            f32 rest = 381.0f - mMdl.getAnmChr2(0)->getFrame();
            f32 t = 1.0f / 12.0f;
            if (frame < 370.0f) {
                t = (frame - 363.0f) / 6.0f / 12.0f;
            }
            if (rest < 6.0f) {
                t = rest / 6.0f / 12.0f;
            }
            mVec3_c eye(-1433.381f, 934.49f, 460.001f);
            mVec3_c target(-142.763f, 1958.089f, 396.97f);
            addPolarXZ(target, mRotation.y, 220.0f);
            mCamEye += (eye - field_0x3760) * t;
            mCamTarget += (target - field_0x3754) * t;
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            mVec3_c stone;
            mMdl.getNodePos(NODE_STONEA, &stone);
            stone.y -= 300.0f;
            dAcPy_c::LINK->lookTowardItem(stone, 1, mAng(-0x8000), 100000.0f, 10000.0f, 10000.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(381.0f)) {
                field_0x3754 = mCamTarget;
                field_0x3720 = mCamEye.y;
                mTimer = 1;
                mMtx_c m, scale, back;
                PSMTXTrans(m, 0.98f, 0.98f, 0.0f);
                PSMTXScale(scale, 0.93f, 0.93f, 0.0f);
                PSMTXConcat(m, scale, m);
                PSMTXTrans(back, -0.98f, -0.98f, 0.0f);
                PSMTXConcat(m, back, m);
                dStageMgr_c::GetInstance()->procfn_800192F0(0x96, m, 0x64);
                mMdl.getNodePos(NODE_LIP02, &field_0x3784);
                field_0x788C = 6;
            }
            break;
        }
        case 6:
            if (mMdl.getAnmChr2(0)->checkFrame(400.0f)) {
                dLytBossCaption_c::GetInstance()->show("BOSS_03", nullptr);
                field_0x3832 = true;
            }
            frame = mMdl.getAnmChr2(0)->getFrame();
            if (frame < 505.0f) {
                if (--mTimer == 0) {
                    mTimer = 5;
                    dRumble_c::start(dRumble_c::sRumblePreset6, 1);
                    dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
                }
                mVec3_c lip;
                mMdl.getNodePos(NODE_LIP02, &lip);
                mCamTarget = field_0x3754 + (lip - field_0x3784) * 0.4f;
            }
            if (mMdl.getAnmChr2(0)->checkFrame(505.0f)) {
                dLytBossCaption_c::GetInstance()->unk_inline();
                field_0x3754 = mCamTarget;
                field_0x3760 = mCamEye;
            }
            if (frame >= 505.0f) {
                f32 rest = 561.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                f32 t = 1.0f;
                if (frame < 515.0f) {
                    t = (frame - 504.0f) / 10.0f;
                }
                if (rest < 18.0f) {
                    t = rest / 18.0f;
                }
                mVec3_c eye(-2235.221f, 25.263f, 1039.881f);
                mVec3_c target(-1340.588f, 551.485f, 847.999f);
                mCamEye += (eye - field_0x3760) * t * 0.023255814f;
                mCamTarget += (target - field_0x3754) * t * 0.023255814f;
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.isAnmStopped()) {
                field_0x3714 = field_0x3718 = field_0x371C = field_0x37A8 = mPosition.y;
                mMdl.fn_120_4D40(0, m3d::PLAY_MODE_4, 0.0f);
                mMdl.fn_120_6480(0);
                mTimer = 20;
                field_0x788C = 7;
            }
            break;
        case 7:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mTimer != 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                setWalkAnm();
                dAcNpcOim_c *impa = mImpa.get();
                mTimer = 120;
                field_0x788C = 8;
                if (impa != nullptr) {
                    fn_800A0550(impa);
                    mPath2.initWithPathId(0xC, mRoomID, false);
                    const Vec *v1 = mPath2.getPoint(1);
                    mVec3_c p1(v1->x, v1->y, v1->z);
                    const Vec *v0 = mPath2.getPoint(0);
                    mVec3_c p0(v0->x, v0->y, v0->z);
                    getPathGroundHeight(p1, &p1.y);
                    mAng3_c ang(0, cLib::targetAngleY(p1, p0), 0);
                    fn_82_1AF0(impa, p1, ang);
                }
            }
            break;
        case 8:
            if (isFootDown()) {
                setWalkAnm();
            }
            fn_120_9BD0(906.25f);
            if (mTimer != 0) {
                mTimer--;
            }
            if (mTimer == 0) {
                mTimer = 2;
                setAnmRate(0.0f);
                dAcNpcOim_c *impa = mImpa.get();
                if (impa != nullptr) {
                    mFlowMgr2.triggerEntryPoint(500, 0x1E, 0, 0);
                    mCamTarget.set(-15.0f, 7851.0f, 5711.0f);
                    mCamEye.set(-3.0f, 7609.0f, 4971.0f);
                    mCamFovy = 70.0f;
                    impa->acNpc_vt_0x120(8, 1);
                    impa->acNpc_vt_0x124(0xB, 1);
                    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                    field_0x788C = 9;
                } else {
                    EventManager::finishEvent(this, nullptr);
                    dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                    setAnmRate(1.0f);
                    fn_120_1490(false);
                    dBgS::GetInstance()->Regist(&mBgW, this);
                    mLinkedSph[0].ClrCoSet();
                    mStateMgr.changeState(StateID_Walk);
                }
            }
            break;
        case 9:
            if (mTimer != 0) {
                mTimer--;
            }
            if (mTimer == 1) {
                mPath.mRail.setPointIdx(7);
                mPath.getPoint(6, mOldPosition);
                mPosition = mOldPosition;
                addPolarXZ(mPosition, mAng(cM::atan2s(mPosition.x, mPosition.z)), 100.0f);
                mPosition.y += 1000.0f;
                getPathGroundHeight(mPosition, &mPosition.y);
                field_0x3668[0] = mPosition;
                field_0x3668[1] = mPosition;
                field_0x3714 = field_0x3718 = field_0x371C = field_0x37A8 = mPosition.y;
                mPath.execute(800.0f, nullptr);
                mRotation.y = mAngle.y = mTargetAngleY = cLib::targetAngleY(mPosition, mPath.mCurrentPoint);
                mVec3_c linkPos(-2334.9534f, 100000.0f, -1765.5398f);
                getPathGroundHeight(linkPos, &linkPos.y);
                mAng3_c linkAng(0, cLib::targetAngleY(linkPos, mPosition), 0);
                dAcPy_c::LINK->setPosRot(&linkPos, &linkAng, true, 0, 0);
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
            }
            mFlowMgr2.checkFinished();
            if (mFlowMgr2.fn_800C40F0()) {
                dAcNpcOim_c *impa = mImpa.get();
                if (impa != nullptr) {
                    mPath2.initWithPathId(0xE, mRoomID, false);
                    const Vec *v0 = mPath2.getPoint(0);
                    mVec3_c p0(v0->x, v0->y, v0->z);
                    const Vec *v1 = mPath2.getPoint(1);
                    mVec3_c p1(v1->x, v1->y, v1->z);
                    mAng3_c ang(0, cLib::targetAngleY(p0, p1), 0);
                    fn_82_1AF0(impa, p0, ang);
                    impa->acNpc_vt_0x120(1, 1);
                    impa->acNpc_vt_0x124(1, 1);
                }
                mCamTarget.set(-2271.129f, 263.8f, -1717.296f);
                mCamEye.set(-2269.68f, 294.415f, -2086.032f);
                mCamFovy = 68.603f;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                setAnmRate(1.0f);
                fn_120_1490(false);
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                dScGame_c::getCamera(0)->fn_8019EA70(true);
                mMdl.update();
                EventManager::finishEvent(this, nullptr);
                dBgS::GetInstance()->Regist(&mBgW, this);
                mLinkedSph[0].ClrCoSet();
                mStateMgr.changeState(StateID_Walk);
            }
            break;
        case 10: {
            dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
            dScGame_c::getCamera(0)->fn_8019EA70(true);
            mMdl.fn_120_4D40(3, m3d::PLAY_MODE_4, 0.0f);
            mMdl.fn_120_6480(3);
            static s32 sTilt = 0;
            mMdl.field_0x1368 = mMdl.field_0x136A = mFootTiltR = mFootTiltL = sTilt;
            mMdl.update();
            mStateMgr.changeState(StateID_Walk);
            EventManager::finishEvent(this, nullptr);
            break;
        }
    }
    if (field_0x788C > 0 && EventManager::fn_800A0B80()) {
        if (field_0x788C >= 9) {
            fn_800C3E60(&mFlowMgr2);
        }
        SceneflagManager::sInstance->unsetFlag(mRoomID, 0xCD);
        setLightBlend(2, 1);
        mCamTarget.set(-2271.129f, 263.8f, -1717.296f);
        mCamEye.set(-2269.68f, 294.415f, -2086.032f);
        mCamFovy = 68.603f;
        dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
        dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
        dAcNpcOim_c *impa = mImpa.get();
        if (impa != nullptr) {
            mPath2.initWithPathId(0xE, mRoomID, false);
            const Vec *v0 = mPath2.getPoint(0);
            mVec3_c p0(v0->x, v0->y, v0->z);
            const Vec *v1 = mPath2.getPoint(1);
            mVec3_c p1(v1->x, v1->y, v1->z);
            mAng3_c ang(0, cLib::targetAngleY(p0, p1), 0);
            fn_82_1AF0(impa, p0, ang);
            impa->acNpc_vt_0x120(1, 1);
            impa->acNpc_vt_0x124(1, 1);
        }
        mPath.mRail.setPointIdx(7);
        mPath.getPoint(6, mOldPosition);
        mPosition = mOldPosition;
        addPolarXZ(mPosition, mAng(cM::atan2s(mPosition.x, mPosition.z)), 100.0f);
        mPosition.y += 1000.0f;
        getPathGroundHeight(mPosition, &mPosition.y);
        field_0x3668[0] = mPosition;
        field_0x3668[1] = mPosition;
        field_0x3714 = field_0x3718 = field_0x371C = field_0x37A8 = mPosition.y;
        mPath.execute(800.0f, nullptr);
        mRotation.y = mAngle.y = mTargetAngleY = cLib::targetAngleY(mPosition, mPath.mCurrentPoint);
        mVec3_c linkPos(-2334.9534f, 100000.0f, -1765.5398f);
        getPathGroundHeight(linkPos, &linkPos.y);
        mAng3_c linkAng(0, cLib::targetAngleY(linkPos, mPosition), 0);
        dAcPy_c::LINK->setPosRot(&linkPos, &linkAng, true, 0, 0);
        field_0x382E = true;
        field_0x3714 = field_0x3718 = field_0x371C = field_0x37A8 = mPosition.y;
        if (mGroundCover.get() != nullptr) {
            mGroundCover.get()->field_0x685 = 1;
        }
        if (mRefs[0].get() != nullptr) {
            fn_127_140D0(mRefs[0].get(), 0);
        }
        dBgS::GetInstance()->Regist(&mBgW, this);
        mLinkedSph[0].ClrCoSet();
        SceneflagManager::sInstance->setFlag(mRoomID, 10);
        mMdl.field_0x1364 = 3;
        fn_120_1490(false);
        if (field_0x3832) {
            dLytBossCaption_c::GetInstance()->unk_inline1();
            field_0x3832 = false;
        }
        dBgS::GetInstance()->Regist(&mBgW, this);
        mLinkedSph[0].ClrCoSet();
        mMdl.fn_120_4D40(0, m3d::PLAY_MODE_4, 0.0f);
        field_0x788C = 10;
    }
}
void dAcBBigBoss_c::finalizeState_AppearDemo() {
    manageFlagsDyingToImprisoned();
    mCamFovy = 70.0f;
    EventManager::finishEvent(this, nullptr);
    field_0x3832 = false;
    dScGame_c::getCamera(0)->fn_8019EA70(true);
}
void dAcBBigBoss_c::initializeState_Wait() {
    mMdl.fn_120_4D40(0, m3d::PLAY_MODE_4, 20.0f);
    mMdl.fn_120_6480(0);
    mSpeed = 0.0f;
}
void dAcBBigBoss_c::executeState_Wait() {
    fn_121_12BE0(mTargetAngleY);
}
void dAcBBigBoss_c::finalizeState_Wait() {}
void dAcBBigBoss_c::initializeState_Walk() {
    setWalkAnm();
    resetTurn();
}
void dAcBBigBoss_c::executeState_Walk() {
    if (fn_121_13800()) {
        mStateMgr.changeState(StateID_Reach);
    } else if (isFootDown() && field_0x382C) {
        mStateMgr.changeState(StateID_FootRecover);
    } else if (!fn_121_138C0()) {
        if (isFootDown()) {
            setWalkAnm();
        }
        fn_120_9BD0(906.25f);
    }
}
void dAcBBigBoss_c::finalizeState_Walk() {
    finalizeWalk();
}
void dAcBBigBoss_c::initializeState_Reach() {
    setWalkAnm();
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBossReach", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    if (fn_120_8860()) {
        for (int i = 1; i < 5; i++) {
            resetHitPart(i);
        }
    }
    if (fn_120_87D0()) {
        for (int i = 5; i < 9; i++) {
            resetHitPart(i);
        }
    }
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_Reach() {
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBossReach")) {
                mMdl.fn_120_4D40(0x17, m3d::PLAY_MODE_4, 0.0f);
                mMdl.fn_120_6480(0x17);
                mCamTarget.set(50.038f, 8736.609f, 5652.292f);
                mCamEye.set(-31.218f, 7668.316f, 7566.191f);
                mPosition.set(1594.0f, 7600.0f, 4848.0f);
                if (mImpa.get() != nullptr) {
                    mRotation.y = cLib::targetAngleY(mPosition, mImpa.get()->mPosition);
                }
                static s32 sTilt = 0;
                mMdl.field_0x1368 = mMdl.field_0x136A = mFootTiltR = mFootTiltL = sTilt;
                field_0x3718 = field_0x371C = mPosition.y;
                dAcPy_c *link = dAcPy_c::LINK;
                link->vt_0x2AC();
                link->triggerMoveEventMaybe(1, 0, 0, nullptr, mAng(0), 0, 0);
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                mFlowMgr2.triggerEntryPoint(500, 0x23, 0, 0);
                mVec3_c linkPos(0.0f, 0.0f, 0.0f);
                addPolarXZ(linkPos, mAng(0), 500.0f);
                dAcPy_c::LINK->setPosRot(&linkPos, &mAng3_c(0, 0, 0), true, 0, 0);
                if (mImpa.get() != nullptr) {
                    mImpa.get()->acNpc_vt_0x120(0x10, 1);
                }
                field_0x788C = 3;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBossReach", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 3:
            if (!mFlowMgr2.fn_800C40F0()) {
                mFlowMgr2.checkFinished();
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(100.0f)) {
                dAcPy_c::LINK->doGameOver();
                field_0x788C = 4;
            } else {
                mTimer--;
            }
            break;
        case 4:
            dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
            dRumble_c::start(dRumble_c::sRumblePreset7, 1);
            break;
    }
}
void dAcBBigBoss_c::finalizeState_Reach() {}
void dAcBBigBoss_c::initializeState_Turn() {
    mTurnDir = (s16)(mTargetAngleY - mRotation.y) > 0 ? 1 : -1;
    setWalkAnm();
    fn_120_9C20();
}
void dAcBBigBoss_c::executeState_Turn() {
    if (!fn_121_138C0()) {
        fn_120_9C90(906.25f);
        if (isFootDown()) {
            s16 diff = labs((s16)(mRotation.y - mTargetAngleY));
            if (diff < 0x71C && fn_121_13800()) {
                mStateMgr.changeState(StateID_Reach);
                return;
            }
            if (diff < 0x71C) {
                mStateMgr.changeState(StateID_Walk);
                return;
            }
        }
        if (mMdl.getAnmChr2(1)->checkFrame(119.0f)) {
            mTurnDir = (s16)(mTargetAngleY - mRotation.y) > 0 ? 1 : -1;
            setWalkAnm();
        }
    }
}
void dAcBBigBoss_c::finalizeState_Turn() {
    finalizeTurn();
}
void dAcBBigBoss_c::initializeState_ImpaAdvice() {
    initImpaAdvice();
}
void dAcBBigBoss_c::executeState_ImpaAdvice() {
    if (fn_120_B2E0()) {
        fn_121_12BE0(mTargetAngleY);
    }
}
void dAcBBigBoss_c::finalizeState_ImpaAdvice() {
    finalizeImpaAdvice();
}
void dAcBBigBoss_c::initializeState_ShakeHead() {
    mMdl.playAnmIfChanged(0, 0xB, m3d::PLAY_MODE_4, 5.0f);
    mMdl.playAnmIfChanged(1, 0xB, m3d::PLAY_MODE_4, 30.0f);
    mMdl.getAnmChr(0)->setRate(1.0f);
    mMdl.getAnmChr(1)->setRate(1.0f);
    mMdl.fn_120_6480(0xB);
}
void dAcBBigBoss_c::executeState_ShakeHead() {
    if (mMdl.getAnmChr2(0)->checkFrame(65.0f)) {
        mLinkedSph[0].OnCoSet();
        fn_120_9D80(80.0f, 35.0f);
    } else if (mMdl.getAnmChr2(0)->isStop()) {
        fn_121_12BE0(mTargetAngleY);
    }
}
void dAcBBigBoss_c::finalizeState_ShakeHead() {
    mLinkedSph[0].ClrCoSet();
    fn_120_9E70();
}
void dAcBBigBoss_c::initializeState_HeadDamage() {
    mMdl.playAnmIfChanged(0, 0xA, m3d::PLAY_MODE_4, 5.0f);
    mMdl.playAnmIfChanged(1, 0xA, m3d::PLAY_MODE_4, 30.0f);
    mMdl.getAnmChr(0)->setRate(1.0f);
    mMdl.getAnmChr(1)->setRate(1.0f);
    mMdl.fn_120_6480(0xA);
}
void dAcBBigBoss_c::executeState_HeadDamage() {
    if (mMdl.getAnmChr2(0)->isStop()) {
        if (mHitParts[0].mHp <= 0) {
            field_0x7890 = 8;
            mStateMgr.changeState(StateID_Evacuation);
        } else {
            mVec3_c offset(250.0f, 300.0f, 2000.0f);
            s32 ang = cM::atan2s(mPosition.x, mPosition.z);
            offset.rotY(mAng(ang - 0x8000));
            mMdl.getNodePos(NODE_HEAD, &mCamTarget);
            mCamEye = mCamTarget + offset;
            if (mPath.mRail.getPointIdx() >= 0x30) {
                mStateMgr.changeState(StateID_HeadRecover);
            } else {
                mStateMgr.changeState(StateID_FrontFall);
            }
        }
    }
}
void dAcBBigBoss_c::finalizeState_HeadDamage() {}
void dAcBBigBoss_c::initializeState_HeadDamageThrow() {
    mMdl.playAnmIfChanged(0, 0xA, m3d::PLAY_MODE_4, 5.0f);
    mMdl.playAnmIfChanged(1, 0xA, m3d::PLAY_MODE_4, 30.0f);
    mMdl.getAnmChr(0)->setRate(1.0f);
    mMdl.getAnmChr(1)->setRate(1.0f);
    mMdl.fn_120_6480(0xA);
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBHDTH", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    mVec3_c offset(72.948486f, 2322.1733f, 819.20496f);
    offset.rotY(mRotation.y);
    mCamTarget = mPosition;
    mCamTarget += offset;
    mVec3_c eyeOffset(-735.0f, 320.0f, 402.0f);
    eyeOffset.rotY(mRotation.y);
    mCamEye = mCamTarget + eyeOffset;
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_HeadDamageThrow() {
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBHDTH")) {
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                if (field_0x3828) {
                    fn_120_7890(0x2B);
                    dAcPy_c::LINK->vt_0x2AC();
                    dAcPy_c::LINK->triggerMoveEventMaybe(0x19, 5, 0, nullptr, mAng(0), 0, 0);
                }
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
                field_0x788C = 1;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBHDTH", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->isStop()) {
                mMdl.playAnmIfChanged(0, 0xB, m3d::PLAY_MODE_4, 5.0f);
                mMdl.playAnmIfChanged(1, 0xB, m3d::PLAY_MODE_4, 30.0f);
                mMdl.getAnmChr(0)->setRate(1.0f);
                mMdl.getAnmChr(1)->setRate(1.0f);
                mMdl.fn_120_6480(0xB);
                field_0x788C = 2;
            }
            break;
        case 2: {
            f32 frame = mMdl.getAnmChr2(0)->getFrame();
            if (20.0f <= frame && frame <= 42.0f) {
                mVec3_c offset(-735.0f, 320.0f, 402.0f);
                offset.rotY(mRotation.y);
                offset *= 1.0f - ((frame - 20.0f) / 22.0f) / 6.0f;
                mCamEye = mCamTarget + offset;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            } else if (57.0f < frame && frame < 75.0f) {
                mVec3_c offset(-735.0f, 320.0f, 402.0f);
                offset.rotY(mRotation.y);
                field_0x3760 += offset * field_0x37AC;
                field_0x37AC *= 0.98f;
                mCamEye = mCamTarget + field_0x3760;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            }
            if (mMdl.getAnmChr2(0)->checkFrame(57.0f)) {
                s32 extra = 0;
                field_0x3760 = mCamEye;
                field_0x3760 -= mCamTarget;
                field_0x37AC = 0.043f + 0.001f * extra;
                field_0x3754 = mCamTarget;
            } else if (mMdl.getAnmChr2(0)->checkFrame(62.0f)) {
                fn_120_9D80(80.0f, 35.0f);
            } else if (mMdl.getAnmChr2(0)->checkFrame(94.0f)) {
                if (field_0x3830) {
                    dAcPy_c::LINK->vt_0x2AC();
                    dAcPy_c::LINK->triggerMoveEventMaybe(0x13, 1, 0, nullptr, mAng(0), 0, 0);
                }
            } else if (mMdl.getAnmChr2(0)->isStop()) {
                if (mPath.mRail.getPointIdx() >= 0x30) {
                    field_0x3831 = true;
                    mStateMgr.changeState(StateID_HeadRecover);
                } else {
                    fn_120_D5F0(0);
                    mStateMgr.changeState(StateID_FrontFall);
                }
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
            }
            mLinkPos = dAcPy_c::LINK->mPosition;
            break;
        }
    }
}
void dAcBBigBoss_c::finalizeState_HeadDamageThrow() {
    fn_120_9E70();
}
void dAcBBigBoss_c::initializeState_HeadPain() {
    mMdl.playAnmIfChanged(0, 0xA, m3d::PLAY_MODE_4, 5.0f);
    mMdl.playAnmIfChanged(1, 0xA, m3d::PLAY_MODE_4, 30.0f);
    mMdl.getAnmChr(0)->setRate(1.0f);
    mMdl.getAnmChr(1)->setRate(1.0f);
    mMdl.fn_120_6480(0xA);
}
void dAcBBigBoss_c::executeState_HeadPain() {
    if (mMdl.getAnmChr2(0)->isStop()) {
        fn_121_12BE0(mTargetAngleY);
    }
}
void dAcBBigBoss_c::finalizeState_HeadPain() {}
void dAcBBigBoss_c::initializeState_StunPain() {
    mMdl.fn_120_4C30(0xF, m3d::PLAY_MODE_4, 5.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0xF);
}
void dAcBBigBoss_c::executeState_StunPain() {
    if (mMdl.isAnmStopped()) {
        mStateMgr.changeState(StateID_StunWait);
    }
}
void dAcBBigBoss_c::finalizeState_StunPain() {}
void dAcBBigBoss_c::initializeState_HeadRecover() {
    setAnmRate(0.0f);
    mTimer = 30;
    if (!field_0x3831) {
        {
            static volatile u32 FLAGS_1 = 0x00000001;
            static u32 FLAGS_2 = 0x00100001;
            u32 f1 = FLAGS_1;
            u32 f2 = FLAGS_2;
            Event event = Event("BBHDRC", 100, f2 & ~f1, nullptr, nullptr);
            EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
        }
        fn_120_D720();
        mVec3_c offset(72.948486f, 2322.1733f, 819.20496f);
        offset.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
        mCamTarget = mPosition;
        mCamTarget += offset;
        mCamEye = mCamTarget;
        addPolarXZ(mCamEye, mAng(mMdl.getHairCallback().field_0x38 + mRotation.y - 0x1964), 1270.0f);
        mCamEye.y += 200.0f;
    }
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_HeadRecover() {
    switch (field_0x788C) {
        case 0:
            if (field_0x3831 || EventManager::isInEvent(this, "BBHDRC")) {
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                field_0x3754.set(400.0f, 1600.0f, 1050.0f);
                field_0x3754.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
                field_0x3754 += mPosition;
                field_0x3760 = field_0x3754;
                addPolarXZ(field_0x3760, mAng(mRotation.y - 0x251C), 1480.0f);
                field_0x3760.y += 30.0f;
                field_0x3708 = cLib::targetAngleY(mCamEye, field_0x3760);
                field_0x370A = cLib::targetAngleY(mCamEye, field_0x3754);
                field_0x3710 = 0.021964265f * (field_0x3760.y - mCamEye.y);
                field_0x370C = 0.021964265f * (field_0x3754.y - mCamTarget.y);
                field_0x37AC = 0.021964265f * mCamEye.absXZTo(field_0x3760);
                field_0x37B0 = 0.021964265f * mCamTarget.absXZTo(field_0x3754);
                mTimer = 40;
                mMdl.fn_120_4D40(0x19, m3d::PLAY_MODE_4, 10.0f);
                setAnmRate(1.0f);
                mMdl.fn_120_6480(0x19);
                field_0x37A0 = 2.5f;
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
                field_0x788C = 4;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBHDRC", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 4:
            fn_121_13D20();
            if (mMdl.isAnmStopped()) {
                if (field_0x3831) {
                    fn_120_D5F0(0);
                } else {
                    fn_120_D750();
                }
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                bool lastHit = field_0x3820 == 0 && mHitParts[0].mHp <= 1;
                if (lastHit) {
                    field_0x3820++;
                    fn_121_12BE0(mTargetAngleY);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
            }
            break;
    }
}
void dAcBBigBoss_c::finalizeState_HeadRecover() {
    field_0x3831 = false;
    EventManager::finishEvent(this, nullptr);
}
void dAcBBigBoss_c::initializeState_Attack() {
    if (field_0x7890 == 3 || field_0x7890 == 5) {
        field_0x788C = 1;
        mTurnStep = 0x5B;
        if (field_0x7890 == 5) {
            mMdl.fn_120_4D40(6, m3d::PLAY_MODE_4, 40.0f);
        } else {
            mMdl.fn_120_4D40(6, m3d::PLAY_MODE_4, 10.0f);
        }
        if (field_0x3820 == 1) {
            setAnmRate(1.5f);
        } else {
            setAnmRate(1.0f);
        }
        mMdl.fn_120_6480(6);
    } else if (field_0x7890 == 4 || field_0x7890 == 6) {
        field_0x788C = 0;
        mTurnStep = 0x5B;
        if (field_0x7890 == 6) {
            mMdl.fn_120_4D40(7, m3d::PLAY_MODE_4, 40.0f);
        } else {
            mMdl.fn_120_4D40(7, m3d::PLAY_MODE_4, 10.0f);
        }
        if (field_0x3820 == 1) {
            setAnmRate(1.5f);
        } else {
            setAnmRate(1.0f);
        }
        mMdl.fn_120_6480(7);
    } else if (mMdl.getField_0x1370()) {
        field_0x788C = 1;
        mTurnStep = 0x5B;
        mMdl.fn_120_4D40(6, m3d::PLAY_MODE_4, 10.0f);
        if (field_0x3820 == 1) {
            setAnmRate(1.5f);
        } else {
            setAnmRate(1.0f);
        }
        mMdl.fn_120_6480(6);
    } else {
        field_0x788C = 0;
        mTurnStep = 0x5B;
        mMdl.fn_120_4D40(7, m3d::PLAY_MODE_4, 10.0f);
        if (field_0x3820 == 1) {
            setAnmRate(1.5f);
        } else {
            setAnmRate(1.0f);
        }
        mMdl.fn_120_6480(7);
    }
    mAttackCount = -1;
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_Attack() {
    if (mMdl.getAnmChr2(1)->checkFrame(160.0f)) {
        field_0x788C = 1;
    }
    if (mMdl.getAnmChr2(1)->isStop()) {
        if (mAttackCount >= 0) {
            mMdl.fn_120_4D40(0, m3d::PLAY_MODE_4, 10.0f);
            if (mAttackCount == 0) {
                if (fn_120_8860()) {
                const mVec3_c &linkPos = dAcPy_c::LINK->mPosition;
                mVec3_c d = mPosition - linkPos;
                if (d.squareMagXZ() < 2250000.0f && nw4r::math::FAbs(mPosition.y - linkPos.y) < 700.0f) {
                    field_0x7890 = 4;
                    mStateMgr.changeState(StateID_Attack);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
                } else {
                const mVec3_c &linkPos = dAcPy_c::LINK->mPosition;
                mVec3_c d = mPosition - linkPos;
                if (d.squareMagXZ() < 2250000.0f && nw4r::math::FAbs(mPosition.y - linkPos.y) < 700.0f) {
                    field_0x7890 = 3;
                    mStateMgr.changeState(StateID_Attack);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
                }
            } else {
                if (fn_120_87D0()) {
                const mVec3_c &linkPos = dAcPy_c::LINK->mPosition;
                mVec3_c d = mPosition - linkPos;
                if (d.squareMagXZ() < 2250000.0f && nw4r::math::FAbs(mPosition.y - linkPos.y) < 700.0f) {
                    field_0x7890 = 3;
                    mStateMgr.changeState(StateID_Attack);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
                } else {
                const mVec3_c &linkPos = dAcPy_c::LINK->mPosition;
                mVec3_c d = mPosition - linkPos;
                if (d.squareMagXZ() < 2250000.0f && nw4r::math::FAbs(mPosition.y - linkPos.y) < 700.0f) {
                    field_0x7890 = 4;
                    mStateMgr.changeState(StateID_Attack);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
                }
            }
        } else {
            fn_121_12BE0(mTargetAngleY);
        }
    }
}
void dAcBBigBoss_c::finalizeState_Attack() {
    finalizeAttack();
}
void dAcBBigBoss_c::initializeState_FrontFall() {
    mMdl.fn_120_4D40(0x11, m3d::PLAY_MODE_4, 10.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0x11);
    mTimer = 60;
    mVec3_c pos(0.0f, 0.0f, 1700.0f);
    pos.rotY(mRotation.y);
    pos += mPosition;
    pos.y += 400.0f;
    getPathGroundHeight(pos, &pos.y);
    if (!dBgS_ObjLinChk::LineCross(&pos, &mPosition, nullptr) || !dBgS_ObjLinChk::ChkWall()) {
        pos -= mPosition;
        mFallAngleX = pos.atan2sXZ_Y();
    } else {
        static s32 sFallAngle = 0;
        mFallAngleX = sFallAngle;
    }
    dBgS::GetInstance()->Release(&mBgW);
    mAngle.y = mRotation.y;
    mSpeed = 0.0f;
}
void dAcBBigBoss_c::executeState_FrontFall() {
    f32 frame = mMdl.getAnmChr2(0)->getFrame();
    if (58.0f <= frame && frame <= 93.0f) {
        mSpeed = 120.0f / 7.0f;
        if (frame < 72.0f) {
            sLib::chaseAngle(&mRotation.x.mVal, mFallAngleX, labs((s16)(mFallAngleX - mRotation.x)) / (72.0f - frame));
        }
    } else {
        mSpeed = 0.0f;
    }
    if (mMdl.isAnmStopped()) {
        mStateMgr.changeState(StateID_Rush);
    }
}
void dAcBBigBoss_c::finalizeState_FrontFall() {
    mGravity = 0.0f;
    mVelocity.y = 0.0f;
}
void dAcBBigBoss_c::initializeState_Rush() {
    mMdl.fn_120_4D40(0x12, m3d::PLAY_MODE_4, 0.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0x12);
    bool lastHit = field_0x3820 == 0 && mHitParts[0].mHp <= 1;
    if (lastHit || field_0x3820 != 0) {
        mTimer = (0x31 - mPath.mRail.getPointIdx()) * 9 + 300;
    } else {
        mTimer = 312;
    }
    static s32 sHairAngleL = 0;
    field_0x36FC = sHairAngleL;
    static s32 sHairAngleR = 0;
    field_0x36FE = sHairAngleR;
    mAngle.y = mRotation.y;
    field_0x78A4 = 0;
    mSpeed = sSubMdlTable1.mParams[137];
    mPath.init(&field_0x36A4);
    mPath.execute(300.0f, &field_0x36A4);
    mTargetAngleY = cLib::targetAngleY(mPosition, mPath.mCurrentPoint);
    dSndBgmMgr_c::GetInstance()->fn_80372C50(0x1000);
}
void dAcBBigBoss_c::executeState_Rush() {
    if (mPath.mRail.getPointIdx() >= 0x31) {
        f32 frame = mMdl.getAnmChr2(0)->getFrame();
        s32 left = mMdl.getAnmChr2(0)->getEndFrame() - frame;
        if (mTimer > (s16)left) {
            mTimer = left;
        }
    }
    fn_120_97B0(1, 906.25f);
    mVec3_c head;
    mMdl.getNodePos(NODE_HEAD, &head);
    getPathGroundHeight(head, &head.y);
    mVec3_c a;
    mVec3_c b;
    vt_0x98(&a);
    vt_0x9C(&b);
    a.set((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f, (a.z + b.z) * 0.5f);
    getPathGroundHeight(a, &a.y);
    if (!dBgS_ObjLinChk::LineCross(&head, &a, nullptr) || !dBgS_ObjLinChk::ChkWall()) {
        head -= a;
        sLib::chaseAngle(&mRotation.x.mVal, head.atan2sXZ_Y(), 0xB6);
    }
    int diff = mTargetAngleY - mAngle.y;
    mTurnStep = 0x111;
    if (field_0x78A4 == 0 || mTurnDir * (s16)diff >= 0) {
        mTurnDir = (s16)diff > 0 ? 1 : -1;
        s16 prev = mAngle.y;
        sLib::chaseAngle(&mAngle.y.mVal, mTargetAngleY, mTurnStep);
        field_0x36FE = -field_0x36FC;
        mRotation.y += field_0x36FC;
        field_0x36FC = mAngle.y - prev;
        field_0x78A4 = 5;
    } else {
        field_0x78A4--;
    }
    mMdl.getHairCallback().field_0x38 = field_0x36FC;
    mMdl.getHairCallback().field_0x3C = -field_0x36FE;
    if (mTimer == 0) {
        mStateMgr.changeState(StateID_Rise);
        return;
    }
    f32 maxSpeed = sSubMdlTable1.mParams[137];
    if (field_0x3820 != 0) {
        maxSpeed = sSubMdlTable1.mParams[138];
    }
    if (mTimer < 24) {
        sLib::chase(&mSpeed, 0.0f, mSpeed / mTimer);
        setAnmRate(0.5f + (mSpeed / maxSpeed) * 0.5f);
    } else if (mTimer < 150) {
        sLib::chase(&mSpeed, maxSpeed / 3.0f, (mSpeed - maxSpeed / 3.0f) / mTimer);
        setAnmRate(0.5f + (mSpeed / maxSpeed) * 0.5f);
    } else {
        sLib::chase(&mSpeed, maxSpeed, maxSpeed / 10.0f);
    }
    mTimer--;
}
void dAcBBigBoss_c::finalizeState_Rush() {
    dSndBgmMgr_c::GetInstance()->fn_80372CE0(0x1000);
}
void dAcBBigBoss_c::initializeState_Rise() {
    mMdl.fn_120_4D40(0x13, m3d::PLAY_MODE_4, 20.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0x13);
    mAngle.y = mRotation.y - 0x8000;
    if (field_0x3730 > 0) {
        for (int j = 0, i = 5; i < 9; i++, j++) {
            resetHitPart(i);
            startToeSound(1, j);
        }
        for (int i = 1, j = 0; i < 5; i++, j++) {
            resetHitPart(i);
            startToeSound(0, j);
        }
    }
    mTimer = 60;
    mSpeed = 0.0f;
    mGravity = 0.0f;
}
void dAcBBigBoss_c::executeState_Rise() {
    f32 frame = mMdl.getAnmChr2(0)->getFrame();
    if (23.0f <= frame && frame <= 58.0f) {
        f32 rest = 58.0f - mMdl.getAnmChr2(0)->getFrame();
        if (rest < 1.0f) {
            rest = 1.0f;
        }
        sLib::chaseAngle(&mRotation.x.mVal, 0, labs(mRotation.x) / rest);
        mSpeed = 25.103714f;
    } else {
        mSpeed = 0.0f;
    }
    frame = mMdl.getAnmChr2(0)->getFrame();
    f32 end = mMdl.getAnmChr2(0)->getEndFrame();
    sLib::chaseAngle(&field_0x36FC, 0, labs(field_0x36FC) / (end - frame));
    frame = mMdl.getAnmChr2(0)->getFrame();
    end = mMdl.getAnmChr2(0)->getEndFrame();
    sLib::chaseAngle(&field_0x36FE, 0, labs(field_0x36FE) / (end - frame));
    mMdl.getHairCallback().field_0x38 = field_0x36FC;
    mMdl.getHairCallback().field_0x3C = -field_0x36FE;
    if (mMdl.isAnmStopped()) {
        mAngle.y = mRotation.y;
        if (field_0x3730 <= 0) {
            mStateMgr.changeState(StateID_HeadRecover);
        } else {
            mPath.init(nullptr);
            mPath.execute(800.0f, nullptr);
            mTargetAngleY = cLib::targetAngleY(mPosition, mPath.mCurrentPoint);
            fn_121_12BE0(mTargetAngleY);
        }
    }
}
void dAcBBigBoss_c::finalizeState_Rise() {
    mLinkedSph[0].ClrCoSet();
    dBgS::GetInstance()->Regist(&mBgW, this);
}
void dAcBBigBoss_c::initializeState_Tied() {
    mMdl.fn_120_4D40(0x14, m3d::PLAY_MODE_4, 10.0f);
    setAnmRate(5.0f);
    mMdl.fn_120_6480(0x14);
    mMdl.mMdl.fn_800C3500();
    mTimer = 60;
}
void dAcBBigBoss_c::executeState_Tied() {
    if (mTimer == 0) {
        mPath.init(nullptr);
        mPath.execute(800.0f, nullptr);
        mTargetAngleY = cLib::targetAngleY(mPosition, mPath.mCurrentPoint);
        fn_121_12BE0(mTargetAngleY);
    } else {
        mTimer--;
    }
}
void dAcBBigBoss_c::finalizeState_Tied() {}
void dAcBBigBoss_c::initializeState_LevelUp() {
    mMdl.fn_120_4C30(0x18, m3d::PLAY_MODE_4, 10.0f);
    mMdl.fn_120_6480(0x18);
    mCamFovy = 70.0f;
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBossLevelUp", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    static mVec3_c sTargetOffset(0.0f, 2023.4f, 0.0f);
    cLib::offsetPos(mCamTarget, mPosition, mRotation.y, sTargetOffset);
    static mVec3_c sEyeOffset(0.0f, 2000.0f, 2023.4f);
    cLib::offsetPos(mCamEye, mPosition, mRotation.y, sEyeOffset);
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_LevelUp() {
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBossLevelUp")) {
                dAcPy_c *link = dAcPy_c::LINK;
                link->vt_0x2AC();
                link->triggerMoveEventMaybe(1, 0, 0, nullptr, mAng(0), 0, 0);
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                field_0x788C = 1;
                mTimer = 30;
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBossLevelUp", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1:
            if (mMdl.getAnmChr2(0)->getFrame() > 25.0f) {
                f32 rest = 41.0f - mMdl.getAnmChr2(0)->getFrame();
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c target(0.0f, 1187.5f, 0.0f);
                target.rotY(mRotation.y);
                target += mPosition;
                mCamTarget += (target - mCamTarget) * (1.0f / rest);
                f32 t = 61.0f - mMdl.getAnmChr2(0)->getFrame();
                mVec3_c a(0.0f, 765.6f, 2023.4f);
                mVec3_c b(0.0f, 765.6f, 2467.2f);
                mVec3_c eyeOffset = a * t * (1.0f / 36.0f) + b * (1.0f - t / 36.0f);
                eyeOffset.rotY(mRotation.y);
                mCamEye = mCamTarget + eyeOffset;
                mCamEye.y = 2000.0f + mPosition.y;
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(41.0f)) {
                mMtx_c mtx;
                PSMTXTrans(mtx, 0.5f, 0.5f, 0.0f);
                mMtx_c scale;
                PSMTXScale(scale, 0.95f, 0.95f, 0.0f);
                PSMTXConcat(mtx, scale, mtx);
                mMtx_c trans;
                PSMTXTrans(trans, -0.5f, -0.5f, 0.0f);
                PSMTXConcat(mtx, trans, mtx);
                dStageMgr_c::GetInstance()->procfn_800192F0(0x96, mtx, 0x50);
                mTimer = 5;
                field_0x788C = 2;
            }
            break;
        case 2:
            if (mMdl.getAnmChr2(0)->getFrame() <= 61.0f) {
                f32 rest = 61.0f - mMdl.getAnmChr2(0)->getFrame();
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c eye(0.0f, 765.6f, 2467.2f);
                eye.rotY(mRotation.y);
                eye += mCamTarget;
                mCamEye += (eye - mCamEye) * (1.0f / rest);
                mCamEye.y = 2000.0f + mPosition.y;
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(102.0f)) {
                field_0x788C = 3;
            }
            if (--mTimer == 0) {
                mTimer = 5;
                dRumble_c::start(dRumble_c::sRumblePreset4, 1);
            }
            break;
        case 3:
            if (mMdl.getAnmChr2(0)->getFrame() <= 131.0f) {
                f32 rest = 151.0f - mMdl.getAnmChr2(0)->getFrame();
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c target(0.0f, 2423.4f, 0.0f);
                target.rotY(mRotation.y);
                target += mPosition;
                mCamTarget += (target - mCamTarget) * (1.0f / rest);
                mVec3_c eye(0.0f, 1187.5f, 2467.2f);
                eye.rotY(mRotation.y);
                eye += mCamTarget;
                mCamEye += (eye - mCamEye) * (1.0f / rest);
                mCamEye.y = 2000.0f + mPosition.y;
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.isAnmStopped()) {
                field_0x3820++;
                fn_121_12BE0(mTargetAngleY);
                EventManager::finishEvent(this, nullptr);
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
            }
            break;
    }
}
void dAcBBigBoss_c::finalizeState_LevelUp() {
    EventManager::finishEvent(this, nullptr);
}
void dAcBBigBoss_c::initializeState_FootBroken() {
    if (field_0x7894 == 1) {
        if (mMdl.getAnmId(0) == 6 || mMdl.getAnmId(0) == 7) {
            mMdl.playAnmIfChanged(0, 9, m3d::PLAY_MODE_4, 10.0f);
            mMdl.playAnmIfChanged(1, 9, m3d::PLAY_MODE_4, 10.0f);
        } else {
            mMdl.playAnmIfChanged(0, 9, m3d::PLAY_MODE_4, 10.0f);
            mMdl.playAnmIfChanged(1, 9, m3d::PLAY_MODE_4, 30.0f);
        }
        setAnmRate(1.0f);
        mMdl.fn_120_6480(9);
    } else {
        if (mMdl.getAnmId(0) == 6 || mMdl.getAnmId(0) == 7) {
            mMdl.playAnmIfChanged(0, 8, m3d::PLAY_MODE_4, 10.0f);
            mMdl.playAnmIfChanged(1, 8, m3d::PLAY_MODE_4, 10.0f);
        } else {
            mMdl.playAnmIfChanged(0, 8, m3d::PLAY_MODE_4, 10.0f);
            mMdl.playAnmIfChanged(1, 8, m3d::PLAY_MODE_4, 30.0f);
        }
        setAnmRate(1.0f);
        mMdl.fn_120_6480(8);
    }
}
void dAcBBigBoss_c::executeState_FootBroken() {
    if (mMdl.isAnmStopped()) {
        s32 type = -1;
        if (fn_120_87D0()) {
            type = 3;
        } else if (fn_120_8860()) {
            type = 4;
        } else {
            switch (field_0x7894) {
                case 0: type = 3; break;
                case 1: type = 4; break;
            }
        }
        const mVec3_c &linkPos = dAcPy_c::LINK->mPosition;
        if (type >= 2 && !checkField_0x3820()) {
            if (type == 3) {
                mVec3_c d = mPosition - linkPos;
                if (d.squareMagXZ() < 2250000.0f && nw4r::math::FAbs(mPosition.y - linkPos.y) < 700.0f) {
                    field_0x7890 = type;
                    mStateMgr.changeState(StateID_Attack);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
            } else {
                mVec3_c d = mPosition - linkPos;
                if (d.squareMagXZ() < 2250000.0f && nw4r::math::FAbs(mPosition.y - linkPos.y) < 700.0f) {
                    field_0x7890 = type;
                    mStateMgr.changeState(StateID_Attack);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
            }
        } else {
            fn_121_12BE0(mTargetAngleY);
        }
    }
}
void dAcBBigBoss_c::finalizeState_FootBroken() {}
void dAcBBigBoss_c::initializeState_FootRecover() {
    mMdl.playAnmIfChanged(0, 0, m3d::PLAY_MODE_4, 30.0f);
    mMdl.getAnmChr(1)->setRate(0.0f);
    mMdl.fn_120_6480(0);
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBFRC", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    mVec3_c offset(0.0f, 1527.0f, 0.0f);
    offset.rotY(mRotation.y);
    mCamTarget = mPosition + offset;
    mVec3_c eyeOffset(-1299.0f, -464.0f, 2380.0f);
    eyeOffset.rotY(mRotation.y);
    mCamEye = mCamTarget + eyeOffset;
    field_0x382C = false;
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_FootRecover() {
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBFRC")) {
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                mTimer = 40;
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
                field_0x788C = 1;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBFRC", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mTimer != 0) {
                mTimer--;
            } else {
                mTimer = 15;
                field_0x788C = 2;
            }
            break;
        case 2:
            if (mTimer != 0) {
                mVec3_c target;
                mVec3_c eye;
                if (fn_120_87D0()) {
                    mMtx_c mtx;
                    mMdl.mMdl.getNodeWorldMtx(mMdl.getNodeID(NODE_TIPTOE_R), mtx);
                    mAng3_c ang;
                    mtx.toRot(ang);
                    mVec3_c targetOffset(-283.2f, 109.8f, 0.0f);
                    targetOffset.rotY(mAng(ang.y + 0x4000));
                    mtx.getTranslation(target);
                    target += targetOffset;
                    mVec3_c eyeOffset(-132.0f, 283.0f, 1569.0f);
                    eyeOffset.rotY(mAng(ang.y + 0x4000));
                    eye = target + eyeOffset;
                    dCamera_c *cam = dScGame_c::getCamera(0);
                    mCamTarget += (target - mCamTarget) * (1.0f / mTimer);
                    mCamEye += (eye - mCamEye) * (1.0f / mTimer);
                    cam->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                } else {
                    mVec3_c targetOffset(-109.0f, 629.0f, 0.0f);
                    targetOffset.rotY(mRotation.y);
                    mMtx_c mtx;
                    mMdl.mMdl.getNodeWorldMtx(mMdl.getNodeID(NODE_TIPTOE_L), mtx);
                    mAng3_c ang;
                    mtx.toRot(ang);
                    mtx.getTranslation(target);
                    target += targetOffset;
                    mVec3_c eyeOffset(-123.0f, -396.0f, 1758.0f);
                    eyeOffset.rotY(mAng(ang.y + 0x4000));
                    eye = target + eyeOffset;
                    dCamera_c *cam = dScGame_c::getCamera(0);
                    mCamTarget += (target - mCamTarget) * (1.0f / mTimer);
                    mCamEye += (eye - mCamEye) * (1.0f / mTimer);
                    cam->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                }
                mTimer--;
            } else {
                if (fn_120_8860()) {
                    mToeRecoverDelay[0] = cM::rndInt(20);
                    mToeRecoverDelay[1] = cM::rndInt(20);
                    mToeRecoverDelay[2] = cM::rndInt(20);
                    mToeRecoverDelay[3] = cM::rndInt(20);
                    if (!fn_120_87D0()) {
                        mToeRecoverDelay[4] = mToeRecoverDelay[5] = mToeRecoverDelay[6] = mToeRecoverDelay[7] = -100;
                    }
                }
                if (fn_120_87D0()) {
                    mToeRecoverDelay[4] = cM::rndInt(20);
                    mToeRecoverDelay[5] = cM::rndInt(20);
                    mToeRecoverDelay[6] = cM::rndInt(20);
                    mToeRecoverDelay[7] = cM::rndInt(20);
                    if (!fn_120_8860()) {
                        mToeRecoverDelay[0] = mToeRecoverDelay[1] = mToeRecoverDelay[2] = mToeRecoverDelay[3] = -100;
                    }
                }
                mTimer = 80;
                field_0x788C = 3;
            }
            break;
        case 3:
            if (mTimer != 0) {
            for (int i = 1; i < 5; i++) {
                if (mTimer == 80 - mToeRecoverDelay[hitPartToToe(i)]) {
                    resetHitPart(i);
                }
            }
            for (int i = 5; i < 9; i++) {
                if (mTimer == 80 - mToeRecoverDelay[hitPartToToe(i)]) {
                    resetHitPart(i);
                }
            }
                mTimer--;
            } else {
                EventManager::finishEvent(this, nullptr);
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                field_0x382B = true;
                fn_121_12BE0(mTargetAngleY);
            }
            break;
    }
}
void dAcBBigBoss_c::finalizeState_FootRecover() {
    EventManager::finishEvent(this, nullptr);
}
void dAcBBigBoss_c::initializeState_Stun() {
    field_0x382C = false;
    mVec3_c offset(-625.0f, 580.0f, -900.0f);
    offset.rotY(mRotation.y);
    mCamTarget = mPosition;
    mCamEyeAngle = mRotation.y - 0x64A8;
    mCamTarget += offset;
    field_0x370C = mCamTarget.y;
    mCamEye = mCamTarget;
    field_0x37B4 = 450.0f;
    field_0x3710 = -250.0f;
    addPolarXZ(mCamEye, mCamEyeAngle, field_0x37B4);
    mCamEye.y += field_0x3710;
    // Computed but never used
    mVec3_c a(395.5f, 0.0f, -1968.75f);
    mVec3_c b(0.0f, 0.0f, -2750.78f);
    a.rotY(mRotation.y);
    a.y += 3000.0f;
    a += mPosition;
    b.rotY(mRotation.y);
    b.y += 3000.0f;
    b += mPosition;
    field_0x37AC = 1.0f;
    field_0x37B0 = 1.0f;
    field_0x3704.set(0);
    fn_120_9EE0();
}
void dAcBBigBoss_c::executeState_Stun() {
    if (field_0x372E == 0 && EventManager::isInEvent(this, "BBossStun")) {
        mMdl.fn_120_4D40(0xC, m3d::PLAY_MODE_4, 0.0f);
        setAnmRate(1.0f);
        mMdl.fn_120_6480(0xC);
        mLinkedSph[0].OnCoSet();
    }
    s16 anm = mMdl.getAnmId(0);
    f32 frame = mMdl.getAnmChr2(0)->getFrame();
    if (anm == 0xD) {
    } else {
        if (67.0f <= frame && frame <= 147.0f) {
            f32 rest = 147.0f - frame;
            if (rest < 1.0f) {
                rest = 1.0f;
            }
            f32 targetRate = 1.0f;
            if (frame > 127.0f) {
                field_0x37AC *= 0.8f;
                targetRate = field_0x37AC;
            }
            if (frame < 97.0f) {
                targetRate = (frame - 67.0f) / 30.0f;
            }
            f32 eyeRate;
            if (frame > 127.0f) {
                field_0x37B0 *= 0.75f;
                eyeRate = field_0x37B0;
            } else {
                eyeRate = targetRate;
            }
            mCamTarget.x += field_0x3754.x * targetRate;
            mCamTarget.z += field_0x3754.z * targetRate;
            if (frame > 107.0f) {
                f32 s = mAng(mStunAngleX).sin();
                mCamTarget.y = field_0x370C +
                               ((425.0f + mPosition.y + 1800.0f * s) - field_0x370C) *
                                   mAng(16384.0f * (frame - 107.0f) / 40.0f).sin();
            }
            s32 extra = 0;
            f32 inv = 1.0f / (43.25f + extra);
            mCamEye = mCamTarget;
            if (field_0x383D) {
                mCamEyeAngle.mVal += (s16)(5768.0f * inv * eyeRate);
            } else {
                mCamEyeAngle.mVal += (s16)(4768.0f * inv * eyeRate);
            }
            field_0x37B4 += 1150.0f * inv * targetRate;
            if (frame > 107.0f) {
                mCamEye.y += field_0x3710 + (250.0f - field_0x3710) * mAng(16384.0f * (frame - 107.0f) / 40.0f).sin();
            } else {
                mCamEye.y += field_0x3710;
            }
            addPolarXZ(mCamEye, mCamEyeAngle, field_0x37B4);
        } else if (frame < 67.0f) {
            mVec3_c offset(-625.0f, 580.0f, -900.0f);
            offset.rotY(mRotation.y);
            mCamTarget = mPosition;
            mCamTarget += offset;
            mCamEye = mCamTarget;
            addPolarXZ(mCamEye, mCamEyeAngle, field_0x37B4);
            mCamEye.y += field_0x3710;
        }
        if (68.0f < frame && frame < 127.0f) {
            f32 rest = 127.0f - frame;
            if (rest < 1.0f) {
                rest = 1.0f;
            }
            s16 target = field_0x3704;
            HairCallback_c &hair = mMdl.getHairCallback();
            sLib::chaseAngle(&hair.field_0x38, target, abs(target - hair.field_0x38) / (s16)rest);
        }
    }
    if (fn_120_A510()) {
        mStateMgr.changeState(StateID_StunWait);
        return;
    }
    if (anm == 0xC) {
        if (mMdl.getAnmChr2(0)->checkFrame(67.0f)) {
            mVec3_c v(-438.31024f, -186.6702f, -662.4751f);
            v.rotY(field_0x3704);
            mVec3_c pos(-186.38522f + v.x, 486.43445f + v.y, -1801.7607f + v.z);
            pos.rotY(mRotation.y);
            pos.x += mPosition.x;
            pos.y += mPosition.y;
            mVec3_c start(mPosition.x, mPosition.y + 50.0f, mPosition.z);
            pos.z += mPosition.z;
            if (dBgS_ObjLinChk::LineCross(&start, &pos, nullptr)) {
                mVec3_c dir = pos - start;
                mVec3_c hit = dBgS_ObjLinChk::GetInstance().GetLinEnd();
                pos = hit;
                dir.normalizeRS();
                dir *= 50.0f;
                pos += dir;
                pos.y += 1000.0f;
            } else {
                pos.y += 1000.0f;
            }
            if (dBgS_ObjGndChk::CheckPos(pos)) {
                pos.y = dBgS_ObjGndChk::GetGroundHeight();
                mVec3_c d = mPosition - pos;
                mStunAngleX = d.atan2sXZ_Y();
                if (labs(mStunAngleX) > 0x18E4 || mStunAngleX > 0xE39) {
                    addPolarXZ(pos, mAng(cM::atan2s(d.x, d.z)), 500.0f);
                    pos.y += 1000.0f;
                    if (dBgS_ObjGndChk::CheckPos(pos)) {
                        pos.y = dBgS_ObjGndChk::GetGroundHeight();
                        mVec3_c d2 = mPosition - pos;
                        mStunAngleX = d2.atan2sXZ_Y();
                        if (labs(mStunAngleX) > 0x18E4 || mStunAngleX > 0xE39) {
                            static s32 sAngleSteep = 0;
                            mStunAngleX = sAngleSteep;
                        }
                    } else {
                        static s32 sAngleNoGround2 = 0;
                        mStunAngleX = sAngleNoGround2;
                    }
                }
            } else {
                static s32 sAngleNoGround = 0;
                mStunAngleX = sAngleNoGround;
            }
            f32 s = mAng(mStunAngleX).sin();
            f32 c = mAng(mStunAngleX).cos();
            field_0x3754.set(0.0f, 425.0f + 1800.0f * s, -1800.0f * c);
            field_0x3754.rotY(mRotation.y);
            s32 extra = 0;
            f32 inv = 1.0f / (43.25f + extra);
            field_0x3754 = (field_0x3754 + mPosition - mCamTarget) * inv;
        }
        f32 f = mMdl.getAnmChr2(0)->getFrame();
        if (68.0f < f && f < 134.0f) {
            sLib::chaseAngle(&mRotation.x.mVal, mStunAngleX, std::fabs((mStunAngleX - mRotation.x) / (134.0f - f)));
        }
        if (mMdl.isAnmStopped()) {
            mMdl.fn_120_4D40(0xD, m3d::PLAY_MODE_4, 5.0f);
            setAnmRate(1.0f);
            mMdl.fn_120_6480(0xD);
        }
    }
}
void dAcBBigBoss_c::finalizeState_Stun() {
    finalizeStun();
}
void dAcBBigBoss_c::initializeState_StunWait() {
    mMdl.fn_120_4D40(0xD, m3d::PLAY_MODE_4, 15.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0xD);
}
void dAcBBigBoss_c::executeState_StunWait() {
    if (mHitParts[0].mHp <= 0) {
        field_0x7890 = 9;
        mStateMgr.changeState(StateID_Evacuation);
    } else if (fn_121_FCE0()) {
        mStunTimer = 0;
        mStateMgr.changeState(StateID_StunRecover);
    } else if (mStunTimer > 0) {
        mStunTimer--;
        if (mStunTimer < 150) {
            setAnmRate(2.0f);
        }
    }
}
void dAcBBigBoss_c::finalizeState_StunWait() {}
void dAcBBigBoss_c::initializeState_StunRecover() {
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBSTUNREV", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    field_0x788C = 0;
    field_0x37A8 = field_0x371C = field_0x3718 = field_0x3714 = mPosition.y;
    fn_120_D720();
    mCamTarget.set(0.0f, 420.0f, 0.0f);
    mCamTarget.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
    mCamTarget += mPosition;
    mCamEye = mCamTarget;
    addPolarXZ(mCamEye, mAng(mMdl.getHairCallback().field_0x38 + mRotation.y - 0xFA0), 923.44f);
    mCamEye.y += 35.0f;
    mCamEye.y += 1200.0f;
    f32 groundY;
    if (getPathGroundHeight(mCamEye, &groundY)) {
        mCamEye.y -= 1200.0f;
        if (mCamEye.y - groundY < 30.0f) {
            mCamEye.y = 100.0f + groundY;
        }
    } else {
        mCamEye.y -= 1200.0f;
        if (dBgS_ObjLinChk::LineCross(&mCamEye, &mCamTarget, this) && dBgS_ObjLinChk::ChkWall()) {
            mCamEye.y += 300.0f;
        }
    }
    field_0x3754 = mCamTarget;
    field_0x3760 = mCamEye;
    field_0x370C = mCamTarget.y;
    field_0x3710 = mCamEye.y - mCamTarget.y;
    field_0x382C = false;
}
void dAcBBigBoss_c::executeState_StunRecover() {
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBSTUNREV")) {
                SceneflagManager::sInstance->unsetFlag(mRoomID, 0x10);
                mTimer = 30;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
                field_0x788C = 1;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBSTUNREV", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mTimer == 0) {
                mMdl.fn_120_4D40(0xE, m3d::PLAY_MODE_4, 20.0f);
                setAnmRate(1.0f);
                mMdl.fn_120_6480(0xE);
                field_0x788C = 2;
            } else {
                mTimer--;
            }
            break;
        case 2: {
            dCamera_c *cam = dScGame_c::getCamera(0);
            if (mMdl.getAnmChr2(0)->getFrame() < 18.0f) {
                f32 t = mMdl.getAnmChr2(0)->getFrame() / 18.0f;
                mRotation.x = mRotation.x - (s32)(t * mRotation.x);
                mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            } else {
                static s32 sRotReset = 0;
                mRotation.x = mRotation.z = sRotReset;
            }
            f32 frame = mMdl.getAnmChr2(0)->getFrame();
            if (18.0f < frame && frame <= 95.0f) {
                f32 rest = 95.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c eyeDir = mCamEye - mCamTarget;
                mVec3_c offset(0.0f, 1750.0f, 600.0f);
                offset.rotY(mRotation.y);
                mVec3_c target = mPosition + offset;
                if (rest > 10.0f) {
                    mCamTarget += (target - field_0x3754) * (1.0f / 72.5f);
                } else {
                    mCamTarget += (target - field_0x3754) * (1.0f / 72.5f) * rest * 0.1f;
                }
                mCamTarget.y = field_0x370C + (target.y - field_0x370C) * mAng(16384.0f * ((rest - 1.0f) / 76.0f)).cos();
                mAng eyeAngle = cM::atan2s(eyeDir.x, eyeDir.z);
                mVec3_c d = field_0x3760 - field_0x3754;
                f32 dist = d.absXZ();
                s16 dAngle = cM::atan2s(d.x, d.z);
                s16 targetAngle = mRotation.y + mMdl.getHairCallback().field_0x38 - 0x1360;
                f32 eyeDist = eyeDir.absXZ();
                if (rest > 10.0f) {
                    dist = eyeDist + (1609.38f - dist) / 72.5f;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, labs((s16)(targetAngle - dAngle)) / 72.5f);
                } else {
                    dist = eyeDist + rest * ((1609.38f - dist) / 72.5f) / 10.0f;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, rest * (labs((s16)(targetAngle - dAngle)) / 72.5f) / 10.0f);
                }
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, eyeAngle, dist);
                mCamEye.y += field_0x3710 + (-965.625f - field_0x3710) * mAng(16384.0f * ((rest - 1.0f) / 76.0f)).cos();
                cam->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            }
            if (frame < 113.0f) {
                f32 rest = 113.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                HairCallback_c &hair = mMdl.getHairCallback();
                sLib::chaseAngle(&hair.field_0x38, 0, abs(-hair.field_0x38) / (s16)rest);
            }
            if (mMdl.isAnmStopped()) {
                field_0x382F = false;
                field_0x3754.set(400.0f, 1600.0f, 1050.0f);
                field_0x3754.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
                field_0x3754 += mPosition;
                field_0x3760 = field_0x3754;
                addPolarXZ(field_0x3760, mAng(mRotation.y - 0x251C), 1480.0f);
                field_0x3760.y += 30.0f;
                field_0x3708 = cLib::targetAngleY(mCamEye, field_0x3760);
                field_0x370A = cLib::targetAngleY(mCamTarget, field_0x3754);
                field_0x3710 = 0.021964265f * (field_0x3760.y - mCamEye.y);
                field_0x370C = 0.021964265f * (field_0x3754.y - mCamTarget.y);
                field_0x37AC = 0.021964265f * mCamEye.absXZTo(field_0x3760);
                field_0x37B0 = 0.021964265f * mCamTarget.absXZTo(field_0x3754);
                mMdl.fn_120_4D40(0x19, m3d::PLAY_MODE_4, 10.0f);
                mMdl.fn_120_6480(0x19);
                field_0x37A0 = 2.5f;
                field_0x788C = 4;
            }
            break;
        }
        case 4:
            fn_121_13D20();
            if (mMdl.isAnmStopped()) {
                setAnmRate(1.0f);
                fn_120_D750();
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                if ((u16)sHitPartHp[0] == mHitParts[0].mHp && mImpa.get() != nullptr) {
                    mStateMgr.changeState(StateID_ImpaAdvice);
                    return;
                }
                bool lastHit = field_0x3820 == 0 && mHitParts[0].mHp <= 1;
                if (lastHit) {
                    field_0x3820++;
                    fn_121_12BE0(mTargetAngleY);
                } else if (mStunStartHp - mHitParts[0].mHp >= 1 && mPath.mRail.getPointIdx() < 0x30) {
                    mStateMgr.changeState(StateID_FrontFall);
                } else {
                    fn_121_12BE0(mTargetAngleY);
                }
            }
            break;
    }
}
void dAcBBigBoss_c::finalizeState_StunRecover() {
    mLinkedSph[0].ClrCoSet();
    dBgS::GetInstance()->Regist(&mBgW, this);
}
void dAcBBigBoss_c::initializeState_StunDamage() {
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBSTUNDAM", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    fn_120_D720();
    mMdl.fn_120_4C30(0x10, m3d::PLAY_MODE_4, 5.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0x10);
    mStunTimer = 0;
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_StunDamage() {
    f32 frame = mMdl.getAnmChr2(0)->getFrame();
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBSTUNDAM")) {
                SceneflagManager::sInstance->unsetFlag(mRoomID, 0x10);
                mTimer = 30;
                mVec3_c stone;
                mMdl.getNodePos(NODE_STONEA, &stone);
                mCamTarget.set(-500.0f, 100.0f, 400.0f);
                mCamTarget.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
                mCamTarget += stone;
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, mAng(mMdl.getHairCallback().field_0x38 + mRotation.y + 0x3D68), -500.0f);
                field_0x788C = 1;
                mCamEye.y -= 140.0f;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBSTUNDAM", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1: {
                f32 t = mMdl.getAnmChr2(0)->getFrame() / 120.0f;
                mRotation.x = mRotation.x - (s32)(t * mRotation.x);
                mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            if (mMdl.getAnmChr2(0)->checkFrame(38.0f)) {
                mCamTarget.set(0.0f, 1020.0f, 0.0f);
                mCamTarget.rotY(mRotation.y);
                mCamTarget += mPosition;
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, mAng(mRotation.y - 0xFA0), 923.44f);
                mCamEye.y += -420.0f;
                field_0x3754 = mCamTarget;
                field_0x3760 = mCamEye;
                field_0x370C = mCamTarget.y;
                field_0x3710 = -420.0f;
                field_0x788C = 2;
            }
            break;
        }
        case 2: {
                f32 t = mMdl.getAnmChr2(0)->getFrame() / 120.0f;
                mRotation.x = mRotation.x - (s32)(t * mRotation.x);
                mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            if (38.0f <= frame) {
                f32 rest = 95.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c eyeDir = mCamEye - mCamTarget;
                mVec3_c target(0.0f, 1750.0f, 600.0f);
                target.rotY(mRotation.y);
                target += mPosition;
                if (rest > 10.0f) {
                    mCamTarget += (target - field_0x3754) * (1.0f / 52.5f);
                } else {
                    mCamTarget += (target - field_0x3754) * (1.0f / 52.5f) * rest * 0.1f;
                }
                mCamTarget.y = field_0x370C + (target.y - field_0x370C) * mAng(16384.0f * ((rest - 1.0f) / 57.0f)).cos();
                mAng eyeAngle = cM::atan2s(eyeDir.x, eyeDir.z);
                mVec3_c d = field_0x3760 - field_0x3754;
                f32 dist = d.absXZ();
                s16 dAngle = cM::atan2s(d.x, d.z);
                s16 targetAngle = mRotation.y - 0x1360;
                f32 eyeDist = eyeDir.absXZ();
                if (rest > 10.0f) {
                    dist = eyeDist + (1609.38f - dist) / 52.5f;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, labs((s16)(targetAngle - dAngle)) / 52.5f);
                } else {
                    dist = eyeDist + rest * ((1609.38f - dist) / 52.5) / 10.0;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, rest * (labs((s16)(targetAngle - dAngle)) / 52.5f) / 10.0f);
                }
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, eyeAngle, dist);
                mCamEye.y += field_0x3710 + (-945.625f - field_0x3710) * mAng(16384.0f * ((rest - 1.0f) / 57.0f)).cos();
                HairCallback_c &hair = mMdl.getHairCallback();
                sLib::chaseAngle(&hair.field_0x38, 0, abs(-hair.field_0x38) / (s16)rest);
            }
            if (mMdl.getAnmChr2(0)->checkFrame(95.0f)) {
                mTimer = 60;
                field_0x788C = 3;
            }
            break;
        }
        case 3:
            if (mMdl.getAnmChr2(0)->getFrame() <= 120.0f) {
                f32 t = mMdl.getAnmChr2(0)->getFrame() / 120.0f;
                mRotation.x = mRotation.x - (s32)(t * mRotation.x);
                mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            }
            if (mMdl.isAnmStopped()) {
                field_0x382F = false;
                field_0x3754.set(400.0f, 1600.0f, 1050.0f);
                field_0x3754.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
                field_0x3754 += mPosition;
                field_0x3760 = field_0x3754;
                addPolarXZ(field_0x3760, mAng(mRotation.y - 0x251C), 1480.0f);
                field_0x3760.y += 30.0f;
                field_0x3708 = cLib::targetAngleY(mCamEye, field_0x3760);
                field_0x370A = cLib::targetAngleY(mCamTarget, field_0x3754);
                field_0x3710 = 0.021964265f * (field_0x3760.y - mCamEye.y);
                field_0x370C = 0.021964265f * (field_0x3754.y - mCamTarget.y);
                field_0x37AC = 0.021964265f * mCamEye.absXZTo(field_0x3760);
                field_0x37B0 = 0.021964265f * mCamTarget.absXZTo(field_0x3754);
                mMdl.fn_120_4D40(0x19, m3d::PLAY_MODE_4, 10.0f);
                mMdl.fn_120_6480(0x19);
                field_0x37A0 = 2.5f;
                field_0x788C = 4;
            } else {
                mTimer--;
            }
            break;
        case 4:
            fn_121_13D20();
            if (mMdl.isAnmStopped()) {
                dBgS::GetInstance()->Regist(&mBgW, this);
                mLinkedSph[0].ClrCoSet();
                setAnmRate(1.0f);
                if ((u16)sHitPartHp[0] == mHitParts[0].mHp && mImpa.get() != nullptr) {
                    mStateMgr.changeState(StateID_ImpaAdvice);
                    EventManager::finishEvent(this, nullptr);
                    dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                } else {
                    bool lastHit = field_0x3820 == 0 && mHitParts[0].mHp <= 1;
                    if (lastHit) {
                        fn_120_D750();
                        field_0x3820++;
                        fn_121_12BE0(mTargetAngleY);
                    } else if (mStunStartHp - mHitParts[0].mHp >= 1 && mPath.mRail.getPointIdx() < 0x30) {
                        fn_120_D750();
                        mStateMgr.changeState(StateID_FrontFall);
                    } else {
                        fn_120_D750();
                        fn_121_12BE0(mTargetAngleY);
                    }
                }
            }
            break;
    }
    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
}
void dAcBBigBoss_c::finalizeState_StunDamage() {
    dBgS::GetInstance()->Regist(&mBgW, this);
    mLinkedSph[0].ClrCoSet();
    EventManager::finishEvent(this, nullptr);
}
void dAcBBigBoss_c::initializeState_StunFrontFall() {
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBSTUNFF", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    mVec3_c pos(0.0f, 0.0f, 1700.0f);
    pos.rotY(mRotation.y);
    pos += mPosition;
    pos.y += 400.0f;
    getPathGroundHeight(pos, &pos.y);
    if (!dBgS_ObjLinChk::LineCross(&pos, &mPosition, nullptr) || !dBgS_ObjLinChk::ChkWall()) {
        pos -= mPosition;
        mFallAngleX = pos.atan2sXZ_Y();
    } else {
        static s32 sFallAngle = 0;
        mFallAngleX = sFallAngle;
    }
    mLinkedSph[0].OnCoSet();
    mSpeed = 0.0f;
    dBgS::GetInstance()->Release(&mBgW);
    mMdl.fn_120_4D40(0x1A, m3d::PLAY_MODE_4, 0.0f);
    setAnmRate(1.0f);
    mMdl.fn_120_6480(0x1A);
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_StunFrontFall() {
    f32 frame = mMdl.getAnmChr2(0)->getFrame();
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBSTUNFF")) {
                SceneflagManager::sInstance->unsetFlag(mRoomID, 0x10);
                mTimer = 30;
                mVec3_c stone;
                mMdl.getNodePos(NODE_STONEA, &stone);
                mCamTarget.set(-500.0f, 100.0f, 400.0f);
                mCamTarget.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
                mCamTarget += stone;
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, mAng(mMdl.getHairCallback().field_0x38 + mRotation.y + 0x3D68), -500.0f);
                field_0x788C = 1;
                mCamEye.y -= 140.0f;
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBSTUNFF", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1: {
            f32 t = mMdl.getAnmChr2(0)->getFrame() / 120.0f;
            mRotation.x = mRotation.x - (s32)(t * mRotation.x);
            mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            if (mMdl.getAnmChr2(0)->checkFrame(82.0f)) {
                mCamTarget.set(0.0f, 1020.0f, 0.0f);
                mCamTarget.rotY(mRotation.y);
                mCamTarget += field_0x7874;
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, mAng(mRotation.y - 0xFA0), 923.44f);
                mCamEye.y += -420.0f;
                field_0x3754 = mCamTarget;
                field_0x3760 = mCamEye;
                field_0x370C = mCamTarget.y;
                field_0x3710 = -420.0f;
                field_0x788C = 2;
            }
            break;
        }
        case 2: {
            f32 t = mMdl.getAnmChr2(0)->getFrame() / 120.0f;
            mRotation.x = mRotation.x - (s32)(t * mRotation.x);
            mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            if (82.0f <= frame) {
                f32 rest = 120.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c eyeDir = mCamEye - mCamTarget;
                mVec3_c target(0.0f, 1350.0f, 600.0f);
                target.rotY(mRotation.y);
                target += mPosition;
                if (rest > 10.0f) {
                    mCamTarget += (target - field_0x3754) * (1.0f / 34.5f);
                } else {
                    mCamTarget += (target - field_0x3754) * (1.0f / 34.5f) * rest * 0.1f;
                }
                mCamTarget.y = field_0x370C + (target.y - field_0x370C) * mAng(16384.0f * ((rest - 1.0f) / 38.0f)).cos();
                mAng eyeAngle = cM::atan2s(eyeDir.x, eyeDir.z);
                mVec3_c d = field_0x3760 - field_0x3754;
                f32 dist = d.absXZ();
                s16 dAngle = cM::atan2s(d.x, d.z);
                s16 targetAngle = mRotation.y - 0x1A72;
                f32 eyeDist = eyeDir.absXZ();
                s32 extra = 0;
                f32 baseDist = 2386.0f + extra;
                if (frame > 60.0f) {
                    dist = eyeDist + (baseDist - dist) / 101.0f;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, labs((s16)(targetAngle - dAngle)) / 101.0f);
                } else {
                    dist = eyeDist + (60.0f - frame) * ((baseDist - dist) / 101.0f) / 10.0f;
                    sLib::chaseAngle(
                        &eyeAngle.mVal, targetAngle, (60.0f - frame) * (labs((s16)(targetAngle - dAngle)) / 101.0f) / 10.0f
                    );
                }
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, eyeAngle, dist);
                mCamEye.y += field_0x3710 + (-845.625f - field_0x3710) * mAng(16384.0f * ((rest - 1.0f) / 38.0f)).cos();
                HairCallback_c &hair = mMdl.getHairCallback();
                sLib::chaseAngle(&hair.field_0x38, 0, abs(-hair.field_0x38) / (s16)rest);
            }
            if (mMdl.getAnmChr2(0)->checkFrame(120.0f)) {
                field_0x3754 = mCamTarget;
                field_0x370C = mCamTarget.y;
                field_0x3710 = mCamEye.y;
                static s32 sRotReset = 0;
                mRotation.x = mRotation.z = sRotReset;
                field_0x788C = 4;
            }
            break;
        }
        case 4:
            if (120.0f <= frame && frame < 195.0f) {
                f32 rest = 195.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                f32 c = mAng(mFallAngleX).cos();
                f32 s = mAng(mFallAngleX).sin();
                mVec3_c target(625.0f * c, 725.0f - 1800.0f * s, 0.0f);
                target.rotY(mRotation.y);
                target += mPosition;
                s32 extra = 0;
                f32 eyeDist = 2386.0f + extra;
                mVec3_c eye(0.0f, -420.0f, 0.0f);
                addPolarXZ(eye, mAng(mRotation.y - 0x1A72), eyeDist);
                eye += target;
                f32 s1 = mAng(16384.0f * ((rest - 1.0f) / 75.0f)).sin();
                mVec3_c diff = target - field_0x3754;
                f32 s2 = mAng(16384.0f * ((rest - 1.0f) * ((rest - 1.0f) / 75.0f * (rest - 1.0f)) / 75.0f / 75.0f)).sin();
                mCamTarget = field_0x3754 + diff * (1.0f - s1);
                mCamTarget.y = field_0x3754.y + (target.y - field_0x3754.y) * (1.0f - s2);
                if (!mCamHitWall) {
                    mVec3_c probe = mCamEye;
                    addPolarXZ(probe, mAng(cLib::targetAngleY(mCamTarget, mCamEye)), 100.0f);
                    if (dBgS_ObjLinChk::LineCross(&mCamTarget, &mCamEye, this) && dBgS_ObjLinChk::ChkWall()) {
                        mCamHitWall = true;
                        mWallCamAngle = cLib::targetAngleY(field_0x3760, eye);
                        mWallCamAngleTarget = dBgS_ObjLinChk::GetAngle() + 0x38E4;
                        sLib::chaseAngle(
                            &mWallCamAngle.mVal, mWallCamAngleTarget, labs((s16)(mWallCamAngleTarget - mWallCamAngle)) / rest
                        );
                        const mVec3_c &hit = dBgS_ObjLinChk::GetInstance().GetLinEnd();
                        f32 hitDist = (hit - mCamEye).absXZ();
                        mCamEye = hit;
                        addPolarXZ(mCamEye, mAng(cLib::targetAngleY(mCamEye, mCamTarget)), 100.0f);
                        addPolarXZ(mCamEye, mWallCamAngle, hitDist);
                        if (dBgS_ObjLinChk::LineCross(&mCamTarget, &mCamEye, this) && dBgS_ObjLinChk::ChkWall()) {
                            mCamEye = hit;
                            addPolarXZ(mCamEye, mAng(cLib::targetAngleY(mCamEye, mCamTarget)), 100.0f);
                        }
                        field_0x7880 = mCamEye;
                    }
                    if (rest < 20.0f) {
                        mCamEye += (eye - field_0x3760) * (1.0f / 101.0f) * rest * 0.05f;
                    } else {
                        mCamEye += (eye - field_0x3760) * (1.0f / 101.0f);
                    }
                } else if (rest < 20.0f) {
                    mWallCamAngle = mWallCamAngleTarget;
                    EGG::Math<f32>::sqrt((eye.x - field_0x3760.x) * (eye.x - field_0x3760.x) +
                                         (eye.z - field_0x3760.z) * (eye.z - field_0x3760.z));
                    mCamEye.y += rest * ((eye.y - field_0x3760.y) / 101.0f) / 20.0f;
                } else {
                    sLib::chaseAngle(
                        &mWallCamAngle.mVal, mWallCamAngleTarget, labs((s16)(mWallCamAngleTarget - mWallCamAngle)) / (rest - 19.0f)
                    );
                    f32 step = EGG::Math<f32>::sqrt((eye.x - field_0x3760.x) * (eye.x - field_0x3760.x) +
                                                    (eye.z - field_0x3760.z) * (eye.z - field_0x3760.z)) /
                               101.0f;
                    mCamEye.y += (eye.y - field_0x3760.y) / 101.0f;
                    addPolarXZ(mCamEye, mWallCamAngle, step);
                }
            }
            if (155.0f <= frame && frame < 195.0f) {
                mSpeed = 15.0f;
                sLib::chaseAngle(&mRotation.x.mVal, mFallAngleX, labs((s16)(mFallAngleX - mRotation.x)) / (195.0f - frame));
            } else {
                mSpeed = 0.0f;
            }
            if (mMdl.getAnmChr2(0)->checkFrame(195.0f)) {
                dScGame_c::getCamera(0)->getGameCam1()->onFlag(0x200);
                field_0x788C = 5;
            }
            break;
        case 5: {
            f32 end = mMdl.getAnmChr2(0)->getEndFrame() - 2.0f;
            if (mMdl.getAnmChr2(0)->checkFrame(end)) {
                dScGame_c::getCamera(0)->getGameCam1()->offFlag(0x200);
                EventManager::finishEvent(this, nullptr);
            }
            if (mMdl.isAnmStopped()) {
                mStateMgr.changeState(StateID_Rush);
            }
            break;
        }
    }
    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
}
void dAcBBigBoss_c::finalizeState_StunFrontFall() {
    EventManager::finishEvent(this, nullptr);
}
void dAcBBigBoss_c::initializeState_Evacuation() {
    setLightBlend(6, 1);
    {
        static volatile u32 FLAGS_1 = 0x00000001;
        static u32 FLAGS_2 = 0x00100001;
        u32 f1 = FLAGS_1;
        u32 f2 = FLAGS_2;
        Event event = Event("BBossEvac", 100, f2 & ~f1, nullptr, nullptr);
        EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
    }
    if (field_0x3837) {
        fn_120_D2F0();
    }
    mTimer = 0;
    mGravity = 0.0f;
    field_0x383B = false;
    fn_120_1440();
    mCps0[0].SetTgRpm(0);
    mCps0[0].ClrTgActorInfo();
    mCps0[0].SubtractTgEffCounter();
    field_0x788C = 0;
}
void dAcBBigBoss_c::executeState_Evacuation() {
    switch (field_0x788C) {
        case 0:
            if (EventManager::isInEvent(this, "BBossEvac")) {
                if (field_0x7890 == 8) {
                    mMdl.fn_120_4D40(0x16, m3d::PLAY_MODE_4, 30.0f);
                    mMdl.fn_120_6480(0x16);
                    if (field_0x3828) {
                        fn_120_7890(0x2B);
                        dAcPy_c::LINK->vt_0x2AC();
                        dAcPy_c::LINK->triggerMoveEventMaybe(0x19, 5, 0, nullptr, mAng(0), 0, 0);
                    }
                    mVec3_c target(0.0f, 264.44f, 351.6f);
                    target.rotY(mAng(mRotation.y - 0xE39));
                    mVec3_c eye = mVec3_c(-210.938f, 951.6f, 1882.81f) * 0.6f;
                    eye.rotY(mAng(mRotation.y - 0xE39));
                    mCamTarget = mPosition + target;
                    mCamEye = mCamTarget + eye;
                    field_0x370C = field_0x37B4 = field_0x37AC = 0.0f;
                } else {
                    mMdl.fn_120_4C30(0x10, m3d::PLAY_MODE_4, 5.0f);
                    setAnmRate(1.0f);
                    mMdl.fn_120_6480(0x10);
                }
                mCamFovy = 70.0f;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                if (field_0x7890 == 8) {
                    field_0x383B = true;
                    field_0x788C = 5;
                } else {
                    SceneflagManager::sInstance->unsetFlag(mRoomID, 0x10);
                    mTimer = 30;
                    mVec3_c stone;
                    mMdl.getNodePos(NODE_STONEA, &stone);
                    mCamTarget.set(-500.0f, 100.0f, 400.0f);
                    mCamTarget.rotY(mAng(mMdl.getHairCallback().field_0x38 + mRotation.y));
                    mCamTarget += stone;
                    mCamEye = mCamTarget;
                    addPolarXZ(mCamEye, mAng(mMdl.getHairCallback().field_0x38 + mRotation.y + 0x3D68), -500.0f);
                    field_0x788C = 1;
                    mCamEye.y -= 140.0f;
                }
            } else {
                {
                    static volatile u32 FLAGS_1 = 0x00000001;
                    static u32 FLAGS_2 = 0x00100001;
                    u32 f1 = FLAGS_1;
                    u32 f2 = FLAGS_2;
                    Event event = Event("BBossEvac", 100, f2 & ~f1, nullptr, nullptr);
                    EventManager::alsoSetAsCurrentEvent(this, &event, nullptr);
                }
            }
            break;
        case 1: {
            f32 t = mMdl.getAnmChr2(0)->getFrame() / 95.0f;
            mRotation.x = mRotation.x - (s32)(t * mRotation.x);
            mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(38.0f)) {
                mTimer = 20;
                mCamTarget.set(0.0f, 1020.0f, 0.0f);
                mCamTarget.rotY(mRotation.y);
                mCamTarget += mPosition;
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, mAng(mRotation.y - 0xFA0), 923.44f);
                mCamEye.y += -420.0f;
                field_0x3754 = mCamTarget;
                field_0x3760 = mCamEye;
                field_0x370C = mCamTarget.y;
                field_0x3710 = -420.0f;
                field_0x788C = 2;
            }
            break;
        }
        case 2: {
            f32 frame = mMdl.getAnmChr2(0)->getFrame();
            f32 t = mMdl.getAnmChr2(0)->getFrame() / 95.0f;
            mRotation.x = mRotation.x - (s32)(t * mRotation.x);
            mRotation.z = mRotation.z - (s32)(t * mRotation.z);
            if (38.0f <= frame && frame <= 95.0f && mMdl.getAnmId(0) != 0x16) {
                f32 rest = mMdl.getAnmId(0) == 0x16 ? (f32)mTimer : 95.0f - frame;
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c eyeDir = mCamEye - mCamTarget;
                mVec3_c target(0.0f, 1750.0f, 600.0f);
                target.rotY(mRotation.y);
                target += mPosition;
                if (rest > 10.0f) {
                    mCamTarget += (target - field_0x3754) * (1.0f / 52.5f);
                } else {
                    mCamTarget += (target - field_0x3754) * (1.0f / 52.5f) * rest * 0.1f;
                }
                mCamTarget.y = field_0x370C + (target.y - field_0x370C) * mAng(16384.0f * ((rest - 1.0f) / 57.0f)).cos();
                mAng eyeAngle = cM::atan2s(eyeDir.x, eyeDir.z);
                mVec3_c d = field_0x3760 - field_0x3754;
                f32 dist = d.absXZ();
                s16 dAngle = cM::atan2s(d.x, d.z);
                s16 targetAngle = mRotation.y - 0x1360;
                f32 eyeDist = eyeDir.absXZ();
                if (rest > 10.0f) {
                    dist = eyeDist + (1609.38f - dist) / 52.5f;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, labs((s16)(targetAngle - dAngle)) / 52.5f);
                } else {
                    dist = eyeDist + rest * ((1609.38f - dist) / 52.5) / 10.0;
                    sLib::chaseAngle(&eyeAngle.mVal, targetAngle, rest * (labs((s16)(targetAngle - dAngle)) / 52.5f) / 10.0f);
                }
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, eyeAngle, dist);
                mCamEye.y += field_0x3710 + (-945.625f - field_0x3710) * mAng(16384.0f * ((rest - 1.0f) / 57.0f)).cos();
                HairCallback_c &hair = mMdl.getHairCallback();
                sLib::chaseAngle(&hair.field_0x38, 0, abs(-hair.field_0x38) / (s16)rest);
            }
            if (mMdl.getAnmId(0) == 0x10) {
                if (mMdl.getAnmChr2(0)->checkFrame(120.0f)) {
                    mMdl.fn_120_4D40(0x16, m3d::PLAY_MODE_4, 30.0f);
                    mMdl.fn_120_6480(0x16);
                    mTimer = 20;
                }
                if (frame < 95.0f) {
                    f32 rest = 95.0f - frame;
                    if (rest < 1.0f) {
                        rest = 1.0f;
                    }
                    HairCallback_c &hair = mMdl.getHairCallback();
                    sLib::chaseAngle(&hair.field_0x38, 0, abs(-hair.field_0x38) / (s16)rest);
                }
            }
            if (mMdl.getAnmId(0) == 0x16) {
                if (mTimer == 0) {
                    mRotation.y = mRotation.y - 0xE39;
                    updateMatrix();
                    mMdl.mMdl.setLocalMtx(mWorldMtx);
                    mMdl.update();
                    f32 f = mMdl.getAnmChr2(0)->getFrame();
                    mVec3_c zero(0.0f, 0.0f, 0.0f);
                    mVec3_c target(0.0f, 264.44f, 351.6f);
                    target.rotY(mRotation.y);
                    target = target * (1.0f - (f - 85.0f) / 456.0f) + zero * (f - 85.0f) / 456.0f;
                    mVec3_c eye = mVec3_c(-210.938f, 951.6f, 1882.81f) * 0.6f;
                    eye.rotY(mRotation.y);
                    mVec3_c lip;
                    mMdl.getNodePos(0x21, &lip);
                    mCamTarget = lip + target;
                    mCamEye = mCamTarget + eye;
                    field_0x370C = field_0x37B4 = field_0x37AC = 0.0f;
                    field_0x788C = 5;
                    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                } else {
                    mTimer--;
                    dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                }
            } else {
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            }
            break;
        }
        case 3:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.isAnmStopped()) {
                mMdl.fn_120_4D40(0x16, m3d::PLAY_MODE_4, 30.0f);
                mMdl.fn_120_6480(0x16);
                if (field_0x3828) {
                    dAcPy_c::LINK->vt_0x2AC();
                    dAcPy_c::LINK->triggerMoveEventMaybe(0x19, 5, 0, nullptr, mAng(0), 0, 0);
                }
                field_0x788C = 4;
            }
            break;
        case 4: {
            if (mTimer != 0) {
                mTimer--;
            }
            f32 f = mMdl.getAnmChr2(0)->getFrame();
            if (0.0f <= f && f <= 22.0f) {
                mVec3_c ofs(-735.0f, 320.0f, 402.0f);
                ofs.rotY(mRotation.y);
                ofs *= 1.0f - f / 22.0f / 6.0f;
                mCamEye = mCamTarget + ofs;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            } else if (46.0f < f && f < 63.0f) {
                mVec3_c ofs(-735.0f, 320.0f, 402.0f);
                ofs.rotY(mRotation.y);
                field_0x3760 += ofs * field_0x37AC;
                field_0x37AC *= 0.98f;
                mCamEye = mCamTarget + field_0x3760;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mMdl.getAnmChr2(0)->checkFrame(46.0f)) {
                field_0x37AC = 0.053f;
                field_0x3760 = mCamEye - mCamTarget;
            } else if (mMdl.getAnmChr2(0)->checkFrame(62.0f)) {
                fn_120_9D80(80.0f, 35.0f);
            }
            if (mMdl.getAnmChr2(0)->checkFrame(85.0f)) {
                mRotation.y = mRotation.y - 0xE39;
                mVec3_c target(0.0f, 264.44f, 351.6f);
                target.rotY(mRotation.y);
                mVec3_c eye = mVec3_c(-210.938f, 951.6f, 1882.81f) * 0.6f;
                eye.rotY(mRotation.y);
                mVec3_c lip;
                mMdl.getNodePos(0x21, &lip);
                mCamTarget = lip + target;
                mCamEye = mCamTarget + eye;
                field_0x37B4 = field_0x37AC = 0.0f;
                field_0x788C = 5;
            }
            break;
        }
        case 5: {
            if (field_0x383B) {
                mRotation.y = mRotation.y - 0xE39;
                updateMatrix();
                mMdl.mMdl.setLocalMtx(mWorldMtx);
                mMdl.update();
                field_0x383B = false;
            }
            if (field_0x3828 && mMdl.getAnmChr2(0)->checkFrame(62.0f)) {
                fn_120_9D80(80.0f, 35.0f);
            }
            if (mMdl.getAnmChr2(0)->checkFrame(94.0f) && field_0x3830) {
                dAcPy_c::LINK->vt_0x2AC();
                dAcPy_c::LINK->triggerMoveEventMaybe(0x13, 1, 0, nullptr, mAng(0), 0, 0);
            }
            if (mMdl.getAnmChr2(0)->checkFrame(370.0f)) {
                mMtx_c m, scale, back;
                PSMTXTrans(m, 0.98f, 0.98f, 0.0f);
                PSMTXScale(scale, 0.93f, 0.93f, 0.0f);
                PSMTXConcat(m, scale, m);
                PSMTXTrans(back, -0.98f, -0.98f, 0.0f);
                PSMTXConcat(m, back, m);
                dStageMgr_c::GetInstance()->procfn_800192F0(0x96, m, 0x64);
            }
            f32 f = mMdl.getAnmChr2(0)->getFrame();
            f32 rest = mMdl.getAnmChr2(0)->getEndFrame() - f - 30.0f;
            if (370.0f < f && f < 518.0f) {
                dRumble_c::start(dRumble_c::sRumblePreset6, 1);
                dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
            }
            if (f == 375.0f) {
                field_0x37AC = 60.0f;
                field_0x37B0 = -18.0f;
                field_0x370C = 0.0f;
            }
            if (f > 460.0f) {
                field_0x37AC = 0.0f;
            }
            if (rest > 0.0f) {
                if (rest < 1.0f) {
                    rest = 1.0f;
                }
                mVec3_c eyeDir = mCamEye - mCamTarget;
                mAng eyeAngle = cM::atan2s(eyeDir.x, eyeDir.z);
                f32 dist = eyeDir.absXZ() - field_0x37B4;
                field_0x37B4 += field_0x37AC;
                field_0x37AC *= 0.9f;
                field_0x370C += field_0x37B0;
                field_0x37B0 *= 0.9f;
                f32 eyeY = eyeDir.y;
                mVec3_c goal(-1360.0f, -901.6f, 935.0f);
                goal.rotY(mRotation.y);
                mVec3_c zero(0.0f, 0.0f, 0.0f);
                mVec3_c target(0.0f, 264.44f, 351.6f);
                target.rotY(mRotation.y);
                target = target * (1.0f - (f - 85.0f) / 456.0f) + zero * (f - 85.0f) / 456.0f;
                mVec3_c lip;
                mMdl.getNodePos(0x21, &lip);
                mCamTarget = lip + target;
                mCamTarget.y += field_0x370C;
                dist += field_0x37B4 + (goal.absXZ() - dist) / rest;
                eyeY += (goal.y - eyeY) / rest;
                sLib::addCalcAngle(&eyeAngle.mVal, cM::atan2s(goal.x, goal.z), (s16)rest, 0x4000);
                mCamEye = mCamTarget;
                addPolarXZ(mCamEye, eyeAngle, dist);
                mCamEye.y += eyeY;
                dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            }
            if (mMdl.isAnmStopped()) {
                field_0x37AC = 25.0f;
                field_0x788C = 6;
                mTimer = 60;
            }
            break;
        }
        case 6:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (mTimer == 0) {
                if (field_0x3837) {
                    field_0x382E = false;
                }
                mMdl.field_0x1364 = -2;
                mVec3_c pos;
                mMdl.getNodePos(4, &pos);
                mVec3_c scale(1.0f, 1.0f, 1.0f);
                dJEffManager_c::spawnEffect(PARTICLE_RESOURCE_ID_MAPPING_641_, pos, &mRotation, &scale, nullptr, nullptr, 0, 0);
                dRumble_c::start(dRumble_c::sRumblePreset7, 1);
                dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
                mPosition = mCamTarget;
                mTimer = 240;
                mOldPosition = mPosition;
                mAngle = mRotation;
                field_0x789C = 0x71C;
                if (field_0x3837) {
                    field_0x37AC = 20.0f;
                } else {
                    field_0x37AC = 30.0f;
                }
                field_0x788C = 7;
            } else {
                mTimer--;
            }
            break;
        case 7: {
            s32 extra = 0;
            if (mTimer > 230.0f + extra) {
                dRumble_c::start(dRumble_c::sRumblePreset7, 1);
                dRumble_c::start(dRumble_c::sRumblePreset7, 0x10);
            }
            dCamera_c *cam = dScGame_c::getCamera(0);
            mVec3_c dir(mCamEye);
            dir -= mCamTarget;
            dir.normalizeRS();
            dir *= field_0x37AC;
            mCamEye += dir;
            if (field_0x3837) {
                field_0x37AC *= 0.96f;
            } else {
                field_0x37AC *= 0.975f;
            }
            if (!field_0x3837 && field_0x37AC < 1.0f) {
                field_0x37AC = 1.0f;
            }
            cam->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            if (!field_0x3837 && mTimer > 0x1E && mTimer <= 0x96) {
                setLightBlend(1, mTimer - 0x1E);
            }
            u16 timer = mTimer;
            if (timer < 0x50) {
                if (timer <= 0x14) {
                    field_0x789C = 0xB6;
                } else {
                    sLib::chaseAngle(&field_0x789C, 0xB6, labs(field_0x789C) / (timer - 0x14));
                }
            }
            field_0x36FA += field_0x789C;
            mVec3_c up(0.0f, 1.0f, 0.0f);
            up.normalizeRS();
            mMdl.mStoneRotAxis = up;
            mMdl.mStoneRotAngle = field_0x36FA;
            if (field_0x3837 && mTimer <= 0x50) {
                EventManager::finishEvent(this, nullptr);
                mStateMgr.changeState(StateID_SwordGameEnd);
            } else if (mTimer == 0) {
                if (field_0x3837) {
                    EventManager::finishEvent(this, nullptr);
                    mStateMgr.changeState(StateID_SwordGameEnd);
                } else {
                    field_0x788C = 8;
                    field_0x37A0 = 15.0f;
                    mTimer = 59;
                }
            } else {
                mTimer--;
            }
            break;
        }
        case 8: {
            dCamera_c *cam = dScGame_c::getCamera(0);
            mVec3_c dir(mCamEye);
            dir -= mCamTarget;
            dir.normalizeRS();
            dir *= field_0x37AC;
            mCamEye += dir;
            field_0x37AC *= 0.975f;
            if (field_0x37AC < 1.0f) {
                field_0x37AC = 1.0f;
            }
            cam->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            field_0x37A0 += 2.0f;
            mPosition.y += field_0x37A0;
            field_0x36FA += field_0x789C;
            if (--mTimer == 0) {
                mRotation.y.set(0x2889);
                mMdl.mStoneRotAxis = mVec3_c(0.0f, 1.0f, 0.0f);
                mMdl.mStoneRotAngle = 0;
                static s32 sRotReset = 0;
                mRotation.x = mRotation.z = sRotReset;
                mPosition.set(0.0f, 6800.0f, 0.0f);
                mCamTarget.set(-3164.275f, 8548.183f, 1470.859f);
                mCamEye.set(-4762.424f, 10670.972f, 2056.203f);
                mTimer = 200;
                mAng3_c rot(0, 0, 0);
                mVec3_c scale(10.0f, 10.0f, 10.0f);
                mVec3_c pos(0.0f, 0.0f, 0.0f);
                dJEffManager_c::spawnEffect(PARTICLE_RESOURCE_ID_MAPPING_642_, pos, &rot, &scale, nullptr, nullptr, 0, 0);
                cam->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
                field_0x788C = 9;
                field_0x37AC = 0.0f;
            }
            break;
        }
        case 9: {
            if (mTimer > 60) {
                f32 k = 1.0f;
                if (mTimer < 70.0f) {
                    k = (mTimer - 60) / 10;
                }
                mPosition.y += 8.921933f * k;
            }
            if ((s32)mTimer < 20) {
                mVec3_c dir(mCamEye);
                dir -= mCamTarget;
                f32 len = dir.mag();
                dir.normalizeRS();
                dir *= len - field_0x37AC;
                len = mCamTarget.mag();
                mCamTarget.normalizeRS();
                s32 extra = 0;
                mCamTarget *= len - field_0x37AC;
                mCamEye = mCamTarget + dir;
                field_0x37AC += 0.6f + 0.001f * extra;
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            mRotation.y = mRotation.y + 0xB6;
            if (--mTimer == 0) {
                field_0x37A0 = 0.0f;
                mTimer = 60;
                field_0x788C = 10;
            }
            break;
        }
        case 10: {
            mVec3_c dir(mCamEye);
            dir -= mCamTarget;
            f32 len = dir.mag();
            dir.normalizeRS();
            dir *= len - field_0x37AC;
            len = mCamTarget.mag();
            mCamTarget.normalizeRS();
            s32 extra = 0;
            mCamTarget *= len - field_0x37AC;
            mCamEye = mCamTarget + dir;
            field_0x37AC += 0.6f + 0.001f * extra;
            mRotation.y = mRotation.y + 0xB6;
            field_0x37A0 -= 1.0f;
            mPosition.y += field_0x37A0;
            if (--mTimer == 0) {
                mTimer = 60;
                field_0x37A0 = 15.0f;
                field_0x37AC = 0.5f;
                mPosition.set(0.0f, 1247.0f, 0.0f);
                mCamTarget.set(0.0f, mPosition.y - 500.0f, 0.0f);
                mCamEye.set(0.0f, -500.0f, -400.0f);
                mCamEye.rotY(mRotation.y);
                mCamEye += mCamTarget;
                field_0x788C = 11;
            }
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            break;
        }
        case 11:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            mRotation.y = mRotation.y + 0xB6;
            mPosition.y -= field_0x37A0;
            mCamTarget = mPosition;
            if (mTimer != 0) {
                mTimer--;
            }
            mCamTarget.y += -500.0f + 10.0f * (60 - mTimer);
            if (mPosition.y <= 442.0f) {
                field_0x37A0 *= 0.892f;
            } else {
                field_0x37A0 += 1.0f;
            }
            if (mPosition.y <= 290.0f) {
                mTimer = 60;
                field_0x788C = 12;
                field_0x37AC *= 0.0f;
            }
            break;
        case 12:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            field_0x37A0 *= 0.892f;
            mRotation.y = mRotation.y + 0xB6;
            mPosition.y -= field_0x37A0;
            mTimer--;
            if (field_0x37A0 <= 1.0f) {
                field_0x3822 = 0;
                field_0x37A0 = 100.0f - mPosition.y;
                mTimer = 180;
                field_0x788C = 14;
            }
            break;
        case 14:
            dScGame_c::getCamera(0)->setEventCamView(mCamTarget, mCamEye, mCamFovy, 0.0f);
            field_0x3822++;
            mRotation.y = mRotation.y + 0xB6;
            mPosition.y = 100.0f + field_0x37A0 * mAng(field_0x3822 * 0x222 - 0x8000).cos();
            if (--mTimer == 0) {
                field_0x788C = 15;
                fn_120_1490(true);
                fn_120_B570();
            }
            break;
        case 15:
            if (fn_120_B6D0()) {
                SceneflagManager::sInstance->setFlag(mRoomID, 0x11);
                SceneflagManager::sInstance->unsetFlag(mRoomID, 9);
                StoryflagManager::sInstance->setFlag(0x450);
                if (field_0x3830) {
                    fn_120_D5F0(0);
                } else {
                    EventManager::finishEvent(this, nullptr);
                }
                mStateMgr.changeState(StateID_StoneWait);
            }
            break;
    }
}
void dAcBBigBoss_c::finalizeState_Evacuation() {
    field_0x3833 = false;
    if (field_0x3837) {
        fn_120_D360();
    } else {
        SceneflagManager::sInstance->setFlag(mRoomID, 0x11);
    }
    EventManager::finishEvent(this, nullptr);
}
void dAcBBigBoss_c::initializeState_StoneWait() {
    initStoneWait();
}
void dAcBBigBoss_c::executeState_StoneWait() {
    fn_120_B820(0, 0x83);
}
void dAcBBigBoss_c::finalizeState_StoneWait() {
    finalizeStoneWait();
}
extern "C" s32 lbl_121_data_C98;

void dAcBBigBoss_c::initializeState_SwordGameWait() {
    mMdl.fn_120_4D40(0, m3d::PLAY_MODE_4, 0.0f);
    fn_120_CFA0();
    f32 y = mPosition.y;
    vt_0xBC();
    mPosition.y = y;
    mOldPosition = mPosition;
    // TODO: probably a function-local static like the others (0 in .data), but only an extern gives the target's load
    // placement here
    mMdl.field_0x1368 = mMdl.field_0x136A = mFootTiltR = mFootTiltL = lbl_121_data_C98;
    updateMatrix();
    mMdl.mMdl.setLocalMtx(mWorldMtx);
    mMdl.update();
    mMdl.update();
    mMdl.update();
}
void dAcBBigBoss_c::executeState_SwordGameWait() {
    if (fn_120_D210()) {
        fn_121_12BE0(mTargetAngleY);
    }
}
void dAcBBigBoss_c::finalizeState_SwordGameWait() {
    finalizeSwordGameWait();
}
void dAcBBigBoss_c::initializeState_SwordGameEnd() {}
void dAcBBigBoss_c::executeState_SwordGameEnd() {}
void dAcBBigBoss_c::finalizeState_SwordGameEnd() {}

// fn_121_83E0
bool dAcBBigBoss_c::fn_121_83E0(s32 side, s32 p2, s32 p3, f32 f1, f32 f2) {
    mVec3_c pos;
    switch (side) {
        case 1: {
            mVec3_c offset(60.0f, -125.0f, 0.0f);
            mMdl.getNodePosOffset(NODE_TIPTOE_R, &offset, &pos);
            startSourceSound(1, 0x8A7, 0);
            p3 = (s16)(p3 + 10);
            break;
        }
        case 0: {
            mVec3_c offset(60.0f, -125.0f, 0.0f);
            mMdl.getNodePosOffset(NODE_TIPTOE_L, &offset, &pos);
            startSourceSound(0, 0x8A7, 0);
            break;
        }
        default: return false;
    }
    return fn_120_7C30(&pos, p2, p3, f1, f2);
}

void dAcBBigBoss_c::fn_121_91B0() {
    field_0x7814[0][0] = 100.0f;
    field_0x7814[0][1] = -75.0f;
    field_0x7814[0][2] = 0.0f;
    field_0x7844[0][0] = 100.0f;
    field_0x7844[0][1] = -75.0f;
    field_0x7844[0][2] = 0.0f;
    field_0x7814[1][0] = 0.0f;
    field_0x7814[1][1] = 90.0f;
    field_0x7814[1][2] = 0.0f;
    field_0x7844[1][0] = 0.0f;
    field_0x7844[1][1] = 90.0f;
    field_0x7844[1][2] = 0.0f;
    field_0x7814[2][0] = 0.0f;
    field_0x7814[2][1] = 40.0f;
    field_0x7814[2][2] = 0.0f;
    field_0x7844[2][0] = 0.0f;
    field_0x7844[2][1] = 40.0f;
    field_0x7844[2][2] = 2.5f;
    field_0x7814[3][0] = 0.0f;
    field_0x7814[3][1] = 40.0f;
    field_0x7814[3][2] = 0.0f;
    field_0x7844[3][0] = 0.0f;
    field_0x7844[3][1] = 40.0f;
    field_0x7844[3][2] = 0.0f;
}


// fn_121_B930
void dAcBBigBoss_c::fn_121_B930(u16 anm, s32 side, f32 frame) {
    f32 height;
    switch (anm) {
        case 6:
            frame = 300.0f;
            height = 175.0f;
            break;
        case 7:
            frame = 300.0f;
            height = 175.0f;
            break;
        case 2:
            frame = 300.0f;
            height = 175.0f;
            break;
        default:
            frame = 160.0f;
            height = 125.0f;
            break;
    }
    switch (side) {
        case 1: {
            mCyl0.SetR(frame);
            mCyl0.SetH(height);
            mVec3_c pos;
            mVec3_c offset(60.0f, -125.0f, 0.0f);
            mMdl.getNodePosOffset(NODE_TIPTOE_R, &offset, &pos);
            mCyl0.SetC(pos);
            dCcS::GetInstance()->Set(&mCyl0);
            if (!checkField_0x3820()) {
                dCcS::GetInstance()->GetMassMng().SetObj(&mCyl0, 2);
            }
            break;
        }
        case 0: {
            mCyl0.SetR(frame);
            mCyl0.SetH(height);
            mVec3_c pos;
            mVec3_c offset(60.0f, -125.0f, 0.0f);
            mMdl.getNodePosOffset(NODE_TIPTOE_L, &offset, &pos);
            mCyl0.SetC(pos);
            dCcS::GetInstance()->Set(&mCyl0);
            if (!checkField_0x3820()) {
                dCcS::GetInstance()->GetMassMng().SetObj(&mCyl0, 2);
            }
            break;
        }
    }
}

// fn_121_BB60
void dAcBBigBoss_c::fn_121_BB60(s32 p1, f32 frame) {
    if (60.0f <= frame && frame <= 72.0f) {
        mVec3_c legL;
        mVec3_c legR;
        mMdl.getNodePos(NODE_LEG_L01, &legL);
        mMdl.getNodePos(NODE_LEG_R01, &legR);
        mVec3_c end;
        mVec3_c mid(0.5f * (legL.x + legR.x), 0.5f * (legL.y + legR.y) - 437.0f, 0.5f * (legL.z + legR.z));
        legL.y -= 437.0f;
        legR.y -= 437.0f;
        mMdl.getNodePos(NODE_STONEA, &end);
        end.y -= 800.0f;
        addPolarXZ(end, mRotation.y, 30.0f);
        mCps5[0].cM3dGLin::Set(legL, end);
        mCps5[0].SetR(210.0f);
        addPolarXZ(end, mAng(mRotation.y - 0x4000), 50.0f);
        mCps5[1].cM3dGLin::Set(legR, end);
        mCps5[1].SetR(244.0f);
        addPolarXZ(end, mAng(mRotation.y + 0x4000), 100.0f);
        mCps5[2].cM3dGLin::Set(mid, end);
        mCps5[2].SetR(244.0f);
        dCcS::GetInstance()->Set(&mCps5[0]);
        dCcS::GetInstance()->Set(&mCps5[1]);
        dCcS::GetInstance()->Set(&mCps5[2]);
    }
}
