// Mdlware.o: skeletons and animation (chr), skinned models (eob), morph
// objects (obj) and static models (mdl).
#include "game/mdlware.h"

#include "game/be_check.h"
#include "game/game.h"

#include "common/log.h"
#include "platform/host.h"

#include <string>


void apply_material(const u8* m, s16 texIndexOverride);
void draw_tris_batched(u8* polys, u32 first, u32 count);

namespace {
inline u64 mat_tex(const u8* m) { return fd64(m, 0); }
inline u32 mat_flags(const u8* m) { return fd32(m, 8); }
inline u16 mat_first(const u8* m) { return fd16(m, 12); }
inline u16 mat_count(const u8* m) { return fd16(m, 14); }
inline bool mat_alpha_test(const u8* m) { return (fd32(m, 4) & 0xFF) == 0x5F; }
inline s32 layer_state(u32 table, u32 layer) { return gc<be_s32>(table)[layer]; }

const u64 kWhite = name2id("white");

ChrEntry* find_chr(u64 id) {
    s16 i = 0;
    while (g_chr[i].id != id && i != 63) ++i;
    return &g_chr[i];
}
EobEntry* find_eob(u64 id, s16* index = nullptr) {
    s16 i = 0;
    while (g_eob[i].id != id && i != 95) ++i;
    if (index) *index = i;
    return &g_eob[i];
}
s16 find_obj(u64 id) {
    s16 i = 0;
    while (g_obj[i].id != id && i != 63) ++i;
    return i;
}
s16 find_mdl(u64 id) {
    s16 i = 0;
    while (g_mdl[i].id != id && i != 159) ++i;
    return i;
}

// Debug aid (--trace-draw N): the models requested in frame N, with their
// position and whether they are loaded.
void trace_draw(const char* kind, u64 id, bool loaded, const MATRIX* m, s32 blend) {
    if (host_config().traceDraw != static_cast<int>(host_frame_count())) return;
    char name[9] = {};
    for (s32 i = 0; i < 8; ++i) name[i] = static_cast<char>(id >> (8 * i));
    log_info("draw %s %-8s %s blend %d at %.0f %.0f %.0f", kind, name, loaded ? "" : "(not loaded)", blend,
             m ? m->m[0][3] : 0.0f, m ? m->m[1][3] : 0.0f, m ? m->m[2][3] : 0.0f);
    static u32 listed = ~0u;
    if (!loaded && listed != host_frame_count()) {
        listed = host_frame_count();
        std::string all;
        for (s32 i = 0; i < 160; ++i) {
            if (!g_mdl[i].id) continue;
            char n[9] = {};
            for (s32 k = 0; k < 8; ++k) n[k] = static_cast<char>(g_mdl[i].id >> (8 * k));
            all += " " + std::to_string(i) + ":" + n;
        }
        log_info("loaded mdl:%s", all.c_str());
    }
}

VECTOR3D load_vec(const u8* p) { return VECTOR3D{rdf32(p), rdf32(p + 4), rdf32(p + 8)}; }

// Quaternion helpers (SDK C_QUATMtx / C_QUATSlerp), with the game's square
// root and MSL math like the SDK code.
// 801DA824 C_QUATMtx
void quat_from_mtx(Quaternion* r, const MATRIX& mm) {
    const f32(*m)[4] = mm.m;
    f32 tr = ppc_fadds(m[2][2], ppc_fadds(m[0][0], m[1][1]));
    if (tr > 0.0f) {
        f32 s = gekko_sqrt_sdk(ppc_fadds(1.0f, tr));
        r->w = ppc_fmuls(0.5f, s);
        s = ppc_fdivs(0.5f, s);
        r->x = ppc_fmuls(s, ppc_fsubs(m[2][1], m[1][2]));
        r->y = ppc_fmuls(s, ppc_fsubs(m[0][2], m[2][0]));
        r->z = ppc_fmuls(s, ppc_fsubs(m[1][0], m[0][1]));
        return;
    }
    static const int next[3] = {1, 2, 0};
    int i = 0;
    if (m[1][1] > m[0][0]) i = 1;
    if (m[2][2] > m[i][i]) i = 2;
    int j = next[i], k = next[j];
    f32 s = gekko_sqrt_sdk(ppc_fadds(1.0f, ppc_fsubs(m[i][i], ppc_fadds(m[j][j], m[k][k]))));
    f32 q[3];
    q[i] = ppc_fmuls(0.5f, s);
    if (s != 0.0f) s = ppc_fdivs(0.5f, s);
    r->w = ppc_fmuls(s, ppc_fsubs(m[k][j], m[j][k]));
    q[j] = ppc_fmuls(s, ppc_fadds(m[i][j], m[j][i]));
    q[k] = ppc_fmuls(s, ppc_fadds(m[i][k], m[k][i]));
    r->x = q[0];
    r->y = q[1];
    r->z = q[2];
}

// 801DAA7C C_QUATSlerp
void quat_slerp(const Quaternion* p, const Quaternion* q, Quaternion* r, f32 t) {
    f32 cosT = ppc_fadds(ppc_fmuls(p->w, q->w),
                         ppc_fadds(ppc_fmuls(p->z, q->z), ppc_fadds(ppc_fmuls(p->x, q->x), ppc_fmuls(p->y, q->y))));
    f32 sign = 1.0f;
    if (cosT < 0.0f) {
        cosT = -cosT;
        sign = -1.0f;
    }
    f32 tp, tq;
    if (cosT <= 0.99999f) {  // 0x3F7FFF58 (1 - 1e-5)
        f32 theta = msl_acosf(cosT);
        f32 s = msl_sinf(theta);
        tp = ppc_fdivs(msl_sinf(ppc_fmuls(ppc_fsubs(1.0f, t), theta)), s);
        tq = ppc_fdivs(msl_sinf(ppc_fmuls(t, theta)), s);
    } else {
        tp = ppc_fsubs(1.0f, t);
        tq = t;
    }
    tq = ppc_fmuls(sign, tq);
    r->x = ppc_fadds(ppc_fmuls(tp, p->x), ppc_fmuls(tq, q->x));
    r->y = ppc_fadds(ppc_fmuls(tp, p->y), ppc_fmuls(tq, q->y));
    r->z = ppc_fadds(ppc_fmuls(tp, p->z), ppc_fmuls(tq, q->z));
    r->w = ppc_fadds(ppc_fmuls(tp, p->w), ppc_fmuls(tq, q->w));
}

// Builds world and bind matrices of all bones from the current pose.
void pose_to_matrices(chr_info* info, ChrEntry* e) {
    const u8* bone = e->bones;
    for (s32 b = 0; b < e->boneCount; ++b, bone += 20) {
        const s16* pose = info->pose[b];
        MATRIX m;
        unit_matrix(&m);
        rot_z_matrix(pose[2], &m);
        rot_y_matrix(pose[1], &m);
        rot_x_matrix(pose[0], &m);
        trans_matrix(static_cast<f32>(pose[3]), static_cast<f32>(pose[4]), static_cast<f32>(pose[5]), &m);
        if (b)
            mul_matrix(&info->world[fds16(bone, 0)], &m, &info->world[b]);
        else
            info->world[0] = m;
        MATRIX& bind = info->bind[b];
        unit_matrix(&bind);
        rot_z_matrix(fds16(bone, 6), &bind);
        rot_y_matrix(fds16(bone, 4), &bind);
        rot_x_matrix(fds16(bone, 2), &bind);
        trans_matrix(fdf(bone, 8), fdf(bone, 12), fdf(bone, 16), &bind);
        mul_matrix(&info->world[b], &bind, &bind);
    }
}


MMX_BSS(s16[6], g_animAngles, 0x80514E38);

void set_anim_pac(chr_info* info) {
    MMX_BE_CHECK("set_anim_pac(info)", info, sizeof(chr_info), nullptr, kBeRead);
    ChrEntry* e = find_chr(info->id);
    s16 frame = info->frame;
    s16* pose = info->pose[0];
    if (frame < 0) {
        // Blend from the current pose towards the key pose over -frame steps.
        const u8* keys = info->animPtr;
        VECTOR3D axisA{gc<be_f32>(0x8024CB2C)[0], gc<be_f32>(0x8024CB2C)[1], gc<be_f32>(0x8024CB2C)[2]};
        VECTOR3D axisB{gc<be_f32>(0x8024CB38)[0], gc<be_f32>(0x8024CB38)[1], gc<be_f32>(0x8024CB38)[2]};
        for (s32 b = 0; b < e->boneCount; ++b, keys += 4, pose += 6) {
            const u8* rot = e->p20 + 6 * fd16(keys, 0);
            const u8* tr = e->p20 + 6 * fd16(keys, 2);
            s16 kx = fds16(tr, 0), ky = fds16(tr, 2), kz = fds16(tr, 4);
            MATRIX m1, m2;
            unit_matrix(&m1);
            rot_z_matrix(pose[2], &m1);
            rot_y_matrix(pose[1], &m1);
            rot_x_matrix(pose[0], &m1);
            Quaternion q1, q2, q;
            quat_from_mtx(&q1, m1);
            unit_matrix(&m2);
            rot_z_matrix(fds16(rot, 4), &m2);
            rot_y_matrix(fds16(rot, 2), &m2);
            rot_x_matrix(fds16(rot, 0), &m2);
            quat_from_mtx(&q2, m2);
            quat_slerp(&q1, &q2, &q, ppc_fdivs(1.0f, ppc_fsubs(1.0f, static_cast<f32>(frame))));
            MATRIX qm;
            PSMTXQuat(qm.m, &q);
            VECTOR3D v;
            rot_vect(&axisA, &v, &qm);
            f32 len = get_sqrt(ppc_fadds(ppc_fmuls(v.y, v.y), ppc_fmuls(v.z, v.z)));
            g_animAngles[0] = static_cast<s16>(get_atan2(-v.y, v.z));
            g_animAngles[1] = static_cast<s16>(get_atan2(v.x, len));
            rot_x_matrix(static_cast<s16>(-g_animAngles[0]), &qm);
            rot_y_matrix(static_cast<s16>(-g_animAngles[1]), &qm);
            rot_vect(&axisB, &v, &qm);
            g_animAngles[2] = static_cast<s16>(get_atan2(v.y, v.x));
            g_animAngles[3] = static_cast<s16>(pose[3] + (kx - pose[3]) / (1 - frame));
            g_animAngles[4] = static_cast<s16>(pose[4] + (ky - pose[4]) / (1 - frame));
            g_animAngles[5] = static_cast<s16>(pose[5] + (kz - pose[5]) / (1 - frame));
            for (int k = 0; k < 6; ++k) pose[k] = g_animAngles[k];
        }
    } else {
        const u8* keys = info->animPtr + 4 * frame * e->boneCount;
        for (s32 b = 0; b < e->boneCount; ++b, keys += 4, pose += 6) {
            const u8* rot = e->p20 + 6 * fd16(keys, 0);
            const u8* tr = e->p20 + 6 * fd16(keys, 2);
            pose[0] = fds16(rot, 0);
            pose[1] = fds16(rot, 2);
            pose[2] = fds16(rot, 4);
            pose[3] = fds16(tr, 0);
            pose[4] = fds16(tr, 2);
            pose[5] = fds16(tr, 4);
        }
    }
}
}  // namespace

// ------------------------------------------------------------------ chr

void set_bone(chr_info* info) {
    MMX_BE_CHECK("set_bone(info)", info, sizeof(chr_info), nullptr, kBeRead);
    pose_to_matrices(info, find_chr(info->id));
}

u8* get_bone(chr_info* info) { return find_chr(info->id)->bones; }

void do_chr_anim(chr_info* info) {
    MMX_BE_CHECK("do_chr_anim(info)", info, sizeof(chr_info), nullptr, kBeRead);
    s16 f = ++info->frame;
    if (f == info->frameCount - 1) {
        ++info->loopCount;
    } else if (f == info->frameCount) {
        info->frame = info->loop ? 0 : static_cast<s16>(f - 1);
    }
    set_anim_pac(info);
    pose_to_matrices(info, find_chr(info->id));
}

void set_chr_anim(chr_info* info) {
    MMX_BE_CHECK("set_chr_anim(info)", info, sizeof(chr_info), nullptr, kBeRead);
    ChrEntry* e = find_chr(info->id);
    // A character that is not loaded gets the empty last slot: the original
    // then reads its animation table at address 4, which Dolphin answers with
    // 0, so the character stays invisible (no bones). Seen with the hub's
    // shared NPC list (areas 19 and 23): from chapter 4 on it shows f2d0,
    // whose model only s0223.arc has, so area 19 (reached via the debug stage
    // select) has an f2d0 NPC without a model.
    if (e->id != info->id) {
        static bool logged = false;
        if (!logged) {
            logged = true;
            std::string all;
            for (s32 i = 0; i < 64; ++i)
                if (g_chr[i].id) all += std::string(" ") + id2name(g_chr[i].id);
            log_info("set_chr_anim: character %s (anim %d) is not loaded (loaded:%s)", id2name(info->id),
                     info->anim, all.c_str());
        }
    }
    info->frameCount = e->anims ? fds16(e->anims, 8 * info->anim + 4) : 0;
    info->loopCount = 0;
    info->animPtr = e->animData + 4 * (e->anims ? fd32(e->anims, 8 * info->anim) : 0);
    set_anim_pac(info);
    pose_to_matrices(info, find_chr(info->id));
}

chr_info* alloc_chr_info(u64 id) {
    for (auto& c : g_chrInfo) {
        if (c.id == 0) {
            c.id = id;
            c.w10 = static_cast<s16>(find_chr(id)->w26);
            return &c;
        }
    }
    return nullptr;
}

void clear_chr_info() {
    for (auto& c : g_chrInfo) c.id = 0;
}
u64 get_chr_id(s16 index) { return g_chr[index].id; }
void init_chr() { clear_chr_info(); }

// ------------------------------------------------------------------ eob

namespace {
// Transforms the vertices of a skinned model by its bone matrices.
void skin_eob(const EobEntry* e, const MATRIX* bones, VECTOR3D* outPos, VECTOR3D* outNrm) {
    const u8* w = e->weights;
    const u8* pos = e->pos;
    const u8* nrm = e->nrm;
    for (s32 n = 0; n < e->vtxCount;) {
        s16 cnt = fds16(w, 6);
        s16 b0 = fds16(w, 0), b1 = fds16(w, 2);
        if (b1 >= 0) {
            f32 t = ppc_fdivs(static_cast<f32>(fds16(w, 4)), 100.0f);
            VECTOR3D p = load_vec(pos), r;
            rot_trans_vect(&p, &r, const_cast<MATRIX*>(&bones[b0]));
            outPos->x = ppc_fmuls(r.x, t);
            outPos->y = ppc_fmuls(r.y, t);
            outPos->z = ppc_fmuls(r.z, t);
            rot_trans_vect(&p, &r, const_cast<MATRIX*>(&bones[b1]));
            f32 u = ppc_fsubs(1.0f, t);
            outPos->x = ppc_fmadds(r.x, u, outPos->x);
            outPos->y = ppc_fmadds(r.y, u, outPos->y);
            outPos->z = ppc_fmadds(r.z, u, outPos->z);
            VECTOR3D nv = load_vec(nrm);
            rot_vect(&nv, outNrm, const_cast<MATRIX*>(&bones[b0]));
        } else {
            for (s16 k = 0; k < cnt; ++k) {
                VECTOR3D p = load_vec(pos + 12 * k), nv = load_vec(nrm + 12 * k);
                rot_trans_vect(&p, &outPos[k], const_cast<MATRIX*>(&bones[b0]));
                rot_vect(&nv, &outNrm[k], const_cast<MATRIX*>(&bones[b0]));
            }
        }
        n += cnt;
        w += 8 * cnt;
        pos += 12 * cnt;
        nrm += 12 * cnt;
        outPos += cnt;
        outNrm += cnt;
    }
}

// Skins the model into per-frame buffers and sets the vertex arrays.
void eob_arrays(const EobEntry* e, const MATRIX* bones, u32* colors) {
    auto* pos = static_cast<VECTOR3D*>(alloc_coord_buf(12 * e->vtxCount));
    auto* nrm = static_cast<VECTOR3D*>(alloc_coord_buf(12 * e->vtxCount));
    skin_eob(e, bones, pos, nrm);
    set_vertex_array(pos, nrm, colors, reinterpret_cast<VECTOR2D*>(e->uv));
}

void eob_finish() {
    set_render_state(11);
    set_render_state(10);
    set_texel_offset(0.1f, 0.1f);
    set_texel_offset(0.0f, 0.0f);
    set_render_state(14);
}

// Sphere-map texture matrix for reflections: 0.5 * normal + 0.5.
void load_sphere_mtx(const MATRIX& mv, u32 id) {
    MATRIX n = mv;
    PSMTXInverse(n.m, n.m);
    PSMTXTranspose(n.m, n.m);
    MATRIX s;
    unit_matrix(&s);
    scale_matrix(0.5f, -0.5f, 0.0f, &s);
    trans_matrix(0.5f, 0.5f, 1.0f, &s);
    mul_matrix(&s, &n, &n);
    GXLoadTexMtxImm(n.m, id, GX_MTX3x4);
}

void draw_eob_color(cmd_st* c) {
    set_render_state(4);
    set_render_state(6);
    set_render_state(12);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, GXColor{0, 0, 0, 0});
    set_material(c->at<u32>(24), -1);
    MATRIX m;
    mul_matrix(&g_view, c->at<MATRIX*>(16), &m);
    set_matrix(&m);
    set_current_texture(kWhite, 0);
    EobEntry* e = find_eob(c->at<u64>(8));
    eob_arrays(e, c->at<MATRIX*>(20), nullptr);
    set_render_state(c->at<s32>(28));
    const u8* mat = e->mats;
    for (s32 k = 0; k < e->matCount; ++k, mat += 16) draw_poly(e->polys + 12 * mat_first(mat), 2, mat_count(mat));
    eob_finish();
}

void draw_eob_cube(cmd_st* c) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(12);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, GXColor{0, 0, 0, 0});
    set_material(c->at<u32>(24), -1);
    MATRIX mv;
    mul_matrix(&g_view, c->at<MATRIX*>(16), &mv);
    set_matrix(&mv);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 15, 12, 8, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    load_sphere_mtx(*c->at<MATRIX*>(16), GX_TEXMTX0);
    GXSetTexCoordGen2(0, GX_MTX3x4, 1, GX_TEXMTX0, 0, GX_PTIDENTITY);
    set_current_texture(name2id("spher"), 0);
    EobEntry* e = find_eob(c->at<u64>(8));
    eob_arrays(e, c->at<MATRIX*>(20), nullptr);
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e->mats;
        for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            s32 blend = c->at<s32>(28);
            set_render_state(blend == 17 ? layer_state(0x802AF1AC, layer) : blend);
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            draw_poly(e->polys + 12 * mat_first(mat), 2, mat_count(mat));
        }
    }
    eob_finish();
}

void draw_eob_light(cmd_st* c) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(12);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, GXColor{0, 0, 0, 0});
    set_material(c->at<u32>(24), -1);
    const u8* extra = c->at<u8*>(36);
    f32 tt = ppc_fadds(0.5f, ppc_fdivs(static_cast<f32>(static_cast<s8>(extra[2])), 480.0f));
    f32 ts = ppc_fadds(0.5f, ppc_fdivs(static_cast<f32>(static_cast<s8>(extra[1])), 640.0f));
    MATRIX proj, view, tmp;
    if (gx_ws_on()) {
        // (port, native widescreen: the frame copy holds the wider view, gx.h)
        const f32 w = gx_ws_width(), x = ppc_fmuls(80.0f, w / 640.0f);
        ts = ppc_fadds(0.5f, ppc_fdivs(static_cast<f32>(static_cast<s8>(extra[1])), w));
        C_MTXLightFrustum(proj.m, -60.0f, 60.0f, -x, x, ppc_fmuls(g_persp, 0.25f), 0.5f, 0.5f, ts, tt);
    } else {
        C_MTXLightFrustum(proj.m, -60.0f, 60.0f, -80.0f, 80.0f, ppc_fmuls(g_persp, 0.25f), 0.5f, 0.5f, ts, tt);
    }
    make_view_matrix(&g_camera, &view);
    mul_matrix(&proj, &view, &tmp);
    mul_matrix(&tmp, c->at<MATRIX*>(16), &proj);
    GXLoadTexMtxImm(proj.m, GX_TEXMTX0, GX_MTX3x4);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTexCoordGen2(0, GX_MTX3x4, 0, GX_TEXMTX0, 0, GX_PTIDENTITY);
    MATRIX mv;
    mul_matrix(&g_view, c->at<MATRIX*>(16), &mv);
    set_matrix(&mv);
    set_current_texture(123456789, 0);
    EobEntry* e = find_eob(c->at<u64>(8));
    eob_arrays(e, c->at<MATRIX*>(20), nullptr);
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e->mats;
        for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            s32 blend = c->at<s32>(28);
            set_render_state(blend == 17 ? layer_state(0x802AF18C, layer) : blend);
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            draw_poly(e->polys + 12 * mat_first(mat), 2, mat_count(mat));
        }
    }
    eob_finish();
}

void draw_eob_shadow(cmd_st* c) {
    set_render_state(1);
    set_render_state(17);
    MATRIX m;
    mul_matrix(&g_view, c->at<MATRIX*>(16), &m);
    set_matrix(&m);
    set_render_state(6);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, GXColor{0, 0, 0, 0});
    set_material(c->at<u32>(24), -1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    mul_matrix(&g_battleShadow, c->at<MATRIX*>(16), &m);
    set_matrix(&m);
    EobEntry* e = find_eob(c->at<u64>(8));
    eob_arrays(e, c->at<MATRIX*>(20), nullptr);
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e->mats;
        for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            set_texel_offset(0.0f, 0.0f);
            set_current_texture(mat_tex(mat), 0);
            draw_poly(e->polys + 12 * mat_first(mat), 7, mat_count(mat));
        }
    }
}

void draw_eob(cmd_st* c) {
    bool force = false;
    if (c->at<s32>(32) == 100) {
        force = true;
        c->at<s32>(32) = 12;
    }
    set_render_state(4);
    set_render_state(7);
    set_render_state(11);
    s32 mode = c->at<s32>(32);
    if (mode == 13) {
        VECTOR3D l = g_toonLight;
        if (g_toonLightWorld == 1) rot_trans_vect(&l, &l, &g_view);
        set_toon_light(l.x, l.y, l.z);
        set_render_state(13);
        set_material(c->at<u32>(24), 0);
    } else if (mode == -2) {
        set_toon_light(0.0f, 0.0f, 0.0f);
        set_render_state(13);
        set_material(c->at<u32>(24), 0);
    } else {
        set_light();
        set_render_state(12);
        set_material(c->at<u32>(24), -1);
    }
    MATRIX mv;
    if (c->at<s32>(28) >= 0) {
        mul_matrix(&g_view, c->at<MATRIX*>(16), &mv);
    } else {
        c->at<s32>(28) = -c->at<s32>(28);
        mul_matrix(&g_winView, c->at<MATRIX*>(16), &mv);
    }
    set_matrix(&mv);
    VECTOR3D origin{0, 0, 0}, v;
    rot_trans_vect(&origin, &v, &mv);
    f32 d = get_sqrt(ppc_fadds(ppc_fmuls(v.z, v.z), ppc_fadds(ppc_fmuls(v.x, v.x), ppc_fmuls(v.y, v.y))));
    bool visible = (ppc_fdivs(-v.z, d) < 0.0f && d > 3000.0f && c->at<s32>(32) != -1) || g_dispMode == 3 ||
                   g_gameMode == 8 || c->at<s32>(32) != 12 || d <= 5000.0f || force;
    if (!visible) return;
    u32* colors = nullptr;
    s32 type = 2;
    if (c->at<s32>(32) == -2) {
        set_line_width(1);
        type = 6;
    }
    if (c->at<s32>(32) == -1) {  // projected shadow
        if (c->at<s32>(28) == 17) {
            VECTOR3D p;
            rot_trans_vect(&origin, &p, c->at<MATRIX*>(16));
            const f32 dx = ppc_fsubs(p.x, g_shadowPos.x), dz = ppc_fsubs(p.z, g_shadowPos.z);
            f32 dist = get_sqrt(ppc_fmadds(dx, dx, ppc_fmuls(dz, dz)));
            if (dist >= 5500.0f) return;
            s32 fade = dist < 4500.0f ? 0 : static_cast<s16>(static_cast<s32>(ppc_fsubs(dist, 4500.0f))) / 100;
            u32 col = c->at<u32>(24);
            s32 lum = ((col >> 24) + ((col >> 16) & 0xFF) + ((col >> 8) & 0xFF)) / 3 / 16;
            s32 idx = fade + gc<be_s16>(0x802AF14C)[lum];
            if (idx > 9) idx = 9;
            colors = gc<u32>(0x802AF124 + 4 * idx);
        } else {
            u32 a = c->at<u32>(24) & 0xFF;
            if (a < 10) return;
            colors = gc<u32>(0x802AF124 + 4 * (9 - static_cast<s16>(static_cast<s32>(10 * a) / 256)));
        }
        type = 3;
        set_render_state(6);
        set_render_state(10);
        set_render_state(12);
        mul_matrix(&g_shadowView, c->at<MATRIX*>(16), &mv);
        set_matrix(&mv);
    }
    EobEntry* e = find_eob(c->at<u64>(8));
    if (c->at<MATRIX*>(20)) {
        eob_arrays(e, c->at<MATRIX*>(20), colors);
    } else {
        set_vertex_array(reinterpret_cast<VECTOR3D*>(e->pos), reinterpret_cast<VECTOR3D*>(e->nrm), colors,
                         reinterpret_cast<VECTOR2D*>(e->uv));
    }
    s32 blend = c->at<s32>(28);
    if (blend == 17) {
        for (u32 layer = 0; layer < 8; ++layer) {
            const u8* mat = e->mats;
            for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
                if ((mat_flags(mat) & 0xF) != layer) continue;
                set_render_state(layer_state(0x802AF104, layer));
                set_render_state(mat_alpha_test(mat) ? 2 : 1);
                apply_material(mat, -1);
                set_toon_texture(c->at<u64>(8), mat_tex(mat));
                draw_poly(e->polys + 12 * mat_first(mat), type, mat_count(mat));
            }
        }
    } else {
        set_render_state(blend);
        const u8* mat = e->mats;
        for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            apply_material(mat, -1);
            set_toon_texture(c->at<u64>(8), mat_tex(mat));
            draw_poly(e->polys + 12 * mat_first(mat), type, mat_count(mat));
        }
    }
}

void draw_eob2(cmd_st* c) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(11);
    MATRIX mv;
    mul_matrix(&g_view, c->at<MATRIX*>(16), &mv);
    set_matrix(&mv);
    s32 mode = c->at<s32>(32);
    if (mode == 2) {
        set_toon_light(0.0f, 0.0f, 0.0f);
        set_render_state(13);
        set_material(c->at<u32>(24), 0);
    } else if (mode == 3) {  // ice: environment reflection added on top
        set_light();
        set_render_state(12);
        set_material(c->at<u32>(24), -1);
        GXSetNumTexGens(2);
        GXSetNumTevStages(2);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 15, 10, 8, 15);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 5, 4, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevOrder(1, 1, 1, 4);
        GXSetTevColorIn(1, 15, 12, 8, 0);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 7, 7, 7, 0);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        load_sphere_mtx(mv, GX_TEXMTX0 + 3);
        GXSetTexCoordGen2(1, GX_MTX3x4, 1, GX_TEXMTX0 + 3, 0, GX_PTIDENTITY);
        set_current_texture2(name2id("ice"), 0, 1);
    }
    EobEntry* e = find_eob(c->at<u64>(8));
    eob_arrays(e, c->at<MATRIX*>(20), nullptr);
    s32 blend = c->at<s32>(28);
    if (blend == 17) {
        const u64 black1 = name2id("black1");
        for (u32 layer = 0; layer < 8; ++layer) {
            const u8* mat = e->mats;
            for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
                if ((mat_flags(mat) & 0xF) != layer) continue;
                set_render_state(layer_state(0x802AF16C, layer));
                set_render_state(mat_alpha_test(mat) ? 2 : 1);
                u32 flags = mat_flags(mat);
                if (flags & 0x8000) {
                    f32 u, v;
                    get_ts_offset(static_cast<s16>((flags >> 8) & 0x7F), &u, &v);
                    set_texel_offset(u, v);
                } else {
                    set_texel_offset(0.0f, 0.0f);
                }
                if (c->at<s32>(32) == 2 && mat_tex(mat) != black1) {
                    set_current_texture(kWhite, 0);
                } else if (flags & 0x800000) {
                    s16 frame;
                    get_ta_offset(static_cast<s16>((flags >> 16) & 0x7F), &frame);
                    set_current_texture(mat_tex(mat), frame);
                } else {
                    set_current_texture(mat_tex(mat), 0);
                }
                draw_poly(e->polys + 12 * mat_first(mat), 2, mat_count(mat));
            }
        }
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOp(0, 0);
        set_render_state(12);
    } else {
        set_render_state(blend);
        const u8* mat = e->mats;
        for (s32 k = 0; k < e->matCount; ++k, mat += 16) {
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            apply_material(mat, -1);
            draw_poly(e->polys + 12 * mat_first(mat), 2, mat_count(mat));
        }
    }
}
}  // namespace

void eob_skin_public(const EobEntry* e, const MATRIX* bones, VECTOR3D* pos, VECTOR3D* nrm) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("eob_skin_public(bones)", bones, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("eob_skin_public(pos)", pos, 12, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("eob_skin_public(nrm)", nrm, 12, nullptr, kBeWrite, caller);
    }
    skin_eob(e, bones, pos, nrm);
}


void draw_eob_light_cube(cmd_st* c);

void set_toon_texture(u64 objId, u64 texId) {
    auto has_f = [](u64 id) {
        for (int k = 0; k < 8; ++k)
            if (static_cast<u8>(id >> (8 * k)) == 'f') return true;
        return false;
    };
    u8* toon = gc<u8>(0x802AF0EC);
    s16 index = 0;
    bool found = false;
    for (u32 i = 0; i < 32; ++i) {
        u32 entry = 0x802AEFEC + 8 * i;
        if (name2id(gc_str(gc<be_u32>(entry)[0])) == objId) {
            s32 t = gc<be_s32>(entry)[1];
            index = has_f(texId) ? toon[2 * t + 1] : toon[2 * t];
            found = true;
        }
    }
    if (name2id("p00_enb") == objId) {
        index = has_f(texId) ? toon[0x15] : toon[0x14];
        found = true;
    }
    if (!found) index = has_f(texId) ? toon[0x17] : toon[0x16];
    set_current_texture2(name2id("toon_00"), index, 1);
}

void reset_toon_texture() {
    static const u8 kDefaults[24] = {3, 0, 3, 0, 4, 0, 3, 0, 4, 0, 3, 0, 5, 0, 6, 0, 6, 0, 7, 0, 3, 0, 5, 0};
    std::memcpy(gc<u8>(0x802AF0EC), kDefaults, sizeof(kDefaults));
}

void disp_eob_extra(MATRIX* world, MATRIX* bones, u64 id, u32 color, s32 blend, s32 mode, u8* extra) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("disp_eob_extra(world)", world, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("disp_eob_extra(bones)", bones, 48, MMX_BE_MTX, kBeRead, caller);
    }
    trace_draw("eob", id, find_eob(id)->id == id, world, blend);
    s16 i;
    EobEntry* e = find_eob(id, &i);
    if (i == 95 || e->vtxCount != fds16(e->header, 0)) return;
    if (!extra || !extra[0]) {
        disp_eob(world, bones, id, color, blend, mode);
        return;
    }
    cmd_st* c = alloc_cmd();
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = world;
    c->at<MATRIX*>(20) = bones;
    c->at<u32>(24) = color;
    c->at<s32>(28) = blend;
    c->at<s32>(32) = mode;
    c->at<u8*>(36) = extra;
    CmdFunc eobFn = (mode == 2 || mode == 3) ? draw_eob2 : draw_eob;
    switch (extra[0]) {
    case 1: c->func = draw_eob_light; break;
    case 2: c->func = draw_eob_cube; break;
    case 3: c->func = draw_eob_light_cube; break;
    case 4:
    case 8:
    case 16: c->func = eobFn; break;
    case 5:
        if (extra[3]) {
            cmd_st* b = alloc_cmd();
            b->at<u64>(8) = id;
            b->at<MATRIX*>(16) = world;
            b->at<MATRIX*>(20) = bones;
            b->at<s32>(32) = mode;
            if (extra[3] == 255) {
                b->at<u32>(24) = color;
                b->at<s32>(28) = blend;
            } else {
                b->at<u32>(24) = extra[3] | (color & 0xFFFFFF00u);
                b->at<s32>(28) = 19;
            }
            b->func = eobFn;
            entry_cmd(b, 17);
        }
        c->at<u32>(24) = (255 - extra[3]) | (color & 0xFFFFFF00u);
        c->at<s32>(28) = 19;
        c->func = draw_eob_light;
        break;
    case 6:
        if (extra[3]) {
            if (extra[3] == 255)
                disp_eob(world, bones, id, color, blend, mode);
            else
                disp_eob(world, bones, id, extra[3] | (color & 0xFFFFFF00u), 19, mode);
        }
        c->at<u32>(24) = (255 - extra[3]) | (color & 0xFFFFFF00u);
        c->at<s32>(28) = 19;
        c->func = draw_eob_cube;
        break;
    case 7: c->func = draw_eob_color; break;
    default: break;
    }
    u8 t = extra[0];
    if (t == 7)
        entry_cmd(c, 27);
    else if (t & 1)
        entry_cmd(c, 16);
    else if (t == 4)
        entry_cmd(c, 17);
    else if (t == 8)
        entry_cmd(c, 10);
    else if (t == 16 || blend == 17)
        entry_cmd(c, 23);
    else
        entry_cmd(c, 19);
}

void disp_eob(MATRIX* world, MATRIX* bones, u64 id, u32 color, s32 blend, s32 mode) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("disp_eob(world)", world, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("disp_eob(bones)", bones, 48, MMX_BE_MTX, kBeRead, caller);
    }
    trace_draw("eob", id, find_eob(id)->id == id, world, blend);
    s16 i;
    EobEntry* e = find_eob(id, &i);
    if (i == 95 || e->vtxCount != fds16(e->header, 0)) return;
    cmd_st* c = alloc_cmd();
    if (mode == 2 || mode == 3)
        c->func = draw_eob2;
    else if (mode != -1 || g_shadowMode)
        c->func = draw_eob;
    else
        c->func = draw_eob_shadow;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = world;
    c->at<MATRIX*>(20) = bones;
    c->at<u32>(24) = color;
    c->at<s32>(28) = blend;
    c->at<s32>(32) = mode;
    if (mode == -1) {
        if (blend > 100) c->at<s32>(28) = blend - 100;
        entry_cmd(c, 33);
    } else if (blend <= 100) {
        if (blend == 17 || blend == 24)
            entry_cmd(c, 23);
        else
            entry_cmd(c, blend >= 0 ? 19 : 8);
    } else {
        c->at<s32>(28) = blend - 100;
        entry_cmd(c, 17);
    }
}

void init_eob() {}
void init_emd() {}

// ------------------------------------------------------------------ obj

namespace {
void obj_light(cmd_st* c, s32 modeOff, s32 colorOff) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(11);
    if (c->at<s32>(modeOff) == 13) {
        VECTOR3D l = g_toonLight;
        if (g_toonLightWorld == 1) rot_trans_vect(&l, &l, &g_view);
        set_toon_light(l.x, l.y, l.z);
        set_render_state(13);
        set_material(c->at<u32>(colorOff), 0);
        set_current_texture2(name2id("toon_00"), 0, 1);
    } else {
        set_light();
        set_render_state(12);
        set_material(c->at<u32>(colorOff), -1);
    }
}

void obj_matrix(cmd_st* c, s32 blendOff, s32 mtxOff) {
    MATRIX m;
    if (c->at<s32>(blendOff) >= 0) {
        mul_matrix(&g_view, c->at<MATRIX*>(mtxOff), &m);
    } else {
        c->at<s32>(blendOff) = -c->at<s32>(blendOff);
        mul_matrix(&g_winView, c->at<MATRIX*>(mtxOff), &m);
    }
    set_matrix(&m);
}

void obj_draw_mats(const ObjEntry& o, s32 blend, u32 table, u64 toonObj, s32 type) {
    if (blend == 17) {
        for (u32 layer = 0; layer < 8; ++layer) {
            const u8* mat = o.mats;
            for (s32 k = 0; k < o.matCount; ++k, mat += 16) {
                if ((mat_flags(mat) & 0xF) != layer) continue;
                set_render_state(layer_state(table, layer));
                set_render_state(mat_alpha_test(mat) ? 2 : 1);
                apply_material(mat, -1);
                set_toon_texture(toonObj, mat_tex(mat));
                draw_poly(o.polys + 12 * mat_first(mat), type, mat_count(mat));
            }
        }
    } else {
        set_render_state(blend);
        const u8* mat = o.mats;
        for (s32 k = 0; k < o.matCount; ++k, mat += 16) {
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            apply_material(mat, -1);
            set_toon_texture(toonObj, mat_tex(mat));
            draw_poly(o.polys + 12 * mat_first(mat), type, mat_count(mat));
        }
    }
}

// out[i] = a[i] * t + b[i] * (1 - t)
void morph(f32* out, const u8* a, const u8* b, f32 t, s32 n) {
    f32 u = ppc_fsubs(1.0f, t);
    for (s32 i = 0; i < 3 * n; ++i) out[i] = ppc_fmadds(rdf32(a + 4 * i), t, ppc_fmuls(rdf32(b + 4 * i), u));
}

void draw_obj2(cmd_st* c) {
    obj_light(c, 48, 40);
    obj_matrix(c, 44, 36);
    s16 base = find_obj(c->at<u64>(8));
    const ObjEntry& o = g_obj[base];
    s32 n = o.vtxCount;
    auto* p1 = static_cast<f32*>(alloc_coord_buf(12 * n));
    auto* p2 = static_cast<f32*>(alloc_coord_buf(12 * n));
    auto* p3 = static_cast<f32*>(alloc_coord_buf(12 * n));
    f32 t1 = c->at<f32>(28), t2 = c->at<f32>(32);
    morph(p1, g_obj[base + c->at<s16>(16)].pos, g_obj[base + c->at<s16>(22)].pos, t1, n);
    morph(p2, g_obj[base + c->at<s16>(18)].pos, g_obj[base + c->at<s16>(24)].pos, t1, n);
    const u8* a = g_obj[base + c->at<s16>(20)].pos;
    const u8* b = g_obj[base + c->at<s16>(26)].pos;
    const f32 u2 = ppc_fsubs(1.0f, t2), u1 = ppc_fsubs(1.0f, t1);
    for (s32 i = 0; i < 3 * n; ++i) {
        p3[i] = ppc_fmadds(rdf32(a + 4 * i), t1, ppc_fmuls(rdf32(b + 4 * i), u1));
        p3[i] = ppc_fmadds(p3[i], t2, ppc_fmuls(rdf32(o.pos + 4 * i), u2));
    }
    for (s32 i = 0; i < 3 * n; ++i) {
        f32 bv = rdf32(o.pos + 4 * i);
        p3[i] = ppc_fadds(p3[i], ppc_fadds(ppc_fsubs(p1[i], bv), ppc_fsubs(p2[i], bv)));
    }
    set_vertex_array(reinterpret_cast<VECTOR3D*>(p3), reinterpret_cast<VECTOR3D*>(o.nrm), nullptr,
                     reinterpret_cast<VECTOR2D*>(o.uv));
    obj_draw_mats(o, c->at<s32>(44), 0x802AA8B8, 0, 2);
}

void draw_obj(cmd_st* c) {
    obj_light(c, 28, 20);
    obj_matrix(c, 24, 16);
    s32 type = 2;
    if (c->at<s32>(28) == -2) {
        set_line_width(1);
        type = 6;
    }
    const ObjEntry& o = g_obj[find_obj(c->at<u64>(8))];
    set_vertex_array(reinterpret_cast<VECTOR3D*>(o.pos), reinterpret_cast<VECTOR3D*>(o.nrm), nullptr,
                     reinterpret_cast<VECTOR2D*>(o.uv));
    obj_draw_mats(o, c->at<s32>(24), 0x802AA898, c->at<u64>(8), type);
}
}  // namespace

void disp_obj2(MATRIX* m, u64 id, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8, f32 t1, f32 t2, u32 color,
               s32 blend, s32 mode) {
    MMX_BE_CHECK("disp_obj2(m)", m, 48, MMX_BE_MTX, kBeRead);
    trace_draw("obj2", id, g_obj[find_obj(id)].id == id, m, blend);
    cmd_st* c = alloc_cmd();
    c->func = draw_obj2;
    c->at<u64>(8) = id;
    c->at<s16>(16) = a3;
    c->at<s16>(18) = a4;
    c->at<s16>(20) = a5;
    c->at<s16>(22) = a6;
    c->at<s16>(24) = a7;
    c->at<s16>(26) = a8;
    c->at<f32>(28) = t1;
    c->at<f32>(32) = t2;
    c->at<MATRIX*>(36) = m;
    c->at<u32>(40) = color;
    c->at<s32>(44) = blend;
    c->at<s32>(48) = mode;
    if (blend == 17)
        entry_cmd(c, 23);
    else
        entry_cmd(c, blend >= 0 ? 19 : 8);
}

void disp_obj(MATRIX* m, u64 id, u32 color, s32 blend, s32 mode) {
    MMX_BE_CHECK("disp_obj(m)", m, 48, MMX_BE_MTX, kBeRead);
    trace_draw("obj", id, g_obj[find_obj(id)].id == id, m, blend);
    cmd_st* c = alloc_cmd();
    c->func = draw_obj;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = m;
    c->at<u32>(20) = color;
    c->at<s32>(24) = blend;
    c->at<s32>(28) = mode;
    if (blend < 0)
        entry_cmd(c, 8);
    else
        entry_cmd(c, blend == 17 ? 23 : 19);
}

u64 get_obj_id(s16 index) { return g_obj[index].id; }
void init_obj() {}

// ------------------------------------------------------------------ mdl

namespace {
// Adds the projected battle shadow texture (texture map 1) to a model.
void setup_shadow_projection(cmd_st* c, s32 stages) {
    set_current_texture2(123456789, 0, 1);
    MATRIX proj, tmp;
    if (gx_ws_on()) {
        // (port, native widescreen: the shadow pass drew the wider view, gx.h)
        const f32 x = ppc_fmuls(80.0f, gx_ws_width() / 640.0f);
        C_MTXLightFrustum(proj.m, -60.0f, 60.0f, -x, x, ppc_fmuls(g_persp, 0.25f), 0.5f, 0.5f, 0.5f, 0.5f);
    } else {
        C_MTXLightFrustum(proj.m, -60.0f, 60.0f, -80.0f, 80.0f, ppc_fmuls(g_persp, 0.25f), 0.5f, 0.5f, 0.5f, 0.5f);
    }
    mul_matrix(&proj, &g_battleShadow, &tmp);
    mul_matrix(&tmp, c->at<MATRIX*>(16), &proj);
    GXLoadTexMtxImm(proj.m, GX_TEXMTX0 + 3, GX_MTX3x4);
    GXSetNumTexGens(2);
    GXSetNumTevStages(static_cast<u8>(stages));
    s32 st = stages - 1;
    if (stages == 2) GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(st, 1, 1, 0xFF);
    GXSetTexCoordGen2(1, GX_MTX3x4, 0, GX_TEXMTX0 + 3, 0, GX_PTIDENTITY);
    GXSetTevColorIn(st, 8, 12, 15, 0);
    GXSetTevColorOp(st, 1, 0, 0, 1, 0);
    if (stages == 3)
        GXSetTevAlphaIn(st, 4, 7, 7, 0);
    else
        GXSetTevAlphaIn(st, 7, 7, 7, 0);
    GXSetTevAlphaOp(st, 0, 0, 0, 1, 0);
}

void mdl_world_matrix(cmd_st* c, MATRIX* out, s32 mode) {
    if (mode == 1) {
        MATRIX m = *c->at<MATRIX*>(16);
        trans_matrix(g_camPos.x, g_camPos.y, g_camPos.z, &m);
        mul_matrix(&g_view, &m, out);
    } else if (mode == -1) {
        set_render_state(3);
        set_render_state(6);
        mul_matrix(&g_winView, c->at<MATRIX*>(16), out);
    } else {
        mul_matrix(&g_view, c->at<MATRIX*>(16), out);
    }
}

void draw_mdl3(cmd_st* c) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(36));
    set_material(c->at<u32>(32), 1);
    MATRIX m;
    mdl_world_matrix(c, &m, c->at<s32>(20) ? 1 : 0);
    set_matrix(&m);
    s16 i = find_mdl(c->at<u64>(8));
    if (i == 159) return;
    MdlEntry& e = g_mdl[i];
    if (c->at<s32>(24) && c->at<s32>(36) == 16) setup_shadow_projection(c, 3);
    set_vertex_array(reinterpret_cast<VECTOR3D*>(e.pos), nullptr, reinterpret_cast<u32*>(e.color),
                     reinterpret_cast<VECTOR2D*>(e.uv));
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e.mats;
        for (s32 k = 0; k < e.matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            set_render_state(layer_state(0x802AA878, layer));
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            apply_material(mat, -1);
            u32 n = mat_count(mat);
            if (n <= 15000) {
                draw_poly(e.polys + 18 * mat_first(mat), 0, static_cast<s16>(n));
            } else {
                draw_poly(e.polys + 18 * mat_first(mat), 0, 15000);
                draw_poly(e.polys + 18 * (mat_first(mat) + 15000), 0, static_cast<s16>(n - 15000));
            }
        }
    }
    set_render_state(14);
}

void draw_mdl(cmd_st* c) {
    if (c->at<s32>(24) && !g_fxEnable) return;
    set_render_state(4);
    set_render_state(7);
    set_render_state(10);
    set_render_state(12);
    MATRIX m;
    mdl_world_matrix(c, &m, c->at<s32>(20));
    set_matrix(&m);
    s16 i = find_mdl(c->at<u64>(8));
    if (i == 159) return;
    MdlEntry& e = g_mdl[i];
    bool shadow = c->at<s32>(24) != 0;
    if (shadow) {
        if (g_shadowMode) {
            MATRIX s, inv, t;
            unit_matrix(&s);
            f32 sx = ppc_fdivs(6.25000029685907e-05f, g_shadowScale);
            // (port, native widescreen: the shadow pass drew the wider view, gx.h)
            if (gx_ws_on()) sx = ppc_fmuls(sx, 640.0f / gx_ws_width());
            scale_matrix(sx, ppc_fdivs(-8.928569877753034e-05f, g_shadowScale), 0.0f, &s);
            trans_matrix(0.5f, 0.5f, 1.0f, &s);
            inverse_matrix(c->at<MATRIX*>(16), &inv);
            mul_matrix(&inv, &g_shadowCam, &t);
            make_view_matrix(&t, &t);
            mul_matrix(&s, &t, &s);
            GXLoadTexMtxImm(s.m, GX_TEXMTX0, GX_MTX3x4);
            GXSetTexCoordGen2(0, GX_MTX3x4, 0, GX_TEXMTX0, 0, GX_PTIDENTITY);
        } else {
            setup_shadow_projection(c, 2);
        }
    }
    set_vertex_array(reinterpret_cast<VECTOR3D*>(e.pos), nullptr, reinterpret_cast<u32*>(e.color),
                     reinterpret_cast<VECTOR2D*>(e.uv));
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e.mats;
        for (s32 k = 0; k < e.matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            bool proj = shadow && g_shadowMode;
            set_render_state(proj ? 22 : layer_state(0x802AA858, layer));
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            u32 flags = mat_flags(mat);
            if (flags & 0x8000) {
                f32 u, v;
                get_ts_offset(static_cast<s16>((flags >> 8) & 0x7F), &u, &v);
                set_texel_offset(u, v);
            } else if (!proj) {
                set_texel_offset(0.0f, 0.0f);
            }
            if (proj) {
                set_current_texture(123456789, 0);
            } else if (flags & 0x800000) {
                s16 frame;
                get_ta_offset(static_cast<s16>((flags >> 16) & 0x7F), &frame);
                set_current_texture(mat_tex(mat), frame);
            } else {
                set_current_texture(mat_tex(mat), 0);
            }
            draw_tris_batched(e.polys, mat_first(mat), mat_count(mat));
        }
    }
    if (shadow) {
        if (g_shadowMode) {
            set_texel_offset(0.1f, 0.1f);
            set_texel_offset(0.0f, 0.0f);
        } else {
            GXSetNumTexGens(1);
            GXSetNumTevStages(1);
            set_render_state(14);
        }
    }
}

void draw_mdl_gyogan(cmd_st* c) {
    if (!g_fxEnable) return;
    set_render_state(4);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    MATRIX m;
    unit_matrix(&m);
    make_view_matrix(&m, &m);
    mul_matrix(&m, c->at<MATRIX*>(16), &m);
    set_matrix(&m);
    s16 i = find_mdl(c->at<u64>(8));
    if (i == 159) return;
    MdlEntry& e = g_mdl[i];
    set_vertex_array(reinterpret_cast<VECTOR3D*>(e.pos), nullptr, reinterpret_cast<u32*>(e.color),
                     reinterpret_cast<VECTOR2D*>(e.uv));
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e.mats;
        for (s32 k = 0; k < e.matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            bool proj = c->at<s32>(24) && g_shadowMode;
            set_render_state(proj ? 22 : layer_state(0x802AA838, layer));
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            u32 flags = mat_flags(mat);
            f32 u = 0.0f, v = 0.0f;
            if (flags & 0x8000) {
                get_ts_offset(static_cast<s16>((flags >> 8) & 0x7F), &u, &v);
                set_texel_offset(u, v);
            } else {
                set_texel_offset(0.0f, 0.0f);
            }
            if (proj || !(flags & 0x800000)) {
                set_current_texture(123456789, 0);
                if (gx_ws_on()) {
                    // (port, native widescreen: the frame copy holds the wider view and the lens stays
                    // over the centred 640 columns, so the model's s coordinates, made for a 640 wide
                    // copy, map to s' = (640 (s + u) + side) / width; gx.h)
                    const f32 w = gx_ws_width();
                    MATRIX t;
                    unit_matrix(&t);
                    t.m[0][0] = 640.0f / w;
                    t.m[0][3] = (640.0f * u + gx_ws_off()) / w;
                    t.m[1][3] = v;
                    GXLoadTexMtxImm(t.m, GX_TEXMTX0 + 3, GX_MTX2x4);
                    GXSetTexCoordGen2(0, GX_MTX2x4, 4, GX_TEXMTX0 + 3, 0, GX_PTIDENTITY);
                    G<s32>(0x805ABBBC) = 1;  // set_texel_offset's mode (g_texelOffsetMode): matrix in use
                }
            } else {
                s16 frame;
                get_ta_offset(static_cast<s16>((flags >> 16) & 0x7F), &frame);
                set_current_texture(mat_tex(mat), frame);
            }
            draw_poly(e.polys + 18 * mat_first(mat), 0, static_cast<s16>(mat_count(mat)));
        }
    }
}
}  // namespace

void draw_mdl2(cmd_st* c);
void draw_mdl2_billboard(cmd_st* c);

void disp_mdl3(MATRIX* m, u64 id, u32 color, s32 blend, s32 a5, s32 a6, s32 a7) {
    MMX_BE_CHECK("disp_mdl3(m)", m, 48, MMX_BE_MTX, kBeRead);
    trace_draw("mdl3", id, find_mdl(id) != 159, m, blend);
    cmd_st* c = alloc_cmd();
    c->func = blend == 14 ? draw_mdl : draw_mdl3;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = m;
    c->at<u32>(32) = color;
    c->at<s32>(36) = blend;
    c->at<s32>(20) = a5;
    c->at<s32>(24) = a6;
    c->at<s32>(28) = a7;
    if (a7 == -1)
        entry_cmd(c, 27);
    else if (a7 == -2)
        entry_cmd(c, 10);
    else
        entry_cmd(c, (blend == 17 || blend == 14) ? 22 : 19);
}

void disp_mdl2_billboard(MATRIX* m, u64 id, u32 color, s32 a4, s32 blend, s32 a6, f32 a7, f32 a8, s16 a9) {
    MMX_BE_CHECK("disp_mdl2_billboard(m)", m, 48, MMX_BE_MTX, kBeRead);
    trace_draw("mdl2b", id, find_mdl(id) != 159, m, blend);
    cmd_st* c = alloc_cmd();
    c->func = draw_mdl2_billboard;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = m;
    c->at<u32>(20) = color;
    c->at<s32>(24) = a4;
    c->at<s32>(28) = blend;
    c->at<s32>(32) = a6;
    c->at<f32>(36) = a7;
    c->at<f32>(40) = a8;
    c->at<s16>(44) = a9;
    if (c->at<s32>(32) < 0)
        entry_cmd(c, 10);
    else if (blend == 17)
        entry_cmd(c, 22);
    else
        entry_cmd(c, blend >= 0 ? 19 : 8);
}

void trans_matrix2(f32 x, f32 y, f32 z, MATRIX* m) {
    MMX_BE_CHECK("trans_matrix2(m)", m, 48, nullptr, kBeWrite);
    m->m[0][3] = x;
    m->m[1][3] = y;
    m->m[2][3] = z;
}

void disp_mdl2(MATRIX* m, u64 id, u32 color, s32 a4, s32 blend, s32 a6, f32 a7, f32 a8, s16 a9) {
    MMX_BE_CHECK("disp_mdl2(m)", m, 48, MMX_BE_MTX, kBeRead);
    trace_draw("mdl2", id, find_mdl(id) != 159, m, blend);
    cmd_st* c = alloc_cmd();
    c->func = draw_mdl2;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = m;
    c->at<u32>(20) = color;
    c->at<s32>(24) = a4;
    c->at<s32>(28) = blend;
    c->at<s32>(32) = a6;
    c->at<f32>(36) = a7;
    c->at<f32>(40) = a8;
    c->at<s16>(44) = a9;
    if (blend <= 100) {
        if (a6 == 3)
            entry_cmd(c, 17);
        else if (blend == 17)
            entry_cmd(c, 22);
        else
            entry_cmd(c, blend >= 0 ? 19 : 8);
    } else {
        c->at<s32>(28) = blend - 100;
        entry_cmd(c, 16);
    }
}

void disp_mdl_gyogan(MATRIX* m, u64 id) {
    MMX_BE_CHECK("disp_mdl_gyogan(m)", m, 48, MMX_BE_MTX, kBeRead);
    cmd_st* c = alloc_cmd();
    c->func = draw_mdl_gyogan;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = m;
    c->at<s32>(20) = 0;
    c->at<s32>(24) = 0;
    entry_cmd(c, 16);
}

void disp_mdl(MATRIX* m, u64 id, s32 mode, s32 shadow, s32 prio) {
    MMX_BE_CHECK("disp_mdl(m)", m, 48, MMX_BE_MTX, kBeRead);
    trace_draw("mdl", id, find_mdl(id) != 159, m, prio);
    cmd_st* c = alloc_cmd();
    c->func = draw_mdl;
    c->at<u64>(8) = id;
    c->at<MATRIX*>(16) = m;
    c->at<s32>(20) = mode;
    c->at<s32>(24) = shadow;
    c->at<s32>(28) = prio;
    if (prio == -1)
        entry_cmd(c, 21);
    else if (prio == -2)
        entry_cmd(c, 19);
    else if (mode == 1)
        entry_cmd(c, 29);
    else if (mode == -1)
        entry_cmd(c, 8);
    else
        entry_cmd(c, shadow ? 19 : 22);
}

MdlEntry* get_mdl_array(u64 id) { return &g_mdl[find_mdl(id)]; }
u64 get_mdl_id(s16 index) { return g_mdl[index].id; }
void init_mdl() {}
