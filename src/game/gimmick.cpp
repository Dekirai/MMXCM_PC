// gimmick.o: field parts (doors, portals, triggers, item boxes, lifts ...).
#include "game/gimmick.h"

#include "game/field.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

namespace {
// Door models per door type: kind, model, second model, glow model, glow
// color when locked / open.
const u8* door_type(s32 type) { return gc<u8>(0x8028C128) + 24 * type; }

bool flag_or_none(s32 flag) { return flag < 0 || check_flag(static_cast<s16>(flag)); }

// Glow pulse over 120 frames.
s16 pulse120(s16& counter) {
    counter = static_cast<s16>((counter + 1) % 120);
    return counter <= 60 ? counter : static_cast<s16>(60 - (counter - 60));
}

void place(MATRIX* m, f32 dx, f32 dy, s16 yaw, f32 x, f32 y, f32 z) {
    unit_matrix(m);
    trans_matrix(dx, dy, 0.0f, m);
    rot_y_matrix(yaw, m);
    trans_matrix(x, y, z, m);
}

// Door panels: kind 0 slides up, 1 slides left, 2 slides right, 3 splits.
template <typename Draw>
void draw_door_panels(s32 kind, f32 open, s16 yaw, f32 x, f32 y, f32 z, MATRIX* m0, MATRIX* m1, Draw draw) {
    switch (kind) {
    case 0:
        place(m0, 0.0f, -open, yaw, x, y, z);
        draw(m0, 0);
        break;
    case 1:
        place(m0, -open, 0.0f, yaw, x, y, z);
        draw(m0, 0);
        break;
    case 2:
        place(m0, open, 0.0f, yaw, x, y, z);
        draw(m0, 0);
        break;
    case 3:
        place(m0, -open, 0.0f, yaw, x, y, z);
        draw(m0, 0);
        place(m1, open, 0.0f, yaw, x, y, z);
        draw(m1, 1);
        break;
    default: break;
    }
}

// ------------------------------------------------------------------ door
// +40 kind, +44 pos, +56 open, +60 speed, +64 open max, +68/+72 glow colors,
// +76 yaw, +80/+128 panel matrices, +176 glow matrix, +224 CLG_RECT,
// +248.. model names, +260/+262 scl sections, +264 lock flag, +268 message,
// +272 message index, +284 MINIMAP_TBL, +348 visible, +352 pulse.
void door(task_st* t) {
    f32& x = t->at<f32>(44);
    f32& z = t->at<f32>(52);
    f32& open = t->at<f32>(56);
    if (!g_pauseCount) {
        switch (static_cast<u8>(t->mode)) {
        case 0:
            if (get_distance(x, z) < 3000.0f && !g_word21AC) {
                if (flag_or_none(t->at<s32>(264))) {
                    VECTOR3D pos{x, t->at<f32>(48), z};
                    Se_On(0, t->at<s32>(40) == 3 ? 71 : 37, &pos);
                    g_sclCur = t->at<s16>(260);
                    g_sclNext = t->at<s16>(262);
                    g_word21AC = 1;
                    ++t->mode;
                } else if (get_distance(x, z) < 1000.0f) {
                    g_plMode = 2;
                    g_plStep = 0;
                    t->child_done = 0;
                    make_kaiwawin(name2id(ptr<char>(t->at<u32>(268))), t->at<s16>(272), t);
                    t->mode = 4;
                }
            }
            break;
        case 1:
            if (!t->at<s32>(40) && open >= t->at<f32>(64) - 1000.0f) remove_clg_rect(&t->at<CLG_RECT>(224));
            open = open + t->at<f32>(60);
            if (open >= t->at<f32>(64)) {
                open = t->at<f32>(64);
                remove_clg_rect(&t->at<CLG_RECT>(224));
                ++t->mode;
            }
            break;
        case 2:
            if (get_distance(x, z) > 4000.0f) {
                VECTOR3D pos{x, t->at<f32>(48), z};
                Se_On(0, t->at<s32>(40) == 3 ? 72 : 38, &pos);
                ++t->mode;
            }
            break;
        case 3:
            open = -(2.0f * t->at<f32>(60) - open);
            if (open <= 0.0f) {
                open = 0.0f;
                g_sclNext = -1;
                s16 yaw = t->at<s16>(76);
                if (yaw == 0)
                    g_sclCur = g_plZ >= z ? t->at<s16>(262) : t->at<s16>(260);
                else if (yaw == 0x4000)
                    g_sclCur = g_plX >= x ? t->at<s16>(262) : t->at<s16>(260);
                g_word21AC = 0;
                entry_clg_rect(&t->at<CLG_RECT>(224));
                t->at<s32>(36) = 0;
                t->mode = 10;
            }
            break;
        case 4:
            if (t->child_done) {
                g_plMode = 0;
                g_plStep = 0;
                ++t->mode;
            }
            break;
        case 5:
            if (get_distance(x, z) > 1500.0f) t->mode = 0;
            break;
        case 10:
            if (t->at<s32>(36)++ == 9) t->mode = 0;
            break;
        default: break;
        }
        ++t->at<s32>(32);
        t->at<CLG_RECT>(224).hit = 0;
    }
    // Hide the door while the camera stands in its frame.
    bool visible = true;
    if (g_plMode <= 1 && (t->mode == 3 || t->mode == 10)) {
        s16 yaw = t->at<s16>(76);
        f32 dx = g_eyeX - x, dz = g_eyeZ - z;
        if (yaw == 0x4000 ? (dx >= -1500.0f && dx <= 1500.0f) : (yaw == 0 && dz >= -1500.0f && dz <= 1500.0f))
            visible = false;
    }
    if (!visible) return;
    if (t->at<s32>(348)) {
        draw_door_panels(t->at<s32>(40), open, t->at<s16>(76), x, t->at<f32>(48), z, &t->at<MATRIX>(80),
                         &t->at<MATRIX>(128), [&](MATRIX* m, s32 k) {
                             disp_mdl(m, name2id(ptr<char>(t->at<u32>(248 + 4 * k))), 0, 0, 0);
                         });
    }
    u32 glow = flag_or_none(t->at<s32>(264)) ? t->at<u32>(72) : t->at<u32>(68);
    MATRIX& gm = t->at<MATRIX>(176);
    unit_matrix(&gm);
    rot_y_matrix(t->at<s16>(76), &gm);
    trans_matrix(x, t->at<f32>(48), z, &gm);
    if (t->at<u32>(256)) {
        s16 p = pulse120(t->at<s16>(352));
        disp_mdl2(&gm, name2id(ptr<char>(t->at<u32>(256))), set_rgba(glow, p), 4, 20, 0, 0.0f, 0.0f, 0);
    }
    s32 flag = t->at<s32>(264);
    t->at<s16>(288) = (flag == -1 || check_flag(static_cast<s16>(flag))) ? 2 : 3;
}

// Decorative double door (always closed).
void door2(task_st* t) {
    MATRIX& m = t->at<MATRIX>(60);
    unit_matrix(&m);
    rot_y_matrix(static_cast<s16>((t->at<s16>(56) << 14) + 0x8000), &m);
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), &m);
    for (const char* name : {"door02", "door02_1", "door02_2", "door02_3"}) disp_mdl(&m, name2id(name), 0, 0, 0);
}

// ---------------------------------------------------------------- portal
// Area exit: +40 kind, +44 pos, +56 open, +68 floor color, +72/+76 glow
// colors, +80 direction (0..3), +82 rect yaw, +84/+132 panels, +180 glow,
// +228 CLG_RECT, +252.. model names, +264 destination (>= 0: field code,
// < 0: script), +268 lock flag, +272 message, +276 message index,
// +280 MINIMAP_TBL, +352 visible, +356 pulse, +358 door type.
void portal(task_st* t) {
    f32 x = t->at<f32>(44), z = t->at<f32>(52);
    f32& open = t->at<f32>(56);
    CLG_RECT& rect = t->at<CLG_RECT>(228);
    if (!g_pauseCount) {
        switch (static_cast<u8>(t->mode)) {
        case 0:
            if (!rect.hit) break;
            if (t->at<s16>(268) == -1 || check_flag(t->at<s16>(268))) {
                s32 dest = t->at<s32>(264);
                if (dest >= 0) {
                    g_gameMode2 = dest;
                    last_door_flg_on();
                } else {
                    make_script(static_cast<s16>(-dest), t);
                }
                if (t->at<s16>(358) != 88) Se_On(0, 45, nullptr);
                switch (t->at<s16>(80)) {
                case 0:
                    g_plX = x;
                    g_plYaw = static_cast<s16>(0x8000);
                    break;
                case 1:
                    g_plZ = z;
                    g_plYaw = -16384;
                    break;
                case 2:
                    g_plX = x;
                    g_plYaw = 0;
                    break;
                case 3:
                    g_plZ = z;
                    g_plYaw = 0x4000;
                    break;
                default: break;
                }
                g_plMode = 2;
                g_plStep = 0;
                ++t->mode;
            } else {
                g_plMode = 2;
                g_plStep = 0;
                t->child_done = 0;
                make_kaiwawin(name2id(ptr<char>(t->at<u32>(272))), t->at<s16>(276), t);
                t->mode = 4;
            }
            break;
        case 1:
            open = open + t->at<f32>(60);
            if (open >= t->at<f32>(64)) {
                open = t->at<f32>(64);
                g_plTargetX = x;
                g_plTargetZ = z;
                g_plCollide = 0;
                g_plMode = 3;
                g_plStep = 0;
                set_fade_out();
                ++t->mode;
            }
            break;
        case 2:
            if (!check_fade()) {
                t->parent->child_done = 1;
                ++t->mode;
            }
            break;
        case 4:
            if (t->child_done) {
                g_plMode = 0;
                g_plStep = 0;
                ++t->mode;
            }
            break;
        case 5:
            if (!rect.hit) t->mode = 0;
            break;
        default: break;
        }
        rect.hit = 0;
    }
    if (t->at<s32>(352)) {
        u32 color = t->at<u32>(68);
        draw_door_panels(t->at<s16>(40), open, t->at<s16>(82), x, t->at<f32>(48), z, &t->at<MATRIX>(84),
                         &t->at<MATRIX>(132), [&](MATRIX* m, s32 k) {
                             disp_mdl2(m, name2id(ptr<char>(t->at<u32>(252 + 4 * k))), color, 4, 17, 0, 0.0f, 0.0f, 0);
                         });
    }
    s16 lock = t->at<s16>(268);
    u32 glow = (lock < 0 || check_flag(lock)) ? t->at<u32>(76) : t->at<u32>(72);
    MATRIX& gm = t->at<MATRIX>(180);
    unit_matrix(&gm);
    rot_y_matrix(t->at<s16>(82), &gm);
    trans_matrix(x, t->at<f32>(48), z, &gm);
    if (t->at<u32>(260)) {
        s16 p = pulse120(t->at<s16>(356));
        disp_mdl2(&gm, name2id(ptr<char>(t->at<u32>(260))), set_rgba(glow, p), 4, 20, 0, 0.0f, 0.0f, 0);
    }
    // Exit camera: side view of the door while the player walks through.
    s32 side = -30;
    const u8* tbl = gc<u8>(0x8024C0B4);
    for (s32 i = 0; i < 56; ++i) {
        s32 v = rds32(tbl + 4 * i);
        if (t->at<s32>(264) != v) continue;
        side = (v == 134725 || v == -384 || v == -383 || v == -477 || v == -478) ? 0 : 30;
        break;
    }
    u8 mode = t->mode;
    if (mode > 0 && mode < 4) {
        MATRIX base, cam;
        unit_matrix(&base);
        rot_y_matrix(static_cast<s16>(t->at<s16>(80) << 14), &base);
        trans_matrix(x, t->at<f32>(48), z, &base);
        unit_matrix(&cam);
        trans_matrix(0.0f, 0.0f, -4000.0f, &cam);
        rot_x_matrix(-3640, &cam);
        rot_y_matrix(static_cast<s16>(static_cast<s32>(static_cast<f64>(side << 16) / 360.0) + 0x8000), &cam);
        trans_matrix(0.0f, -1000.0f, 0.0f, &cam);
        mul_matrix(&base, &cam, &cam);
        set_camera(&cam, 448.0f / (2.0f * get_tan(5006)));
    }
    t->at<s16>(284) = lock != -1 && !check_flag(lock);
}

// ------------------------------------------------------------- triggers

// Floor trigger: runs script +60 while the player stands in the rectangle.
void floortrg(task_st* t) {
    if (g_pauseCount || t->at<s16>(40)) return;
    bool inside = check_on(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56));
    if (t->mode == 1) {
        if (t->child_done && !inside) --t->mode;
    } else if (t->mode == 0 && inside) {
        t->child_done = 0;
        make_script(t->at<s16>(60), t);
        ++t->mode;
    }
}

// Wall trigger: a lock-on point; pressing A on it runs script +56.
void walltrg(task_st* t) {
    if (g_pauseCount) return;
    f32 x = t->at<f32>(44), z = t->at<f32>(52);
    if (t->at<s16>(40) != 1 || get_distance(x, z) < 1000.0f)
        entry_lockon(nullptr, &t->at<f32>(44), &t->at<f32>(48), &t->at<f32>(52), &t->at<s32>(60));
    s8 m = t->mode;
    if (m == 1) {
        if (g_plMode == 2) {
            t->child_done = 0;
            make_script(t->at<s16>(56), t);
            ++t->mode;
        }
    } else if (m >= 1) {
        if (m < 3 && t->child_done) {
            t->at<s32>(60) = 0;
            g_plMode = 0;
            g_plStep = 0;
            t->mode = 0;
        }
    } else if (m >= 0 && t->at<s32>(60) == 1) {
        g_plTargetYaw = get_atan2(x - g_plX, z - g_plZ);
        g_plMode = 5;
        g_plStep = 0;
        ++t->mode;
    }
}
}  // namespace

f32 get_distance(f32 x, f32 z) {
    f32 dx = g_plX - x, dz = g_plZ - z;
    return get_sqrt(dx * dx + dz * dz);
}

s32 check_on(f32 x0, f32 z0, f32 x1, f32 z1) {
    if (g_plX < x0 || g_plZ < z0) return 0;
    return g_plX <= x1 && g_plZ <= z1;
}

void make_door(u8* info, task_st* parent) {
    task_st* t = make_task(door, parent, 0x24260000u);
    const u8* type = door_type(rds32(info));
    t->at<s32>(40) = rds32(type);
    t->at<u32>(248) = rd32(type + 4);
    t->at<u32>(252) = rd32(type + 8);
    t->at<u32>(256) = rd32(type + 12);
    t->at<u32>(68) = rd32(type + 16);
    t->at<u32>(72) = rd32(type + 20);
    t->at<f32>(64) = t->at<s32>(40) ? 1990.0f : 2990.0f;
    t->at<f32>(60) = 200.0f;
    f32 x = rdf32(info + 4), z = rdf32(info + 8);
    t->at<f32>(44) = x;
    t->at<f32>(52) = z;
    clg_floor_check(x, z, &t->at<f32>(48), nullptr, nullptr);
    t->at<f32>(48) = t->at<f32>(48) + 50.0f;
    s16 yaw = rds16(info + 12);
    t->at<s16>(76) = yaw;
    CLG_RECT& r = t->at<CLG_RECT>(224);
    r.disabled = 2;
    r.hit = 0;
    if (yaw == 0) {
        r.x0 = x - 2000.0f;
        r.y0 = z - 500.0f;
        r.x1 = 2000.0f + x;
        r.y1 = 500.0f + z;
    } else if (yaw == 0x4000) {
        r.x0 = x - 500.0f;
        r.y0 = z - 2000.0f;
        r.x1 = 500.0f + x;
        r.y1 = 2000.0f + z;
    }
    t->at<s16>(260) = rds16(info + 24);
    t->at<s16>(262) = rds16(info + 26);
    t->at<s32>(264) = rds32(info + 28);
    t->at<u32>(268) = rd32(info + 32);
    t->at<s16>(272) = rds16(info + 36);
    t->at<s32>(32) = 0;
    t->at<s16>(352) = 0;
    if (get_distance(x, z) <= 3000.0f && flag_or_none(t->at<s32>(264))) {
        g_sclCur = t->at<s16>(260);
        g_sclNext = t->at<s16>(262);
        g_word21AC = 1;
        t->at<f32>(56) = t->at<f32>(64);
        t->mode = 2;
    } else {
        t->at<f32>(56) = 0.0f;
        entry_clg_rect(&r);
        t->mode = 0;
    }
    t->at<s32>(348) = !(g_gameMode == 4 && rds16(info + 38));
    s32 flag = t->at<s32>(264);
    t->at<s16>(288) = (flag == -1 || check_flag(static_cast<s16>(flag))) ? 2 : 3;
    t->at<s16>(284) = 0;
    t->at<f32>(292) = x;
    t->at<f32>(296) = z;
    t->at<s16>(286) = yaw == 0x4000;
    entry_minimap_tbl(&t->at<u8>(284));
}

void make_door2(u8* info, task_st* parent) {
    task_st* t = make_task(door2, parent, 0x24260000u);
    t->at<s32>(40) = rds32(info);
    t->at<f32>(44) = rdf32(info + 4);
    t->at<f32>(48) = rdf32(info + 8);
    t->at<f32>(52) = rdf32(info + 12);
    t->at<s16>(56) = rds16(info + 16);
    t->mode = 0;
    t->at<u8>(25) = 0;
}

void make_portal(u8* info, task_st* parent) {
    task_st* t = make_task(portal, parent, 0x24260000u);
    s16 typeIndex = rds16(info);
    const u8* type = door_type(typeIndex);
    t->at<s16>(40) = static_cast<s16>(rds32(type));
    t->at<s16>(358) = typeIndex;
    t->at<u32>(252) = rd32(type + 4);
    t->at<u32>(256) = rd32(type + 8);
    t->at<u32>(260) = rd32(type + 12);
    t->at<u32>(72) = rd32(type + 16);
    t->at<u32>(76) = rd32(type + 20);
    t->at<f32>(56) = 0.0f;
    t->at<f32>(64) = t->at<s16>(40) ? 1990.0f : 2990.0f;
    t->at<f32>(60) = 100.0f;
    s16 dir = rds16(info + 34);
    t->at<s16>(80) = dir;
    f32 x = rdf32(info + 4), z = rdf32(info + 8);
    t->at<f32>(44) = x;
    t->at<f32>(52) = z;
    s16 a = static_cast<s16>(dir << 14);
    clg_floor_check(x + 1000.0f * get_sin(a), z + 1000.0f * get_cos(a), &t->at<f32>(48), nullptr, &t->at<u32>(68));
    // Tint the door with the lit floor color in front of it.
    u32 fc = t->at<u32>(68);
    auto channel = [](u32 c) {
        s32 v = (static_cast<s16>(static_cast<s32>(4.0f * static_cast<f32>(c))) + 1530) / 10;
        return v > 255 ? 255 : (v < 0 ? 0 : v);
    };
    t->at<u32>(68) = (static_cast<u32>(channel((fc >> 8) & 0xFF)) << 8) |
                     (static_cast<u32>(channel(fc >> 24)) << 24) |
                     (static_cast<u32>(channel((fc >> 16) & 0xFF)) << 16) | 0xFF;
    t->at<f32>(48) = t->at<f32>(48) + 50.0f;
    f32 depth = t->at<s16>(40) == 3 ? 2000.0f : 1000.0f;
    f32 ox = 500.0f * get_sin(a), oz = 500.0f * get_cos(a);
    CLG_RECT& r = t->at<CLG_RECT>(228);
    r.disabled = 2;
    r.hit = 0;
    if (dir == 0 || dir == 2) {
        r.x0 = (x + ox) - depth;
        r.y0 = (z + oz) - 500.0f;
        r.x1 = depth + (x + ox);
        r.y1 = 500.0f + (z + oz);
        t->at<s16>(82) = 0;
    } else if (dir == 1 || dir == 3) {
        r.x0 = (x + ox) - 500.0f;
        r.y0 = (z + oz) - depth;
        r.x1 = 500.0f + (x + ox);
        r.y1 = depth + (z + oz);
        t->at<s16>(82) = 0x4000;
    }
    entry_clg_rect(&r);
    t->at<s32>(264) = rds32(info + 20);
    t->at<s16>(268) = rds16(info + 24);
    t->at<u32>(272) = rd32(info + 28);
    t->at<s16>(276) = rds16(info + 32);
    t->at<s32>(352) = !(g_gameMode == 4 && rds16(info + 36));
    t->mode = 0;
    t->at<s16>(356) = 0;
    s16 lock = t->at<s16>(268);
    t->at<s16>(284) = lock != -1 && !check_flag(lock);
    t->at<s16>(280) = 0;
    t->at<f32>(288) = x + ox;
    t->at<f32>(292) = z + oz;
    t->at<s16>(282) = dir;
    entry_minimap_tbl(&t->at<u8>(280));
}

void make_floortrg(u8* info, task_st* parent) {
    task_st* t = make_task(floortrg, parent, 0x24260000u);
    t->at<s16>(40) = rds16(info);
    t->at<f32>(44) = rdf32(info + 4);
    t->at<f32>(48) = rdf32(info + 8);
    t->at<f32>(52) = rdf32(info + 12);
    t->at<f32>(56) = rdf32(info + 16);
    t->at<s16>(60) = rds16(info + 20);
    t->mode = 0;
}

void make_walltrg(u8* info, task_st* parent) {
    s16 flag = rds16(info + 18);
    if (flag != -1 && check_flag(flag)) return;
    task_st* t = make_task(walltrg, parent, 0x24260000u);
    t->at<s16>(40) = rds16(info);
    t->at<f32>(44) = rdf32(info + 4);
    t->at<f32>(48) = rdf32(info + 8);
    t->at<f32>(52) = rdf32(info + 12);
    t->at<s16>(56) = rds16(info + 16);
    t->at<s32>(60) = 0;
    t->mode = 0;
}

// ------------------------------------------------------------- stoppers
// Blocking rectangles: +40 kind, +44 center, +52 CLG_RECT, +76 script,
// +78 flag (cleared when set), +80 effect handle, +84 matrix, +132 floor color.
namespace {
void stopper(task_st* t) {
    s32 kind = t->at<s32>(40);
    CLG_RECT& rect = t->at<CLG_RECT>(52);
    f32 x = t->at<f32>(44), z = t->at<f32>(48);
    if (!g_pauseCount) {
        s16 flag = t->at<s16>(78);
        if (flag >= 0 && check_flag(flag)) {
            rect.hit = 0;
            remove_clg_rect(&rect);
            if (kind == 3) t->at<s32>(80) = 1;
        }
        if (t->mode == 1) {
            if (t->child_done && !rect.hit) --t->mode;
        } else if (t->mode == 0 && t->at<s16>(76) >= 0 && rect.hit) {
            t->child_done = 0;
            make_script(t->at<s16>(76), t);
            ++t->mode;
        }
        if (kind == 5 && get_distance(x, z) < 1500.0f && g_plMode == 1 && g_plStep == 2 && check_flag(1943)) {
            // Dash through a rock.
            remove_clg_rect(&rect);
            f32 y;
            clg_floor_check(x, z, &y, nullptr, nullptr);
            make_efc(541, nullptr, 0, 0, t, x, y, z, 1.0f);
            flag_on(t->at<s16>(78));
            kill_task(t);
            return;
        }
        rect.hit = 0;
    } else if (kind < 4) {
        return;
    }
    MATRIX& m = t->at<MATRIX>(84);
    f32 y;
    switch (kind) {
    case 4: {
        s16 flag = t->at<s16>(78);
        if (flag >= 0 && check_flag(flag)) break;
        unit_matrix(&m);
        clg_floor_check(x, z, &y, nullptr, nullptr);
        f32 w = rect.y0 - rect.y1, h = rect.x0 - rect.x1;
        if ((h < 0.0f ? -h : h) < (w < 0.0f ? -w : w)) rot_y_matrix(0x4000, &m);
        trans_matrix(x, y, z, &m);
        disp_mdl(&m, name2id("s00m01"), 0, 0, -1);
        break;
    }
    case 5:
        clg_floor_check(x, z, &y, nullptr, nullptr);
        unit_matrix(&m);
        scale_matrix(0.8f, 1.0f, 0.8f, &m);
        trans_matrix(x, y, z, &m);
        disp_mdl2(&m, name2id("iwa_0"), t->at<u32>(132), 3, 17, 0, 0.0f, 0.0f, 0);
        break;
    case 6:
        clg_floor_check(x, z, &y, nullptr, nullptr);
        unit_matrix(&m);
        scale_matrix(1.0f, 1.0f, 1.0f, &m);
        trans_matrix(x, y, z, &m);
        if (!check_flag(t->at<s16>(78)))
            disp_mdl2(&m, name2id("cube"), 0x80800080u, 3, 17, 0, 0.0f, 0.0f, 0);
        break;
    case 7:
        clg_floor_check(x, z, &y, nullptr, nullptr);
        unit_matrix(&m);
        rot_y_matrix(0x4000, &m);
        trans_matrix(x, y, z, &m);
        if (!check_flag(t->at<s16>(78)) || g_gameMode == 4) disp_mdl(&m, name2id("s00m03"), 0, 0, -1);
        break;
    default: break;
    }
}

// ------------------------------------------------------------ item boxes

// "Got item" panels sliding in on the left (10 slots of 120 bytes).
struct ItemPanel {
    s16 active;    // +0
    s16 kind;      // +2  item box kind (3 = could not take)
    s32 item;      // +4  item code (category << 16 | index)
    s16 timer;     // +8
    s16 step;      // +10
    f32 x, y;      // +12
    s16 w, angle;  // +20
    POLY_DIRECT quad[4];  // +24 (sprite scratch)
};
static_assert(sizeof(ItemPanel) == 120);
MMX_BSS(ItemPanel[10], g_itemPanels, 0x804A1BA0);
MMX_BSS(s32, g_itemPanelNext, 0x805ABBE0);
MMX_BSS(s32, g_itemPanelCount, 0x805ABBE4);

void add_item_panel(s32 item, s16 kind) {
    if (!g_itemPanelCount) g_itemPanelNext = 0;
    s32 i = g_itemPanelNext;
    if (i >= 10) return;
    ++g_itemPanelNext;
    ItemPanel& p = g_itemPanels[i];
    p.item = item;
    p.kind = kind;
    p.active = 1;
    ++g_itemPanelCount;
    if (i + 1 < 10) g_itemPanels[i + 1].step = 0;
}

// Dictionary of an item category (-1: none, -2/-1 special names).
s32 item_dic(s32 item) {
    switch (item & 0xF0000) {
    case 0x00000: return 3;
    case 0x10000: return 4;
    case 0x20000: return 5;
    case 0x30000: return 11;
    case 0x40000: return 12;
    case 0x50000: return -1;
    case 0x60000: return -2;
    case 0x70000: return 2;
    case 0x80000: return 13;
    default: return -1;
    }
}

void move_ibg_panel() {
    s32 y = 16;
    for (ItemPanel& p : g_itemPanels) {
        if (p.active == 1) {
            switch (p.step) {
            case 0:
                p.x = -288.0f;
                p.y = static_cast<f32>(y);
                p.w = 288;
                p.angle = 0;
                p.timer = 0;
                ++p.step;
                break;
            case 1:
                p.x = p.x + 20.0f;
                if (p.x >= 34.0f) {
                    if (p.kind != 3) Se_On(0, 11, nullptr);
                    p.x = 34.0f;
                    p.timer = 120;
                    ++p.step;
                }
                break;
            case 2:
                if (!p.timer--) p.step = p.kind == 3 ? 3 : 4;
                break;
            case 3:
                p.x = p.x - 20.0f;
                if (p.x <= -288.0f) {
                    p.x = -288.0f;
                    p.step = 10;
                }
                break;
            case 4:
                p.angle = static_cast<s16>(p.angle + 3);
                if (p.angle >= 90) {
                    p.angle = 90;
                    p.step = 10;
                }
                break;
            case 10:
                p.active = 0;
                p.step = 0;
                --g_itemPanelCount;
                break;
            default: break;
            }
        }
        y += 40;
    }
}

void disp_ibg_panel() {
    for (s32 i = 0; i < 10; ++i) {
        ItemPanel& p = g_itemPanels[i];
        if (p.active != 1) continue;
        s32 alpha = p.kind == 3 ? 128 : 255;
        disp_sprite_custom3(p.quad, static_cast<s16>(p.x), static_cast<s16>(p.y), p.w, 32,
                            static_cast<s16>(static_cast<s32>(static_cast<f64>(p.angle << 16) / 360.0)), 58, 0,
                            0xFFFFFFFFu, 6);
        if (p.step >= 4) continue;
        u32 cat = static_cast<u32>(p.item) & 0xF0000;
        s32 dic = item_dic(p.item);
        u16 index = static_cast<u16>(p.item);
        s16 ix = static_cast<s16>(p.x - 8.0f), iy = static_cast<s16>(4.0f + p.y);
        s16 tx = static_cast<s16>(8.0f + (24.0f + p.x));
        auto icon = [&](s16 pattern) { disp_sprite(ix, iy, pattern, 0xFFFFFFFFu, 17, 5, nullptr); };
        bool failed = p.kind == 3;
        switch (cat) {
        case 0x00000: icon(failed ? 1003 : 997); break;
        case 0x10000: icon(failed ? 1003 : 994); break;
        case 0x20000: icon(failed ? 1003 : 996); break;
        case 0x30000: icon(failed ? 1003 : 995); break;
        case 0x40000: icon(failed ? 1003 : 1000); break;
        case 0x70000: icon(failed ? 1003 : 998); break;
        case 0x80000: icon(failed ? 1003 : (index < 50 || index > 199 ? 1002 : 1004)); break;
        case 0x50000:  // money
            icon(failed ? 1003 : 999);
            set_string_num(i + 80, index);
            disp_mes2(tx, iy, name2id("common"), static_cast<s16>(i + 30), 0, 255, 5, 24, 24);
            break;
        case 0x60000:  // force metal energy
            icon(failed ? 1003 : 1001);
            set_string_num(i + 90, index);
            disp_mes2(tx, iy, name2id("common"), static_cast<s16>(i + 40), 0, 255, 5, 24, 24);
            break;
        default: break;
        }
        if (dic >= 0) disp_dic(tx, iy, dic, index, 0, alpha, 5);
    }
}

void itembox_get(task_st* t) {
    if (g_pauseCount) return;
    move_ibg_panel();
    disp_ibg_panel();
    (void)t;
}

// +40 kind, +60 pos, +72 matrix, +120 color, +124 CLG_RECT, +150 flag,
// +152 MINIMAP_TBL, +216 closed, +220 item.
void itembox(task_st* t) {
    f32 x = t->at<f32>(60), z = t->at<f32>(68);
    if (!g_pauseCount) {
        s8 m = t->mode;
        if (m == 1) {
            make_efc(49, nullptr, reinterpret_cast<s32>(&t->at<u8>(40)), 0, t, x, t->at<f32>(64) - 1000.0f, z, 1.0f);
            Se_On(0, 7, nullptr);
            remove_minimap_tbl(&t->at<u8>(152));
            t->at<s32>(32) = 60;
            g_encWalk2 = 0.0f;
            g_encWalk = 0.0f;
            ++t->mode;
        } else if (m >= 1) {
            if (m < 3) {
                g_encWalk2 = 0.0f;
                g_encWalk = 0.0f;
                if (!t->at<s32>(32)--) ++t->mode;
            }
        } else if (m >= 0) {
            if (get_distance(x, z) < 1200.0f && g_plMode == 1 && g_plStep == 2) {
                remove_clg_rect(&t->at<CLG_RECT>(124));
                s32 item = t->at<s32>(220);
                if (item_add(item)) {
                    flag_on(t->at<s16>(150));
                    check_target_data(26);
                    add_item_panel(item, static_cast<s16>(t->at<s32>(40)));
                } else {
                    add_item_panel(item, 3);
                }
                g_plShake = 3;
                t->at<s32>(216) = 0;
                g_encWalk2 = 0.0f;
                g_encWalk = 0.0f;
                ++t->mode;
            }
            t->at<CLG_RECT>(124).hit = 0;
        }
        if (get_distance(x, z) <= 1600.0f && check_flag(t->at<s16>(150)) != 1) {
            g_encWalk2 = 0.0f;
            g_encWalk = 0.0f;
        }
    }
    t->at<s32>(120) = -1;
    disp_obj(&t->at<MATRIX>(72), name2id(t->at<s32>(216) == 1 ? "m_box0" : "m_box1"), t->at<u32>(120), 17, 13);
}

// Hidden item found with the GBA radar: +44 pos, +104 fade, +108 flag,
// +112 item, +116 lock-on state.
void gba_itembox(task_st* t) {
    s8 m = t->mode;
    if (!m && (G<s32>(0x804A391C) < 0 || G<s32>(0x804A3918) < 2)) return;
    if (!g_pauseCount) {
        if (m == 1) {
            if (t->child_done == 1) {
                t->at<s32>(116) = 0;
                g_plMode = 0;
                g_plStep = 0;
                ++t->mode;
                return;
            }
        } else if (m >= 1) {
            if (m < 3) {
                kill_task(t);
                return;
            }
        } else if (m >= 0) {
            if (t->at<s32>(116) != 1) {
                entry_lockon(nullptr, &t->at<f32>(44), &t->at<f32>(48), &t->at<f32>(52), &t->at<s32>(116));
            } else {
                s32 item = t->at<s32>(112);
                if (!item_add(item)) {
                    kill_task(t);
                    return;
                }
                g_plMode = 2;
                g_plStep = 0;
                s32 dic = item_dic(item);
                if ((item & 0xF0000) == 0x70000) dic = 2;
                set_string_dic(0, dic, static_cast<u16>(item));
                t->child_done = 0;
                make_kaiwawin(name2id("common"), 107, t);
                t->at<f32>(104) = -1.0f;
                flag_on(t->at<s16>(108));
                check_target_data(26);
                ++t->mode;
                return;
            }
        }
    }
    if (!t->mode) {
        f32 x = t->at<f32>(44), z = t->at<f32>(52);
        entry_gba_item(x, z);
        f32& fade = t->at<f32>(104);
        if (get_distance(x, z) >= 10000.0f) {
            fade = fade - 0.1f;
            if (fade < 0.0f) fade = 0.0f;
        } else {
            fade = fade + 0.1f;
            if (fade > 1.0f) fade = 1.0f;
        }
    }
}

// ------------------------------------------------------------------ lift
// +40 kind, +44 rect, +60 center, +68/+76 exits, +84/+88 top/bottom y,
// +92 y, +96 speed, +100 direction, +104 model, +108/+156 matrices,
// +204 CLG_RECT, +228 riding, +232 camera override.
void lift_bounce(task_st* t, f32 rest) {
    s32& i = t->at<s32>(32);
    f32& y = t->at<f32>(92);
    const u8* tbl = gc<u8>(0x8028CA70);
    if (i) y = y + static_cast<f32>(-rds16(tbl + 2 * (i - 1)));
    y = y + static_cast<f32>(rds16(tbl + 2 * i));
    if (i++ == 13) {
        y = rest;
        i = 0;
        ++t->at<u8>(25);
    }
    g_plY = y - 50.0f;
    g_plFloorY = y - 50.0f;
}

void lift(task_st* t) {
    f32 cx = t->at<f32>(60), cz = t->at<f32>(64);
    f32& y = t->at<f32>(92);
    f32& speed = t->at<f32>(96);
    s16 dir = t->at<s16>(100);
    MATRIX& m = t->at<MATRIX>(108);
    unit_matrix(&m);
    rot_y_matrix(static_cast<s16>(dir << 14), &m);
    trans_matrix(cx, y, cz, &m);
    disp_mdl(&m, name2id(ptr<char>(t->at<u32>(104))), 0, 0, 0);
    MATRIX& sm = t->at<MATRIX>(156);
    unit_matrix(&sm);
    trans_matrix(cx, y, cz, &sm);
    switch (g_stage) {
    case 3:
        if (!t->at<s32>(232)) disp_mdl(&sm, name2id("s03m06_s"), 0, 1, 0);
        break;
    case 5: disp_mdl(&sm, name2id("s05m04_s"), 0, 1, 0); break;
    case 8: disp_mdl(&sm, name2id("s08m04_s"), 0, 1, 0); break;
    default: break;
    }
    t->at<s32>(232) = 0;
    if (t->at<s32>(228)) {
        s16 kind = t->at<s16>(40);
        MATRIX cam;
        auto fixed_cam = [&](f32 ex, f32 ey, f32 ez) {
            f32 dz = cz - ez, dx = cx - ex;
            f32 d = get_sqrt(dx * dx + dz * dz);
            s16 yaw = get_atan2(dx, dz);
            s16 pitch = get_atan2(-(y - ey), d);
            unit_matrix(&cam);
            rot_x_matrix(pitch, &cam);
            rot_y_matrix(yaw, &cam);
            trans_matrix(ex, ey, ez, &cam);
            set_camera(&cam, 448.0f / (2.0f * get_tan(4551)));
            t->at<s32>(232) = 1;
        };
        if (kind == 1 && y >= 12000.0f && y <= 33000.0f) {
            fixed_cam(-3000.0f, 20000.0f, 5000.0f);
        } else if (kind == 2 && y >= 11000.0f && y <= 33000.0f) {
            fixed_cam(-15000.0f, 19000.0f, -3000.0f);
        } else {
            unit_matrix(&cam);
            trans_matrix(0.0f, 0.0f, -4000.0f, &cam);
            rot_x_matrix(-5461, &cam);
            rot_y_matrix(-5461, &cam);
            trans_matrix(0.0f, -1000.0f, 0.0f, &cam);
            mul_matrix(&m, &cam, &cam);
            set_camera(&cam, 448.0f / (2.0f * get_tan(4551)));
        }
    }
    if (g_pauseCount) return;
    u8& sub = t->at<u8>(25);
    s32& timer = t->at<s32>(32);
    CLG_RECT& rect = t->at<CLG_RECT>(204);
    // Boarding (mode 0 at the top, mode 2 at the bottom).
    auto board = [&](s32 facing) {
        switch (sub) {
        case 0:
            if (rect.hit && ((static_cast<u16>(g_plYaw + 0x2000) >> 14) + facing & 3) == dir) {
                g_plTargetX = cx;
                g_plTargetZ = cz;
                g_plCollide = 0;
                g_plMode = 3;
                g_plStep = 0;
                t->at<s32>(228) = 1;
                ++sub;
            }
            break;
        case 1:
            if (g_plMode == 2) {
                g_plTargetYaw = static_cast<s16>((dir << 14) + (facing ? 0x8000 : 0));
                g_plMode = 5;
                g_plStep = 0;
                ++sub;
            }
            break;
        case 2:
            if (g_plMode == 2) {
                timer = 0;
                ++sub;
            }
            break;
        case 3:
            if (timer++ == 19) {
                Se_On(0, 113, nullptr);
                speed = 0.0f;
                ++t->mode;
                sub = 0;
            }
            break;
        default: break;
        }
    };
    // Riding: accelerate toward target, then bounce and walk off.
    auto ride = [&](bool up, f32 target, f32 exitX, f32 exitZ, s8 nextMode) {
        switch (sub) {
        case 0: {
            bool nearEnd = up ? y > target - 1000.0f : y < 1000.0f + target;
            if (nearEnd) {
                speed = speed * 0.9f;
            } else if (up) {
                speed = speed + 4.0f;
                if (speed >= 120.0f) speed = 120.0f;
            } else {
                speed = speed - 4.0f;
                if (speed <= -120.0f) speed = -120.0f;
            }
            y = y + speed;
            if (up ? y >= target : y <= target) {
                Se_Off(0, 113);
                Se_On(0, 548, nullptr);
                y = target;
                timer = 0;
                ++sub;
            }
            g_plY = y - 50.0f;
            g_plFloorY = y - 50.0f;
            break;
        }
        case 1: lift_bounce(t, target); break;
        case 2:
            if (timer++ == 19) {
                g_plTargetX = exitX;
                g_plTargetZ = exitZ;
                g_plMode = 3;
                g_plStep = 0;
                ++sub;
            }
            break;
        case 3:
            if (g_plMode == 2) {
                g_plCollide = 1;
                g_plMode = 0;
                g_plStep = 0;
                t->at<s32>(228) = 0;
                t->mode = nextMode;
                sub = 0;
            }
            break;
        default: break;
        }
    };
    switch (t->mode) {
    case 0: board(0); break;
    case 1: ride(false, t->at<f32>(88), t->at<f32>(76), t->at<f32>(80), 2); break;
    case 2: board(2); break;
    case 3: ride(true, t->at<f32>(84), t->at<f32>(68), t->at<f32>(72), 0); break;
    default: break;
    }
    rect.hit = 0;
}
}  // namespace

void make_stopper(u8* info, task_st* parent) {
    s16 kind = rds16(info);
    s16 flag = rds16(info + 22);
    if ((kind == 3 || kind == 4) && flag >= 0 && check_flag(flag)) return;
    if (kind == 5 && check_flag(flag)) return;
    task_st* t = make_task(stopper, parent, 0x24260000u);
    t->at<s32>(40) = kind;
    f32 x0 = rdf32(info + 4), z0 = rdf32(info + 8), x1 = rdf32(info + 12), z1 = rdf32(info + 16);
    t->at<f32>(44) = (x0 + x1) * 0.5f;
    t->at<f32>(48) = (z0 + z1) * 0.5f;
    CLG_RECT& r = t->at<CLG_RECT>(52);
    r.disabled = kind;
    r.hit = 0;
    r.x0 = x0;
    r.y0 = z0;
    r.x1 = x1;
    r.y1 = z1;
    entry_clg_rect(&r);
    t->at<s16>(76) = rds16(info + 20);
    t->at<s16>(78) = flag;
    if (kind == 3) {
        t->at<s32>(80) = 0;
        f32 y;
        clg_floor_check(t->at<f32>(44), t->at<f32>(48), &y, nullptr, nullptr);
        make_efc(51, nullptr, reinterpret_cast<s32>(&t->at<s32>(80)), 0, t, t->at<f32>(44), y, t->at<f32>(48), 1.0f);
    } else if (kind == 5) {
        t->at<s32>(80) = 0;
        f32 y;
        clg_floor_check(t->at<f32>(44), t->at<f32>(48), &y, nullptr, &t->at<u32>(132));
    }
    t->mode = 0;
}

void make_itembox(u8* info, task_st* parent) {
    if (g_gameMode == 4) return;
    s32 kind = rds32(info);
    s16 flag = rds16(info + 16);
    if (kind == 3) {
        if (check_flag(flag) == 1) return;
        task_st* t = make_task(gba_itembox, parent, 0x24260000u);
        t->at<s16>(40) = static_cast<s16>(kind);
        t->at<f32>(44) = rdf32(info + 4);
        t->at<f32>(52) = rdf32(info + 8);
        clg_floor_check(t->at<f32>(44), t->at<f32>(52), &t->at<f32>(48), nullptr, nullptr);
        t->at<f32>(48) = t->at<f32>(48) - 200.0f;
        t->at<f32>(104) = 0.0f;
        make_efc(503, nullptr, 0, reinterpret_cast<s32>(&t->at<f32>(104)), nullptr, t->at<f32>(44), t->at<f32>(48),
                 t->at<f32>(52), 1.0f);
        t->at<s32>(112) = rds32(info + 12);
        t->at<s16>(108) = flag;
        t->at<s32>(116) = 0;
        t->mode = 0;
        return;
    }
    if (kind == -1) return;
    task_st* t = make_task(itembox, parent, 0x24260000u);
    t->at<s32>(40) = kind;
    f32 x = rdf32(info + 4), z = rdf32(info + 8);
    t->at<f32>(60) = x;
    t->at<f32>(64) = 0.0f;
    t->at<f32>(68) = z;
    t->at<s32>(220) = rds32(info + 12);
    t->at<s16>(150) = flag;
    clg_floor_check(x, z, &t->at<f32>(64), nullptr, nullptr);
    MATRIX& m = t->at<MATRIX>(72);
    unit_matrix(&m);
    trans_matrix(x, t->at<f32>(64), z, &m);
    t->at<s32>(216) = 0;
    if (check_flag(flag)) {
        t->mode = 3;
    } else {
        t->at<s32>(216) = 1;
        make_efc(43, nullptr, reinterpret_cast<s32>(&t->at<s32>(216)), kind, t, x, t->at<f32>(64), z, 1.0f);
        CLG_RECT& r = t->at<CLG_RECT>(124);
        r.disabled = 0;
        r.hit = 0;
        r.x0 = x - 500.0f;
        r.y0 = z - 500.0f;
        r.x1 = 500.0f + x;
        r.y1 = 500.0f + z;
        entry_clg_rect(&r);
        t->mode = 0;
    }
    if (t->at<s32>(216) == 1) {
        t->at<s16>(152) = 0;
        t->at<s16>(156) = 0;
        t->at<f32>(160) = x;
        t->at<f32>(164) = z;
        t->at<s16>(154) = -1;
        entry_minimap_tbl(&t->at<u8>(152));
    }
}

void make_ibg_stopper(task_st* parent) {
    for (ItemPanel& p : g_itemPanels) {
        p.active = 0;
        p.item = 0;
        p.step = 0;
    }
    g_itemPanelNext = 0;
    g_itemPanelCount = 0;
    make_task(itembox_get, parent, 0x24260001u)->mode = 0;
}

void make_lift(u8* info, task_st* parent) {
    task_st* t = make_task(lift, parent, 0x24260000u);
    t->at<s16>(40) = rds16(info);
    f32 x0 = rdf32(info + 4), z0 = rdf32(info + 8), x1 = rdf32(info + 12), z1 = rdf32(info + 16);
    t->at<f32>(44) = x0;
    t->at<f32>(48) = z0;
    t->at<f32>(52) = x1;
    t->at<f32>(56) = z1;
    f32 cx = (x0 + x1) * 0.5f, cz = (z0 + z1) * 0.5f;
    t->at<f32>(60) = cx;
    t->at<f32>(64) = cz;
    t->at<f32>(84) = rdf32(info + 20);
    t->at<f32>(88) = rdf32(info + 24);
    t->at<f32>(92) = t->at<f32>(84);
    t->at<f32>(96) = 0.0f;
    s16 dir = rds16(info + 28);
    t->at<s16>(100) = dir;
    // Exit points: +68 at the top, +76 at the bottom.
    switch (dir) {
    case 0:
        t->at<f32>(76) = cx;
        t->at<f32>(80) = 1000.0f + z1;
        t->at<f32>(68) = cx;
        t->at<f32>(72) = z0 - 1000.0f;
        break;
    case 1:
        t->at<f32>(76) = 1000.0f + x1;
        t->at<f32>(80) = cz;
        t->at<f32>(68) = x0 - 1000.0f;
        t->at<f32>(72) = cz;
        break;
    case 2:
        t->at<f32>(76) = cx;
        t->at<f32>(80) = z0 - 1000.0f;
        t->at<f32>(68) = cx;
        t->at<f32>(72) = 1000.0f + z1;
        break;
    case 3:
        t->at<f32>(76) = x0 - 1000.0f;
        t->at<f32>(80) = cz;
        t->at<f32>(68) = 1000.0f + x1;
        t->at<f32>(72) = cz;
        break;
    default: break;
    }
    t->at<u32>(104) = rd32(info + 32);
    CLG_RECT& r = t->at<CLG_RECT>(204);
    r.disabled = 0;
    r.hit = 0;
    r.x0 = x0;
    r.y0 = z0;
    r.x1 = x1;
    r.y1 = z1;
    entry_clg_rect(&r);
    t->at<s32>(228) = 0;
    t->at<s32>(232) = 0;
    if (g_plY < (t->at<f32>(84) + t->at<f32>(88)) * 0.5f) {
        t->at<f32>(92) = t->at<f32>(88);
        t->mode = 2;
    } else {
        t->at<f32>(92) = t->at<f32>(84);
        t->mode = 0;
    }
    t->at<u8>(25) = 0;
}

// ---------------------------------------------------------- save points
namespace {
// Recovery / save capsule with the Nana hologram (k28): +40 kind
// (0 recover, 1 recover + save), +44 x, +48 z, +52 destination, +56 yaw
// in degrees, +60/+108/+156 matrices, +204/+206 yaw / ring yaw,
// +208 floor y, +212 lock-on y, +216 lock-on rect, +232 floor color,
// +236 CLG_RECT, +260 lock-on state, +264 scale, +268 chr, +272/+276 uv.
void recover(task_st* t) {
    f32 x = t->at<f32>(44), z = t->at<f32>(48);
    chr_info*& chr = t->at<chr_info*>(268);
    auto set_anim = [&](s16 anim) {
        chr->anim = anim;
        chr->frame = 0;
        chr->loop = 1;
        set_chr_anim(chr);
    };
    auto lockon = [&] { entry_lockon(nullptr, &t->at<f32>(44), &t->at<f32>(212), &t->at<f32>(48), &t->at<s32>(260)); };
    auto talk = [&](s32 v) {
        t->child_done = 0;
        make_kaiwawin(name2id("common"), static_cast<s16>(v), t);
    };
    if (!g_pauseCount) {
        switch (static_cast<u8>(t->mode)) {
        case 0:
            if (check_on(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), t->at<f32>(228))) {
                lockon();
                if (t->at<s32>(260) == 1) {
                    set_anim(0);
                    s16 a = get_atan2(x - g_plX, z - g_plZ);
                    s32 d = a - g_plYaw;
                    if (d < 0) d = -d;
                    if (d <= 1456) {
                        g_plMode = 2;
                    } else {
                        g_plTargetYaw = a;
                        g_plMode = 5;
                        g_plStep = 0;
                    }
                    ++t->mode;
                }
            }
            break;
        case 1:
            lockon();
            if (g_plMode == 2 && chr->frame >= 35) {
                set_anim(1);
                if (t->at<s16>(40) == 1) {
                    talk(20);
                    t->mode = 20;
                } else if (t->at<s16>(40) == 0) {
                    talk(3);
                    ++t->mode;
                }
            }
            break;
        case 2: {
            lockon();
            s32 r = t->child_done;
            if (r == 2) {
                set_fade_out();
                ++t->mode;
                g_gameMode2 = t->at<s32>(52);
            } else if (r == 3) {
                t->mode = 10;
            } else if (r >= 100) {
                talk(r - 100);
            }
            break;
        }
        case 3:
            if (!check_fade()) {
                t->child_done = 0;
                make_memcard(1, t);
                ++t->mode;
            }
            break;
        case 4:
            if (t->child_done) {
                set_fade_in();
                ++t->mode;
            }
            break;
        case 5:
            if (!check_fade()) t->mode = 10;
            break;
        case 10:
            set_anim(2);
            ++t->mode;
            t->at<s32>(260) = 0;
            g_plMode = 0;
            g_plStep = 0;
            break;
        case 11:
            if (chr->frame >= 35) {
                set_anim(3);
                t->mode = 0;
            }
            break;
        case 20: {
            lockon();
            s32 r = t->child_done;
            if (r == 2) {
                set_fade_out();
                t->mode = 3;
                g_gameMode2 = t->at<s32>(52);
            } else if (r == 3) {
                ++t->mode;
            } else if (r == 4) {
                t->mode = 10;
            } else if (r >= 100) {
                s16 msg = static_cast<s16>(r - 100);
                if (msg == 22) ++t->mode;
                talk(msg);
            }
            break;
        }
        case 21: {
            lockon();
            s32 r = t->child_done;
            if (r == 2) {
                make_efc(30, nullptr, 0, 0, nullptr, g_plX, g_plY, g_plZ, 0.7f);
                t->at<s32>(32) = 255;
                ++t->mode;
            } else if (r == 3) {
                t->mode = 10;
            } else if (r >= 100) {
                talk(r - 100);
            }
            break;
        }
        case 22: {  // player fades into the transporter
            g_plBlend = 19;
            g_plCollide = 0;
            s32 a = t->at<s32>(32);
            g_plFloorColor = static_cast<u32>(a) | (g_plFloorColor & 0xFFFFFF00u);
            t->at<s32>(32) = a - 25;
            if (t->at<s32>(32) <= 0) {
                t->at<s32>(32) = 0;
                ++t->mode;
            }
            break;
        }
        case 23:
            if (t->at<s32>(32)++ >= 90) {
                set_fade_color(0xFF, 0xFF, 0xFF);
                g_gameMode2 = 137040;
                t->parent->child_done = 1;
                ++t->mode;
            }
            break;
        default: break;
        }
        do_chr_anim(chr);
        t->at<s16>(206) = static_cast<s16>(t->at<s16>(206) + 364);
        t->at<f32>(272) = t->at<f32>(272) + 1.0f / 60.0f;
        t->at<f32>(276) = t->at<f32>(276) + 1.0f / 180.0f;
        rot_y_matrix(static_cast<s16>(get_atan2(g_plX - x, g_plZ - z) + 0x8000), &chr->bind[2]);
    }
    f32 y = t->at<f32>(208);
    s16 yaw = t->at<s16>(204);
    MATRIX& m0 = t->at<MATRIX>(60);
    unit_matrix(&m0);
    scale_matrix(1.8f, 1.8f, 1.8f, &m0);
    rot_y_matrix(yaw, &m0);
    trans_matrix(x, y, z, &m0);
    disp_mdl2(&m0, name2id("S_SBLT00"), 0xFFFFFFFFu, 3, 20, 0, 0.0f, t->at<f32>(272), 0);
    MATRIX& m1 = t->at<MATRIX>(108);
    unit_matrix(&m1);
    scale_matrix(1.8f, 1.8f, 1.8f, &m1);
    scale_matrix(0.9f, 1.0f, 0.9f, &m1);
    rot_y_matrix(static_cast<s16>(yaw + 0x8000), &m1);
    trans_matrix(x, y, z, &m1);
    MATRIX& m2 = t->at<MATRIX>(156);
    unit_matrix(&m2);
    scale_matrix(1.8f, 1.8f, 1.8f, &m2);
    rot_y_matrix(t->at<s16>(206), &m2);
    trans_matrix(x, y, z, &m2);
    disp_mdl2(&m1, name2id("S_SBLT00"), 0xFFFFFFFFu, 3, 20, 0, 0.0f, t->at<f32>(276), 1);
    disp_eob(&m0, chr->bind, name2id("k28"), 0xFFFFFFFFu, 17, 13);
    disp_obj(&m2, name2id("k28_ring"), 0xFFFFFFFFu, 17, 13);
}

// Switches / consoles: +40 kind (0 console, 1 floor switch, 2-4 key
// consoles, 5 lever), +44 x, +48 z, +52 dir, +56 matrix, +104 yaw,
// +108 floor y, +112 lock-on y, +116 area rect, +132 floor color,
// +136 CLG_RECT, +160 lock-on state, +164 script, +166 flag.
void kaijyo(task_st* t) {
    f32 x = t->at<f32>(44), z = t->at<f32>(48);
    s16 kind = t->at<s16>(40);
    auto in_area = [&] { return check_on(t->at<f32>(116), t->at<f32>(120), t->at<f32>(124), t->at<f32>(128)); };
    if (!g_pauseCount) {
        s8 m = t->mode;
        switch (m) {
        case 0:
            if (in_area()) {
                entry_lockon(nullptr, &t->at<f32>(44), &t->at<f32>(112), &t->at<f32>(48), &t->at<s32>(160));
                if (t->at<s32>(160) == 1) {
                    g_plTargetYaw = get_atan2(x - g_plX, z - g_plZ);
                    g_plMode = 5;
                    g_plStep = 0;
                    ++t->mode;
                }
            }
            break;
        case 1:
            entry_lockon(nullptr, &t->at<f32>(44), &t->at<f32>(112), &t->at<f32>(48), &t->at<s32>(160));
            if (g_plMode == 2) {
                t->child_done = 0;
                make_script(t->at<s16>(164), t);
                ++t->mode;
            }
            break;
        case 2:
            if (kind == 5 || kind == 6) {
                if (t->child_done) ++t->mode;
            } else if (t->child_done == 1) {
                g_plAnim = 7;
                g_plMode = 6;
                g_plStep = 0;
                ++t->mode;
            } else if (t->child_done) {
                g_plMode = 0;
                g_plStep = 0;
                t->mode = 4;
            }
            break;
        case 3:
            if (g_plMode == 2) {
                if (kind == 2 || kind == 3 || kind == 4) Se_On(0, 50, nullptr);
                s16 flag = t->at<s16>(166);
                if (flag > 0) flag_on(flag);
                g_plMode = 0;
                g_plStep = 0;
                ++t->mode;
            }
            break;
        case 4:
            if (!in_area()) {
                t->at<s32>(160) = 0;
                t->mode = 0;
            }
            break;
        default: break;
        }
    }
    MATRIX& mt = t->at<MATRIX>(56);
    f32 y = t->at<f32>(108);
    auto place_obj = [&](bool rotate) {
        unit_matrix(&mt);
        if (rotate) rot_y_matrix(static_cast<s16>(t->at<s16>(104) + 0x8000), &mt);
        trans_matrix(x, y, z, &mt);
    };
    u32 lamp = check_flag(t->at<s16>(166)) == 1 ? 0x0000FFFFu : 0xFF0000FFu;
    switch (kind) {
    case 0:
        place_obj(true);
        disp_obj(&mt, name2id("kaijo"), 0xFFFFFFFFu, 17, 13);
        break;
    case 1:
        place_obj(false);
        disp_mdl(&mt, name2id("s02m20"), 0, 0, -1);
        disp_mdl2(&mt, name2id("s02m20_0"), 0xFFFFFFFFu, 3, 20, 0, 0.0f, 0.0f, 0);
        break;
    case 2:
    case 3:
    case 4:
        place_obj(true);
        disp_mdl(&mt, name2id(kind == 2 ? "k00" : (kind == 3 ? "k01" : "k02")), 0, 0, 0);
        disp_mdl2(&mt, name2id("KLITE_ad"), lamp, 3, 20, 0, 0.0f, 0.0f, 0);
        break;
    case 5: {
        place_obj(true);
        disp_mdl(&mt, name2id("k08"), 0, 0, 0);
        s16 flag = static_cast<s16>((g_area == 4 ? 1 : 0) + 942);
        disp_mdl2(&mt, name2id("KSWIC_ad"), check_flag(flag) == 1 ? 0xFFFF00FFu : 0x00FF00FFu, 3, 20, 0, 0.0f, 0.0f,
                  0);
        break;
    }
    default: break;
    }
}

// Patrol robot: walks between waypoints, starts an event when it sees X.
// +40 sound slot, +48 chr, +52 model name, +56 waypoints (BE: x, z, wait,
// yaw; 12 bytes), +60 count, +62 current, +64 next, +66 flag, +68 pos,
// +84 velocity, +92 yaw, +94 target yaw, +96 matrix, +192 floor color,
// +196 walk anim, +198 flash, +200 face flag, +204 speed, +208 radius,
// +212 CLG_CIRCLE, +232 script.
void guard_roid(task_st* t) {
    chr_info* chr = t->at<chr_info*>(48);
    const u8* way = ptr<u8>(t->at<u32>(56));
    f32& x = t->at<f32>(68);
    f32& y = t->at<f32>(72);
    f32& z = t->at<f32>(76);
    s16& yaw = t->at<s16>(92);
    s16 flag = t->at<s16>(66);
    if ((flag == -1 || !check_flag(flag)) && !g_pauseCount) {
        do_chr_anim(chr);
        f32 dx = g_plX - -(800.0f * get_sin(yaw) - x);
        f32 dy = g_plY - (y - 1000.0f);
        f32 dz = g_plZ - -(800.0f * get_cos(yaw) - z);
        u16 rel = static_cast<u16>(get_atan2(dx, dz) - yaw);
        s32 deg = static_cast<s32>(360.0 * rel / 65536.0);
        f32 dist = get_sqrt(dz * dz + (dx * dx + dy * dy));
        if (t->mode < 3 && (!g_plMode || g_plMode == 1) && dist < 3800.0f) {
            f32 d = static_cast<f32>(static_cast<s16>(deg));
            if (d <= 45.0f || d >= 315.0f) t->mode = 3;
        }
        auto set_anim = [&](s16 anim) {
            if (chr->anim == anim) return;
            chr->anim = anim;
            chr->frame = -9;
            chr->loop = 1;
            set_chr_anim(chr);
        };
        auto turn = [&](s16 target) {
            s16 d = static_cast<s16>(target - yaw);
            if (d > 0) {
                yaw = static_cast<s16>(yaw + 1820);
                if (static_cast<s16>(target - yaw) < 0) yaw = target;
            } else if (d < 0) {
                yaw = static_cast<s16>(yaw - 1820);
                if (static_cast<s16>(target - yaw) > 0) yaw = target;
            }
            return d == 0;
        };
        s16& cur = t->at<s16>(62);
        s16& next = t->at<s16>(64);
        switch (static_cast<u8>(t->mode)) {
        case 0:
            if (t->at<s16>(60) > 1 && t->at<s32>(32) == rds16(way + 12 * cur + 8)) {
                s16 a = get_atan2(rdf32(way + 12 * next) - x, rdf32(way + 12 * next + 4) - z);
                t->at<s16>(94) = a;
                t->at<f32>(84) = t->at<f32>(204) * get_sin(a);
                t->at<f32>(88) = t->at<f32>(204) * get_cos(a);
                set_anim(t->at<s16>(196));
                ++t->mode;
            }
            break;
        case 1: {
            f32 tx = rdf32(way + 12 * next), tz = rdf32(way + 12 * next + 4);
            if (t->at<CLG_CIRCLE>(212).hit) {
                set_anim(0);
            } else {
                f32& vx = t->at<f32>(84);
                f32& vz = t->at<f32>(88);
                if (vx > 0.0f) {
                    x = x + vx;
                    if (static_cast<s32>(x) >= static_cast<s32>(tx)) {
                        x = tx;
                        vx = 0.0f;
                    }
                } else if (vx < 0.0f) {
                    x = x + vx;
                    if (static_cast<s32>(x) <= static_cast<s32>(tx)) {
                        x = tx;
                        vx = 0.0f;
                    }
                }
                if (vz > 0.0f) {
                    z = z + vz;
                    if (static_cast<s32>(z) >= static_cast<s32>(tz)) {
                        z = tz;
                        vz = 0.0f;
                    }
                } else if (vz < 0.0f) {
                    z = z + vz;
                    if (static_cast<s32>(z) <= static_cast<s32>(tz)) {
                        z = tz;
                        vz = 0.0f;
                    }
                }
                set_anim(t->at<s16>(196));
            }
            turn(t->at<s16>(94));
            if (t->at<f32>(84) == 0.0f && t->at<f32>(88) == 0.0f) {
                cur = next;
                if (++next == t->at<s16>(60)) next = 0;
                if (rds16(way + 12 * cur + 8)) {
                    ++t->mode;
                } else {
                    t->at<s32>(32) = -1;
                    t->mode = 0;
                }
            }
            break;
        }
        case 2:
            if (turn(rds16(way + 12 * cur + 10))) {
                chr->anim = 0;
                chr->frame = -9;
                chr->loop = 1;
                set_chr_anim(chr);
                t->at<s32>(32) = -1;
                t->mode = 0;
            }
            break;
        case 3: {  // spotted
            s32 se = t->at<s32>(40);
            if (se >= 0) Se_Off(0, static_cast<s16>(se + 62));
            Se_On(0, 68, nullptr);
            g_plAnim = 8;
            g_plMode = 7;
            g_plStep = 0;
            t->at<s32>(36) = 0;
            t->at<s16>(198) = 0;
            ++t->mode;
            break;
        }
        case 4: {
            s32 n = ++t->at<s32>(36);
            s16& flash = t->at<s16>(198);
            if (n < 5 || (n >= 10 && n < 15))
                flash = static_cast<s16>(flash + 51);
            else if (n < 20)
                flash = static_cast<s16>(flash - 51);
            if (flash > 255) flash = 255;
            if (flash < 0) flash = 0;
            disp_panel(0, 0, 640, 448, static_cast<u32>(flash) | 0xFF000000u, 18, 6);
            if (t->at<s32>(36) > 60) {
                yaw = get_atan2(g_plX - x, g_plZ - z);
                ++t->mode;
            }
            break;
        }
        case 5:
            if (dist <= 2500.0f) {
                t->child_done = 0;
                make_script(t->at<s16>(232), t);
                ++t->mode;
            } else {
                x = 133.0f * get_sin(yaw) + x;
                z = 133.0f * get_cos(yaw) + z;
            }
            break;
        case 6:
            t->at<s8>(200) = 0;
            make_npc_face(0, 0, &t->at<s8>(200), t->prio + 1, t);
            ++t->mode;
            break;
        case 7:
            if (t->child_done) {
                t->at<s8>(200) = -1;
                ++t->mode;
            }
            break;
        default: break;
        }
        ++t->at<s32>(32);
        if (t->at<f32>(204) > 0.0f) clg_floor_check(x, z, &y, nullptr, &t->at<u32>(192));
        t->at<f32>(80) = y - 1000.0f;
        CLG_CIRCLE& c = t->at<CLG_CIRCLE>(212);
        c.hit = 0;
        c.x = x;
        c.z = z;
    }
    VECTOR3D pos{x, y, z};
    s32 se = t->at<s32>(40);
    if (se >= 0) {
        if (g_pauseCount) pos = {500000.0f, 500000.0f, 500000.0f};
        if (!(static_cast<u32>(g_frameCount) % static_cast<u32>(se + 10))) Se_PanChange(0, static_cast<s16>(se + 62), &pos);
    }
    MATRIX& m = t->at<MATRIX>(96);
    unit_matrix(&m);
    rot_y_matrix(static_cast<s16>(yaw + 0x8000), &m);
    trans_matrix(x, y - 8.0f, z, &m);
    disp_selecteob(&m, chr->world, chr->bind, chr->id, t->at<u32>(192), 17, 13);
    if (t->mode > 7) disp_panel(0, 0, 640, 448, 0xFFu, 18, 5);
}

// Conveyor belt: pushes the player along +40 (0/1 along x, 2/3 along z);
// flag +64 reverses it. +28 blocking at the far end, +72 CLG_RECT.
void conveyor(task_st* t) {
    VECTOR3D pos{(t->at<f32>(80) + t->at<f32>(88)) * 0.5f, 0.0f, (t->at<f32>(84) + t->at<f32>(92)) * 0.5f};
    if (g_pauseCount) pos = {500000.0f, 500000.0f, 500000.0f};
    if ((g_frameCount & 0xF) == t->at<s16>(60)) Se_PanChange(0, static_cast<s16>(t->at<s32>(68)), &pos);
    if (g_pauseCount) return;
    if (t->at<s32>(64) == 943 && check_flag(934)) return;
    t->at<s32>(76) = 0;
    bool rev = check_flag(static_cast<s16>(t->at<s32>(64))) != 0;
    s16 kind = t->at<s16>(40);
    f32 x0 = t->at<f32>(44), z0 = t->at<f32>(48), x1 = t->at<f32>(52), z1 = t->at<f32>(56);
    u8& blocked = t->at<u8>(29);
    CLG_RECT* rect = &t->at<CLG_RECT>(72);
    auto block = [&] {
        entry_clg_rect(rect);
        blocked = 1;
    };
    auto unblock = [&] {
        remove_clg_rect(rect);
        blocked = 0;
    };
    // Entering from either end: close the end the belt pushes toward.
    auto ends = [&](bool atEnd, bool atStart, s16 fwd, s16 back) -> bool {
        if (atEnd) {
            if ((kind == fwd && !rev && !blocked) || (kind == back && rev && !blocked)) {
                block();
                return true;
            }
            if ((kind == back && !rev && blocked == 1) || (kind == fwd && rev && blocked == 1)) {
                unblock();
                return true;
            }
        } else if (atStart) {
            if (kind == fwd && !rev && blocked == 1) {
                unblock();
                return true;
            }
            if ((kind == back && !rev && !blocked) || (kind == fwd && rev && !blocked)) {
                block();
                return true;
            }
            if (kind == back && rev && blocked == 1) {
                unblock();
                return true;
            }
        }
        return false;
    };
    if (kind == 2 || kind == 3) {
        bool atEnd = g_plX >= x0 && g_plZ >= z1 && g_plX <= x1 && g_plZ <= 1500.0f + z1;
        bool atStart = g_plX >= x0 && g_plZ >= z0 - 1500.0f && g_plX <= x1 && g_plZ <= z0;
        if (ends(atEnd, atStart, 2, 3)) return;
    } else if (kind == 0 || kind == 1) {
        bool atEnd = g_plX >= x1 && g_plZ >= z0 && g_plX <= 1500.0f + x1 && g_plZ <= z1;
        bool atStart = g_plX >= x0 - 1500.0f && g_plZ >= z0 && g_plX <= x0 && g_plZ <= z1;
        if (ends(atEnd, atStart, 0, 1)) return;
    }
    if (!check_on(x0, z0, x1, z1)) return;
    switch (kind) {
    case 0: g_plPushX = rev ? -133.3f : 133.3f; break;
    case 1: g_plPushX = rev ? 133.3f : -133.3f; break;
    case 2: g_plPushZ = rev ? -133.3f : 133.3f; break;
    case 3: g_plPushZ = rev ? 133.3f : -133.3f; break;
    default: break;
    }
}
}  // namespace

void make_recover(u8* info, task_st* parent) {
    if (g_gameMode == 4) return;
    task_st* t = make_task(recover, parent, 0x24260000u);
    t->at<s16>(40) = rds16(info);
    f32 x = rdf32(info + 4), z = rdf32(info + 8);
    t->at<f32>(44) = x;
    t->at<f32>(48) = z;
    t->at<s32>(52) = rds32(info + 12);
    t->at<s16>(56) = rds16(info + 16);
    CLG_RECT& r = t->at<CLG_RECT>(236);
    r.disabled = 0;
    r.hit = 0;
    r.x0 = x - 500.0f;
    r.y0 = z - 500.0f;
    r.x1 = 500.0f + x;
    r.y1 = 500.0f + z;
    t->at<f32>(216) = x - 1000.0f;
    t->at<f32>(220) = z - 1000.0f;
    t->at<f32>(224) = 1000.0f + x;
    t->at<f32>(228) = 1000.0f + z;
    entry_clg_rect(&r);
    t->at<s16>(204) = static_cast<s16>(static_cast<s32>(static_cast<f64>(t->at<s16>(56) << 16) / 360.0));
    t->at<s16>(206) = t->at<s16>(204);
    clg_floor_check(x, z, &t->at<f32>(208), nullptr, &t->at<u32>(232));
    t->at<f32>(212) = t->at<f32>(208) - 1000.0f;
    t->at<s32>(260) = 0;
    t->mode = 0;
    t->at<s32>(32) = 0;
    t->at<f32>(264) = 3.0f;
    t->at<f32>(272) = 0.0f;
    t->at<f32>(276) = 0.0f;
    chr_info* chr = alloc_chr_info(name2id("k28"));
    t->at<chr_info*>(268) = chr;
    chr->anim = 3;
    chr->frame = 0;
    chr->loop = 1;
    set_chr_anim(chr);
}

void make_kaijyo(u8* info, task_st* parent) {
    s16 kind = rds16(info);
    s16 flag = rds16(info + 16);
    if (kind == 1 && ((flag >= 0 && check_flag(flag)) || g_gameMode == 4)) return;
    task_st* t = make_task(kaijyo, parent, 0x24260000u);
    t->at<s16>(166) = flag;
    t->at<s16>(40) = kind;
    f32 x = rdf32(info + 4), z = rdf32(info + 8);
    t->at<f32>(44) = x;
    t->at<f32>(48) = z;
    s16 dir = rds16(info + 12);
    t->at<s16>(52) = dir;
    t->at<s16>(164) = rds16(info + 14);
    const f32 a = static_cast<f32>(10000.0 / 13.0), b = static_cast<f32>(5000.0 / 13.0),
              c = static_cast<f32>(15000.0 / 13.0);
    f32* area = &t->at<f32>(116);
    switch (dir) {
    case 0:
        area[0] = x - a;
        area[1] = b + z;
        area[2] = a + x;
        area[3] = c + z;
        break;
    case 1:
        area[0] = b + x;
        area[1] = z - a;
        area[2] = c + x;
        area[3] = a + z;
        break;
    case 2:
        area[0] = x - a;
        area[1] = z - c;
        area[2] = a + x;
        area[3] = z - b;
        break;
    case 3:
        area[0] = x - c;
        area[1] = z - a;
        area[2] = x - b;
        area[3] = a + z;
        break;
    default: break;
    }
    CLG_RECT& r = t->at<CLG_RECT>(136);
    r.disabled = 0;
    r.hit = 0;
    f32 half = kind == 5 ? 700.0f : 500.0f;
    r.x0 = x - half;
    r.y0 = z - half;
    r.x1 = half + x;
    r.y1 = half + z;
    entry_clg_rect(&r);
    t->at<s16>(104) = static_cast<s16>(dir << 14);
    clg_floor_check(x, z, &t->at<f32>(108), nullptr, &t->at<u32>(132));
    t->at<f32>(112) = t->at<f32>(108) - 1000.0f;
    t->at<s32>(160) = 0;
    t->mode = 0;
}

void make_guard_roid(u8* info, task_st* parent) {
    s16 flag = rds16(info + 26);
    if (flag != -1 && check_flag(flag)) return;
    task_st* t = make_task(guard_roid, parent, 0x24260000u);
    t->at<s32>(40) = rds16(info);
    u32 way = rd32(info + 4);
    const u8* w = ptr<u8>(way);
    t->at<u32>(56) = way;
    t->at<s16>(60) = rds16(info + 8);
    t->at<s16>(62) = 0;
    t->at<s16>(64) = t->at<s16>(60) == 1 ? 0 : 1;
    t->at<f32>(68) = rdf32(w);
    t->at<f32>(76) = rdf32(w + 4);
    clg_floor_check(t->at<f32>(68), t->at<f32>(76), &t->at<f32>(72), nullptr, &t->at<u32>(192));
    t->at<f32>(80) = t->at<f32>(72) - 1000.0f;
    t->at<s16>(92) = rds16(w + 10);
    t->at<s16>(232) = rds16(info + 24);
    t->at<s16>(196) = rds16(info + 10);
    t->at<f32>(204) = rdf32(info + 12);
    t->at<f32>(208) = rdf32(info + 16);
    t->at<u32>(52) = rd32(info + 20);
    chr_info* chr = alloc_chr_info(name2id(ptr<char>(t->at<u32>(52))));
    t->at<chr_info*>(48) = chr;
    chr->anim = 0;
    chr->frame = 0;
    chr->loop = 1;
    set_chr_anim(chr);
    s16& cur = t->at<s16>(62);
    if (++cur == t->at<s16>(60)) cur = 0;
    CLG_CIRCLE& c = t->at<CLG_CIRCLE>(212);
    c.w0 = 0;
    c.hit = 0;
    c.x = t->at<f32>(68);
    c.z = t->at<f32>(76);
    c.r = t->at<f32>(208);
    entry_clg_circle(&c);
    t->at<s16>(66) = flag;
    t->at<s32>(32) = 0;
    t->mode = 0;
    VECTOR3D pos{t->at<f32>(68), t->at<f32>(72), t->at<f32>(76)};
    s32 se = t->at<s32>(40);
    if (se >= 0) {
        Se_On(0, static_cast<s16>(se + 62), nullptr);
        Se_PanChange(0, static_cast<s16>(se + 62), &pos);
    }
    make_eparts(796, 0.0f, 0.0f, 0.0f, 1.0f, &t->at<MATRIX>(96), nullptr, chr, nullptr);
    make_eparts(797, 0.0f, 0.0f, 0.0f, 1.0f, &t->at<MATRIX>(96), nullptr, chr, nullptr);
}

void make_conveyor(u8* info, task_st* parent) {
    task_st* t = make_task(conveyor, parent, 0x24260000u);
    s16 kind = rds16(info);
    t->at<s16>(40) = kind;
    f32 x0 = rdf32(info + 4), z0 = rdf32(info + 8), x1 = rdf32(info + 12), z1 = rdf32(info + 16);
    t->at<f32>(44) = x0;
    t->at<f32>(48) = z0;
    t->at<f32>(52) = x1;
    t->at<f32>(56) = z1;
    t->at<s16>(60) = rds16(info + 20);
    t->at<s32>(64) = rds32(info + 24);
    t->at<u8>(28) = 0;
    t->at<u8>(29) = 0;
    CLG_RECT& r = t->at<CLG_RECT>(72);
    r.disabled = 0;
    r.hit = 0;
    if (kind == 0 || kind == 1) {
        r.x0 = 300.0f + x0;
        r.y0 = z0;
        r.x1 = x1 - 300.0f;
        r.y1 = z1;
    } else if (kind == 2 || kind == 3) {
        r.x0 = x0;
        r.y0 = 300.0f + z0;
        r.x1 = x1;
        r.y1 = z1 - 300.0f;
    }
    VECTOR3D pos{(r.x0 + r.x1) * 0.5f, 0.0f, (r.y0 + r.y1) * 0.5f};
    t->at<s32>(68) = rds32(gc<u8>(0x8024C0EC) + 4 * rds16(info + 20));
    Se_On(0, static_cast<s16>(t->at<s32>(68)), nullptr);
    Se_PanChange(0, static_cast<s16>(t->at<s32>(68)), &pos);
    t->mode = 0;
}
