#ifndef D_A_OBJ_GROUND_COVER_H
#define D_A_OBJ_GROUND_COVER_H

#include "d/a/obj/d_a_obj_base.h"
#include "s/s_State.hpp"

class dAcOgroundCover_c : public dAcObjBase_c {
public:
    dAcOgroundCover_c();
    virtual ~dAcOgroundCover_c();

    static dAcOgroundCover_c *GetInstance();

    STATE_FUNC_DECLARE(dAcOgroundCover_c, Wait);
    STATE_FUNC_DECLARE(dAcOgroundCover_c, Wait2);
    STATE_FUNC_DECLARE(dAcOgroundCover_c, AppearWait);
    STATE_FUNC_DECLARE(dAcOgroundCover_c, AppearOpen);
    STATE_FUNC_DECLARE(dAcOgroundCover_c, AppearClose);
    STATE_FUNC_DECLARE(dAcOgroundCover_c, Fight);
    STATE_FUNC_DECLARE(dAcOgroundCover_c, Sealed);

private:
    /* 0x330 */ u8 _0x330[0x3A4 - 0x330];
    /* 0x3A4 */ STATE_MGR_DECLARE(dAcOgroundCover_c);
    /* 0x3E0 */ u8 _0x3E0[0x681 - 0x3E0];

public:
    /* 0x681 */ u8 field_0x681;
    /* 0x682 */ u8 field_0x682;
    /* 0x683 */ u8 _0x683;
    /* 0x684 */ u8 field_0x684;
    /* 0x685 */ u8 field_0x685;
    /* 0x686 */ u8 field_0x686; // set by B_BIGBOSS when the fight starts
    /* 0x687 */ u8 _0x687;
};

#endif
