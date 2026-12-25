#ifndef GALE01_0679B0
#define GALE01_0679B0

#include <Runtime/platform.h>

#include <sysdolphin/baselib/forward.h>

#include <placeholder.h>

#include <dolphin/mtx.h>
#include <melee/ft/ftcpuattack.h>
#include <melee/ft/inlines.h> // IWYU pragma: export
#include <melee/ft/types.h>
#include <melee/sfx/crowdsfx.h>
#include <sysdolphin/baselib/objalloc.h>

/**
 * @todo #Fighter_804D64FC..#Fighter_804D6550 are initialized to 0 in
 *       #Fighter_LoadCommonData, probably all pointers
 */
extern struct Fighter_804D64FC_t {
    /// +00 CPU scripts indexed by #ftCo_800B4880 (0x00-0x3D).
    /// Entry 0 is null.
    CpuCmdScript* cmdscripts DAT_COUNT(0x3E);
    ftCo_AttackList* x4 DAT_COUNT(
        Ft_Kind_Max - 1); ///< +04 ground attack tables (per character)
    ftCo_AttackList* x8
        DAT_COUNT(Ft_Kind_Max - 1); ///< +08 air attack tables (per character)
    ftCo_AttackList* xC DAT_COUNT(Ft_Kind_Max -
                                  1); ///< +0C ranged/projectile attack tables
    ftCo_AttackList* x10 DAT_COUNT(
        Ft_Kind_Max - 1); ///< +10 smash attack tables (per character)
    ftCo_AttackList* x14 DAT_COUNT(
        Ft_Kind_Max - 1); ///< +14 special action tables (per character)
    ftCo_AttackList* x18 DAT_COUNT(
        Ft_Kind_Max - 1); ///< +18 weapon attack tables (per character)
    ftCo_AttackList* x1C
        DAT_COUNT(Ft_Kind_Max - 1); ///< +1C edge guard tables (per character)
    float* x20 DAT_COUNT(Ft_Kind_Max -
                         1); ///< +20 distance thresholds (per character)
    float* x24 DAT_COUNT(6); ///< +24 weapon reach bonus, by item kind
}* Fighter_804D64FC;

struct plAllocInfo;

/* 0679B0 */ void Fighter_800679B0(void);
/* 067A84 */ void Fighter_FirstInitialize_80067A84(void);
/* 067ABC */ void Fighter_LoadCommonData(void);
/* 067BB4 */ void Fighter_UpdateModelScale(Fighter_GObj* gobj);
/* 067C98 */ void Fighter_UnkInitReset_80067C98(Fighter*);
/* 068354 */ void Fighter_Spawn(Fighter_GObj* gobj);
/* 0686E4 */ void Fighter_UnkUpdateCostumeJoint_800686E4(Fighter_GObj* gobj);
/* 06876C */ void Fighter_UnkUpdateVecFromBones_8006876C(Fighter* fp);
/* 068854 */ void Fighter_ResetInputData_80068854(Fighter_GObj* gobj);
/* 068914 */ void Fighter_UnkInitLoad_80068914(Fighter_GObj* gobj,
                                               struct plAllocInfo* argdata);
/* 068E40 */ u32 Fighter_NewSpawn_80068E40(void);
/* 068E64 */ void Fighter_80068E64(Fighter_GObj* gobj);
/* 068E98 */ Fighter_GObj* Fighter_Create(struct plAllocInfo* input);
/* 0693AC */ void Fighter_ChangeMotionState(Fighter_GObj* gobj,
                                            FtMotionId msid, MotionFlags flags,
                                            f32 anim_start, f32 anim_speed,
                                            f32 anim_blend,
                                            Fighter_GObj* arg3);
/* 06A1BC */ void Fighter_procHitlag(Fighter_GObj* gobj);
/* 06A360 */ void Fighter_procAnim(Fighter_GObj* gobj);
/* 06ABA0 */ void Fighter_procCpu(Fighter_GObj* gobj);
/* 06ABEC */ void Fighter_UnkIncrementCounters_8006ABEC(Fighter_GObj* gobj);
/* 06AD10 */ void Fighter_procInput(Fighter_GObj* gobj);
/* 06B82C */ void Fighter_procUpdate(Fighter_GObj* gobj);
/* 06C0F0 */ void Fighter_UnkApplyTransformation_8006C0F0(Fighter_GObj* gobj);
/* 06C27C */ void Fighter_procMap(Fighter_GObj* gobj);
/* 06C5F4 */ void Fighter_procIK(Fighter_GObj* gobj);
/* 06C624 */ void Fighter_procAccessory(Fighter_GObj* gobj);
/* 06C80C */ void Fighter_procCollPos(Fighter_GObj* gobj);
/* 06CA5C */ void Fighter_procGrabColl(Fighter_GObj* gobj);
/* 06CB94 */ void Fighter_procAttackColl(Fighter_GObj* gobj);
/* 06CC30 */ void Fighter_UnkTakeDamage_8006CC30(Fighter* fp,
                                                 float damage_amount);
/* 06CC7C */ void Fighter_TakeDamage_8006CC7C(Fighter*, float);
/* 06CDA4 */ void Fighter_8006CDA4(Fighter* fp, s32 arg1);
/* 06CF5C */ void Fighter_8006CF5C(Fighter* fp, s32 arg1);
/* 06CFBC */ void Fighter_UnkSetFlag_8006CFBC(Fighter_GObj* gobj);
/* 06CFE0 */ void Fighter_8006CFE0(Fighter_GObj* gobj);
/* 06D044 */ void Fighter_UnkRecursiveFunc_8006D044(Fighter_GObj* gobj);
/* 06D10C */ void Fighter_8006D10C(Fighter_GObj* gobj);
/* 06D1EC */ void Fighter_procCollResolve(Fighter_GObj* gobj);
/* 06D9AC */ void Fighter_procDynamics(Fighter_GObj* gobj);
/* 06D9EC */ void Fighter_procCamera(Fighter_GObj* gobj);
/* 06DA4C */ void Fighter_procPlayer(Fighter_GObj* gobj);
/* 06DABC */ void Fighter_Unload_8006DABC(void* user_data);
/* 458FD0 */ extern HSD_ObjAllocData fighter_alloc_data;
/* 458FFC */ extern HSD_ObjAllocData fighter_dat_attrs_alloc_data;
/* 459028 */ extern HSD_ObjAllocData fighter_parts_alloc_data;
/* 459054 */ extern HSD_ObjAllocData fighter_dobj_list_alloc_data;
/* 459080 */ extern HSD_ObjAllocData fighter_x2040_alloc_data;
/* 4590AC */ extern HSD_ObjAllocData fighter_x59C_alloc_data;
/* 4D6504 */ extern HSD_Joint* Fighter_804D6504;
/* 4D6508 */ extern u8* Fighter_804D6508;
/* 4D650C */ extern u8* Fighter_804D650C;
/* 4D6510 */ extern UNK_T Fighter_804D6510;
/* 4D6514 */ extern HSD_Joint*
    Fighter_804D6514; ///< trophy platform model when characters spawn

/* 4D6518 */ extern struct Fighter_804D6518_t {
    f32 x0; ///< gravity mult
    f32 x4; ///< weight mult
}* Fighter_804D6518;

/* 4D651C */ extern struct Fighter_804D651C_t {
    f32 x0;
    f32 x4;          ///< jump y impulse fullhop
    f32 x8;          ///< jump y impulse shorthop
    f32 xC;          ///< gravity
    f32 x10;         ///< fall speed
    f32 x14;         ///< fast fall speed
    f32 x18;         ///< weight
    f32 x1C;         ///< ledge jump y impulse
    f32 x20;         ///< wall jump y impulse
}* Fighter_804D651C; ///< metal modifiers - used in 0x800d105c

/* 4D6520 */ extern struct Fighter_804D6520_t {
    f32 x0;          ///< walk speed scale
    f32 x4;          ///< dash accel a
    f32 x8;          ///< dash accel b
    f32 xC;          ///< dash max speed
    f32 x10;         ///< jump x impulse
    f32 x14;         ///< jump y impulse fullhop
    f32 x18;         ///< jump y impulse shorthop
    f32 x1C;         ///< jump x max speed
    f32 x20;         ///< gravity
    f32 x24;         ///< fall speed
    f32 x28;         ///< fast fall speed
    f32 x2C;         ///< ledge jump x impulse
    f32 x30;         ///< ledge jump y impulse
    f32 x34;         ///< wall jump x impulse
    f32 x38;         ///< wall jump y impulse
}* Fighter_804D6520; ///< bunnyhood modifiers - used in 0x800d105c

/* 4D6524 */ extern struct Fighter_804D6524_t {
    /// @warning not all comments not confirmed - from altimors ghidra db
    float x0;        ///< knockback recieved mult
    float x4;        ///< damage dealt mult
    float x8;        ///<
    float xC;        ///<
    float x10;       ///< walk anim scale
    float x14;       ///< walk middle speed
    float x18;       ///< walk fast speed mult
    float x1C;       ///< dash max speed
    float x20;       ///<
    float x24;       ///< jump squat mult
    float x28;       ///< jump y impulse fullhop mult
    float x2C;       ///< jump y impulse shorthop mult
    float x30;       ///< gravity mult
    float x34;       ///< fall speed mult
    float x38;       ///< air accel a mult
    float x3C;       ///< air accel b mult
    float x40;       ///< air speed mult
    float x44;       ///< fast fall speed mult
    float x48;       ///< weight mult
    float x4C;       ///< shield break y vel mult
    float x50;       ///<
    float x54;       ///<
    float x58;       ///<
    float x5C;       ///<
    float x60;       ///<
    float x64;       ///<
    float x68;       ///<
    float x6C;       ///< empty land lag mult
    float x70;       ///< nair land lag mult
    float x74;       ///< fair land lag mult
    float x78;       ///< bair land lag mult
    float x7C;       ///< uair land lag mult
    float x80;       ///< dair land lag mult
    float x84;       ///<
    float x88;       ///<
    float x8C;       ///<
    float x90;       ///<
    float x94;       ///< cmsubject offset mult
    float x98;       ///<
}* Fighter_804D6524; ///< fighter scale modifiers - used in 0x800d105c
/* 4D6528 */ extern struct Fighter_ShakeTable_t {
    Vec2* x0;
    int x4;
}* Fighter_SmashChargeShakeTable; ///< smash-charge shake table

/// Grab-mash shake table
/* 4D652C */ extern struct Fighter_ShakeTable_t* Fighter_GrabMashShake;

/* 4D6530 */ extern struct ftDamageShifts* Fighter_804D6530;
/* 4D6534 */ extern UNK_T Fighter_804D6534;
/* 4D6538 */ extern struct Fighter_804D653C_t* Fighter_804D6538;
/* 4D653C */ extern struct Fighter_804D653C_t* Fighter_804D653C;

typedef struct Fighter_804D6540_x0_t {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
} Fighter_804D6540_x0_t;
/// Item throw parameters, one per item throw motion state.
typedef struct ftCo_ItemThrowAttrs {
    float velocity_mul;
    float angle;
    float x8;
} ftCo_ItemThrowAttrs;

typedef struct Fighter_804D6540_t {
    Fighter_804D6540_x0_t* x0;
    int x4;
} Fighter_804D6540_t;
extern Fighter_804D6540_t** Fighter_804D6540;
/* 4D6544 */ extern FighterPartsTable** ftPartsTable;
/* 4D6548 */ extern float* Fighter_804D6548;
/* 4D654C */ extern float (*Fighter_804D654C)[5];
/* 4D6550 */ extern ftCo_ItemThrowAttrs* Fighter_804D6550;
/* 4D6554 */ extern ftCommonData* p_ftCommonData;

/// The @c ftLoadCommonData root of @c PlCo.dat: the tables every fighter
/// shares, copied into the globals of the same types.
/// Model shifts while taking damage, one list per ground state.
struct ftDamageShifts {
    /* +0 */ Vec2* shifts DAT_COUNT(count);
    /* +4 */ int count;
};

struct ftLoadCommonData {
    /* +00 */ ftCommonData* common;
    /* +04 */ ftCo_ItemThrowAttrs* item_throw;
    /// One row per swing type (#fn_800CCEC4)
    /* +08 */ float (*x8)[5] DAT_COUNT(6);
    /// Staling, one per entry of the stale move queue (#ft_80089118)
    /* +0C */ float* xC DAT_COUNT(9);
    /* +10 */ FighterPartsTable** parts_table DAT_COUNT(Ft_Kind_Max + 1);
    /* +14 */ struct Fighter_804D6540_t** x14 DAT_COUNT(Ft_Kind_Max + 1);
    /// Color animations for IDs below #FtColAnim_SpycloakStart.
    /* +18 */ struct Fighter_804D653C_t*
        x18 DAT_COUNT(FtColAnim_SpycloakStart);
    /// Spycloak animations, IDs 0x7B through 0x80 (#ft_800C0098).
    /* +1C */ struct Fighter_804D653C_t* x1C DAT_COUNT(6);
    /* +20 */ struct ftLoadCommonData_x20 {
        HSD_Joint* joint;
        HSD_AnimJoint* anim_joint;
    }* x20;
    /// By #Fighter::dmg's @c x18F8
    /* +24 */ struct ftDamageShifts* x24 DAT_COUNT(3);
    /* +28 */ struct Fighter_ShakeTable_t* grab_mash_shake;
    /* +2C */ struct Fighter_ShakeTable_t* smash_charge_shake;
    /* +30 */ struct Fighter_804D6524_t* x30;
    /* +34 */ struct Fighter_804D6520_t* x34;
    /* +38 */ struct Fighter_804D651C_t* x38;
    /* +3C */ struct Fighter_804D6518_t* x3C;
    /* +40 */ HSD_Joint* x40;
    /* +44 */ UNK_T x44;
    /* +48 */ u8* x48;
    /* +4C */ u8* x4C;
    /* +50 */ HSD_Joint* x50;
    /* +54 */ CrowdConfig* crowd_config;
    /* +58 */ struct Fighter_804D64FC_t* x58;
};
ASSERT_SIZE(struct ftLoadCommonData, 0x5C);

#endif
