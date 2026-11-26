// Matrix and vector library (Dolphin SDK mtx.a semantics).
#include "game/msl_math.h"
#include "game/be_check.h"
#include "platform/sdk/dolphin.h"

#include <cmath>

void PSMTXIdentity(Mtx m) {
    MMX_BE_CHECK("PSMTXIdentity(m)", m, 48, nullptr, kBeWrite);
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c) m[r][c] = r == c ? 1.0f : 0.0f;
}

void PSMTXCopy(const Mtx src, Mtx dst) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXCopy(src)", src, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXCopy(dst)", dst, 48, nullptr, kBeWrite, caller);
    }
    if (src == dst) return;
    std::memcpy(dst, src, sizeof(f32) * 12);
}

void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXConcat(a)", a, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXConcat(b)", b, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXConcat(ab)", ab, 48, nullptr, kBeWrite, caller);
    }
    Mtx t;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 4; ++c) {
            t[r][c] = a[r][0] * b[0][c] + a[r][1] * b[1][c] + a[r][2] * b[2][c] + (c == 3 ? a[r][3] : 0.0f);
        }
    }
    std::memcpy(ab, t, sizeof(t));
}

u32 PSMTXInverse(const Mtx src, Mtx inv) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXInverse(src)", src, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXInverse(inv)", inv, 48, nullptr, kBeWrite, caller);
    }
    f32 det = src[0][0] * src[1][1] * src[2][2] + src[0][1] * src[1][2] * src[2][0] +
              src[0][2] * src[1][0] * src[2][1] - src[2][0] * src[1][1] * src[0][2] -
              src[1][0] * src[0][1] * src[2][2] - src[0][0] * src[2][1] * src[1][2];
    if (det == 0.0f) return 0;
    f32 d = 1.0f / det;
    Mtx t;
    t[0][0] = (src[1][1] * src[2][2] - src[2][1] * src[1][2]) * d;
    t[0][1] = -(src[0][1] * src[2][2] - src[2][1] * src[0][2]) * d;
    t[0][2] = (src[0][1] * src[1][2] - src[1][1] * src[0][2]) * d;
    t[1][0] = -(src[1][0] * src[2][2] - src[2][0] * src[1][2]) * d;
    t[1][1] = (src[0][0] * src[2][2] - src[2][0] * src[0][2]) * d;
    t[1][2] = -(src[0][0] * src[1][2] - src[1][0] * src[0][2]) * d;
    t[2][0] = (src[1][0] * src[2][1] - src[2][0] * src[1][1]) * d;
    t[2][1] = -(src[0][0] * src[2][1] - src[2][0] * src[0][1]) * d;
    t[2][2] = (src[0][0] * src[1][1] - src[1][0] * src[0][1]) * d;
    t[0][3] = -t[0][0] * src[0][3] - t[0][1] * src[1][3] - t[0][2] * src[2][3];
    t[1][3] = -t[1][0] * src[0][3] - t[1][1] * src[1][3] - t[1][2] * src[2][3];
    t[2][3] = -t[2][0] * src[0][3] - t[2][1] * src[1][3] - t[2][2] * src[2][3];
    std::memcpy(inv, t, sizeof(t));
    return 1;
}

u32 PSMTXInvXpose(const Mtx src, Mtx invX) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXInvXpose(src)", src, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXInvXpose(invX)", invX, 48, nullptr, kBeWrite, caller);
    }
    Mtx inv;
    if (!PSMTXInverse(src, inv)) return 0;
    PSMTXTranspose(inv, invX);
    return 1;
}

void PSMTXTranspose(const Mtx src, Mtx xpose) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXTranspose(src)", src, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXTranspose(xpose)", xpose, 48, nullptr, kBeWrite, caller);
    }
    Mtx t;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) t[r][c] = src[c][r];
        t[r][3] = 0.0f;
    }
    std::memcpy(xpose, t, sizeof(t));
}

void PSMTXRotTrig(Mtx m, char axis, f32 s, f32 c) {
    MMX_BE_CHECK("PSMTXRotTrig(m)", m, 48, nullptr, kBeWrite);
    PSMTXIdentity(m);
    switch (axis) {
    case 'x':
    case 'X':
        m[1][1] = c;
        m[1][2] = -s;
        m[2][1] = s;
        m[2][2] = c;
        break;
    case 'y':
    case 'Y':
        m[0][0] = c;
        m[0][2] = s;
        m[2][0] = -s;
        m[2][2] = c;
        break;
    case 'z':
    case 'Z':
        m[0][0] = c;
        m[0][1] = -s;
        m[1][0] = s;
        m[1][1] = c;
        break;
    default: break;
    }
}

// the SDK calls the game's MSL sinf/cosf
void PSMTXRotRad(Mtx m, char axis, f32 rad) { PSMTXRotTrig(m, axis, msl_sinf(rad), msl_cosf(rad)); }

void PSMTXRotAxisRad(Mtx m, const Vec* axis, f32 rad) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXRotAxisRad(m)", m, 48, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("PSMTXRotAxisRad(axis)", axis, 12, MMX_BE_VEC, kBeRead, caller);
    }
    Vec v;
    PSVECNormalize(axis, &v);
    f32 s = msl_sinf(rad), c = msl_cosf(rad), t = 1.0f - c;
    m[0][0] = t * v.x * v.x + c;
    m[0][1] = t * v.x * v.y - s * v.z;
    m[0][2] = t * v.x * v.z + s * v.y;
    m[0][3] = 0;
    m[1][0] = t * v.x * v.y + s * v.z;
    m[1][1] = t * v.y * v.y + c;
    m[1][2] = t * v.y * v.z - s * v.x;
    m[1][3] = 0;
    m[2][0] = t * v.x * v.z - s * v.y;
    m[2][1] = t * v.y * v.z + s * v.x;
    m[2][2] = t * v.z * v.z + c;
    m[2][3] = 0;
}

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z) {
    MMX_BE_CHECK("PSMTXTrans(m)", m, 48, nullptr, kBeWrite);
    PSMTXIdentity(m);
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

void PSMTXTransApply(const Mtx src, Mtx dst, f32 x, f32 y, f32 z) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXTransApply(src)", src, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXTransApply(dst)", dst, 48, nullptr, kBeWrite, caller);
    }
    if (src != dst) PSMTXCopy(src, dst);
    dst[0][3] += x;
    dst[1][3] += y;
    dst[2][3] += z;
}

void PSMTXScale(Mtx m, f32 x, f32 y, f32 z) {
    MMX_BE_CHECK("PSMTXScale(m)", m, 48, nullptr, kBeWrite);
    PSMTXIdentity(m);
    m[0][0] = x;
    m[1][1] = y;
    m[2][2] = z;
}

void PSMTXScaleApply(const Mtx src, Mtx dst, f32 x, f32 y, f32 z) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXScaleApply(src)", src, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXScaleApply(dst)", dst, 48, nullptr, kBeWrite, caller);
    }
    for (int c = 0; c < 4; ++c) {
        dst[0][c] = src[0][c] * x;
        dst[1][c] = src[1][c] * y;
        dst[2][c] = src[2][c] * z;
    }
}

void PSMTXQuat(Mtx m, const Quaternion* q) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXQuat(m)", m, 48, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("PSMTXQuat(q)", q, 16, "ffff", kBeRead, caller);
    }
    f32 s = 2.0f / (q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
    f32 xs = q->x * s, ys = q->y * s, zs = q->z * s;
    f32 wx = q->w * xs, wy = q->w * ys, wz = q->w * zs;
    f32 xx = q->x * xs, xy = q->x * ys, xz = q->x * zs;
    f32 yy = q->y * ys, yz = q->y * zs, zz = q->z * zs;
    m[0][0] = 1.0f - (yy + zz);
    m[0][1] = xy - wz;
    m[0][2] = xz + wy;
    m[0][3] = 0;
    m[1][0] = xy + wz;
    m[1][1] = 1.0f - (xx + zz);
    m[1][2] = yz - wx;
    m[1][3] = 0;
    m[2][0] = xz - wy;
    m[2][1] = yz + wx;
    m[2][2] = 1.0f - (xx + yy);
    m[2][3] = 0;
}

void PSMTXMultVec(const Mtx m, const Vec* s, Vec* d) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXMultVec(m)", m, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXMultVec(s)", s, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXMultVec(d)", d, 12, nullptr, kBeWrite, caller);
    }
    Vec t;
    t.x = m[0][0] * s->x + m[0][1] * s->y + m[0][2] * s->z + m[0][3];
    t.y = m[1][0] * s->x + m[1][1] * s->y + m[1][2] * s->z + m[1][3];
    t.z = m[2][0] * s->x + m[2][1] * s->y + m[2][2] * s->z + m[2][3];
    *d = t;
}

void PSMTXMultVecSR(const Mtx m, const Vec* s, Vec* d) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSMTXMultVecSR(m)", m, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXMultVecSR(s)", s, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSMTXMultVecSR(d)", d, 12, nullptr, kBeWrite, caller);
    }
    Vec t;
    t.x = m[0][0] * s->x + m[0][1] * s->y + m[0][2] * s->z;
    t.y = m[1][0] * s->x + m[1][1] * s->y + m[1][2] * s->z;
    t.z = m[2][0] * s->x + m[2][1] * s->y + m[2][2] * s->z;
    *d = t;
}

void PSMTXMultVecArray(const Mtx m, const Vec* src, Vec* dst, u32 count) {
    for (u32 i = 0; i < count; ++i) PSMTXMultVec(m, &src[i], &dst[i]);
}

void PSMTXMultVecArraySR(const Mtx m, const Vec* src, Vec* dst, u32 count) {
    for (u32 i = 0; i < count; ++i) PSMTXMultVecSR(m, &src[i], &dst[i]);
}

void C_MTXLookAt(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("C_MTXLookAt(m)", m, 48, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("C_MTXLookAt(camPos)", camPos, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("C_MTXLookAt(camUp)", camUp, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("C_MTXLookAt(target)", target, 12, MMX_BE_VEC, kBeRead, caller);
    }
    Vec look{camPos->x - target->x, camPos->y - target->y, camPos->z - target->z};
    PSVECNormalize(&look, &look);
    Vec right;
    PSVECCrossProduct(camUp, &look, &right);
    PSVECNormalize(&right, &right);
    Vec up;
    PSVECCrossProduct(&look, &right, &up);
    m[0][0] = right.x;
    m[0][1] = right.y;
    m[0][2] = right.z;
    m[0][3] = -(camPos->x * right.x + camPos->y * right.y + camPos->z * right.z);
    m[1][0] = up.x;
    m[1][1] = up.y;
    m[1][2] = up.z;
    m[1][3] = -(camPos->x * up.x + camPos->y * up.y + camPos->z * up.z);
    m[2][0] = look.x;
    m[2][1] = look.y;
    m[2][2] = look.z;
    m[2][3] = -(camPos->x * look.x + camPos->y * look.y + camPos->z * look.z);
}

void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    MMX_BE_CHECK("C_MTXFrustum(m)", m, 64, nullptr, kBeWrite);
    f32 tmp = 1.0f / (r - l);
    m[0][0] = (2 * n) * tmp;
    m[0][1] = 0;
    m[0][2] = (r + l) * tmp;
    m[0][3] = 0;
    tmp = 1.0f / (t - b);
    m[1][0] = 0;
    m[1][1] = (2 * n) * tmp;
    m[1][2] = (t + b) * tmp;
    m[1][3] = 0;
    tmp = 1.0f / (f - n);
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = -(n)*tmp;
    m[2][3] = -(f * n) * tmp;
    m[3][0] = 0;
    m[3][1] = 0;
    m[3][2] = -1;
    m[3][3] = 0;
}

void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f) {
    MMX_BE_CHECK("C_MTXPerspective(m)", m, 64, nullptr, kBeWrite);
    f32 angle = fovY * 0.5f * 3.14159265358979323846f / 180.0f;
    f32 cot = 1.0f / std::tan(angle);
    m[0][0] = cot / aspect;
    m[0][1] = 0;
    m[0][2] = 0;
    m[0][3] = 0;
    m[1][0] = 0;
    m[1][1] = cot;
    m[1][2] = 0;
    m[1][3] = 0;
    f32 tmp = 1.0f / (f - n);
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = -(n)*tmp;
    m[2][3] = -(f * n) * tmp;
    m[3][0] = 0;
    m[3][1] = 0;
    m[3][2] = -1;
    m[3][3] = 0;
}

void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    MMX_BE_CHECK("C_MTXOrtho(m)", m, 64, nullptr, kBeWrite);
    f32 tmp = 1.0f / (r - l);
    m[0][0] = 2.0f * tmp;
    m[0][1] = 0;
    m[0][2] = 0;
    m[0][3] = -(r + l) * tmp;
    tmp = 1.0f / (t - b);
    m[1][0] = 0;
    m[1][1] = 2.0f * tmp;
    m[1][2] = 0;
    m[1][3] = -(t + b) * tmp;
    tmp = 1.0f / (f - n);
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = -1.0f * tmp;
    m[2][3] = -(f)*tmp;
    m[3][0] = 0;
    m[3][1] = 0;
    m[3][2] = 0;
    m[3][3] = 1;
}

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS,
                       f32 transT) {
    MMX_BE_CHECK("C_MTXLightFrustum(m)", m, 48, nullptr, kBeWrite);
    f32 tmp = 1.0f / (r - l);
    m[0][0] = ((2 * n) * tmp) * scaleS;
    m[0][1] = 0;
    m[0][2] = (((r + l) * tmp) * scaleS) - transS;
    m[0][3] = 0;
    tmp = 1.0f / (t - b);
    m[1][0] = 0;
    m[1][1] = ((2 * n) * tmp) * scaleT;
    m[1][2] = (((t + b) * tmp) * scaleT) - transT;
    m[1][3] = 0;
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = -1;
    m[2][3] = 0;
}

void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    MMX_BE_CHECK("C_MTXLightPerspective(m)", m, 48, nullptr, kBeWrite);
    f32 angle = fovY * 0.5f * 3.14159265358979323846f / 180.0f;
    f32 cot = 1.0f / std::tan(angle);
    m[0][0] = (cot / aspect) * scaleS;
    m[0][1] = 0;
    m[0][2] = -transS;
    m[0][3] = 0;
    m[1][0] = 0;
    m[1][1] = cot * scaleT;
    m[1][2] = -transT;
    m[1][3] = 0;
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = -1;
    m[2][3] = 0;
}

void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    MMX_BE_CHECK("C_MTXLightOrtho(m)", m, 48, nullptr, kBeWrite);
    f32 tmp = 1.0f / (r - l);
    m[0][0] = (2.0f * tmp * scaleS);
    m[0][1] = 0;
    m[0][2] = 0;
    m[0][3] = ((-(r + l) * tmp) * scaleS) + transS;
    tmp = 1.0f / (t - b);
    m[1][0] = 0;
    m[1][1] = (2.0f * tmp) * scaleT;
    m[1][2] = 0;
    m[1][3] = ((-(t + b) * tmp) * scaleT) + transT;
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = 0;
    m[2][3] = 1;
}

void PSVECAdd(const Vec* a, const Vec* b, Vec* ab) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECAdd(a)", a, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECAdd(b)", b, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECAdd(ab)", ab, 12, nullptr, kBeWrite, caller);
    }
    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}
void PSVECSubtract(const Vec* a, const Vec* b, Vec* d) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECSubtract(a)", a, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECSubtract(b)", b, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECSubtract(d)", d, 12, nullptr, kBeWrite, caller);
    }
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}
void PSVECScale(const Vec* s, Vec* d, f32 scale) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECScale(s)", s, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECScale(d)", d, 12, nullptr, kBeWrite, caller);
    }
    d->x = s->x * scale;
    d->y = s->y * scale;
    d->z = s->z * scale;
}
void PSVECNormalize(const Vec* s, Vec* d) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECNormalize(s)", s, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECNormalize(d)", d, 12, nullptr, kBeWrite, caller);
    }
    f32 m = s->x * s->x + s->y * s->y + s->z * s->z;
    f32 inv = m > 0.0f ? 1.0f / std::sqrt(m) : 0.0f;
    d->x = s->x * inv;
    d->y = s->y * inv;
    d->z = s->z * inv;
}
f32 PSVECMag(const Vec* v) { return std::sqrt(PSVECSquareMag(v)); }
f32 PSVECSquareMag(const Vec* v) {
    MMX_BE_CHECK("PSVECSquareMag(v)", v, 12, MMX_BE_VEC, kBeRead);
    return v->x * v->x + v->y * v->y + v->z * v->z;
}
f32 PSVECDotProduct(const Vec* a, const Vec* b) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECDotProduct(a)", a, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECDotProduct(b)", b, 12, MMX_BE_VEC, kBeRead, caller);
    }
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
void PSVECCrossProduct(const Vec* a, const Vec* b, Vec* axb) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECCrossProduct(a)", a, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECCrossProduct(b)", b, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECCrossProduct(axb)", axb, 12, nullptr, kBeWrite, caller);
    }
    Vec t{a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x};
    *axb = t;
}
f32 PSVECSquareDistance(const Vec* a, const Vec* b) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("PSVECSquareDistance(a)", a, 12, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("PSVECSquareDistance(b)", b, 12, MMX_BE_VEC, kBeRead, caller);
    }
    Vec d;
    PSVECSubtract(a, b, &d);
    return PSVECSquareMag(&d);
}
f32 PSVECDistance(const Vec* a, const Vec* b) { return std::sqrt(PSVECSquareDistance(a, b)); }
