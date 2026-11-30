#ifndef D_A_B_GIRAHIMU2_H
#define D_A_B_GIRAHIMU2_H

#include "common.h"
#include "d/a/b/d_a_b_girahimu_base.h"
#include "d/a/d_a_base.h"
#include "m/m3d/m_fanm.h"
#include "s/s_State.hpp"

class dAcObjGirahimuKnife_c;

class dAcGirahimu2_c : public dAcGirahimuBase_c {
public:
    dAcGirahimu2_c() : field_0x221E(false) {}
    virtual ~dAcGirahimu2_c() {}

    enum {
        /** Size of mKnives. Volleys use it as 3 rows of KNIFE_VOLLEY_SIZE. */
        KNIFE_COUNT = 15,
        KNIFE_VOLLEY_SIZE = 5,
    };

    /**
     * Bits for mKnifeLineMask: the lines the knives spinning around Ghirahim's hand are placed on.
     * Named after the matching dAcObjGirahimuKnife_c::Pattern_e.
     */
    enum KnifeLine_e {
        KNIFE_LINE_R_L = 0x1,   // Horizontal
        KNIFE_LINE_RU_LD = 0x2, // Diagonal
        KNIFE_LINE_RD_LU = 0x4, // Diagonal
        KNIFE_LINE_U_D = 0x8,   // Vertical
    };

    /** Values for mKnifeVolleyState: the last knife arrangement that was summoned. */
    enum KnifeFormation_e {
        // First half (no swords): knives spin around the hand, see spawnSpinKnives
        KNIFE_FORMATION_HORIZONTAL = 0,
        KNIFE_FORMATION_DIAGONAL = 1,
        KNIFE_FORMATION_VERTICAL = 2,
        // Second half (two swords), see executeState_CreateKnife
        KNIFE_FORMATION_VOLLEY = 2,   // 3 rows of 5 fired one row at a time (spawnKnifeVolley)
        KNIFE_FORMATION_SURROUND = 3, // 15 knives circling the player (spawnKnifeSurrond)
    };

    virtual int doDelete() override;
    virtual bool createHeap() override;
    virtual int actorCreate() override;
    virtual int actorExecute() override;

    STATE_VIRTUAL_OVERRIDE_FUNC_DECLARE(dAcGirahimu2_c, dAcGirahimuBase_c, Walk);
    STATE_VIRTUAL_OVERRIDE_FUNC_DECLARE(dAcGirahimu2_c, dAcGirahimuBase_c, Catch);
    STATE_VIRTUAL_OVERRIDE_FUNC_DECLARE(dAcGirahimu2_c, dAcGirahimuBase_c, CatchDamage);
    STATE_VIRTUAL_OVERRIDE_FUNC_DECLARE(dAcGirahimu2_c, dAcGirahimuBase_c, Counter);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, G_SwordDamage); // Non virtual override?? (still virtual)

    STATE_FUNC_DECLARE(dAcGirahimu2_c, CreateSpinKnife);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, WaitKnifeAttack);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, KnifeAttack);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, KnifePreAttack);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, G_SwordDemo);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, G_SwordWait);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, G_SwordPiyori);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, Death);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, DeathMiniGame);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, UpWarp);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, UpAttack);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, CreateKnife);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, ComeOn);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, ComeOnGuard);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, GuardJustCounter);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, TwoSwordAttack);
    STATE_FUNC_DECLARE(dAcGirahimu2_c, HitAction);

    STATE_MGR_DEFINE_UTIL_ISSTATE(dAcGirahimu2_c);
    using dAcGirahimuBase_c::isState;

    virtual void updateCommon() override;
    virtual void configurePoseShield() override;
    virtual void setSwordPoseAnm() override;
    virtual void vanishKnives() override;
    virtual void loadMainResFile() override;
    virtual void setStateIdleAttack() override;
    virtual void changeStateAfterFrontWarp() override;
    virtual bool checkCreateKnife() override;
    virtual void changeStateEscape() override;
    virtual bool isNearHalfHealth() override;
    virtual void changeStateNext() override;
    virtual void setBackAttackPose() override {
        setAnm("PoseLR", ANM_PoseLR, nullptr, m3d::PLAY_MODE_4, 5.0f, 1.0f);
    }
    virtual void correctPoseHip() override;
    virtual void changeStateGetPlayerSword() override;
    virtual void setWalkAnm() override;
    /** COLLISION_MODE_SWORD_ATTACK handler, two sword version of checkCollisionSwordAttack */
    virtual void checkCollisionDualSwordAttack();

    void spawnKnifeVolley(int idxStart, int idxEnd);
    void spawnKnifeSurrond(bool bVertical);
    /** COLLISION_MODE_TWO_SWORD_ATTACK handler */
    void checkCollisionTwoSwordAttack();
    /** COLLISION_MODE_EVADE handler: only reflected knives deal damage */
    void checkCollisionEvade();
    /** Checks the player's cut direction against mKnifeLineMask */
    bool isCutAlongKnifeLine(s32 cutDir);
    /** Picks the next attack from G_SwordWait. Returns true if the state changed */
    bool determineNextMove();
    /** COLLISION_MODE_SWORD_GUARD handler: blocks up to two slashes, then counters or gets hit */
    void checkCollisionSwordGuard();
    /** Makes the body block slashes (not stabs) until two hits have been guarded */
    void configureGuardBodyShield();
    /** Raises a free arm to guard against the cut direction. False if an arm already covers it */
    bool setGuardArmPose(s32 cutDir);
    bool isRightArmPose();
    bool isLeftArmPose();
    /** Runs after the state: applies the vulnerability implied by mCollisionMode */
    void applyCollisionModePost();
    /** Runs before the state: dispatches to the handler for mCollisionMode */
    void checkCollisionByMode();
    /** Summons the 2 (or 4 when mSpinKnifePhase is 1) knives that spin around the hand */
    void spawnSpinKnives();

private:
    /* 0x220C */ u8 mSpinKnifePhase;  // 0: health > 50, 2 spinning knives. 1: 4 spinning knives
    /* 0x2210 */ s32 mKnifeLineMask; // KnifeLine_e bits
    /* 0x2214 */ s32 mKnifeVolleyState; // KnifeFormation_e
    /* 0x2218 */ s32 mKnifeVolleyIdx; // First mKnives index of the next row to fire
    /* 0x221C */ u8 mConsecutiveSwordHitCount;
    /* 0x221D */ bool mbPoseFreeRequest;
    /* 0x221E */ bool field_0x221E; // Set, Never used
    /* 0x2220 */ s16 field_0x2220;  // Set, Never used
    /* 0x2222 */ s16 field_0x2222;  // Timer, Unused
    /* 0x2224 */ dAcRef_c<dAcObjGirahimuKnife_c> mKnives[KNIFE_COUNT];
};

#endif
