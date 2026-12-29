// field.o: the field task (area loading, player, cameras, encounters).
#include "game/field.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

#include "game/mdlware.h"
#include "game/sound.h"
#include "game/gimmick.h"
#include "game/subsystems.h"
#include "common/log.h"
#include "game/port_text.h"
#include "platform/challenge.h"
#include "platform/host.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"

f32 fov_persp(s32 fov) {
    s16 half = static_cast<s16>(static_cast<s32>(static_cast<f64>((fov / 2) << 16) / 360.0));
    return ppc_fdivs(448.0f, ppc_fmuls(2.0f, get_tan(half)));
}

namespace {
const char* arc_name(u32 table, s32 index) { return gc_str(rd32(gc<u8>(table) + 4 * index)); }

// Areas with a dedicated archive instead of the one named by the area info.
s32 special_area_arc(s32 slot, s32 level) {
    s32 base = -1;
    if (g_stage == 8) {
        if (g_area == 8) base = 6;
        else if (g_area == 10) base = 9;
        else if (g_area == 6) base = 3;
    } else if (g_stage == 2) {
        if (g_area == 24) base = 12;
        else if (g_area == 23) base = 0;
    }
    if (base < 0) return -1;
    make_arc_tbl(static_cast<s16>(slot), static_cast<s16>(level), arc_name(0x8028BA34, g_language + base));
    return 0;
}

void set_player_anim(s16 anim, s16 loop) {
    g_plChr->anim = anim;
    g_plChr->frame = -9;
    g_plChr->loop = loop;
    set_chr_anim(g_plChr);
}

// Turn yaw toward target by at most step; returns true when reached.
bool turn_to(s16& yaw, s16 target, s16 step) {
    s16 d = static_cast<s16>(target - yaw);
    if (d > 0) {
        yaw = static_cast<s16>(yaw + step);
        if (static_cast<s16>(target - yaw) < 0) yaw = target;
    } else if (d < 0) {
        yaw = static_cast<s16>(yaw - step);
        if (static_cast<s16>(target - yaw) > 0) yaw = target;
    } else {
        return yaw == target;
    }
    return false;
}

// Move the player toward the target point; returns true on arrival.
bool move_to_target(f32 speed) {
    f32 tx = g_plTargetX, tz = g_plTargetZ;
    // float math as the original's fsubs/fmadds
    f32 dx = ppc_fsubs(tx, g_plX), dz = ppc_fsubs(tz, g_plZ);
    if (dx == 0.0f && dz == 0.0f) return true;
    s16 a = get_atan2(dx, dz);
    if (dx > 0.0f) {
        g_plX = ppc_fmadds(speed, get_sin(a), g_plX);
        if (g_plX > tx) g_plX = tx;
    } else if (dx < 0.0f) {
        g_plX = ppc_fmadds(speed, get_sin(a), g_plX);
        if (g_plX < tx) g_plX = tx;
    }
    if (dz > 0.0f) {
        g_plZ = ppc_fmadds(speed, get_cos(a), g_plZ);
        if (g_plZ > tz) g_plZ = tz;
    } else if (dz < 0.0f) {
        g_plZ = ppc_fmadds(speed, get_cos(a), g_plZ);
        if (g_plZ < tz) g_plZ = tz;
    }
    return false;
}

// Footstep sound for the floor under the player (DOL table of rectangles).
s32 footstep_se() {
    const u8* e = gc<u8>(0x8028B728);
    for (s32 i = 0; i < 756; ++i, e += 28) {
        if (g_stage == rds32(e) && g_area == rds32(e + 4) && g_plX >= rdf32(e + 8) && g_plZ >= rdf32(e + 12) &&
            g_plX <= rdf32(e + 16) && g_plZ <= rdf32(e + 20))
            return rds32(e + 24);
    }
    return -1;
}

// port: a player who chose a faster walk is told once why he walks at the original speed: once for each kind of timed
// section (the countdown, the factory's alarm ...) in a visit to a stage, however often its clock stops and runs
// again. Another stage or the title ends the visit (walk_notice_area, walk_notice_title). Nothing for the conveyor
// belts: the floor moves there.
std::vector<const char*> g_walkTold;
s32 g_walkToldStage = -1;
void walk_notice_area() {  // (every area the field task loads, so also in stages without a timed section)
    if (g_walkToldStage == g_stage) return;
    g_walkToldStage = g_stage;
    g_walkTold.clear();
}
void walk_notice() {
    const char* why = walk_speed_timed();
    if (!why || std::find(g_walkTold.begin(), g_walkTold.end(), why) != g_walkTold.end()) return;
    g_walkTold.push_back(why);
    static const char* const kText[3] = {"Timed section: normal walking speed", "Section minutée : vitesse de marche normale",
                                         "Abschnitt auf Zeit: normales Gehtempo"};
    overlay::notify("%s", kText[port_language()]);
    log_info("walking speed: notice \"%s\" (%s; stage %d area %d, frame %u)", kText[port_language()], why, g_stage, g_area,
             host_frame_count());
}

// port: the walking speed option (walk_speed in settings.ini). Only the free walk: the dash, scripted
// walks and everything timed keep the original speed. Encounters come per distance (g_encWalk), so
// they stay as frequent.
f32 walk_speed(f32 speed) {
    static const char* logged = nullptr;
    const int percent = host_config().walkSpeed;
    if (percent == 100) return speed;
    const char* held = walk_speed_held();
    if (held != logged) {
        logged = held;
        if (held) log_info("walking speed: the original speed here (%s; stage %d area %d, frame %u)", held, g_stage, g_area, host_frame_count());
        else log_info("walking speed: %d %% again (stage %d area %d, frame %u)", percent, g_stage, g_area, host_frame_count());
    }
    if (held) walk_notice();
    return held ? speed : speed * static_cast<f32>(percent) / 100.0f;
}

void player(task_st* t) {
    s32 frames = ++g_plFrames;
    bool moveAndCollide = true;
    if (g_pauseCount || frames < 4) {
        moveAndCollide = false;
    } else if (g_plShake) {
        --g_plShake;
        vibration_entry(1);
        moveAndCollide = false;
    }
    if (moveAndCollide) {
        do_chr_anim(g_plChr);
        f32 mx = 0.0f, mz = 0.0f;
        const PadState& pad = g_pad[0];
        switch (g_plMode) {
        case 0:
            if (pad.stickLevel) {
                s16 want = static_cast<s16>(g_plInputYaw + pad.stickAngle);
                turn_to(g_plYaw, want, 1820);
                f32 speed = pad.stickLevel <= 4 ? 30.0f : 80.0f;
                speed = walk_speed(speed);  // port: the walking speed option (unchanged at 1x)
                // fmadds onto mx/mz (still 0), like the original
                mx = ppc_fmadds(speed, get_sin(want), mx);
                mz = ppc_fmadds(speed, get_cos(want), mz);
                s16 anim = pad.stickLevel <= 4 ? 1 : 2;
                if (g_plChr->anim != anim) set_player_anim(anim, 1);
                g_encWalk = ppc_fadds(g_encWalk, speed);
                g_encWalk2 = ppc_fadds(g_encWalk2, speed);
                check_encount(t, 0);
            } else {
                s16 anim = g_plChr->anim;
                if (anim == 6 ? g_plChr->loopCount != 0 : anim != 0) {
                    set_player_anim(0, 1);
                } else if (anim == 0 && g_plChr->loopCount == 6) {
                    set_player_anim(6, 0);
                }
                if (g_pad[1].trig & BTN_R) check_encount(t, 1);  // debug: force an encounter
            }
            if (pad.trig & BTN_B) {
                g_plMode = 1;
                g_plStep = 0;
            }
            break;
        case 1:  // dash
            if (g_plStep == 2) {
                ++g_plTimer;
                if (pad.stickLevel) turn_to(g_plYaw, static_cast<s16>(g_plInputYaw + pad.stickAngle), 364);
                if (g_plChr->anim == 4 && g_plChr->frame == 0) {
                    Se_On(0, 6, nullptr);
                    make_efc(10, &g_plMatrix, 0, 0, t, 0.0f, 0.0f, 0.0f, 1.0f);
                    make_efc(121, &g_plMatrix, 0, 0, t, 0.0f, 0.0f, 0.0f, 1.0f);
                }
                if (g_plTimer == 25) {
                    g_plChr->anim = 5;
                    g_plChr->frame = 0;
                    g_plChr->loop = 0;
                    set_chr_anim(g_plChr);
                    ++g_plStep;
                }
                g_plDash = ppc_fadds(g_plDash, 15.0f);
                if (g_plDash > 200.0f) g_plDash = 200.0f;
            } else if (g_plStep >= 2) {
                if (g_plStep < 4) {
                    g_plDash = ppc_fsubs(g_plDash, 5.0f);
                    if (g_plDash < mx) g_plDash = 0.0f;
                    if (g_plChr->frame == 20) {
                        g_plMode = 0;
                        g_plStep = 0;
                    }
                }
            } else if (g_plStep == 0) {
                g_plDash = 0.0f;
                g_plShake = 0;
                set_player_anim(4, 1);
                g_plTimer = 0;
                g_plStep = static_cast<u8>(g_plStep + 2);
            }
            if (g_plDash != 0.0f) {
                mx = ppc_fmadds(g_plDash, get_sin(g_plYaw), mx);
                mz = ppc_fmadds(g_plDash, get_cos(g_plYaw), mz);
                g_encWalk = ppc_fadds(g_encWalk, g_plDash);
                g_encWalk2 = ppc_fadds(g_encWalk2, g_plDash);
                check_encount(t, 0);
            }
            break;
        case 2:
            if (g_plChr->anim) set_player_anim(0, 1);
            break;
        case 3:
        case 4: {
            f32 speed = g_plMode == 3 ? 30.0f : 80.0f;
            s16 anim = g_plMode == 3 ? 1 : 2;
            if (g_plStep == 1) {
                if (move_to_target(speed)) {
                    g_plMode = 2;
                    g_plStep = 0;
                }
            } else if (g_plStep == 0) {
                if (g_plChr->anim != anim) set_player_anim(anim, 1);
                s16 a = get_atan2(ppc_fsubs(g_plTargetX, g_plX), ppc_fsubs(g_plTargetZ, g_plZ));
                if (turn_to(g_plYaw, a, 1820)) ++g_plStep;
            }
            break;
        }
        case 5:
            if (g_plChr->anim != 1) set_player_anim(1, 1);
            if (turn_to(g_plYaw, g_plTargetYaw, 1820)) {
                g_plMode = 2;
                g_plStep = 0;
            }
            break;
        case 6:
            if (g_plChr->anim != g_plAnim) set_player_anim(g_plAnim, 0);
            if (g_plChr->loopCount) {
                g_plMode = 2;
                g_plStep = 0;
            }
            break;
        case 7:
            if (g_plChr->anim != g_plAnim) set_player_anim(g_plAnim, 1);
            break;
        default: break;
        }
        if (g_gameMode == 8) {
            mz = 0.0f;
            g_plPushZ = 0.0f;
            mx = 0.0f;
            g_plPushX = 0.0f;
        }
        g_plX = ppc_fadds(g_plX, ppc_fadds(mx, g_plPushX));
        g_plPushX = 0.0f;
        g_plZ = ppc_fadds(g_plZ, ppc_fadds(mz, g_plPushZ));
        g_plPushZ = 0.0f;
        if (g_plCollide) {
            clg_wall_check(&g_plX, &g_plZ, 400.0f);
            clg_rect_check(&g_plX, &g_plZ, 400.0f);
            if (clg_circle_check(&g_plX, &g_plZ, 400.0f)) clg_wall_check(&g_plX, &g_plZ, 400.0f);
            clg_floor_check(g_plX, g_plZ, &g_plFloorY, &g_plFloorAttr, &g_plFloorColor);
            g_plY = g_plFloorY;
        }
        s16 anim = g_plChr->anim, frame = g_plChr->frame;
        if ((anim == 2 && (frame == 8 || frame == 28)) || (anim == 1 && (frame == 12 || frame == 42))) {
            s32 se = footstep_se();
            Se_On(0, static_cast<s16>(se >= 0 ? se : 36), nullptr);
        }
    }
    unit_matrix(&g_plMatrix);
    rot_y_matrix(static_cast<s16>(g_plYaw + 0x8000), &g_plMatrix);
    trans_matrix(g_plX, ppc_fsubs(g_plY, 5.0f), g_plZ, &g_plMatrix);
    if (g_pad[1].trig & BTN_A) g_plCollide = g_plCollide == 0;  // debug: toggle collision
    disp_selecteob(&g_plMatrix, g_plChr->world, g_plChr->bind, g_plChr->id, g_plFloorColor, g_plBlend, 13);
    print_dfont(32, 384,
                make_str("%7d %7d %7d %4d", static_cast<s32>(g_plX), static_cast<s32>(g_plY), static_cast<s32>(g_plZ),
                         360 * g_plYaw / 0x10000),
                0xC0FFC0FFu, 17, 0);
    print_dfont(32, 400, make_str("SCENARIO:%02d STAGE:%02d AREA:%02d", g_scenario, g_stage, g_area), 0x787850FFu,
                17, 0);
}

void eye(task_st*) {
    if (!g_pauseCount) {
        // float math as the original's single-precision instructions
        // (fsubs/fmadds/...), so no compiler-dependent x87 intermediates
        const f32 dx = ppc_fsubs(g_plX, g_eyeX), dz = ppc_fsubs(g_plZ, g_eyeZ);
        s16 yaw = get_atan2(dx, dz);
        const f32 dist = get_sqrt(ppc_fmadds(dx, dx, ppc_fmuls(dz, dz)));
        f32 distDiv = 9.0f, slopeDiv = 4.0f, slopeRelax = 32.0f;
        g_eyeYaw = static_cast<s16>(g_eyeYaw + static_cast<s16>(yaw - g_eyeYaw) / 8);
        const PadState& pad = g_pad[0];
        if ((g_plMode && g_plMode != 1) || pad.cstickLevel <= 4) {
            if (g_eyeFlags & 1) {
                const f32 dh = ppc_fsubs(g_eyeHeightTarget, g_eyeHeight);
                s16 d = static_cast<s16>(g_eyeTurnTo - g_eyeTurnFrom);
                g_eyeHeight = ppc_fmadds(dh, 0.0625f, g_eyeHeight);
                yaw = static_cast<s16>(yaw + d / 16);
                g_eyeYaw = static_cast<s16>(g_eyeYaw + d / 16);
                g_eyeTurnFrom = static_cast<s16>(g_eyeTurnFrom + d / 16);
                if (d > -18 && d < 18 && dh > -1.0f && dh < 1.0f) g_eyeFlags = 0;
            } else if (g_eyeFlags & 2) {
                s16 d = static_cast<s16>(g_eyeTurnTo - g_eyeTurnFrom);
                yaw = static_cast<s16>(yaw + d / 16);
                g_eyeYaw = static_cast<s16>(g_eyeYaw + d / 16);
                g_eyeTurnFrom = static_cast<s16>(g_eyeTurnFrom + d / 16);
                if (d > -18 && d < 18) g_eyeFlags = 0;
            }
            if ((!g_plMode || g_plMode == 1) && ((pad.trig & BTN_L) || (pad.trig & BTN_R))) {
                g_eyeTurnFrom = yaw;
                g_eyeFlags |= 1;
                g_eyeTurnTo = g_plYaw;
            }
        } else {
            s16 step = pad.stickLevel ? 136 : 273;
            distDiv = 6.0f;
            if (pad.cstickAngle >= 0x2000 && pad.cstickAngle <= 24576) {
                yaw = static_cast<s16>(yaw - step);
                g_eyeYaw = static_cast<s16>(g_eyeYaw - step);
            }
            if (pad.cstickAngle <= -8192 && pad.cstickAngle >= -24576) {
                yaw = static_cast<s16>(yaw + step);
                g_eyeYaw = static_cast<s16>(g_eyeYaw + step);
            }
            g_eyeFlags = 0;
        }
        if (!g_eyeFrames++) {
            distDiv = 1.0f;
            slopeDiv = 1.0f;
            slopeRelax = 1.0f;
        }
        f32 free;
        clg_wall_check3(g_plX, ppc_fadds(-3000.0f, g_plY), g_plZ, yaw, g_eyeDist, &free);
        f32 d;
        if (free >= g_eyeDist) {
            d = ppc_fadds(dist, ppc_fdivs(ppc_fsubs(g_eyeDist, dist), distDiv));
        } else {
            if (distDiv != 1.0f && ppc_fsubs(dist, free) > 1000.0f) {
                g_eyeTurnFrom = yaw;
                g_eyeFlags |= 2;
                g_eyeTurnTo = g_plYaw;
            }
            d = ppc_fadds(dist, ppc_fdivs(ppc_fsubs(free, dist), distDiv));
        }
        if (!g_word219C) g_plInputYaw = g_eyeYaw;
        g_eyeX = ppc_fmadds(-d, get_sin(yaw), g_plX);
        g_eyeZ = ppc_fmadds(-d, get_cos(yaw), g_plZ);
        g_eyeY = ppc_fadds(g_plY, g_eyeHeight);
        if (g_plCollide || g_plMode == 3) {
            f32 front = 0.0f, back = 0.0f;
            clg_floor_check(ppc_fmadds(300.0f, get_sin(g_eyeYaw), g_plX), ppc_fmadds(300.0f, get_cos(g_eyeYaw), g_plZ),
                            &front, nullptr, nullptr);
            clg_floor_check(ppc_fmadds(-300.0f, get_sin(g_eyeYaw), g_plX), ppc_fmadds(-300.0f, get_cos(g_eyeYaw), g_plZ),
                            &back, nullptr, nullptr);
            f32 slope = ppc_fsubs(back, front);
            if ((slope < 0.0f ? -slope : slope) > 1000.0f) slope = 0.0f;
            // g_eyeSlope + (k * slope - g_eyeSlope) / div, the product fused
            auto ease = [&](f32 k, f32 div) {
                g_eyeSlope = ppc_fadds(g_eyeSlope, ppc_fdivs(ppc_fmsubs(k, slope, g_eyeSlope), div));
            };
            if (g_plMode == 1) {
                if (slope < 0.0f)
                    ease(2.0f, slopeDiv);
                else if (slope > 0.0f)
                    ease(6.0f, slopeDiv);
                else
                    g_eyeSlope = ppc_fadds(g_eyeSlope, ppc_fdivs(-g_eyeSlope, slopeRelax));
            } else if (slope < 0.0f) {
                ease(2.0f, slopeRelax);
            } else if (slope > 0.0f) {
                ease(4.0f, slopeRelax);
            } else {
                g_eyeSlope = ppc_fadds(g_eyeSlope, ppc_fdivs(-g_eyeSlope, slopeRelax));
            }
            g_eyeY = ppc_fadds(g_eyeY, g_eyeSlope);
        }
        f32 ceil = 300000.0f;
        clg_floor_check(g_eyeX, g_eyeZ, &ceil, nullptr, nullptr);
        const f32 below = ppc_fsubs(ceil, 200.0f);
        if (g_eyeY > below && g_eyeY < ppc_fadds(2000.0f, ceil)) g_eyeY = below;
        g_eyePitch = get_atan2(-ppc_fsubs(ppc_fsubs(ppc_fadds(-1200.0f, g_plY), 300.0f), g_eyeY), d);
    }
    if (!g_word219C) {
        unit_matrix(&g_eyeMatrix);
        rot_x_matrix(g_eyePitch, &g_eyeMatrix);
        rot_y_matrix(g_eyeYaw, &g_eyeMatrix);
        trans_matrix(g_eyeX, g_eyeY, g_eyeZ, &g_eyeMatrix);
        set_camera(&g_eyeMatrix, fov_persp(g_eyeFov));
    }
}

// Debug free camera (g_word219C == 1).
void subeye(task_st*) {
    const PadState& pad = g_pad[0];
    if (!g_pauseCount && !g_subeyeLock) {
        if (pad.cstickLevel) {
            s16 a = pad.cstickAngle;
            if (a < -8192 || a > 0x2000) {
                if (a <= -24576 || a >= 24576) {
                    g_subeyePitch = static_cast<s16>(g_subeyePitch + 182);
                    if (g_subeyePitch > 0x2000) g_subeyePitch = 0x2000;
                }
            } else {
                g_subeyePitch = static_cast<s16>(g_subeyePitch - 182);
                if (g_subeyePitch < -16384) g_subeyePitch = -16384;
            }
            if (a >= 0x2000 && a <= 24576) g_subeyeYaw = static_cast<s16>(g_subeyeYaw - 182);
            if (a <= -8192 && a >= -24576) g_subeyeYaw = static_cast<s16>(g_subeyeYaw + 182);
        }
        if (pad.held & BTN_L) {
            g_subeyeDist = ppc_fadds(g_subeyeDist, 40.0f);
            if (g_subeyeDist > 100000.0f) g_subeyeDist = 100000.0f;
        } else if (pad.held & BTN_R) {
            g_subeyeDist = ppc_fsubs(g_subeyeDist, 40.0f);
            if (g_subeyeDist < 300.0f) g_subeyeDist = 300.0f;
        }
        if (g_word219C == 1) g_plInputYaw = g_subeyeYaw;
    }
    if (g_word219C == 1) {
        unit_matrix(&g_subeyeMatrix);
        trans_matrix(0.0f, 0.0f, -g_subeyeDist, &g_subeyeMatrix);
        rot_x_matrix(g_subeyePitch, &g_subeyeMatrix);
        rot_y_matrix(g_subeyeYaw, &g_subeyeMatrix);
        trans_matrix(g_plX, ppc_fsubs(g_plY, 1600.0f), g_plZ, &g_subeyeMatrix);
        set_camera(&g_subeyeMatrix, fov_persp(g_subeyeFov));
    }
}

// Event camera: looks from g_evEye[0..2] at g_evEye[3..5].
void eventeye(task_st*) {
    if (g_word219C != 2) {
        if (!g_evEyeOn) return;
        g_evEyeOn = 0;
    }
    f32 dz = ppc_fsubs(g_evEye[5], g_evEye[2]);
    f32 dx = ppc_fsubs(g_evEye[3], g_evEye[0]);
    f32 dy = ppc_fsubs(g_evEye[4], g_evEye[1]);
    f32 h = get_sqrt(ppc_fmadds(dx, dx, ppc_fmuls(dz, dz)));
    s16 yaw = get_atan2(dx, dz);
    s16 pitch = get_atan2(-dy, h);
    unit_matrix(&g_evEyeMatrix);
    rot_x_matrix(pitch, &g_evEyeMatrix);
    rot_y_matrix(yaw, &g_evEyeMatrix);
    trans_matrix(g_evEye[0], g_evEye[1], g_evEye[2], &g_evEyeMatrix);
    set_camera(&g_evEyeMatrix, fov_persp(g_evEyeFov));
}

void world(task_st* t) {
    u8* info = cur_area();
    disp_scl_mdl(ptr<u8>(rd32(info + 32)), rds16(info + 36));
    if (t->at<s32>(40)) {
        if (g_sclCur >= 0) {
            disp_scl(g_sclCur);
            if (g_stage < 11) minimap_flag_on(g_sclCur);
        }
        if (g_sclNext >= 0 && g_sclCur != g_sclNext) {
            disp_scl(g_sclNext);
            if (g_stage < 11) minimap_flag_on(g_sclNext);
        }
    }
    set_shadow(g_plX, g_plY, g_plZ, -14563, -8192, 1.0f);
    if (g_stage == 2 && g_area == 22) {
        set_shadow(g_plX, g_plY, g_plZ, -3640, 17294, 3.0f);
    } else if (g_stage == 2 && g_area == 21) {
        set_shadow(g_plX, g_plY, g_plZ, -8192, -4004, 3.0f);
    } else if ((g_stage == 7 && g_area == 1) || (g_stage == 8 && g_area == 7) || (g_stage == 10 && g_area == 2)) {
        set_shadow(g_plX, g_plY, g_plZ, -14563, -8192, 3.0f);
    } else if (g_stage == 10 && g_area == 19) {
        set_shadow(g_plX, g_plY, g_plZ, -14563, -8192, 2.5f);  // lfs 0x805AC7A0
    }
    cell_filter();
}

// The rectangle of the stage 5 alarm floor (areas 1 and 2) that time_count's clock runs in.
s32 on_alarm_floor() {
    return check_on(rdf32(gc<u8>(0x8024B9F0)), rdf32(gc<u8>(0x8024B9F4)), rdf32(gc<u8>(0x8024B9F8)),
                    rdf32(gc<u8>(0x8024B9FC)));
}

// Stage 2 escape countdown and the stage 5 alarm / stage-select timers.
void time_count(task_st* t) {
    s8& mode = t->mode;
    u8& sub = t->ref<u8>(25);
    s16& alpha = t->ref<s16>(40);
    if (g_stage == 2 && g_scenario == 2 && !check_flag(747)) {
        if (g_areaTimer <= 0) return;
        if (g_area >= 10) {
            g_encWalk = 0.0f;
            g_encWalk2 = 0.0f;
        }
        switch (mode) {
        case 0:
            music_start_original();  // port: music shuffle
            Stream_Start(31);
            ++mode;
            break;
        case 1:
            if (sub == 1) {
                alpha = static_cast<s16>(alpha - 2);
                if (alpha <= 30) --sub;
            } else if (!sub) {
                alpha = static_cast<s16>(alpha + 2);
                if (alpha >= 96) ++sub;
            }
            if ((!g_plMode || g_plMode == 1) && !g_gameDisp2) {
                if (!g_pauseCount) {
                    s32 before = g_areaTimer--;
                    if (before == 1) {
                        g_pauseCount = 1;
                        g_plMode = 2;
                        g_plStep = 0;
                        g_areaTimer = 1;
                        Se_On(0, 61, nullptr);
                        sub = 0;
                        alpha = 0;
                        ++mode;
                    }
                    if (!(g_areaTimer % 60)) Se_On(0, 60, nullptr);
                }
                if (g_dispMode != 3) {
                    print_mes2(150, 376, 24, -1, -1, name2id("common"), 90, 2);
                    print_number_font(78, 376, make_str("%03d", g_areaTimer / 60), 3, 2);
                    print_number_font(158, 376, make_str("%02d", 100 * (g_areaTimer % 60) / 60), 3, 2);
                    disp_sprite(48, 370, 461, 0xFFFFFFFFu, 18, 2, nullptr);
                }
            }
            if (g_dispMode != 3 && !g_gameDisp2)
                disp_panel(0, 0, 640, 448, static_cast<u32>(alpha) | 0x80000000u, 18, 5);
            break;
        case 2:
            g_pauseCount = 1;
            alpha = static_cast<s16>(alpha + 4);
            if (alpha >= 255) {
                Se_Off(0, 61);
                alpha = 255;
                ++mode;
            }
            disp_panel(0, 0, 640, 448, static_cast<u32>(alpha) | 0xFFFFFF00u, 18, 1);
            break;
        case 3: {  // game over choice
            g_plMode = 2;
            g_pauseCount = 1;
            g_plStep = 0;
            if (g_pad[0].repeat & BTN_UP)
                --sub;
            else if (g_pad[0].repeat & BTN_DOWN)
                ++sub;
            if (static_cast<s8>(sub) > 2) sub = 0;
            if (sub & 0x80) sub = 2;
            s8 s = static_cast<s8>(sub);
            const u8* pos = gc<u8>(0x8028BA28);
            disp_sprite(rds16(pos + 4 * s), rds16(pos + 4 * s + 2), 183, 0xFFFFFFFFu, 18, 1, nullptr);
            const u8* items = gc<u8>(0x8028BA1C);
            for (s32 i = 0; i < 3; ++i)
                disp_sprite(rds16(items + 4 * i), rds16(items + 4 * i + 2), static_cast<s16>(i + 184), 0xFFFFFFFFu,
                            18, 1, nullptr);
            disp_sprite(176, 111, 182, 0xFFFFFFFFu, 18, 1, nullptr);
            disp_panel(0, 0, 640, 448, 0xFFFFFFFFu, 18, 1);
            if (s != static_cast<s8>(sub)) Se_On(0, 0, nullptr);
            if (g_pad[0].trig & BTN_A) {
                Se_On(0, 1, nullptr);
                set_fade_out();
                ++mode;
            }
            break;
        }
        case 4:
            g_pauseCount = 1;
            g_plMode = 2;
            g_plStep = 0;
            disp_panel(0, 0, 640, 448, 0xFFFFFFFFu, 18, 2);
            if (!check_fade()) {
                if (sub == 1) {
                    g_gameMode = 11;
                    g_gameMode2 = -2;
                } else if (sub) {
                    g_gameMode = 10;
                    g_gameMode2 = -1;
                } else {
                    b_pl_recover_bed();
                    g_gameMode = 7;
                    g_gameMode2 = 134984;
                    g_areaTimer = 0;
                    for (s16 f : {360, 361, 362, 369, 626, 354, 373, 374, 375, 376, 377, 378, 379, 380, 381}) flag_off(f);
                }
                t->parent->child_done = 1;
                kill_task(t);
            }
            break;
        default: break;
        }
        return;
    }
    if (!check_flag(747) || g_dispMode == 3) {
        if (g_stage != 5) return;
        Se_Change(0, 61, g_pauseCount ? 0 : 80, 64, 64);
        if (!g_dispMode || g_area > 2 || g_pauseCount) return;
        s32 on = on_alarm_floor();
        u8& caught = t->ref<u8>(28);
        auto alarm = [&] {
            Se_Off(0, 61);
            Se_On(0, 105, nullptr);
            g_plAnim = 8;
            g_plMode = 7;
            g_plStep = 0;
            caught = 0;
            sub = 1;
        };
        if (g_areaTimer < 0) {
            g_areaTimer = 1 - g_areaTimer;
            alarm();
        }
        if (!on && !mode) {
            g_areaTimer = 0;
            return;
        }
        if (on == 1 && !sub) {
            if (g_areaTimer >= 440) {
                Se_Off(0, 61);
                g_areaTimer = 0;
                mode = 0;
            } else {
                ++g_areaTimer;
            }
        }
        if (!sub) {
            if (on && g_areaTimer <= 240) {
                if (g_areaTimer == 60 || g_areaTimer == 120 || g_areaTimer == 180) {
                    Se_On(0, 60, nullptr);
                } else if (g_areaTimer == 240) {
                    Se_On(0, 61, nullptr);
                    ++mode;
                }
            }
            if (g_areaTimer >= 240 && g_areaTimer < 420 && ((g_pad[0].stickLevel && !g_plMode) || g_plMode == 1))
                alarm();
        }
        if (static_cast<s8>(sub) == 1) {
            bool wait = static_cast<s8>(caught) < 90;
            ++caught;
            if (!wait) {
                t->child_done = 0;
                make_kaiwawin(name2id("kaiwa05"), 6, t);
                ++sub;
            }
        } else if (static_cast<s8>(sub) == 2 && t->child_done) {
            t->child_done = 0;
            make_script(363, t);
            g_areaTimer = 0;
            ++mode;
        }
        return;
    }
    if (check_flag(748)) return;
    // Debug time attack display (flag 747 set, 748 not yet).
    u16& hi = reinterpret_cast<u16*>(&g_areaTimer)[1];
    u16& lo = reinterpret_cast<u16*>(&g_areaTimer)[0];
    if (g_pad[0].trig & 0x10) lo = 44;
    switch (static_cast<u8>(mode)) {
    case 0:
        if (hi > 5) ++mode;
        break;
    case 1:
        --hi;
        if (hi <= 0x8CA0) {
            flag_on(747);
            ++mode;
        }
        break;
    case 2: {
        --hi;
        u32 minutes = hi / 3600u;
        print_font(24, 24, gc<char>(0x8024BBA4), 0, 5);
        print_number_font(48, 48, make_str("%d", minutes % 60), 0, 5);
        print_number_font(120, 48, make_str("%d", static_cast<s32>(hi % 3600u) / 60), 0, 5);
        print_number_font(192, 48, make_str("%d", lo), 0, 5);
        disp_panel(0, 12, 240, 84, 0x18188080u, 18, 5);
        break;
    }
    case 4:
        t->parent->child_done = 1;
        mode = 100;
        break;
    case 10:
        g_plMode = 2;
        g_plStep = 0;
        print_font(240, 240, gc<char>(0x8024BBB4), 0, 5);
        if (g_pad[0].trig & BTN_A) ++mode;
        break;
    case 11:
        flag_on(748);
        print_font(240, 240, gc<char>(0x8024BBB4), 0, 5);
        g_gameMode2 = 131653;
        g_gameMode = 7;
        t->parent->child_done = 1;
        g_plMode = 0;
        g_plStep = 0;
        mode = 100;
        break;
    default: break;
    }
}

void load_area_archives(task_st* t, bool stageChanged) {
    t->at<s32>(44) = 0;
    if (!serch_texture(name2id("minimap")) || stageChanged) {
        static const u32 fcommon[3] = {0x8024BB2C, 0x8024BB40, 0x8024BB54};
        static const u32 scommon2[3] = {0x8024BB68, 0x8024BB7C, 0x8024BB90};
        s32 lang = g_language == 1 ? 1 : (g_language ? 2 : 0);
        make_arc_tbl(0, 1, gc_str(fcommon[lang]));
        if (g_stage == 2)
            make_arc_tbl(1, 2, gc_str(scommon2[lang]));
        else
            make_arc_tbl(1, 2, arc_name(0x802B7C0C, g_stage));
        static const u32 stageArc[3] = {0x802B7C38, 0x802B7C64, 0x802B7C90};
        make_arc_tbl(2, 3, arc_name(stageArc[lang], g_stage));
        if (special_area_arc(3, 4) < 0) make_arc_tbl(3, 4, gc_str(rd32(cur_area() + 4)));
        make_arc_tbl(4, 99, nullptr);
        if (!g_word2090) t->at<s32>(44) = 1;
    } else {
        if (special_area_arc(0, 4) < 0) make_arc_tbl(0, 4, gc_str(rd32(cur_area() + 4)));
        make_arc_tbl(1, 99, nullptr);
    }
    g_word21CE = 5;
    load_arc(0);
}

void field(task_st* t) {
    switch (t->mode) {
    case 0: {
        bool changed = false;
        if (g_gameMode2 >= 0) {
            s32 stage = (g_gameMode2 >> 16) & 0xFF;
            changed = stage != g_prevStage;
            g_stage = stage;
            g_prevStage = stage;
            g_area = (g_gameMode2 >> 8) & 0xFF;
            g_startPos = g_gameMode2 & 0xFF;
            u8* info = cur_area();
            u8* sp = ptr<u8>(rd32(info + 8));
            for (s16 n = rds16(info + 12); n > 0; --n, sp += 24)
                if (rd32(sp) == static_cast<u32>(g_startPos)) break;
            g_plX = static_cast<f32>(0.1 + rdf32(sp + 4));
            g_plZ = static_cast<f32>(0.1 + rdf32(sp + 8));
            g_plYaw = rds16(sp + 12);
            g_eyeHeight = ppc_fadds(-2400.0f, rdf32(sp + 20));
            g_eyeYaw = static_cast<s16>(g_plYaw + rds16(sp + 16));
            g_sclCur = rds16(sp + 14);
            g_sclNext = -1;
        }
        walk_notice_area();  // port: the notice about the walking speed
        load_area_archives(t, changed);
        ++t->mode;
        break;
    }
    case 1:
        if (t->at<s32>(44)) disp_loading();
        if (!arc_sync(0)) {
            if (set_flag_npc())
                ++t->mode;
            else
                t->mode = 3;
        }
        break;
    case 2:
        if (t->at<s32>(44) && !g_word2090) disp_loading();
        if (!arc_sync(0)) ++t->mode;
        break;
    case 3: {
        if (g_word2090) break;
        quicksave::place_player();  // port: a quick load's exact position instead of the entrance
        clear_chr_info();
        clear_clg_rect();
        clear_clg_circle();
        clear_minimap_tbl();
        init_particle(t, 0x24290000);
        u8* info = cur_area();
        if (g_scenario != 2 || g_areaTimer <= 0 || check_flag(747)) Stream_Start(rds16(info));
        t->child_done = 0;
        task_st* pl = make_task(player, t, 0x24220000u);
        clg_floor_check(g_plX, g_plZ, &g_plY, &g_plFloorAttr, &g_plFloorColor);
        g_plChr = alloc_chr_info(name2id("p00"));
        g_plChr->anim = 0;
        g_plChr->frame = 0;
        g_plChr->loop = 1;
        set_chr_anim(g_plChr);
        g_encWalk = 0.0f;
        g_encWalk2 = 0.0f;
        g_encRate = 0;
        g_plCollide = 1;
        g_plBlend = 17;
        g_plShake = 0;
        g_plFrames = 0;
        g_plMode = 0;
        g_plStep = 0;
        make_muffler(pl);
        make_task(eye, t, 0x24240000u);
        g_eyeDist = 3500.0f;
        g_eyeHeightTarget = g_eyeHeight;
        g_eyeFov = 54;
        g_eyeX = ppc_fmadds(-g_eyeDist, get_sin(g_eyeYaw), g_plX);
        g_eyeY = ppc_fadds(g_plY, g_eyeHeight);
        g_eyeZ = ppc_fmadds(-g_eyeDist, get_cos(g_eyeYaw), g_plZ);
        g_eyePitch = get_atan2(-ppc_fsubs(-1500.0f, g_eyeY), g_eyeDist);
        g_plInputYaw = g_eyeYaw;
        g_eyeFlags = 0;
        g_eyeSlope = 0.0f;
        g_eyeFrames = 0;
        g_eyeB7658 = 0;
        make_task(subeye, t, 0x24240000u);
        g_subeyeLock = 0;
        make_task(eventeye, t, 0x24260000u);
        g_evEyeOn = 0;
        g_fldB7710 = 0;
        task_st* tc = make_task(time_count, t, 0x24260000u);
        tc->mode = 0;
        tc->at<u8>(25) = 0;
        tc->at<s16>(40) = 0;
        if (g_stage == 5) g_areaTimer = 0;
        task_st* w = make_task(world, t, 0x24250000u);
        s16 first = 0, last = 0;
        get_arc_index(4, 6, &first, &last);
        w->at<s32>(40) = last - first + 1;
        set_fog(rdf32(info + 48), rdf32(info + 52), rd32(info + 56), 1);
        w->mode = 0;
        make_minimap(t);
        make_lockon(t);
        if (g_gameMode2 >= 0) make_stage_name(t);
        make_part(ptr<u8>(rd32(info + 40)), rds16(info + 44), t);
        g_pauseCount = 0;
        set_fade_in();
        ++t->mode;
        break;
    }
    case 4:
        objective_field_frame();  // port: the load recap window (objective_manual.cpp); reads only
        checklist_field_frame();  // port: --checklist-log (pause_ext_checklist_manual.cpp); reads only
        // port: a confirmed quick load ends the field the way a game over's Continue does
        if (quicksave::leave_field()) t->child_done = 1;
        if (t->child_done) {
            g_pauseCount = 1;
            if (g_gameMode != 8 && get_fade_alpha() < 255) set_fade_out();
            ++t->mode;
        } else {
            s32 p = g_pauseCount;
            if (p < 2 && (g_pad[1].trig & BTN_START)) {  // debug window on the second pad
                g_pauseCount = 1 - p;
                if (p != 1) make_dbgwin(t);
            } else if (!p && (!g_plMode || g_plMode == 1) && !check_fade()) {
                if ((g_pad[0].trig & BTN_Y) || mem<s16>(0x804A32A4u) > 120) {
                    g_pauseCount = 2;
                    pause_ext_latch();  // port: the field menu's Extras entry (pause_ext_manual.cpp)
                    make_cockpit(t);
                } else if (g_pad[0].trig & BTN_X) {
                    g_pauseCount = 2;
                    make_blockmap(t);
                }
            }
        }
        break;
    case 5:
        quicksave::leaving_field();  // port: (a door or an encounter of the same frame does not win)
        if (!check_fade()) {
            set_fog(300000.0f, 300000.0f, 0, 1);
            g_pauseCount = 0;
            ex_kill_task(0x24210000u, 0x242F0000u);
            if (g_gameMode == 8) {
                Stream_Stop_All();
                g_word2090 = 0;
                make_conline(t);
            }
            Se_Off_Grp(-1);
            while (static_cast<s16>(Serch_PushARAM()) != 1) Se_Pop();
            t->parent->child_done = 1;
            kill_task(t);
        }
        break;
    default: break;
    }
}
}  // namespace

bool is_field_task(const task_st* t) { return t->func == field; }

// port (field.h). time_count's two clocks by its own conditions: the chapter 2 bomb countdown in every
// area it runs through, and the alarm floor in the middle of stage 5's areas 1 and 2 (walking while the
// alarm is on gets him caught, so a faster walk covers more of the floor between two alarms; the clock
// stands still outside the floor, but an alarm that is on stays on there); then the area's timed parts,
// and the conveyor belts of stage 5, which are faster than the original walk (the push of the last
// frame, taken by player() on the next one).
constexpr const char* kBelt = "a conveyor belt";
const char* walk_speed_held() {
    if (g_stage == 2 && g_scenario == 2 && !check_flag(747) && g_areaTimer > 0) return "the countdown";
    if (g_stage == 5 && g_area <= 2 && !check_flag(747) && (g_areaTimer > 0 || on_alarm_floor())) return "the factory's alarm";
    if (g_plPushX != 0.0f || g_plPushZ != 0.0f) return kBelt;
    return timed_gimmick();
}
const char* walk_speed_timed() {
    const char* held = walk_speed_held();
    return held == kBelt ? nullptr : held;
}
void walk_notice_title() { g_walkToldStage = -1; }

void make_field(task_st* parent) {
    task_st* t = make_task(field, parent, 0x24200000u);
    t->mode = 0;
    t->at<s16>(40) = 0;
    t->at<s32>(44) = 0;
}

void eventeye_on(s16 id, f32 x, f32 y, f32 z, f32 tx, f32 ty, f32 tz, s32 fov) {
    g_evEyeId = id;
    g_evEye[0] = x;
    g_evEye[1] = y;
    g_evEye[2] = z;
    g_evEye[3] = tx;
    g_evEye[4] = ty;
    g_evEye[5] = tz;
    g_evEyeFov = fov;
    g_evEyeOn = 1;
}

void check_encount(task_st* t, s32 force) {
    u8* info = cur_area();
    s16 count = rds16(info + 20);
    const u8* e = ptr<u8>(rd32(info + 16));
    s32 i = 0;
    f32 minWalk = 0.0f, minWalk2 = 0.0f;
    s32 rate = 0, battle = 0;
    const int encounterRate = challenge::encounter_rate();
    for (; i < count; ++i, e += 36) {
        if (g_plX >= rdf32(e + 4) && g_plZ >= rdf32(e + 8) && g_plX <= rdf32(e + 12) && g_plZ <= rdf32(e + 16) &&
            g_scenario >= rds32(e + 32))
            break;
    }
    if (i < count) {
        if (rds16(e) < 0) {
            g_encRate = 0;
            g_encWalk2 = 0.0f;
            g_encWalk = 0.0f;
            return;
        }
        minWalk = rdf32(e + 20);
        minWalk2 = static_cast<f32>(b_get_range(static_cast<s32>(rdf32(e + 24))));
        rate = rds32(e + 28);
        battle = rds16(e) | (g_stage << 16) | (g_area << 8);
        // port: encounter_rate (host.h) other than 100 scales the distances walked before a random
        // encounter roll (the least one since the last encounter and the one between two rolls) by
        // 100 / rate: at twice the rate half the way lies between two encounters (0, which the
        // challenge rule No random battles gives as well: no rolls, below)
        if (encounterRate != 100 && encounterRate > 0) {
            minWalk = minWalk * 100.0f / static_cast<f32>(encounterRate);
            minWalk2 = minWalk2 * 100.0f / static_cast<f32>(encounterRate);
        }
    }
    if (i == count) {
        g_encRate = 0;
        g_encWalk2 = 0.0f;
        g_encWalk = 0.0f;
    } else if (force) {
        g_encWalk = 0.0f;
        g_encWalk2 = 0.0f;
        g_encRate = 0;
        g_gameMode = 8;
        g_gameMode2 = battle;
        t->parent->child_done = 1;
    } else if (encounterRate != 0 && g_encWalk >= minWalk && g_encWalk2 >= minWalk2) {
        if (!rate) g_encRate = -1;
        g_encRate += rate;
        g_encWalk2 = 0.0f;
        if (g_encRate >= game_rand() % 100) {
            g_encWalk = 0.0f;
            g_encWalk2 = 0.0f;
            g_encRate = 0;
            if (g_word21A0 && host_config().testEncounterCount) {
                // port: --test-encounter-count: the encounter is counted and the walk goes on
                static int encounters = 0;
                log_info("test: random encounter %d (battle %06X) after frame %u", ++encounters,
                         static_cast<unsigned>(battle), host_frame_count());
            } else if (g_word21A0) {
                g_gameMode2 = battle;
                g_gameMode = 8;
                t->parent->child_done = 1;
            }
        }
    }
}

// Screen tint: four quads meeting in the centre with per-corner colors
// from the area info (skipped in sub windows and when the blend is 17).
void cell_filter() {
    const u8* info = cur_area();
    if (g_dispMode == 3 || g_gameDisp2 || rds32(info + 92) == 17) return;
    auto c = [&](s32 i) { return rd32(info + 4 * i); };
    POLY_DIRECT* v = g_cellFilter;
    v[0] = {320.0f, 0.0f, 0.0f, c(16), 1.0f, 0.0f};
    v[1] = {320.0f, 224.0f, 0.0f, 0, 1.0f, 1.0f};
    v[2] = {0.0f, 0.0f, 0.0f, c(15), 0.0f, 0.0f};
    v[3] = {0.0f, 224.0f, 0.0f, c(18), 0.0f, 1.0f};
    v[4] = {320.0f, 0.0f, 0.0f, c(16), 0.0f, 0.0f};
    v[5] = {640.0f, 0.0f, 0.0f, c(17), 1.0f, 0.0f};
    v[6] = {320.0f, 224.0f, 0.0f, 0, 0.0f, 1.0f};
    v[7] = {640.0f, 224.0f, 0.0f, c(19), 1.0f, 1.0f};
    v[8] = {0.0f, 224.0f, 0.0f, c(18), 0.0f, 0.0f};
    v[9] = {320.0f, 224.0f, 0.0f, 0, 1.0f, 0.0f};
    v[10] = {0.0f, 448.0f, 0.0f, c(20), 0.0f, 1.0f};
    v[11] = {320.0f, 448.0f, 0.0f, c(21), 1.0f, 1.0f};
    v[12] = {640.0f, 224.0f, 0.0f, c(19), 1.0f, 0.0f};
    v[13] = {640.0f, 448.0f, 0.0f, c(22), 1.0f, 1.0f};
    v[14] = {320.0f, 224.0f, 0.0f, 0, 0.0f, 0.0f};
    v[15] = {320.0f, 448.0f, 0.0f, c(21), 0.0f, 1.0f};
    disp_free_sprite(v, 4, name2id("white"), rds32(info + 92), 14);
}
