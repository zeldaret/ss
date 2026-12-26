#include "d/a/d_a_insect.h"

#include "c/c_math.h"
#include "common.h"
#include "d/a/d_a_player.h"
#include "d/a/obj/d_a_obj_spore.h"
#include "d/col/bg/d_bg_pc.h"
#include "d/col/bg/d_bg_s.h"
#include "d/col/bg/d_bg_s_acch.h"
#include "d/col/bg/d_bg_s_lin_chk.h"
#include "d/col/bg/d_bg_w_base.h"
#include "d/col/c/c_cc_d.h"
#include "d/col/c/c_m3d_g_pla.h"
#include "d/snd/d_snd_wzsound.h"
#include "m/m_angle.h"
#include "m/m_mtx.h"
#include "m/m_vec.h"
#include "toBeSorted/attention.h"
#include "toBeSorted/d_emitter.h"

void dAcOInsect_c::disappear() {
    dJEffManager_c::spawnEffect(PARTICLE_RESOURCE_ID_MAPPING_394_, mPosition, nullptr, nullptr, nullptr, nullptr, 0, 0);
    startSound(SE_Insect_DISAPPEAR);
    deleteRequest();
}

bool dAcOInsect_c::isTrampledByLink() {
    if (dAcPy_c::LINK != nullptr) {
        if (dAcPy_c::LINK->getCurrentAction() == 12 /* Rolling */) { // TODO (Player Action Enum)
            if (dAcPy_c::LINK->getDistanceTo(mPosition) < 50.f) {
                mDeadCause = DEAD_CAUSE_TRAMPLED;
                return true;
            }
        } else if (dAcPy_c::LINK->mSpeed > 1.f) {
            if (dAcPy_c::LINK->getDistanceTo(mPosition) < 30.f) {
                mDeadCause = DEAD_CAUSE_TRAMPLED;
                return true;
            }
        }
    }

    return false;
}

void dAcOInsect_c::checkBgDeath(dBgS_Acch &acch) {
    if (acch.ChkWaterHit() && acch.mWtr.GetGroundH() >= mPosition.y) {
        disappear();
    }
    if (acch.ChkGroundLanding() && dBgS::GetInstance()->GetSpecialCode(acch.mGnd) == POLY_ATTR_LAVA) {
        disappear();
    }
    if (mPosition.y < mPositionCopy.y - 5000.f) {
        deleteRequest();
    }
}

bool dAcOInsect_c::isLinkUsingBugNet() {
    if (dAcPy_c::LINK != nullptr && !dAcPy_c::LINK->isUsingBugnet()) {
        return false;
    }
    return true;
}

s32 dAcOInsect_c::getLinkSpeedLevel() {
    if (dAcPy_c::LINK != nullptr) {
        f32 speed = fabsf(dAcPy_c::LINK->mSpeed);
        if (speed < 0.1f) {
            return 0;
        } else if (speed < 10.0f) {
            return 1;
        } else {
            return 2;
        }
    }

    return 3;
}

bool dAcOInsect_c::checkPlayerRadius(f32 rad) {
    if (dAcPy_c::LINK != nullptr && isWithinPlayerRadius(rad)) {
        return true;
    }
    return false;
}

bool dAcOInsect_c::checkPlayerElevationDiff(f32 dist) {
    if (dAcPy_c::LINK != nullptr && fabsf(dAcPy_c::LINK->mPosition.y - mPosition.y) > dist) {
        return false;
    }
    return true;
}

void dAcOInsect_c::updateBugNetSwing() {
    dAcPy_c *link = dAcPy_c::LINK;
    if (link != nullptr) {
        if (checkPlayerElevationDiff(500.0f) && checkPlayerRadius(getBugNetRadius())) {
            mWasBugNetSwinging = mIsBugNetSwinging;
            mIsBugNetSwinging = link->isUsingBugnet1();
            if (link->isUsingBugnet1()) {
                mBugNetSwingTime++;
                return;
            }
            mBugNetSwingTime = 0;
            return;
        } else {
            mIsBugNetSwinging = 0;
            mWasBugNetSwinging = 0;
            mBugNetSwingTime = 0;
        }
    }
}

bool dAcOInsect_c::checkEscape() {
    f32 rad = getEscapeRadius();
    if (checkPlayerElevationDiff(500.0f) && checkPlayerRadius(rad)) {
        mEscapeCause = ESCAPE_CAUSE_LINK;
        return true;
    }
    bool b = (mWasBugNetSwinging != 0 && mIsBugNetSwinging == 0) || mBugNetSwingTime > 3;
    if (b) {
        mEscapeCause = ESCAPE_CAUSE_BUG_NET;
        return true;
    } else {
        mEscapeCause = ESCAPE_CAUSE_NONE;
        return false;
    }
}

void dAcOInsect_c::addAttentionTarget() {
    preAttention();
    static InteractionTargetDef tmpTarget = {1, 0, 0, UNK_18, 0x2, 150.0f, 0.0f, 0.0f, -300.0f, 100.0f, 50.0f, 1.0f};
    if (shouldAddAttentionTarget()) {
        AttentionManager *attn = AttentionManager::GetInstance();
        if (attn != nullptr) {
            attn->addCatchTarget(*this, 0x1, 400.0f, -200.0f, 200.0f);
            tmpTarget.field_0x14 = getAttentionDist();
            attn->addTarget(*this, tmpTarget, 0, nullptr);
        }
    }
}

void dAcOInsect_c::preAttention() {
    mPositionCopy2 = mPosition;
    mPositionCopy2.y += 20.f;
    mPositionCopy3 = mPositionCopy2;
}

f32 dAcOInsect_c::getEscapeRadius() {
    switch (getLinkSpeedLevel()) {
        case 1:  return getEscapeRadiusWalk();
        case 2:  return getEscapeRadiusRun();
        default: return getEscapeRadiusWalk();
    }
}

bool dAcOInsect_c::checkFrontRollCrash() {
    dAcPy_c *link = dAcPy_c::LINK;
    if (link != nullptr && link->checkFlags0x350(0x2000 /* FRONT_ROLL_CRASH, same bit as in TP */)) {
        f32 d = getRollCrashDistSq();
        return getSquareDistanceTo(link->mPosition) < d;
    }
    return false;
}

bool dAcOInsect_c::checkHit(cCcD_Obj &col) {
    if (mInvincibleTimer != 0) {
        mInvincibleTimer--;
        return false;
    }

    if (col.ChkTgHit() &&
        (col.ChkTgAtHitType(AT_TYPE_SWORD) || col.ChkTgAtHitType(AT_TYPE_PHYSICS) || col.ChkTgAtHitType(AT_TYPE_BOMB) ||
         col.ChkTgAtHitType(AT_TYPE_0x40) || col.ChkTgAtHitType(AT_TYPE_SLINGSHOT) ||
         col.ChkTgAtHitType(AT_TYPE_ARROW) || col.ChkTgAtHitType(AT_TYPE_CLAWSHOT) ||
         col.ChkTgAtHitType(AT_TYPE_0x800000) || col.ChkTgAtHitType(AT_TYPE_WHIP))) {
        mDeadCause = DEAD_CAUSE_HIT;
        return true;
    }

    return false;
}

bool dAcOInsect_c::checkCaught(cCcD_Obj &col) {
    if (col.ChkTgHit() && col.ChkTgAtHitType(AT_TYPE_BUGNET)) {
        return true;
    }
    return false;
}

bool dAcOInsect_c::resetScale() {
    mScale.set(1.0f, 1.0f, 1.0f);
    return true;
}

bool dAcOInsect_c::isHeadingToSpore() {
    if (mSporeRef.get() != 0 && mIsInSporeRange == 0) {
        return true;
    }

    return false;
}

bool dAcOInsect_c::moveOnSurface() {
    f32 speed = mSpeed;
    f32 absSpeed = fabsf(speed);
    if (cM::isLessThanZero(absSpeed)) {
        setSurfaceNormal(mSurfacePlane.GetN());
        return true;
    }
    if (absSpeed < 5.0f) {
        if (speed < 0.0f) {
            speed = -5.0f;
        } else {
            speed = 5.0f;
        }
    }

    mVec3_c start = mPosition;
    start += mUpDir;
    mVec3_c end = start + mForwardDir * mSpeed;
    int result = attachToSurface(start, end);
    mCheckLineStarts[0] = start;
    mCheckLineEnds[0] = end;
    mNumCheckLines = 1;
    if (result == ATTACH_OTHER_MATERIAL) {
        return false;
    }
    if (result == ATTACH_NO_SURFACE) {
        start = end;
        start += mUpDir;
        end -= mUpDir * 5.0f;
        result = attachToSurface(start, end);
        mCheckLineStarts[1] = start;
        mCheckLineEnds[1] = end;
        mNumCheckLines = 2;
        if (result == ATTACH_OTHER_MATERIAL) {
            return false;
        }
        if (result == ATTACH_NO_SURFACE) {
            start = end;
            end = end - mForwardDir * speed;
            result = attachToSurface(start, end);
            mCheckLineStarts[2] = start;
            mCheckLineEnds[2] = end;
            mNumCheckLines = 3;
            if (result == ATTACH_OTHER_MATERIAL) {
                return false;
            }
            if (result == ATTACH_NO_SURFACE) {
                return false;
            }
        }
    }
    return true;
}

void dAcOInsect_c::setSurfaceNormal(const mVec3_c &normal) {
    mMtx_c mtx;
    mVec3_c up = mVec3_c::Ey;

    mUpDir = normal;
    mtx.setAxisRotation(mUpDir, mRotation.y.radian_c());
    if (fabsf(mUpDir.dot(up)) > 0.99f) {
        mtx.multVecSR(mVec3_c::Ez, mForwardDir);
    } else {
        mtx.multVecSR(up, mForwardDir);
    }
    mSideDir = mUpDir.cross(mForwardDir);
    mForwardDir = mSideDir.cross(mUpDir);

    mBaseUpDir = normal;
    mtx.setAxisRotation(mBaseUpDir, mAng::s2r_c(0));
    if (fabsf(mBaseUpDir.dot(up)) > 0.99f) {
        mtx.multVecSR(mVec3_c::Ez, mBaseForwardDir);
    } else {
        mtx.multVecSR(up, mBaseForwardDir);
    }
    mBaseSideDir = mBaseUpDir.cross(mBaseForwardDir);
    mBaseForwardDir = mBaseSideDir.cross(mBaseUpDir);
}

int dAcOInsect_c::attachToSurface(const mVec3_c &point0, const mVec3_c &point1) {
    cM3dGPla pla;
    if (!dBgS_ObjLinChk::LineCross(&point0, &point1, this)) {
        return ATTACH_NO_SURFACE;
    }
    if (!dBgS_ObjLinChk::GetTriPla(&pla)) {
        return ATTACH_NO_SURFACE;
    }
    if (mMaterial != dBgS_ObjLinChk::GetMaterial()) {
        return ATTACH_OTHER_MATERIAL;
    }

    mPosition = dBgS_ObjLinChk::GetInstance().GetLinEnd();
    mSurfacePlane = pla;
    mSurfaceChanged = 1;
    setSurfaceNormal(pla.GetN());
    return ATTACH_SUCCESS;
}

// Picks the diagonal of the surface that leads back to the area the most
bool dAcOInsect_c::getReturnAngle(mAng &outAng) {
    mVec3_c dirs[4] = {
        mVec3_c(1.0f, 0.0f, 1.0f),
        mVec3_c(1.0f, 0.0f, -1.0f),
        mVec3_c(-1.0f, 0.0f, -1.0f),
        mVec3_c(-1.0f, 0.0f, 1.0f),
    };
    mVec3_c p;
    int best = -1;
    s16 angles[4];
    angles[0] = 0x2000;
    angles[1] = 0x6000;
    angles[2] = -0x6000;
    angles[3] = -0x2000;

    if (mIsOutOfAreaHeight != 0) {
        f32 bestDist = fabsf(mAreaCenter.y + 0.5f * mAreaHeight - mPosition.y);
        for (int i = 0; i < 4; i++) {
            p = dirs[i] * 20.0f;
            mSurfaceMtx.multVec(p, p);
            f32 dist = fabsf(mAreaCenter.y + 0.5f * mAreaHeight - p.y);
            if (bestDist > dist) {
                bestDist = dist;
                best = i;
            }
        }
    } else if (mIsOutOfAreaRadius != 0) {
        f32 bestDist = mAreaCenter.squareDistanceToXZ(mPosition);
        for (int i = 0; i < 4; i++) {
            p = dirs[i] * 20.0f;
            mSurfaceMtx.multVec(p, p);
            f32 dist = mAreaCenter.squareDistanceToXZ(p);
            if (bestDist > dist) {
                bestDist = dist;
                best = i;
            }
        }
    }

    if (best >= 0) {
        outAng = angles[best];
        mReturnDir = dirs[best];
        return true;
    }
    return false;
}

void dAcOInsect_c::searchSpore() {
    if (mSporeRef.get() != nullptr) {
        return;
    }
    if (mSporeSearchTimer > 0) {
        mSporeSearchTimer--;
        return;
    }
    mSporeSearchTimer = 30;

    fLiNdBa_c *node = dAcOSpore_c::getListHead();
    if (node == nullptr) {
        resetArea();
        return;
    }

    mVec3_c start(mPosition.x, 50.0f + mPosition.y, mPosition.z);
    f32 maxDistSq = 2250000.0f;
    f32 maxHeight = 500.0f;
    for (; node != nullptr; node = node->getNext()) {
        dAcOSpore_c *spore = static_cast<dAcOSpore_c *>(node->p_owner);
        if (spore != nullptr && spore->isGlitteringSpore()) {
            mVec3_c &sporePos = spore->mPosition;
            if (sporePos.squareDistanceToXZ(mPosition) < maxDistSq &&
                fabsf(spore->mPosition.y - mHomePos.y) < maxHeight) {
                if (!dBgS_ObjLinChk::LineCross(&start, &sporePos, this) || !dBgS_ObjLinChk::ChkWall()) {
                    mSporeRef.link(spore);
                    break;
                }
            }
        }
    }

    dAcOSpore_c *spore = static_cast<dAcOSpore_c *>(mSporeRef.get());
    if (spore == nullptr) {
        resetArea();
        return;
    }
    mAreaCenter = spore->mPosition;
    mAreaRadius = spore->getRadius();
    mIsAttracted = 1;
    mIsInSporeRange = 0;
}

void dAcOInsect_c::resetArea() {
    mAreaCenter = mHomePos;
    mAreaRadius = mHomeRadius;
    mIsAttracted = 0;
}
