#ifndef D_A_INSECT_H
#define D_A_INSECT_H

#include "d/a/d_a_base.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/col/bg/d_bg_w_base.h"
#include "d/col/c/c_cc_d.h"
#include "d/col/c/c_m3d_g_pla.h"
#include "m/m_mtx.h"
#include "m/m_vec.h"

class dAcOInsect_c : public dAcObjBase_c {
public:
    dAcOInsect_c() {}
    virtual ~dAcOInsect_c() {}

    /* 0x80 */ virtual f32 getEscapeRadius();
    /* 0x84 */ virtual f32 getEscapeRadiusWalk() {
        return 0.0f;
    }
    /* 0x88 */ virtual f32 getEscapeRadiusRun() {
        return 0.0f;
    }
    /* 0x8C */ virtual f32 getBugNetRadius() {
        return 0.0f;
    }
    /* 0x90 */ virtual f32 getAttentionDist() {
        return 0.0f;
    }
    /* 0x94 */ virtual f32 getRollCrashDistSq() {
        return 0.0f;
    }
    /* 0x98 */ virtual bool shouldAddAttentionTarget() {
        return isLinkUsingBugNet();
    }
    /* 0x9C */ virtual void addAttentionTarget();
    /* 0xA0 */ virtual void preAttention();
    /* 0xA4 */ virtual s32 shouldDrawShadow() {
        return 0;
    }
    /* 0xA8 */ virtual bool checkTrampled() {
        return isTrampledByLink();
    }
    /* 0xAC */ virtual void dAcOInsect_0xAC() {}
    /* 0xB0 */ virtual bool checkCaught(cCcD_Obj &col);

protected:
    enum DeadCause_e {
        DEAD_CAUSE_HIT,
        DEAD_CAUSE_TRAMPLED, // Link walked or rolled over it
    };
    enum EscapeCause_e {
        ESCAPE_CAUSE_NONE,
        ESCAPE_CAUSE_LINK,
        ESCAPE_CAUSE_BUG_NET,
    };
    enum AttachResult_e {
        ATTACH_SUCCESS,
        ATTACH_NO_SURFACE,
        ATTACH_OTHER_MATERIAL,
    };

    void disappear();
    void checkBgDeath(dBgS_Acch &acch);
    bool checkHit(cCcD_Obj &col);
    bool checkPlayerRadius(f32 radius);
    bool checkPlayerElevationDiff(f32 distance);
    void updateBugNetSwing();
    bool checkEscape();
    bool isTrampledByLink();
    bool checkFrontRollCrash();
    s32 getLinkSpeedLevel();
    static bool isLinkUsingBugNet();
    bool resetScale();
    bool isHeadingToSpore();
    bool moveOnSurface();
    void setSurfaceNormal(const mVec3_c &);
    int attachToSurface(const mVec3_c &, const mVec3_c &);
    void searchSpore();
    void resetArea();
    bool getReturnAngle(mAng &outAng);

    static f32 square(f32 v) {
        return v * v;
    }

protected:
    /* 0x330 */ s32 mBugNetSwingTime; // In frames
    /* 0x334 */ u8 mIsBugNetSwinging;
    /* 0x335 */ u8 mWasBugNetSwinging;
    /* 0x338 */ u32 mEscapeCause; // See EscapeCause_e
    /* 0x33C */ mVec3_c mAreaCenter;
    /* 0x348 */ mVec3_c mHomePos;
    /* 0x354 */ f32 mAreaRadius;
    /* 0x358 */ f32 mHomeRadius;
    /* 0x35C */ f32 mAreaHeight;
    /* 0x360 */ mVec3_c mUpDir;
    /* 0x36C */ mVec3_c mForwardDir;
    /* 0x378 */ mVec3_c mSideDir;
    /* 0x384 */ mVec3_c mBaseUpDir;
    /* 0x390 */ mVec3_c mBaseForwardDir;
    /* 0x39C */ mVec3_c mBaseSideDir;
    /* 0x3A8 */ cM3dGPla mSurfacePlane;
    /* 0x3B8 */ int mMaterial;
    /* 0x3BC */ u8 mSurfaceChanged;
    /* 0x3BD */ u8 mIsOutOfArea;
    /* 0x3BE */ u8 mIsOutOfAreaRadius;
    /* 0x3BF */ u8 mIsOutOfAreaHeight;
    /* 0x3C0 */ mMtx_c mSurfaceMtx;
    /* 0x3F0 */ f32 mGroundH;
    /* 0x3F4 */ u8 mInvincibleTimer;
    /* 0x3F8 */ s32 mDeadCause; // See DeadCause_e
    /* 0x3FC */ dAcRef_c<dAcBase_c> mSporeRef;
    /* 0x408 */ s32 mSporeSearchTimer;
    /* 0x40C */ u8 mIsAttracted;
    /* 0x40D */ u8 mIsInSporeRange;
    /* 0x410 */ mVec3_c mCheckLineStarts[3];
    /* 0x434 */ mVec3_c mCheckLineEnds[3];
    /* 0x458 */ s32 mNumCheckLines;
    /* 0x45C */ mVec3_c mReturnDir;
};

#endif
