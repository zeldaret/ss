#include "d/a/b/d_a_b_girahimu_base.h"

#include "c/c_lib.h"
#include "c/c_math.h"
#include "common.h"
#include "d/a/d_a_player.h"
#include "d/a/e/d_a_en_base.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/a/obj/d_a_obj_girahimu_sword_link.h"
#include "d/col/bg/d_bg_s_lin_chk.h"
#include "d/col/c/c_cc_d.h"
#include "d/col/cc/d_cc_d.h"
#include "d/d_cc.h"
#include "d/d_stage_mgr.h"
#include "d/d_vec.h"
#include "d/flag/sceneflag_manager.h"
#include "d/flag/storyflag_manager.h"
#include "d/lyt/d_lyt_boss_caption.h"
#include "d/lyt/msg_window/d_lyt_msg_window.h"
#include "d/snd/d_snd_wzsound.h"
#include "d/t/d_t_sword_battle_game.h"
#include "f/f_base.h"
#include "f/f_manager.h"
#include "f/f_profile_name.h"
#include "m/m3d/m3d.h"
#include "m/m3d/m_anmchr.h"
#include "m/m3d/m_fanm.h"
#include "m/m3d/m_shadow.h"
#include "m/m_angle.h"
#include "m/m_mtx.h"
#include "m/m_quat.h"
#include "m/m_sphere.h"
#include "m/m_vec.h"
#include "nw4r/g3d/g3d_anmchr.h"
#include "nw4r/g3d/res/g3d_resanmchr.h"
#include "nw4r/g3d/res/g3d_resanmtexpat.h"
#include "nw4r/g3d/res/g3d_resfile.h"
#include "nw4r/g3d/res/g3d_resmdl.h"
#include "nw4r/math/math_arithmetic.h"
#include "nw4r/math/math_types.h"
#include "rvl/MTX/mtx.h"
#include "rvl/VI/vi.h"
#include "s/s_Math.h"
#include "sized_string.h"
#include "toBeSorted/attention.h"
#include "toBeSorted/d_emitter.h"

#include <cstdint>

inline s32 angleDiff(s16 a, s16 b) {
    return a - b;
}

STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Wait);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Walk);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Panch);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Catch);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, CatchDamage);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, GetSword);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Link_SwordWait);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Link_SwordWalk);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Link_SwordAttack);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, ReturnSword);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, LinkSwordGuardJust);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, SearchSword);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, HomeWarp);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, PickUpSword);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, ReleaseSword);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, BackStep);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Escape);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, EscapeBack);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, FrontWarp);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, FrontAttack);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, BackWarp);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, BackAttack);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Counter);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, Run);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, RunAttack);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, BackWalk);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, G_SwordDamage);
STATE_VIRTUAL_DEFINE(dAcGirahimuBase_c, KnifeDamage);

SPECIAL_ACTOR_PROFILE(B_GIRAHIMU_BASE, dAcGirahimuBase_c, fProfile::B_GIRAHIMU_BASE, 0x10D, 0, 0);

static dCcD_SrcCps sSrcCps = {
    {
     {AT_TYPE_DAMAGE, 0x3E, {0, 0, 0}, 4, 0, 0, 0, CUT_DIR_NONE, 0},
     {~(AT_TYPE_COMMON0), 0x102, {0, 0, 0x40F}, 0, CUT_DIR_NONE},
     {0xE5},
     },
    {30.0f},
};

static dCcD_SrcCyl sSrcCyl = {
    {
     {AT_TYPE_DAMAGE, 0x3E, {0, 0, 1}, 2, 0, 0, 0, CUT_DIR_NONE, 0},
     {~(AT_TYPE_COMMON0 & ~AT_TYPE_WIND), 0x102, {0, 0, 0x44F}, 8, CUT_DIR_NONE},
     {0xE5},
     },
    {
     120.0f, 220.f,
     }
};
static dCcD_SrcSph sSrcSph = {
    {
     {AT_TYPE_DAMAGE, 0x3E, {0, 0, 0}, 4, 0, 0, 0, CUT_DIR_NONE, 0},
     {AT_TYPE_SWORD, 0x103, {0, 1, 0x44F}, 0, CUT_DIR_NONE},
     {0xE5},
     },
    {40.f}
};

struct dAcGirahimuBase_HIO_c {
    f32 field_0x00;
    f32 field_0x04;
    f32 field_0x08;
    f32 field_0x0C;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1C;
    s16 field_0x20;
    s16 field_0x22;
    s16 field_0x24;
    s16 field_0x26;
    s16 field_0x28;
    s16 field_0x2A;
    f32 field_0x2C;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3C;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4C;
    s16 feld_0x050;

    static const dAcGirahimuBase_HIO_c sHIO;
};

const dAcGirahimuBase_HIO_c dAcGirahimuBase_HIO_c::sHIO = {
    1.05f,  1.05f,  -5.0f, -2.0f, 15.0f, 150.0f, 30.0f, 40.0f, 0x1,  0x5DC, 0x14, 0x1000,
    0x2000, 0xE000, 1.2f,  8.0f,  1.2f,  8.0f,   0.0f,  0.5f,  1.0f, 0.5f,  1.0f, 0x5A,

};

void float_ordering0() {
    1.0f;
    10.0f;
}

void dAcGirahimuBase_c::callback_c::fn_226_DC0(mMtx_c &out, const mAng3_c &rot, const mAng yRot) {
    mVec3_c translation;
    mMtx_c transform;
    out.getTranslation(translation);
    transform.YrotS(yRot);
    transform.YrotM(rot.y);
    transform.XrotM(rot.x);
    transform.YrotM(-yRot);
    MTXConcat(transform, out, out);
    out.setTranslation(translation);
}

void dAcGirahimuBase_c::callback_c::fn_226_E80() {
    mVec3_c v0 = mElblowRTranslation;

    mVec3_c v1 = v0 - mArmRTranslation;
    v1.normalizeRS();

    mVec3_c v2 = mHandRTranslation - v0;
    v2.normalizeRS();

    mVec3_c v3 = mArmRTranslation - v0;
    v3.normalizeRS();

    mVec3_c v4;
    vecCross(v4, v2, v3);
    v4.normalizeRS();

    mVec3_c v5;
    vecCross(v5, v4, v1);
    v5.normalizeRS();

    mVec3_c v6 = v5;
    v5.set(-v4);
    v4.set(-v6);

    mMtx_c m0;
    m0.setBase(0, v1);
    m0.setBase(1, v4);
    m0.setBase(2, v5);

    mQuat_c q0;
    m0.toQuat(q0);
    mArmRRotation.slerpTo(q0, 1.0f, mArmRRotation);
    mArmRTransform.fromQuat(mArmRRotation);
    mArmRTransform.setTranslation(mArmRTranslation);

    mArmRTransform.scaleM(mpGhirahim->mWarpScaleSnapshot);
}

void dAcGirahimuBase_c::callback_c::fn_226_1160() {
    mVec3_c v0 = mElblowRTranslation;

    mVec3_c v1 = mHandRTranslation - v0;
    v1.normalizeRS();

    mVec3_c v2 = mHandRTranslation - v0;
    v2.normalizeRS();

    mVec3_c v3;
    v3 = mArmRTranslation - v0;
    v3.normalizeRS();

    mVec3_c v4;
    vecCross(v4, v2, v3);
    v4.normalizeRS();

    mVec3_c v5;
    vecCross(v5, v4, v1);
    v5.normalizeRS();

    mVec3_c v6 = v5;
    v5.set(-v4);
    v4.set(-v6);

    mMtx_c m0;
    m0.setBase(0, v1);
    m0.setBase(1, v4);
    m0.setBase(2, v5);

    mQuat_c q0;
    m0.toQuat(q0);
    mElbowRRotation.slerpTo(q0, 1.0f, mElbowRRotation);
    mElbowRTransform.fromQuat(mElbowRRotation);

    if (mpGhirahim != nullptr && mpGhirahim->mbCatchingPlayerSword) {
        mVec3_c diff = mHandRTranslation - mArmRTranslation;
        mAng ang = (s32)diff.atan2sX_Z();
        ang = ang - mHeadRotationYCorrection;
        if (ang > 0) {
            mElbowRTransform.XrotM(-ang);
        }
    }
    mElbowRTransform.setTranslation(mElblowRTranslation);
    mElbowRTransform.scaleM(mpGhirahim->mWarpScaleSnapshot);
}

void dAcGirahimuBase_c::callback_c::init(dAcGirahimuBase_c *pGhirahim) {
    field_0x014 = 1.0f;
    mMtx_c m0;
    MTXIdentity(m0);
    (void)mVec3_c(1.0f, 0.0f, 0.0f);
    (void)mVec3_c(0.0f, 0.0f, -1.0f);
    (void)mVec3_c(0.0f, 1.0f, 0.0f);
    m0.toQuat(field_0x004);
    m0.toQuat(mElbowRRotation);
    m0.toQuat(mArmRRotation);
    mpGhirahim = pGhirahim;
    mSlerpFactorTarget = 1.0f;
    mSlerpFactor = 1.0f;
}

void dAcGirahimuBase_c::callback_c::fn_226_1580(u32 node, nw4r::g3d::WorldMtxManip *result, nw4r::g3d::ResMdl) {
    if (node == mNodeID_ArmR) {
        mpArmRManip = result;
        result->GetMtx(mArmRTransform);
        mArmRTransform.getTranslation(mArmRTranslation);
        mVec3_c v0(-40.0f, -20.0f, -15.0f);
        v0.rotY(mHeadRotationYCorrection);
        v0 += mArmRTranslation;
        mArmRUpperArmVector.set(v0);
        if (!mbArmRTransformGet) {
            mbArmRTransformGet = true;
        } else {
            if (mbTrackSword) {
                fn_226_1DD0();
                fn_226_24F0();
                fn_226_24E0();
                fn_226_1160();
                fn_226_E80();
            } else {
                mHandRRotationY = 0;
                sLib::chaseAngle(field_0x0B4.ref(), 0, 0x1000);
                mQuat_c q0;
                mArmRTransform.toQuat(q0);
                mArmRRotation.slerpTo(q0, mSlerpFactor, mArmRRotation);
                if (mSlerpFactor < 1.0f) {
                    mMtx_c m0;
                    mArmRTransform.fromQuat(mArmRRotation);
                    m0.scaleS(mpGhirahim->mWarpScaleSnapshot);
                    MTXConcat(m0, mArmRTransform, mArmRTransform);
                    mArmRTransform.setTranslation(mArmRTranslation);
                }
            }
            result->SetMtx(mArmRTransform);
        }
    } else if (node == mNodeID_ElbowR) {
        mpElbowRManip = result;
        if (!mbElbowRTransformGet) {
            result->GetMtx(mElbowRTransform);
            mElbowRTransform.getTranslation(mElblowRTranslation);
            field_0x128.set(1.0f, 0.0f, 0.0f);
            mbElbowRTransformGet = true;
            mElbowRTransform.getTranslation(mArmRUpperArmVector);
        }

        if (!mbTrackSword) {
            mMtx_c m0;
            mQuat_c q0;
            result->GetMtx(m0);
            m0.toQuat(q0);

            if (mSlerpFactor < 1.0f) {
                mElbowRRotation.slerpTo(q0, mSlerpFactor, mElbowRRotation);
                mElbowRTransform.fromQuat(mElbowRRotation);
                mMtx_c m1;
                m1.scaleS(mpGhirahim->mWarpScaleSnapshot);
                MTXConcat(m1, mElbowRTransform, mElbowRTransform);
                mVec3_c v0(mArmRUpperArmLength, 0.0f, 0.0f);
                mArmRTransform.multVec(v0, v0);
                mElblowRTranslation.set(v0);
                mElbowRTransform.setTranslation(mElblowRTranslation);
            } else {
                mElbowRRotation.slerpTo(q0, mSlerpFactor, mElbowRRotation);
                result->GetMtx(mElbowRTransform);
                mElbowRTransform.getTranslation(mElblowRTranslation);
            }
        }
        result->SetMtx(mElbowRTransform);
    } else if (node == mNodeID_HandR) {
        if (!mbHandRTransformGet) {
            mbHandRTransformGet = true;
            result->GetMtx(mHandRTransform);
        }
        if (mbTrackSword) {
            if (mpGhirahim && !mpGhirahim->mbCatchingPlayerSword) {
                mMtx_c m0;
                result->GetMtx(m0);
                m0.setTranslation(mHandRTranslation);
                sLib::chaseAngle(mHandRRotationY.ref(), 0x2000, 0x200);
                m0.YrotM(mHandRRotationY);
                mQuat_c q0;
                m0.toQuat(q0);
                mHandRRotation.slerpTo(q0, mSlerpFactor, mHandRRotation);
                mHandRTransform.fromQuat(mHandRRotation);
                mHandRTransform.setTranslation(mHandRTranslation);
            }
        } else {
            mHandRRotationY = 0;
            if (mSlerpFactor < 1.0f) {
                mMtx_c m0;
                mQuat_c q0;
                result->GetMtx(m0);
                m0.toQuat(q0);
                mHandRRotation.slerpTo(q0, 1.0f, mHandRRotation);
                mHandRTransform.fromQuat(mHandRRotation);

                mMtx_c scale;
                scale.scaleS(mpGhirahim->mWarpScaleSnapshot);
                MTXConcat(scale, mHandRTransform, mHandRTransform);
                mVec3_c v0(mArmRForearmLength, 0.0f, 0.0f);
                mElbowRTransform.multVec(v0, v0);
                mHandRTranslation.set(v0);
                mHandRTransform.setTranslation(mHandRTranslation);
            } else {
                result->GetMtx(mHandRTransform);
                mHandRTransform.getTranslation(mHandRTranslation);
                mHandRTransform.toQuat(mHandRRotation);
            }

            if (mpGhirahim) {
                mHandRAdjustedPosition = mHandRTranslation - mArmRTranslation;
                mHandRAdjustedPosition.rotY(-mpGhirahim->mRotation.y);
            }
        }
        result->SetMtx(mHandRTransform);
    }
}

void dAcGirahimuBase_c::callback_c::fn_226_1B60(mVec3_c &out) {
    mMtx_c swordMtx;
    dAcPy_c::GetLinkM()->getSwordModelMatrix(&swordMtx);
    swordMtx.m[0][3] = 0.0f;
    swordMtx.m[1][3] = 0.0f;
    swordMtx.m[2][3] = 0.0f;

    mVec3_c v0(-1.0f, 0.0f, 0.0f);
    mVec3_c v1(0.0f, -1.0f, 0.0f);
    mVec3_c v2(0.0f, 0.0f, -1.0f);
    swordMtx.multVec(v0, v0);
    swordMtx.multVec(v1, v1);
    swordMtx.multVec(v2, v2);

    (void)v2.atan2sX_Z();

    mVec3_c v4(-5.0f, -2.0f, 15.0f);
    if (mpGhirahim != nullptr && !mpGhirahim->mbCatchingPlayerSword) {
        v4.z = 0.0f;
    }
    swordMtx.multVec(v4, v4);

    mVec3_c v5 = dAcPy_c::GetLinkM()->getSwordPos() - dAcPy_c::GetLinkM()->vt_0x278();
    if (mpGhirahim != nullptr && !mpGhirahim->mbCatchingPlayerSword) {
        v5 *= 1.0f;
    } else {
        v5 *= 0.9f;
    }
    const mVec3_c &vt278 = dAcPy_c::GetLinkM()->vt_0x278();

    v5 += vt278;
    v5 += v4;
    if (mpGhirahim != nullptr && !mpGhirahim->mbCatchingPlayerSword) {
        v5.y -= 5.0f;
    }

    out.set(v5);
}

void dAcGirahimuBase_c::callback_c::fn_226_1DD0() {
    0.5f; // float ordering
    mMtx_c swordMtx;
    dAcPy_c::GetLinkM()->getSwordModelMatrix(&swordMtx);
    swordMtx.m[0][3] = 0.0f;
    swordMtx.m[1][3] = 0.0f;
    swordMtx.m[2][3] = 0.0f;

    mVec3_c v0(-1.0f, 0.0f, 0.0f);
    mVec3_c v1(0.0f, -1.0f, 0.0f);
    mVec3_c v2(0.0f, 0.0f, -1.0f);
    swordMtx.multVec(v0, v0);
    swordMtx.multVec(v1, v1);
    swordMtx.multVec(v2, v2);

    mVec3_c v3;
    fn_226_1B60(v3);

    mVec3_c v4 = v3;
    mVec3_c v5;
    v5 = v3 - mArmRTranslation;

    if (v5.mag() >= (mArmRUpperArmLength + mArmRForearmLength) * 0.9f) {
        field_0x050 = true;
    } else {
        field_0x050 = false;
    }
    field_0x0B4.set(0);
    if (mpGhirahim != nullptr && !mpGhirahim->mbCatchingPlayerSword) {
        if (field_0x050) {
            v3 -= mArmRTranslation;
            v3.normalizeRS();
            v3 *= (mArmRUpperArmLength + mArmRForearmLength) * 0.9f;
            v3 += mArmRTranslation;
        }
        mVec3_c v6 = v3 - mArmRTranslation;

        dAcGirahimuBase_c *pAc = mpGhirahim;
        mAng ang = mAng((s32)v6.atan2sX_Z());
        ang = ang - pAc->mRotation.y;
        mAng a;
        switch (ang) {
            case 0x2000 ... INT32_MAX: {
                a = 0x2000 - ang;
                v6.rotY(a);
                v6 += mArmRTranslation;
                v3 = v6;
            } break;
            case -0x1FFF ... 0x1FFF: {
                // Do Nothing
            } break;
            default: {
                a = -0x2000 - ang;
                v6.rotY(a);
                v6 += mArmRTranslation;
                v3 = v6;
            } break;
        }

        mVec3_c v7 = v3 - mArmRTranslation;
        v7.rotY(-mpGhirahim->mRotation.y);

        if (mpGhirahim->mHealth >= 100) {
            if (--mHandRRetargetTimer <= 0) {
                mHandRRetargetTimer = 60;
                f32 z = v7.z;
                v7.z = 0.0f;
                v7.normalizeRS();
                v7 *= 40.0f;
                v7.z = z;
                field_0x26C.set(v7);
            }
            v7.set(field_0x26C);
        }
        if (mpGhirahim->mTrackSnapTimer > 0) {
            cLib::addCalcPos2(&mHandRAdjustedPosition, v7, 0.2f, 1000.0f);
        } else {
            cLib::addCalcPos2(&mHandRAdjustedPosition, v7, 0.2f, mHandRPositionMaxStep);
        }

        mVec3_c v8 = v7 - mHandRAdjustedPosition;
        f32 magV8 = v8.mag();

        mVec3_c v9 = mArmRTranslation;
        v9.y -= 10.0f;

        mHandRTargetDistance = magV8;

        mMtx_c m0;
        m0.transS(v9);
        m0.YrotM(mpGhirahim->mRotation.y);
        m0.inverse();

        mVec3_c v10 = mHandRTranslation;
        m0.multVec(v10, v10);
        v10.z = 0.0f;
        field_0x2E0.set(v10);

        field_0x2D8 = v10.mag();

        m0.transS(mHandRTranslation);
        m0.YrotM(mpGhirahim->mRotation.y);
        m0.inverse();
        m0.multVec(v4, v4);

        v4.z = 0.0f;
        field_0x2EC.set(v4);
        mVec3_c v11 = mHandRAdjustedPosition;
        v11.rotY(mpGhirahim->mRotation.y);
        v11 += mArmRTranslation;
        cLib::addCalcPos2(&mHandRTranslation, v11, 0.5f, 100.0f);
    } else {
        mHandRRotationY = 0;
        mHandRTranslation.set(v3);
        if (mpGhirahim != nullptr) {
            mHandRAdjustedPosition.set(mHandRTranslation - mArmRTranslation);
            mHandRAdjustedPosition.rotY(-mpGhirahim->mRotation.y);
        }
        mMtx_c m1;
        m1.setBase(0, v2);
        m1.setBase(1, v1);
        m1.setBase(2, v0);

        mQuat_c q0;
        m1.toQuat(q0);

        mHandRRotation.slerpTo(q0, mSlerpFactor, mHandRRotation);
        mHandRTransform.fromQuat(mHandRRotation);
        mHandRTransform.setTranslation(mHandRTranslation);
        mHandRTransform.scaleM(1.05f, 1.05f, 1.05f);
    }
}

void dAcGirahimuBase_c::callback_c::fn_226_24E0() {
    return;
}

void dAcGirahimuBase_c::callback_c::fn_226_24F0() {
    mVec3_c v1;
    mVec3_c v2;
    mVec3_c v3 = mHandRTranslation;
    mVec3_c v4 = mArmRUpperArmVector;
    mVec3_c v5 = v4 - v3;
    v5.normalizeRS();
    v5 *= mArmRForearmLength;
    v5 += v3;

    v4 = v5;
    v1 = mArmRTranslation - v3;
    v1.normalizeRS();
    v1 *= mArmRForearmLength;
    v1 += v3;
    if (v1.y <= v4.y) {
        f32 f = v1.y - v4.y;
        v4.y += f;
    }
    mVec3_c v6 = mArmRTranslation - v4;
    v6.normalizeRS();
    v6 *= mArmRUpperArmLength;
    v6 += v4;

    v1 = v6 - v3;
    v2 = mArmRTranslation - v3;

    v1.angle(v2);

    mQuat_c q;
    q.slerp(v1, v2, 1.0f);
    mMtx_c m;
    m.fromQuat(q);

    mVec3_c v7 = v4 - v3;
    m.multVec(v7, v7);
    v7 += v3;

    v4 = v7;

    v1 = v4 - mArmRTranslation;
    v1.normalizeRS();
    v1 *= mArmRUpperArmLength;
    v1 += mArmRTranslation;

    v4 = v1;

    v1 = v4 - mHandRTranslation;
    v1.normalizeRS();
    v1 *= mArmRForearmLength;
    v1 += mHandRTranslation;

    v4 = v1;
    cLib::addCalcPos2(&mElblowRTranslation, v4, 0.5f, 100.0f);
}

void dAcGirahimuBase_c::callback_c::timingB(u32 node, nw4r::g3d::WorldMtxManip *result, nw4r::g3d::ResMdl i_mdl) {
    fn_226_1580(node, result, i_mdl);

    mMtx_c m0;
    if (node == mNodeID_Head) {
        result->GetMtx(m0);
        m0.getTranslation(mHeadTranslation);

        mMtx_c m1;
        result->GetMtx(m1);
        fn_226_3150(m1);

        mAng3_c a0(mHeadRotationX, mHeadRotationY, 0);
        fn_226_DC0(m0, a0, mHeadRotationYCorrection);
        result->SetMtx(m0);
    } else if (node == mNodeID_Hair1) {
        mMtx_c m1;
        result->GetMtx(m1);
        m1.YrotM(-field_0x062.y);
        m1.ZrotM(field_0x062.z);
        result->SetMtx(m1);
    } else if (node == mNodeID_Hair2) {
        mMtx_c m1;
        result->GetMtx(m1);
        m1.YrotM(-field_0x062.y);
        m1.ZrotM(field_0x062.z);
        result->SetMtx(m1);
    } else if (node == mNodeID_Hair3) {
        mMtx_c m1;
        result->GetMtx(m1);
        m1.YrotM(-field_0x062.y);
        m1.ZrotM(field_0x062.z);
        result->SetMtx(m1);
    } else if (node == mNodeID_Spine1) {
        if (mbTrackSword) {
            if (mpGhirahim->mHandHoldTimer <= 0) {
                mVec3_c v0;
                fn_226_1B60(v0);
                dAcGirahimuBase_c *pGhirahim = mpGhirahim;
                mAng ang = cLib::targetAngleY(mpGhirahim->mPosition, v0);
                ang = ang - pGhirahim->mRotation.y;
                if (mpGhirahim->mAnmIDBody != ANM_WaitA) {
                    sLib::chaseAngle(field_0x062.x.ref(), ang / 3, 0x80);
                } else {
                    static s32 divVal = {2};
                    sLib::chaseAngle(field_0x062.x.ref(), ang / divVal, 0x80);
                }
            }
        } else {
            sLib::chaseAngle(field_0x062.x.ref(), 0, 0x80);
        }
        result->GetMtx(m0);
        mAng3_c a0(mSpineRotationX, mSpineRotationY, 0);
        fn_226_DC0(m0, a0, mSpineRotationYCorrection);
        m0.XrotM(field_0x062.x);
        result->SetMtx(m0);
    } else if (node == mNodeID_Spine2) {
        result->GetMtx(m0);
        mAng3_c a0(mSpineRotationX, mSpineRotationY, 0);
        fn_226_DC0(m0, a0, mSpineRotationYCorrection);
        m0.XrotM(field_0x062.x);
        result->SetMtx(m0);
    } else if (node == mNodeID_ElbowR) {
        fn_226_2FD0();
        result->GetMtx(m0);
        m0.YrotM(mElbowRRotationY);
        result->SetMtx(m0);
    } else if (node == mNodeID_ElbowL) {
        fn_226_3080();
        result->GetMtx(m0);
        m0.YrotM(mElbowLRotation);
        result->SetMtx(m0);
    } else if (node == mNodeID_KneeL) {
        result->GetMtx(m0);
        mAng3_c a0(0, mLegRotationY / 2, 0);
        fn_226_DC0(m0, a0, mpGhirahim->mRotation.y);
        result->SetMtx(m0);
    } else if (node == mNodeID_KneeR) {
        result->GetMtx(m0);
        mAng3_c a0(0, mLegRotationY / 2, 0);
        fn_226_DC0(m0, a0, mpGhirahim->mRotation.y);
        result->SetMtx(m0);
    } else if (node == mNodeID_LegL) {
        result->GetMtx(m0);
        mAng3_c a0(0, mLegRotationY / 2, 0);
        fn_226_DC0(m0, a0, mpGhirahim->mRotation.y);
        result->SetMtx(m0);
    } else if (node == mNodeID_LegR) {
        result->GetMtx(m0);
        mAng3_c a0(0, mLegRotationY / 2, 0);
        fn_226_DC0(m0, a0, mpGhirahim->mRotation.y);
        result->SetMtx(m0);
    }
}

void dAcGirahimuBase_c::callback_c::fn_226_2FD0() {
    sLib::chaseAngle(mElbowRRotationYAmplitude.ref(), 0, 0x150);
    mElbowRRotationYPhase += 0x3500;
    mElbowRRotationY = mElbowRRotationYAmplitude * mElbowRRotationYPhase.sin();
}

void dAcGirahimuBase_c::callback_c::fn_226_3080() {
    sLib::chaseAngle(mElbowLRotationYAmplitude.ref(), 0, 0x150);
    mElbowLRotationYPhase += 0x3500;
    mElbowLRotation = mElbowLRotationYAmplitude * mElbowLRotationYPhase.sin();
}

void dAcGirahimuBase_c::callback_c::updateSlerpFactor() {
    sLib::chase(&mSlerpFactor, mSlerpFactorTarget, 0.05f);
}

void dAcGirahimuBase_c::callback_c::fn_226_3150(mMtx_c &m) {
    if (mbLookAtTarget && mpGhirahim->mLookAtOverrideTimer <= 10) {
        mVec3_c v0;
        m.getTranslation(v0);
        m.m[0][3] = m.m[1][3] = m.m[2][3] = 0.0f;
        mVec3_c v1(0.0f, 1.0f, 0.0f);
        m.multVec(v1, v1);
        s16 a0 = v1.atan2sX_Z();
        s16 a1 = v1.atan2sY_XZ();
        mHeadRotationYTarget = cLib::targetAngleY(v0, mpGhirahim->mLookAtTarget) - a0;
        mHeadRotationXTarget = -(cLib::targetAngleX(v0, mpGhirahim->mLookAtTarget) - a1);
    } else {
        mHeadRotationYTarget = 0;
        mHeadRotationXTarget = 0;
    }

    if (mHeadRotationYTarget > 0x3000) {
        mHeadRotationYTarget.set(0x3000);
    } else if (mHeadRotationYTarget < -0x3000) {
        mHeadRotationYTarget = -0x3000;
    }

    sLib::addCalcAngle(mHeadRotationY.ref(), mHeadRotationYTarget, 2, 0x500);
    sLib::addCalcAngle(mHeadRotationX.ref(), mHeadRotationXTarget, 2, 0x500);

    if (mHeadRotationX < 0x2000) {
        if (mHeadRotationX + 0x1FFF > 0x3FFEu) {
            mHeadRotationX = -0x2000;
        }
    } else {
        mHeadRotationX.set(0x2000);
    }
}

void dAcGirahimuBase_c::initializeState_Wait() {
    mCollisionMode = COLLISION_MODE_CATCH;
    setAnm("WaitA", 0, nullptr, m3d::PLAY_MODE_4, 30.0f, 1.0f);
    mCallback.mbLookAtTarget = true;

    mSubstateTimer = 200;
    mMovePoseTimer = 400;
    mIdleAttackTimer = 300;

    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
    if (dAcPy_c::GetLinkM()->isUsingSword()) {
        mCallback.mbTrackSword = true;
        mCallback.mSlerpFactorTarget = 0.2f;
        mCallback.mSlerpFactor = 0.2f;
    } else {
        mCallback.mbTrackSword = false;
        mCallback.mSlerpFactorTarget = 1.0f;
    }
}
void dAcGirahimuBase_c::executeState_Wait() {
    bool b0 = false;
    if (dAcPy_c::GetLinkM()->isUsingSword() && mDistanceToPlayer <= 250.0f) {
        b0 = true;
    }

    if (dAcPy_c::GetLinkM()->isUsingSword() && mDistanceToPlayer <= 370.0f) {
        updateSwordTracking();
    } else {
        mCallback.mbTrackSwordStart = false;
        mCallback.mbTrackSword = false;
    }

    if (dAcPy_c::GetLinkM()->getBeetleInFlight() != nullptr) {
        return;
    }
    mVec3_c distanceFromStart = mPosition - mStartingPos;
    mVec3_c v1(0.0f, 0.0f, 1.0f);
    v1.rotY(mRotation.y);
    if (mDistanceFromStart >= 1500.0f && distanceFromStart.dot(v1) < 0.0f) {
        mCurrentAttack = MOVE_WARP;
        changeState(StateID_HomeWarp);
        return;
    }
    if (mSubstateTimer <= 0 && mSwordLink.get()->isStick()) {
        changeState(StateID_SearchSword);
        return;
    }

    if (checkCreateKnife()) {
        return;
    }

    if (mSwordLink.get()->isStick()) {
        if (mSubstateTimer % 100 > 50) {
            mLookAtTarget = mSwordLink.get()->mPosition;
        }
        return;
    }

    if (mIdleAttackTimer <= 0) {
        setStateIdleAttack();
        return;
    }

    if (!b0) {
        changeState(StateID_Walk);
        return;
    }
    if (!(mSwordLink.get()->isStick() || turn(mAngleToPlayer))) {
        if (mDistanceToPlayer <= 215.0f && --mIdleAttackTimer <= 0) {
            mIdleAttackTimer = 0;
        }

        setAnmHip("WaitA", ANM_WaitA, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }

    if (mAnmIDShoulderL == ANM_MovePose && mAnmChrs[ANMIDX_ShoulderL].checkFrame(43.0f)) {
        setAnmShoulderL("WaitA", ANM_WaitA, m3d::PLAY_MODE_4, 15.0f, 1.0f);
        setAnmHead("WaitA", ANM_WaitA, m3d::PLAY_MODE_4, 15.0f, 1.0f);
    }
    if (mMovePoseTimer <= 0) {
        setAnmShoulderL("MovePose", ANM_MovePose, m3d::PLAY_MODE_4, 15.0f, 1.0f);
        setAnmHead("MovePose", ANM_MovePose, m3d::PLAY_MODE_4, 15.0f, 1.0f);

        mMovePoseTimer = 400 + cM::rndInt(100);
    }

    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
}
void dAcGirahimuBase_c::finalizeState_Wait() {
    mSubstate = 0;
    mCallback.mbTrackSword = false;
    mCallback.mSlerpFactorTarget = 1.0f;
}

void dAcGirahimuBase_c::initializeState_Walk() {
    if (dAcPy_c::GetLinkM()->getBeetleInFlight() != nullptr) {
        changeState(StateID_Wait);
        return;
    }

    mCollisionMode = COLLISION_MODE_CATCH;
    setAnm("Walk", ANM_Walk, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.0f);

    mCallback.mbLookAtTarget = true;
    mCallback.mbTrackSword = false;
    mCallback.mSlerpFactorTarget = 1.0f;

    if (dAcPy_c::GetLinkM()->isUsingSword()) {
        mCallback.mbTrackSword = true;
        mCallback.mSlerpFactorTarget = 0.5f;
        mCallback.mSlerpFactor = 0.0f;
    } else {
        mCallback.mbTrackSword = false;
        mCallback.mSlerpFactorTarget = 1.0f;
    }
    mCallback.mHandRPositionMaxStep = 0.0f;
}
void dAcGirahimuBase_c::executeState_Walk() {
    if (mSwordLink.get()->isStick()) {
        changeState(StateID_Wait);
        return;
    }

    updateSwordTracking();

    if (mCallback.mbTrackSword) {
        setAnmShoulderR("WaitA", ANM_WaitA, m3d::PLAY_MODE_4, 15.0f, 1.0f);
    } else {
        mCallback.mHandRRetargetTimer = 0;
        mCallback.mHandRTargetDistance = 10.0f;
        setAnmShoulderR("Walk", ANM_Walk, m3d::PLAY_MODE_4, 15.0f, 1.0f);
    }

    if (dAcPy_c::GetLinkM()->isUsingSword()) {
        if (mDistanceToPlayer <= 200.0f) {
            changeState(StateID_Wait);
            return;
        }
    } else {
        if (mDistanceToPlayer <= 150.0f) {
            changeState(StateID_Panch);
            return;
        }
    }
    walkTowardPlayer(6.0f);
}
void dAcGirahimuBase_c::finalizeState_Walk() {}

void dAcGirahimuBase_c::initializeState_Panch() {
    setAnm("AttackBinta", ANM_AttackBinta, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    mCallback.mbLookAtTarget = true;
    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
}
void dAcGirahimuBase_c::executeState_Panch() {
    mForceGuardTimer = 60;
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    if (mAnmChrs[ANMIDX_Body].checkFrame(18.0f)) {
        mCcHand.SetR(100.0f);
        mCcHand.ClrCoSet();
        mCcHand.OnAtSet();
        mCcHand.SetAtFlagsUpper(0x40000);
        return;
    }
    if (mAnmChrs[ANMIDX_Body].checkFrame(22.0f)) {
        mCcHand.SetR(40.0f);
        mCcHand.ClrAtSet();
        mCcHand.SetAtFlagsUpper(0);
        return;
    }

    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeState(StateID_Wait);
        return;
    }
}
void dAcGirahimuBase_c::finalizeState_Panch() {
    mCcHand.OnCoSet();
    mCcHand.SetR(40.0f);
    mCcHand.ClrAtSet();
    mCcHand.SetAtFlagsUpper(0);
    mHandHoldTimer = 0;
    mForceGuardTimer = 60;
}

void dAcGirahimuBase_c::initializeState_Catch() {
    s32 flag = getFromParams(0, 0xFF);
    if (flag != 0xFF) {
        // 0xC0 -> zone temp flag: 0x1 01
        SceneflagManager::sInstance->setFlag(mRoomID, flag);
    }
    vanishKnives();

    mCollider.ClrCo();
    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;

    mbSubstateFlag = false;
    if (!mbFirstTongue || cM::rndInt(100) > 50) {
        mbFirstTongue = true;
        mbSubstateFlag = true;
        setAnm("Catch", ANM_Catch, "Catch", ANM_Catch, "FaceTongue", ANM_FaceTongue, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        setAnm("Catch", ANM_Catch, "Catch", ANM_Catch, "FaceSmaile", ANM_FaceSmaile, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }

    mCallback.mbLookAtTarget = true;
    dAcPy_c::GetLinkM()->set0x439F(this, 7);
    mCallback.field_0x014 = 1.0f;
    mCallback.mSlerpFactorTarget = 0.5f;
    mSubstateTimer = 4;
    mCatchTimer = 300;
    if (!mbFirstLinkSwordWaitEnter) {
        mCatchTimer = 75;
    }
}
void dAcGirahimuBase_c::executeState_Catch() {
    if (mSubstateTimer <= 0) {
        mbCatchingPlayerSword = true;
        mCallback.mbTrackSword = true;

        if (updateSwordGrabAnim()) {
            return;
        }
    }

    if (mSubstateTimer <= 0 && !dAcPy_c::GetLinkM()->IfCurrentActionToActor(this, 0xA9 /* ??? */)) {
        changeStateNext();
        return;
    }

    mLookAtTarget += dAcPy_c::GetLink()->getSwordPos();
    mLookAtTarget *= 0.5f;
    if (--mCatchTimer <= 0) {
        changeStateGetPlayerSword();
        return;
    }

    if (mAnmChrs[ANMIDX_Body].isStop()) {
        if (mbSubstateFlag) {
            setAnm(
                "CatchLoop", ANM_CatchLoop, "CatchLoop", ANM_CatchLoop, "FaceTongue", ANM_FaceTongue, m3d::PLAY_MODE_4,
                5.0f, 1.0f
            );
        } else {
            setAnm(
                "CatchLoop", ANM_CatchLoop, "CatchLoop", ANM_CatchLoop, "FaceSmaile", ANM_FaceSmaile, m3d::PLAY_MODE_4,
                5.0f, 1.0f
            );
        }
    }

    sLib::chaseAngle(mRotation.y.ref(), cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition), 0x500);
}
void dAcGirahimuBase_c::finalizeState_Catch() {
    mCallback.mbTrackSword = false;
    mbCatchingPlayerSword = false;
    mCollider.CoSet();
    mCallback.mSlerpFactorTarget = 1.0f;
    s32 flag = getFromParams(0, 0xFF);
    if (flag != 0xFF) {
        // 0xC0 -> zone temp flag: 0x1 01
        SceneflagManager::sInstance->unsetFlag(mRoomID, flag);
    }
}

void dAcGirahimuBase_c::initializeState_ReleaseSword() {
    mHandEffectTimer = 0;
    mHandHoldTimer = 0;

    mCallback.mbLookAtTarget = false;
    mCollisionMode = COLLISION_MODE_CATCH;
    mCcHand.ClrTgSet();
    mCyl0.OnTgSet();

    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
}
void dAcGirahimuBase_c::executeState_ReleaseSword() {
    mbVulnerable = true;
    setTgVulnerable();
    mCcHand.ClrTgSet();

    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    mCallback.mbTrackSword = false;

    if (mAnmChrs[ANMIDX_Body].checkFrame(35.0f)) {
        mCallback.mbTrackSword = false;
    }
    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeStateNext();
    }
}
void dAcGirahimuBase_c::finalizeState_ReleaseSword() {
    mCallback.mHandRRetargetTimer = 0;
    mCcHand.OnTgSet();
}

void dAcGirahimuBase_c::initializeState_G_SwordDamage() {}
void dAcGirahimuBase_c::executeState_G_SwordDamage() {}
void dAcGirahimuBase_c::finalizeState_G_SwordDamage() {}

void dAcGirahimuBase_c::initializeState_KnifeDamage() {
    mCcBody.OnTgSet();
    setAnm("KnifeDamage", ANM_KnifeDamage, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    mVec3_c pos = mPosition;
    pos.y += 100.0f;
    getSoundSource()->startSoundAtPosition(SE_Girahim_DMG_KNIFE, pos);

    mCallback.mbLookAtTarget = false;
    mSubstate = 0;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mCollisionMode = COLLISION_MODE_ESCAPE;
    mConsecutiveHitCount = 0;
}
void dAcGirahimuBase_c::executeState_KnifeDamage() {
    mbStandardDamage = true;
    if (mAnmChrs[ANMIDX_Body].isStop()) {
        mConsecutiveHitCount = 0;

        if (mDistanceToPlayer < 500.0f) {
            changeState(StateID_BackStep);
        } else {
            changeStateNext();
        }
    }
}
void dAcGirahimuBase_c::finalizeState_KnifeDamage() {
    mConsecutiveHitCount = 0;
}

void dAcGirahimuBase_c::initializeState_CatchDamage() {}
void dAcGirahimuBase_c::executeState_CatchDamage() {}
void dAcGirahimuBase_c::finalizeState_CatchDamage() {}

void dAcGirahimuBase_c::initializeState_LinkSwordGuardJust() {
    mCollisionMode = COLLISION_MODE_CATCH;
    mCallback.mSlerpFactorTarget = 1.0f;
    if (mAnmIDBody == ANM_AttackLSwordA) {
        setAnm("GuardLSwordA", ANM_GuardLSwordA, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        setAnm("GuardLSwordB", ANM_GuardLSwordB, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }
    mCallback.mbLookAtTarget = false;
    mbUsingPlayerSword = false;

    mVec3_c throwForce(0.0f, 0.0f, 600.0f);
    throwForce.rotY(mRotation.y - 0x7500);
    throwForce += mPosition;
    mSwordLink.get()->setThrow(throwForce, 0x1200, 29.0f);
}
void dAcGirahimuBase_c::executeState_LinkSwordGuardJust() {
    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeState(StateID_SearchSword);
    }
}
void dAcGirahimuBase_c::finalizeState_LinkSwordGuardJust() {}

void dAcGirahimuBase_c::initializeState_GetSword() {
    mCollisionMode = COLLISION_MODE_LINK_SWORD;
    mHandHoldTimer = 0;
    mbCatchingPlayerSword = true;

    setAnm("GetSword", ANM_GetSword, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);

    mCallback.field_0x014 = 1.0f;
    mCallback.mbLookAtTarget = true;
    mCallback.mSlerpFactorTarget = 1.0f;
    mCallback.mbTrackSword = true;

    s32 flag = getFromParams(0, 0xFF);
    if (flag != 0xFF) {
        // 0xC1 -> zone temp flag: 0x1 02
        SceneflagManager::sInstance->unsetFlag(mRoomID, flag + 1);
    }
}
void dAcGirahimuBase_c::executeState_GetSword() {
    if (updateSwordGrabAnim()) {
        mHandEffectTimer = 0;
        mSwordLink.get()->setHide();
        return;
    }

    if (mAnmChrs[ANMIDX_Body].getFrame() >= 8.0f) {
        mLookAtTarget = mSwordLink.get()->mPosition;
    }

    if (dAcPy_c::GetLinkM()->IfCurrentActionToActor(this, 0xA9 /* ??? */) && mAnmChrs[ANMIDX_Body].checkFrame(8.0f)) {
        if (dAcPy_c::GetLinkM()->vt_0x084(this, 0xA9 /* ??? */)) {
            mCallback.mbTrackSword = false;
            mbCatchingPlayerSword = false;
            setSwordLinkTransformPlayer();
            mSwordLink.get()->setGetSword();
        } else {
            clearAnms();
            setAnm("FreeUp", ANM_FreeUp, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
            changeState(StateID_ReleaseSword);
            return;
        }
    } else if (mAnmChrs[ANMIDX_Body].getFrame() < 8.0f &&
               !dAcPy_c::GetLinkM()->IfCurrentActionToActor(this, 0xA9 /* ??? */)) {
        clearAnms();
        setAnm("FreeUp", ANM_FreeUp, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
        changeState(StateID_ReleaseSword);
        return;
    }

    if (mAnmChrs[ANMIDX_Body].checkFrame(36.0f)) {
        mVec3_c unused = mCallback.mHandRTranslation - mPosition;
        unused.rotY(-mRotation.y);

        mbUsingPlayerSword = true;
        mSwordLink.get()->setEquip();
        mHoldPlayerSwordTimer = 250;
    }
    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeState(StateID_Link_SwordWait);
    }
}
void dAcGirahimuBase_c::finalizeState_GetSword() {
    mHandEffectTimer = 0;
    mbCatchingPlayerSword = false;
}

void dAcGirahimuBase_c::initializeState_SearchSword() {
    mCallback.mbLookAtTarget = true;
    setAnm("Walk", ANM_Walk, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.2f);
    mCcBody.OnTgSet();
}
void dAcGirahimuBase_c::executeState_SearchSword() {
    mbAngleFollowsRotation = false;

    if (mSwordLink.get()->isHide()) {
        mVec3_c distFromHome = mStartingPos - mPosition;
        if (distFromHome.absXZ() > 800.0f) {
            changeState(StateID_HomeWarp);
        } else {
            changeState(StateID_Wait);
        }
        return;
    }

    mLookAtTarget = mSwordLink.get()->mPosition;
    s16 yTarget = cLib::targetAngleY(mPosition, mSwordLink.get()->mPosition);
    sLib::chaseAngle(mRotation.y.ref(), yTarget, 0x200);
    sLib::chaseAngle(mAngle.y.ref(), yTarget, 0x200);

    s32 f0 = yTarget - mRotation.y;
    f32 f = 1.f - std::abs(mAng(f0).normal_c());
    if (f <= 0.9f) {
        f = 0.0f;
        setTurnAnimation(yTarget);
    } else {
        setAnm("Walk", ANM_Walk, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.2f);
    }
    mSpeedTarget = f * 8.0f * mAnmChrs[ANMIDX_Body].getRate();
    mVec3_c v = mSwordLink.get()->mPosition - mPosition;
    mAng a0 = (s32)v.atan2sX_Z();
    a0 = a0 - mRotation.y;
    if (v.absXZ() < 100.0f && mAng(a0).abs() < 0x4000) {
        changeState(StateID_PickUpSword);
    }
}
void dAcGirahimuBase_c::finalizeState_SearchSword() {
    mbAngleFollowsRotation = true;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mCcBody.ClrTgSet();
}

void dAcGirahimuBase_c::initializeState_HomeWarp() {
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    setAnm("MovePose", ANM_MovePose, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.5f);
    mCallback.mbLookAtTarget = true;
    mSubstate = 0;
    mCollisionMode = COLLISION_MODE_NONE;
}
void dAcGirahimuBase_c::executeState_HomeWarp() {
    mCcHand.ClrTgSet();
    mCcBody.ClrTgSet();
    mCollider.ClrCo();

    updateSwordTracking();

    switch (mSubstate) {
        case 0: {
            if (mAnmChrs[ANMIDX_Body].getFrame() >= 10.0f && sLib::chase(&mWarpScale.x, 0.0f, 0.2f)) {
                mSubstate++;
                mVec3_c v0 = dAcPy_c::GetLink()->mPosition - mStartingPos;
                if (v0.absXZ() - 500.0f > 1000.0f) {
                    f32 f = 1000.0f;
                    v0.y = 0.0f;
                    v0.normalizeRS();
                    v0 *= f;
                    v0 += mStartingPos;
                    setPosition(v0);
                    setOldPosition(v0);
                } else {
                    setPosition(mStartingPos);
                    setOldPosition(mStartingPos);
                }
                mRotation.y = cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition);
                mWarpScale.set(0.0f, 0.0f, 0.0f);
                mSubstateTimer = 20;
            }
        } break;
        case 1: {
            if (mSubstateTimer <= 0) {
                mSubstate++;
                mWarpScale.set(0.0f, 1.05f, 1.05f);
            }
        } break;
        case 2: {
            mCollider.CoSet();
            if (sLib::chase(&mWarpScale.x, 1.05f, 0.2f)) {
                if (mbUsingPlayerSword) {
                    changeState(StateID_Link_SwordWait);
                } else {
                    changeStateNext();
                }
            }
        } break;
    }
}
void dAcGirahimuBase_c::finalizeState_HomeWarp() {
    mCallback.mHandRRetargetTimer = 0;
    mSubstate = 0;
}

void dAcGirahimuBase_c::initializeState_PickUpSword() {
    mHoldPlayerSwordTimer = 250;

    setAnm("PickUp02", ANM_PickUp02, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    mCallback.mbLookAtTarget = true;

    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
}
void dAcGirahimuBase_c::executeState_PickUpSword() {
    if (mSwordLink.get()->isHide()) {
        changeStateNext();
        return;
    }

    mLookAtTarget = mSwordLink.get()->mPosition;

    if (mAnmChrs[ANMIDX_Body].checkFrame(16.0f)) {
        mbUsingPlayerSword = true;
        mSwordLink.get()->setEquip();
    }

    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeState(StateID_Link_SwordWait);
    }
}
void dAcGirahimuBase_c::finalizeState_PickUpSword() {}

void dAcGirahimuBase_c::initializeState_Link_SwordWait() {
    mCollisionMode = COLLISION_MODE_LINK_SWORD;
    mbFirstLinkSwordWaitEnter = true;
    if (!mbLinkSwordWaitFirstComplete) {
        // Hah, quite the sword you have here. ...
        mFlowMgr.triggerEntryPoint(201, 0x39, 0, 0);
        setAnm("LookSword", ANM_LookSword, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        mCallback.mbLookAtTarget = false;
    } else {
        setAnm("WaitBtB", ANM_WaitBtB, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        mCallback.mbLookAtTarget = true;
    }
    mbUsingPlayerSword = true;
    mSwordLink.get()->setEquip();
    mSubstateTimer = 10;
    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
}
void dAcGirahimuBase_c::executeState_Link_SwordWait() {
    if (!mbLinkSwordWaitFirstComplete) {
        mFlowMgr.checkFinished();
    }

    mCcBody.SetR(40.0f);
    if (mHoldPlayerSwordTimer <= 0) {
        changeState(StateID_ReturnSword);
        return;
    }

    if (mAnmIDBody == ANM_LookSword) {
        if (mAnmChrs[ANMIDX_Body].isStop()) {
            changeState(StateID_Link_SwordWait);
            return;
        }
    } else if (mSubstateTimer <= 0) {
        changeState(StateID_Link_SwordWalk);
        return;
    }

    if (mCallback.mHeadRotationY.abs() < 0x1500 && mDistanceToPlayer < 200.0f) {
        changeState(StateID_Link_SwordAttack);
    }
}
void dAcGirahimuBase_c::finalizeState_Link_SwordWait() {
    mbLinkSwordWaitFirstComplete = true;
}

void dAcGirahimuBase_c::initializeState_Link_SwordWalk() {
    setAnm("WalkBt", ANM_Walk, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.2f);
    mCallback.mbLookAtTarget = true;
    mbUsingPlayerSword = true;
    mSwordLink.get()->setEquip();
    mCollisionMode = COLLISION_MODE_LINK_SWORD;
}
void dAcGirahimuBase_c::executeState_Link_SwordWalk() {
    mCcBody.SetR(60.0f);
    if (mHoldPlayerSwordTimer <= 0) {
        changeState(StateID_ReturnSword);
        return;
    }

    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);

    f32 f0 = 1.0f - std::abs(mAng::s2n_c(mAngleToPlayer - mRotation.y));
    mAngle.y = mRotation.y;

    if (f0 <= 0.6f) {
        setTurnAnimation(mAngleToPlayer.mVal);
        f0 = 0.0f;
    } else if (mAnmIDBody != ANM_Walk) {
        setAnm("WalkBt", ANM_Walk, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.2f);
    }
    mSpeedTarget = f0 * 8.0f * mAnmChrs[ANMIDX_Body].getRate();

    if (mCallback.mHeadRotationY.abs() < 0x1500 && mDistanceToPlayer < 200.0f) {
        changeState(StateID_Link_SwordAttack);
    }
}
void dAcGirahimuBase_c::finalizeState_Link_SwordWalk() {
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
}

void dAcGirahimuBase_c::initializeState_Link_SwordAttack() {
    if (cM::rndInt(100) > 50) {
        setAnm("AttackLSwordA", ANM_AttackLSwordA, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        setAnm("AttackLSwordB", ANM_AttackLSwordB, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }
    mCallback.mbLookAtTarget = true;
    mbUsingPlayerSword = true;
    mSwordLink.get()->setEquip();
    mCallback.mSlerpFactorTarget = 1.0f;
    mCallback.mSlerpFactor = 1.0f;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
}
void dAcGirahimuBase_c::executeState_Link_SwordAttack() {
    mCcBody.SetR(90.0f);
    sLib::chase(&mWarpScale.x, 1.05f, 0.2f);
    if (mAnmChrs[ANMIDX_Body].getFrame() < 29.0f) {
        sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    }

    if (mAnmChrs[ANMIDX_Body].checkFrame(30.0f)) {
        mSwordLink.get()->getMdl().setProcActive(true);
        mSwordLink.get()->getMdl().enableAttack();
        return;
    }
    if (mAnmChrs[ANMIDX_Body].checkFrame(35.0f)) {
        mSwordLink.get()->getMdl().setInactive();
        mSwordLink.get()->getMdl().setProcActive(false);
        return;
    }

    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeState(StateID_Link_SwordWait);
        return;
    }
}
void dAcGirahimuBase_c::finalizeState_Link_SwordAttack() {
    mSwordLink.get()->getMdl().setInactive();
    mSwordLink.get()->getMdl().setProcActive(false);
}

void dAcGirahimuBase_c::initializeState_ReturnSword() {
    mCollisionMode = COLLISION_MODE_CATCH;
    setAnm("LSwordReturn", ANM_LSwordReturn, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    mCallback.mbLookAtTarget = true;
    mbUsingPlayerSword = true;
    mSwordLink.get()->setEquip();
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
}
void dAcGirahimuBase_c::executeState_ReturnSword() {
    mCcBody.SetR(60.0f);
    if (mAnmChrs[ANMIDX_Body].getFrame() < 37.0f) {
        sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    }
    if (mAnmChrs[ANMIDX_Body].checkFrame(37.0f)) {
        mbUsingPlayerSword = false;
        mVec3_c playerOffs(0.0f, 100.0f, 0.0f);
        playerOffs.rotY(dAcPy_c::GetLink()->mRotation.y);
        playerOffs += dAcPy_c::GetLink()->mPosition;
        mVec3_c throwForce = playerOffs - mCallback.mHandRTranslation;
        throwForce.normalizeRS();
        throwForce *= 100.0f;
        mSwordLink.get()->setAtThrow(throwForce);
    }
    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeState(StateID_SearchSword);
    }
}
void dAcGirahimuBase_c::finalizeState_ReturnSword() {}

void dAcGirahimuBase_c::initializeState_BackStep() {
    if (mAnmIDBody == ANM_StepEnd) {
        mbOnGround = false;
        calcJumpMovement(600.0f, 15.0f);
        setAnm("StepLoop", ANM_StepLoop, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
        mSubstate = 2;
    } else {
        setAnm("StepStart", ANM_StepStart, nullptr, m3d::PLAY_MODE_4, 2.0f, 0.0f);
        mSubstate = 0;
    }

    mCcBody.ClrTgSet();
    mCcHand.ClrTgSet();

    mCallback.mbTrackSword = false;
    mCollisionMode = COLLISION_MODE_NONE;
    mCallback.mbLookAtTarget = true;
    mSubstateTimer = 3;
}
void dAcGirahimuBase_c::executeState_BackStep() {
    s32 _weird_zero = 0;

    mbAngleFollowsRotation = false;
    mCcBody.ClrTgSet();
    mCcHand.ClrTgSet();

    switch (mSubstate) {
        case 0: {
            mbOnGround = false;
            if (mAng(mRotation.y - mAngleToPlayer).abs() < 0x4000 && mSubstateTimer <= 0) {
                clearAnms();
                setAnm("StepStart", ANM_StepStart, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
                mSubstate++;
            }
        } break;
        case 1: {
            mbOnGround = false;
            if (mAnmChrs[ANMIDX_Body].checkFrame(1.0f)) {
                calcJumpMovement(600.0f, _weird_zero + 15.0f);
                setAnm("StepLoop", ANM_StepLoop, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
                mSubstate++;
            }
        } break;
        case 2: {
            mbOnGround = false;
            if (mVelocity.y <= 0.0f && mAcch.ChkGndHit() && mPosition.y <= mStartingPos.y + 100.0f) {
                dJEffManager_c::spawnGroundEffect(mPosition, mPolyAttr0, mPolyAttr1, mGndNormal, 0, 1.0f, field_0x1B0);
                mAngle.y = mVelocity.atan2sX_Z();
                mSpeedTarget = 0.0f;
                mSpeed = mVelocity.absXZ();
                mVelocity.set(0.0f, 0.0f, 0.0f);
                setAnm("StepEnd", ANM_StepEnd, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
                mSubstate++;
            }
        } break;
        case 3: {
            mSpeedChangeFactor = 0.1f;
            if (mAnmChrs[ANMIDX_Body].isStop()) {
                changeStateNext();
            }
        } break;
    }

    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x2000);
}
void dAcGirahimuBase_c::finalizeState_BackStep() {
    mSubstate = 0;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mbAngleFollowsRotation = true;
    mCcHand.OnTgSet();
}

void dAcGirahimuBase_c::initializeState_Escape() {
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    clearAnms();
    setAnm("StepEnd", ANM_StepEnd, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);

    mCcBody.ClrTgSet();
    mCcHand.ClrTgSet();

    mCallback.mbTrackSword = true;
    mCallback.mSlerpFactorTarget = 0.8f;
    mCallback.mSlerpFactor = 0.8f;

    mSubstate = 0;
    mConsecutiveCatchDamageCount = 0;
    mCollisionMode = COLLISION_MODE_ESCAPE;
    mTgDisableTimer = 2;
}
void dAcGirahimuBase_c::executeState_Escape() {
    mbVulnerable = true;
    mTgDisableTimer = 2;
    setTgVulnerable();
    mCcBody.ClrTgSet();
    mCcHand.ClrTgSet();
    mCallback.mbTrackSword = false;
    if (mAnmChrs[ANMIDX_Body].getFrame() >= 15.0f) {
        if (dAcPy_c::GetLinkM()->isUsingSword()) {
            mCallback.mSlerpFactorTarget = 0.8f;
            mCallback.mSlerpFactor = 0.8f;
        } else {
            mCallback.mSlerpFactorTarget = 1.0f;
        }
    }

    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeStateNext();
    }

    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x2000);
    mForceGuardTimer = 60;
    mCatchBlockTimer = 0;
    mCallback.mHandRRetargetTimer = 0;
}
void dAcGirahimuBase_c::finalizeState_Escape() {
    mSubstate = 0;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mbAngleFollowsRotation = true;
    mbVulnerable = false;
    mCcHand.OnTgSet();
    mHandHoldTimer = 0;
}

void dAcGirahimuBase_c::initializeState_EscapeBack() {
    if (mbHoldingSwordA) {
        setAnm("WaitBtC", ANM_WaitBtC, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.0f);
    } else {
        setAnm("WaitA", ANM_WaitA, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.0f);
    }

    mCcBody.ClrTgSet();
    mCcHand.ClrTgSet();
    mCallback.mbTrackSword = true;
    mCallback.mSlerpFactorTarget = 0.8f;
    mCallback.mSlerpFactor = 0.8f;

    mSubstate = 0;
    mConsecutiveCatchDamageCount = 0;
    mCollisionMode = COLLISION_MODE_CATCH;
    mSubstateTimer = 15;
    mCallback.mSpineRotationXTarget = 0xA80;
}
void dAcGirahimuBase_c::executeState_EscapeBack() {
    mCcBody.ClrTgSet();
    mCcHand.ClrTgSet();
    if (mSubstateTimer <= 0) {
        changeStateNext();
    }
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x2000);
}
void dAcGirahimuBase_c::finalizeState_EscapeBack() {
    mSubstate = 0;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mCcHand.OnTgSet();
}

void dAcGirahimuBase_c::initializeState_FrontWarp() {
    setAnm("MovePose", ANM_MovePose, nullptr, m3d::PLAY_MODE_4, 15.0f, 2.0f);
    mCallback.mbLookAtTarget = true;
    mSubstate = 0;
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mCollisionMode = COLLISION_MODE_NONE;
}
void dAcGirahimuBase_c::executeState_FrontWarp() {
    mCcBody.ClrTgSet();
    switch (mSubstate) {
        case 0: {
            if (mAnmChrs[ANMIDX_Body].getFrame() >= 18.0f) {
                mCollider.ClrCo();
                if (sLib::chase(&mWarpScale.x, 0.0f, 0.2f) != 0) {
                    mSubstate++;
                    mWarpScale.set(0.0f, 0.0f, 0.0f);
                    mSubstateTimer = 20 + cM::rndInt(30);
                    setSwordPoseAnm();
                }
            }
        } break;
        case 1: {
            mRotation.y = cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition);
            if (mSubstateTimer <= 0) {
                mVec3_c start = mPosition;
                mVec3_c end = mPosition;
                for (int i = 0; i < 4; ++i) {
                    mAng yRot = (i * 0x4000) + dAcPy_c::GetLink()->mRotation.y;
                    start.set(dAcPy_c::GetLink()->mPosition);
                    start.y += 100.0f;
                    end.set(0.0f, 0.0f, 130.0f);
                    end.rotY(yRot);
                    end += start;
                    if (!dBgS_ObjLinChk::LineCross(&start, &end, nullptr)) {
                        break;
                    }
                }
                end.y = mPosition.y;
                setPosition(end);
                setOldPosition(end);
                mRotation.y = cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition);
                mWarpScale.set(0.0f, 1.05f, 1.05f);
                mSubstate++;
                changeStateAfterFrontWarp();
                return;
            }

            if (!turn(mAngleToPlayer)) {
                correctPoseHip();
            }
        } break;
    }
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
}
void dAcGirahimuBase_c::finalizeState_FrontWarp() {
    mCollider.CoSet();
    mSubstate = 0;
    mCcBody.OnTgSet();
}

void dAcGirahimuBase_c::initializeState_FrontAttack() {
    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
    mCallback.mbLookAtTarget = true;
    mCollisionMode = COLLISION_MODE_NONE;
    if (isNearHalfHealth()) {
        mSubstateTimer = 40;
    } else {
        mSubstateTimer = 50;
    }
}
void dAcGirahimuBase_c::executeState_FrontAttack() {
    mCollider.ClrCo();
    if (mWarpScale.x >= 0.5f) {
        mCollider.CoSet();
    }
    if (mbFirstSwordWaitEntered) {
        if (!adjustHipAngle(mAngleToPlayer, 200.0f)) {
            correctPoseHip();
        }
        sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    } else {
        if (!turn(mAngleToPlayer)) {
            correctPoseHip();
        }
    }

    if (sLib::chase(&mWarpScale.x, 1.05f, 0.2f) != FALSE) {
        mCollisionMode = COLLISION_MODE_SWORD_ATTACK;
    }

    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    if (mSubstateTimer <= 0) {
        if (mDistanceToPlayer <= 350.0f) {
            changeState(StateID_Counter);
        } else {
            changeStateNext();
        }
    }
}
void dAcGirahimuBase_c::finalizeState_FrontAttack() {}

void dAcGirahimuBase_c::initializeState_BackWarp() {
    setAnm("MovePose", ANM_MovePose, nullptr, m3d::PLAY_MODE_4, 15.0f, 2.0f);
    mCallback.mbLookAtTarget = true;
    mSubstate = 0;
    mCcBody.ClrTgSet();
    mSpeed = 0.0f;
    mSpeedTarget = 0.0f;
    mCollisionMode = COLLISION_MODE_NONE;
}
void dAcGirahimuBase_c::executeState_BackWarp() {
    mCcBody.ClrTgSet();

    switch (mSubstate) {
        case 0: {
            if (mAnmChrs[ANMIDX_Body].getFrame() >= 18.0f) {
                mCollider.ClrCo();
                if (sLib::chase(&mWarpScale.x, 0.0, 0.2f)) {
                    mSubstate++;
                    mWarpScale.set(0.0f, 0.0f, 0.0f);
                    mSubstateTimer = 20 + cM::rndInt(30);
                    if (isNearHalfHealth()) {
                        mSubstateTimer /= 2;
                    }
                    setSwordPoseAnm();
                }
            }
        } break;
        case 1: {
            mRotation.y = cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition);
            if (mSubstateTimer <= 0) {
                mVec3_c start = mPosition;
                mVec3_c end = mPosition;
                for (int i = 0; i < 4; ++i) {
                    mAng yRot = dAcPy_c::GetLink()->mRotation.y + 0x8000 + (i * 0x4000);
                    start.set(dAcPy_c::GetLink()->mPosition);
                    start.y += 100.0f;
                    end.set(0.0f, 0.0f, 130.0f);
                    end.rotY(yRot);
                    end += start;
                    if (!dBgS_ObjLinChk::LineCross(&start, &end, nullptr)) {
                        break;
                    }
                }
                end.y = mPosition.y;
                setPosition(end);
                setOldPosition(end);
                mRotation.y = cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition);
                mWarpScale.set(0.0f, 1.05f, 1.05f);
                mSubstate++;
                changeState(StateID_BackAttack);
                return;
            }
        } break;
    }
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
}
void dAcGirahimuBase_c::finalizeState_BackWarp() {
    mCollider.CoSet();
    mSubstate = 0;
    mCcBody.OnTgSet();
}

void dAcGirahimuBase_c::initializeState_BackAttack() {
    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
    setBackAttackPose();
    mCallback.mbLookAtTarget = true;
    mCollisionMode = COLLISION_MODE_NONE;
    mSubstateTimer = 50;
}
void dAcGirahimuBase_c::executeState_BackAttack() {
    mCollider.ClrCo();
    if (mWarpScale.x >= 0.5f) {
        mCollider.CoSet();
    }

    if (!turn(mAngleToPlayer)) {
        correctPoseHip();
    }
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);

    if (sLib::chase(&mWarpScale.x, 1.05f, 0.2f) != FALSE) {
        mCollisionMode = COLLISION_MODE_SWORD_ATTACK;
    } else {
        mCollisionMode = COLLISION_MODE_NONE;
    }

    if (mSubstateTimer <= 0) {
        if (mDistanceToPlayer <= 350.0f) {
            changeState(StateID_Counter);
        } else {
            changeStateNext();
        }
    }
}
void dAcGirahimuBase_c::finalizeState_BackAttack() {}

void dAcGirahimuBase_c::initializeState_Counter() {
    mbSubstateFlag = false;
    if (mAnmIDBody == ANM_PoseL) {
        setAnm("PoseLAttack", ANM_PoseLAttack, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else if (mAnmIDBody == ANM_PoseR) {
        setAnm("PoseRAttack", ANM_PoseRAttack, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else if (mAnmIDBody == ANM_PoseC2) {
        setAnm("PoseCAttack", ANM_PoseCAttack2, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else if (mAnmIDBody == ANM_PoseC) {
        setAnm("PoseCAttack", ANM_PoseCAttack, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        int rnd = cM::rndInt(90);
        if (rnd > 60) {
            setAnm("PoseLAttack", ANM_PoseLAttack, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        } else if (rnd > 30) {
            setAnm("PoseRAttack", ANM_PoseRAttack, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        } else {
            setAnm("PoseCAttack", ANM_PoseCAttack, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        }
        mbSubstateFlag = true;
    }
    mSpeedTarget = 0.0f;
    mSpeed = 0.0f;
    mCallback.mbLookAtTarget = true;
    mCollisionMode = COLLISION_MODE_SWORD_ATTACK;
}
void dAcGirahimuBase_c::executeState_Counter() {
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    if (mAnmChrs[ANMIDX_Body].getFrame() >= 16.0f && mAnmChrs[ANMIDX_Body].getFrame() <= 20.0f) {
        mMdlSwordA.enableAttack();
        mMdlSwordA.setProcActive(true);
    } else {
        mMdlSwordA.setInactive();
        mMdlSwordA.setProcActive(false);
    }

    if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeStateNext();
    }

    if (mAnmChrs[ANMIDX_Body].getFrame() <= 16.0f) {
        mCollisionMode = COLLISION_MODE_SWORD_ATTACK;
    } else {
        mCollisionMode = COLLISION_MODE_EVADE;
    }
}
void dAcGirahimuBase_c::finalizeState_Counter() {
    mMdlSwordA.setInactive();
    mMdlSwordA.setProcActive(false);

    mCcBody.OnTgSet();
    mbShortStun = false;
}

void dAcGirahimuBase_c::initializeState_Run() {
    mCollisionMode = COLLISION_MODE_RUN;
    mSubstate = 0;

    if (cM::rndInt(100) > 50) {
        setAnm("AttackPoseL", ANM_AttackPoseL, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        setAnm("AttackPoseR", ANM_AttackPoseR, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }
    mCallback.mbLookAtTarget = false;
    mSpeedTarget = 0.0f;
}
void dAcGirahimuBase_c::executeState_Run() {
    s32 _weird_zero = 0;

    setTgVulnerable();
    switch (mSubstate) {
        case 0: {
            mbVulnerable = true;
            mSpeedChangeFactor = 0.1f;
            if (mAnmChrs[ANMIDX_Body].getFrame() >= 40.0f) {
                mSubstateTimer = 0;
                mSubstate++;
                mbVulnerable = false;
            }
            sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
        } break;
        case 1: {
            if (mSubstateTimer <= 0 || mDistanceToPlayer <= 500.0f) {
                if (isAttackingLeft()) {
                    setAnm("AttackLRun", ANM_AttackLRun, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);

                } else {
                    setAnm("AttackRRun", ANM_AttackRRun, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
                }

                mSubstate++;
                if (isNearHalfHealth()) {
                    mSpeedTarget = _weird_zero + 52.0f;
                } else {
                    mSpeedTarget = _weird_zero + 45.0f;
                }
                mTargetPlayerPos.set(mPosition);
                mMtx_c m;
                MTXIdentity(m);
                dStageMgr_c::GetInstance()->procfn_800192F0(0xDC, m, 0x14);
            }
            sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
        } break;
        case 2: {
            mVec3_c v1;
            mVec3_c v0 = dAcPy_c::GetLink()->mPosition - mTargetPlayerPos;
            if (isAttackingLeft()) {
                v1.set(-100.0f, 0.0f, 50.0f);
                v1.rotY(v0.atan2sX_Z());
                v1 += dAcPy_c::GetLink()->mPosition;
                sLib::chaseAngle(mRotation.y.ref(), cLib::targetAngleY(mPosition, v1), 0x2000);
            } else {
                v1.set(100.0f, 0.0f, 50.0f);
                v1.rotY(v0.atan2sX_Z());
                v1 += dAcPy_c::GetLink()->mPosition;
                sLib::chaseAngle(mRotation.y.ref(), cLib::targetAngleY(mPosition, v1), 0x2000);
            }
            v0 = v1 - mPosition;

            f32 dir = v0.absXZ();
            if (dir <= 200.0f || mAcch.ChkWallHit(nullptr)) {
                mSubstate++;
                mRunPlayerInRangePosition.set(dAcPy_c::GetLink()->mPosition);
            } else if ((dAcPy_c::GetLink()->getCurrentAction() == 98 /* BACKFLIP */ ||
                        dAcPy_c::GetLink()->checkFlags0x350(0x80000)) &&
                       dir <= 500.0f) {
                mSubstate++;
                mRunPlayerInRangePosition.set(dAcPy_c::GetLink()->mPosition);
            }
        } break;
        case 3: {
            mVec3_c v1;
            mVec3_c v0 = mRunPlayerInRangePosition - mTargetPlayerPos;
            if (isAttackingLeft()) {
                v1.set(-100.0f, 0.0f, 50.0f);
                v1.rotY(v0.atan2sX_Z());
                v1 += mRunPlayerInRangePosition;
                sLib::chaseAngle(mRotation.y.ref(), cLib::targetAngleY(mPosition, v1), 0x2000);
            } else {
                v1.set(100.0f, 0.0f, 50.0f);
                v1.rotY(v0.atan2sX_Z());
                v1 += mRunPlayerInRangePosition;
                s16 target = cLib::targetAngleY(mPosition, v1);
                sLib::chaseAngle(mRotation.y.ref(), target, 0x2000);
            }
            v0 = v1 - mPosition;

            f32 dir = v0.absXZ();
            if (dir <= 150.0f || mAcch.ChkWallHit(nullptr)) {
                changeState(StateID_RunAttack);
            }
        } break;
    }
}
void dAcGirahimuBase_c::finalizeState_Run() {
    mSpeedTarget = 0.0f;
    mbVulnerable = false;
}

void dAcGirahimuBase_c::initializeState_RunAttack() {
    mCollisionMode = COLLISION_MODE_RUN_ATTACK;
    if (isAttackingLeft()) {
        setAnm("AttackSwordL", ANM_AttackSwordL, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        setAnm("AttackSwordR", ANM_AttackSwordR, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }
    mCallback.mbLookAtTarget = true;
    mSpeedTarget = 0.0f;
    mSpeedChangeFactor = 0.2f;
}
void dAcGirahimuBase_c::executeState_RunAttack() {
    if (mAnmChrs[ANMIDX_Body].getFrame() > 20.0f) {
        mCollisionMode = COLLISION_MODE_ESCAPE;
        mbVulnerable = true;
    }

    if (mAnmChrs[ANMIDX_Body].checkFrame(4.0f)) {
        mMdlSwordA.enableAttack();
    }

    if (mAnmChrs[ANMIDX_Body].checkFrame(5.0f)) {
        mMdlSwordA.setProcActive(true);
    } else if (mAnmChrs[ANMIDX_Body].checkFrame(15.0f)) {
        mMdlSwordA.setInactive();
        mMdlSwordA.setProcActive(false);
    } else if (mAnmChrs[ANMIDX_Body].isStop()) {
        changeStateNext();
    }
}
void dAcGirahimuBase_c::finalizeState_RunAttack() {
    mMdlSwordA.setInactive();
    mMdlSwordA.setProcActive(false);
    mSpeedChangeFactor = 0.5f;
}

void dAcGirahimuBase_c::initializeState_BackWalk() {
    mbSwordAtHit = false;
    mCollisionMode = COLLISION_MODE_EVADE;
    setAnm("WalkBt", ANM_Walk, nullptr, m3d::PLAY_MODE_2, 15.0f, 1.0f);
    mCallback.mbLookAtTarget = true;
    mSubstateTimer = 50;
    mSpeedTarget = mAnmChrs[ANMIDX_Body].getRate() * -8.0f;
}
void dAcGirahimuBase_c::executeState_BackWalk() {
    if (mSubstateTimer <= 0) {
        changeStateNext();
        return;
    }
    walkTowardPlayer(6.0f);
}
void dAcGirahimuBase_c::finalizeState_BackWalk() {}

dAcGirahimuBase_c::~dAcGirahimuBase_c() {
    if (mpSound != nullptr) {
        if (mpSound->hasPlayingSounds()) {
            do {
                VIWaitForRetrace();
            } while (mpSound->hasPlayingSounds());
        }
    }
}

void dAcGirahimuBase_c::initNodeData() {
    nw4r::g3d::ResMdl mdl = mMdlBody.getResMdl();
    mCallback.mNodeID_ShoulderR = mdl.GetResNode("ShoulderR").GetID();
    mCallback.mNodeID_ShoulderL = mdl.GetResNode("ShoulderL").GetID();
    mCallback.mNodeID_Hip = mdl.GetResNode("Hip").GetID();
    mCallback.mNodeID_ArmR = mdl.GetResNode("ArmR").GetID();
    mCallback.mNodeID_ArmL = mdl.GetResNode("ArmL").GetID();
    mCallback.mNodeID_ElbowR = mdl.GetResNode("ElbowR").GetID();
    mCallback.mNodeID_ElbowL = mdl.GetResNode("ElbowL").GetID();
    mCallback.mNodeID_HandR = mdl.GetResNode("HandR").GetID();
    mCallback.mNodeID_Head = mdl.GetResNode("Head").GetID();
    mCallback.mNodeID_Neck = mdl.GetResNode("Neck").GetID();
    mCallback.mNodeID_Hair1 = mdl.GetResNode("Hair1").GetID();
    mCallback.mNodeID_Hair2 = mdl.GetResNode("Hair2").GetID();
    mCallback.mNodeID_Hair3 = mdl.GetResNode("Hair3").GetID();
    mCallback.mNodeID_Hair4 = mdl.GetResNode("Hair4").GetID();
    mCallback.mNodeID_Spine1 = mdl.GetResNode("Spine1").GetID();
    mCallback.mNodeID_Spine2 = mdl.GetResNode("Spine2").GetID();
    mCallback.mNodeID_BrowL = mdl.GetResNode("BrowL").GetID();
    mCallback.mNodeID_BrowR = mdl.GetResNode("BrowR").GetID();
    mCallback.mNodeID_Chin = mdl.GetResNode("Chin").GetID();
    mCallback.mNodeID_MouthL = mdl.GetResNode("MouthL").GetID();
    mCallback.mNodeID_MouthR = mdl.GetResNode("MouthR").GetID();
    mCallback.mNodeID_Upperjaw = mdl.GetResNode("Upperjaw").GetID();
    mCallback.mNodeID_SklRoot = mdl.GetResNode("SklRoot").GetID();
    mCallback.mNodeID_KneeR = mdl.GetResNode("KneeR").GetID();
    mCallback.mNodeID_KneeL = mdl.GetResNode("KneeL").GetID();
    mCallback.mNodeID_LegR = mdl.GetResNode("LegR").GetID();
    mCallback.mNodeID_LegL = mdl.GetResNode("LegL").GetID();

    mVec3_c nodeTranslation = mdl.GetResNode("ElbowR").GetTranslate();
    mCallback.mArmRUpperArmLength = nodeTranslation.mag() * 1.05f;
    mCallback.mElbowRScale = mdl.GetResNode("ElbowR").GetScale();

    nodeTranslation = mdl.GetResNode("HandR").GetTranslate();
    mCallback.mArmRForearmLength = nodeTranslation.mag() * 1.05f;
    mCallback.mArmRScale = mdl.GetResNode("ArmR").GetScale();
}

bool dAcGirahimuBase_c::createHeap() {
    nw4r::g3d::ResFile bodyRes;
    void *rawRes = getOarcResFile("GirahimBt");
    mResAnmChr0 = nw4r::g3d::ResFile(rawRes);
    loadMainResFile();
    nw4r::g3d::ResMdl resMdl = mResAnmChr0.GetResMdl("GirahimBt");
    if (!mMdlBody.create(resMdl, &mAllocator, 0x137, 1)) {
        return false;
    }
    TRY_CREATE(mAnmChrBlend.create(resMdl, 10, &mAllocator));

    nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr("WaitA");
    if (!resAnm.IsValid()) {
        resAnm = mResAnmChr0.GetResAnmChr("WaitA");
    }
    for (int i = 0; i < 5; ++i) {
        if (!mAnmChrs[i].create2(resMdl, resAnm, &mAllocator)) {
            mMdlBody.remove();
            return false;
        }
    }

    for (int i = 0; i < 5; ++i) {
        mAnmChrBlend.attach(i, &mAnmChrs[i], 1.0f);
    }

    nw4r::g3d::ResAnmTexPat pat = mResAnmChr1.GetResAnmTexPat("GirahimBtWink");
    TRY_CREATE(mAnmTexPatWink.create(resMdl, pat, &mAllocator, nullptr, 1));

    mMdlBody.setAnm(mAnmTexPatWink);
    mMdlBody.setCallback(&mCallback);
    mMdlBody.setAnm(mAnmChrBlend, 5.0f);

    initNodeData();

    bodyRes = nw4r::g3d::ResFile(rawRes);
    mMdlPias.create(bodyRes.GetResMdl("Pias"), &mAllocator, 0x20);

    mVec3_c v0(0.0f, -200.0f, 0.0f);
    TRY_CREATE(
        mMdlSwordA.create(&mAllocator, rawRes, "GirahimSwordA", 0x130, mVec3_c::Zero, v0, mStts, nullptr, 1, nullptr)
    );

    mVec3_c v1(0.0f, -200.0f, 0.0f);
    TRY_CREATE(
        mMdlSwordB.create(&mAllocator, rawRes, "GirahimSwordB", 0x130, mVec3_c::Zero, v1, mStts, nullptr, 1, nullptr)
    );

    int id = m3d::getMatID(mMdlBody.getResMdl(), "m_Eyeball");
    mEyeMdlCallback.create(mMdlBody, id, id, 1, 1, nullptr);
    mEyeMdlCallback.mBlendWeight = 1;
    mpSound = getSoundSource();

    return true;
}

void dAcGirahimuBase_c::createCollision() {
    mEmitter.init(this);

    mStts.SetRank(12);

    mAcch.Set(this, 1, &mAcchCir);
    mAcchCir.SetWall(50.0f, 100.0f);

    mMdlSwordA.setDamageMaybe(4);
    mMdlSwordB.setDamageMaybe(4);

    mCollider.addCc(mCcHand, sSrcSph);
    mCollider.addCc(mCcSwordR, sSrcCps);
    mCollider.addCc(mCcSwordL, sSrcCps);
    mCollider.addCc(mCcBody, sSrcCyl);

    mCcSwordR.SetTgShieldType(~AT_TYPE_NONE);
    mCcSwordL.SetTgShieldType(~AT_TYPE_NONE);

    mCyl1.Set(sSrcCyl);
    mCyl1.ClrTgSet();
    mCyl1.OnCoSet();
    mCyl1.SetStts(mStts);

    mCyl0.Set(sSrcCyl);
    mCyl0.OnTgSet();
    mCyl0.ClrCoSet();
    mCyl0.OnTg_0x40();

    mCcBody.SetR(30.0f);

    mCyl0.SetStts(mStts);

    mCyl1Radius = 30.0f;
    mCyl1RadiusTarget = 30.0f;

    mCollider.SetStts(mStts);
    field_0xD56 = 30;
    mCcBody.ClrTgSet();

    mCallback.init(this);

    mBoundingBox.Set(mVec3_c(-100.0f, -500.0f, -100.0f), mVec3_c(100.0f, 1000.0f, 100.0f));

    mAnmIDBody = ANM_NONE;
    mGravity = -6.0f;
    mMaxFallSpeed = -80.0f;
    mSpeedChangeFactor = 0.5f;
    mbAngleFollowsRotation = true;
    mWarpScale.set(1.05f, 1.05f, 1.05f);
    mHealth = 100;

    mEarringTransform.ZrotS(-0x4000);
    mMdlSwordA.fn_8006B7A0(0x10000);
    mMdlSwordB.fn_8006B7A0(0x10000);
    field_0x186C = 40.0f;
}

int dAcGirahimuBase_c::actorPostCreate() {
    if ((s32)getFromParams(0, 0xFF) != 0xFF) {
        // zone temp flag: 0x1 01
        SceneflagManager::sInstance->unsetFlag(mRoomID, getFromParams(0, 0xFF));
    }
    if ((s32)getFromParams(0, 0xFF) != 0xFF) {
        // zone temp flag: 0x1 04
        SceneflagManager::sInstance->unsetFlag(mRoomID, getFromParams(8, 0xFF));
    }

    dAcObjGirahimuSwordLink_c *swLink = static_cast<dAcObjGirahimuSwordLink_c *>(
        create(fProfile::OBJ_GH_SW_L, mRoomID, 0, &mPosition, nullptr, nullptr, 0xFFFFFFFF)
    );
    mSwordLink.link(swLink);
    return SUCCEEDED;
}

int dAcGirahimuBase_c::doDelete() {
    return SUCCEEDED;
}

int dAcGirahimuBase_c::preExecute() {
    if ((dAcPy_c::GetLink()->getCurrentAction() == 74 /* DIE */ || dLytMsgWindow_c::getInstance()->isVisible()) &&
        mBossCaptionTimer > 0) {
        mBossCaptionTimer = 0;
        dLytBossCaption_c::GetInstance()->unk_inline1();
    }
    dAcEnBase_c::preExecute();
}

void dAcGirahimuBase_c::updateCommon() {
    mCcHand.SetTgType(AT_TYPE_DAMAGE | AT_TYPE_SWORD);
    mPrevWarpScale.set(mWarpScale);

    mbStandardDamage = false;
    mbAngleFollowsRotation = true;
    mbOnGround = true;

    mSpeedChangeFactor = 0.5f;

    mVec3_c diffToLink = mPosition - dAcPy_c::GetLink()->mPosition;
    mDistanceToPlayer = diffToLink.absXZ();

    mAngleToPlayer = cLib::targetAngleY(mPosition, dAcPy_c::GetLink()->mPosition);

    sLib::chase(&mCyl1Radius, mCyl1RadiusTarget, 10.0f);

    mVec3_c diffFromHome = mPosition - mStartingPos;
    mDistanceFromStart = diffFromHome.absXZ();

    // clang-format off
    if (--mSubstateTimer <= 0) { mSubstateTimer = 0; }
    if (--mMovePoseTimer <= 0) { mMovePoseTimer = 0; }
    if (--mTrackSnapTimer <= 0) { mTrackSnapTimer = 0; }
    if (--mShieldTimer <= 0) { mShieldTimer = 0; }
    if (--mHoldPlayerSwordTimer <= 0) { mHoldPlayerSwordTimer = 0; }
    if (--mLookAtOverrideTimer <= 0) { mLookAtOverrideTimer = 0; }
    if (--mBossCaptionTimer <= 0) { mBossCaptionTimer = 0; }
    if (--mCatchBlockTimer <= 0) { mCatchBlockTimer = 0; }
    if (--mForceGuardTimer <= 0) { mForceGuardTimer = 0; }
    // clang-format on
    if (--mTgDisableTimer <= 0) {
        mTgDisableTimer = 0;
        mCcHand.OnTgSet();
        mCcBody.OnTgSet();
    } else {
        mCcHand.ClrTgSet();
        mCcBody.ClrTgSet();
    }

    mCcBody.SetR(30.0f);
    mCcBody.OffTgShieldType(AT_TYPE_DAMAGE | AT_TYPE_SWORD);
    mCcBody.SetTgType(~AT_TYPE_COMMON0);

    mCyl0.SetR(200.0f);
    mCcBody.SetH(mCallback.mHeadTranslation.y - mPosition.y);

    mCcSwordR.ClrTgSet();
    mCcSwordL.ClrTgSet();
    if (mLookAtOverrideTimer <= 0) {
        dAcObjBase_c *pObj = dAcPy_c::GetLink()->getBeetleInFlight();
        if (pObj != nullptr) {
            mLookAtTarget.set(pObj->mPosition);
        } else {
            mLookAtTarget.set(getPlayerHeadOffset());
        }
    }

    if (!dAcPy_c::GetLinkM()->isAttacking()) {
        mRelativeHandCatch = mCallback.mHandRTranslation - mCallback.mArmRTranslation;
        mRelativeHandCatch.rotY(-mRotation.y);
        mRelativeHandCatch.z = 0.0f;
    }

    f32 swordLen = 120.0f;
    s32 swordType = getPlayerSwordType();

    if (dAcPy_c::GetLinkM()->isUsingSword()) {
        if (swordType == 4 || swordType == 5) {
            swordLen *= 1.4f;
        }
        mCyl1RadiusTarget = swordLen;
    } else {
        mCyl1RadiusTarget = 30.0f;
    }

    mCyl0.OnTgSet();
    if (dAcPy_c::GetLinkM()->isAttacking() && !mbPlayerAttackUpdated) {
        mbPlayerAttackUpdated = true;
        mPlayerAttackDir = dAcPy_c::GetLink()->getSpecificAttackDirection();
    } else if (!dAcPy_c::GetLinkM()->isAttacking()) {
        mbPlayerAttackUpdated = false;
    }

    if (dAcPy_c::GetLink()->isAttacking()) {
        mShieldTimer = 20;
    }
    sLib::chaseAngle(mCallback.mLegRotationYTarget.ref(), 0, 0x200);
    sLib::addCalcAngle(mCallback.mLegRotationY.ref(), mCallback.mLegRotationYTarget, 2, 0x20C);
}

s32 dAcGirahimuBase_c::getPlayerSwordType() {
    return dAcPy_c::getCurrentSwordTypeInline();
}

bool dAcGirahimuBase_c::setAnm(
    const char *anmName, s32 anmId, const char *anmName1, m3d::playMode_e playMode, f32 f0, f32 rate
) {
    bool ret = false;
    if (mAnmIDBody != anmId) {
        if (setAnmBody(anmName, anmId, playMode, f0, rate)) {
            setAnmHip(anmName, anmId, playMode, f0, rate);
            setAnmShoulderR(anmName, anmId, playMode, f0, rate);
            setAnmShoulderL(anmName, anmId, playMode, f0, rate);
            if (anmName1 != nullptr) {
                setAnmShoulderL(anmName1, anmId, playMode, f0, rate);
            } else {
                setAnmShoulderL(anmName, anmId, playMode, f0, rate);
            }
        }

        ret = true;
    }
    return ret;
}

bool dAcGirahimuBase_c::setAnm(
    const char *anmName, s32 anmId, const char *anmNameHip, s32 anmIdHip, const char *anmNameShoulderL,
    s32 anmIdShoulderL, m3d::playMode_e playMode, f32 f0, f32 rate
) {
    bool ret = false;
    if (mAnmIDBody != anmId) {
        if (setAnmBody(anmName, anmId, playMode, f0, rate)) {
            setAnmHip(anmNameHip, anmIdHip, playMode, f0, rate);
            setAnmShoulderR(anmName, anmId, playMode, f0, rate);
            setAnmShoulderL(anmName, anmId, playMode, f0, rate);
            if (anmNameShoulderL != nullptr) {
                setAnmShoulderL(anmNameShoulderL, anmIdShoulderL, playMode, f0, rate);
            } else {
                setAnmShoulderL(anmName, anmIdShoulderL, playMode, f0, rate);
            }
        }

        ret = true;
    }
    return ret;
}

bool dAcGirahimuBase_c::setAnm(const char *anmName, s32 anmId, m3d::playMode_e playMode, f32 f0, f32 rate) {
    bool ret = false;
    if (mAnmIDBody != anmId) {
        nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            resAnm = mResAnmChr0.GetResAnmChr(anmName);
        }
        setAnmBody(anmName, anmId, playMode, f0, rate);
        setAnmShoulderR(anmName, anmId, playMode, f0, rate);
        setAnmShoulderL(anmName, anmId, playMode, f0, rate);
        setAnmHead(anmName, anmId, playMode, f0, rate);
        ret = true;
    }
    return ret;
}

bool dAcGirahimuBase_c::setAnmBody(const char *anmName, s32 anmId, m3d::playMode_e playMode, f32 f0, f32 rate) {
    bool ret = false;
    if (mAnmIDBody != anmId) {
        nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            resAnm = mResAnmChr0.GetResAnmChr(anmName);
        }
        mAnmChrs[ANMIDX_Body].setAnm(mMdlBody, resAnm, playMode);
        bindAnmBody();
        mAnmIDBody = anmId;
        mMdlBody.setAnm(mAnmChrBlend, f0);

        ret = true;
        setSound(anmName);

        for (int i = 0; i < 5; ++i) {
            mAnmChrs[i].setRate(rate);
        }

        if (mAnmChrs[ANMIDX_Body].getPlayMode() == m3d::PLAY_MODE_2) {
            rate = -rate;
        }

        if (mpSound != nullptr) {
            mpSound->setRate(rate);
        }
    }
    return ret;
}

bool dAcGirahimuBase_c::setAnmHip(const char *anmName, s32 anmId, m3d::playMode_e playMode, f32 f0, f32 rate) {
    if (mAnmIDHip != anmId) {
        mAnmIDHip = anmId;
        nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            resAnm = mResAnmChr0.GetResAnmChr(anmName);
        }
        mAnmChrs[ANMIDX_Hip].setAnm(mMdlBody, resAnm, playMode);
        mAnmChrs[ANMIDX_Hip].setRate(rate);
        bindAnmHip();
        mMdlBody.setAnm(mAnmChrBlend, f0);
    }
    return true;
}

bool dAcGirahimuBase_c::setAnmShoulderR(const char *anmName, s32 anmId, m3d::playMode_e playMode, f32 f0, f32 rate) {
    if (mAnmIDShoulderR != anmId) {
        mAnmIDShoulderR = anmId;
        simplifyShoulderRAnmID();
        nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            resAnm = mResAnmChr0.GetResAnmChr(anmName);
        }
        mAnmChrs[ANMIDX_ShoulderR].setAnm(mMdlBody, resAnm, playMode);
        mAnmChrs[ANMIDX_ShoulderR].setRate(rate);
        bindAnmShoulderR();
        mMdlBody.setAnm(mAnmChrBlend, f0);
    }
    return true;
}

bool dAcGirahimuBase_c::setAnmShoulderL(const char *anmName, s32 anmId, m3d::playMode_e playMode, f32 f0, f32 rate) {
    if (mAnmIDShoulderL != anmId) {
        mAnmIDShoulderL = anmId;
        simplifyShoulderLAnmID();
        nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            resAnm = mResAnmChr0.GetResAnmChr(anmName);
        }
        mAnmChrs[ANMIDX_ShoulderL].setAnm(mMdlBody, resAnm, playMode);
        mAnmChrs[ANMIDX_ShoulderL].setRate(rate);
        bindAnmShoulderL();
        mMdlBody.setAnm(mAnmChrBlend, f0);
    }
    return true;
}

bool dAcGirahimuBase_c::setAnmHead(const char *anmName, s32 anmId, m3d::playMode_e playMode, f32 f0, f32 rate) {
    if (mAnmIDHead != anmId) {
        mAnmIDHead = anmId;
        nw4r::g3d::ResAnmChr resAnm = mResAnmChr1.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            resAnm = mResAnmChr0.GetResAnmChr(anmName);
        }
        mAnmChrs[ANMIDX_Head].setAnm(mMdlBody, resAnm, playMode);
        mAnmChrs[ANMIDX_Head].setRate(rate);
        bindAnmHead();
        mMdlBody.setAnm(mAnmChrBlend, f0);
    }
    return true;
}

void dAcGirahimuBase_c::bindAnmHead() {
    nw4r::g3d::AnmObjChr *pAnmObj = static_cast<nw4r::g3d::AnmObjChr *>(mAnmChrs[ANMIDX_Head].getAnimObj());
    pAnmObj->Release();
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_Head, nw4r::g3d::AnmObjChr::BIND_PARTIAL);
}

void dAcGirahimuBase_c::bindAnmBody() {
    nw4r::g3d::AnmObjChr *pAnmObj = static_cast<nw4r::g3d::AnmObjChr *>(mAnmChrs[ANMIDX_Body].getAnimObj());
    pAnmObj->Release();
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_Head, nw4r::g3d::AnmObjChr::BIND_ONE);
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_Spine1, nw4r::g3d::AnmObjChr::BIND_ONE);
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_Spine2, nw4r::g3d::AnmObjChr::BIND_ONE);
}

void dAcGirahimuBase_c::bindAnmHip() {
    nw4r::g3d::AnmObjChr *pAnmObj = static_cast<nw4r::g3d::AnmObjChr *>(mAnmChrs[ANMIDX_Hip].getAnimObj());
    pAnmObj->Release();
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_SklRoot, nw4r::g3d::AnmObjChr::BIND_ONE);
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_Hip, nw4r::g3d::AnmObjChr::BIND_PARTIAL);
}

void dAcGirahimuBase_c::bindAnmShoulderR() {
    nw4r::g3d::AnmObjChr *pAnmObj = static_cast<nw4r::g3d::AnmObjChr *>(mAnmChrs[ANMIDX_ShoulderR].getAnimObj());
    pAnmObj->Release();
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_ShoulderR, nw4r::g3d::AnmObjChr::BIND_PARTIAL);
}

void dAcGirahimuBase_c::bindAnmShoulderL() {
    nw4r::g3d::AnmObjChr *pAnmObj = static_cast<nw4r::g3d::AnmObjChr *>(mAnmChrs[ANMIDX_ShoulderL].getAnimObj());
    pAnmObj->Release();
    pAnmObj->Bind(mMdlBody.getResMdl(), mCallback.mNodeID_ShoulderL, nw4r::g3d::AnmObjChr::BIND_PARTIAL);
}

void dAcGirahimuBase_c::updateSpineMovement() {
    sLib::addCalcAngle(mCallback.mSpineRotationY.ref(), mCallback.mSpineRotationYTarget, 2, 0x1000);
    sLib::chaseAngle(mCallback.mSpineRotationYTarget.ref(), 0, 0x100);
    sLib::addCalcAngle(mCallback.mSpineRotationX.ref(), mCallback.mSpineRotationXTarget, 2, 0x1000);
    sLib::chaseAngle(mCallback.mSpineRotationXTarget.ref(), 0, 0x100);
}

void dAcGirahimuBase_c::updateHeadMovement() {
    mVec3_c headTranslation(0.0f, 0.0f, 0.0f);
    mMtx_c transform;
    nw4r::g3d::ResMdl mdl = mMdlBody.getResMdl();
    mMdlBody.getNodeWorldMtx(mdl.GetResNode("Head").GetID(), transform);

    transform.getTranslation(headTranslation);
    if (mWarpScale.x > 0.0f && cM::isZero(nw4r::math::VEC3LenSq(mTeleportDodgeAmount))) {
        mPositionCopy3.set(headTranslation);
        mPositionCopy3.y += 30.0f;
        mPositionCopy2.set(mPositionCopy3);
        AttentionManager::GetInstance()->addUnk3Target(*this, 0x3, 10000.0f, 50.0f, -200.0f, 200.0f);
    }
    mVec3_c hairTranslation(0.0f, 0.0f, 0.0f);
    mMdlBody.getNodeWorldMtx(mdl.GetResNode("Hair1").GetID(), transform);
    transform.getTranslation(hairTranslation);

    mVec3_c v1 = mCallback.mHairTranslation - headTranslation;
    mVec3_c v0 = hairTranslation - headTranslation;

    s16 a1 = (s32)(v1.atan2sX_Z() - v0.atan2sX_Z());
    s16 a2 = (s32)(v1.atan2sY_XZ() - v0.atan2sY_XZ());

    if (a1 < 0x2001) {
        if (u16(a1 + 500) > 0x2000 + 500) {
            a1 = -500;
        }
    } else {
        a1 = 0x2000;
    }

    if (mAnmIDBody == ANM_Walk) {
        a1 = a1 / 2;
    }

    if (a2 > -0x2001) {
        if (u16(a2 + 0x2000U) > 0x2000) {
            a2 = 0;
        }
    } else {
        a2 = -0x2000;
    }
    sLib::addCalcAngle(mCallback.field_0x06E.ref(), 0, 2, 0x500);
    sLib::addCalcAngle(mCallback.field_0x06C.ref(), 0, 2, 0x500);
    sLib::addCalcAngle(mCallback.field_0x068.ref(), a1, 2, 0x1000);
    sLib::addCalcAngle(mCallback.field_0x06A.ref(), a2, 2, 0x1000);

    sLib::addCalcAngle(mCallback.field_0x062.y.ref(), mCallback.field_0x06E + mCallback.field_0x068, 2, 0x1000);
    sLib::addCalcAngle(mCallback.field_0x062.z.ref(), mCallback.field_0x06C + mCallback.field_0x06A, 2, 0x1000);

    mCallback.mHairTranslation.set(hairTranslation);
}

void dAcGirahimuBase_c::updateSwordLocations() {
    mVec3_c _v0 = mSwordATranslation;
    mVec3_c _v1(0.0f, 0.0f, 0.0f);
    mMtx_c swordRTransform;
    mMdlBody.getNodeWorldMtx(mMdlBody.getResMdl().GetResNode("SwordR_loc").GetID(), swordRTransform);
    swordRTransform.getTranslation(mSwordATranslation);

    if (mWarpScale.x < 1.05f) {
        swordRTransform.scaleM(mWarpScale);
    } else {
        mVec3_c scale(1.05f, mSwordScaleY, 1.05f);
        swordRTransform.scaleM(scale);
    }

    mVec3_c v0(0.0f, 0.0f, 1.0f);
    v0.rotY(mRotation.y);
    mAng a = mAng::d2s_c(15.0f);
    swordRTransform.ZrotM(a);
    mMdlSwordA.calc(swordRTransform, v0, false);

    mVec3_c _v2 = mSwordBTranslation;
    mVec3_c _v3(0.0f, 0.0f, 0.0f);
    mMtx_c swordLTransform;
    mMdlBody.getNodeWorldMtx(mMdlBody.getResMdl().GetResNode("SwordL_loc").GetID(), swordLTransform);
    swordLTransform.getTranslation(mSwordBTranslation);

    if (mWarpScale.x < 1.05f) {
        swordLTransform.scaleM(mWarpScale);
    } else {
        mVec3_c scale(1.05f, mSwordScaleY, 1.05f);
        swordLTransform.scaleM(scale);
    }

    mVec3_c v1(0.0f, 0.0f, 1.0f);
    v1.rotY(mRotation.y);
    swordLTransform.ZrotM(a);
    mMdlSwordB.calc(swordLTransform, v1, false);
}

void dAcGirahimuBase_c::updateCollision() {
    if (mbVulnerable) {
        setTgVulnerable();
    } else {
        setTgInvulnerable();
    }
    mVec3_c v0(0.0f, 0.0f, 40.0f);
    v0.rotY(mRotation.y);

    mCcSwordR.ClrCoSet();
    mCcSwordL.ClrCoSet();

    mCyl1.SetC(mPosition);
    mCyl0.SetC(mPosition);
    mCcBody.SetC(mPosition);

    mVec3_c v1 = mCallback.mHandRTranslation;
    if (dAcPy_c::GetLink()->isAttackingSpin()) {
        if (v1.y > mPosition.y + 150.0f) {
            v1.y = mPosition.y + 150.0f;
        }
    }
    mCcHand.SetC(v1);

    mVec3_c cpsStart(0.0f, 0.0f, 0.0f);
    mVec3_c cpsEnd(0.0f, 0.0f, 0.0f);
    mVec3_c v4(0.0f, -200.0f, 0.0f);
    mMtx_c swordTransform;
    nw4r::g3d::ResMdl mdl = mMdlBody.getResMdl();
    mMdlBody.getNodeWorldMtx(mdl.GetResNode("SwordR_loc").GetID(), swordTransform);
    swordTransform.getTranslation(cpsStart);
    swordTransform.m[0][3] = swordTransform.m[1][3] = swordTransform.m[2][3] = 0.0f;
    swordTransform.ZrotM(2000);
    mVec3_c v5;
    swordTransform.multVec(v4, v5);
    cpsEnd.set(cpsStart);
    cpsEnd += v0;
    cpsEnd += v5;
    cpsStart += v0;

    if (mAnmIDBody == ANM_PoseLAttack || mAnmIDBody == ANM_PoseRAttack) {
        cpsStart.y -= 50.0f;
        cpsEnd.y -= 50.0f;
    }
    mCcSwordR.Set(cpsStart, cpsEnd);

    mMdlBody.getNodeWorldMtx(mdl.GetResNode("SwordL_loc").GetID(), swordTransform);
    swordTransform.getTranslation(cpsStart);
    swordTransform.m[0][3] = swordTransform.m[1][3] = swordTransform.m[2][3] = 0.0f;
    swordTransform.ZrotM(2000);

    swordTransform.multVec(v4, v5);
    cpsStart += v0;
    cpsEnd = cpsStart;

    if (mAnmIDBody == ANM_PoseLAttack || mAnmIDBody == ANM_PoseRAttack) {
        cpsStart.y -= 50.0f;
        cpsEnd.y -= 50.0f;
    }
    mCcSwordL.Set(cpsStart, cpsEnd);

    mCollider.registerColliders();
    dCcS::GetInstance()->Set(&mCyl0);
    mCyl1.SetR(mCyl1Radius);
    dCcS::GetInstance()->Set(&mCyl1);
}

bool dAcGirahimuBase_c::setTurnAnimation(mAng rotTarget) {
    mAng rot = mRotation.y;
    s32 angDiff = rotTarget - mRotation.y;
    if (rot == rotTarget) {
        return false;
    }

    if ((s16)angDiff > 0) {
        if (mAnmIDBody != ANM_TurnL) {
            setAnm("TurnL", ANM_TurnL, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.0f);
        }
    } else {
        if (mAnmIDBody != ANM_TurnR) {
            setAnm("TurnR", ANM_TurnR, nullptr, m3d::PLAY_MODE_4, 15.0f, 1.0f);
        }
    }
    return true;
}

bool dAcGirahimuBase_c::adjustHipAngle(mAng rot, f32 f0) {
    if (mAnmIDHip == ANM_Walk) {
        if (mAnmChrs[ANMIDX_Hip].getPlayMode() != m3d::PLAY_MODE_2) {
            mSpeedTarget = mAnmChrs[ANMIDX_Body].getRate() * 8.0f;
            mSpeed = mSpeedTarget;
        } else {
            mSpeedTarget = mAnmChrs[ANMIDX_Body].getRate() * -8.0f;
            mSpeed = mSpeedTarget;
        }
    }

    if (mRotation.y == rot && mDistanceToPlayer <= f0) {
        mSpeedTarget = 0.0f;
        return false;
    }

    if (mDistanceToPlayer > f0 + 100.0f) {
        if (mAnmIDHip != ANM_Walk) {
            setAnmHip("WalkBt", ANM_Walk, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        }
    } else {
        if (mDistanceToPlayer <= f0) {
            return turn(mAngleToPlayer);
        }
        if (mAnmIDHip != ANM_Walk) {
            turn(mAngleToPlayer);
        }
    }
    return true;
}

bool dAcGirahimuBase_c::adjustLegAngle(mAng rot) {
    mAng roty = mRotation.y;
    s32 diff = rot - mRotation.y;
    mAng diff0 = roty - mAngleToPlayer;
    if (mCallback.mLegRotationYTarget == 0) {
        if (diff0.abs() != 0) {
            if ((s16)diff > 0) {
                mCallback.mLegRotationYTarget = mAng(0x3000);
            } else {
                mCallback.mLegRotationYTarget = mAng(-0x3000);
            }
        }
    }
    return mCallback.mLegRotationYTarget != 0;
}

bool dAcGirahimuBase_c::turn(mAng rotTarget) {
    s32 angDiff = angleDiff(rotTarget, mRotation.y);
    s16 rot = mRotation.y;
    if (rot == mAngleToPlayer) {
        return false;
    }

    if (mAnmIDHip == ANM_TurnL || mAnmIDHip == ANM_TurnR) {
        return true;
    }

    if ((s16)angDiff > 0) {
        if (mAnmIDHip != ANM_TurnL) {
            setAnmHip("TurnL", ANM_TurnL, m3d::PLAY_MODE_4, 5.0f, 1.0f);
            mSpeedTarget = 0.0f;
            mSpeed = 0.0f;
        }
    } else {
        if (mAnmIDHip != ANM_TurnR) {
            setAnmHip("TurnR", ANM_TurnR, m3d::PLAY_MODE_4, 5.0f, 1.0f);
            mSpeedTarget = 0.0f;
            mSpeed = 0.0f;
        }
    }
    return true;
}

void dAcGirahimuBase_c::adjustSpineHitRotation(cCcD_Obj *pObj) {
    switch (pObj->GetTgAtCutDir()) {
        case CUT_DIR_U: {
            mCallback.mSpineRotationXTarget = mAng(0x1500);
            mCallback.mSpineRotationYTarget = 0;
        } break;
        case CUT_DIR_D: {
            mCallback.mSpineRotationXTarget = -0x1500;
            mCallback.mSpineRotationYTarget = 0;
        } break;
        case CUT_DIR_LU: {
            mCallback.mSpineRotationXTarget = mAng(0x1500);
            mCallback.mSpineRotationYTarget = mAng(0x1500);
        } break;
        case CUT_DIR_RD: {
            mCallback.mSpineRotationXTarget = -0x1500;
            mCallback.mSpineRotationYTarget = -0x1500;
        } break;
        case CUT_DIR_L: {
            mCallback.mSpineRotationYTarget = mAng(0x1500);
        } break;
        case CUT_DIR_R: {
            mCallback.mSpineRotationYTarget = -0x1500;
        } break;
        case CUT_DIR_LD: {
            mCallback.mSpineRotationXTarget = -0x1500;
            mCallback.mSpineRotationYTarget = mAng(0x1500);
        } break;
        case CUT_DIR_RU: {
            mCallback.mSpineRotationXTarget = mAng(0x1500);
            mCallback.mSpineRotationYTarget = -0x1500;
        } break;
        default: {
            mCallback.mSpineRotationXTarget = 0xA80;
            mCallback.mSpineRotationYTarget = 0;
        } break;
    }

    if (mAng(mRotation.y - mAngleToPlayer).abs() > 0x4000) {
        mCallback.mSpineRotationYTarget = -mCallback.mSpineRotationYTarget;
    }
    mCallback.mSpineRotationYCorrection = mRotation.y;
}

bool dAcGirahimuBase_c::checkCatchPlayerSword() {
    bool ret = false;
    mVec3_c v0;
    switch (mPlayerAttackDir) {
        case CUT_DIR_U:  v0.set(0.0f, -1.0f, 0.0f); break;
        case CUT_DIR_D:  v0.set(0.0f, 1.0f, 0.0f); break;
        case CUT_DIR_LU: v0.set(1.0f, -1.0f, 0.0f); break;
        case CUT_DIR_RD: v0.set(-1.0f, 1.0f, 0.0f); break;
        case CUT_DIR_L:  v0.set(1.0f, 0.0f, 0.0f); break;
        case CUT_DIR_R:  v0.set(-1.0f, 0.0f, 0.0f); break;
        case CUT_DIR_LD: v0.set(1.0f, 1.0f, 0.0f); break;
        case CUT_DIR_RU: v0.set(-1.0f, -1.0f, 0.0f); break;
        default:         {
            return true;
        } break;
    }
    v0.normalizeRS();
    if (mCatchBlockTimer <= 0) {
        return true;
    }

    if (dAcPy_c::GetLink()->isAttackingSpin()) {
        f32 ang = mRelativeHandCatch.angle(v0);
        if (mAng::fromRad(ang) > 0x2000) {
            ret = true;
        }
    } else {
        f32 ang = mCallback.field_0x2E0.angle(v0);
        if (mAng::fromRad(ang) > 0x5500) {
            ret = true;
        }
    }

    return ret;
}

mVec3_c dAcGirahimuBase_c::getPlayerHeadOffset() {
    mVec3_c headTranslation = dAcPy_c::GetLink()->getHeadTranslation();
    headTranslation.y -= 30.0f;
    return headTranslation;
}

void dAcGirahimuBase_c::executeEarringTransform() {
    mVec3_c v0(8.0f, 0.0f, 0.0f);
    mEarringTransform.multVec(v0, v0);
    v0 += mEarringTranslation;

    mMtx_c earringTransform;
    nw4r::g3d::ResMdl mdl = mMdlBody.getResMdl();
    mMdlBody.getNodeWorldMtx(mdl.GetResNode("Earring").GetID(), earringTransform);
    earringTransform.getTranslation(mEarringTranslation);

    mVec3_c diff = v0 - mEarringTranslation;
    diff.y -= 3.0f;
    diff.normalizeRS();

    mVec3_c from(1.0f, 0.0f, 0.0f);
    mQuat_c q0;
    q0.slerp(from, diff, 1.0f);
    mEarringTransform.fromQuat(q0);
    mMtx_c transform;
    transform.transS(mEarringTranslation);
    transform.concat(mEarringTransform);
    transform.scaleM(mWarpScale);
    mMdlPias.setLocalMtx(transform);
}

void dAcGirahimuBase_c::calcJumpMovement(f32 f0, f32 f1) {
    s32 _weird_zero = 0;
    mVec3_c diff = mPosition - mStartingPos;
    (void)diff.absXZ();
    mAngle.y = mAngleToPlayer + 0x8000;

    mVec3_c v0(0.0f, 0.0f, f0);
    v0.rotY(mAngle.y);
    v0 += mPosition;
    { mGravity = 5.0f; } // used to force rodata pool in preamble
    mGravity = _weird_zero + 6.0f;
    calcVelocity(v0, f1);
    mGravity = -mGravity;
}

int dAcGirahimuBase_c::draw() {
    if (mWarpScale.x <= 0.0f) {
        return SUCCEEDED;
    }

    drawModel(&mMdlBody);
    drawModel(&mMdlPias);
    static mSphere_c bodySph(mVec3_c(0.0f, 100.0f, 0.0f), 300.0f);
    static mSphere_c swordSph(mVec3_c(0.0f, 0.0f, 0.0f), 0.0f);

    drawShadow(mShadow, mMdlBody, bodySph, -1, -1, 0.0f);
    if (mbHoldingSwordA) {
        mMdlSwordA.entry(this, nullptr, nullptr);
        m3d::mShadow_c::GetInstance()->addMdlToCircle(&mShadow, mMdlSwordA.mMdl, swordSph);

        if (mbHoldingSwordB) {
            mMdlSwordB.entry(this, nullptr, nullptr);
            m3d::mShadow_c::GetInstance()->addMdlToCircle(&mShadow, mMdlSwordB.mMdl, swordSph);
        }
    }

    return SUCCEEDED;
}

void dAcGirahimuBase_c::updateConsecutiveHits(cCcD_Obj *pObj) {
    s32 currentCutDir = pObj->GetTgAtCutDir();
    s32 previousCutDir = mPreviousHitCutDir;

    if (previousCutDir == CUT_DIR_U || previousCutDir == CUT_DIR_D) {
        if (currentCutDir == CUT_DIR_U || currentCutDir == CUT_DIR_D) {
            mConsecutiveHitCount++;
        } else {
            mConsecutiveHitCount = 1;
        }
    } else if (previousCutDir == CUT_DIR_LU || previousCutDir == CUT_DIR_RD) {
        if (currentCutDir == CUT_DIR_LU || currentCutDir == CUT_DIR_RD) {
            mConsecutiveHitCount++;
        } else {
            mConsecutiveHitCount = 1;
        }
    } else if (previousCutDir == CUT_DIR_LD || previousCutDir == CUT_DIR_RU) {
        if (currentCutDir == CUT_DIR_LD || currentCutDir == CUT_DIR_RU) {
            mConsecutiveHitCount++;
        } else {
            mConsecutiveHitCount = 1;
        }
    } else if (mConsecutiveHitCount <= 0) {
        mConsecutiveHitCount = 1;
    }
    mPreviousHitCutDir = currentCutDir;
}

void dAcGirahimuBase_c::setSwordLinkTransform() {
    if (!mbUsingPlayerSword) {
        return;
    }

    mVec3_c swordTranslation(0.0f, 0.0f, 0.0f);
    mMtx_c swordTransform;
    nw4r::g3d::ResMdl mdl = mMdlBody.getResMdl();
    mMdlBody.getNodeWorldMtx(mdl.GetResNode("SwordR_loc").GetID(), swordTransform);
    swordTransform.getTranslation(swordTranslation);
    swordTransform.m[2][3] = swordTransform.m[1][3] = swordTransform.m[0][3] = 0.0f;
    swordTransform.ZrotM(0x1000);
    mVec3_c v0(swordTranslation.x, swordTranslation.y, swordTranslation.z);

    mSwordLink.get()->setTransform(swordTransform, v0);
}

void dAcGirahimuBase_c::setSwordLinkTransformPlayer() {
    mMtx_c swordTransform;
    mVec3_c swordTranslation;
    dAcPy_c::GetLinkM()->getSwordModelMatrix(&swordTransform);
    swordTransform.getTranslation(swordTranslation);
    swordTransform.m[2][3] = swordTransform.m[1][3] = swordTransform.m[0][3] = 0.0f;
    swordTransform.ZrotM(0x4000);
    swordTransform.YrotM(0x4000);

    mVec3_c v0(swordTranslation.x, swordTranslation.y, swordTranslation.z);
    mSwordLink.get()->setTransform(swordTransform, v0);
}

bool dAcGirahimuBase_c::checkCollisionCommon() {
    someEnemyDamageCollisionStuffMaybe(mCollider, nullptr);
    if (mCyl0.ChkTgHit()) {
        u32 hitType = mCyl0.GetTgAtHitType();

        if (mbVulnerable) {
            if (hitType == AT_TYPE_SWORD) {
                if (isState(StateID_Run)) {
                    changeState(StateID_BackStep);
                    return true;
                }
                mVec3_c v0 = mPosition - mStartingPos;
                mVec3_c v1(0.0f, 0.0f, 1.0f);
                v1.rotY(mRotation.y);
                if (mDistanceFromStart >= 1500.0f && v0.dot(v1) < 0.0f) {
                    mCurrentAttack = MOVE_WARP;
                    changeState(StateID_HomeWarp);
                    return true;
                }
                s32 cutDir = mCyl0.GetTgAtCutDir();
                if (cutDir == CUT_DIR_LU || cutDir == CUT_DIR_LD || cutDir == CUT_DIR_RU || cutDir == CUT_DIR_RD ||
                    cutDir == CUT_DIR_R || cutDir == CUT_DIR_L) {
                    if (isState(StateID_Escape)) {
                        changeState(StateID_BackStep);
                        return true;
                    }

                    changeStateEscape();
                    return true;
                } else {
                    changeState(StateID_BackStep);
                    return true;
                }
            } else {
                if (hitType == AT_TYPE_BELLOWS) {
                    mCallback.field_0x06C = -0x2000;
                } else if (hitType == AT_TYPE_ARROW || hitType == AT_TYPE_CLAWSHOT || hitType == AT_TYPE_0x800000 ||
                           hitType == AT_TYPE_BOMB) {
                    reactToItemHit(true);
                }
                return false;
            }
        }
        if (hitType == AT_TYPE_ARROW || hitType == AT_TYPE_CLAWSHOT || hitType == AT_TYPE_0x800000 ||
            hitType == AT_TYPE_BOMB) {
            reactToItemHit(true);
        }
    }
    if (mCcBody.ChkTgHit() && mCcBody.GetTgAtHitType() == AT_TYPE_BELLOWS) {
        mCallback.field_0x06C = -0x2000;
    }
    return false;
}

void dAcGirahimuBase_c::checkCollisionCatch() {
    if (mbVulnerable) {
        return;
    }

    cCcD_Obj *pCc = mCollider.findTgHit();
    if (pCc != nullptr) {
        switch (pCc->GetTgAtHitType()) {
            case AT_TYPE_SWORD: {
                if (pCc->GetTgShieldType() != 0) {
                    changeState(StateID_Catch);
                } else {
                    adjustSpineHitRotation(pCc);
                    changeState(StateID_CatchDamage);
                    mCatchBlockTimer = 0;
                }
            } break;
            case AT_TYPE_DAMAGE: {
                u16 health = mHealth;
                if (health != 0) {
                    health--;
                }
                mHealth = health;

                mVec3_c v0 = mPosition;
                v0.y += 100.0f;
                getSoundSource()->startSoundAtPosition(SE_Girahim_DMG_KNIFE, v0);
                changeState(StateID_CatchDamage);
            } break;
        }
    }

    bool b0 = checkCatchPlayerSword();
    if (mAnmIDBody == ANM_Damage) {
        b0 = false;
    } else {
        mConsecutiveCatchDamageCount = 0;
    }

    if (mForceGuardTimer > 0) {
        b0 = true;
    }

    if (b0) {
        mCcHand.SetTgShieldType(~AT_TYPE_DAMAGE);
        mCcBody.SetTgShieldType(~AT_TYPE_DAMAGE);
    } else {
        mCcHand.SetTgShieldType(AT_TYPE_NONE);
        mCcBody.OffTgShieldType(AT_TYPE_DAMAGE | AT_TYPE_SWORD);
    }

    if (mTrackSnapTimer <= 0 && !isState(StateID_Panch)) {
        return;
    }

    mCcHand.SetTgShieldType(~AT_TYPE_NONE);
}

void dAcGirahimuBase_c::checkCollisionEscape() {}

void dAcGirahimuBase_c::checkCollisionLinkSword() {
    cCcD_Obj *pCc = mSwordLink.get()->mMdl.mCcList.findAtHit();
    if (pCc != nullptr) {
        if (pCc->ChkAtShieldReflect()) {
            changeState(StateID_LinkSwordGuardJust);
        }
    }

    if (mCcBody.ChkTgHit()) {
        u32 hitType = mCcBody.GetTgAtHitType();

        if (hitType == AT_TYPE_BELLOWS) {
            mCallback.field_0x06C = -0x2000;
        } else if (hitType != AT_TYPE_SWORD && hitType != AT_TYPE_DAMAGE) {
            mLookAtTarget.set(const_cast<const dCcD_Linked<dCcD_Cyl> &>(mCcBody).GetTgHitPos());
            mLookAtOverrideTimer = 20;
        }
    }
}

void dAcGirahimuBase_c::checkCollisionStunned() {
    someEnemyDamageCollisionStuffMaybe(mCollider, nullptr);
    mCcBody.OffTgShieldType(AT_TYPE_DAMAGE | AT_TYPE_SWORD);
    cCcD_Obj *pCc = mCollider.findTgHit();
    if (pCc != nullptr) {
        u32 hitType = pCc->GetTgAtHitType();
        switch (hitType) {
            case AT_TYPE_SWORD: {
                startSound(SE_BGh_V_DAMAGE);
                adjustSpineHitRotation(pCc);
                updateConsecutiveHits(pCc);
                clearAnms();
                setAnm("DamageHit", ANM_DamageHit, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
            } break;
            case AT_TYPE_DAMAGE: {
                u16 health = getHealth();
                if (health != 0) {
                    health--;
                }
                mHealth = health;

                mVec3_c v0 = mPosition;
                v0.y += 100.0f;
                getSoundSource()->startSoundAtPosition(SE_Girahim_DMG_KNIFE, v0);
                mRecoverDamageTimer += 50;
            } break;
        }
    }
}

void dAcGirahimuBase_c::walkTowardPlayer(f32 f0) {
    if (mAnmIDHip != ANM_Walk) {
        return;
    }

    mbAngleFollowsRotation = false;
    sLib::chaseAngle(mRotation.y.ref(), mAngleToPlayer, 0x500);
    s32 f = mAngleToPlayer - mRotation.y;
    f32 f1 = 1.0f - std::abs(mAng(f).normal_c());
    if (f1 <= 0.6f) {
        f1 = 0.0f;
    }

    if (mAnmChrs[ANMIDX_Hip].getPlayMode() == m3d::PLAY_MODE_2) {
        f32 rate = mAnmChrs[ANMIDX_Hip].getRate();
        mAngle.y = mRotation.y;
        mSpeedTarget = -f0 * rate;
    } else {
        f32 rate = mAnmChrs[ANMIDX_Hip].getRate();
        mAngle.y = mRotation.y;
        mSpeedTarget = f0 * f1;
        mSpeedTarget *= rate;
    }

    if (dAcPy_c::GetLinkM()->isUsingSword()) {
        mCyl1RadiusTarget = 120.0f;
    } else {
        mCyl1RadiusTarget = 30.0f;
    }
}

bool dAcGirahimuBase_c::reactToItemHit(bool bStartSound) {
    if (!cM::isZero(nw4r::math::VEC3LenSq(mTeleportDodgeAmount))) {
        return false;
    }

    mTgDisableTimer = 0;
    int rnd = cM::rndInt(100);
    if (rnd > 50) {
        mTeleportDodgeAmount.set(0.0f, 0.0f, 50.0f);
        mTeleportDodgeAmount.rotY(mAngleToPlayer + 0x4000);
    } else {
        mTeleportDodgeAmount.set(0.0f, 0.0f, 50.0f);
        mTeleportDodgeAmount.rotY(mAngleToPlayer - 0x4000);
    }

    if (bStartSound) {
        startSound(SE_Girahim_SHY);
        mMtx_c m0;
        MTXIdentity(m0);
        dStageMgr_c::GetInstance()->procfn_800192F0(0xEE, m0, 10);
    }
    return true;
}

void dAcGirahimuBase_c::updateSwordTracking() {
    bool b = true;
    if (mHandHoldTimer <= 0 && mForceGuardTimer <= 0 && mCallback.field_0x2D8 >= 25.0f &&
        mCallback.mHandRTargetDistance <= 4.0f) {
        b = false;
    }
    if (!b) {
        mCallback.mHandRPositionMaxStep = 0.0f;
        mHandHoldTimer = 90;
        if (mHealth >= 100) {
            mHandHoldTimer = 120;
        }
        mCatchBlockTimer = 150;
        if (mHealth >= 100) {
            mCatchBlockTimer = 190;
        }
    } else if (--mHandHoldTimer <= 0) {
        mHandHoldTimer = 0;
        sLib::chase(&mCallback.mHandRPositionMaxStep, 30.0f, 5.0f);
    }

    if (dAcPy_c::GetLinkM()->isUsingSword() && mDistanceToPlayer <= 500.0f &&
        ((u16)(s16)mAnmIDBody == ANM_WaitA || (u16)(s16)mAnmIDBody == ANM_Walk)) {
        if (!mCallback.mbTrackSword) {
            mCallback.mbTrackSwordStart = true;
            mTrackSnapTimer = 5;
        } else {
            mCallback.mbTrackSwordStart = false;
        }
        mCallback.mbTrackSword = true;
        mLookAtTarget += dAcPy_c::GetLink()->getSwordPos();
        mLookAtTarget *= 0.5f;
        mLookAtTarget.y = getPlayerHeadOffset().y;
        mCallback.mSlerpFactorTarget = 0.2f;
        return;
    }

    mCallback.mbTrackSwordStart = false;
    mCallback.mbTrackSword = false;
    mCallback.mSlerpFactorTarget = 1.0f;
}

void dAcGirahimuBase_c::setFrame(f32 frame) {
    for (int i = 0; i < 5; ++i) {
        mAnmChrs[i].setFrameOnly(frame);
    }

    if (mpSound != nullptr) {
        mpSound->setFrame(mAnmChrs[ANMIDX_Body].getFrame());
    }
}

bool dAcGirahimuBase_c::setSound(const char *soundName) {
    if (mpSound == nullptr || !mpSound->hasAnimSound()) {
        return true;
    }
    SizedString<64> str;
    str.sprintf("%s.brasd", soundName);
    mpSoundBrasd = mResAnmChr1.GetExternalData(str);
    if (mpSoundBrasd == nullptr) {
        mpSoundBrasd = mResAnmChr0.GetExternalData(str);
    }

    mpSound->load(mpSoundBrasd, soundName);
    if (mpSound != nullptr) {
        mpSound->setFrame(mAnmChrs[ANMIDX_Body].getFrame());
    }
    return true;
}

void dAcGirahimuBase_c::checkCollisionRun() {
    configureRunShield();
    if (mCyl0.ChkTgHit()) {
        u32 hitType = mCyl0.GetTgAtHitType();
        if (hitType == AT_TYPE_SWORD) {
            if (mAnmIDBody == ANM_AttackPoseL || mAnmIDBody == ANM_AttackPoseR) {
                changeState(StateID_BackStep);
            } else {
                changeState(StateID_RunAttack);
                mSpeed = 120.0f;
            }
        } else {
            changeState(StateID_BackStep);
        }
    } else {
        cCcD_Obj *pCc = mCollider.findTgHit();
        if (pCc != nullptr && pCc->GetTgAtHitType() == AT_TYPE_SWORD) {
            adjustSpineHitRotation(pCc);
            changeState(StateID_G_SwordDamage);
        }
    }
}

void dAcGirahimuBase_c::checkCollisionRunAttack() {
    if (dAcPy_c::GetLink()->isAttacking()) {
        configureBodyShield();
    }
    cCcD_Obj *pCc = mCollider.findTgHit();
    if (pCc != nullptr && pCc->GetTgAtHitType() == AT_TYPE_SWORD) {
        adjustSpineHitRotation(pCc);
        changeState(StateID_G_SwordDamage);
    }

    pCc = mMdlSwordA.mCcList.findAtHit();
    if (pCc != nullptr && pCc->ChkAtShieldReflect()) {
        changeState(StateID_G_SwordDamage);
        clearAnms();
        setAnm("GuardLSwordA", ANM_DamageHit, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        mRecoverDamageTimer = 40;
        mCallback.mbLookAtTarget = true;
        mRotation.y = mAngleToPlayer;
        return;
    }
}

void dAcGirahimuBase_c::checkCollisionSwordAttack() {
    configurePoseShield();
    cCcD_Obj *pCc = mMdlSwordA.mCcList.findAtHit();
    if (pCc != nullptr && pCc->ChkAtShieldReflect()) {
        changeState(StateID_G_SwordDamage);
        clearAnms();
        setAnm("GuardLSwordA", ANM_DamageHit, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        mRecoverDamageTimer = 40;
        mCallback.mbLookAtTarget = true;
        mRotation.y = mAngleToPlayer;
        return;
    }
    cCcD_Obj *pTgCc = mCollider.findTgHit();
    if (pTgCc != nullptr && pTgCc->GetTgAtHitType() == AT_TYPE_SWORD) {
        if (pTgCc == &mCcSwordR || pTgCc == &mCcSwordL) {
            const mVec3_c &hitPos = pTgCc->GetTgHitPos();
            getSoundSource()->startSoundAtPosition(SE_Girahim_SWORD_HIT_SWORD, hitPos);
            if (!getStateID().isEqual(StateID_Counter)) {
                changeState(StateID_Counter);
                setFrame(8.0f);
            }
        } else if (pTgCc == &mCcBody) {
            adjustSpineHitRotation(pTgCc);
            if (pTgCc->GetTgAtCutDir() == CUT_DIR_STAB) {
                changeState(StateID_BackStep);
            } else {
                changeState(StateID_G_SwordDamage);
            }
        }
    }
}

void dAcGirahimuBase_c::configureRunShield() {
    if (mbVulnerable) {
        return;
    }

    s32 cutDir = mPlayerAttackDir;
    if (mAnmIDBody != ANM_AttackPoseL && mAnmIDBody != ANM_AttackPoseR) {
        mCcBody.SetTgShieldType(~AT_TYPE_SWORD);
        mCyl0.ClrTgSet();
    }
    if (isAttackingLeft()) {
        if (cutDir == CUT_DIR_LU || cutDir == CUT_DIR_L || cutDir == CUT_DIR_LD || cutDir == CUT_DIR_RU ||
            cutDir == CUT_DIR_U || cutDir == CUT_DIR_D) {
            mCcBody.SetTgShieldType(~AT_TYPE_SWORD);
            mCyl0.ClrTgSet();
        } else {
            mCcBody.SetTgShieldType(~AT_TYPE_NONE);
            mCcBody.SetTgType(~(AT_TYPE_COMMON0 | AT_TYPE_SWORD));
        }
    } else {
        if (cutDir == CUT_DIR_RU || cutDir == CUT_DIR_R || cutDir == CUT_DIR_RD || cutDir == CUT_DIR_LU ||
            cutDir == CUT_DIR_U || cutDir == CUT_DIR_D) {
            mCyl0.ClrTgSet();
            mCcBody.SetTgShieldType(~AT_TYPE_SWORD);
        } else {
            mCcBody.SetTgShieldType(~AT_TYPE_NONE);
            mCcBody.SetTgType(~(AT_TYPE_COMMON0 | AT_TYPE_SWORD));
        }
    }
}

void dAcGirahimuBase_c::configureBodyShield() {
    s32 cutDir = mPlayerAttackDir;
    if (isAttackingLeft()) {
        if (cutDir == CUT_DIR_NONE || cutDir == CUT_DIR_U || cutDir == CUT_DIR_LU || cutDir == CUT_DIR_L ||
            cutDir == CUT_DIR_LD || cutDir == CUT_DIR_RU || cutDir == CUT_DIR_D) {
            mCyl0.ClrTgSet();
            mCcBody.SetTgShieldType(~AT_TYPE_SWORD);
        } else {
            mCcBody.SetTgShieldType(~AT_TYPE_NONE);
            mCcBody.SetTgType(~(AT_TYPE_COMMON0 | AT_TYPE_SWORD));
        }
    } else {
        if (cutDir == CUT_DIR_NONE || cutDir == CUT_DIR_U || cutDir == CUT_DIR_LU || cutDir == CUT_DIR_RU ||
            cutDir == CUT_DIR_R || cutDir == CUT_DIR_RD || cutDir == CUT_DIR_D) {
            mCyl0.ClrTgSet();
            mCcBody.SetTgShieldType(~AT_TYPE_SWORD);
        } else {
            mCcBody.SetTgShieldType(~AT_TYPE_NONE);
            mCcBody.SetTgType(~(AT_TYPE_COMMON0 | AT_TYPE_SWORD));
        }
    }
}

void dAcGirahimuBase_c::configureSwordShield(cCcD_Obj &cc, s16 anm) {
    if (mShieldTimer <= 0) {
        cc.ClrTgSet();
        return;
    }

    s32 cutDir = mPlayerAttackDir;
    switch (anm) {
        case ANM_PoseL:
        case ANM_PoseLAttack:
            if (cutDir == CUT_DIR_RU || cutDir == CUT_DIR_R || cutDir == CUT_DIR_RD) {
                cc.OnTgSet();
            } else {
                cc.ClrTgSet();
            }
            break;

        case ANM_PoseR:
        case ANM_PoseRAttack:
            if (cutDir == CUT_DIR_LU || cutDir == CUT_DIR_L || cutDir == CUT_DIR_LD) {
                cc.OnTgSet();
            } else {
                cc.ClrTgSet();
            }
            break;

        case ANM_PoseC:
        case ANM_PoseCAttack:
            if (cutDir == CUT_DIR_U || cutDir == CUT_DIR_LU || cutDir == CUT_DIR_RU) {
                cc.OnTgSet();
            } else {
                cc.ClrTgSet();
            }
            break;

        case ANM_PoseC2:
        case ANM_PoseCAttack2:
            if (cutDir == CUT_DIR_D || cutDir == CUT_DIR_LD || cutDir == CUT_DIR_RD) {
                cc.OnTgSet();
            } else {
                cc.ClrTgSet();
            }
            break;

        case ANM_PoseLR:
        case ANM_PoseLU:
        case ANM_PoseRU:
        case ANM_PoseUD: break;

        case ANM_PoseLRAttack:
            if (cutDir == CUT_DIR_D || cutDir == CUT_DIR_U) {
                cc.ClrTgSet();
            } else {
                cc.OnTgSet();
            }
            break;
        case ANM_PoseUDAttack:
            if (cutDir == CUT_DIR_L || cutDir == CUT_DIR_R) {
                cc.ClrTgSet();
            } else {
                cc.OnTgSet();
            }
            break;
        case ANM_PoseLUAttack:
            if (cutDir == CUT_DIR_L || cutDir == CUT_DIR_LD || cutDir == CUT_DIR_D) {
                cc.ClrTgSet();
            } else {
                cc.OnTgSet();
            }
            break;
        case ANM_PoseRUAttack:
            if (cutDir == CUT_DIR_R || cutDir == CUT_DIR_RD || cutDir == CUT_DIR_U) {
                cc.ClrTgSet();
            } else {
                cc.OnTgSet();
            }
            break;

        default: break;
    }
}

void dAcGirahimuBase_c::configurePoseShield() {
    mCcBody.OnTgSet();
    if (!mbHoldingSwordB && mAnmIDBody == ANM_PoseC2) {
        mAnmIDBody = ANM_PoseC;
    }

    configureSwordShield(mCcSwordR, mAnmIDBody);

    if (mCcSwordR.ChkTgSet()) {
        mCcBody.ClrTgSet();
    }
}

void dAcGirahimuBase_c::setSwordPoseAnm() {
    if (dAcPy_c::GetLinkM()->isUsingSword()) {
        mVec3_c v0 = dAcPy_c::GetLink()->getSwordPos() - mPosition;
        mVec3_c v1 = dAcPy_c::GetLink()->getSwordPos() - dAcPy_c::GetLink()->vt_0x278();
        v1.normalizeRS();
        if (v1.y >= 0.5f) {
            setAnm("PoseC", ANM_PoseC, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        } else {
            s16 a = v0.atan2sX_Z();
            if (a - mRotation.y > 0) {
                setAnm("PoseL", ANM_PoseL, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
            } else {
                setAnm("PoseR", ANM_PoseR, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
            }
        }
    } else {
        s32 rnd = cM::rndInt(100);
        if (rnd >= 70) {
            setAnm("PoseL", ANM_PoseL, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        } else if (rnd >= 40) {
            setAnm("PoseR", ANM_PoseR, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        } else {
            setAnm("PoseC", ANM_PoseC, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        }
    }
}

void dAcGirahimuBase_c::setTgVulnerable() {
    mCyl0.SetTgType(
        ~(AT_TYPE_PHYSICS | AT_TYPE_0x40 | AT_TYPE_SLINGSHOT | AT_TYPE_WIND | AT_TYPE_DAMAGE | AT_TYPE_WHIP |
          AT_TYPE_0x8000 | AT_TYPE_BELLOWS | AT_TYPE_GLITTERING_SPORES | AT_TYPE_BEETLE | AT_TYPE_BUGNET)
    );
}

void dAcGirahimuBase_c::setTgInvulnerable() {
    mCyl0.SetTgType(~(
        AT_TYPE_PHYSICS | AT_TYPE_0x40 | AT_TYPE_SLINGSHOT | AT_TYPE_WIND | AT_TYPE_DAMAGE | AT_TYPE_WHIP |
        AT_TYPE_0x8000 | AT_TYPE_BELLOWS | AT_TYPE_GLITTERING_SPORES | AT_TYPE_BEETLE | AT_TYPE_BUGNET | AT_TYPE_SWORD
    ));
}

void dAcGirahimuBase_c::changeStateNext() {
    changeState(StateID_Wait);
}

bool dAcGirahimuBase_c::isAttackingLeft() {
    if (mAnmIDBody == ANM_AttackPoseL || mAnmIDBody == ANM_AttackLRun || mAnmIDBody == ANM_AttackSwordL) {
        return true;
    }
    return false;
}

void dAcGirahimuBase_c::loadMainResFile() {
    mResAnmChr1 = nw4r::g3d::ResFile(getOarcResFile("GirahimBt"));
}

void dAcGirahimuBase_c::setStateIdleAttack() {
    mCallback.mHandRTargetDistance = 10.0f;
    changeState(StateID_Panch);
}

void dAcGirahimuBase_c::correctPoseHip() {
    if (mAnmIDBody == ANM_PoseL) {
        setAnmHip("PoseL", ANM_PoseL, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else if (mAnmIDBody == ANM_PoseR) {
        setAnmHip("PoseR", ANM_PoseR, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else {
        setAnmHip("PoseC", ANM_PoseC, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }
}

void dAcGirahimuBase_c::simplifyShoulderLAnmID() {
    switch (mAnmIDShoulderL) {
        case ANM_PoseLR: mAnmIDShoulderL = ANM_PoseL; break;
        case ANM_PoseUD: mAnmIDShoulderL = ANM_PoseC2; break;
        case ANM_PoseLU: mAnmIDShoulderL = ANM_PoseL; break;
        case ANM_PoseRU: mAnmIDShoulderL = ANM_PoseC; break;
    }
}

void dAcGirahimuBase_c::simplifyShoulderRAnmID() {
    switch (mAnmIDShoulderR) {
        case ANM_PoseLR: mAnmIDShoulderR = ANM_PoseR; break;
        case ANM_PoseUD: mAnmIDShoulderR = ANM_PoseC; break;
        case ANM_PoseLU: mAnmIDShoulderR = ANM_PoseC; break;
        case ANM_PoseRU: mAnmIDShoulderR = ANM_PoseR; break;
    }
}

bool dAcGirahimuBase_c::updateSwordGrabAnim() {
    if (mSwordGrabType == 1) {
        setAnmBody("PullCenter", ANM_PullCenter, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        setAnmHip("PullCenter", ANM_PullCenter, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        setAnmHead("PullCenter", ANM_PullCenter, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        setAnmShoulderR("PullCenter", ANM_PullCenter, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else if (mSwordGrabType == 2) {
        setAnmBody("PullUp", ANM_PullUp, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        setAnmHip("PullUp", ANM_PullUp, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        setAnmHead("PullUp", ANM_PullUp, m3d::PLAY_MODE_4, 5.0f, 1.0f);
        setAnmShoulderR("PullUp", ANM_PullUp, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    } else if (mSwordGrabType == 3) {
        setAnm("FreeCenter", ANM_FreeCenter, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
        changeState(StateID_ReleaseSword);
        return true;
    } else if (mSwordGrabType == 4) {
        setAnm("FreeUp", ANM_FreeUp, nullptr, m3d::PLAY_MODE_4, 2.0f, 1.0f);
        changeState(StateID_ReleaseSword);
        return true;
    }

    return false;
}

void dAcGirahimuBase_c::changeStateAfterFrontWarp() {
    changeState(StateID_FrontAttack);
}

void dAcGirahimuBase_c::changeStateGetPlayerSword() {
    changeState(StateID_GetSword);
}

void dAcGirahimuBase_c::clearAnms() {
    mAnmIDShoulderL = ANM_NONE;
    mAnmIDShoulderR = ANM_NONE;
    mAnmIDHip = ANM_NONE;
    mAnmIDBody = ANM_NONE;
}

void dAcGirahimuBase_c::handleEnterExitEffect() {
    mVec3_c v0(1.05f, 1.05f, 1.05f);
    mMtx_c hipTransform;
    mMdlBody.getNodeWorldMtx(mMdlBody.getResMdl().GetResNode("Hip").GetID(), hipTransform);
    mVec3_c v1;
    hipTransform.multVec(v1, v1);

    if (mPrevWarpScale == v0 && mWarpScale != v0) {
        if (mbSpawnedSwords && mHealth == 0) {
            startSound(SE_Girahim_MAGIC_DISAPPEAR_STAGE);
        } else {
            startSound(SE_Girahim_MAGIC_DISAPPEAR);
        }
        dJEffManager_c::spawnEffect(PARTICLE_RESOURCE_ID_MAPPING_684_, v1, nullptr, nullptr, nullptr, nullptr, 0, 0);
    } else if (cM::isZero(nw4r::math::VEC3LenSq(mPrevWarpScale)) && !cM::isZero(nw4r::math::VEC3LenSq(mWarpScale))) {
        startSound(SE_Girahim_MAGIC_APPEAR);
        dJEffManager_c::spawnEffect(PARTICLE_RESOURCE_ID_MAPPING_684_, v1, nullptr, nullptr, nullptr, nullptr, 0, 0);
    }
}

void dAcGirahimuBase_c::changeStateEscape() {
    changeState(StateID_Escape);
}

void dAcGirahimuBase_c::fn_226_D2C0() {}

void dAcGirahimuBase_c::executeHeadMovement() {
    if (--mBlinkTimer <= 0) {
        mBlinkTimer = 50 + cM::rndInt(50);
        mAnmTexPatWink.setFrame(1.0f, 0);
    }

    mVec3_c headTranslation;
    mMtx_c headTransform;
    mMdlBody.getNodeWorldMtx(mMdlBody.getResMdl().GetResNode("Head").GetID(), headTransform);
    headTransform.getTranslation(headTranslation);
    headTranslation.y += 60.0f;
    headTransform.m[0][3] = headTransform.m[1][3] = headTransform.m[2][3] = 0.0f;

    mVec3_c v0(0.0f, 1.0f, 0.0f);
    headTransform.multVec(v0, v0);

    mAng a0 = (s16)(s32)v0.atan2sX_Z() - (s16)cLib::targetAngleY(headTranslation, mLookAtTarget);

    mVec3_c v1 = mLookAtTarget;
    mVec3_c v2 = v1 - headTranslation;

    mAng a23 = (s16)(s32)v0.atan2sY_XZ() - (s16)(s32)v2.atan2sY_XZ();

    mEyeTargetOffsetXTarget = mAng::s2n_c(a0) * 0.5f;
    if (mEyeTargetOffsetXTarget > 0.5f) {
        mEyeTargetOffsetXTarget = 0.5f;
    } else if (mEyeTargetOffsetXTarget < -0.5f) {
        mEyeTargetOffsetXTarget = -0.5f;
    }

    mEyeTargetOffsetYTarget = mAng::s2n_c(a23) * -1.0f;
    if (mEyeTargetOffsetYTarget > 1.0f) {
        mEyeTargetOffsetYTarget = 1.0f;
    } else if (mEyeTargetOffsetYTarget < -1.0f) {
        mEyeTargetOffsetYTarget = -1.0f;
    }

    if (field_0xD78 || mbStandardDamage) {
        mEyeTargetOffsetXTarget = 0.0f;
        mEyeTargetOffsetYTarget = 0.0f;
    }

    sLib::addCalcScaledDiff(&mEyeTargetOffsetX, mEyeTargetOffsetXTarget, 1.0f, 0.02f);
    sLib::addCalcScaledDiff(&mEyeTargetOffsetY, mEyeTargetOffsetYTarget, 1.0f, 0.02f);

    mEyeMdlCallback.mTargetOffset[1].y = mEyeTargetOffsetY;
    mEyeMdlCallback.mTargetOffset[1].x = -mEyeTargetOffsetX;
}

void dAcGirahimuBase_c::notifyTgSwordBattleGame() {
    StoryflagManager::sInstance->setFlagOrCounterToValue(STORYFLAG_692, 0);
    dTgSwordBattleGame_c *pSwordBattleGame =
        static_cast<dTgSwordBattleGame_c *>(fManager_c::searchBaseByProfName(fProfile::TAG_SWORD_BATTLE_GAME));
    if (pSwordBattleGame != nullptr) {
        pSwordBattleGame->notifyBossDeath(true);
    }
}
