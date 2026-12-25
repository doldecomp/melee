#ifndef _pobj_h_
#define _pobj_h_

#include <Runtime/platform.h>

#include <sysdolphin/baselib/forward.h> // IWYU pragma: export

#include <dat_macros.h>

#include <dolphin/gx/GXEnum.h>
#include <dolphin/mtx.h>
#include <sysdolphin/baselib/aobj.h>
#include <sysdolphin/baselib/class.h>
#include <sysdolphin/baselib/list.h>

#define HSD_MTX_RIGID 1
#define HSD_MTX_ENVELOPE 2

struct HSD_PObj {
    HSD_Class parent;
    HSD_PObj* next;
    HSD_VtxDescList* verts;
    u16 flags;
    u16 n_display;
    /// #u8 primitive, #u16 vtxcnt, #u16* indices
    u8* display;
    union HSD_PObjUnion {
        HSD_JObj* jobj;
        HSD_ShapeSet* shape_set;
        HSD_SList* envelope_list;
    } u;
};

/// Envelopes of one vertex matrix, up to one with a null joint.
typedef HSD_EnvelopeDesc* HSD_EnvelopeList DAT_TERMINATED(0);

/// GX commands: primitives indexing a shape's vertex arrays, in 32-byte
/// blocks.
typedef u8 HSD_DisplayList DAT_BLOB;

/// One attribute's vertex data, as #GXSetArray takes it: elements of
/// `stride` bytes, which a shape's display lists index.
typedef u8 HSD_VertexArray DAT_BLOB;

struct HSD_PObjDesc {
    char* class_name;
    HSD_PObjDesc* next;
    /// Its display lists index the vertex arrays it describes.
    HSD_VtxDescList* verts DAT_TERMINATED(GX_VA_NULL) DAT_BIND(dl, display)
        DAT_BIND(descs, verts);
    u16 flags;
    u16 n_display;
    /// As #GXCallDisplayList takes it (#PObjDispSimplePrimitive).
    HSD_DisplayList* display DAT_COUNT(n_display << 5);
    union HSD_PObjDesc_u {
        HSD_Joint* joint DAT_IF((flags & 0x3000) == POBJ_SKIN);
        HSD_ShapeSetDesc* shape_set DAT_IF((flags & 0x3000) == POBJ_SHAPEANIM);
        HSD_EnvelopeList* envelope_p DAT_TERMINATED(0)
            DAT_IF((flags & 0x3000) == POBJ_ENVELOPE);
    } u;
};

struct HSD_VtxDescList {
    GXAttr attr;
    GXAttrType attr_type;
    GXCompCnt comp_cnt;
    GXCompType comp_type;
    u8 frac;
    u16 stride;
    /// Byte count: (largest display-list index + 1) * stride.
    /// Without a display list, infer the extent up to the next object.
    HSD_VertexArray* vertex DAT_COUNT((GXMaxIndex(dl, descs, attr) + 1) *
                                      stride) DAT_EXTENT;
};

struct HSD_Envelope {
    HSD_Envelope* next;
    HSD_JObj* jobj;
    f32 weight;
};

struct HSD_EnvelopeDesc {
    HSD_Joint* joint;
    f32 weight;
};

struct HSD_ShapeSet {
    u16 flags;
    u16 nb_shape;
    int nb_vertex_index;
    HSD_VtxDescList* vertex_desc;
    u8** vertex_idx_list DAT_COUNT(nb_shape + 1);
    s32 nb_normal_index;
    HSD_VtxDescList* normal_desc;
    u8** normal_idx_list DAT_COUNT(nb_shape + 1);
    union HSD_ShapeSet_blend {
        f32* bp;
        f32 bl;
    } blend;
    HSD_AObj* aobj;
};

struct HSD_ShapeSetDesc {
    u16 flags;
    u16 nb_shape;
    s32 nb_vertex_index;
    HSD_VtxDescList* vertex_desc;
    u8** vertex_idx_list DAT_COUNT(nb_shape + 1);
    s32 nb_normal_index;
    HSD_VtxDescList* normal_desc;
    u8** normal_idx_list DAT_COUNT(nb_shape + 1);
};

struct HSD_ShapeAnim {
    HSD_ShapeAnim* next;
    HSD_AObjDesc* aobjdesc;
};

struct HSD_ShapeAnimJoint {
    HSD_ShapeAnimJoint* child;
    HSD_ShapeAnimJoint* next;
    HSD_ShapeAnimDObj* shapeanimdobj;
};

struct HSD_PObjInfo {
    HSD_ClassInfo parent;
    void (*disp)(HSD_PObj* pobj, Mtx vmtx, Mtx pmtx, u32 rendermode);
    void (*setup_mtx)(HSD_PObj* pobj, Mtx vmtx, Mtx pmtx, u32 rendermode);
    s32 (*load)(HSD_PObj* pobj, HSD_PObjDesc* desc);
};

extern HSD_PObjInfo hsdPObj;

#define HSD_POBJ(o) ((HSD_PObj*) (o))
#define HSD_POBJ_INFO(i) ((HSD_PObjInfo*) (i))
#define HSD_POBJ_METHOD(o) HSD_POBJ_INFO(HSD_CLASS_METHOD(o))

HSD_PObjInfo* HSD_PObjGetDefaultClass(void);
void HSD_PObjSetDefaultClass(HSD_PObjInfo* info);
HSD_PObj* HSD_PObjAlloc(void);
void HSD_PObjFree(HSD_PObj*);

u32 HSD_PObjGetFlags(HSD_PObj* pobj);
void HSD_PObjRemoveAnimAllByFlags(HSD_PObj* pobj, u32 flags);
void HSD_PObjReqAnimByFlags(HSD_PObj* pobj, f32 startframe, u32 flags);
void HSD_PObjReqAnimAllByFlags(HSD_PObj* pobj, f32 startframe, u32 flags);
void HSD_ClearVtxDesc(void);
HSD_PObj* HSD_PObjLoadDesc(HSD_PObjDesc*);

void HSD_PObjClearMtxMark(void* obj, u32 mark);
void HSD_PObjSetMtxMark(int idx, void* obj, u32 mark);
void HSD_PObjGetMtxMark(int idx, void** obj, u32* mark);
void HSD_PObjAddAnim(HSD_PObj*, HSD_ShapeAnim*);
void HSD_PObjAddAnimAll(HSD_PObj*, HSD_ShapeAnim*);
void HSD_PObjAnim(HSD_PObj* pobj);
void HSD_PObjAnimAll(HSD_PObj*);
void HSD_PObjResolveRefs(HSD_PObj*, HSD_PObjDesc*);
void HSD_PObjResolveRefsAll(HSD_PObj*, HSD_PObjDesc*);
void HSD_PObjRemove(HSD_PObj*);
void HSD_PObjRemoveAll(HSD_PObj*);

void HSD_PObjRemoveAnimByFlags(HSD_PObj* pobj, u32 flags);

void HSD_PObjDisp(HSD_PObj* pobj, Mtx vmtx, Mtx pmtx, u32 rendermode);

#endif
