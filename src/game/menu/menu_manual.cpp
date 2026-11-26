// Menu-side functions reconstructed by hand; work/tools/gen_module.py skips
// the addresses listed here.
#include "game/menu/menu.h"

#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/sdk/dolphin.h"

#include <cstddef>
#include <cstring>

// ------------------------------------------------------------ gbaradar.o
// The Game Boy Advance treasure radar. The field menu's "Treasure Radar"
// entry sets g_gbaRequest = 1; gbaradar() (once per logic frame) then
// searches controller sockets 2, 3 and 4 for 100 frames each, sends the GBA
// program (data/bin/gbaradar.bin) with GBAJoyBootAsync, checks the program's
// game code in a handshake and from then on sends, every frame, the
// positions of up to four hidden items near the player (entry_gba_item,
// registered by the area's hidden item boxes while the radar is on). The SDK
// talks to the port's virtual GBA (platform/gba_link.cpp), which is only
// connected while the player has the radar switched on in the settings; with
// it off every probe finds nothing, as on a console without a GBA.

namespace {

// 0x80551400 + 0x2C * channel (native byte order).
struct GbaParam {
    s32 state;        // +0x00 DoProbe 0..5, DoCommunicate 6 (linked) .. 9
    u32 siType;       // +0x04 SIProbe result of the channel (SI_GBA once a GBA answered)
    s32 bootResult;   // +0x08 1: the program must be sent; the JoyBoot callback stores its result
    s32 timer;        // +0x0C frames
    u8 gbaCode[4];    // +0x10 the game code the GBA program offers in the handshake
    s32 sendIndex;    // +0x14 next item packet
    u8 packet[4][4];  // +0x18 packets: 0, item slot (4: none), x / 1000, z / 1000
    s8 chan;          // +0x28
    u8 joyStat;       // +0x29 the GBA's JOY status byte
    u8 bootPercent;   // +0x2A GBAGetProcessStatus
    u8 readOk;        // +0x2B
};
static_assert(sizeof(GbaParam) == 0x2C && offsetof(GbaParam, chan) == 0x28 && offsetof(GbaParam, packet) == 0x18);

GbaParam* gba_param(s32 chan) { return &G<GbaParam>(0x80551400 + 0x2C * chan); }
// DVDDiskID of the inserted disc (load_gba_image): its first four bytes are the game code.
u8* disk_code() { return reinterpret_cast<u8*>(static_cast<std::uintptr_t>(G<u32>(0x805ABD60))); }

// The step gbaradar takes on its channel, inlined three times in the original: a GBA is talked
// to, any other device is dropped (with a pad reset) once the pad library no longer sees it, an
// empty channel is probed. Returns the PADReset mask (0: none; srw shifts it out for channel -1).
u32 gba_port_step(s32 chan) {
    GbaParam* p = gba_param(chan);
    if (p->siType == SI_GBA) {
        if (!DoCommunicate(reinterpret_cast<u8*>(p))) {
            p->siType = 0;
            p->state = 0;
        }
    } else if (p->siType) {
        if (G<s8>(0x804785BC + 12 * chan + 10) == -1) {  // g_padStatus[chan].err: PAD_ERR_NO_CONTROLLER
            p->siType = 0;
            p->state = 0;
            const u32 shift = static_cast<u32>(chan) & 63;
            return shift < 32 ? 0x80000000u >> shift : 0;
        }
    } else {
        DoProbe(reinterpret_cast<u8*>(p));
    }
    return 0;
}

}  // namespace

// 80096B70 gbaradar__Fv
void gbaradar() {
    // the registered items relative to the player, turned so that the camera looks along +z
    for (s32 i = 0; i < 8; ++i) G<f32>(0x805313E0 + 4 * i) = 120000.0f;
    if (g_gameMode == 7) {
        for (s32 i = 0; i < G<s32>(0x805ABD68); ++i) {
            const f32 dx = ppc_fsubs(G<f32>(0x805313C0 + 8 * i), g_plX);
            const f32 dz = ppc_fsubs(G<f32>(0x805313C4 + 8 * i), g_plZ);
            if (!((dx >= 0.0f ? dx : -dx) < 120000.0f)) continue;
            if (!((dz >= 0.0f ? dz : -dz) < 120000.0f)) continue;
            const f32 dzSin = ppc_fmuls(dz, get_sin(static_cast<s16>(-g_eyeYaw)));
            G<f32>(0x805313E0 + 8 * i) = ppc_fmadds(dx, get_cos(static_cast<s16>(-g_eyeYaw)), dzSin);
            const f32 dxSin = -ppc_fmuls(dx, get_sin(static_cast<s16>(-g_eyeYaw)));
            G<f32>(0x805313E4 + 8 * i) = ppc_fmadds(dz, get_cos(static_cast<s16>(-g_eyeYaw)), dxSin);
        }
    }
    u32 reset = 0;
    if (g_gbaRequest == 1) {
        // the menu asks for the radar: already linked, or a new search from socket 2
        if (g_gbaPort > 0 && gba_param(g_gbaPort)->state == 6) {
            g_gbaStatus = 3;
            g_gbaRequest = 0;
            reset = gba_port_step(g_gbaPort);
        } else {
            for (s32 c = 0; c < 4; ++c) {
                std::memset(gba_param(c), 0, sizeof(GbaParam));
                gba_param(c)->chan = static_cast<s8>(c);
            }
            g_gbaPort = 1;
            g_gbaStatus = 0;
            g_gbaSearch = 0;
            g_gbaRequest = 2;
            g_gbaNoProbe = 0;
        }
    } else if (g_gbaRequest == 0) {
        // keep the link: 25 frames without it switch the radar off
        if (g_gbaPort > 0) {
            const u32 mask = gba_port_step(g_gbaPort);
            if (mask) PADReset(mask);
            if (gba_param(g_gbaPort)->state == 6) {
                g_gbaLost = 0;
            } else if (++g_gbaLost == 25) {
                g_gbaPort = -1;
                g_gbaStatus = 0;
            }
        }
    } else if (g_gbaRequest == 2) {
        // searching: 100 frames per socket, not counted while the program is being sent
        const s32 state = gba_param(g_gbaPort)->state;
        if (state == 6) {
            g_gbaStatus = 2;
            g_gbaLost = 0;
            g_gbaRequest = 0;
        } else if (state == 5) {
            g_gbaStatus = 1;
        } else if (++g_gbaSearch == 100) {
            if (g_gbaStatus == 1) g_gbaPort = 4;  // the program was sent and never answered: give up
            g_gbaStatus = 0;
            if (g_gbaPort == 4) {
                g_gbaRequest = 0;
                g_gbaPort = -1;
            } else {
                g_gbaSearch = 0;
                ++g_gbaPort;
            }
        }
        // (after giving up this steps "channel -1", the GbaParam just before the table at the end
        // of the GBA program's buffer, which probes channel 0 once, as on the console)
        reset = gba_port_step(g_gbaPort);
    }
    if (reset) PADReset(reset);
    G<s32>(0x805ABD68) = 0;
}

// 800970E8 DoCommunicate__FP8GbaParam
// Linked (state 6): one exchange per frame, the four item slots (or one "no items" packet outside
// the field). A word the GBA has not taken yet is waited for, 30 frames at most (state 9 resumes
// there); 0 drops the link.
s32 DoCommunicate(u8* raw) {
    GbaParam* p = reinterpret_cast<GbaParam*>(raw);
    bool resume = false;
    if (p->state == 8) return 0;
    if (p->state > 8) {
        if (p->state >= 10) return 0;
        resume = true;  // 9: a word was still waiting
    } else if (p->state == 6) {
        p->state = 7;
        p->timer = 30;
    } else if (p->state < 6) {
        return 0;
    }
    if (!resume) {
        if (GBAGetStatus(p->chan, &p->joyStat) || (p->joyStat & 0x30) != 0x30) return 0;
        if (p->joyStat & GBA_JSTAT_RECV) goto wait;
        p->state = 9;
        p->sendIndex = 0;
        p->timer = 30;
    }
    for (;;) {
        if (!resume) {
            u8* pk = p->packet[0] + 4 * p->sendIndex;
            if (g_gameMode == 7 && G<s32>(0x805ABD68)) {
                const s32 i = p->sendIndex;
                pk[0] = 0;
                pk[1] = static_cast<u8>(i);
                pk[2] = static_cast<u8>(static_cast<s32>(ppc_fdivs(G<f32>(0x805313E0 + 8 * i), 1000.0f)));
                pk[3] = static_cast<u8>(static_cast<s32>(ppc_fdivs(G<f32>(0x805313E4 + 8 * i), 1000.0f)));
                if (GBAWrite(p->chan, pk, &p->joyStat) || (p->joyStat & 0x30) != 0x30) return 0;
                p->sendIndex += 1;
            } else {
                pk[0] = 0;
                pk[1] = 4;
                pk[2] = 120;
                pk[3] = 120;
                if (GBAWrite(p->chan, pk, &p->joyStat) || (p->joyStat & 0x30) != 0x30) return 0;
                p->sendIndex += 4;
            }
        }
        resume = false;
        if (GBAGetStatus(p->chan, &p->joyStat) || (p->joyStat & 0x30) != 0x30) return 0;
        if (p->joyStat != 0x30) break;
        if (p->sendIndex == 4) {
            p->state = 6;
            return 1;
        }
    }
wait:
    if (!p->timer) return 0;
    --p->timer;
    return 1;
}

// 80097370 DoProbe__FP8GbaParam
// 0/1 probe the channel; 2 resets the GBA and checks that it runs the radar program this session
// sent (it offers the game code, takes the disc's code back and then reports PSF0 | PSF1), else
// after 30 frames 4/5 send the program (GBAJoyBootAsync, retried each frame for 60 frames); 3
// waits until the GBA is gone (a program this session did not send is not taken).
s32 DoProbe(u8* raw) {
    GbaParam* p = reinterpret_cast<GbaParam*>(raw);
    switch (p->state) {
    case 0:
        p->bootResult = 1;
        if (g_gbaNoProbe) return 0;
        [[fallthrough]];
    case 1: {
        p->bootPercent = 0;
        p->readOk = 0;
        const u32 type = SIProbe(p->chan);
        if (type == SI_ERROR_BUSY || type == SI_ERROR_NO_RESPONSE || type == SI_ERROR_UNKNOWN) return 0;
        if (type != SI_GBA) {
            p->siType = type;
            return 0;
        }
        p->state = 2;
        p->timer = 30;
        [[fallthrough]];
    }
    case 2:
        if (GBAReset(p->chan, &p->joyStat) == GBA_READY) {
            s32 err = GBAGetStatus(p->chan, &p->joyStat);
            if (!err) {
                if (p->joyStat == 0x28) {
                    u8 word[4];
                    err = GBARead(p->chan, word, &p->joyStat);
                    if (!err) {
                        std::memcpy(p->gbaCode, word, 4);
                        p->readOk = 1;
                    }
                } else {
                    err = 1;
                }
            }
            if (!err) {
                p->siType = SI_GBA;
                if (std::memcmp(p->gbaCode, disk_code(), 4) != 0 || p->bootResult) {
                    p->state = 3;
                    return 0;
                }
                err = GBAGetStatus(p->chan, &p->joyStat);
                if (!err) {
                    if (p->joyStat == 0x20) {
                        err = GBAWrite(p->chan, disk_code(), &p->joyStat);
                        if (!err) err = GBAGetStatus(p->chan, &p->joyStat);
                        if (!err) err = p->joyStat != 0x30;
                    } else {
                        err = 1;
                    }
                }
                if (!err) {
                    g_gbaNoProbe = 1;
                    p->state = 6;
                    return 0;
                }
            }
            p->state = 2;
        }
        if (p->timer) {
            --p->timer;
        } else {
            p->state = 4;
            p->bootResult = 1;
        }
        return 0;
    case 3:
        if (SIProbe(p->chan) != SI_GBA) p->state = 0;
        return 0;
    case 4:
        p->state = 5;
        p->timer = 60;
        [[fallthrough]];
    case 5:
        if (!p->bootResult) {
            p->state = 1;
        } else if (GBAGetProcessStatus(p->chan, &p->bootPercent) == GBA_BUSY) {
            if (p->timer) --p->timer;
        } else if (p->timer) {
            --p->timer;
            GBAJoyBootAsync(p->chan, 2 * p->chan, 2, &G<u8>(0x80531400), static_cast<u32>(G<s32>(0x805ABD64)),
                            &p->joyStat, sub_800976B8);
        } else {
            p->state = 0;
        }
        return 0;
    default: return 0;
    }
}

// 800976B8 sub_800976B8
// GBAJoyBootAsync's callback: the result of sending the program (0: it runs).
void sub_800976B8(s32 chan, s32 ret) { gba_param(chan)->bootResult = ret; }

// 800976D0 entry_gba_item__Fff
void entry_gba_item(f32 x, f32 z) {
    s32 n = G<s32>(0x805ABD68);
    if (n == 4) return;
    G<s32>(0x805ABD68) = n + 1;
    G<f32>(0x805313C0 + 8 * n) = x;
    G<f32>(0x805313C4 + 8 * n) = z;
}

// 80097700 init_gbaradar_status__Fv
void init_gbaradar_status() {
    G<s32>(0x804A3918) = 0;
    G<s32>(0x804A391C) = -1;
    G<s32>(0x804A3920) = 0;
    G<s32>(0x804A3924) = 0;
    G<s32>(0x804A3928) = 0;
    G<s32>(0x804A392C) = 1;
}

// 80097730 init_gbaradar__Fv
void init_gbaradar() {
    GBAInit();
    for (s32 i = 0; i < 4; ++i) {
        u8* p = &G<u8>(0x80551400 + 44 * i);
        std::memset(p, 0, 44);
        p[40] = static_cast<u8>(i);
    }
    init_gbaradar_status();
    G<s32>(0x805ABD68) = 0;
}

// 800977C0 load_gba_image__FPSc
// Boot step: loads the GBA program sent over the link cable into its buffer
// and puts the inserted disc's game code into its ROM header, with the
// header checksum to match. Nothing ever sends it here, but the read keeps
// the boot as long as on the console.
void load_gba_image(char* state) {
    u8* image = &G<u8>(0x80531400);
    if (*state == 1) {
        if (!load_sync(0)) {
            DVDDiskID* id = DVDGetCurrentDiskID();
            G<u32>(0x805ABD60) = static_cast<u32>(reinterpret_cast<std::uintptr_t>(id));
            std::memcpy(image + 0xAC, id->gameName, 4);
            // complement check over the header bytes 0xA0..0xBC
            u8 sum = static_cast<u8>(-0x19);
            for (int i = 0xA0; i <= 0xBC; ++i) sum = static_cast<u8>(sum - image[i]);
            image[0xBD] = sum;
            ++*state;
        }
    } else if (*state == 0) {
        G<s32>(0x805ABD64) = load_file("data/bin/gbaradar.bin", image);
        ++*state;
    }
}

// ---------------------------------------------------------- subwinhelp.o

// 800CCBE0 help_battle_trigger__FP9HELP_WORK
// Help page "Action Trigger": title, caption and the page frame.
s32 help_battle_trigger(u8*) {
    print_font2(24, 60, gc<char>(0x8026C030), 0, 255, 4);
    disp_mes(528, 20, name2id("subgamen"), 360, 0, 255, 4);
    print_mes2(24, 20, 24, -1, -1, name2id("subgamen"), 378, 4);
    disp_sprite(0, 0, 540, 0xFFFFFFFFu, 18, 6, nullptr);
    disp_sprite(0, 0, 539, 0xFFFFFFFFu, 17, 6, nullptr);
    return 0;
}
