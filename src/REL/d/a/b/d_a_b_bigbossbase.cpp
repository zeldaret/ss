#include "d/a/b/d_a_b_bigbossbase.h"

#include "d/col/bg/d_bg_s_gnd_chk.h"
#include "egg/math/eggMath.h"
#include "d/a/d_a_player.h"
#include "toBeSorted/event_manager.h"
#include "d/col/bg/d_bg_s.h"
#include "d/a/d_a_itembase.h"
#include "s/s_Math.h"
#include "c/c_math.h"
#include "nw4r/math/math_arithmetic.h"

SPECIAL_ACTOR_PROFILE(B_BIGBOSS_BASE, dAcBBigbossbase_c, fProfile::B_BIGBOSS_BASE, 0x9F, 0, 0);

const f32 dBigBossMdlBase_c::sConst119 = 119.0f;
const f32 dBigBossMdlBase_c::sConst92 = 92.0f;
const s16 dBigBossMdlBase_c::sConst3 = 3;

static const char *sStoneAnmClrNames[] = {"FlashStart", "FlashLoop", "FlashEnd", "FlashStartQuick"};
static const char *sAnmClrNames[] = {"Wait", "DamageHead", "End", "DownSwim", "SwimLoop", "SwimGetUp", nullptr};

// fn_120_5A0
// Whether `pos` counts as having reached the path point `pnt`: either it is within `radius` (XZ)
// or it has moved past the point when coming from `prev`.
bool isPathPointReached(f32 radius, const mVec3_c &pnt, const mVec3_c &prev, const mVec3_c &pos) {
    if (pos.squareDistanceToXZ(pnt) < radius * radius) {
        return true;
    }
    mVec3_c b = pnt - pos;
    mVec3_c a = pnt - prev;
    return a.dot(b) < 0.0f;
}

// fn_120_F10
// out = in, rotated by `ang` around `axis` through `pivot`
void rotateMtxAroundPivot(const mMtx_c &in, const mVec3_c &axis, const mAng &ang, const mVec3_c &pivot, mMtx_c &out) {
    mMtx_c rot, trans, back;
    f32 x = -pivot.x, y = -pivot.y, z = -pivot.z;
    out = in;
    trans.transS(mVec3_c(x, y, z));
    PSMTXConcat(out, trans, out);
    rot.setAxisRotation(axis, (f32)ang * M_PI / 32768.0f);
    PSMTXConcat(out, rot, out);
    back.transS(pivot);
    PSMTXConcat(out, back, out);
}

static inline void addPolarXZ(mVec3_c &v, f32 dist, const mAng &ang) {
    v.x += dist * ang.sin();
    v.z += dist * ang.cos();
}

// fn_120_C10
bool getPathGroundHeight(const mVec3_c &pos, f32 *pOutHeight) {
    mVec3_c chkPos = pos;
    chkPos.y += 150.0f;
    if (!dBgS_ObjGndChk::CheckPos(chkPos)) {
        return false;
    }
    if (dBgS_ObjGndChk::ChkMoveBG()) {
        chkPos.y = dBgS_ObjGndChk::GetGroundHeight() - 50.0f;
        if (!dBgS_ObjGndChk::CheckPos(chkPos)) {
            return false;
        }
    }
    *pOutHeight = dBgS_ObjGndChk::GetGroundHeight();
    return true;
}

// fn_120_CC0: pitch for a foot, from the ground ahead of it (2/3 of the slope)
s16 fn_120_CC0(const mVec3_c &pos, s16 rotY) {
    mVec3_c back = pos;
    mVec3_c front = pos;
    back.y += 100.0f;
    front.y += 400.0f;
    f32 dist = 250.0f;
    addPolarXZ(front, dist, mAng(rotY));
    f32 backHeight;
    f32 frontHeight;
    if (getPathGroundHeight(back, &backHeight) && getPathGroundHeight(front, &frontHeight)) {
        s16 slope = cM::atan2s(frontHeight - backHeight, dist);
        // (0 < slope) is a bool, so the first branch is always taken
        if ((0 < slope) < 0x2000) {
            return slope * 2 / 3;
        } else if (slope > -0x2000) {
            return slope * 4 / 3;
        }
    }
    return 0;
}

// fn_120_13E0: co callback that ignores wind
bool ignoreWindCoHit(dAcObjBase_c *, cCcD_Obj *, dAcObjBase_c *pOther, cCcD_Obj *) {
    if (pOther != nullptr && pOther->mProfileName == fProfile::OBJ_WIND) {
        return false;
    }
    return true;
}

// fn_120_1410: at callback that ignores item 0x2A
bool ignoreItemAtHit(dAcObjBase_c *, cCcD_Obj *, dAcObjBase_c *pOther, cCcD_Obj *) {
    if (pOther != nullptr && pOther->mProfileName == fProfile::ITEM &&
        static_cast<dAcItemBase_c *>(pOther)->getItemId_i() == 0x2A) {
        return false;
    }
    return true;
}

// fn_120_1500
bool canStartPlayerRumble() {
    return !dAcPy_c::LINK->checkActionFlags(0xC70852);
}

// fn_120_1530
bool getGroundSlope(const mVec3_c &pos, const mAng &rotY, mAng3_c *pOutAng, f32 *pOutHeight) {
    mVec3_c chkPos(pos.x, pos.y + 100.0f, pos.z);
    if (dBgS_ObjGndChk::CheckPos(chkPos)) {
        if (pOutHeight != nullptr) {
            *pOutHeight = dBgS_ObjGndChk::GetGroundHeight();
        }
        cM3dGPla pla;
        if (dBgS_ObjGndChk::GetTriPlane(&pla) && pOutAng != nullptr) {
            mVec3_c n = pla.GetN();
            f32 c = mAng(cM::atan2s(n.x, n.z) - rotY).cos();
            f32 s = mAng(cM::atan2s(n.x, n.z) - rotY).sin();
            mAng z = cM::atan2s(n.absXZ() * s, n.y);
            mAng y = rotY;
            pOutAng->set(cM::atan2s(n.absXZ() * c, n.y), y, z);
        }
        return false;
    }
    return false;
}

dBigBossCounter_c::dBigBossCounter_c() : mCount(0), mTimer(0) {}

void dBigBossCounter_c::set(u32 delay, u32 limit) {
    mDelay = delay;
    mTimer = delay;
    mLimit = limit;
}

void dBigBossCounter_c::execute() {
    if (isActive() && mCount < mLimit) {
        if (mTimer != 0) {
            mTimer--;
        }
        if (mTimer == 0) {
            mCount--;
            mTimer = mDelay;
        }
    }
}

void dBigBossHitPart_c::init(dCcD_Cps *pCc, s16 hp) {
    mpCc = pCc;
    pCc->SetTgInfo_0x1(0);
    mHp = hp;
    mMaxHp = hp;
    field_0x0A = 0x7FFF;
}

void dBigBossHitPart_c::reset() {
    mHp = mMaxHp;
    mpCc->OnTgSet();
    dCcD_Cps *cc = mpCc;
    cc->SetTgRpm(0);
    cc->ClrTgActorInfo();
    cc->SubtractTgEffCounter();
}

void dBigBossHitPart_c::damage(int amount) {
    mHp = mHp - (s16)amount;
    if (mHp <= 0) {
        mHp = 0;
        mpCc->ClrTgSet();
    }
}

dBigBossPath_c::dBigBossPath_c() : mpPos(nullptr), mpAngY(nullptr) {}

s32 dBigBossPath_c::execute(f32 radius, const mVec3_c *pPos) {
    const mVec3_c *pos;
    if (pPos == nullptr) {
        pos = mpPos;
    } else {
        pos = pPos;
    }
    if (pos == nullptr) {
        return RESULT_ERROR;
    }

    mVec3_c pnt;
    if (getPoint(mRail.getPointIdx(), pnt)) {
        mVec3_c chkPos = pnt;
        chkPos.y += 500.0f;
        if (getPathGroundHeight(chkPos, &chkPos.y) && chkPos.y - pos->y < -20.0f) {
            if (mRail.getPointIdx() == (u32)((u8)mRail.getPath().getNumPoints() - 1)) {
                return RESULT_END;
            }
            mRail.setPointIdx(mRail.getNextPointIdx());
            mPrevPoint.x = pnt.x;
            mPrevPoint.y = pnt.y;
            mPrevPoint.z = pnt.z;
            if (!getPoint(mRail.getPointIdx(), pnt)) {
                return RESULT_ERROR;
            }
        }
    }

    if (isPathPointReached(radius, pnt, mPrevPoint, *pos)) {
        if (mRail.getPointIdx() == (u32)((u8)mRail.getPath().getNumPoints() - 1)) {
            return RESULT_END;
        }
        mRail.setPointIdx(mRail.getNextPointIdx());
        mPrevPoint.x = mCurrentPoint.x;
        mPrevPoint.y = mCurrentPoint.y;
        mPrevPoint.z = mCurrentPoint.z;
        if (!getPoint(mRail.getPointIdx(), pnt)) {
            return RESULT_END;
        }
    }

    mCurrentPoint.x = pnt.x;
    mCurrentPoint.y = pnt.y;
    mCurrentPoint.z = pnt.z;
    return RESULT_MOVING;
}

f32 dBigBossPath_c::getSegmentLength() {
    s32 idx = mRail.getPointIdx();
    if (idx <= 0) {
        return 0.0f;
    }
    mVec3_c prev;
    if (!getPoint(idx - 1, prev)) {
        return 0.0f;
    }
    mVec3_c cur;
    if (!getPoint(idx, cur)) {
        return 0.0f;
    }
    f32 dx = cur.x - prev.x;
    f32 dy = cur.y - prev.y;
    f32 dz = cur.z - prev.z;
    return EGG::Math<f32>::sqrt(dx * dx + dy * dy + dz * dz);
}

bool dBigBossPath_c::getPoint(s32 idx, mVec3_c &out) {
    if (idx < 0 || idx >= (u8)mRail.getPath().getNumPoints()) {
        return false;
    }
    const Vec *pnt = mRail.getPath().getPoint((u16)idx);
    if (pnt == nullptr) {
        return false;
    }
    out.copyFrom(pnt);
    return true;
}

void dBigBossPath_c::init(const mVec3_c *pPos) {
    if (pPos != nullptr) {
        mRail.setPointIdx(mRail.getClosestPointIdx(*pPos));
    } else {
        mRail.setPointIdx(mRail.getClosestPointIdx(*mpPos));
    }
    s32 idx = mRail.getPointIdx();
    getPoint(idx, mCurrentPoint);
    if (idx > 0) {
        getPoint(mRail.getPointIdx() - 1, mPrevPoint);
    } else {
        mPrevPoint = *mpPos;
    }
}

bool dAcBBigbossbase_c::vt_0x8C() {
    return false;
}

bool dAcBBigbossbase_c::vt_0x90() {
    return false;
}

bool dAcBBigbossbase_c::vt_0x94() {
    return false;
}

void dAcBBigbossbase_c::vt_0x98(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

void dAcBBigbossbase_c::vt_0x9C(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

void dAcBBigbossbase_c::vt_0xA0(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

void dAcBBigbossbase_c::vt_0xA4(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

void dAcBBigbossbase_c::vt_0xA8(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

bool dAcBBigbossbase_c::vt_0xAC() {
    return false;
}

dSoundSourceIf_c *dAcBBigbossbase_c::getSoundSource(s32 idx) {
    return nullptr;
}

// fn_120_71E0
void dAcBBigbossbase_c::startSourceSound(s32 idx, u32 soundId, s32 value) {
    dSoundSourceIf_c *pSource = getSoundSource(idx);
    if (pSource != nullptr) {
        pSource->startSoundWithIntParam(soundId, value);
    }
}

// fn_120_9BB0
void dAcBBigbossbase_c::resetTurn() {
    field_0x3726 = 0;
    mTurnStep = 0x5B;
}

// fn_120_9BD0
void dAcBBigbossbase_c::fn_120_9BD0(f32 speed) {
    fn_120_97B0(0, speed);
    fn_120_8480(mTargetAngleY, mTurnStep);
}

// fn_120_9C20
void dAcBBigbossbase_c::fn_120_9C20() {
    mTurnStep = 91.03333f * mpMdl->getAnmChr2(1)->getRate();
    mSpeed = 0.0f;
}

// fn_120_72C0
void dAcBBigbossbase_c::startToeSound(s32 idx, s32 type) {
    u32 soundId = 0x89B;
    switch (type) {
        case 0: soundId = 0x89B; break;
        case 1: soundId = 0x89C; break;
        case 2: soundId = 0x89D; break;
        case 3: soundId = 0x89E; break;
    }
    startSourceSound(idx, soundId, 0);
}

// fn_120_9C10
void dAcBBigbossbase_c::finalizeWalk() {}

// fn_120_9D70
void dAcBBigbossbase_c::finalizeTurn() {}

// fn_120_9E70
void dAcBBigbossbase_c::fn_120_9E70() {
    dBgS::GetInstance()->Regist(&mBgW, this);
    mCounter0.mCount = 0;
    mCounter0.mTimer = mCounter0.mDelay;
}

// fn_120_9EC0
void dAcBBigbossbase_c::finalizeAttack() {
    mCounter1.mCount = 0;
    mCounter1.mTimer = mCounter1.mDelay;
}

// fn_120_B250
void dAcBBigbossbase_c::finalizeStun() {
    EventManager::finishEvent(this, nullptr);
}

// fn_120_B560
void dAcBBigbossbase_c::finalizeImpaAdvice() {}

// fn_120_CF90
void dAcBBigbossbase_c::finalizeStoneWait() {}

// fn_120_7250
void dAcBBigbossbase_c::holdSourceSound(s32 idx, u32 soundId, s32 value) {
    dSoundSourceIf_c *pSource = getSoundSource(idx);
    if (pSource != nullptr) {
        pSource->holdSoundWithIntParam(soundId, value);
    }
}

// fn_120_88F0
void dAcBBigbossbase_c::updateFootTilt() {
    if (mpMdl == nullptr) {
        return;
    }
    mVec3_c footPos;
    mVec3_c chkPos;

    vt_0xA4(&footPos);
    chkPos = footPos;
    addPolarXZ(chkPos, 250.0f, mRotation.y);
    chkPos.y += 500.0f;
    getPathGroundHeight(chkPos, &chkPos.y);
    if (footPos.y - 60.0f <= 10.0f + chkPos.y) {
        if (mpMdl->field_0x136E) {
            f32 speed = mpMdl->fn_120_57B0();
            if (speed < 1.0f) {
                speed = 1.0f;
            }
            s16 target = fn_120_CC0(footPos, mRotation.y);
            sLib::chaseAngle(&mFootTiltL, target, mAng((s32)(nw4r::math::FAbs(-(target + mFootTiltR)) / speed)));
        } else {
            sLib::chaseAngle(&mFootTiltL, fn_120_CC0(footPos, mRotation.y), 0x5B);
        }
    } else {
        sLib::chaseAngle(&mFootTiltL, 0, 0x5B);
    }
    mpMdl->field_0x1368 = mFootTiltL;

    vt_0xA8(&footPos);
    chkPos = footPos;
    addPolarXZ(chkPos, 250.0f, mRotation.y);
    chkPos.y += 500.0f;
    getPathGroundHeight(chkPos, &chkPos.y);
    if (footPos.y - 60.0f <= 10.0f + chkPos.y) {
        if (mpMdl->field_0x136D) {
            f32 speed = mpMdl->fn_120_5A90();
            if (speed < 1.0f) {
                speed = 1.0f;
            }
            s16 target = fn_120_CC0(footPos, mRotation.y);
            sLib::chaseAngle(&mFootTiltR, target, mAng((s32)(nw4r::math::FAbs(-(target + mFootTiltR)) / speed)));
        } else {
            sLib::chaseAngle(&mFootTiltR, fn_120_CC0(footPos, mRotation.y), 0x5B);
        }
    } else {
        sLib::chaseAngle(&mFootTiltR, 0, 0x5B);
    }
    mpMdl->field_0x136A = mFootTiltR;
}

void dAcBBigbossbase_c::vt_0xB8() {}

s16 dAcBBigbossbase_c::getWallAngleY() {
    return 0;
}

void dAcBBigbossbase_c::vt_0xC4() {}

void dAcBBigbossbase_c::vt_0xC8() {}

// TODO: placeholder bodies, not yet decompiled (fn_120_7D90, fn_120_7320, fn_120_6E80, fn_120_6E90, fn_120_7050,
// fn_120_7400, fn_120_7A20). They must exist so this TU emits the vtable.
int dAcBBigbossbase_c::doDelete() {
    return dAcEnBase_c::doDelete();
}

int dAcBBigbossbase_c::preExecute() {
    return dAcEnBase_c::preExecute();
}

bool dAcBBigbossbase_c::createHeap() {
    return true;
}

int dAcBBigbossbase_c::actorCreate() {
    return SUCCEEDED;
}

int dAcBBigbossbase_c::actorPostCreate() {
    return SUCCEEDED;
}

void dAcBBigbossbase_c::vt_0xB4() {}

void dAcBBigbossbase_c::vt_0xBC() {}

m3d::anmChr_c *dBigBossMdlBase_c::getAnmChr(s32 slot) {
    return &mAnmChr[mAnmChrIdx[slot]];
}

m3d::anmChr_c *dBigBossMdlBase_c::getAnmChr2(s32 slot) {
    return &mAnmChr[mAnmChrIdx[slot]];
}

u16 dBigBossMdlBase_c::getAnmId(s32 slot) {
    return mAnmId[slot];
}

mVec3_c *dBigBossToe_c::getVec_0x0B4(s16 node) {
    s16 idx = node - mFirstNode;
    if (idx >= 0 && idx <= 2) {
        return &field_0x0B4[idx];
    }
    return nullptr;
}

mVec3_c *dBigBossToe_c::getVec_0x0FC(s16 node) {
    s16 idx = node - mFirstNode;
    if (idx >= 0 && idx <= 2) {
        return &field_0x0FC[idx];
    }
    return nullptr;
}

mVec3_c *dBigBossToe_c::getTargetPos(s16 node) {
    s16 idx = node - mFirstNode;
    if (idx >= 0 && idx <= 2) {
        return &mTargetPos[idx];
    }
    return nullptr;
}

mAng3_c *dBigBossToe_c::getAng(s16 node) {
    s16 idx = node - mFirstNode;
    if (idx >= 0 && idx <= 2) {
        return &mAng[idx];
    }
    return nullptr;
}

void dBigBossToe_c::setTargetPos(s16 node, const mVec3_c *pPos) {
    s16 idx = node - mFirstNode;
    if (idx >= 0 && idx <= 2) {
        mTargetPos[idx] = *pPos;
    }
}

void dBigBossToe_c::setNodeMtx(s16 node, const mMtx_c *pMtx) {
    s16 idx = node - mFirstNode;
    if (idx >= 0 && idx <= 2) {
        mNodeMtx[idx].copyFrom(*pMtx);
        mNodePos[idx].set(pMtx->m[0][3], pMtx->m[1][3], pMtx->m[2][3]);
    }
}

void dBigBossJointCallback_c::timingA(u32, nw4r::g3d::ChrAnmResult *, nw4r::g3d::ResMdl) {}

void dBigBossMdlCallback_c::ExecCallbackC(
    nw4r::math::MTX34 *pMtxArray, nw4r::g3d::ResMdl mdl, nw4r::g3d::FuncObjCalcWorld *
) {
    int num = mdl.GetResNodeNumEntries();
    for (int i = 0; i < num; i++) {
        nw4r::math::MTX34 mtx;
        mpMdl->getNodeWorldMtx(i, &mtx);
        pMtxArray[mdl.GetResNode(i).GetMtxID()] = mtx;
    }
}

// TODO: some static s32 in .data (zero-initialized)
extern "C" s32 lbl_120_data_BC;

bool dBigBossMdlBase_c::create(
    void *pResFile, const char *mdlName, const char *stoneMdlName, const char *anmName, const void *pTable0,
    const void *pTable1, u16 bindNode0, u16 bindNode1, u16 bindNode2, u16 stoneNode, mAllocator_c *alloc
) {
    mResFile = nw4r::g3d::ResFile(pResFile);
    nw4r::g3d::ResMdl mdl = mResFile.GetResMdl(mdlName);
    if (!createMdl(pTable0, pTable1, mdl, alloc)) {
        return false;
    }
    TRY_CREATE(mAnmChrBlend.create(mdl, 4, alloc));
    mBindNodes[0] = bindNode0;
    mBindNodes[2] = bindNode2;
    mBindNodes[1] = bindNode1;

    nw4r::g3d::ResAnmChr anmChr = mResFile.GetResAnmChr(anmName);
    m3d::anmChr_c *pAnmChr = mAnmChr;
    for (int i = 0; i < 4; i++, pAnmChr++) {
        TRY_CREATE(pAnmChr->create2(mdl, anmChr, alloc));
        pAnmChr->setAnm(mMdl, anmChr, m3d::PLAY_MODE_0);
        static_cast<nw4r::g3d::AnmObjChr *>(pAnmChr->getAnimObj())->Release();
        bindAnmChr(i);
        if (i < 2) {
            mAnmChrBlend.attach(i, pAnmChr, 1.0f);
        } else {
            mAnmChrBlend.attach(i, pAnmChr, 0.0f);
        }
    }
    mAnmId[0] = -1;
    mAnmId[1] = -1;
    mAnmChrIdx[0] = 0;
    mAnmChrIdx[1] = 1;
    mPrevAnmChrIdx[0] = 2;
    mPrevAnmChrIdx[1] = 3;
    mBlendRate[0] = 1.0f;
    mBlendRate[1] = 1.0f;
    mMdl.setAnm(mAnmChrBlend);
    mStoneRotAngle = lbl_120_data_BC;
    field_0x1370 = false;
    field_0x136F = false;
    field_0x1354 = -1;
    if (!createShadowMdl(alloc)) {
        return false;
    }
    if (!createAnmTexSrt(mdl, alloc)) {
        return false;
    }
    if (!createAnmMatClr(mdl, alloc)) {
        return false;
    }
    if (!createStoneMdl(stoneMdlName, alloc, stoneNode)) {
        return false;
    }
    mpSoundSource = nullptr;
    return true;
}

bool dBigBossMdlBase_c::createMdl(const void *pTable0, const void *pTable1, nw4r::g3d::ResMdl mdl, mAllocator_c *alloc) {
    TRY_CREATE(mMdl.create(pTable0, pTable1, nullptr, mdl, alloc, 0x334, 1, nullptr));
    mMdl.mpSubCallback->field_0x38 = true;
    return true;
}

bool dBigBossMdlBase_c::createShadowMdl(mAllocator_c *alloc) {
    TRY_CREATE(mSmdl.create(mResFile.GetResMdl("BigBossAShadow"), alloc, 0x30, 1, nullptr));
    mCallback.mpMdl = &mMdl;
    nw4r::g3d::ScnMdlSimple *pScnMdl = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::ScnMdlSimple>(mSmdl.getG3dObject());
    pScnMdl->SetScnMdlCallback(&mCallback);
    pScnMdl->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_C);
    return true;
}

bool dBigBossMdlBase_c::createAnmTexSrt(nw4r::g3d::ResMdl mdl, mAllocator_c *alloc) {
    nw4r::g3d::ResAnmTexSrt anm = mResFile.GetResAnmTexSrt("Wait");
    TRY_CREATE(mAnmTexSrt.create(mdl, anm, alloc, nullptr, 1));
    mMdl.setAnm(mAnmTexSrt);
    mAnmTexSrtId = -1;
    return true;
}

bool dBigBossMdlBase_c::createAnmMatClr(nw4r::g3d::ResMdl mdl, mAllocator_c *alloc) {
    nw4r::g3d::ResAnmClr anm = mResFile.GetResAnmClr("Wait");
    TRY_CREATE(mAnmMatClr0.create(mdl, anm, alloc, nullptr, 1));
    mMdl.setAnm(mAnmMatClr0);
    mAnmMatClrId = -1;
    return true;
}

bool dBigBossMdlBase_c::createStoneMdl(const char *name, mAllocator_c *alloc, u16 node) {
    if (name != nullptr) {
        mStoneResFile = nw4r::g3d::ResFile(dAcObjBase_c::getOarcResFile("BigBossStone"));
        nw4r::g3d::ResMdl mdl = mStoneResFile.GetResMdl(name);
        bool ok = mMdl2.create(mdl, alloc, 0x130, 1);
        mMdl2.setScale(2.0f, 2.0f, 2.0f);
        mStoneScale = 2.0f;
        field_0x1364 = 3;
        mStoneNode = node;
        if (!ok) {
            return false;
        }
        TRY_CREATE(mAnmMatClr1.create(mdl, mStoneResFile.GetResAnmClr("FlashStart"), alloc, nullptr, 1));
        mMdl2.setAnm(mAnmMatClr1);
        mAnmMatClr1.setRate(0.0f, 0);
        mStoneAnmMatClrId = -1;
    } else {
        field_0x1364 = 0;
        mStoneScale = 0.0f;
        mStoneNode = 0xFFFF;
    }
    return true;
}

void dBigBossMdlBase_c::setAnmNames(const char **pNames) {
    mpAnmNames = pNames;
    field_0x131C.x = 0.0f;
    field_0x131C.y = 0.0f;
    field_0x131C.z = 0.0f;
}

void dBigBossMdlBase_c::playStoneAnmClr(s32 idx) {
    mAnmMatClr1.setAnm(mMdl2, mStoneResFile.GetResAnmClr(sStoneAnmClrNames[idx]), 0, m3d::PLAY_MODE_4);
    mMdl2.setAnm(mAnmMatClr1);
    mAnmMatClr1.setRate(1.0f, 0);
    mStoneAnmMatClrId = idx;
}

void dBigBossMdlBase_c::bindAnmChr(s32 idx) {
    nw4r::g3d::AnmObjChr *pAnmObj = static_cast<nw4r::g3d::AnmObjChr *>(mAnmChr[idx].getAnimObj());
    switch (idx) {
        case 0:
        case 2:  pAnmObj->Bind(mMdl.getResMdl(), mBindNodes[1], nw4r::g3d::AnmObjChr::BIND_PARTIAL); break;
        case 1:
        case 3:
            pAnmObj->Bind(mMdl.getResMdl(), mBindNodes[0], nw4r::g3d::AnmObjChr::BIND_ONE);
            pAnmObj->Bind(mMdl.getResMdl(), mBindNodes[2], nw4r::g3d::AnmObjChr::BIND_PARTIAL);
            break;
    }
}

bool dBigBossMdlBase_c::setAnm(s32 slot, const char *name, m3d::playMode_e mode, f32 blend) {
    bool ret;
    s32 prev = mAnmChrIdx[slot];
    s32 next = (prev + 2) % 4;
    if (blend < 0.0001f) {
        mBlendRate[slot] = 1.0f;
        mAnmChrBlend.setWeight(next, 1.0f);
        mAnmChrBlend.setWeight(prev, 0.0f);
    } else {
        mBlendRate[slot] = 1.0f / blend;
        mAnmChrBlend.setWeight(next, 0.0f);
        mAnmChrBlend.setWeight(prev, 1.0f);
    }

    nw4r::g3d::ResAnmChr anmChr = mResFile.GetResAnmChr(name);
    if (!anmChr.IsValid()) {
        anmChr = mResFile.GetResAnmChr(name);
    }
    mAnmChr[next].setAnm(mMdl, anmChr, mode);
    static_cast<nw4r::g3d::AnmObjChr *>(mAnmChr[next].getAnimObj())->Release();
    bindAnmChr(next);
    mPrevAnmChrIdx[slot] = prev;
    mAnmChrIdx[slot] = next;
    ret = mMdl.setAnm(mAnmChrBlend);

    nw4r::g3d::ResAnmTexSrt anmTexSrt = mResFile.GetResAnmTexSrt(name);
    if (!anmTexSrt.IsValid()) {
        anmTexSrt = mResFile.GetResAnmTexSrt("Wait");
    }
    mAnmTexSrt.setAnm(mMdl, anmTexSrt, 0, m3d::PLAY_MODE_4);
    mMdl.setAnm(mAnmTexSrt);
    return ret;
}

void dBigBossMdlBase_c::setAnmClr(const char *name) {
    nw4r::g3d::ResAnmClr anm = mResFile.GetResAnmClr(name);
    if (!anm.IsValid()) {
        anm = mResFile.GetResAnmClr("Wait");
    }
    mAnmMatClr0.setAnm(mMdl, anm, 0, m3d::PLAY_MODE_4);
    mMdl.setAnm(mAnmMatClr0);
}

void dBigBossMdlBase_c::playAnmClr(s32 idx) {
    if (mAnmMatClrId != 0 || idx != 0) {
        setAnmClr(sAnmClrNames[idx]);
        mAnmMatClrId = idx;
    }
}

bool dBigBossMdlBase_c::hasAnmClr(s32 anm) {
    return mResFile.GetResAnmClr(mpAnmNames[anm]).IsValid();
}

void dBigBossMdlBase_c::playAnm(s32 slot, s32 anm, m3d::playMode_e mode, f32 blend) {
    f32 frame = vt_0x40(slot, anm);
    onAnmChange(slot, anm);
    setAnm(slot, mpAnmNames[anm], mode, blend);
    getAnmChr(slot)->setFrameOnly(frame);
    if (slot == 1) {
        field_0x136E = false;
        field_0x136D = false;
        f32 f = vt_0x3C(anm);
        if (f >= 0.0f && f == frame && getAnmChr2(1)->getRate() >= 0.0f) {
            field_0x136D = true;
            field_0x136E = false;
        }
        f = vt_0x38(anm);
        if (f >= 0.0f && f == frame && getAnmChr2(1)->getRate() >= 0.0f) {
            field_0x136D = false;
            field_0x136E = true;
        }
    }
    vt_0x48(slot, anm);
    mAnmId[slot] = anm;
}

// Frames left until slot 1 reaches the frame given by vt_0x20 (forwards) / vt_0x28 (backwards); -1 if none
f32 dBigBossMdlBase_c::fn_120_57B0() {
    if (getAnmChr2(1)->getRate() > 0.0f) {
        f32 target = vt_0x20();
        if (getAnmChr2(1)->checkFrame(target)) {
            return 0.0f;
        }
        if (target < 0.0f) {
            return -1.0f;
        }
        if (target < getAnmChr2(1)->getFrame()) {
            target += getAnmChr2(1)->getEndFrame();
        }
        target -= getAnmChr2(1)->getFrame();
        if (0.0f != getAnmChr2(1)->getRate()) {
            target /= nw4r::math::FAbs(getAnmChr2(1)->getRate());
        }
        return target;
    } else if (getAnmChr2(1)->getRate() < 0.0f) {
        f32 target = vt_0x28();
        if (getAnmChr2(1)->checkFrame(target)) {
            return 0.0f;
        }
        if (target < 0.0f) {
            return -1.0f;
        }
        if (target > getAnmChr2(1)->getFrame()) {
            target -= getAnmChr2(1)->getEndFrame();
        }
        target -= getAnmChr2(1)->getFrame();
        if (0.0f != getAnmChr2(1)->getRate()) {
            target = -target / nw4r::math::FAbs(getAnmChr2(1)->getRate());
        }
        return target;
    }
    return -1.0f;
}

// Frames left until slot 1 reaches the frame given by vt_0x24 (forwards) / vt_0x2C (backwards); -1 if none
f32 dBigBossMdlBase_c::fn_120_5A90() {
    if (getAnmChr2(1)->getRate() > 0.0f) {
        f32 target = vt_0x24();
        if (getAnmChr2(1)->checkFrame(target)) {
            return 0.0f;
        }
        if (target < 0.0f) {
            return -1.0f;
        }
        if (target < getAnmChr2(1)->getFrame()) {
            target += getAnmChr2(1)->getEndFrame();
        }
        target -= getAnmChr2(1)->getFrame();
        if (0.0f != getAnmChr2(1)->getRate()) {
            target /= nw4r::math::FAbs(getAnmChr2(1)->getRate());
        }
        return target;
    } else if (getAnmChr2(1)->getRate() < 0.0f) {
        f32 target = vt_0x2C();
        if (getAnmChr2(1)->checkFrame(target)) {
            return 0.0f;
        }
        if (target < 0.0f) {
            return -1.0f;
        }
        if (target > getAnmChr2(1)->getFrame()) {
            target -= getAnmChr2(1)->getEndFrame();
        }
        target -= getAnmChr2(1)->getFrame();
        if (0.0f != getAnmChr2(1)->getRate()) {
            target = -target / nw4r::math::FAbs(getAnmChr2(1)->getRate());
        }
        return target;
    }
    return -1.0f;
}

// fn_120_4D10
void dBigBossMdlBase_c::playAnmIfChanged(s32 slot, s32 anm, m3d::playMode_e mode, f32 blend) {
    if (anm != mAnmId[slot]) {
        playAnm(slot, anm, mode, blend);
    }
}

bool dBigBossMdlBase_c::getField_0x136F() const {
    return field_0x136F;
}

bool dBigBossMdlBase_c::getField_0x1370() const {
    return field_0x1370;
}

void dBigBossMdlBase_c::getNodePos(s16 id, mVec3_c *pOut) {
    mMtx_c mtx;
    mMdl.getNodeWorldMtx(getNodeID(id), mtx);
    mtx.getTranslation(*pOut);
}

void dBigBossMdlBase_c::getNodeMtxOffset(s16 id, const mVec3_c *pOffset, mMtx_c *pOut) {
    mMdl.getNodeWorldMtx(getNodeID(id), *pOut);
    mMtx_c trans;
    PSMTXTrans(trans, pOffset->x, pOffset->y, pOffset->z);
    PSMTXConcat(*pOut, trans, *pOut);
}

// fn_120_5E90
void dBigBossMdlBase_c::getNodePosOffset(s16 id, const mVec3_c *pOffset, mVec3_c *pOut) {
    mMtx_c mtx;
    getNodeMtxOffset(id, pOffset, &mtx);
    mtx.getTranslation(*pOut);
}

void dBigBossMdlBase_c::update() {
    vt_0x64();
    if (field_0x1364 == -2) {
        if (mStoneNode < 0xFFFF) {
            updateStoneMdl();
            mMdl2.calc(false);
        }
    } else {
        dAcBBigbossbase_c *pOwner = static_cast<dAcBBigbossbase_c *>(mOwner.get());
        if (pOwner == nullptr) {
            return;
        }
        vt_0x5C(pOwner);
        if (field_0x1374 > 0.0f) {
            dBigBossMdlMathElem_c &e5 = mMdl.mMath.mElems[5];
            dBigBossMdlMathElem_c &e6 = mMdl.mMath.mElems[6];
            e5.field_0x124 = 1;
            e5.field_0x125 = 1;
            e6.field_0x124 = 1;
            e6.field_0x125 = 1;
            mVec3_c delta = pOwner->mPosition - pOwner->mOldPosition;

            mMtx_c m5 = e5.mBaseMtx;
            m5.m[0][3] += delta.x;
            m5.m[1][3] = m5.m[1][3] + delta.y - field_0x1374 * (pOwner->mPosition.y - pOwner->field_0x3718);
            m5.m[2][3] += delta.z;
            e5.mMtx = m5;
            mMtx_c m6 = e6.mBaseMtx;
            mVec3_c t6(m6.m[0][3] + delta.x, m6.m[1][3] + delta.y, m6.m[2][3] + delta.z);
            mVec3_c u6(t6.x, t6.y - field_0x1374 * (pOwner->mPosition.y - pOwner->field_0x371C), t6.z);
            m6.m[0][3] = u6.x;
            m6.m[1][3] = u6.y;
            m6.m[2][3] = u6.z;
            e6.mMtx = m6;
            mMdl.fn_800C35A0();
        } else {
            dBigBossMdlMathElem_c &e5 = mMdl.mMath.mElems[5];
            dBigBossMdlMathElem_c &e6 = mMdl.mMath.mElems[6];
            e5.field_0x124 = 2;
            e5.field_0x125 = 2;
            e6.field_0x124 = 2;
            e6.field_0x125 = 2;
            mMdl.fn_800C35A0();
        }
        vt_0x60(pOwner);
        if (field_0x1364 == -1) {
            if (mStoneNode < 0xFFFF) {
                updateStoneMdl();
                mMdl2.calc(false);
            }
        } else if (mStoneNode < 0xFFFF) {
            mMtx_c mtx;
            getNodeMtxOffset(mStoneNode, &field_0x131C, &mtx);
            mMdl2.setLocalMtx(mtx);
            updateStoneMdl();
            mMdl2.calc(false);
        }
    }
    mSmdl.setLocalMtx(mMdl.getLocalMtx());
    mSmdl.calc(false);
}

void dBigBossMdlBase_c::updateSoundSource() {
    f32 rate = 0.0f;
    s32 found = -1;
    for (s32 i = 0; i < 2; i++) {
        if (nw4r::math::FAbs(getAnmChr2(i)->getRate()) > 0.001f) {
            rate = getAnmChr2(i)->getRate();
            found = i;
            break;
        }
    }
    if (found >= 0) {
        mpSoundSource->setFrame(getAnmChr2(found)->getFrame());
        mpSoundSource->setRate(rate);
    }
}

void dBigBossMdlBase_c::updateStoneMdl() {
    if (mStoneRotAngle != 0) {
        mMtx_c mtx;
        mMdl2.getLocalMtx(mtx);
        mVec3_c pivot(0.0f, 50.0f * mStoneScale, 0.0f);
        PSMTXMultVecSR(mtx, pivot, pivot);
        mAng ang = -mStoneRotAngle;
        rotateMtxAroundPivot(mtx, mStoneRotAxis, ang, pivot, mtx);
        mMdl2.setLocalMtx(mtx);
    }
}

f32 dBigBossMdlBase_c::vt_0x20() {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x24() {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x28() {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x2C() {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x30(s16 anm) {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x34(s16 anm) {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x38(s16 anm) {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x3C(s16 anm) {
    return 0.0f;
}

f32 dBigBossMdlBase_c::vt_0x40(s32 slot, s16 anm) {
    return 0.0f;
}

void dBigBossMdlBase_c::onAnmChange(s32 slot, s16 anm) {}

void dBigBossMdlBase_c::vt_0x48(s32 slot, s32 anm) {}

void dBigBossMdlBase_c::vt_0x4C() {}

void dBigBossMdlBase_c::vt_0x54(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

void dBigBossMdlBase_c::vt_0x58(mVec3_c *pOut) {
    pOut->set(0.0f, 0.0f, 0.0f);
}

void dBigBossMdlBase_c::vt_0x5C(dAcBBigbossbase_c *pOwner) {}

void dBigBossMdlBase_c::vt_0x60(dAcBBigbossbase_c *pOwner) {}

void dBigBossMdlBase_c::vt_0x64() {}

u32 dBigBossMdlBase_c::getNodeID(s16 id) {
    return 0;
}

bool dBigBossMdlBase_c::vt_0x6C() {
    return isAnmStopped();
}
