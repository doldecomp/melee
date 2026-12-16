#include "ftmaterial.h"

#include <stddef.h>

#include "fighter.h"
#include "forward.h"
#include "ft_0C8C.h"
#include "ftCo_800C7CA0.h"
#include "ftdevice.h"
#include "kinds/ftCommon/ftCo_09F4.h"
#include "types.h"
#include <melee/lb/lb_00B0.h>
#include <melee/lb/lbrefract.h>
#include <sysdolphin/baselib/class.h>
#include <sysdolphin/baselib/debug.h>
#include <sysdolphin/baselib/gobj.h>
#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/mobj.h>
#include <sysdolphin/baselib/state.h>
#include <sysdolphin/baselib/tev.h>
#include <sysdolphin/baselib/tobj.h>

typedef char
    ft_tev_off[(offsetof(struct ft_MObjInfo, tevdesc_tmpl) == 0x50) ? 1 : -1];
typedef char
    ft_texp_off[(offsetof(struct ft_MObjInfo, texp_tmpl) == 0xC4) ? 1 : -1];

struct ft_MObjInfo ftMObj = {
    { ftMaterial_800BF260 },
    {
        NULL,
        TEVCONF_MODE,
        GX_TEVSTAGE0,
        GX_TEXCOORD_NULL,
        GX_TEXCOORD_NULL,
        GX_COLOR_NULL,
        { {
            GX_TEV_ADD,
            GX_CC_CPREV,
            GX_CC_ZERO,
            GX_CC_ZERO,
            GX_CC_ZERO,
            GX_CS_SCALE_1,
            GX_TB_ZERO,
            GX_ENABLE,
            GX_TEVPREV,
            GX_TEV_ADD,
            GX_CA_ZERO,
            GX_CA_ZERO,
            GX_CA_ZERO,
            GX_CA_APREV,
            GX_CS_SCALE_1,
            GX_TB_ZERO,
            GX_DISABLE,
            GX_TEVPREV,
            GX_TC_LINEAR,
            GX_TEV_SWAP0,
            GX_TEV_SWAP0,
            GX_TEV_KCSEL_1,
            GX_TEV_KASEL_1,
        } },
    },
    {
        HSD_TE_CNST,
        NULL,
        NULL,
        HSD_TE_RGB,
        HSD_TE_U8,
        0xFF,
        0xFF,
        0,
        0,
    },
};

void ftMaterial_800BF260(void)
{
    hsdInitClassInfo(&ftMObj.parent.parent, &hsdMObj.parent,
                     "sysdolphin_base_library", "ft_mobj",
                     sizeof(HSD_MObjInfo), sizeof(HSD_MObj));
    ftMObj.parent.setup = (HSD_MObjSetupFunc) (Event) ftMaterial_800BF2B8;
}

void ftMaterial_800BF2B8(HSD_MObj* mobj, u32 rendermode, u32 unused)
{
    Fighter* fp;
    HSD_TObj* tobj;
    HSD_TExp texp;
    HSD_PEDesc pe;
    HSD_TObj** cur_tobj;
    HSD_TExp* texp1;
    HSD_PEDesc* pe_p;

    fp = GET_FIGHTER(HSD_GObj_804D7814);

    if (fp->x2226_b5) {
        lbRefract_80022998(mobj, rendermode,
                           fp->smash_attrs.x2134_vibrateFrame);
        return;
    }

    if (!fp->x2223_b2 && (!fp->x2228_b0 || !fp->x2224_b0)) {
        if (fp->is_metal) {
            mobj = ft_804D6580;
        } else if (fp->x2227_b3) {
            mobj = ft_804D6588;
        }
    }

    HSD_StateInitTev();

    {
        rendermode = mobj->rendermode;
        HSD_SetMaterialColor(mobj->mat->ambient, mobj->mat->diffuse,
                             mobj->mat->specular, mobj->mat->alpha);
        if (rendermode & RENDER_SPECULAR) {
            HSD_SetMaterialShininess(mobj->mat->shininess);
        }
        {
            cur_tobj = NULL;
            {
                tobj = mobj->tobj;
                if (rendermode & RENDER_SHADOW && tobj_shadows != NULL) {
                    cur_tobj = &tobj;
                    while (*cur_tobj != NULL) {
                        cur_tobj = &(*cur_tobj)->next;
                    }
                    *cur_tobj = tobj_shadows;
                }
                if ((rendermode & RENDER_TOON) && tobj_toon != NULL &&
                    tobj_toon->imagedesc != NULL)
                {
                    tobj_toon->next = tobj;
                    tobj = tobj_toon;
                }
                HSD_TObjSetup(tobj);
                HSD_TObjSetupTextureCoordGen(tobj);
                HSD_MOBJ_METHOD(mobj)->setup_tev(mobj, tobj, rendermode);
            }
            if (fp->x61D != 0xFF) {
                rendermode |= RENDER_NO_ZUPDATE | RENDER_XLU;
            }
            {
                HSD_TExp* new_texp =
                    ftMaterial_800BF534(fp, mobj, &texp, rendermode);
                texp1 = new_texp;
                ftMaterial_800BF6BC(fp, mobj, texp1);
                if (fp->x2223_b2 && !fp->x2223_b3) {
                    rendermode |= RENDER_NO_ZUPDATE;
                }
                {
                    if (fp->x2223_b3 && fp->x61D == 0xFF) {
                        pe.flags = (1 << 3) | (1 << 4) | (1 << 5);
                        pe.dst_alpha = 0;
                        pe.type = 0;
                        pe.src_factor = 4;
                        pe_p = &pe;
                        pe.dst_factor = 5;
                        pe.logic_op = 15;
                        pe.z_comp = 3;
                        pe.alpha_comp0 = 7;
                        pe.ref0 = 0;
                        pe.alpha_op = 0;
                        pe.alpha_comp1 = 7;
                        pe.ref1 = 0;
                    } else {
                        pe_p = mobj->pe;
                    }
                    HSD_SetupRenderModeWithCustomPE(rendermode, pe_p);
                }
                if (texp1 == NULL) {
                    ftCo_8009F75C(fp, true);
                }
            }
            if (cur_tobj != NULL) {
                *cur_tobj = NULL;
            }
        }
    }
}

HSD_TExp* ftMaterial_800BF534(Fighter* fp, HSD_MObj* mobj, HSD_TExp* texp,
                              u32 rendermode)
{
    HSD_TevDesc sp_tevdesc;
    s32 reg;
    bool chk;
    struct ft_MObjInfo* info = &ftMObj;
    ColorOverlay* overlay = ftCo_800C0658(fp);

    if (overlay->x7C_flag2 && overlay->x7C_light_enable) {
        if (!(rendermode & RENDER_XLU) && !fp->x2223_b2) {
            texp->cnst = info->texp_tmpl;
            chk = lbGetFreeColorRegister(0, mobj, NULL);
            reg = chk;
            if (reg == -1) {
                HSD_ASSERTREPORT(240, 0, "can't find free color register!\n");
            }
            texp->cnst.reg = (u8) reg;
            texp->cnst.val = &overlay->x50_light_color;
            HSD_TExpSetReg(texp);

            sp_tevdesc = info->tevdesc_tmpl;
            sp_tevdesc.stage = HSD_StateAssignTev();
            sp_tevdesc.color = 2;
            sp_tevdesc.u.tevconf.clr_a = GX_CC_ZERO;
            sp_tevdesc.u.tevconf.clr_b = lb_8000CC8C(reg);
            sp_tevdesc.u.tevconf.clr_c = GX_CC_RASA;
            chk = false;
            sp_tevdesc.u.tevconf.clr_d = GX_CC_CPREV;
            if (reg < 4) {
                chk = true;
            }
            if (chk) {
                sp_tevdesc.u.tevconf.kcsel = lb_8000CCA4(reg);
            }
            HSD_SetupTevStage(&sp_tevdesc);
            return texp;
        }
        ftCo_8009F75C(fp, false);
    }
    return NULL;
}

void ftMaterial_800BF6BC(Fighter* fp, HSD_MObj* mobj, HSD_TExp* texp)
{
    GXColor sp168;
    u8 _padA[84];
    HSD_TECnst sp_cnst1;
    u8 _padB[84];
    HSD_TECnst sp_cnst2;
    HSD_TevDesc sp_tevdesc;
    GXColor color;

    s32 chk1;
    s32 var_r0;
    s32 reg1;
    s32 reg2;
    s32 var_r3;
    ColorOverlay* overlay;
    s32 var_r5;
    struct ft_MObjInfo* info = &ftMObj;

    if (!fp->x2223_b3) {
        overlay = ftCo_800C0658(fp);
        chk1 = 0;
        var_r5 = fp->sub_color;
        if (fp->x2228_b0 && fp->x2224_b0) {
            if (fp->is_metal) {
                var_r5 = 4;
            } else if (fp->x2227_b3) {
                var_r5 = 5;
            }
        }
        if (fp->x2223_b2) {
            chk1 = 1;
            sp168 = fp->x610_color_rgba[1];
        } else if (var_r5 != 0) {
            if (overlay->x7C_color_enable) {
                u32 temp_alpha;
                s32 inv_alpha;
                GXColor* fp_color = &fp->x610_color_rgba[0];
                GXColor* color_hex = &overlay->x2C_hex;
                s32 temp_r8;
                s32 temp_r7;

                temp_alpha =
                    ((0xFF - fp_color->a) * (0xFF - color_hex->a)) / 255;
                if ((s32) temp_alpha == 0xFF) {
                    sp168 = overlay->x2C_hex;
                } else {
                    inv_alpha = 0xFF - temp_alpha;
                    temp_r8 = fp_color->r;
                    temp_r8 += (color_hex->a * (color_hex->r - temp_r8)) / 255;
                    temp_r7 = temp_r8 * 0xFF;
                    sp168.r = (u8) (temp_r7 / inv_alpha);
                    if (sp168.r != 0) {
                        sp168.a = temp_r7 / sp168.r;
                    } else {
                        sp168.a = ((inv_alpha - temp_r8) * 0xFF) / 255;
                    }
                    {
                        u8 temp_r8_3 = fp_color->g;
                        sp168.g =
                            ((temp_r8_3 +
                              ((color_hex->a * (color_hex->g - temp_r8_3)) /
                               255)) *
                             0xFF) /
                            inv_alpha;
                    }
                    {
                        u8 temp_r6 = fp_color->b;
                        sp168.b =
                            ((temp_r6 +
                              ((color_hex->a * (color_hex->b - temp_r6)) /
                               255)) *
                             0xFF) /
                            inv_alpha;
                    }
                }
                chk1 = 1;
            } else {
                chk1 = 1;
                sp168 = p_ftCommonData->sub_colors[var_r5 - 1];
            }
        } else if (overlay->x7C_color_enable) {
            chk1 = 1;
            sp168 = overlay->x2C_hex;
        }
        if (chk1 != 0) {
            sp_cnst1 = info->texp_tmpl;
            reg1 = lbGetFreeColorRegister(0, mobj, texp);
            if (reg1 == -1) {
                HSD_ASSERTREPORT(352, 0, "can't find free color register!\n");
            }
            sp_cnst1.reg = (u8) reg1;
            sp_cnst1.val = &sp168;
            HSD_TExpSetReg((HSD_TExp*) &sp_cnst1);
            sp_cnst1.next = texp;
            if (reg1 < 4) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) {
                var_r3 = 4;
            } else {
                var_r3 = 0;
            }
            reg2 = lbGetFreeColorRegister(var_r3, mobj, (HSD_TExp*) &sp_cnst1);
            if (reg2 == -1) {
                HSD_ASSERTREPORT(366, 0,
                                 "can't find free color ratio register!\n");
            }
            if (fp->x61D != 0xFF) {
                sp_cnst2 = info->texp_tmpl;
                sp_cnst2.reg = (u8) reg2;
                sp_cnst2.comp = 5;
                sp_cnst2.idx = 3;
                sp_cnst2.val = &fp->x61D;
                sp_cnst1.next = (HSD_TExp*) &sp_cnst2;
            } else {
                sp_cnst1.next = NULL;
            }
            sp_cnst1.reg = (u8) reg2;
            color.r = sp168.a;
            color.g = sp168.a;
            color.b = sp168.a;
            sp_cnst1.val = &color;
            HSD_TExpSetReg((HSD_TExp*) &sp_cnst1);
            sp_tevdesc = info->tevdesc_tmpl;
            sp_tevdesc.stage = HSD_StateAssignTev();
            sp_tevdesc.u.tevconf.clr_b = lb_8000CC8C(reg1);
            sp_tevdesc.u.tevconf.clr_c = lb_8000CC8C(reg2);
            if (reg1 < 4) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) {
                sp_tevdesc.u.tevconf.kcsel = lb_8000CCA4(reg1);
            } else {
                if (reg2 < 4) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                if (var_r0 != 0) {
                    sp_tevdesc.u.tevconf.kcsel = lb_8000CCA4(reg2);
                }
            }
            if (fp->x61D != 0xFF) {
                sp_tevdesc.u.tevconf.alpha_d = lb_8000CD90(reg2);
                if (reg2 < 4) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                if (var_r0 != 0) {
                    sp_tevdesc.u.tevconf.kasel = lb_8000CDA8(reg2);
                }
            }
            HSD_SetupTevStage(&sp_tevdesc);
        }
    }
}

void ftMaterial_800BFB4C(Fighter_GObj* gobj, GXColor* diffuse)
{
    HSD_JObj* cur = GET_JOBJ(gobj);

    while (cur != NULL) {
        HSD_DObj* dobj = HSD_JObjGetDObj(cur);
        while (dobj != NULL) {
            HSD_MObj* mobj = dobj != NULL ? dobj->mobj : NULL;
            if (mobj != NULL) {
                if (mobj->mat != NULL) {
                    HSD_Material* mat = mobj->mat;
                    mat->diffuse = *diffuse;
                }
            }
            dobj = dobj != NULL ? dobj->next : NULL;
        }
        if (!(HSD_JObjGetFlags(cur) & JOBJ_INSTANCE)) {
            HSD_JObj* child;
            if (cur == NULL) {
                child = NULL;
            } else {
                child = cur->child;
            }
            if (child != NULL) {
                HSD_JObj* child;
                if (cur == NULL) {
                    child = NULL;
                } else {
                    child = cur->child;
                }
                cur = child;
                continue;
            }
        }
        {
            HSD_JObj* next;
            if (cur == NULL) {
                next = NULL;
            } else {
                next = cur->next;
            }
            if (next != NULL) {
                HSD_JObj* next;
                if (cur == NULL) {
                    next = NULL;
                } else {
                    next = cur->next;
                }
                cur = next;
            } else {
                while (true) {
                    HSD_JObj* parent;
                    if (cur == NULL) {
                        parent = NULL;
                    } else {
                        parent = cur->parent;
                    }
                    if (parent == NULL) {
                        cur = NULL;
                    } else {
                        HSD_JObj* parent;
                        if (cur == NULL) {
                            parent = NULL;
                        } else {
                            parent = cur->parent;
                        }
                        {
                            HSD_JObj* next;
                            if (parent == NULL) {
                                next = NULL;
                            } else {
                                next = parent->next;
                            }
                            if (next != NULL) {
                                HSD_JObj* parent;
                                if (cur == NULL) {
                                    parent = NULL;
                                } else {
                                    parent = cur->parent;
                                }
                                {
                                    HSD_JObj* next;
                                    if (parent == NULL) {
                                        next = NULL;
                                    } else {
                                        next = parent->next;
                                    }
                                    cur = next;
                                }
                            } else {
                                HSD_JObj* parent;
                                if (cur == NULL) {
                                    parent = NULL;
                                } else {
                                    parent = cur->parent;
                                }
                                cur = parent;
                                continue;
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
}
