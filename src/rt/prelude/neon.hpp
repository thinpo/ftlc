// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-c arm_neon.h
#if defined(__aarch64__) || defined(__ARM_NEON)
typedef struct { _Alignas(8) unsigned char __v[8]; } uint8x8_t;
typedef struct { _Alignas(16) unsigned char __v[16]; } uint8x16_t;
typedef struct { _Alignas(8) unsigned short __v[4]; } uint16x4_t;
typedef struct { _Alignas(16) unsigned short __v[8]; } uint16x8_t;
typedef struct { _Alignas(8) unsigned __v[2]; } uint32x2_t;
typedef struct { _Alignas(16) unsigned __v[4]; } uint32x4_t;
typedef struct { _Alignas(16) unsigned long __v[2]; } uint64x2_t;
typedef struct { _Alignas(8) int __v[2]; } int32x2_t;
typedef struct { _Alignas(16) int __v[4]; } int32x4_t;
typedef struct { _Alignas(16) long __v[2]; } int64x2_t;
typedef struct { _Alignas(8) float __v[2]; } float32x2_t;
typedef struct { _Alignas(16) float __v[4]; } float32x4_t;
typedef struct { _Alignas(16) double __v[2]; } float64x2_t;

#define __FTL_NEON_LD(name, V, T) inline V name(const T* p) { V r; __builtin_memcpy(&r, p, sizeof r); return r; }
#define __FTL_NEON_ST(name, T, V) inline void name(T* p, V a) { __builtin_memcpy(p, &a, sizeof a); }
__FTL_NEON_LD(vld1q_u8, uint8x16_t, unsigned char)
__FTL_NEON_LD(vld1q_u16, uint16x8_t, unsigned short)
__FTL_NEON_LD(vld1q_u32, uint32x4_t, unsigned)
__FTL_NEON_LD(vld1q_u64, uint64x2_t, unsigned long)
__FTL_NEON_LD(vld1q_s32, int32x4_t, int)
__FTL_NEON_LD(vld1q_s64, int64x2_t, long)
__FTL_NEON_LD(vld1q_f32, float32x4_t, float)
__FTL_NEON_LD(vld1q_f64, float64x2_t, double)
__FTL_NEON_ST(vst1q_u8, unsigned char, uint8x16_t)
__FTL_NEON_ST(vst1q_u16, unsigned short, uint16x8_t)
__FTL_NEON_ST(vst1q_u32, unsigned, uint32x4_t)
__FTL_NEON_ST(vst1q_u64, unsigned long, uint64x2_t)
__FTL_NEON_ST(vst1q_s32, int, int32x4_t)
__FTL_NEON_ST(vst1q_s64, long, int64x2_t)
__FTL_NEON_ST(vst1q_f32, float, float32x4_t)
__FTL_NEON_ST(vst1q_f64, double, float64x2_t)
__FTL_NEON_ST(vst1_u8, unsigned char, uint8x8_t)

inline uint8x16_t vdupq_n_u8(unsigned char x) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = x; return r; }
inline uint32x4_t vdupq_n_u32(unsigned x) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = x; return r; }
inline uint64x2_t vdupq_n_u64(unsigned long x) { uint64x2_t r; r.__v[0] = r.__v[1] = x; return r; }
inline int32x4_t vdupq_n_s32(int x) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = x; return r; }
inline int64x2_t vdupq_n_s64(long x) { int64x2_t r; r.__v[0] = r.__v[1] = x; return r; }
inline float32x4_t vdupq_n_f32(float x) { float32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = x; return r; }
inline float64x2_t vdupq_n_f64(double x) { float64x2_t r; r.__v[0] = r.__v[1] = x; return r; }

inline unsigned vgetq_lane_u32(uint32x4_t a, int i) { return a.__v[i]; }
inline unsigned long vgetq_lane_u64(uint64x2_t a, int i) { return a.__v[i]; }
inline long vgetq_lane_s64(int64x2_t a, int i) { return a.__v[i]; }
inline float vgetq_lane_f32(float32x4_t a, int i) { return a.__v[i]; }
inline double vgetq_lane_f64(float64x2_t a, int i) { return a.__v[i]; }
inline unsigned char vget_lane_u8(uint8x8_t a, int i) { return a.__v[i]; }

inline uint8x8_t vget_low_u8(uint8x16_t a) { uint8x8_t r; __builtin_memcpy(&r, &a, 8); return r; }
inline uint8x8_t vget_high_u8(uint8x16_t a) { uint8x8_t r; __builtin_memcpy(&r, a.__v + 8, 8); return r; }
inline uint16x4_t vget_low_u16(uint16x8_t a) { uint16x4_t r; __builtin_memcpy(&r, &a, 8); return r; }
inline uint16x4_t vget_high_u16(uint16x8_t a) { uint16x4_t r; __builtin_memcpy(&r, a.__v + 4, 8); return r; }
inline uint32x2_t vget_low_u32(uint32x4_t a) { uint32x2_t r; __builtin_memcpy(&r, &a, 8); return r; }
inline uint32x2_t vget_high_u32(uint32x4_t a) { uint32x2_t r; __builtin_memcpy(&r, a.__v + 2, 8); return r; }
inline int32x2_t vget_low_s32(int32x4_t a) { int32x2_t r; __builtin_memcpy(&r, &a, 8); return r; }
inline int32x2_t vget_high_s32(int32x4_t a) { int32x2_t r; __builtin_memcpy(&r, a.__v + 2, 8); return r; }

inline uint8x16_t vcombine_u8(uint8x8_t a, uint8x8_t b) { uint8x16_t r; __builtin_memcpy(r.__v, &a, 8); __builtin_memcpy(r.__v + 8, &b, 8); return r; }
inline uint16x8_t vcombine_u16(uint16x4_t a, uint16x4_t b) { uint16x8_t r; __builtin_memcpy(r.__v, &a, 8); __builtin_memcpy(r.__v + 4, &b, 8); return r; }

inline uint8x16_t vaddq_u8(uint8x16_t a, uint8x16_t b) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = (unsigned char)(a.__v[i] + b.__v[i]); return r; }
inline int32x4_t vaddq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] + b.__v[i]; return r; }
inline int64x2_t vaddq_s64(int64x2_t a, int64x2_t b) { int64x2_t r; r.__v[0] = a.__v[0] + b.__v[0]; r.__v[1] = a.__v[1] + b.__v[1]; return r; }
inline uint64x2_t vaddq_u64(uint64x2_t a, uint64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] + b.__v[0]; r.__v[1] = a.__v[1] + b.__v[1]; return r; }
inline float32x4_t vaddq_f32(float32x4_t a, float32x4_t b) { float32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] + b.__v[i]; return r; }
inline float64x2_t vaddq_f64(float64x2_t a, float64x2_t b) { float64x2_t r; r.__v[0] = a.__v[0] + b.__v[0]; r.__v[1] = a.__v[1] + b.__v[1]; return r; }
inline int32x4_t vsubq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] - b.__v[i]; return r; }
inline int64x2_t vsubq_s64(int64x2_t a, int64x2_t b) { int64x2_t r; r.__v[0] = a.__v[0] - b.__v[0]; r.__v[1] = a.__v[1] - b.__v[1]; return r; }
inline float32x4_t vsubq_f32(float32x4_t a, float32x4_t b) { float32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] - b.__v[i]; return r; }
inline float64x2_t vsubq_f64(float64x2_t a, float64x2_t b) { float64x2_t r; r.__v[0] = a.__v[0] - b.__v[0]; r.__v[1] = a.__v[1] - b.__v[1]; return r; }
inline int32x4_t vmulq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] * b.__v[i]; return r; }
inline float32x4_t vmulq_f32(float32x4_t a, float32x4_t b) { float32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] * b.__v[i]; return r; }
inline float64x2_t vmulq_f64(float64x2_t a, float64x2_t b) { float64x2_t r; r.__v[0] = a.__v[0] * b.__v[0]; r.__v[1] = a.__v[1] * b.__v[1]; return r; }
inline float32x4_t vdivq_f32(float32x4_t a, float32x4_t b) { float32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] / b.__v[i]; return r; }
inline float64x2_t vdivq_f64(float64x2_t a, float64x2_t b) { float64x2_t r; r.__v[0] = a.__v[0] / b.__v[0]; r.__v[1] = a.__v[1] / b.__v[1]; return r; }
inline float64x2_t vfmaq_f64(float64x2_t a, float64x2_t b, float64x2_t c) { float64x2_t r; r.__v[0] = a.__v[0] + b.__v[0] * c.__v[0]; r.__v[1] = a.__v[1] + b.__v[1] * c.__v[1]; return r; }

inline uint8x16_t vandq_u8(uint8x16_t a, uint8x16_t b) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = a.__v[i] & b.__v[i]; return r; }
inline uint32x4_t vandq_u32(uint32x4_t a, uint32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] & b.__v[i]; return r; }
inline uint64x2_t vandq_u64(uint64x2_t a, uint64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] & b.__v[0]; r.__v[1] = a.__v[1] & b.__v[1]; return r; }
inline uint8x16_t vorrq_u8(uint8x16_t a, uint8x16_t b) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = a.__v[i] | b.__v[i]; return r; }
inline uint32x4_t vorrq_u32(uint32x4_t a, uint32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] | b.__v[i]; return r; }
inline uint64x2_t vorrq_u64(uint64x2_t a, uint64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] | b.__v[0]; r.__v[1] = a.__v[1] | b.__v[1]; return r; }
inline uint64x2_t veorq_u64(uint64x2_t a, uint64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] ^ b.__v[0]; r.__v[1] = a.__v[1] ^ b.__v[1]; return r; }
inline uint32x4_t vbicq_u32(uint32x4_t a, uint32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] & ~b.__v[i]; return r; }
inline uint8x16_t vmvnq_u8(uint8x16_t a) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = (unsigned char)~a.__v[i]; return r; }
inline uint32x4_t vmvnq_u32(uint32x4_t a) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = ~a.__v[i]; return r; }
inline uint8x16_t vtstq_u8(uint8x16_t a, uint8x16_t b) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = (a.__v[i] & b.__v[i]) ? 255 : 0; return r; }

inline int32x4_t vbslq_s32(uint32x4_t m, int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = (int)((m.__v[i] & (unsigned)a.__v[i]) | (~m.__v[i] & (unsigned)b.__v[i])); return r; }
inline int64x2_t vbslq_s64(uint64x2_t m, int64x2_t a, int64x2_t b) { int64x2_t r; for (int i = 0; i < 2; ++i) r.__v[i] = (long)((m.__v[i] & (unsigned long)a.__v[i]) | (~m.__v[i] & (unsigned long)b.__v[i])); return r; }
inline float32x4_t vbslq_f32(uint32x4_t m, float32x4_t a, float32x4_t b) { float32x4_t r; for (int i = 0; i < 4; ++i) { unsigned x, y; __builtin_memcpy(&x, &a.__v[i], 4); __builtin_memcpy(&y, &b.__v[i], 4); unsigned z = (m.__v[i] & x) | (~m.__v[i] & y); __builtin_memcpy(&r.__v[i], &z, 4); } return r; }
inline float64x2_t vbslq_f64(uint64x2_t m, float64x2_t a, float64x2_t b) { float64x2_t r; for (int i = 0; i < 2; ++i) { unsigned long x, y; __builtin_memcpy(&x, &a.__v[i], 8); __builtin_memcpy(&y, &b.__v[i], 8); unsigned long z = (m.__v[i] & x) | (~m.__v[i] & y); __builtin_memcpy(&r.__v[i], &z, 8); } return r; }

inline uint8x16_t vceqq_u8(uint8x16_t a, uint8x16_t b) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = a.__v[i] == b.__v[i] ? 255 : 0; return r; }
inline uint32x4_t vceqq_s32(int32x4_t a, int32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] == b.__v[i] ? ~0u : 0; return r; }
inline uint64x2_t vceqq_s64(int64x2_t a, int64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] == b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] == b.__v[1] ? ~0ul : 0; return r; }
inline uint32x4_t vceqq_f32(float32x4_t a, float32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] == b.__v[i] ? ~0u : 0; return r; }
inline uint64x2_t vceqq_f64(float64x2_t a, float64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] == b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] == b.__v[1] ? ~0ul : 0; return r; }
inline uint32x4_t vcgeq_s32(int32x4_t a, int32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] >= b.__v[i] ? ~0u : 0; return r; }
inline uint64x2_t vcgeq_s64(int64x2_t a, int64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] >= b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] >= b.__v[1] ? ~0ul : 0; return r; }
inline uint64x2_t vcgeq_f64(float64x2_t a, float64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] >= b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] >= b.__v[1] ? ~0ul : 0; return r; }
inline uint32x4_t vcgtq_s32(int32x4_t a, int32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] > b.__v[i] ? ~0u : 0; return r; }
inline uint64x2_t vcgtq_s64(int64x2_t a, int64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] > b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] > b.__v[1] ? ~0ul : 0; return r; }
inline uint64x2_t vcgtq_f64(float64x2_t a, float64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] > b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] > b.__v[1] ? ~0ul : 0; return r; }
inline uint32x4_t vcleq_s32(int32x4_t a, int32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] <= b.__v[i] ? ~0u : 0; return r; }
inline uint64x2_t vcleq_s64(int64x2_t a, int64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] <= b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] <= b.__v[1] ? ~0ul : 0; return r; }
inline uint64x2_t vcleq_f64(float64x2_t a, float64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] <= b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] <= b.__v[1] ? ~0ul : 0; return r; }
inline uint32x4_t vcltq_s32(int32x4_t a, int32x4_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] < b.__v[i] ? ~0u : 0; return r; }
inline uint64x2_t vcltq_s64(int64x2_t a, int64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] < b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] < b.__v[1] ? ~0ul : 0; return r; }
inline uint64x2_t vcltq_f64(float64x2_t a, float64x2_t b) { uint64x2_t r; r.__v[0] = a.__v[0] < b.__v[0] ? ~0ul : 0; r.__v[1] = a.__v[1] < b.__v[1] ? ~0ul : 0; return r; }

inline int32x4_t vmaxq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] > b.__v[i] ? a.__v[i] : b.__v[i]; return r; }
inline int32x4_t vminq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] < b.__v[i] ? a.__v[i] : b.__v[i]; return r; }
inline float64x2_t vmaxq_f64(float64x2_t a, float64x2_t b) { float64x2_t r; r.__v[0] = a.__v[0] > b.__v[0] ? a.__v[0] : b.__v[0]; r.__v[1] = a.__v[1] > b.__v[1] ? a.__v[1] : b.__v[1]; return r; }
inline float64x2_t vminq_f64(float64x2_t a, float64x2_t b) { float64x2_t r; r.__v[0] = a.__v[0] < b.__v[0] ? a.__v[0] : b.__v[0]; r.__v[1] = a.__v[1] < b.__v[1] ? a.__v[1] : b.__v[1]; return r; }
inline float64x2_t vabsq_f64(float64x2_t a) { float64x2_t r; r.__v[0] = a.__v[0] < 0 ? -a.__v[0] : a.__v[0]; r.__v[1] = a.__v[1] < 0 ? -a.__v[1] : a.__v[1]; return r; }
inline float32x4_t vnegq_f32(float32x4_t a) { float32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = -a.__v[i]; return r; }
inline float64x2_t vnegq_f64(float64x2_t a) { float64x2_t r; r.__v[0] = -a.__v[0]; r.__v[1] = -a.__v[1]; return r; }
inline int32x4_t vnegq_s32(int32x4_t a) { int32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = -a.__v[i]; return r; }
inline int64x2_t vnegq_s64(int64x2_t a) { int64x2_t r; r.__v[0] = -a.__v[0]; r.__v[1] = -a.__v[1]; return r; }
inline float64x2_t vrndmq_f64(float64x2_t a) { float64x2_t r; r.__v[0] = __builtin_floor(a.__v[0]); r.__v[1] = __builtin_floor(a.__v[1]); return r; }

inline unsigned short vaddv_u8(uint8x8_t a) { unsigned s = 0; for (int i = 0; i < 8; ++i) s += a.__v[i]; return (unsigned short)s; }
inline unsigned short vaddvq_u8(uint8x16_t a) { unsigned s = 0; for (int i = 0; i < 16; ++i) s += a.__v[i]; return (unsigned short)s; }
inline unsigned vaddvq_u32(uint32x4_t a) { return a.__v[0] + a.__v[1] + a.__v[2] + a.__v[3]; }
inline long vaddvq_s64(int64x2_t a) { return a.__v[0] + a.__v[1]; }
inline double vaddvq_f64(float64x2_t a) { return a.__v[0] + a.__v[1]; }
inline unsigned short vaddlvq_u8(uint8x16_t a) { return vaddvq_u8(a); }
inline unsigned char vmaxvq_u8(uint8x16_t a) { unsigned char m = a.__v[0]; for (int i = 1; i < 16; ++i) if (a.__v[i] > m) m = a.__v[i]; return m; }
inline int vmaxvq_s32(int32x4_t a) { int m = a.__v[0]; for (int i = 1; i < 4; ++i) if (a.__v[i] > m) m = a.__v[i]; return m; }
inline double vmaxvq_f64(float64x2_t a) { return a.__v[0] > a.__v[1] ? a.__v[0] : a.__v[1]; }
inline unsigned vminvq_u32(uint32x4_t a) { unsigned m = a.__v[0]; for (int i = 1; i < 4; ++i) if (a.__v[i] < m) m = a.__v[i]; return m; }
inline int vminvq_s32(int32x4_t a) { int m = a.__v[0]; for (int i = 1; i < 4; ++i) if (a.__v[i] < m) m = a.__v[i]; return m; }
inline double vminvq_f64(float64x2_t a) { return a.__v[0] < a.__v[1] ? a.__v[0] : a.__v[1]; }

inline uint16x8_t vmovl_u8(uint8x8_t a) { uint16x8_t r; for (int i = 0; i < 8; ++i) r.__v[i] = a.__v[i]; return r; }
inline uint32x4_t vmovl_u16(uint16x4_t a) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i]; return r; }
inline int64x2_t vmovl_s32(int32x2_t a) { int64x2_t r; r.__v[0] = a.__v[0]; r.__v[1] = a.__v[1]; return r; }
inline uint16x4_t vmovn_u32(uint32x4_t a) { uint16x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = (unsigned short)a.__v[i]; return r; }
inline uint8x8_t vmovn_u16(uint16x8_t a) { uint8x8_t r; for (int i = 0; i < 8; ++i) r.__v[i] = (unsigned char)a.__v[i]; return r; }
inline int64x2_t vaddw_s32(int64x2_t a, int32x2_t b) { int64x2_t r; r.__v[0] = a.__v[0] + b.__v[0]; r.__v[1] = a.__v[1] + b.__v[1]; return r; }
inline int64x2_t vaddw_high_s32(int64x2_t a, int32x4_t b) { int64x2_t r; r.__v[0] = a.__v[0] + b.__v[2]; r.__v[1] = a.__v[1] + b.__v[3]; return r; }
inline uint64x2_t vpaddlq_u32(uint32x4_t a) { uint64x2_t r; r.__v[0] = (unsigned long)a.__v[0] + a.__v[1]; r.__v[1] = (unsigned long)a.__v[2] + a.__v[3]; return r; }
inline uint32x4_t vpadalq_u16(uint32x4_t a, uint16x8_t b) { uint32x4_t r; for (int i = 0; i < 4; ++i) r.__v[i] = a.__v[i] + b.__v[2 * i] + b.__v[2 * i + 1]; return r; }

inline uint8x16_t vrev64q_u8(uint8x16_t a) { uint8x16_t r; for (int i = 0; i < 8; ++i) { r.__v[i] = a.__v[7 - i]; r.__v[8 + i] = a.__v[15 - i]; } return r; }
inline uint16x8_t vrev64q_u16(uint16x8_t a) { uint16x8_t r; for (int i = 0; i < 4; ++i) { r.__v[i] = a.__v[3 - i]; r.__v[4 + i] = a.__v[7 - i]; } return r; }
inline uint32x4_t vrev64q_u32(uint32x4_t a) { uint32x4_t r; r.__v[0] = a.__v[1]; r.__v[1] = a.__v[0]; r.__v[2] = a.__v[3]; r.__v[3] = a.__v[2]; return r; }
inline uint8x16_t vuzp1q_u8(uint8x16_t a, uint8x16_t b) { uint8x16_t r; for (int i = 0; i < 8; ++i) { r.__v[i] = a.__v[2 * i]; r.__v[8 + i] = b.__v[2 * i]; } return r; }
inline uint16x8_t vuzp1q_u16(uint16x8_t a, uint16x8_t b) { uint16x8_t r; for (int i = 0; i < 4; ++i) { r.__v[i] = a.__v[2 * i]; r.__v[4 + i] = b.__v[2 * i]; } return r; }
inline uint32x4_t vuzp1q_u32(uint32x4_t a, uint32x4_t b) { uint32x4_t r; r.__v[0] = a.__v[0]; r.__v[1] = a.__v[2]; r.__v[2] = b.__v[0]; r.__v[3] = b.__v[2]; return r; }
inline uint32x4_t vextq_u32(uint32x4_t a, uint32x4_t b, int n) { uint32x4_t r; for (int i = 0; i < 4; ++i) { int k = i + n; r.__v[i] = k < 4 ? a.__v[k] : b.__v[k - 4]; } return r; }
inline uint64x2_t vextq_u64(uint64x2_t a, uint64x2_t b, int n) { uint64x2_t r; r.__v[0] = n ? b.__v[0] : a.__v[0]; r.__v[1] = n ? b.__v[1] : a.__v[1]; if (n == 1) { r.__v[0] = a.__v[1]; r.__v[1] = b.__v[0]; } return r; }
inline uint8x16_t vshrq_n_u8(uint8x16_t a, int n) { uint8x16_t r; for (int i = 0; i < 16; ++i) r.__v[i] = (unsigned char)(a.__v[i] >> n); return r; }

inline uint16x8_t vreinterpretq_u16_u32(uint32x4_t a) { uint16x8_t r; __builtin_memcpy(&r, &a, 16); return r; }
inline uint32x4_t vreinterpretq_u32_u64(uint64x2_t a) { uint32x4_t r; __builtin_memcpy(&r, &a, 16); return r; }
inline uint8x16_t vreinterpretq_u8_u16(uint16x8_t a) { uint8x16_t r; __builtin_memcpy(&r, &a, 16); return r; }
inline float32x2_t vcvt_f32_u32(uint32x2_t a) { float32x2_t r; r.__v[0] = (float)a.__v[0]; r.__v[1] = (float)a.__v[1]; return r; }
inline float64x2_t vcvt_f64_f32(float32x2_t a) { float64x2_t r; r.__v[0] = a.__v[0]; r.__v[1] = a.__v[1]; return r; }
inline float64x2_t vcvtq_f64_s64(int64x2_t a) { float64x2_t r; r.__v[0] = (double)a.__v[0]; r.__v[1] = (double)a.__v[1]; return r; }
inline int64x2_t vcvtq_s64_f64(float64x2_t a) { int64x2_t r; r.__v[0] = (long)a.__v[0]; r.__v[1] = (long)a.__v[1]; return r; }
#endif
