// Mdlware.o: archive (.arc) loading into layered memory and resource tables.
#include "game/be_check.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"

#include "common/log.h"
#include "platform/randomizer.h"
#include "platform/solo_finds.h"
#include "game/sound.h"



namespace {
// Load list entry (8 bytes, big-endian like the static lists in main.dol).
struct ArcLoad {
    be_s16 level;
    be_u16 pad;
    be_u32 name;
};
constexpr u32 kArcTable = 0x802B7B98;
constexpr u32 kArcMemory = 14221312;

// Chunk header (32 bytes).
struct ArcChunk {
    be_u64 name;
    be_u16 more;   // non-zero: another chunk follows
    be_u16 type;
    be_u32 size;
    u8 pad[16];
};
static_assert(sizeof(ArcChunk) == 32);
MMX_BSS(ArcLoad*, g_arcCur, 0x805ABC3C);
MMX_BSS(s16, g_arcLoading, 0x805ABC38);

s16 level_of(const ArcLoad* l) {
    s16 v = l->level;
    return v < 0 ? static_cast<s16>(-v) : v;
}

void fill_mdl(MdlEntry& e, u8* d) {
    e.pos = fdrel(d, 0);
    e.color = fdrel(d, 4);
    e.uv = fdrel(d, 8);
    e.mats = fdrel(d, 12);
    e.polys = fdrel(d, 16);
    e.w28 = fd16(d, 20);
    e.w30 = fd16(d, 22);
    e.w32 = fd16(d, 24);
    e.matCount = fd16(d, 26);
    e.w36 = fd16(d, 28);
}
}  // namespace

std::uintptr_t g_beArcBase = 0;
std::uintptr_t g_beArcSize = 0;

bool is_original_data(const void* p) {
    auto a = reinterpret_cast<std::uintptr_t>(p);
    // main.dol data sections (.data, .sdata, .sdata2); BSS is native data.
    if ((a >= 0x802430A0 && a < 0x803E75A0) || (a >= 0x805AB3C0 && a < 0x805ABB60) ||
        (a >= 0x805AC680 && a < 0x805B73E0))
        return true;
    auto base = reinterpret_cast<std::uintptr_t>(g_arcBase[0]);
    return base && a >= base && a < base + kArcMemory;
}

void set_arc() {
    s16 level = level_of(g_arcCur);
    u8* at = g_arcBase[level];
    // Resource counters continue from the level below.
    for (int t = 0; t < 24; ++t) {
        if (g_arcCur->level <= 0) {
            for (auto& c : g_arcCount[0]) c = 0;
            break;
        }
        g_arcCount[g_arcCur->level][t] = g_arcCount[g_arcCur->level - 1][t];
    }
    if (g_arcCur->level == 1) {
        for (int i = g_arcCount[1][1]; i < 160; ++i) g_mdl[i].id = 0;
    }
    ArcChunk* h;
    do {
        h = reinterpret_cast<ArcChunk*>(at);
        u8* d = at + 32;
        u16 type = h->type;
        s16 idx = g_arcCount[level][type]++;
        u64 id = h->name;
        switch (type) {
        case 0:  // TPL textures
            g_arcCount[level][0] = set_texture(d, static_cast<s32>(h->size), id, idx);
            break;
        case 1:
            g_mdl[idx].id = id;
            fill_mdl(g_mdl[idx], d);
            break;
        case 2: {
            ObjEntry& e = g_obj[idx];
            e.id = id;
            e.pos = fdrel(d, 0);
            e.nrm = fdrel(d, 4);
            e.uv = fdrel(d, 8);
            e.mats = fdrel(d, 12);
            e.polys = fdrel(d, 16);
            e.vtxCount = fds16(d, 20);
            e.w30 = fds16(d, 22);
            e.matCount = fds16(d, 24);
            e.w34 = fds16(d, 26);
            break;
        }
        case 3: {
            Type3Entry& e = g_type3[idx];
            e.id = id;
            for (int k = 0; k < 6; ++k) e.p[k] = fdrel(d, 4 * k);
            for (int k = 0; k < 5; ++k) e.w[k] = fd16(d, 24 + 2 * k);
            break;
        }
        case 4: {
            EobEntry& e = g_eob[idx];
            e.id = id;
            e.pos = fdrel(d, 0);
            e.nrm = fdrel(d, 4);
            e.weights = fdrel(d, 8);
            e.uv = fdrel(d, 12);
            e.mats = fdrel(d, 16);
            e.polys = fdrel(d, 20);
            e.header = d + 24;
            e.vtxCount = fds16(d, 24);
            e.w38 = fds16(d, 26);
            e.matCount = fds16(d, 28);
            e.w42 = fds16(d, 30);
            break;
        }
        case 5: {
            ChrEntry& e = g_chr[idx];
            e.id = id;
            e.bones = fdrel(d, 0);
            e.anims = fdrel(d, 4);
            e.animData = fdrel(d, 8);
            e.p20 = fdrel(d, 12);
            e.boneCount = fds16(d, 16);
            e.w26 = fd16(d, 18);
            e.d28 = fd32(d, 20);
            e.d32 = fd32(d, 24);
            break;
        }
        case 6: {  // stage scene: up to 16 parts
            for (auto& e : g_scl) e.w36 = 0;
            g_sclBase = d;
            for (int k = 0; k < 16; ++k) {
                if (!fd32(d, 8 * k + 4)) break;
                u8* part = d + fd32(d, 8 * k);
                g_scl[k].id = 0;
                fill_mdl(g_scl[k], part);
            }
            break;
        }
        case 7:
            g_collision.grid = fdrel(d, 0);
            g_collision.wallIdx = fdrel(d, 4);
            g_collision.floorIdx = fdrel(d, 8);
            g_collision.walls = fdrel(d, 12);
            g_collision.floors = fdrel(d, 16);
            g_collision.w20 = fds16(d, 20);
            g_collision.w22 = fds16(d, 22);
            g_collision.w24 = fds16(d, 24);
            g_collision.w26 = fds16(d, 26);
            g_collision.w28 = fds16(d, 28);
            break;
        case 8: {
            KaiwaEntry& e = g_kaiwa[idx];
            e.id = id;
            e.p8 = fdrel(d, 0);
            e.p12 = fdrel(d, 4);
            e.p16 = fdrel(d, 8);
            e.count = fds16(d, 12);
            e.w22 = fds16(d, 14);
            e.w24 = fds16(d, 16);
            break;
        }
        case 0xA: set_pool(P(d), h->size); break;
        case 0xB: set_proj(P(d), h->size); break;
        case 0xC: set_sdir(P(d), h->size); break;
        case 0xD: set_sdt(P(d), h->size); break;
        case 0xE:
            if (g_arcCur->level || static_cast<s16>(Serch_PushARAM()) <= 0) {
                set_samp(P(d), h->size, reinterpret_cast<u8*>(const_cast<char*>(id2name(id))));
            }
            // Samples are copied to ARAM; the following data (the next memory
            // level) starts where the sample data was.
            at = d - 32 - static_cast<u32>(h->size);
            break;
        case 0xF:
        case 0x10: {
            MesEntry& e = type == 0xF ? g_mes[idx] : g_dic[idx];
            e.id = id;
            e.info = fdrel(d, 0);
            e.codes = fdrel(d, 4);
            e.count = fd16(d, 8);
            e.w18 = fd16(d, 10);
            // (port: the one text naming START by word, gx_glyphs.h)
            if (type == 0xF) gx_tag_messages(id, e.info, e.codes, e.count, g_language);
            else randomizer::names_loaded();  // port: a randomized game's Force Metals named by their amounts
            break;
        }
        case 0x11: g_gimmickData = d; break;
        case 0x12:
            g_encTable = fdrel(d, 0);
            g_encData = fdrel(d, 4);
            g_encCount = fds32(d, 8);
            randomizer::encounters_loaded();  // port: a randomized game's random encounter groups
            break;
        case 0x13:
            g_camInfo = fdrel(d, 0);
            g_camInfoCount = fds32(d, 4);
            break;
        case 0x14: {  // enemy data: resolve action indices to pointers
            g_enemyDat = fdrel(d, 4);
            g_enemyDatCount = fds32(d, 0);
            g_enemyDat2 = fds32(d, 12);
            u8* actions = fdrel(d, 8);
            for (s32 i = 0; i < g_enemyDatCount; ++i) {
                u8* e = g_enemyDat + 880 * i;
                for (int k = 0; k < 3; ++k) {
                    for (int f = 0; f < 5; ++f) {
                        u32 off = 428 + 160 * k + 32 * f;
                        wr32(e + off, addr(actions + 36 * fd32(e, off)));
                    }
                }
            }
            randomizer::battle_data_loaded();  // port: a randomized game's enemy drops
            solo_finds::battle_data_loaded();  // port: ... and a Solo battles run's finds
            break;
        }
        case 0x15: {  // minimap geometry groups
            g_scmBase = d;
            for (auto& e : g_scm[idx]) e.w36 = 0;
            for (int k = 0; k < 16; ++k) {
                if (!fd32(d, 8 * k + 4)) break;
                u8* part = d + fd32(d, 8 * k);
                g_scm[idx][k].id = static_cast<u64>(static_cast<s64>(idx));
                fill_mdl(g_scm[idx][k], part);
            }
            break;
        }
        case 0x16: {  // demo clip: stored little-endian, converted in place
            g_clp[idx] = d;
            wr16(d + 4, bswap16(fd16(d, 4)));
            u16 count = bswap16(fd16(d, 6));
            wr16(d + 6, count);
            u8* e = d;
            for (u16 i = 0; i < count; ++i, e += 16) {
                wr16(e + 8, bswap16(fd16(e, 8)));
                wr16(e + 10, gc<be_u16>(0x802B7864)[bswap16(fd16(e, 10))]);
                wr32(e + 12, bswap32(fd32(e, 12)));
                wr32(e + 16, gc<be_u16>(0x802B784C)[bswap32(fd32(e, 16))]);
                wr32(e + 20, gc<be_u16>(0x802B7858)[bswap32(fd32(e, 20))]);
            }
            break;
        }
        default:
            log_once("set_arc: unhandled chunk type %u", type);
            break;
        }
        at = at + 32 + static_cast<u32>(h->size);
    } while (h->more);
    if (level + 1 < 32) g_arcBase[level + 1] = at;
}

u8* alloc_arc_memory(s32 level, s32 size) {
    if (g_checkBe) be_check_arc_alloc(g_arcBase[level], static_cast<unsigned>(size), _ReturnAddress());
    if (level == 1) {
        for (int i = g_arcCount[1][1]; i < 160; ++i) g_mdl[i].id = 0;
    }
    for (int t = 0; t < 24; ++t) g_arcCount[level][t] = g_arcCount[level - 1][t];
    g_arcBase[level + 1] = g_arcBase[level] + ((size + 31) & ~31);
    return g_arcBase[level];
}

namespace {
// One step of the loader state machine; returns 1 while busy.
s32 arc_step() {
    if (check_load_err()) return 1;
    if (g_arcLoading) {
        if (load_sync(0)) return 1;
        set_arc();
        ++g_arcCur;
        if (g_arcCur->level == 99) return 0;
        g_arcLoading = 0;
        return 1;
    }
    load_file(ptr<const char>(g_arcCur->name), g_arcBase[level_of(g_arcCur)]);
    g_arcLoading = 1;
    return 1;
}
}  // namespace

s32 arc_sync(s32 wait) {
    if (!wait) return arc_step();
    while (arc_step()) load_sync(1);
    return 0;
}

void load_arc(s16 list) {
    g_arcLoading = 0;
    g_arcCur = ptr<ArcLoad>(gc<be_u32>(kArcTable)[list]);
}

void make_arc_tbl(s16 index, s16 level, const char* name) {
    ArcLoad* l = ptr<ArcLoad>(gc<be_u32>(kArcTable)[0]) + index;
    l->level = level;
    l->name = addr(name);
}

s32 get_arc_size(s16 level) { return static_cast<s32>(g_arcBase[level] - g_arcBase[0]); }

s16 get_arc_index(s16 level, s16 type, s16* first, s16* last) {
    s16 r;
    if (level) {
        *first = g_arcCount[level - 1][type];
        r = g_arcCount[level][type];
    } else {
        *first = 0;
        r = g_arcCount[0][type];
    }
    *last = static_cast<s16>(r - 1);
    return r;
}

void init_arc() {
    g_arcBase[0] = static_cast<u8*>(alloc_memory(kArcMemory));
    g_beArcBase = reinterpret_cast<std::uintptr_t>(g_arcBase[0]);
    g_beArcSize = kArcMemory;
    std::memset(g_arcCount, 0, sizeof(g_arcCount));
}
