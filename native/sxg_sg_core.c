/* Auto-generated SG portable C translation prototype. */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include "sxg_msvc_compat.h"
#include "sxg_guest_ptr.h"

static uint8_t* g_arena;
#if SXG_HIGH_ARENA
#define SG_GUEST_SIZE 0x02000000u
static uint32_t sg_guest_base;
static inline void* sg_host_ptr(uintptr_t value) {
    if (value >= sg_guest_base &&
        value < (uintptr_t)sg_guest_base + SG_GUEST_SIZE) {
        return g_arena + (value - sg_guest_base);
    }
    return (void*)(value >= SXG_POINTER_TOKEN_BASE &&
                           value < SXG_POINTER_TOKEN_LIMIT
                       ? sxg_pointer_token_decode((uint32_t)value)
                       : (void*)value);
}
#else
static uint32_t sg_guest_base;
static inline void* sg_host_ptr(uintptr_t value) {
    return (void*)(value);
}
#endif
#define A(off) (g_arena + (uint32_t)(off))
#define A32(x) ((uint32_t)(uintptr_t)(x))
#define M(addr) ((void*)sg_host_ptr((uint32_t)(addr)))
static inline void* sg_add32ptr(const void* p, uint32_t v){ return (void*)sg_host_ptr((uint32_t)((uint32_t)(uintptr_t)p + v)); }
typedef int BOOL;
#define LOBYTE(x) (*((uint8_t*)(void*)&(x)))
#define HIBYTE(x) (*((uint8_t*)(void*)&(x) + sizeof(x) - 1))
#define LOWORD(x) (*((uint16_t*)(void*)&(x)))
#define HIWORD(x) (*((uint16_t*)(void*)&(x) + 1))
#define BYTE1(x) (*((uint8_t*)(void*)&(x) + 1))
#define BYTE2(x) (*((uint8_t*)(void*)&(x) + 2))
#define BYTE3(x) (*((uint8_t*)(void*)&(x) + 3))
#define BYTE4(x) (*((uint8_t*)(void*)&(x) + 4))
#define SLOBYTE(x) ((int8_t)(x))
#define SHIBYTE(x) ((int8_t)((uint64_t)(x) >> (8 * (sizeof(x) - 1))))
#define SBYTE1(x) ((int8_t)((uint32_t)(x) >> 8))
#define SBYTE2(x) ((int8_t)((uint32_t)(x) >> 16))
#define SBYTE3(x) ((int8_t)((uint32_t)(x) >> 24))
#define SBYTE4(x) ((int8_t)((uint64_t)(x) >> 32))
#define SWORD1(x) ((int16_t)((uint32_t)(x) >> 16))
#define SWORD2(x) ((int16_t)((uint32_t)(x) >> 32))
#define SHIWORD(x) ((int16_t)((uint32_t)(x) >> 16))
#define SLODWORD(x) ((int32_t)(x))
#define SHIDWORD(x) ((int32_t)((uint64_t)(x) >> 32))
#define LODWORD(x) (*((uint32_t*)(void*)&(x)))
#define HIDWORD(x) ((int32_t)((uint64_t)(x) >> 32))
#define WORD1(x) ((uint16_t)((uint32_t)(x)))
#define WORD2(x) ((uint16_t)((uint32_t)(x) >> 16))
#define COERCE_FLOAT(x) sg_coerce_float((uint32_t)(x))
static inline float sg_coerce_float(uint32_t v){float f; memcpy(&f,&v,4); return f;}
#define __FSCALE__(x,y) ldexp((double)(x),(int)(y))
#define JUMPOUT(x) do {} while(0)
uint64_t sg_rdtsc(void);
void sg_set_arena(uint8_t* p);
uint32_t sg_heap_alloc(uint32_t size);
void sg_nullsub(void);
int sub_C0042B87();
int16_t sub_C00432DF(void);
void sub_C00432FD(int16_t a1);
uint32_t sub_C0044573(int a1);
int sub_C0043197(void);
int sub_C00002B2(); int sub_C00002BA(); int sub_C00002C2(); void sub_C00002CA();
int sub_C00002D0(); int sub_C00002D8();
uint32_t sub_C0042B77(); int sub_C0042BA3(); int sub_C0042BAA(); int sub_C0042DBA();
int sub_C0042DD2(); int sub_C0042DD9(); int sub_C004714A();
int sub_C00470F9(int a1, uint32_t a2);
int sub_C00445E1(float a1); int16_t sub_C00445F0(float a1); int sub_C0044600(float a1);
int16_t sub_C004460F(float a1); char sub_C004461F(float a1); int16_t sub_C0047090(float a1);
uint32_t INIT__HeapAllocate(int size);
uint32_t _INIT__HeapAllocate(int size);
int INIT__HeapFree(uint32_t p, int flags);
int INIT__HeapFree_0(uint32_t p, int flags);
int _INIT__HeapFree(uint32_t p, int flags);
int _INIT__HeapFree_0(uint32_t p, int flags);
int Control_0(int a1, int a2, int a3); int PM_0(int a1, int a2); int V86_0(void);
int sub_C0000210(int a1, int a2); int sub_C00429B8(uint16_t *a1);
struct MmxState;
void sub_C00463ED(uint32_t a5, struct MmxState* mm);
int sub_C0046488(uint32_t a5, struct MmxState* mm);
int sub_C00466A1(uint32_t a5, struct MmxState* mm);
void sub_C0046871(uint32_t a5, struct MmxState* mm);
int sub_C0046993(uint32_t a5, struct MmxState* mm);
int sub_C0046B15(uint32_t a5, struct MmxState* mm);
int sub_C0046E1A(uint32_t a6, uint32_t a7, int a8, float a9);
int sub_C0046F39(uint32_t a5, uint32_t a6, int a7, float a8);
int sub_C0046279(int a1, uint32_t a2, int a3, float a4);
int sub_C00466F7(int a1, uint32_t a2, int a3, float a4);
int sub_C0048B63(int a1, int a2);
int sub_C0048D14(int a1, int a2);
int sub_C0048F1C(int a2, int a3);
char sub_C004BAB3(uint8_t a2, char a3, int a4, int a5, int16_t a6, char a7, char a8);
char sub_C004BBD5(uint8_t a2, char a3, int a4, int a5, int16_t a6, char a7, char a8);
char sub_C004BED7(uint8_t a2, char a3, int a4, int a5, int16_t a6, char a7);
/* Accessors used by the C++ wrapper. */
uint32_t sg_boot(void);
void sg_set_rate(int rate);
void sg_open(int rate);
void sg_send_short(uint32_t packed);
void sg_send_long(const uint8_t* data, uint32_t size);
int sg_process_events(void);
int sg_render_host(uint32_t* request);
int sg_render_host_planes(int16_t* out, uint32_t frames);
uint32_t sg_route_mask(void);
bool sg_load_image(const uint8_t* image, size_t size, const uint32_t* relocs, size_t nrelocs);

#define byte_C0000000 (*((uint8_t*)A(0x0u)))
#define byte_C0001040 (*((uint8_t(*)[1])A(0x100040u)))
#define byte_C00220A0 (*((uint8_t*)A(0x1210a0u)))
#define byte_C00220A4 (*((uint8_t*)A(0x1210a4u)))
#define byte_C00220A5 (*((uint8_t*)A(0x1210a5u)))
#define byte_C00220A6 (*((uint8_t*)A(0x1210a6u)))
#define byte_C00220A7 (*((uint8_t*)A(0x1210a7u)))
#define byte_C00220A8 (*((uint8_t*)A(0x1210a8u)))
#define byte_C00220A9 (*((uint8_t*)A(0x1210a9u)))
#define byte_C00220AA (*((uint8_t*)A(0x1210aau)))
#define byte_C00220AB (*((uint8_t*)A(0x1210abu)))
#define byte_C00220B4 (*((uint8_t*)A(0x1210b4u)))
#define byte_C00220B5 (*((uint8_t*)A(0x1210b5u)))
#define byte_C00220B6 (*((uint8_t*)A(0x1210b6u)))
#define byte_C00220B7 (*((uint8_t*)A(0x1210b7u)))
#define byte_C0022460 (*((uint8_t*)A(0x121460u)))
#define byte_C0022464 (*((uint8_t*)A(0x121464u)))
#define byte_C002254C (*((uint8_t*)A(0x12154cu)))
#define byte_C0022830 (*((uint8_t*)A(0x121830u)))
#define byte_C0022890 (*((uint8_t*)A(0x121890u)))
#define byte_C00229A4 (*((uint8_t*)A(0x1219a4u)))
#define byte_C00229A5 (*((uint8_t*)A(0x1219a5u)))
#define byte_C00229A6 (*((uint8_t*)A(0x1219a6u)))
#define byte_C00229A7 (*((uint8_t*)A(0x1219a7u)))
#define byte_C00229A8 (*((uint8_t(*)[1])A(0x1219a8u)))
#define byte_C00229B8 (*((uint8_t(*)[1])A(0x1219b8u)))
#define byte_C00229F8 (*((uint8_t(*)[1])A(0x1219f8u)))
#define byte_C0022A00 (*((uint8_t(*)[1])A(0x121a00u)))
#define byte_C0022A20 (*((uint8_t(*)[1])A(0x121a20u)))
#define byte_C0022A60 (*((uint8_t(*)[1])A(0x121a60u)))
#define byte_C0022AC0 (*((uint8_t(*)[1])A(0x121ac0u)))
#define byte_C0022AC1 (*((uint8_t*)A(0x121ac1u)))
#define byte_C0022EE8 (*((uint8_t(*)[1])A(0x121ee8u)))
#define byte_C00230C0 (*((uint8_t(*)[1])A(0x1220c0u)))
#define byte_C00230E0 (*((uint8_t(*)[1])A(0x1220e0u)))
#define byte_C0023100 (*((uint8_t(*)[1])A(0x122100u)))
#define byte_C0023200 (*((uint8_t(*)[1])A(0x122200u)))
#define byte_C0023201 (*((uint8_t(*)[1])A(0x122201u)))
#define byte_C0023205 (*((uint8_t(*)[1])A(0x122205u)))
#define byte_C002320D (*((uint8_t(*)[1])A(0x12220du)))
#define byte_C00234F0 (*((uint8_t(*)[1])A(0x1224f0u)))
#define byte_C00234F1 (*((uint8_t(*)[1])A(0x1224f1u)))
#define byte_C00234F5 (*((uint8_t(*)[1])A(0x1224f5u)))
#define byte_C00234FD (*((uint8_t(*)[1])A(0x1224fdu)))
#define byte_C00237E1 (*((uint8_t(*)[1])A(0x1227e1u)))
#define byte_C00237E5 (*((uint8_t(*)[1])A(0x1227e5u)))
#define byte_C0024F60 (*((uint8_t(*)[1])A(0x123f60u)))
#define byte_C0024F61 (*((uint8_t(*)[1])A(0x123f61u)))
#define byte_C0024F65 (*((uint8_t(*)[1])A(0x123f65u)))
#define byte_C0024F6D (*((uint8_t(*)[1])A(0x123f6du)))
#define byte_C00286B9 (*((uint8_t(*)[1])A(0x1276b9u)))
#define byte_C0032730 (*((uint8_t*)A(0x131730u)))
#define byte_C0032734 (*((uint8_t*)A(0x131734u)))
#define byte_C003F38C (*((uint8_t(*)[1])A(0x13e38cu)))
#define byte_C003F38F (*((uint8_t*)A(0x13e38fu)))
#define byte_C003F394 (*((uint8_t(*)[1])A(0x13e394u)))
#define byte_C003F395 (*((uint8_t(*)[1])A(0x13e395u)))
#define byte_C003F39B (*((uint8_t*)A(0x13e39bu)))
#define byte_C003F39C (*((uint8_t*)A(0x13e39cu)))
#define byte_C003F3A4 (*((uint8_t(*)[1])A(0x13e3a4u)))
#define byte_C003F3AD (*((uint8_t(*)[1])A(0x13e3adu)))
#define byte_C003F3B0 (*((uint8_t(*)[1])A(0x13e3b0u)))
#define byte_C003F3B3 (*((uint8_t(*)[1])A(0x13e3b3u)))
#define byte_C003F3B4 (*((uint8_t(*)[1])A(0x13e3b4u)))
#define byte_C003F3BC (*((uint8_t(*)[1])A(0x13e3bcu)))
#define byte_C003F3C4 (*((uint8_t(*)[1])A(0x13e3c4u)))
#define byte_C003F444 (*((uint8_t(*)[1])A(0x13e444u)))
#define byte_C003F44C (*((uint8_t(*)[1])A(0x13e44cu)))
#define byte_C003F4CB (*((uint8_t(*)[1])A(0x13e4cbu)))
#define byte_C003FC4C (*((uint8_t(*)[1])A(0x13ec4cu)))
#define byte_C003FFD4 (*((uint8_t(*)[1])A(0x13efd4u)))
#define byte_C0040224 (*((uint8_t(*)[1])A(0x13f224u)))
#define byte_C004033C (*((uint8_t*)A(0x13f33cu)))
#define byte_C004296C (*((uint8_t*)A(0x14196cu)))
#define byte_C0042970 (*((uint8_t*)A(0x141970u)))
#define byte_C0042974 (*((uint8_t*)A(0x141974u)))
#define byte_C0042978 (*((uint8_t*)A(0x141978u)))
#define dbl_C00000C8 (*((double*)A(0xc8u)))
#define dbl_C00000F0 (*((double*)A(0xf0u)))
#define dbl_C0000120 (*((double*)A(0x120u)))
#define dbl_C0000148 (*((double*)A(0x148u)))
#define dbl_C0000158 (*((double*)A(0x158u)))
#define dbl_C0000160 (*((double*)A(0x160u)))
#define dword_C000005C (*((uint32_t*)A(0x5cu)))
#define dword_C0000060 (*((uint32_t*)A(0x60u)))
#define dword_C00001D8 (*((uint32_t(*)[1])A(0x1d8u)))
#define dword_C00001DC (*((uint32_t*)A(0x1dcu)))
#define dword_C000020C (*((uint32_t*)A(0x20cu)))
#define dword_C0001000 (*((uint32_t*)A(0x100000u)))
#define dword_C0001004 (*((uint32_t*)A(0x100004u)))
#define dword_C0001008 (*((uint32_t*)A(0x100008u)))
#define dword_C0003858 (*((uint32_t(*)[1])A(0x102858u)))
#define dword_C0003860 (*((uint32_t(*)[1])A(0x102860u)))
#define dword_C0004EBC (*((uint32_t(*)[1])A(0x103ebcu)))
#define dword_C0004EDC (*((uint32_t(*)[1])A(0x103edcu)))
#define dword_C0005BDC (*((uint32_t(*)[1])A(0x104bdcu)))
#define dword_C0005DDC (*((uint32_t(*)[1])A(0x104ddcu)))
#define dword_C0010A3C (*((uint32_t(*)[1])A(0x10fa3cu)))
#define dword_C001606C (*((uint32_t(*)[1])A(0x11506cu)))
#define dword_C001E08C (*((uint32_t(*)[1])A(0x11d08cu)))
#define dword_C00220C0 (*((uint32_t*)A(0x1210c0u)))
#define dword_C00220C4 (*((uint32_t*)A(0x1210c4u)))
#define dword_C00220C8 (*((uint32_t*)A(0x1210c8u)))
#define dword_C00220CC (*((uint32_t*)A(0x1210ccu)))
#define dword_C00220D4 (*((uint32_t(*)[1])A(0x1210d4u)))
#define dword_C0022294 (*((uint32_t(*)[1])A(0x121294u)))
#define dword_C002245C (*((uint32_t*)A(0x12145cu)))
#define dword_C0022544 (*((uint32_t*)A(0x121544u)))
#define dword_C00225CC (*((uint32_t*)A(0x1215ccu)))
#define dword_C00225D4 (*((uint32_t(*)[1])A(0x1215d4u)))
#define dword_C002261C (*((uint32_t(*)[1])A(0x12161cu)))
#define dword_C0022894 (*((uint32_t*)A(0x121894u)))
#define dword_C00228A4 (*((uint32_t*)A(0x1218a4u)))
#define dword_C00228A8 (*((uint32_t*)A(0x1218a8u)))
#define dword_C00228AC (*((uint32_t(*)[1])A(0x1218acu)))
#define dword_C00228B0 (*((uint32_t*)A(0x1218b0u)))
#define dword_C00228B4 (*((uint32_t*)A(0x1218b4u)))
#define dword_C00228C0 (*((uint32_t*)A(0x1218c0u)))
#define dword_C00228D0 (*((uint32_t*)A(0x1218d0u)))
#define dword_C00228E0 (*((uint32_t*)A(0x1218e0u)))
#define dword_C00228F0 (*((uint32_t*)A(0x1218f0u)))
#define dword_C0022900 (*((uint32_t*)A(0x121900u)))
#define dword_C0022910 (*((uint32_t*)A(0x121910u)))
#define dword_C0022920 (*((uint32_t*)A(0x121920u)))
#define dword_C0022938 (*((uint32_t*)A(0x121938u)))
#define dword_C0022940 (*((uint32_t*)A(0x121940u)))
#define dword_C0022944 (*((uint32_t*)A(0x121944u)))
#define dword_C0022950 (*((uint32_t*)A(0x121950u)))
#define dword_C0022960 (*((uint32_t*)A(0x121960u)))
#define dword_C0022970 (*((uint32_t*)A(0x121970u)))
#define dword_C0022980 (*((uint32_t*)A(0x121980u)))
#define dword_C0022990 (*((uint32_t*)A(0x121990u)))
#define dword_C0022998 (*((uint32_t*)A(0x121998u)))
#define dword_C002299C (*((uint32_t*)A(0x12199cu)))
#define dword_C00229A0 (*((uint32_t*)A(0x1219a0u)))
#define dword_C0022DB0 (*((uint32_t(*)[1])A(0x121db0u)))
#define dword_C00266E0 (*((uint32_t*)A(0x1256e0u)))
#define dword_C00266E4 (*((uint32_t*)A(0x1256e4u)))
#define dword_C00266E8 (*((uint32_t*)A(0x1256e8u)))
#define dword_C00266EC (*((uint32_t*)A(0x1256ecu)))
#define dword_C00266F0 (*((uint32_t*)A(0x1256f0u)))
#define dword_C00266F4 (*((uint32_t*)A(0x1256f4u)))
#define dword_C00266F8 (*((uint32_t*)A(0x1256f8u)))
#define dword_C00266FC (*((uint32_t*)A(0x1256fcu)))
#define dword_C0026700 (*((uint32_t(*)[1])A(0x125700u)))
#define dword_C0026710 (*((uint32_t(*)[1])A(0x125710u)))
#define dword_C0026720 (*((uint32_t(*)[1])A(0x125720u)))
#define dword_C0026730 (*((uint32_t(*)[1])A(0x125730u)))
#define dword_C00326B0 (*((uint32_t(*)[1])A(0x1316b0u)))
#define dword_C0032738 (*((uint32_t*)A(0x131738u)))
#define dword_C003273C (*((uint32_t(*)[1])A(0x13173cu)))
#define dword_C0035804 (*((uint32_t(*)[1])A(0x134804u)))
#define dword_C003DCBC (*((uint32_t*)A(0x13ccbcu)))
#define dword_C003DCC0 (*((uint32_t*)A(0x13ccc0u)))
#define dword_C003DCC8 (*((uint32_t*)A(0x13ccc8u)))
#define dword_C003DCCC (*((uint32_t*)A(0x13ccccu)))
#define dword_C003DCD0 (*((uint32_t*)A(0x13ccd0u)))
#define dword_C003DCD4 (*((uint32_t*)A(0x13ccd4u)))
#define dword_C003DCDC (*((uint32_t*)A(0x13ccdcu)))
#define dword_C003DCE0 (*((uint32_t*)A(0x13cce0u)))
#define dword_C003DCE4 (*((uint32_t*)A(0x13cce4u)))
#define dword_C003DF20 (*((uint32_t(*)[1])A(0x13cf20u)))
#define dword_C003E120 (*((uint32_t(*)[1])A(0x13d120u)))
#define dword_C003E220 (*((uint32_t(*)[1])A(0x13d220u)))
#define dword_C003E224 (*((uint32_t(*)[1])A(0x13d224u)))
#define dword_C003E508 (*((uint32_t(*)[1])A(0x13d508u)))
#define dword_C003E708 (*((uint32_t(*)[1])A(0x13d708u)))
#define dword_C003F128 (*((uint32_t(*)[1])A(0x13e128u)))
#define dword_C003F36C (*((uint32_t*)A(0x13e36cu)))
#define dword_C003F370 (*((uint32_t*)A(0x13e370u)))
#define dword_C003F374 (*((uint32_t*)A(0x13e374u)))
#define dword_C003F378 (*((uint32_t*)A(0x13e378u)))
#define dword_C0040340 (*((uint32_t*)A(0x13f340u)))
#define dword_C0040344 (*((uint32_t(*)[1])A(0x13f344u)))
#define dword_C0040524 (*((uint32_t(*)[1])A(0x13f524u)))
#define dword_C0041524 (*((uint32_t*)A(0x140524u)))
#define dword_C0041528 (*((uint32_t*)A(0x140528u)))
#define dword_C004152C (*((uint32_t*)A(0x14052cu)))
#define dword_C0041530 (*((uint32_t*)A(0x140530u)))
#define dword_C0041534 (*((uint32_t*)A(0x140534u)))
#define dword_C0041538 (*((uint32_t*)A(0x140538u)))
#define dword_C004153C (*((uint32_t*)A(0x14053cu)))
#define dword_C0041540 (*((uint32_t*)A(0x140540u)))
#define dword_C0041544 (*((uint32_t*)A(0x140544u)))
#define dword_C004154C (*((uint32_t(*)[1])A(0x14054cu)))
#define dword_C004256C (*((uint32_t(*)[1])A(0x14156cu)))
#define dword_C004276C (*((uint32_t(*)[1])A(0x14176cu)))
#define flt_C0000018 (*((float*)A(0x18u)))
#define flt_C000001C (*((float*)A(0x1cu)))
#define flt_C0000020 (*((float*)A(0x20u)))
#define flt_C0000024 (*((float*)A(0x24u)))
#define flt_C0000028 (*((float*)A(0x28u)))
#define flt_C0000030 (*((float*)A(0x30u)))
#define flt_C0000034 (*((float*)A(0x34u)))
#define flt_C0000038 (*((float*)A(0x38u)))
#define flt_C000003C (*((float*)A(0x3cu)))
#define flt_C0000040 (*((float*)A(0x40u)))
#define flt_C0000044 (*((float*)A(0x44u)))
#define flt_C0000048 (*((float*)A(0x48u)))
#define flt_C0000050 (*((float*)A(0x50u)))
#define flt_C0000054 (*((float*)A(0x54u)))
#define flt_C0000058 (*((float*)A(0x58u)))
#define flt_C0000078 (*((float*)A(0x78u)))
#define flt_C000008C (*((float*)A(0x8cu)))
#define flt_C0000090 (*((float*)A(0x90u)))
#define flt_C0000098 (*((float*)A(0x98u)))
#define flt_C00000A4 (*((float*)A(0xa4u)))
#define flt_C00000B0 (*((float*)A(0xb0u)))
#define flt_C00000B8 (*((float*)A(0xb8u)))
#define flt_C00000BC (*((float*)A(0xbcu)))
#define flt_C00000C0 (*((float*)A(0xc0u)))
#define flt_C00000C4 (*((float*)A(0xc4u)))
#define flt_C00000D4 (*((float*)A(0xd4u)))
#define flt_C00000D8 (*((float*)A(0xd8u)))
#define flt_C00000DC (*((float*)A(0xdcu)))
#define flt_C00000E0 (*((float*)A(0xe0u)))
#define flt_C00000E4 (*((float*)A(0xe4u)))
#define flt_C00000E8 (*((float*)A(0xe8u)))
#define flt_C00000F8 (*((float*)A(0xf8u)))
#define flt_C00000FC (*((float*)A(0xfcu)))
#define flt_C0000100 (*((float*)A(0x100u)))
#define flt_C0000104 (*((float*)A(0x104u)))
#define flt_C0000108 (*((float*)A(0x108u)))
#define flt_C0000128 (*((float*)A(0x128u)))
#define flt_C000012C (*((float*)A(0x12cu)))
#define flt_C0000130 (*((float*)A(0x130u)))
#define flt_C0000134 (*((float*)A(0x134u)))
#define flt_C0000138 (*((float*)A(0x138u)))
#define flt_C0000140 (*((float*)A(0x140u)))
#define flt_C0000150 (*((float*)A(0x150u)))
#define flt_C0000168 (*((float*)A(0x168u)))
#define flt_C000016C (*((float*)A(0x16cu)))
#define flt_C0000170 (*((float*)A(0x170u)))
#define flt_C0000174 (*((float*)A(0x174u)))
#define flt_C0003DB4 (*((float(*)[1])A(0x102db4u)))
#define flt_C00056DC (*((float(*)[1])A(0x1046dcu)))
#define flt_C002246C (*((float*)A(0x12146cu)))
#define flt_C0022470 (*((float*)A(0x121470u)))
#define flt_C0022474 (*((float*)A(0x121474u)))
#define flt_C0022480 (*((float*)A(0x121480u)))
#define flt_C0022504 (*((float(*)[1])A(0x121504u)))
#define flt_C003E308 (*((float(*)[1])A(0x13d308u)))
#define flt_C004297C (*((float*)A(0x14197cu)))
#define flt_C0042980 (*((float*)A(0x141980u)))
#define flt_C0042984 (*((float*)A(0x141984u)))
#define flt_C0042988 (*((float*)A(0x141988u)))
#define flt_C004299C (*((float*)A(0x14199cu)))
#define flt_C00429A4 (*((float*)A(0x1419a4u)))
#define flt_C00429A8 (*((float*)A(0x1419a8u)))
#define off_C003DD28 (*((uint32_t*)A(0x13cd28u)))
#define qword_C0000070 (*((uint64_t*)A(0x70u)))
#define qword_C0003EB4 (*((uint64_t(*)[1])A(0x102eb4u)))
#define qword_C0022454 (*((uint64_t*)A(0x121454u)))
#define qword_C0022664 (*((uint64_t*)A(0x121664u)))
#define qword_C002266C (*((uint64_t*)A(0x12166cu)))
#define qword_C0022674 (*((uint64_t*)A(0x121674u)))
#define qword_C002267C (*((uint64_t*)A(0x12167cu)))
#define word_C0003840 (*((uint16_t*)A(0x102840u)))
#define word_C0003844 (*((uint16_t*)A(0x102844u)))
#define word_C0003848 (*((uint16_t*)A(0x102848u)))
#define word_C000384C (*((uint16_t*)A(0x10284cu)))
#define word_C002209C (*((uint16_t*)A(0x12109cu)))
#define word_C00220B8 (*((uint16_t*)A(0x1210b8u)))
#define word_C002288C (*((uint16_t*)A(0x12188cu)))
#define word_C0022898 (*((uint16_t*)A(0x121898u)))
#define word_C002293C (*((uint16_t(*)[1])A(0x12193cu)))
#define word_C003DCC4 (*((uint16_t*)A(0x13ccc4u)))
#define word_C003DD50 (*((uint16_t(*)[1])A(0x13cd50u)))
#define word_C003E908 (*((uint16_t(*)[1])A(0x13d908u)))
#define word_C003E928 (*((uint16_t(*)[1])A(0x13d928u)))
#define word_C003F364 (*((uint16_t*)A(0x13e364u)))
#define word_C003F37C (*((uint16_t(*)[1])A(0x13e37cu)))
#define word_C003FCD4 (*((uint16_t(*)[1])A(0x13ecd4u)))
#define word_C003FDD4 (*((uint16_t(*)[1])A(0x13edd4u)))
#define word_C003FED4 (*((uint16_t(*)[1])A(0x13eed4u)))
#define word_C004032C (*((uint16_t(*)[1])A(0x13f32cu)))
#define word_C004254C (*((uint16_t*)A(0x14154cu)))
#define word_C0042550 (*((uint16_t*)A(0x141550u)))
#define word_C0042554 (*((uint16_t*)A(0x141554u)))
#define word_C0042558 (*((uint16_t*)A(0x141558u)))
#define word_C004255C (*((uint16_t*)A(0x14155cu)))
#define word_C0042560 (*((uint16_t*)A(0x141560u)))
#define word_C0042564 (*((uint16_t*)A(0x141564u)))
#define word_C004298C (*((uint16_t*)A(0x14198cu)))
#define word_C0042990 (*((uint16_t*)A(0x141990u)))
#define word_C0042994 (*((uint16_t*)A(0x141994u)))
#define word_C0042998 (*((uint16_t*)A(0x141998u)))
#define word_C00429A0 (*((uint16_t*)A(0x1419a0u)))
#define aCautionAtSsgse ((const char*)A(0x102ac8u))
#define aCopyrightC1997 ((const char*)A(0x10000cu))
#define aErrorAtSsgsetf ((const char*)A(0x102d10u))
#define aErrorAtSsgsetf_0 ((const char*)A(0x102d60u))
#define aMMale ((const char*)A(0x1276b0u))
#define aPlg100Sg ((const char*)A(0x121a80u))
#define aScisettxenable ((const char*)A(0x13e340u))
#define aSsggetpanint ((const char*)A(0x102be4u))
#define aSsggetpanintEr ((const char*)A(0x102c08u))
#define aSsgsetegintErr ((const char*)A(0x102ae8u))
#define aSsgsetegintErr_0 ((const char*)A(0x102ab0u))
#define aSsgsetformantb ((const char*)A(0x102b50u))
#define aSsgsetformantb_0 ((const char*)A(0x102b80u))
#define aSsgsetformantl ((const char*)A(0x102c20u))
#define aSsgsetformantl_0 ((const char*)A(0x102c4cu))
#define aSsgsetformanto ((const char*)A(0x102a04u))
#define aSsgsetformanto_0 ((const char*)A(0x102a28u))
#define aSsgsetformanto_1 ((const char*)A(0x102a48u))
#define aSsgsetformanto_2 ((const char*)A(0x102a70u))
#define aSsgsetformantr ((const char*)A(0x102cb4u))
#define aSsgsetformants ((const char*)A(0x102ce4u))
#define aSsgsetformants_0 ((const char*)A(0x102d34u))
#define aSsgsetmultiint ((const char*)A(0x102c6cu))
#define aSsgsetpanint ((const char*)A(0x102ba8u))
#define aSsgsetpanintEr ((const char*)A(0x102bccu))
#define aSsgsetwave ((const char*)A(0x102a90u))
#define aXZyc ((const char*)A(0x134efcu))
#define qword_C0000068 (*(uint64_t*)A(0x68u))
#define qword_C0000070 (*(uint64_t*)A(0x70u))
/* prototypes */
int ControlDispatcher(unsigned int a1, int a2, int a3, int a4);
void nullsub_1();
int sub_C00002E0();
int sub_C0000607();
void nullsub_2();
int sub_C00429F8(unsigned int a1, int a2, int a3);
int sub_C0042B81();
int sub_C0042BA0();
int sub_C0042BB1(int a1, int a2, int a3);
int sub_C0042DAA(int a1, int a2);
int sub_C0042DC1(int a1);
uint32_t *sub_C0042DE0(uint32_t *a1, int a2);
int sub_C0042EA7();
int sub_C004306E(unsigned int a1, int a2);
void nullsub_5();
int sub_C0043109();
int sub_C004312A();
int sub_C00431CB(void);
int sub_C00431D0(char a1);
int sub_C00431E0(void);
int sub_C00431E5(int a1);
int sub_C004323A(int a1);
void nullsub_3();
int sub_C00432A8(int a1);
int sub_C00432B1();
int sub_C00432CC();
void nullsub_6();
void nullsub_7();
int sub_C0043318();
int sub_C004332D(char a1);
char sub_C0043363();
char sub_C00433A1();
int16_t sub_C00433B3();
BOOL sub_C00433BA(char *a1, char *a2, unsigned int a3, int a4);
BOOL sub_C00433ED(int16_t *a1, int16_t *a2, int a3, int a4);
BOOL sub_C004346D(int16_t *a1, int16_t *a2, int a3, int a4);
BOOL sub_C0043516(int16_t *a1, int16_t *a2, int a3, int a4);
BOOL sub_C00435F6(int16_t *a1, int16_t *a2, int a3, int a4);
BOOL sub_C00436B2(int16_t *a1, int16_t *a2, int a3, int a4);
BOOL sub_C004377B(int a1, int16_t *a2, int a3, int a4);
BOOL sub_C00437AD(int a1, int16_t *a2, int a3, int a4);
BOOL sub_C00437DD(int a1, int16_t *a2, int a3, int a4);
BOOL sub_C004380D(int16_t *a1, int16_t *a2, int a3, int a4);
BOOL sub_C0043859(int16_t *a1, int16_t *a2, int a3, int a4);
int sub_C00438C3(char *a1, char *a2, unsigned int a3, int a4, unsigned int a5);
uint32_t *sub_C0043A01(uint32_t *a1);
double sub_C0043A1E(uint32_t *a1, uint32_t *a2);
uint32_t *sub_C0043AA8();
int sub_C0043AB4(uint32_t *a1);
void nullsub_8();
int sub_C0043AF8();
void nullsub_9();
void nullsub_10();
void nullsub_11();
void nullsub_12();
int sub_C0043B06(int a1);
void nullsub_13();
void nullsub_14();
void nullsub_15();
int sub_C0043B26();
void nullsub_16();
void sub_C0043B38();
void sub_C0043B3D();
void nullsub_17();
void nullsub_18();
int sub_C0043C11(uint8_t a1);
int sub_C0043C4A(uint8_t a1);
char sub_C0043C82(uint8_t a1);
int sub_C0043C9B(uint8_t a1, char a2, char a3);
int sub_C0043D19(uint8_t a1, char a2, char a3);
int sub_C0043D97(uint8_t a1, char a2, char a3);
int sub_C0043DF8(uint8_t a1, char a2, char a3, char a4);
int sub_C0043F7D(char a1, char a2, char a3, uint8_t a4);
int sub_C004407A(uint8_t a1, char a2, char a3, char a4);
char sub_C00440FC(uint8_t a1, char a2, char a3);
int sub_C0044173(char a1, char a2, char a3, char a4);
int sub_C00441F4(char a1, char a2, char a3);
int sub_C0044276(char a1, char a2, char a3);
int sub_C00442BB(uint8_t a1, char a2, char a3, uint8_t a4);
int sub_C004435A(uint8_t a1, unsigned int a2);
int sub_C00443B5(char a1, char a2, char a3, unsigned int a4);
void nullsub_19();
void sub_C004462E();
void sub_C0044633();
void sub_C004463D();
int sub_C0044642(int a1);
int sub_C0044676(int a1);
int sub_C0044699(int a1);
int sub_C00447D5();
uint32_t *sub_C00447E3();
void sub_C004480C(int a1);
void sub_C00448EB();
int16_t sub_C0044928(int a1);
char sub_C0044BCB(char *a1);
int sub_C0044C0E(int a1);
int sub_C0044C64(int a1);
int sub_C0044CAE(int a1);
int sub_C0044E35(int a1, int a2, int a3, int16_t a4, float a5);
int16_t sub_C0044E7F(int a1, float a2);
int sub_C0044EFD(int a1);
uint32_t sub_C0044F93(int a1);
char sub_C004507F(int a1);
int16_t sub_C00450EC(int a1);
void sub_C0045127(int a1);
uint32_t *sub_C00451BD(int a1);
int sub_C00451E8(char *a1, int a2, float a3);
uint32_t sub_C00452C9(uint16_t *a1, int a2, float a3);
int sub_C004544C(int a1, int a2, int a3, float a4);
int sub_C0045642(int a1, int a2, float a3);
int sub_C0045996(int a1, int a2, int a3, float a4);
int sub_C0045BFA(int a1, int a2, float a3);
uint32_t sub_C0045E45(uint16_t *a1, int a2, float a3);
uint32_t sub_C0045FA3(int16_t *a1, int a2, float a3);
uint32_t sub_C0046B6B(int16_t *a1, int a2, float a3);
void sub_C004705E();
void sub_C0047066();
uint32_t sub_C00470A0();
int sub_C0047151(char a1);
int sub_C0047160();
void nullsub_4();
int sub_C0047177(uint8_t a1, char a2);
void sub_C00471D7();
void sub_C00471DC();
char sub_C00471EA(int64_t a1);
char sub_C00476EC(int a1);
int sub_C0047930(int a1, int a2);
int sub_C004797D(uint8_t a1);
int sub_C0047A14(uint8_t *a1);
int sub_C0047A9F(char a1);
int sub_C0047AB5();
uint8_t *sub_C0047B71();
int sub_C0047C45(uint8_t a1, char a2);
int16_t sub_C0047C63();
int sub_C0047CCA(uint8_t a1, char a2);
int sub_C0047CE3(uint8_t a1, char a2);
int sub_C0047CFD(int a1);
int sub_C0047D39();
void sub_C0047D49();
uint8_t *sub_C0047D55();
int sub_C0047E0C();
int sub_C0047F18();
uint8_t *sub_C0047F57();
int sub_C0048066();
int sub_C00480CB();
int sub_C0048130();
int sub_C0048155();
int sub_C004817A();
int sub_C00481C0();
int sub_C0048247();
uint8_t *sub_C00482A7(uint32_t *a1, uint8_t *a2, uint8_t *a3);
int sub_C0048431();
int sub_C0048442();
uint16_t *sub_C004844F();
uint16_t *sub_C0048474(uint8_t *a1);
int sub_C00484A0(int a1);
int sub_C00484CE(uint8_t a1);
uint8_t *sub_C00484EE(char a1);
int sub_C0048540();
char sub_C0048552(uint8_t a1);
char sub_C00485EB();
int sub_C00487A7(int a1);
int sub_C00487D3(int a1, int a2);
int sub_C00487E5(char a1, char a2, uint8_t a3);
int sub_C004881C(char a1, uint8_t a2);
int sub_C0048850(char a1, uint8_t a2);
int sub_C0048884(char a1, char a2, uint8_t a3);
int sub_C00488BB(char a1, char a2, uint8_t a3);
int sub_C00488F2(char a1, char a2, uint8_t a3);
int sub_C0048929(char a1, char a2, uint8_t a3);
int sub_C0048960(uint8_t *a1, char a2, char a3);
int sub_C00489A4();
int sub_C00489D4();
int sub_C0048A04();
int sub_C0048A34(int16_t a1);
int sub_C0048B11(char a1);
int sub_C0048B44(int a1, int a2);
bool sub_C0048F70(uint8_t a1);
void sub_C0048F8A(char a1, int a2, char a3);
void sub_C0048FD0(char a1, int a2, char a3);
void sub_C0049031(char a1, int a2);
void sub_C00490A5(int a1, int a2);
void sub_C00491CF();
char sub_C00491E4(int a1);
int sub_C0049404(int a1);
int sub_C0049427(int *a1);
int sub_C0049451(char a1, int a2);
int sub_C004950D(int a1);
int sub_C0049530(int *a1);
int sub_C004956C(int *a1);
int sub_C00495D5(int a1);
int sub_C00496B1();
int sub_C00496B6();
void sub_C00496BB();
void sub_C00496C0();
void sub_C00496C5();
int sub_C00496CA();
int sub_C00496D7();
int sub_C00496EE();
int sub_C00496F3();
int sub_C00496F8(int a1, uint8_t a2);
int sub_C0049737(int a1, char a2);
int sub_C0049776();
int sub_C004977B();
int sub_C0049780();
int sub_C0049785(int a1, uint8_t *a2);
int sub_C00497AD();
int sub_C00497B2();
int sub_C00497B7();
int sub_C00497BC(uint8_t *a1);
int sub_C004984C(uint8_t *a1);
int sub_C0049905(uint8_t *a1, char a2);
int sub_C0049991(int a1, int a2);
int sub_C00499A6(int a1, int a2);
int sub_C00499BB(int a1, int a2, char a3);
int sub_C0049A24(uint8_t *a1, uint8_t *a2, char *a3, char a4, char a5);
char sub_C0049BAA(uint8_t *a1);
char sub_C0049BDC(char a1);
char sub_C0049C14(uint8_t *a1);
char sub_C0049C77(uint8_t *a1);
char sub_C0049CDA(uint8_t *a1);
char *sub_C0049DDF(int a1);
char sub_C0049E75(char a1, uint8_t a2, uint8_t a3);
char sub_C0049EE6(char a1, char a2);
int sub_C0049F00(unsigned int a1, int a2);
int sub_C0049F4D(uint8_t *a1);
char sub_C004A032(uint8_t *a1);
char sub_C004A0F2();
char sub_C004A106(char a1);
int sub_C004A11D(char a1);
int sub_C004A161();
uint8_t *sub_C004A166();
int sub_C004A191();
void sub_C004A1A2();
int sub_C004A1B9();
int sub_C004A1CD();
int sub_C004A2A4(int a1);
int sub_C004A474(int a1);
int sub_C004A5AB(char a1);
int sub_C004A5BC();
int sub_C004A5C6(void *self);
void sub_C004A619(int a1, char a2);
void sub_C004A6A3(int a1, int a2);
int16_t sub_C004A91B(int64_t a1);
int sub_C004ACD4();
void sub_C004ACEB();
char sub_C004AD25(uint8_t a1, char a2);
int sub_C004ADFF(uint8_t a1);
void sub_C004AEAC(uint8_t a1, char a2);
void sub_C004AFC9(uint8_t a1, char a2);
char sub_C004B0E0(uint8_t a1);
char sub_C004B13F(uint8_t a1, char a2);
void sub_C004B19F(uint8_t a1, char a2);
void sub_C004B23F(uint8_t a1, char a2);
char sub_C004B2E1(uint8_t a1, char a2);
char sub_C004B34E(uint8_t a1, char a2);
int sub_C004B3BB();
int sub_C004B48D(int a1, int a2);
void sub_C004B563(int a1, int a2, char a3);
int sub_C004B782(int a1, int a2);
unsigned int sub_C004B8C1(uint16_t a1);
int sub_C004BA28(char a1, char a2, uint8_t *a3, uint8_t *a4, uint8_t *a5, uint8_t *a6);
char sub_C004BA59(uint8_t a1, uint8_t a2, uint8_t *a3, uint8_t *a4, uint8_t *a5, uint8_t *a6);
char sub_C004BCF7(int a1, char a2, int a3, int a4, int16_t a5, char a6, char a7);
char sub_C004BDE5(int a1, char a2, int a3, int a4, int16_t a5, char a6, char a7);
unsigned int sub_C004C004(int16_t a1, char a2, int a3, int a4, int16_t a5, char a6);
int16_t sub_C004C0A5(uint8_t a1, uint8_t a2, int a3, int a4, int16_t a5, char a6);
int16_t sub_C004C429(int a1, uint8_t a2);
unsigned int sub_C004C483(uint8_t a1, uint16_t a2, int a3, int a4, char a5);
double sub_C004C4E3(uint8_t a1, uint16_t a2, int a3, int a4, char a5);
int sub_C004C5F0(int a1, int a2, int a3);
int sub_C004C65A(int a1, int a2, int a3);
int sub_C004C676(uint8_t a1);
int sub_C004CA77(char a1);
int sub_C004CA9C(int a1);
int sub_C004CACC(int a1);
int sub_C004CB66(int a1);
int sub_C004CB86(uint8_t a1, char a2);
int sub_C004CBCA(uint8_t a1, uint8_t a2);
int sub_C004CC50(int a1);
char *sub_C004CC91(uint8_t a1);
int sub_C004CCAD(uint8_t a1);
int sub_C004CCE0();
int sub_C004CD73(uint8_t a1);
char sub_C004CDD1(char a1);
int sub_C004CE33();
int sub_C004CE84(int a1);
int sub_C004CEF8();
int sub_C004CF5A(uint8_t a1);
int sub_C004CFE4(char a1);
int sub_C004D0E1(char a1);
uint8_t *sub_C004D141();
int sub_C004D16C(uint8_t a1);
int sub_C004D293(uint8_t a1);
int16_t sub_C004D341(uint8_t a1);
int sub_C004D3CA();
int sub_C004D455();
int sub_C004D4BB();
int sub_C004D51E(uint8_t a1, uint8_t a2);
int sub_C004D5A2();
uint8_t sub_C004D61B(int a1);
uint8_t *sub_C004D671(int a1, int a2);
int sub_C004D6D8(int a1, int a2);
int sub_C004D879(int a1);
char sub_C004D899(uint32_t *a1);
int sub_C004D8AD(uint8_t a1);
char sub_C004DDE6(uint8_t a1, char a2, int a3);
char sub_C004DFA1(uint8_t a1, char a2, int a3);
char sub_C004E168(uint8_t a1, int a2);
char sub_C004E207(uint8_t a1, char a2, int a3);
char sub_C004E2A5(uint8_t a1, char a2, int a3);
char sub_C004E39D(uint8_t a1, char a2, int a3);
char sub_C004E497(uint8_t a1, char a2, int a3);
char sub_C004E542(uint8_t a1, char a2, int a3);
char sub_C004E5ED(uint8_t a1, char a2, int a3);
unsigned int sub_C004E6F9(uint8_t a1, int a2);
int sub_C004E7AC(char a1, uint8_t a2, uint8_t *a3, uint8_t *a4, uint8_t *a5, uint8_t *a6);
int sub_C004E8B1();
char sub_C004E906(uint8_t a1);
uint8_t *sub_C004E92F();
char sub_C004EA35();
char sub_C004EC30();
char sub_C004ED77();
char sub_C004EE28();
int sub_C004EF57(uint8_t a1, int a2);
int sub_C004EF96(uint8_t a1, uint16_t a2);
char sub_C004F096();
char sub_C004F12C();
int sub_C004F175(uint8_t a1, char a2);
uint8_t sub_C004F1AE(uint8_t a1, char a2);
void nullsub_20();
void sub_C004F42F();
char sub_C004F579(uint8_t *a1, int a2);
int sub_C004F60F(int a1, int a2);
uint8_t *sub_C004F621(uint8_t *a1);
char sub_C004F6DD(int a1, uint8_t *a2);
int sub_C004F902();
int sub_C004FA29(char a1, int a2);
uint16_t *sub_C004FB81();
int sub_C004FB92(char a1, ...);
int sub_C004FBA4(uint8_t *a1, uint8_t a2, char a3);
int sub_C004FBE4();
int sub_C004FC14();
int sub_C004FC44(uint8_t a1);
char sub_C004FC6A(char *a1);
void sub_C004FCD6(char a1);
void sub_C004FCFC(char a1);
void sub_C004FD54(char a1);
bool sub_C004FDAF(uint8_t a1);
int sub_C004FE20(uint8_t a1, char a2, int a3);
int sub_C004FEE8(char a1, char a2);
int sub_C004FF53(uint8_t a1, char a2, char a3);
int sub_C0050538(int16_t a1);
int sub_C00505A0(int16_t a1);
int sub_C00505EE(uint8_t a1);
int sub_C0050642(uint8_t a1);
int sub_C0050696(uint8_t a1);
int sub_C00506F0(uint8_t a1);
int sub_C0050732(uint8_t a1);
int sub_C005078C(uint8_t a1);
int sub_C00507CE(uint8_t a1);
int sub_C0050828(uint8_t a1);
int sub_C005086A(uint8_t a1);
int sub_C00508A8(uint8_t a1);
int sub_C00508E9(uint8_t a1);
int sub_C0050927(uint8_t a1);
int sub_C0050965(uint8_t a1);
int sub_C00509A6(uint8_t a1);
int sub_C00509E4(uint8_t a1);
int sub_C0050A3E(uint8_t a1);
int sub_C0050A80(uint8_t a1);
int sub_C0050ABE(uint8_t a1);
int sub_C0050AFC(uint8_t a1, char a2);
int16_t sub_C0050B1D(int a1, uint8_t a2);
uint8_t sub_C0050B59(int a1, uint8_t a2);
int sub_C0050B6D(uint8_t a1);
int sub_C0050BB4(int a1, int a2, uint8_t a3);
int sub_C0050BF8(uint8_t a1, uint8_t a2, uint8_t a3);
char sub_C0050CA9(uint8_t a1, uint8_t a2, uint8_t a3);
char sub_C0050DB5(uint8_t a1, uint8_t a2, uint8_t a3);
char sub_C0050EC3(int a1, uint8_t a2);
int sub_C00510ED(char a1, char a2, char a3);
bool sub_C0051201(uint8_t a1);
bool sub_C005122A(uint8_t a1);
uint8_t sub_C0051257();
uint8_t sub_C005129D(char a1);
char sub_C0051300(char a1);
char sub_C005132E(int a1, uint8_t a2);
char sub_C00513AA(char a1, int a2, char a3);
uint8_t *sub_C005144C(uint8_t a1);
void sub_C0051476(int64_t a1);
BOOL sub_C005164E(char a1);
char sub_C005169C(char a1, int a2, uint8_t a3);
char sub_C00516F5(char a1, char a2, int a3, char a4);
int sub_C0051731(uint8_t a1, int a2);
int sub_C005175C(uint8_t a1, int16_t a2);
int sub_C00517DA(uint8_t a1, int a2);
uint8_t *sub_C0051803(uint8_t a1, char a2);
int sub_C0051877(int64_t a1, ...);
uint8_t *sub_C0051A69(uint8_t a1, char a2);
uint8_t *sub_C0051AB6(uint8_t a1, char a2);
int sub_C0051B03(uint8_t a1, char a2);
int sub_C0051B4F(uint8_t a1, char a2);
int sub_C0051B96(uint8_t a1, char a2);
int sub_C0051BE2(uint8_t a1, char a2);
uint8_t *sub_C0051C29(char a1, char a2);
uint8_t *sub_C0051C52(char a1, int a2);
char sub_C0051CC2(int a1, uint8_t a2);
int sub_C0051DAA(uint8_t a1, int a2);
uint8_t *sub_C0051DD3(uint8_t a1, char a2);
int sub_C0051E4D(uint8_t a1, int a2);
int sub_C0051E75(uint8_t a1, char a2);
int sub_C0051EB3(uint8_t a1, int a2);
int sub_C0051EDB(uint8_t a1, char a2);
int sub_C0051F19(uint8_t a1, int a2);
uint8_t *sub_C0051F41(uint8_t a1, char a2);
int sub_C0051FBD(uint8_t a1, char a2);
uint8_t *sub_C0051FE5(uint8_t a1, char a2);
int sub_C005202D(uint8_t a1, char a2);
uint8_t *sub_C0052055(uint8_t a1, uint8_t a2);
int sub_C00520D4(uint8_t a1, char a2);
int sub_C00520FC(uint8_t a1, char a2);
int sub_C005214D(uint8_t a1, char a2);
char sub_C0052171(char a1, uint8_t a2);
char sub_C0052259(int a1);
int sub_C00522AE(char a1);
int sub_C00522FF(uint8_t a1);
int64_t sub_C00523D2(uint8_t a1);
uint8_t *sub_C0052486(uint8_t a1, char a2);
int sub_C00524F0();
char sub_C005255C(char a1);
char sub_C005259F(uint8_t a1, char a2, int a3);
char sub_C005268D(uint8_t a1, uint8_t a2, int a3);
int sub_C00526DC(int a1, char a2, char a3);
int sub_C005276F(int a1, char a2, char a3);
uint8_t *sub_C00527F3(char a1);
uint8_t *sub_C0052A34(char a1, char a2);
uint8_t *sub_C0052A64(char a1, char a2);
uint8_t *sub_C0052A94(char a1, char a2);
int sub_C0052B1F(uint8_t a1);
int sub_C0052B8A(uint8_t a1);
int sub_C0052CCB(uint8_t a1);
int sub_C0052E97(uint8_t a1);
int sub_C0053063();
int sub_C0053080(uint8_t a1);
char sub_C00531F6();
int sub_C005327B();
int sub_C00532D5();
double sub_C0053314();
char sub_C005334D(int a1);
int sub_C00533B4(char a1);
int sub_C0053577();
int sub_C0053964();
int sub_C0053BE7(
        char a1,
        uint8_t a2,
        uint8_t a3,
        uint8_t a4,
        int16_t *a5,
        uint8_t *a6,
        char a7);
char sub_C0053D21(uint8_t a1, uint8_t a2, uint8_t a3);
int sub_C0053D99(uint8_t a1, uint8_t a2);
int sub_C0053E07(char a1, uint16_t a2, int16_t *a3, int16_t *a4);
int sub_C0053FAC(int a1, uint8_t a2, int16_t a3);
int sub_C0054037(int a1, uint8_t a2, uint8_t a3);
int sub_C005408E(uint8_t a1);
int sub_C00540B8(uint8_t a1);
int sub_C00540EA(char a1);
int sub_C00540FC(char a1);
int sub_C0054110(uint8_t a1);
int sub_C0054125(int16_t a1);
int sub_C0054147(uint16_t *a1);
int sub_C005417B();
int sub_C0054205(int a1);
int sub_C0054277();
int sub_C0054293();
int sub_C00542F4();
int sub_C0054305(char a1);
int sub_C00543C4(char a1);
int sub_C0054497(uint8_t a1);
int sub_C00544C0(uint8_t a1);
int sub_C00544EA(uint8_t a1);
int sub_C0054527(uint8_t a1);
unsigned int sub_C0054564(uint8_t a1);
int sub_C00545A3(uint8_t a1);
int sub_C00545E0(char a1);
int sub_C005461C(uint8_t a1);
int sub_C005467B(uint8_t a1);
int sub_C00546B5(uint8_t a1);
int sub_C00546DB(char a1);
int sub_C0054720();
int sub_C0054723();
int sub_C0054730();
int sub_C0054738();
int sub_C0054740();
int sub_C0054744();
int sub_C0054758(int a1);
int sub_C0054801();
int sub_C0054811(char *a1);
void sub_C00548B2();
void nullsub_21();
int sub_C00548C9();
int sub_C0054BDE(uint16_t *a1, unsigned int a2);
/* manual body */
#include <float.h>
/* ---- Manual ports: arena, heap, MMX kernels, VxD-independent glue ---- */
typedef struct Mmx64 { int16_t w[4]; } Mmx64;
typedef struct MmxState { Mmx64 r[8]; } MmxState;
static inline void* Mx(uint32_t addr){ return sg_host_ptr(addr); }
static inline uint32_t ld32m(uint32_t addr){ uint32_t v; memcpy(&v,Mx(addr),4); return v; }
static inline void st32m(uint32_t addr,uint32_t v){ memcpy(Mx(addr),&v,4); }
static inline int16_t ld16m(uint32_t addr){ int16_t v; memcpy(&v,Mx(addr),2); return v; }
static inline void st16m(uint32_t addr,int16_t v){ memcpy(Mx(addr),&v,2); }
static inline float ldfm(uint32_t addr){ float v; memcpy(&v,Mx(addr),4); return v; }
static inline void stfm(uint32_t addr,float v){ memcpy(Mx(addr),&v,4); }
static inline Mmx64 load64(uint32_t addr){ Mmx64 r; memcpy(r.w,Mx(addr),8); return r; }
static inline Mmx64 load64_img(uint32_t off){ Mmx64 r; memcpy(r.w,g_arena+off,8); return r; }
static inline void store64(uint32_t addr,const Mmx64 v){ memcpy(Mx(addr),v.w,8); }
static inline uint64_t pack64(const Mmx64 v){ uint64_t q; memcpy(&q,v.w,8); return q; }
static inline Mmx64 unpack64(uint64_t q){ Mmx64 v; memcpy(v.w,&q,8); return v; }
static inline Mmx64 mmx_setw(int16_t v){ Mmx64 r; r.w[0]=r.w[1]=r.w[2]=r.w[3]=v; return r; }
static inline Mmx64 psrlw(Mmx64 a,int n){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)(uint16_t)((uint16_t)a.w[i]>>n); return r; }
static inline Mmx64 psllw(Mmx64 a,int n){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)(uint16_t)((uint16_t)a.w[i]<<n); return r; }
static inline Mmx64 psraw(Mmx64 a,int n){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)(a.w[i]>>n); return r; }
static inline Mmx64 paddw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)(uint16_t)((uint16_t)a.w[i]+(uint16_t)b.w[i]); return r; }
static inline Mmx64 paddsw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i){ int v=(int)a.w[i]+(int)b.w[i]; if(v>32767)v=32767; if(v<-32768)v=-32768; r.w[i]=(int16_t)v;} return r; }
static inline Mmx64 paddusw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i){ unsigned v=(unsigned)(uint16_t)a.w[i]+(unsigned)(uint16_t)b.w[i]; if(v>65535)v=65535; r.w[i]=(int16_t)(uint16_t)v;} return r; }
static inline Mmx64 psubsw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i){ int v=(int)a.w[i]-(int)b.w[i]; if(v>32767)v=32767; if(v<-32768)v=-32768; r.w[i]=(int16_t)v;} return r; }
static inline Mmx64 pmulhw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)(((int32_t)a.w[i]*(int32_t)b.w[i])>>16); return r; }
static inline Mmx64 pmullw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)((int32_t)a.w[i]*(int32_t)b.w[i]); return r; }
static inline Mmx64 pand(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)((uint16_t)a.w[i]&(uint16_t)b.w[i]); return r; }
static inline Mmx64 por(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)((uint16_t)a.w[i]|(uint16_t)b.w[i]); return r; }
static inline Mmx64 pxor(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(int16_t)((uint16_t)a.w[i]^(uint16_t)b.w[i]); return r; }
static inline Mmx64 pcmpeqw(Mmx64 a,Mmx64 b){ Mmx64 r; int i; for(i=0;i<4;++i) r.w[i]=(a.w[i]==b.w[i])?(int16_t)-1:0; return r; }

static uint32_t g_heap_cursor = 0x00800000u;
uint64_t sg_rdtsc(void){ static uint64_t c=0; return ++c; }
void sg_nullsub(void){}
int sub_C00002B2(); int sub_C00002BA(){return 1;} int sub_C00002C2(){return 1;}
void sub_C00002CA(){} int sub_C00002D0(){return 1;} int sub_C00002D8(){return 1;}
int sub_C00002B2(){return 1;}
uint32_t sub_C0042B77(){ return (uint32_t)(uintptr_t)aCopyrightC1997; }
int sub_C0042B87(void){ return 1; }
int sub_C0042BA3(){ return 0; } int sub_C0042BAA(){ return 0; } int sub_C0042DBA(){ return 0; }
int sub_C0042DD2(){ return 0; } int sub_C0042DD9(){ return 0; } int sub_C004714A(){ return 0; }
int16_t sub_C00432DF(void){ return 0; }
void sub_C00432FD(int16_t a1){(void)a1;}
static int sg_fpu_depth = 0;
static unsigned int sg_fpu_saved = 0;
uint32_t sub_C0044573(int a1){
    if (a1 != 0) {
        if (++sg_fpu_depth <= 1) {
            sg_fpu_saved = _controlfp(0, 0);
            _controlfp(_PC_24, _MCW_PC);
            _controlfp(_RC_CHOP, _MCW_RC);
        }
    } else {
        if (--sg_fpu_depth <= 0) {
            _controlfp(sg_fpu_saved, _MCW_PC | _MCW_RC);
        }
    }
    return 0;
}

uint32_t INIT__HeapAllocate(int size){ return sg_heap_alloc((uint32_t)size); }
uint32_t _INIT__HeapAllocate(int size){ return sg_heap_alloc((uint32_t)size); }
int INIT__HeapFree(uint32_t p,int f){(void)p;(void)f;return 1;}
int INIT__HeapFree_0(uint32_t p,int f){(void)p;(void)f;return 1;}
int _INIT__HeapFree(uint32_t p,int f){(void)p;(void)f;return 1;}

void sg_set_arena(uint8_t* p){
    g_arena = p;
    sg_guest_base = (uint32_t)(uintptr_t)p;
    g_heap_cursor = 0x00800000u;
}
uint32_t sg_heap_alloc(uint32_t size){
    if (size == 0) size = 1;
    g_heap_cursor = (g_heap_cursor + 15u) & ~15u;
    if (g_heap_cursor + size + 16u > 0x02000000u) return 0;
    uint32_t addr = (uint32_t)(uintptr_t)(g_arena + g_heap_cursor);
    memset(g_arena + g_heap_cursor, 0, size);
    g_heap_cursor += size + 16u;
    return addr;
}
void sub_C00463ED(uint32_t a5, struct MmxState* mm) {
    uint32_t render = (uint32_t)(uintptr_t)sub_C0044642((int)a5);
    int16_t ax = (int16_t)(int)(ldfm(a5 + 0x4F) * flt_C00000E4);
    qword_C0022664 = pack64(mmx_setw(ax));
    int16_t ax2;
    if (ldfm(a5 + 0x4B) == flt_C0000090) ax2 = (int16_t)0x7FFF;
    else ax2 = (int16_t)(int)(ldfm(a5 + 0x4B) * flt_C00000E4);
    qword_C002266C = pack64(mmx_setw(ax2));
    for (int i = 0; i < 5; ++i) mm->r[i] = load64(render + (uint32_t)(8 * i));
}
int sub_C00466A1(uint32_t a5, struct MmxState* mm) {
    uint32_t render = (uint32_t)(uintptr_t)sub_C0044642((int)a5);
    for (int i = 0; i < 5; ++i) store64(render + (uint32_t)(8 * i), mm->r[i]);
    int result = (int)(uint16_t)qword_C002266C;
    float v = (float)result * flt_C00000B0;
    stfm(a5 + 0x24F, v); stfm(a5 + 0x1A3, v); stfm(a5 + 0xF7, v); stfm(a5 + 0x4B, v);
    return result;
}
void sub_C0046871(uint32_t a5, struct MmxState* mm) {
    uint32_t render = (uint32_t)(uintptr_t)sub_C0044642((int)a5);
    int16_t ax = (int16_t)(int)(ldfm(a5 + 0x9A) * flt_C00000E4);
    qword_C002267C = pack64(mmx_setw(ax));
    int16_t ax2;
    float f = ldfm(a5 + 0x9E);
    if (f == flt_C0000090) ax2 = (int16_t)0x7FFF;
    else ax2 = (int16_t)(int)(f * flt_C00000E4);
    qword_C0022674 = pack64(mmx_setw(ax2));
    st16m(render + 0x80, (int16_t)(int)(ldfm(a5 + 0x79) * flt_C00000B8));
    st16m(render + 0x82, (int16_t)(int)(ldfm(a5 + 0x125) * flt_C00000B8));
    st16m(render + 0x84, (int16_t)(int)(ldfm(a5 + 0x1D1) * flt_C00000B8));
    st16m(render + 0x86, (int16_t)(int)(ldfm(a5 + 0x27D) * flt_C00000B8));
    for (int i = 0; i < 4; ++i) mm->r[i] = load64(render + 0x58 + (uint32_t)(8 * i));
}
int sub_C0046B15(uint32_t a5, struct MmxState* mm) {
    uint32_t render = (uint32_t)(uintptr_t)sub_C0044642((int)a5);
    for (int i = 0; i < 4; ++i) store64(render + 0x58 + (uint32_t)(8 * i), mm->r[i]);
    int result = (int)(uint16_t)qword_C0022674;
    float v = (float)result * flt_C00000B0;
    stfm(a5 + 0x2A2, v); stfm(a5 + 0x1F6, v); stfm(a5 + 0x14A, v); stfm(a5 + 0x9E, v);
    return result;
}
static int16_t sg_table_pick(uint32_t lane, uint32_t ptr_off, uint16_t index) {
    uint32_t tbl = ld32m(lane + ptr_off);
    return (int16_t)(uint16_t)ld32m(tbl + 4u * (uint32_t)index);
}
int sub_C0046488(uint32_t a5, struct MmxState* mm) {
    uint32_t render = (uint32_t)(uintptr_t)sub_C0044642((int)a5);
    uint32_t lanes[4] = {a5, a5 + 0xACu, a5 + 0x158u, a5 + 0x204u};
    Mmx64 mm0 = mm->r[0], mm1 = mm->r[1], mm2 = mm->r[2], mm3 = mm->r[3], mm4 = mm->r[4];
    Mmx64 v30 = psrlw(mm0, 6), v28, v18, mm5, mm6;
    int i;
    for (i = 0; i < 4; ++i) v28.w[i] = sg_table_pick(lanes[i], 0x27, (uint16_t)v30.w[i]);
    Mmx64 v20 = psrlw(mm2, 6);
    for (i = 0; i < 4; ++i) v18.w[i] = sg_table_pick(lanes[i], 0x23, (uint16_t)v20.w[i]);
    mm5 = pmulhw(v28, v18);
    v30 = psrlw(mm1, 6);
    for (i = 0; i < 4; ++i) v28.w[i] = sg_table_pick(lanes[i], 0x27, (uint16_t)v30.w[i]);
    v20 = psrlw(mm3, 6);
    for (i = 0; i < 4; ++i) v18.w[i] = sg_table_pick(lanes[i], 0x23, (uint16_t)v20.w[i]);
    mm6 = pmulhw(v18, v28);
    mm5 = paddsw(mm5, mm6);
    mm5 = pmulhw(mm5, load64(render + 0x28));
    mm2 = paddw(mm2, load64(render + 0x30));
    mm0 = paddusw(mm0, load64(render + 0x38));
    Mmx64 q68 = unpack64(qword_C0000068), q70 = unpack64(qword_C0000070);
    mm6 = paddusw(mm4, load64(render + 0x40));
    mm6 = pxor(pcmpeqw(mm6, q68), q68);
    mm0 = pand(mm0, mm6);
    mm2 = pand(mm2, mm6);
    mm3 = paddw(mm3, load64(render + 0x30));
    mm1 = paddusw(mm1, load64(render + 0x38));
    mm6 = pxor(mm4, q70);
    mm6 = paddusw(mm6, load64(render + 0x40));
    mm6 = pxor(pcmpeqw(mm6, q68), q68);
    mm1 = pand(mm1, mm6);
    mm3 = pand(mm3, mm6);
    mm4 = paddw(mm4, load64(render + 0x40));
    int idx = (int)((uint16_t)qword_C002266C >> 6);
    mm6 = load64_img(0x102EB4u + 8u * (uint32_t)idx);
    mm5 = pmulhw(mm5, mm6);
    mm5 = psllw(mm5, 3);
    qword_C0022454 = pack64(mm5);
    mm6 = paddsw(unpack64(qword_C002266C), unpack64(qword_C0022664));
    qword_C002266C = pack64(mm6);
    mm->r[0]=mm0; mm->r[1]=mm1; mm->r[2]=mm2; mm->r[3]=mm3; mm->r[4]=mm4;
    return idx;
}
int sub_C0046993(uint32_t a5, struct MmxState* mm) {
    uint32_t render = (uint32_t)(uintptr_t)sub_C0044642((int)a5);
    uint32_t lanes[4] = {a5, a5 + 0xACu, a5 + 0x158u, a5 + 0x204u};
    uint32_t v = ld32m(a5 + 0x7D);
    v = v * dword_C000005C + dword_C0000060;
    st32m(a5 + 0x7D, v);
    Mmx64 v30 = mmx_setw((int16_t)(uint16_t)v);
    Mmx64 mm0 = mm->r[0], mm1 = mm->r[1], mm2 = mm->r[2], mm3 = mm->r[3];
    Mmx64 mm7 = v30, old_mm1 = mm1, a98, mm5, mm6, mm4, v18;
    int i;
    mm1 = mm0;
    mm7 = psubsw(mm7, mm1);
    mm7 = pmulhw(mm7, load64(render + 0x88));
    mm7 = paddsw(mm7, mm1);
    mm0 = mm7;
    mm7 = paddsw(old_mm1, load64(render + 0x90));
    mm7 = paddw(mm7, unpack64(qword_C0000070));
    mm7 = psrlw(mm7, 1);
    a98 = load64(render + 0x98);
    mm5 = mm2; mm6 = mm2;
    mm5 = psubsw(mm5, a98); mm5 = psubsw(mm5, a98); mm5 = psraw(mm5, 1);
    mm6 = paddsw(mm6, a98); mm6 = paddsw(mm6, a98); mm6 = psraw(mm6, 1);
    mm6 = psubsw(mm6, mm5);
    mm4 = mm6;
    mm6 = pmulhw(mm6, mm7);
    mm4 = pmullw(mm4, mm7);
    mm6 = psllw(mm6, 1);
    mm4 = psrlw(mm4, 0xF);
    mm6 = por(mm6, mm4);
    mm6 = paddsw(mm6, mm5);
    mm6 = psllw(mm6, 1);
    mm2 = mm6;
    mm2 = pand(mm2, load64(render + 0xB0));
    mm2 = por(mm2, load64(render + 0xB8));
    mm6 = psrlw(mm3, 6);
    for (i = 0; i < 4; ++i) {
        uint32_t tbl = ld32m(lanes[i] + 0x71);
        v18.w[i] = (int16_t)(uint16_t)ld32m(tbl + 4u * (uint32_t)(uint16_t)mm6.w[i]);
    }
    mm6 = pmulhw(v18, mm2);
    mm3 = paddw(mm3, load64(render + 0x80));
    mm6 = pmulhw(mm6, load64(render + 0x78));
    mm4 = paddsw(unpack64(qword_C0022674), unpack64(qword_C002267C));
    qword_C0022674 = pack64(mm4);
    int idx = (int)((uint16_t)qword_C0022674 >> 6);
    mm7 = load64_img(0x102EB4u + 8u * (uint32_t)idx);
    mm6 = pmulhw(mm6, mm7);
    mm6 = psllw(mm6, 3);
    qword_C0022454 = pack64(mm6);
    mm->r[0]=mm0; mm->r[1]=mm1; mm->r[2]=mm2; mm->r[3]=mm3;
    return idx;
}
int sub_C0046E1A(uint32_t a6, uint32_t a7, int a8, float a9) {
    int v10 = sub_C0044642((int)a7);
    int result = sub_C0045642((int)a6, (int)a7, a9);
    if (result != 0) return result;
    uint16_t* v12 = (uint16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx((uint32_t)v10 + 40u)));
    float* v13 = (float*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a7 + 71u)));
    for (int i = 4; i != 0; --i) {
        if (*v13 != *(v13 - 1)) {
            if (*v13 >= (double)*(v13 - 1)) {
                double v16 = (double)flt_C0022470 * *v13;
                *v13 = (float)v16;
                if (v16 < *(v13 - 1)) *v13 = *(v13 - 1);
            } else {
                double v15 = (double)flt_C0022474 * *v13;
                *v13 = (float)v15;
                if (v15 > *(v13 - 1)) *v13 = *(v13 - 1);
            }
            float v19 = *v13 * flt_C0000078;
            *v12 = (uint16_t)(int)v19;
        }
        v13 += 43; ++v12;
    }
    int* v17 = (int*)(uintptr_t)sg_host_ptr((uintptr_t)(A(0x121294u)));
    struct MmxState mm; memset(&mm,0,sizeof(mm));
    sub_C00463ED(a7, &mm);
    for (int j = a8; j != 0; --j) {
        sub_C0046488(a7, &mm);
        uint64_t q = qword_C0022454;
        int s = 0;
        uint8_t* slot = (uint8_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a7)));
        if (slot[83]) s += (int16_t)(q & 0xFFFF);
        if (slot[255]) s += (int16_t)((q >> 16) & 0xFFFF);
        if (slot[427]) s += (int16_t)((q >> 32) & 0xFFFF);
        if (slot[599]) s += (int16_t)((q >> 48) & 0xFFFF);
        *v17++ += s;
    }
    return sub_C00466A1(a7, &mm);
}
int sub_C0046F39(uint32_t a5, uint32_t a6, int a7, float a8) {
    int v9 = sub_C0044642((int)a6);
    int result = sub_C0045BFA((int)a5, (int)a6, a8);
    if (result != 0) return result;
    uint16_t* v11 = (uint16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx((uint32_t)v9 + 120u)));
    float* v12 = (float*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a6 + 149u)));
    for (int i = 4; i != 0; --i) {
        if (*v12 != *(v12 - 1)) {
            if (*v12 >= (double)*(v12 - 1)) {
                double v15 = (double)flt_C0022470 * *v12;
                *v12 = (float)v15;
                if (v15 < *(v12 - 1)) *v12 = *(v12 - 1);
            } else {
                double v14 = (double)flt_C0022474 * *v12;
                *v12 = (float)v14;
                if (v14 > *(v12 - 1)) *v12 = *(v12 - 1);
            }
            float v18 = *v12 * flt_C0000078;
            *v11 = (uint16_t)(int)v18;
        }
        v12 += 43; ++v11;
    }
    int* v16 = (int*)(uintptr_t)sg_host_ptr((uintptr_t)(A(0x121294u)));
    struct MmxState mm; memset(&mm,0,sizeof(mm));
    sub_C0046871(a6, &mm);
    for (int j = a7; j != 0; --j) {
        sub_C0046993(a6, &mm);
        uint64_t q = qword_C0022454;
        int s = 0;
        uint8_t* slot = (uint8_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a6)));
        if (slot[163]) s += (int16_t)(q & 0xFFFF);
        if (slot[335]) s += (int16_t)((q >> 16) & 0xFFFF);
        if (slot[507]) s += (int16_t)((q >> 32) & 0xFFFF);
        if (slot[679]) s += (int16_t)((q >> 48) & 0xFFFF);
        *v16++ += s;
    }
    return sub_C0046B15(a6, &mm);
}
int sub_C0046279(int a1, uint32_t a2, int a3, float a4) {
    int v21 = (int)(int16_t)(((int32_t)(a2 - dword_C00220C8 - 24u) / 172) % 9);
    int v5 = sub_C0044642((int)a2);
    int result = sub_C0045642(a1, (int)a2, a4);
    if (result != 0) return result;
    uint16_t* v7 = (uint16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx((uint32_t)v5 + 40u)));
    float* v8 = (float*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a2 + 71u)));
    for (int i = 4; i != 0; --i) {
        if (*v8 != *(v8 - 1)) {
            if (*v8 >= (double)*(v8 - 1)) {
                double v11 = (double)flt_C0022470 * *v8;
                *v8 = (float)v11;
                if (v11 < *(v8 - 1)) *v8 = *(v8 - 1);
            } else {
                double v10 = (double)flt_C0022474 * *v8;
                *v8 = (float)v10;
                if (v10 > *(v8 - 1)) *v8 = *(v8 - 1);
            }
            float v22 = *v8 * flt_C0000078;
            *v7 = (uint16_t)(int)v22;
        }
        v8 += 43; ++v7;
    }
    int* v12 = (int*)(uintptr_t)sg_host_ptr((uintptr_t)(A(0x121294u)));
    struct MmxState mm; memset(&mm,0,sizeof(mm));
    sub_C00463ED(a2, &mm);
    uint8_t* slot = (uint8_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a2)));
    for (int j = a3; j != 0; --j) {
        sub_C0046488(a2, &mm);
        uint64_t q = qword_C0022454;
        int v13 = (slot[83] && (&byte_C00220A4)[v21]) ? (int16_t)(q & 0xFFFF) : 0;
        int v14 = (slot[255] && (&byte_C00220A5)[v21]) ? (int16_t)((q >> 16) & 0xFFFF) : 0;
        int v15 = v14 + (*v12 + v13);
        int v17 = (slot[427] && (&byte_C00220A6)[v21]) ? (int16_t)((q >> 32) & 0xFFFF) : 0;
        int v18 = v17 + v15;
        int v19 = (slot[599] && (&byte_C00220A7)[v21]) ? (int16_t)((q >> 48) & 0xFFFF) : 0;
        *v12++ = v19 + v18;
    }
    return sub_C00466A1(a2, &mm);
}
int sub_C00466F7(int a1, uint32_t a2, int a3, float a4) {
    int v21 = (int)(int16_t)(((int32_t)(a2 - dword_C00220C8 - 24u) / 172) % 9);
    int v5 = sub_C0044642((int)a2);
    int result = sub_C0045BFA(a1, (int)a2, a4);
    if (result != 0) return result;
    uint16_t* v7 = (uint16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx((uint32_t)v5 + 120u)));
    float* v8 = (float*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a2 + 149u)));
    for (int i = 4; i != 0; --i) {
        if (*v8 != *(v8 - 1)) {
            if (*v8 >= (double)*(v8 - 1)) {
                double v11 = (double)flt_C0022470 * *v8;
                *v8 = (float)v11;
                if (v11 < *(v8 - 1)) *v8 = *(v8 - 1);
            } else {
                double v10 = (double)flt_C0022474 * *v8;
                *v8 = (float)v10;
                if (v10 > *(v8 - 1)) *v8 = *(v8 - 1);
            }
            float v22 = *v8 * flt_C0000078;
            *v7 = (uint16_t)(int)v22;
        }
        v8 += 43; ++v7;
    }
    int* v12 = (int*)(uintptr_t)sg_host_ptr((uintptr_t)(A(0x121294u)));
    struct MmxState mm; memset(&mm,0,sizeof(mm));
    sub_C0046871(a2, &mm);
    uint8_t* slot = (uint8_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a2)));
    for (int j = a3; j != 0; --j) {
        sub_C0046993(a2, &mm);
        uint64_t q = qword_C0022454;
        int v13 = (slot[163] && (&byte_C00220B4)[v21]) ? (int16_t)(q & 0xFFFF) : 0;
        int v14 = (slot[335] && (&byte_C00220B5)[v21]) ? (int16_t)((q >> 16) & 0xFFFF) : 0;
        int v15 = v14 + (*v12 + v13);
        int v17 = (slot[507] && (&byte_C00220B6)[v21]) ? (int16_t)((q >> 32) & 0xFFFF) : 0;
        int v18 = v17 + v15;
        int v19 = (slot[679] && (&byte_C00220B7)[v21]) ? (int16_t)((q >> 48) & 0xFFFF) : 0;
        *v12++ = v19 + v18;
    }
    return sub_C0046B15(a2, &mm);
}
int sub_C0043197(void) {
    int a1 = (uint8_t)sub_C0043363();
    int v1 = (uint8_t)sub_C0043363();
    int result = (a1 << 8) + v1;
    if ((int16_t)result > 0) {
        for (int i = (int16_t)result; i != 0; --i) {
            uint8_t v4 = (uint8_t)sub_C0043363();
            result = sub_C0043B06(v4);
        }
    }
    return result;
}
int sub_C00470F9(int a1, uint32_t a2) {
    if (a1 == 0) return 5;
    if (ld32m((uint32_t)a1 + 4) == 0) return 1;
    sub_C00470A0();
    uint32_t* req = (uint32_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(a2)));
    req[4] = 0;
    if (dword_C00220C0 != 0 || dword_C00220C4 != 0) {
        sub_C0054BDE((uint16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(Mx(req[3]))), req[1]);
        req[4] = 1;
    }
    return 0;
}

/* ---- Remaining manual ports: VxD glue, SysEx responses, oscillator update ---- */
int _INIT__HeapFree_0(uint32_t p, int flags){ return INIT__HeapFree_0(p, flags); }
int Control_0(int a1, int a2, int a3) { return ControlDispatcher(a1, a3, a2, 0); }
int V86_0(void) { return 0; }
int PM_0(int a1, int a2) { return sub_C0000210(a1, a2); }
int sub_C0000210(int a1, int a2) { (void)a1; return sub_C00429B8((uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(uint32_t)a2))); }
int sub_C00429B8(uint16_t *a1) {
    int result = sub_C00429F8(a1[14], (a1[12] << 16) | a1[8], a1[10] | (a1[2] << 16));
    a1[10] = (uint16_t)((uint32_t)result >> 16);
    a1[14] = (uint16_t)result;
    return result;
}

int sub_C0048B63(int a1_unused, int a2) {
    int a1 = 0; int result; int v3, v4, v5, v7, v8, v13, i; char v6, v9, v12;
    int v10;
    (void)a1_unused;
    HIBYTE(v10) = a2; BYTE1(v10) = BYTE2(a2); BYTE2(v10) = BYTE1(a2); LOBYTE(v10) = HIBYTE(a2);
    result = dword_C00228B4 & v10;
    LOBYTE(a1) = 0;
    if ( (dword_C00228B4 & v10) == dword_C00228A8 ) goto LABEL_4;
    while (1) {
        LOBYTE(a1) = a1 + 1;
        result = 16 * (uint8_t)a1;
        v3 = *(int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C00228A8 ))+ result)));
        if (v3 == -1) break;
        result = v10 & (&dword_C00228B4)[4 * (uint8_t)a1];
        if (result == v3) goto LABEL_4;
    }
    return result;
LABEL_4:
    if (BYTE2(a2) < 0x20u) {
        sub_C0049031(240, dword_C0022998);
        sub_C0048F8A(67, dword_C0022998, 0);
        sub_C0048FD0(0, dword_C0022998, 0);
        sub_C0048F8A(76, dword_C0022998, 0);
        v4 = 4 * (uint8_t)a1;
        LOWORD(a1) = LOWORD((&dword_C00228AC)[v4]) - LOWORD(dword_C00228A8);
        v5 = a1 + 1;
        sub_C0048F8A((v5 >> 7) & 0x7F, dword_C0022998, 0);
        sub_C0048F8A(v5 & 0x7F, dword_C0022998, 0);
        sub_C0048F8A(SBYTE1(a2), dword_C0022998, 0);
        sub_C0048F8A(SBYTE2(a2), dword_C0022998, 0);
        sub_C0048F8A(SHIBYTE(a2), dword_C0022998, 0);
        v6 = HIBYTE(a2) + BYTE2(a2) + BYTE1(a2) + ((v5 >> 7) & 0x7F) + (v5 & 0x7F);
        v12 = v6;
        if ((uint16_t)v5 != 0) {
            v7 = (uint16_t)v5;
            v8 = (uint16_t)v5 * BYTE2(a2);
            v13 = 0;
            for (i = v7; i != 0; --i) {
                v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + v13 + (&dword_C00228B0)[v4])));
                sub_C0048F8A((uint8_t)v9, dword_C0022998, 0);
                v12 += v9;
                ++v13;
            }
            v6 = v12;
        }
        sub_C0048F8A((uint8_t)(-v6) & 0x7F, dword_C0022998, 0);
        sub_C0048F8A(247, dword_C0022998, 0); return 0;
    }
    return result;
}

int sub_C0048D14(int a1_unused, int a2) {
    int a1 = 0; int result; int v3, v4, v5, v6, v8, v9, v10, i, v12, v13, v14; char v7, v15, v16;
    (void)a1_unused;
    HIBYTE(v12) = a2; BYTE1(v12) = BYTE2(a2); BYTE2(v12) = BYTE1(a2); LOBYTE(v12) = HIBYTE(a2);
    result = dword_C0022944 & v12;
    LOBYTE(a1) = 0;
    if ( (dword_C0022944 & v12) == dword_C0022938 ) goto LABEL_4;
    while (1) {
        LOBYTE(a1) = a1 + 1;
        result = 16 * (uint8_t)a1;
        v3 = *(int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C0022938 ))+ result)));
        if (v3 == -1) break;
        result = v12 & (&dword_C0022944)[4 * (uint8_t)a1];
        if (result == v3) goto LABEL_4;
    }
    return result;
LABEL_4:
    if (BYTE2(a2) < 0x20u) {
        sub_C0049031(240, dword_C0022998);
        sub_C0048F8A(67, dword_C0022998, 0);
        sub_C0048FD0(0, dword_C0022998, 0);
        sub_C0048F8A(93, dword_C0022998, 0);
        v4 = 16 * (uint8_t)a1;
        LOWORD(a1) = word_C002293C[v4 / 2] - LOWORD(dword_C0022938);
        v5 = a1 + 1;
        sub_C0048F8A((v5 >> 7) & 0x7F, dword_C0022998, 0);
        sub_C0048F8A(v5 & 0x7F, dword_C0022998, 0);
        sub_C0048F8A(SBYTE1(a2), dword_C0022998, 0);
        sub_C0048F8A(SBYTE2(a2), dword_C0022998, 0);
        sub_C0048F8A(SHIBYTE(a2), dword_C0022998, 0);
        v15 = HIBYTE(a2) + BYTE2(a2) + BYTE1(a2) + ((v5 >> 7) & 0x7F) + (v5 & 0x7F);
        if (BYTE1(a2) == 80) {
            if ((uint16_t)v5 != 0) {
                v6 = BYTE2(a2) << 7;
                v13 = 0; v10 = (uint16_t)v5;
                while (1) {
                    v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + v13 + (&dword_C0022940)[v4 / 4])));
                    sub_C0048F8A((uint8_t)v7, dword_C0022998, 0);
                    v15 += v7; ++v13;
                    if (--v10 == 0) break;
                    v6 = BYTE2(a2) << 7;
                }
            }
        } else if ((uint16_t)v5 != 0) {
            v8 = (uint16_t)v5;
            v9 = (uint16_t)v5 * BYTE2(a2);
            v14 = 0;
            for (i = v8; i != 0; --i) {
                v16 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + v14 + (&dword_C0022940)[v4 / 4])));
                sub_C0048F8A((uint8_t)v16, dword_C0022998, 0);
                v15 += v16; ++v14;
            }
        }
        sub_C0048F8A((uint8_t)(-v15) & 0x7F, dword_C0022998, 0);
        sub_C0048F8A(247, dword_C0022998, 0); return 0;
    }
    return result;
}

int sub_C0048F1C(int a2, int a3) {
    int result = sub_C0048F70(32);
    if ((uint8_t)result == 1) {
        switch ((uint8_t)a2) {
            case 4u: LOBYTE(a2) = 93; break;
            case 5u: LOBYTE(a2) = 76; break;
            case 6u: return sub_C0048D14(0, a2);
            default:
                result = (uint8_t)a2 - 7;
                if ((uint8_t)a2 == 7) return sub_C0048B63(0, a2);
                return result;
        }
        sub_C00490A5(a2, a3); return 0;
    }
    return result;
}

char sub_C004BAB3(uint8_t a2, char a3, int a4, int a5, int16_t a6, char a7, char a8) {
    int a1 = 0; int v8, v12, v13, v14, v15, v16, v18, i; char result; uint8_t v20;
    int16_t *v9; uint32_t *v10; int16_t v11;
    v8 = dword_C003DCC8 + 65 * a2;
    v18 = dword_C00266FC + 110 * a2;
    v9 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(dword_C003DCC0 + 102)));
    v20 = 1;
    v10 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(dword_C003DCC0 + 130)));
    for (i = dword_C003DCC0 + 102; ; v9 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)i))) {
        LOWORD(a1) = *(v9 - 49);
        v11 = *v9;
        if (a8 == 1 && v11 == 127) v12 = 127;
        else if (a7 == 2) {
            v13 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v10 ))- 98)));
            int idx = (uint8_t)((uint16_t)(v13 + ((unsigned)((*v10 - v13) * sub_C004C483(a3,a6,a4,a5,2)) >> 16)) >> 8);
            v12 = ((int *)(uintptr_t)sg_host_ptr((uintptr_t)(A(0x13d508u))))[idx] / 256;
        } else {
            v12 = a1 + ((unsigned)((v11 - (int16_t)a1) * sub_C004C483(a3,a6,a4,a5,a7)) >> 16);
        }
        a1 = v20;
        HIWORD(v14) = HIWORD(v18);
        LOWORD(v14) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v18 + v20 + 65)));
        v15 = sub_C004C65A(v12 + v14, 0, 127);
        HIWORD(v16) = HIWORD(v18);
        LOWORD(v16) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v18 + v20 + 56)));
        i += 2; ++v20;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + a1 + 20) ))= sub_C004C65A(v15 + v16, 0, 127) & 0x7F;
        ++v10;
        result = v20 - 1;
        if ((uint8_t)(v20 - 1) >= 6u) break;
    }
    return result;
}

char sub_C004BBD5(uint8_t a2, char a3, int a4, int a5, int16_t a6, char a7, char a8) {
    int a1 = 0; int v8, v12, v13, v14, v15, v16, v18, i; char result; uint8_t v20;
    int16_t *v9; uint32_t *v10; int16_t v11;
    v8 = dword_C003DCC8 + 65 * a2;
    v18 = dword_C00266FC + 110 * a2;
    v9 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(dword_C003DCC0 + 114)));
    v20 = 1;
    v10 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(dword_C003DCC0 + 154)));
    for (i = dword_C003DCC0 + 114; ; v9 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)i))) {
        LOWORD(a1) = *(v9 - 49);
        v11 = *v9;
        if (a8 == 1 && v11 == 127) v12 = 127;
        else if (a7 == 2) {
            v13 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v10 ))- 98)));
            int idx = (uint8_t)((uint16_t)(v13 + ((unsigned)((*v10 - v13) * sub_C004C483(a3,a6,a4,a5,2)) >> 16)) >> 8);
            v12 = ((int *)(uintptr_t)sg_host_ptr((uintptr_t)(A(0x13d508u))))[idx] / 256;
        } else {
            v12 = a1 + ((unsigned)((v11 - (int16_t)a1) * sub_C004C483(a3,a6,a4,a5,a7)) >> 16);
        }
        a1 = v20;
        HIWORD(v14) = HIWORD(v18);
        LOWORD(v14) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v18 + v20 + 92)));
        v15 = sub_C004C65A(v12 + v14, 0, 127);
        HIWORD(v16) = HIWORD(v18);
        LOWORD(v16) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v18 + v20 + 83)));
        i += 2; ++v20;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + a1 + 47) ))= sub_C004C65A(v15 + v16, 0, 127) & 0x7F;
        ++v10;
        result = v20 - 1;
        if ((uint8_t)(v20 - 1) >= 6u) break;
    }
    return result;
}

char sub_C004BED7(uint8_t a2, char a3, int a4, int a5, int16_t a6, char a7) {
    int a1 = 0; int v7, v17, v18, v19; uint8_t v20; int v10, v11, v12, v15; uint16_t v9, v13; int16_t v14;
    uint16_t *v8;
    v17 = dword_C00266EC;
    v7 = dword_C003DCC8 + 65 * a2;
    v18 = dword_C00266FC + 110 * a2;
    v8 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(dword_C003DCC0 + 186)));
    v20 = 1;
    v19 = dword_C003DCC0 + 186;
    do {
        if (*v8 != 0) {
            v9 = *v8;
            LOWORD(a1) = *(v8 - 49);
            v10 = (int)a1 + ((int)(((unsigned)v9 - (unsigned)(uint16_t)a1) * sub_C004C483(a3,a6,a4,a5,a7)) >> 16);
        } else v10 = 0;
        a1 = v20;
        HIWORD(v11) = HIWORD(v18);
        LOWORD(v11) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v18 + 2 * v20 + 20)));
        v12 = v11 + v10;
        if (v20 == 1 || v20 == 2) LOWORD(v12) = sub_C004C429(v12, v20);
        v13 = sub_C004C5F0((uint16_t)v12, 0, 31916);
        v14 = sub_C004B8C1(v13);
        v15 = v7 + v20++;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v15 + 2) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + a1 + 2) ))^ (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + a1 + 2) ))^ HIBYTE(v14)) & 3;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v15 + 11) ))= v14;
        v8 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(v19 + 2)));
        v19 += 2;
    } while ((uint8_t)(v20 - 1) < 4u);
    if (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 15) ))!= 0)
        return sub_C004E5ED(a2, 2, (uint32_t)(uintptr_t)&aXZyc[4024 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v17 + 11)))]);
    else
        return sub_C004AD25(a2, 2);
}

/* Typed helpers replacing decompiler stack-struct alias calls. */
int sub_C004D879_parts(int *pidx, int mask, int base, char val) {
    int old = *pidx;
    int result = (mask - 1) & (old + 1);
    *((uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)base ))+ old) = (uint8_t)val;
    *pidx = result;
    return result;
}
char sub_C004D899_parts(int idx, int mask, int base) {
    return *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(base + (idx & (mask - 1)))));
}
char sub_C004F43B(char *a1, char *a2, int a3) {
    static uint8_t b_scratch[8]; uint8_t *b = g_arena ? (g_arena + 0x01F00000u) : b_scratch; memset(b, 0, 8);
    char result = 0;
    if (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + 17) ))== 17) {
        b[0]=a1[0]; b[1]=a1[1]; b[2]=a1[2]; b[3]=78;
        b[4]=a2[3]; b[5]=a2[2]; b[6]=a2[1]; b[7]=a2[0];
        result = sub_C00491E4((int)(uintptr_t)b);
    } else switch (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + 17)))) {
        case 0x92u:
            b[0]=a1[0]; b[1]=a1[1]; b[2]=a1[2]; b[3]=78;
            result = sub_C0049427((int *)sg_host_ptr((uint32_t)(uintptr_t)b));
            break;
        case 0x93u:
            b[0]=a1[0]; b[1]=a1[1]; b[2]=a1[2]; b[3]=78;
            result = sub_C0049404((int)(uintptr_t)b);
            break;
        case 0x94u:
            b[0]=a1[0]; b[1]=a1[1]; b[2]=a1[2]; b[3]=79;
            b[4]=a2[3]; b[5]=a2[2]; b[6]=a2[1]; b[7]=a2[0];
            result = sub_C0049404((int)(uintptr_t)b);
            break;
        case 0x96u:
            b[0]=a1[0]; b[1]=a1[1]; b[2]=a1[2]; b[3]=HIBYTE(word_C003F364);
            b[4]=a2[3]; b[5]=a2[2]; b[6]=a2[1]; b[7]=a2[0];
            result = sub_C0049451(word_C003F364, (int)(uintptr_t)b);
            break;
        default:
            return sub_C004F902();
    }
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + 18) ))= 2;
    return result;
}


/* x87 FISTP wrappers: round to nearest (default FPU control word) rather than C truncation. */
int sub_C00445E1(float a1){ return (int)a1; }
int16_t sub_C00445F0(float a1){ return (int16_t)(int)a1; }
int sub_C0044600(float a1){ return (int)a1; }
int16_t sub_C004460F(float a1){ return (int16_t)(int)a1; }
char sub_C004461F(float a1){ return (char)(int)a1; }
int16_t sub_C0047090(float a1){ return (int16_t)(int)a1; }

/* bodies */
int ControlDispatcher(unsigned int a1, int a2, int a3, int a4)
{
  switch ( a1 )
  {
    case 0u:
      return sub_C00002B2(a2, a4, a3);
    case 1u:
      return sub_C00002BA(a2, a4);
    case 2u:
      return sub_C00002C2(a2, a4);
    case 5u:
      sub_C00002CA(a2);
      return 1;
    case 6u:
      nullsub_1();
      return 1;
    case 8u:
      return sub_C00002D0(a2);
    case 9u:
      return sub_C00002D8(a2);
    case 0x1Bu:
      return sub_C00002E0();
    case 0x1Cu:
      return sub_C0000607();
    default:
      return 1;
  }
}
void nullsub_1()
{
  ;
}
int sub_C00002E0()
{
  word_C002209C = (sub_C0042B87() != 0) + 1;
  dword_C00220C8 = INIT__HeapAllocate(3962);
  if ( dword_C00220C8 == 0 )
    goto LABEL_26;
  dword_C002299C = INIT__HeapAllocate(32);
  if ( dword_C002299C == 0 )
    goto LABEL_26;
  dword_C003F36C = INIT__HeapAllocate(119);
  if ( dword_C003F36C == 0 )
    goto LABEL_26;
  dword_C003F370 = INIT__HeapAllocate(260);
  if ( dword_C003F370 == 0 )
    goto LABEL_26;
  dword_C00228A4 = INIT__HeapAllocate(119);
  if ( dword_C00228A4 == 0 )
    goto LABEL_26;
  dword_C0022998 = INIT__HeapAllocate(260);
  if ( dword_C0022998 == 0 )
    goto LABEL_26;
  dword_C003DCDC = INIT__HeapAllocate(393577);
  if ( dword_C003DCDC == 0 )
    goto LABEL_26;
  dword_C003DCE0 = INIT__HeapAllocate(208);
  if ( dword_C003DCE0 == 0 )
    goto LABEL_26;
  dword_C003DCE4 = INIT__HeapAllocate(6);
  if ( dword_C003DCE4 == 0 )
    goto LABEL_26;
  dword_C003DCC0 = INIT__HeapAllocate(202);
  if ( dword_C003DCC0 == 0 )
    goto LABEL_26;
  dword_C003DCC8 = INIT__HeapAllocate(130);
  if ( dword_C003DCC8 == 0 )
    goto LABEL_26;
  dword_C003DCD0 = INIT__HeapAllocate(18);
  if ( dword_C003DCD0 == 0 )
    goto LABEL_26;
  dword_C003DCCC = INIT__HeapAllocate(1784);
  if ( dword_C003DCCC == 0 )
    goto LABEL_26;
  dword_C00266F0 = INIT__HeapAllocate(11042);
  if ( dword_C00266F0 == 0 )
    goto LABEL_26;
  dword_C00266E0 = INIT__HeapAllocate(16);
  if ( dword_C00266E0 == 0 )
    goto LABEL_26;
  dword_C00266E4 = INIT__HeapAllocate(16);
  if ( dword_C00266E4 == 0 )
    goto LABEL_26;
  dword_C00266E8 = INIT__HeapAllocate(8064);
  if ( dword_C00266E8 == 0 )
    goto LABEL_26;
  dword_C00266EC = INIT__HeapAllocate(320);
  if ( dword_C00266EC == 0 )
    goto LABEL_26;
  dword_C00266F4 = INIT__HeapAllocate(208);
  if ( dword_C00266F4 != 0
    && (dword_C00266F8 = INIT__HeapAllocate(184), dword_C00266F8 != 0)
    && (dword_C00266FC = INIT__HeapAllocate(220), dword_C00266FC != 0)
    && (dword_C003DCD4 = INIT__HeapAllocate(1216), dword_C003DCD4 != 0)
    && (dword_C003DCBC = INIT__HeapAllocate(4024), dword_C003DCBC != 0)
    && (dword_C003F374 = INIT__HeapAllocate(304), dword_C003F374 != 0)
    && (dword_C003F378 = INIT__HeapAllocate(608), dword_C003F378 != 0) )
  {
    dword_C00228D0 = dword_C00266E8;
    dword_C00228C0 = (int)dword_C0026710;
    dword_C00228E0 = dword_C00266E8 + 41;
    dword_C00228F0 = dword_C00266E8 + 104;
    dword_C0022900 = dword_C00266E8 + 108;
    dword_C0022950 = (int)dword_C0026710;
    dword_C0022910 = dword_C00266E8 + 3840;
    dword_C0022960 = dword_C00266E8 + 3968;
    dword_C00228B0 = dword_C00266E4;
    dword_C0022920 = dword_C00266E8 + 3842;
    dword_C0022940 = dword_C00266E4;
    dword_C0022970 = dword_C00266E8 + 4022;
    dword_C0022980 = dword_C00266E8 + 4073;
    dword_C0022990 = dword_C00266E4;
    sub_C0054723();
    sub_C00548B2();
    dword_C00001DC = 1;
    dword_C0001000 = (int)&dword_C00001D8;
    sub_C0054738();
    return 1;
  }
  else
  {
LABEL_26:
    sub_C0042EA7();
    return 7;
  }
}
int sub_C0000607()
{
  int v1; 

  sub_C0054730();
  if ( dword_C0001000 == 0 )
    return 5;
  v1 = dword_C0001000;
  INIT__HeapFree(dword_C003F378, 0);
  INIT__HeapFree(dword_C003F374, 0);
  INIT__HeapFree(dword_C003DCBC, 0);
  INIT__HeapFree(dword_C003DCD4, 0);
  INIT__HeapFree(dword_C00266FC, 0);
  INIT__HeapFree(dword_C00266F8, 0);
  INIT__HeapFree(dword_C00266F4, 0);
  INIT__HeapFree(dword_C00266EC, 0);
  INIT__HeapFree(dword_C00266E8, 0);
  INIT__HeapFree(dword_C00266E4, 0);
  INIT__HeapFree(dword_C00266E0, 0);
  INIT__HeapFree(dword_C00266F0, 0);
  INIT__HeapFree(dword_C003DCCC, 0);
  INIT__HeapFree(dword_C003DCD0, 0);
  INIT__HeapFree(dword_C003DCC8, 0);
  INIT__HeapFree(dword_C003DCC0, 0);
  INIT__HeapFree(dword_C003DCE4, 0);
  INIT__HeapFree(dword_C003DCE0, 0);
  INIT__HeapFree(dword_C003DCDC, 0);
  INIT__HeapFree(dword_C0022998, 0);
  INIT__HeapFree(dword_C00228A4, 0);
  INIT__HeapFree(dword_C003F370, 0);
  INIT__HeapFree(dword_C003F36C, 0);
  INIT__HeapFree(dword_C002299C, 0);
  INIT__HeapFree(dword_C00220C8, 0);
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))= 0;
  dword_C0001000 = 0;
  return 1;
}
void nullsub_2()
{
  ;
}
int sub_C00429F8(unsigned int a1, int a2, int a3)
{
  int v3; 
  int v5; 

  v3 = 0;
  if ( a1 <= 0x32 )
  {
    switch ( a1 )
    {
      case 0u:
        return sub_C0042B81();
      case 1u:
        return sub_C0042B77(a2, a3);
      case 2u:
        return sub_C0042BA0();
      case 3u:
        v5 = sub_C0042BA3(dword_C0001000);
        dword_C0001000 = 0;
        v3 = v5;
        break;
      case 4u:
        return sub_C0042BAA(dword_C0001000, a2, a3);
      case 5u:
        return sub_C0042BB1(dword_C0001000, a2, a3);
      case 6u:
        return sub_C0042DAA(dword_C0001000, a2);
      case 7u:
        sub_C0043AA8();
        sub_C0043109();
        v3 = sub_C00470F9(dword_C0001000, a3);
        sub_C0043AB4((uint32_t *)sg_host_ptr((uint32_t)a3));
        break;
      case 8u:
        return sub_C004714A(dword_C0001000);
      case 9u:
        return sub_C0042DBA(dword_C0001000);
      case 0xAu:
        return sub_C0042DC1(dword_C0001000);
      case 0xBu:
        return sub_C0042DD2(dword_C0001000, a2, a3);
      case 0xEu:
        return sub_C0042DD9(dword_C0001000, a2, a3);
      case 0x11u:
        return sub_C004306E(a2, a3);
      case 0x32u:
        return sub_C0047151(a2);
      default:
        return v3;
    }
  }
  return v3;
}
int sub_C0042B81()
{
  return 4097;
}
int sub_C0042BA0()
{
  return 0;
}
int sub_C0042BB1(int a1, int a2, int a3)
{
  char v4; 

  v4 = 0;
  if ( a1 == 0 )
    return 5;
  if ( a3 != 0 )
  {
    switch ( a3 )
    {
      case 1:
        dword_C0001008 = 22050;
        break;
      case 2:
        dword_C0001008 = 11025;
        break;
      case 3:
        dword_C0001008 = 33075;
        break;
      default:
        v4 = 1;
        break;
    }
  }
  else
  {
    dword_C0001008 = 44100;
  }
  if ( a2 != 0 )
  {
    switch ( a2 )
    {
      case 1:
        dword_C0001004 = 22050;
        break;
      case 2:
        dword_C0001004 = 11025;
        break;
      case 3:
        dword_C0001004 = 33075;
        break;
      default:
        v4 = 1;
        break;
    }
  }
  else
  {
    dword_C0001004 = 44100;
  }
  sub_C0042DE0((uint32_t *)sg_host_ptr((uint32_t)a1), dword_C0001008);
  sub_C0054758(dword_C0001004);
  if ( a2 != 0 )
  {
    switch ( a2 )
    {
      case 1:
        if ( a3 != 0 )
        {
          switch ( a3 )
          {
            case 1:
              dword_C0041544 = 34;
              break;
            case 2:
              dword_C0041544 = 33;
              break;
            case 3:
              dword_C0041544 = 35;
              break;
            default:
              break;
          }
        }
        else
        {
          dword_C0041544 = 36;
        }
        break;
      case 2:
        if ( a3 != 0 )
        {
          switch ( a3 )
          {
            case 1:
              dword_C0041544 = 18;
              break;
            case 2:
              dword_C0041544 = 17;
              break;
            case 3:
              dword_C0041544 = 19;
              break;
            default:
              break;
          }
        }
        else
        {
          dword_C0041544 = 20;
        }
        break;
      case 3:
        if ( a3 != 0 )
        {
          switch ( a3 )
          {
            case 1:
              dword_C0041544 = 50;
              break;
            case 2:
              dword_C0041544 = 49;
              break;
            case 3:
              dword_C0041544 = 51;
              break;
            default:
              break;
          }
        }
        else
        {
          dword_C0041544 = 52;
        }
        break;
      default:
        break;
    }
  }
  else if ( a3 != 0 )
  {
    switch ( a3 )
    {
      case 1:
        dword_C0041544 = 66;
        break;
      case 2:
        dword_C0041544 = 65;
        break;
      case 3:
        dword_C0041544 = 67;
        break;
      default:
        break;
    }
  }
  else
  {
    dword_C0041544 = 68;
  }
  return v4 != 0 ? 0xB : 0;
}
int sub_C0042DAA(int a1, int a2)
{
  sub_C0054801(a2);
  return 0;
}
int sub_C0042DC1(int a1)
{
  int v1; 

  v1 = -(a1 != 0);
  LOBYTE(v1) = v1 & 0xFB;
  return v1 + 5;
}
uint32_t *sub_C0042DE0(uint32_t *a1, int a2)
{
  uint32_t *result; 
  int v3; 
  bool v4; 

  sub_C0054738();
  switch ( a2 )
  {
    case 11025:
      dword_C0041538 = 28;
      dword_C004153C = 1083328805;
      break;
    case 22050:
      dword_C0041538 = 56;
      dword_C004153C = 1074940197;
      break;
    case 33075:
      dword_C0041538 = 84;
      dword_C004153C = 1069747249;
      break;
    case 44100:
      dword_C0041538 = 112;
      dword_C004153C = 1066551589;
      break;
    default:
      break;
  }
  result = a1;
  if ( a2 != 0 )
    a1[3] = a2;
  v3 = a1[3];
  v4 = a1[9] == 0;
  a1[4] = v3;
  a1[10] = 0;
  if ( !v4 && (a1[8] == 0 || v3 == 44100) )
  {
    a1[10] = 1;
    a1[4] = (unsigned int)(3 * v3) >> 2;
  }
  return result;
}
int sub_C0042EA7()
{
  int result; 

  if ( dword_C003F378 != 0 )
    INIT__HeapFree_0(dword_C003F378, 0);
  if ( dword_C003F374 != 0 )
    INIT__HeapFree_0(dword_C003F374, 0);
  if ( dword_C003DCBC != 0 )
    INIT__HeapFree_0(dword_C003DCBC, 0);
  if ( dword_C003DCD4 != 0 )
    INIT__HeapFree_0(dword_C003DCD4, 0);
  if ( dword_C00266FC != 0 )
    INIT__HeapFree_0(dword_C00266FC, 0);
  if ( dword_C00266F8 != 0 )
    INIT__HeapFree_0(dword_C00266F8, 0);
  if ( dword_C00266F4 != 0 )
    INIT__HeapFree_0(dword_C00266F4, 0);
  if ( dword_C00266EC != 0 )
    INIT__HeapFree_0(dword_C00266EC, 0);
  if ( dword_C00266E8 != 0 )
    INIT__HeapFree_0(dword_C00266E8, 0);
  if ( dword_C00266E4 != 0 )
    INIT__HeapFree_0(dword_C00266E4, 0);
  if ( dword_C00266E0 != 0 )
    INIT__HeapFree_0(dword_C00266E0, 0);
  if ( dword_C00266F0 != 0 )
    INIT__HeapFree_0(dword_C00266F0, 0);
  if ( dword_C003DCCC != 0 )
    INIT__HeapFree_0(dword_C003DCCC, 0);
  if ( dword_C003DCD0 != 0 )
    INIT__HeapFree_0(dword_C003DCD0, 0);
  if ( dword_C003DCC8 != 0 )
    INIT__HeapFree_0(dword_C003DCC8, 0);
  if ( dword_C003DCC0 != 0 )
    INIT__HeapFree_0(dword_C003DCC0, 0);
  if ( dword_C003DCE4 != 0 )
    INIT__HeapFree_0(dword_C003DCE4, 0);
  if ( dword_C003DCE0 != 0 )
    INIT__HeapFree_0(dword_C003DCE0, 0);
  if ( dword_C003DCDC != 0 )
    INIT__HeapFree_0(dword_C003DCDC, 0);
  if ( dword_C0022998 != 0 )
    INIT__HeapFree_0(dword_C0022998, 0);
  if ( dword_C00228A4 != 0 )
    INIT__HeapFree_0(dword_C00228A4, 0);
  if ( dword_C003F370 != 0 )
    INIT__HeapFree_0(dword_C003F370, 0);
  if ( dword_C003F36C != 0 )
    INIT__HeapFree_0(dword_C003F36C, 0);
  if ( dword_C002299C != 0 )
    INIT__HeapFree_0(dword_C002299C, 0);
  result = dword_C00220C8;
  if ( dword_C00220C8 != 0 )
    return INIT__HeapFree_0(dword_C00220C8, 0);
  return result;
}
int sub_C004306E(unsigned int a1, int a2)
{
  if ( a1 <= 0x11 )
  {
    switch ( a1 )
    {
      case 1u:
        sub_C004312A();
        break;
      case 2u:
        sub_C0043197();
        break;
      case 5u:
        sub_C00431CB();
        break;
      case 6u:
        sub_C00431D0(a2);
        break;
      case 7u:
        return (uint16_t)sub_C00431E0();
      case 0x11u:
        nullsub_3();
        break;
      default:
        return 2;
    }
    return 0;
  }
  switch ( a1 )
  {
    case 0x12u:
      return sub_C00432A8(a2);
    case 0x20u:
      sub_C00432B1();
      return 0;
    case 0x40u:
      sub_C00432CC();
      return 0;
    case 0x60u:
      return sub_C00431E5(a2);
    case 0x61u:
      return sub_C004323A(a2);
    default:
      return 2;
  }
}
void nullsub_5()
{
  ;
}
int sub_C0043109()
{
  int result; 
  int v1; 

  while ( 1 )
  {
    result = sub_C00433A1();
    if ( (uint8_t)result == 0 )
      break;
    v1 = (uint8_t)result - 1;
    if ( v1 != 0 )
    {
      if ( v1 == 1 )
        sub_C0043197();
    }
    else
    {
      sub_C004312A();
    }
  }
  return result;
}
int sub_C004312A()
{
  char v0; 
  int result; 
  uint8_t v2; 
  uint8_t v3; 
  uint8_t v4; 

  v4 = sub_C0043363();
  v3 = sub_C0043363();
  v2 = sub_C0043363();
  v0 = v4 & 0xF0;
  if ( (v4 & 0xF0) == 0xB0 || v0 == -64 || (result = sub_C005164E(v4 & 0xF)) == 0 )
  {
    sub_C0043B06(v4);
    result = sub_C0043B06(v3);
    if ( v0 != -64 && v0 != -48 )
      return sub_C0043B06(v2);
  }
  return result;
}
int sub_C00431CB(void)
{
  return sub_C0043318();
}
int sub_C00431D0(char a1)
{
  return sub_C004332D(a1);
}
int sub_C00431E0(void)
{
  return sub_C00433B3();
}
int sub_C00431E5(int a1)
{
  int16_t v2; 

  if ( (unsigned int)(uint16_t)sub_C00431E0() + 4 > 0x2800 )
    return 67;
  v2 = sub_C00432DF();
  sub_C00431D0(1);
  sub_C00431D0(a1);
  sub_C00431D0(SBYTE1(a1));
  sub_C00431D0(SBYTE2(a1));
  sub_C00432FD(v2);
  return 0;
}
int sub_C004323A(int a1)
{
  int v1; 
  int16_t v3; 
  char *v4; 
  int v5; 
  int v6; 
  int v7; 
  char v8; 

  v1 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
  if ( (unsigned int)(uint16_t)sub_C00431E0() + v1 + 3 > 0x2800 )
    return 67;
  v3 = sub_C00432DF();
  sub_C00431D0(2);
  sub_C00431D0(SBYTE1(v1));
  sub_C00431D0(v1);
  v4 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1))));
  v5 = v1;
  v6 = v1 - 1;
  if ( v5 != 0 )
  {
    v7 = v6 + 1;
    do
    {
      v8 = *v4++;
      sub_C00431D0(v8);
      --v7;
    }
    while ( v7 != 0 );
  }
  sub_C00432FD(v3);
  return 0;
}
void nullsub_3()
{
  ;
}
int sub_C00432A8(int a1)
{
  return 0;
}
int sub_C00432B1()
{
  sub_C00431CB();
  sub_C00548B2(); return 0;
}
int sub_C00432CC()
{
  sub_C0043C4A(0);
  return sub_C0043C4A(1);
}
void nullsub_6()
{
  ;
}
void nullsub_7()
{
  ;
}
int sub_C0043318()
{
  word_C0003840 = 0;
  word_C0003844 = 0;
  word_C0003848 = 0;
  return 0;
}
int sub_C004332D(char a1)
{
  int result; 
  bool v2; 

  result = (uint16_t)word_C0003840++;
  v2 = (uint16_t)word_C0003840 < 0x2800u;
  byte_C0001040[result] = a1;
  if ( !v2 )
    word_C0003840 = 0;
  ++word_C0003848;
  return result;
}
char sub_C0043363()
{
  int16_t v0; 
  int v1; 
  char v2; 

  v0 = sub_C00432DF();
  v1 = (uint16_t)word_C0003844++;
  v2 = byte_C0001040[v1];
  if ( (uint16_t)word_C0003844 >= 0x2800u )
    word_C0003844 = 0;
  --word_C0003848;
  sub_C00432FD(v0);
  return v2;
}
char sub_C00433A1()
{
  if ( word_C0003848 != 0 )
    return sub_C0043363();
  else
    return 0;
}
int16_t sub_C00433B3()
{
  return word_C0003848;
}
BOOL sub_C00433BA(char *a1, char *a2, unsigned int a3, int a4)
{
  unsigned int v4; 
  char *v5; 
  char *v6; 
  int i; 

  if ( a3 != 0 )
  {
    v4 = a3;
    memcpy(a2, a1, 4 * (a3 >> 1));
    v6 = &a1[4 * (a3 >> 1)];
    v5 = &a2[4 * (a3 >> 1)];
    for ( i = a3 & 1; i != 0; --i )
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v5 ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v6));
      v6 += 2;
      v5 += 2;
    }
    do
    {
      --a4;
      --v4;
    }
    while ( v4 != 0 );
  }
  return a4 != 0;
}
BOOL sub_C00433ED(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int16_t v4; 
  int16_t *v5; 
  int16_t *v6; 
  int16_t v7; 
  int v8; 
  int16_t *v9; 
  int v11; 
  int v12; 

  v4 = *a1;
  v12 = a4 - 2;
  *a2 = (*a1 + word_C000384C) / 2;
  v5 = a1 + 1;
  a2[1] = v4;
  v6 = a2 + 2;
  if ( a3 != 1 )
  {
    v11 = a3 - 2 + 1;
    do
    {
      v7 = *v5;
      v8 = *v5 + *(v5 - 1);
      ++v5;
      *v6 = v8 / 2;
      v9 = v6 + 1;
      *v9 = v7;
      v6 = v9 + 1;
      v12 -= 2;
      --v11;
    }
    while ( v11 != 0 );
  }
  word_C000384C = *(v5 - 1);
  return v12 != 0;
}
BOOL sub_C004346D(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int v4; 
  int v5; 
  int16_t *v6; 
  int16_t *v7; 
  int v8; 
  int16_t v9; 
  int16_t *v10; 
  int v12; 
  int v13; 

  v4 = word_C000384C;
  v5 = *a1;
  *a2 = (v5 + 2 * word_C000384C) / 3;
  a2[1] = (v4 + 2 * v5) / 3;
  v6 = a1 + 1;
  a2[2] = *a1;
  v7 = a2 + 3;
  v13 = a4 - 3;
  if ( a3 != 1 )
  {
    v12 = a3 - 2 + 1;
    do
    {
      v8 = *(v6 - 1);
      v9 = *v6;
      *v7 = (*v6 + 2 * v8) / 3;
      v10 = v7 + 1;
      *v10++ = (v8 + 2 * v9) / 3;
      *v10 = v9;
      v7 = v10 + 1;
      ++v6;
      v13 -= 3;
      --v12;
    }
    while ( v12 != 0 );
  }
  word_C000384C = *(v6 - 1);
  return v13 != 0;
}
BOOL sub_C0043516(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int v4; 
  int v5; 
  int16_t *v6; 
  int16_t *v7; 
  int v8; 
  int v9; 
  int16_t *v10; 
  bool v11; 
  int16_t *v13; 
  int v14; 
  int v15; 

  v4 = word_C000384C;
  v5 = *a1;
  *a2 = (v5 + 2 * word_C000384C + word_C000384C) / 4;
  a2[1] = (v5 + v4) / 2;
  a2[2] = (v4 + 2 * v5 + v5) / 4;
  a2[3] = *a1;
  v6 = a2 + 4;
  v7 = a1 + 1;
  v15 = a4 - 4;
  v13 = a1 + 1;
  if ( a3 != 1 )
  {
    v14 = a3 - 2 + 1;
    do
    {
      v8 = *(v7 - 1);
      v9 = *v7;
      *v6 = (v9 + 2 * v8 + v8) / 4;
      v10 = v6 + 1;
      *v10++ = (v8 + v9) / 2;
      *v10++ = (v8 + 2 * v9 + v9) / 4;
      v7 = v13 + 1;
      *v10 = *v13;
      v6 = v10 + 1;
      v15 -= 4;
      v11 = v14-- == 1;
      ++v13;
    }
    while ( !v11 );
  }
  word_C000384C = *(v7 - 1);
  return v15 != 0;
}
BOOL sub_C00435F6(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int16_t *v4; 
  int v5; 
  int16_t *v6; 
  int16_t *v7; 
  int v8; 
  int v9; 
  int16_t *v10; 
  int v11; 
  int v12; 
  int16_t *v13; 
  int16_t v15; 
  int16_t v16; 
  int i; 
  int v18; 

  v4 = a1 + 1;
  v5 = *a1;
  *a2 = (word_C000384C + 2 * v5) / 3;
  v15 = a1[1];
  v6 = v4 + 1;
  a2[1] = (v15 + 2 * v5) / 3;
  a2[2] = v15;
  v7 = a2 + 3;
  v18 = a4 - 3;
  for ( i = a3 - 2; i != 0; i -= 2 )
  {
    v8 = *(v6 - 1);
    v9 = *v6;
    v10 = v6 + 1;
    v11 = (v8 + 2 * v9) / 3;
    v12 = *(v10 - 1);
    *v7 = v11;
    v16 = *v10;
    v13 = v7 + 1;
    v6 = v10 + 1;
    *v13++ = (v16 + 2 * v12) / 3;
    *v13 = v16;
    v7 = v13 + 1;
    v18 -= 3;
  }
  word_C000384C = *(v6 - 1);
  return v18 != 0;
}
BOOL sub_C00436B2(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int v4; 
  int16_t *v5; 
  int16_t *v6; 
  int v7; 
  int16_t *v8; 
  int16_t *v9; 
  int16_t *v10; 
  int v11; 
  int v12; 
  int16_t *v13; 
  int v14; 
  int16_t *v15; 
  int v16; 
  int16_t v18; 
  int i; 
  int v20; 
  int v21; 
  int v22; 

  v21 = a4 - 2;
  v4 = a1[1];
  *a2 = (word_C000384C + 3 * *a1) / 4;
  v5 = a1 + 2;
  a2[1] = (v4 + *a1) / 2;
  v6 = a2 + 2;
  for ( i = a3 - 2; ; i = v20 - 2 )
  {
    v7 = *(v5 - 1);
    v18 = *v5;
    v8 = v5 + 1;
    *v6 = (v18 + 3 * v7) / 4;
    v9 = v6 + 1;
    *v9 = v18;
    v10 = v9 + 1;
    v22 = v21 - 2;
    v20 = i - 1;
    if ( v20 == 0 )
      break;
    v11 = *(v8 - 1);
    v12 = 3 * *v8;
    v13 = v8 + 1;
    LOWORD(v11) = (v12 + v11) / 4;
    v14 = *v13;
    *v10 = v11;
    v15 = v10 + 1;
    v16 = v14 + *(v13 - 1);
    v5 = v13 + 1;
    *v15 = v16 / 2;
    v6 = v15 + 1;
    v21 = v22 - 2;
  }
  word_C000384C = *(v8 - 1);
  return v22 != 0;
}
BOOL sub_C004377B(int a1, int16_t *a2, int a3, int a4)
{
  int i; 

  for ( i = a3 - 2; i != 0; i -= 2 )
  {
    *a2++ = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2)));
    a1 += 4;
    --a4;
  }
  return a4 != 0;
}
BOOL sub_C00437AD(int a1, int16_t *a2, int a3, int a4)
{
  int i; 

  for ( i = a3 - 3; i != 0; i -= 3 )
  {
    *a2++ = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
    a1 += 6;
    --a4;
  }
  return a4 != 0;
}
BOOL sub_C00437DD(int a1, int16_t *a2, int a3, int a4)
{
  int i; 

  for ( i = a3 - 4; i != 0; i -= 4 )
  {
    *a2++ = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6)));
    a1 += 8;
    --a4;
  }
  return a4 != 0;
}
BOOL sub_C004380D(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int v6; 
  int16_t *v7; 
  int16_t *v8; 
  int i; 

  for ( i = a3 - 3; i != 0; i -= 3 )
  {
    v6 = a1[1] + *a1;
    a4 -= 2;
    v7 = a1 + 2;
    *a2 = v6 / 2;
    v8 = a2 + 1;
    LOWORD(v6) = *v7;
    a1 = v7 + 1;
    *v8 = v6;
    a2 = v8 + 1;
  }
  return a4 != 0;
}
BOOL sub_C0043859(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int v6; 
  int v7; 
  int16_t *v8; 
  int v9; 
  int16_t *v10; 
  int v11; 
  int i; 

  for ( i = a3 - 4; i != 0; i -= 4 )
  {
    v6 = *a1;
    v7 = a1[1];
    v8 = a1 + 1;
    LOWORD(v6) = (v7 + 2 * v6) / 3;
    v9 = (int16_t)v8[1];
    ++v8;
    *a2 = v6;
    v10 = a2 + 1;
    v11 = (int16_t)*(v8++ - 1);
    *v10 = (v11 + 2 * v9) / 4;
    LOWORD(v11) = *v8;
    ++v10;
    a1 = v8 + 1;
    *v10 = v11;
    a2 = v10 + 1;
    a4 -= 3;
  }
  return a4 != 0;
}
int sub_C00438C3(char *a1, char *a2, unsigned int a3, int a4, unsigned int a5)
{
  switch ( a5 )
  {
    case 0x11u:
    case 0x22u:
    case 0x33u:
    case 0x44u:
      return sub_C00433BA(a1, a2, a3, a4);
    case 0x12u:
    case 0x24u:
      return sub_C00433ED((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x13u:
      return sub_C004346D((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x14u:
      return sub_C0043516((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x21u:
    case 0x42u:
      return sub_C004377B((int)a1, (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x23u:
      return sub_C00435F6((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x31u:
      return sub_C00437AD((int)a1, (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x32u:
      return sub_C004380D((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x34u:
      return sub_C00436B2((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x41u:
      return sub_C00437DD((int)a1, (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    case 0x43u:
      return sub_C0043859((int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (int16_t*)(uintptr_t)sg_host_ptr((uintptr_t)(a2)), a3, a4);
    default:
      return 2;
  }
}
uint32_t *sub_C0043A01(uint32_t *a1)
{
  uint64_t v1; 
  int v3; 

  v1 = sg_rdtsc();
  v3 = v1;
  *a1 = HIDWORD(v1);
  a1[1] = v3;
  return a1;
}
double sub_C0043A1E(uint32_t *a1, uint32_t *a2)
{
  double v2; 
  int64_t v4; 

  v4 = (uint16_t)*a2 - (unsigned int)(uint16_t)*a1;
  v2 = (double)v4;
  LODWORD(v4) = HIWORD(a2[1]);
  return (double)(uint16_t)a2[1]
       + flt_C0000018 * ((double)v4 + v2 * flt_C0000018 - (double)HIWORD(a1[1]))
       - (double)(uint16_t)a1[1];
}
uint32_t *sub_C0043AA8()
{
  return sub_C0043A01(dword_C0003858);
}
int sub_C0043AB4(uint32_t *a1)
{
  float v2; 

  sub_C0043A01(dword_C0003860);
  sub_C0044573(1);
  v2 = sub_C0043A1E(dword_C0003858, dword_C0003860);
  *a1 = sub_C0044600(v2);
  return sub_C0044573(0);
}
void nullsub_8()
{
  ;
}
int sub_C0043AF8()
{
  return sub_C004ACD4();
}
void nullsub_9()
{
  ;
}
void nullsub_10()
{
  ;
}
void nullsub_11()
{
  ;
}
void nullsub_12()
{
  ;
}
int sub_C0043B06(int a1)
{
  return sub_C0047CFD(a1);
}
void nullsub_13()
{
  ;
}
void nullsub_14()
{
  ;
}
void nullsub_15()
{
  ;
}
int sub_C0043B26()
{
  sub_C0048431(0);
  return (uint32_t)(uintptr_t)sub_C004FB81(0);
}
void nullsub_16()
{
  ;
}
void sub_C0043B38()
{
  ;
}
void sub_C0043B3D()
{
  ;
}
void nullsub_17()
{
  ;
}
void nullsub_18()
{
  ;
}
int sub_C0043C11(uint8_t a1)
{
  int v1; 
  char v2; 

  v1 = dword_C00220C8 + 37 * a1;
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3893)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3893) ))= 32;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3888) ))|= v2 != 32 ? 2 : 4;
  return 0;
}
int sub_C0043C4A(uint8_t a1)
{
  int v1; 
  char v2; 

  v1 = 37 * a1 + dword_C00220C8;
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3893)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3893) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3888) ))|= v2 != 0 ? 2 : 4;
  return 0;
}
char sub_C0043C82(uint8_t a1)
{
  return *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 37 * a1 + 3893)));
}
int sub_C0043C9B(uint8_t a1, char a2, char a3)
{
  uint8_t v3; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformanto);
  v3 = a3 - 1;
  if ( a2 == 1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v3 + 9 * a1) + dword_C00220C8 + 107) ))= 1;
  }
  else
  {
    if ( a2 != 2 )
    {
      sub_C004462E(aSsgsetformanto_0);
      return 3840;
    }
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v3 + 9 * a1) + dword_C00220C8 + 187) ))= 1;
  }
  return 0;
}
int sub_C0043D19(uint8_t a1, char a2, char a3)
{
  uint8_t v3; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformanto_1);
  v3 = a3 - 1;
  if ( a2 == 1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v3 + 9 * a1) + dword_C00220C8 + 107) ))= 0;
  }
  else
  {
    if ( a2 != 2 )
    {
      sub_C004462E(aSsgsetformanto_2);
      return 3840;
    }
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v3 + 9 * a1) + dword_C00220C8 + 187) ))= 0;
  }
  return 0;
}
int sub_C0043D97(uint8_t a1, char a2, char a3)
{
  int v3; 

  if ( a2 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetwave);
  v3 = dword_C00220C8 + 172 * ((uint8_t)(a2 - 1) + 9 * a1);
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 51) ))= (uint32_t)(uintptr_t)&dword_C0005DDC[1379 * (a3 & 7)];
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 59) ))= (uint32_t)(uintptr_t)&dword_C001606C[1025 * (a3 & 7)];
  return 0;
}
int sub_C0043DF8(uint8_t a1, char a2, char a3, char a4)
{
  if ( a2 == 1 )
  {
    if ( a3 != 0 )
    {
      if ( a3 != 1 )
      {
        if ( a3 != 2 )
        {
          if ( a3 != 3 )
          {
            sub_C004462E(aSsgsetegintErr_0);
            return 3840;
          }
          goto LABEL_14;
        }
LABEL_15:
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((37 * a1 + dword_C00220C8 + 3892) ))= a4;
        goto LABEL_18;
      }
LABEL_16:
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((37 * a1 + dword_C00220C8 + 3890) ))= a4;
      goto LABEL_18;
    }
LABEL_17:
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((37 * a1 + dword_C00220C8 + 3889) ))= a4;
    goto LABEL_18;
  }
  if ( a2 == 2 )
  {
    sub_C004462E(aCautionAtSsgse);
    if ( a3 != 0 )
    {
      if ( a3 != 1 )
      {
        if ( a3 != 2 )
        {
          if ( a3 != 3 )
          {
            sub_C004462E(aSsgsetegintErr);
            return 3840;
          }
LABEL_14:
          *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((37 * a1 + dword_C00220C8 + 3891) ))= a4;
          goto LABEL_18;
        }
        goto LABEL_15;
      }
      goto LABEL_16;
    }
    goto LABEL_17;
  }
LABEL_18:
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((37 * a1 + dword_C00220C8 + 3888) ))|= 0xC0u;
  return 0;
}
int sub_C0043F7D(char a1, char a2, char a3, uint8_t a4)
{
  uint8_t v4; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int16_t v11; 
  int v12; 
  int v13; 
  float v14; 
  float v15; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformantb);
  v4 = a3 + 9 * a1 - 1;
  if ( a2 == 2 )
  {
    v6 = 172 * v4;
    v7 = v4;
    v8 = dword_C00225D4[v7];
    v9 = dword_C002261C[v7];
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + v6 + 120) ))= a4 >> 2;
    sub_C0044573(1);
    v10 = 96 * v8 + v9;
    v14 = (float)(uint16_t)-(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + v6 + 120) ))!= 0);
    v11 = sub_C004460F(v14);
    v12 = dword_C00220C8;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 2 * v10 + 3296) ))= v11;
    v13 = -(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + v6 + 120) ))!= 0);
    LOWORD(v13) = v13 & 0x8001;
    v15 = (float)(v13 + 0x7FFF);
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 2 * v10 + 3304) ))= sub_C004460F(v15);
    sub_C0044573(0);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + v6 + 24) ))|= 0x40u;
    return 0;
  }
  else
  {
    sub_C004462E(aSsgsetformantb_0);
    return 3840;
  }
}
int sub_C004407A(uint8_t a1, char a2, char a3, char a4)
{
  uint8_t v4; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetpanint);
  v4 = a3 - 1;
  if ( a2 == 1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v4 + 9 * a1) + dword_C00220C8 + 117) ))= a4;
  }
  else
  {
    if ( a2 != 2 )
    {
      sub_C004462E(aSsgsetpanintEr);
      return 3840;
    }
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v4 + 9 * a1) + dword_C00220C8 + 186) ))= a4;
  }
  return 0;
}
char sub_C00440FC(uint8_t a1, char a2, char a3)
{
  uint8_t v3; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsggetpanint);
  v3 = a3 - 1;
  if ( a2 == 1 )
    return *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 172 * (v3 + 9 * a1) + 117)));
  if ( a2 == 2 )
    return *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 172 * (v3 + 9 * a1) + 186)));
  sub_C004462E(aSsggetpanintEr);
  return 0;
}
int sub_C0044173(char a1, char a2, char a3, char a4)
{
  uint8_t v4; 
  int v6; 
  int v7; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformantl);
  v4 = a3 + 9 * a1 - 1;
  
  if ( a2 == 1 )
  {
    v7 = dword_C00220C8 + 172 * v4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 26) ))= a4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 24) ))|= 2u;
  }
  else
  {
    if ( a2 != 2 )
    {
      sub_C004462E(aSsgsetformantl_0);
      return 3840;
    }
    v6 = dword_C00220C8 + 172 * v4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 177) ))= a4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 24) ))|= 0x20u;
  }
  return 0;
}
int sub_C00441F4(char a1, char a2, char a3)
{
  int v3; 

  if ( a2 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetmultiint);
  v3 = dword_C00220C8 + 172 * (uint8_t)(a2 + 9 * a1 - 1);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 25) ))= a3;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 24) ))|= 1u;
  return 0;
}
int sub_C0044276(char a1, char a2, char a3)
{
  int v3; 

  if ( a2 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformantr);
  v3 = dword_C00220C8 + 172 * (uint8_t)(a2 + 9 * a1 - 1);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 119) ))= a3;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 24) ))|= 0x40u;
  return 0;
}
int sub_C00442BB(uint8_t a1, char a2, char a3, uint8_t a4)
{
  uint8_t v4; 
  uint8_t v6; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformants);
  v4 = a3 - 1;
  if ( a2 == 1 )
  {
    v6 = a4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v4 + 9 * a1) + dword_C00220C8 + 111) ))= a4 >> 6;
  }
  else
  {
    if ( a2 != 2 )
    {
      sub_C004462E(aErrorAtSsgsetf);
      return 3840;
    }
    v6 = a4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((172 * (v4 + 9 * a1) + dword_C00220C8 + 118) ))= a4 >> 6;
  }
  sub_C004407A(a1, a2, a3, v6 & 7);
  return 0;
}
int sub_C004435A(uint8_t a1, unsigned int a2)
{
  int v2; 
  char v3; 

  v2 = 37 * a1 + dword_C00220C8;
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 3893)));
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 3895) ))= a2 & 0x3FF;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 3894) ))= (a2 >> 10) & 7;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 3893) ))= BYTE1(a2) & 0x20;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 3888) ))|= v3 != (BYTE1(a2) & 0x20) ? 2 : 4;
  return 0;
}
int sub_C00443B5(char a1, char a2, char a3, unsigned int a4)
{
  uint8_t v4; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  double v10; 
  int v11; 
  double v12; 
  int v13; 
  float v14; 

  if ( a3 == 0 )
    sub_C004462E("%s():0th formant\n", aSsgsetformants_0);
  v4 = a3 + 9 * a1 - 1;
  if ( a2 != 1 )
  {
    sub_C004462E(aErrorAtSsgsetf_0);
    return 3840;
  }
  v6 = v4;
  v7 = 172 * v4;
  v8 = v7 + dword_C00220C8;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 108) ))= a4 & 0x3FF;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 110) ))= (a4 >> 10) & 7;
  sub_C0044573(1);
  v9 = dword_C00220C8;
  switch ( dword_C00220CC )
  {
    case 11025:
      v10 = flt_C0000028;
      goto LABEL_13;
    case 22050:
      v10 = flt_C0000024;
      goto LABEL_13;
    case 33075:
      v10 = flt_C0000020;
      goto LABEL_13;
    case 44100:
      v10 = flt_C000001C;
LABEL_13:
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + v7 + 47) ))= v10;
      break;
    default:
      break;
  }
  v11 = v9 + v7;
  switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + v7 + 110) )))
  {
    case 1:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47)));
      goto LABEL_22;
    case 2:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))* flt_C0000030;
      goto LABEL_22;
    case 3:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))* flt_C0000034;
      goto LABEL_22;
    case 4:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))* flt_C0000038;
      goto LABEL_22;
    case 5:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))* flt_C000003C;
      goto LABEL_22;
    case 6:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))* flt_C0000040;
      goto LABEL_22;
    case 7:
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))* flt_C0000044;
LABEL_22:
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))= v12;
      break;
    default:
      break;
  }
  if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47) ))<= (double)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 39) )))
    v13 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 39)));
  else
    v13 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 47)));
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 43) ))= v13;
  v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 43) ))* flt_C0000048;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 2 * (96 * dword_C00225D4[v6] + dword_C002261C[v6]) + 3176) ))= sub_C0047090(v14);
  sub_C0044573(0);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + v7 + 24) ))|= 0x14u;
  return 0;
}
void nullsub_19()
{
  ;
}
void sub_C004462E()
{
  ;
}
void sub_C0044633()
{
  ;
}
void sub_C004463D()
{
  ;
}
int sub_C0044642(int a1)
{
  return 192 * dword_C00225D4[(int16_t)((a1 - dword_C00220C8 - 24) / 172)] + dword_C00220C8 + 3120;
}
int sub_C0044676(int a1)
{
  return dword_C002261C[(int16_t)((a1 - dword_C00220C8 - 24) / 172)];
}
int sub_C0044699(int a1)
{
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  double v6; 
  int v7; 
  float v9; 
  int v10; 

  sub_C0044633();
  sub_C0044573(1);
  v1 = dword_C00220C8;
  memset((void *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220C8)), 0, 0xF78u);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 3960) ))= 0;
  if ( a1 <= 0 )
    a1 = 22050;
  sub_C004480C(a1);
  v10 = 0;
  v2 = dword_C00220C8 + 24;
  do
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 27) ))= (uint32_t)(uintptr_t)dword_C0005DDC;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 109) ))= (uint32_t)(uintptr_t)dword_C0005DDC;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 35) ))= (uint32_t)(uintptr_t)dword_C001606C;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 113) ))= (uint32_t)(uintptr_t)dword_C001606C;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 31) ))= (uint32_t)(uintptr_t)&dword_C0010A3C;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 39) ))= (uint32_t)(uintptr_t)dword_C001E08C;
    if ( v10 / 9 != 0 )
      v3 = (v10 - 9) / -4 != 0 ? 13 : 9;
    else
      v3 = v10 / -4 != 0 ? 4 : 0;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 125) ))= v3;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96) ))= 0;
    v4 = sub_C0044642(v2);
    v5 = sub_C0044676(v2);
    v6 = flt_C0000078;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * v5 + 176) ))= 0;
    v9 = v6;
    LOWORD(v4) = sub_C004460F(v9);
    v7 = sub_C0044642(v2);
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 2 * sub_C0044676(v2) + 184) ))= v4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 94) ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 95) ))= 0;
    sub_C0044928(v2);
    ++v10;
    v2 += 172;
  }
  while ( v10 < 18 );
  sub_C00448EB(-1);
  byte_C0022464 = 0;
  sub_C0044633();
  sub_C0044573(0);
  return 0;
}
int sub_C00447D5()
{
  sub_C0044633();
  return 0;
}
uint32_t *sub_C00447E3()
{
  uint32_t *result; 
  int i; 

  sub_C0044633();
  result = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 27)));
  for ( i = 18; i != 0; --i )
  {
    *result = 0;
    result += 43;
  }
  dword_C00220C0 = 0;
  return result;
}
void sub_C004480C(int a1)
{
  int v1; 
  int v2; 
  int *v3; 

  sub_C0044633();
  sub_C0044573(1);
  if ( a1 != 0 )
  {
    v1 = dword_C00220C8;
    dword_C00220CC = a1;
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220C8 ))= (float)a1;
    switch ( a1 )
    {
      case 11025:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))= 951990214;
        break;
      case 22050:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))= 943601606;
        break;
      case 33075:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))= 939368371;
        break;
      case 44100:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))= 935212998;
        break;
      default:
        break;
    }
    v2 = 0;
    v3 = dword_C0004EBC;
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 8) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))* flt_C000008C;
    do
    {
      if ( *v3 >= a1 )
        break;
      ++v3;
      ++v2;
    }
    while ( (int)v3 < (int)dword_C0004EDC );
    if ( v2 >= 8 )
      v2 = 7;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 12) ))= (uint32_t)(uintptr_t)&dword_C0005BDC[16 * v2];
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 16) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 8) ))* flt_C0000090;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 20) ))= (uint32_t)(uintptr_t)&dword_C0004EDC[64 * v2];
    sub_C0044573(0);
    sub_C0044633();
  }
}
void sub_C00448EB()
{
  sub_C0044633();
  sub_C0044573(1);
  dword_C002245C = 1040187392;
  sub_C0044573(0);
  sub_C0044633();
}
int16_t sub_C0044928(int a1)
{
  int v1; 
  int v2; 
  double v3; 
  int v4; 
  double v5; 
  int16_t v6; 
  double v7; 
  int16_t v8; 
  double v9; 
  int16_t result; 
  float v11; 
  float v12; 
  float v13; 

  v1 = sub_C0044642(a1);
  v2 = sub_C0044676(a1);
  v3 = flt_C0000098;
  v4 = v2;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 94) ))!= 0 )
  {
    switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 94) )))
    {
      case 1:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))= 1040187392;
        break;
      case 2:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))= 1048576000;
        break;
      case 3:
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))= flt_C0000098;
        break;
      default:
        break;
    }
  }
  else
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))= 1031798784;
  }
  v5 = flt_C00000A4 / *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220C8 ))* *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))= v5;
  if ( v5 > v3 )
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))= v3;
  switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 95) )))
  {
    case 0:
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 0.0;
      break;
    case 1:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 998244352;
      break;
    case 2:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 1006632960;
      break;
    case 3:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 1015021568;
      break;
    case 4:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 1023410176;
      break;
    case 5:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 1031798784;
      break;
    case 6:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 1040187392;
      break;
    case 7:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))= 1048576000;
      break;
    default:
      break;
  }
  switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 96) )))
  {
    case 0:
      v3 = 0.0;
      goto LABEL_28;
    case 1:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))= 1015021568;
      break;
    case 2:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))= 1023410176;
      break;
    case 3:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))= 1031798784;
      break;
    case 4:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))= 1040187392;
      break;
    case 5:
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))= 1048576000;
      break;
    case 6:
      goto LABEL_28;
    case 7:
      v3 = 1.0;
LABEL_28:
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))= v3;
      break;
    default:
      break;
  }
  v11 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 129) ))* flt_C00000B8;
  v6 = sub_C004460F(v11);
  v7 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 133) ))* flt_C0000078;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 2 * v4 + 136) ))= v6;
  v12 = v7;
  v8 = sub_C004460F(v12);
  v9 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 137) ))* flt_C00000BC;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 2 * v4 + 144) ))= v8;
  v13 = v9;
  result = sub_C004460F(v13);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 2 * v4 + 152) ))= result;
  return result;
}
char sub_C0044BCB(char *a1)
{
  char result; 

  result = *a1;
  if ( *a1 != 0 )
  {
    if ( (result & 0x40) != 0 )
      sub_C0044C0E((uint32_t)(uintptr_t)a1);
    if ( *a1 < 0 )
      sub_C0044C64((uint32_t)(uintptr_t)a1);
    result = *a1;
    if ( (*a1 & 2) != 0 )
    {
      result = sub_C0044CAE((uint32_t)(uintptr_t)a1);
    }
    else if ( (result & 4) != 0 )
    {
      result = sub_C0044F93((uint32_t)(uintptr_t)a1);
    }
    *a1 = 0;
  }
  return result;
}
int sub_C0044C0E(int a1)
{
  int result; 
  int v2; 
  int v3; 
  double v4; 
  int v5; 

  result = a1;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1) ))!= 0 )
  {
    v2 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 9) ))+ 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1)));
    if ( v2 > 63 )
      v2 = 63;
  }
  else
  {
    v2 = 0;
  }
  v3 = dword_C00220C8;
  v4 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 20) ))+ 4 * v2)));
  v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 13) ))= v4;
  if ( v5 != 0 )
  {
    v5 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 9) ))+ 4 * v5;
    if ( v5 > 63 )
      v5 = 63;
  }
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 17) ))= flt_C00056DC[v5] * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 16)));
  return result;
}
int sub_C0044C64(int a1)
{
  int result; 
  int v2; 
  double v3; 
  int v4; 

  result = a1;
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 3)));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 3) ))!= 0 )
  {
    v2 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 9) ))+ 4 * v2;
    if ( v2 > 63 )
      v2 = 63;
  }
  v3 = flt_C00056DC[v2] * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 16)));
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 21) ))= v3;
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 25) ))= (double)v4 * flt_C00000C0 * flt_C00000C4;
  return result;
}
int sub_C0044CAE(int a1)
{
  int v1; 
  int v3; 
  double v4; 
  int v5; 
  double v6; 
  int v7; 
  int v8; 
  int v9; 
  int *v10; 
  int v11; 
  int i; 
  int result; 
  int v14; 
  int v15; 
  int v16; 

  v1 = dword_C00220C8;
  v3 = (a1 - dword_C00220C8 - 3888) / 37;
  v4 = (double)*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7) ))* dbl_C00000C8 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 4)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33) ))= v4;
  v5 = 1548 * v3 + v1 + 24;
  v14 = v5;
  switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6) )))
  {
    case 1:
      v6 = v4 + v4;
      goto LABEL_9;
    case 2:
      v6 = v4 * flt_C00000D4;
      goto LABEL_9;
    case 3:
      v6 = v4 * flt_C00000D8;
      goto LABEL_9;
    case 4:
      v6 = v4 * flt_C00000DC;
      goto LABEL_9;
    case 5:
      v6 = v4 * flt_C00000E0;
      goto LABEL_9;
    case 6:
      v6 = v4 * flt_C00000E4;
      goto LABEL_9;
    case 7:
      v6 = v4 * flt_C00000E8;
LABEL_9:
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33) ))= v6;
      break;
    default:
      break;
  }
  v7 = 0;
  v16 = 0;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5) ))!= 0 )
  {
    v15 = v5;
    do
    {
      sub_C0044633();
      sub_C0044E35(a1, v15, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6))), *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7))), *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33))));
      v8 = v15;
      v15 += 172;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 3) ))= 2;
      v9 = v14 - dword_C00220C8 + v7 - 24;
      v7 += 172;
      dword_C00220C0 |= 1 << (v9 / 172);
      ++v16;
    }
    while ( v7 < 1376 );
  }
  else
  {
    v10 = (int *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 3)));
    do
    {
      sub_C0044633();
      sub_C0044E35(a1, (int)v10 - 3, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6))), *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7))), *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33))));
      if ( *v10 >= 2 )
        *v10 = 1;
      ++v16;
      v10 += 43;
    }
    while ( v16 < 8 );
  }
  v11 = v14;
  for ( i = 6; i != 0; --i )
  {
    result = sub_C0044EFD(v11);
    v11 += 172;
  }
  return result;
}
int sub_C0044E35(int a1, int a2, int a3, int16_t a4, float a5)
{
  int v5; 

  sub_C0044E7F(a2, a5);
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67) ))= flt_C0003DB4[(int)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 2))))];
  v5 = 2 * a3;
  if ( (a4 & 0x100) != 0 )
    ++v5;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 9) ))= v5 >> 2;
  sub_C0044C0E(a1);
  return sub_C0044C64(a1);
}
int16_t sub_C0044E7F(int a1, float a2)
{
  int v3; 
  int v4; 
  double v5; 
  double v6; 
  char v8; 
  double v9; 
  int16_t result; 
  float v11; 
  float v12; 

  v3 = sub_C0044642(a1);
  v4 = sub_C0044676(a1);
  v5 = flt_C0022504[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1)))] * a2;
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 11) ))= v5;
  v6 = v5 * flt_C0000098;
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 15) ))= v6;
  if ( v6 < (double)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 23) )))
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 19) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 23)));
  else
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 19) ))= v6;
  v11 = v6 * flt_C00000B8;
  v9 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 19) ))* flt_C00000B8;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2 * v4 + 64) ))= (int)v11;
  v12 = v9;
  result = (int)v12;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2 * v4 + 56) ))= result;
  return result;
}
int sub_C0044EFD(int a1)
{
  int v1; 
  int v2; 
  double v3; 
  int result; 

  v1 = (a1 - dword_C00220C8 - 24) / 172;
  v2 = 37 * (v1 / 9) + dword_C00220C8 + 3888;
  v3 = (double)*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 84) ))* dbl_C00000F0 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 4)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 121) ))= v3;
  if ( v3 > flt_C0000098 )
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 121) ))= 0.0;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 5) ))!= 0 )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 105) ))= 2;
    dword_C00220C4 |= 1 << v1;
  }
  else if ( *(int *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 105) ))>= 2 )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 105) ))= 1;
  }
  result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 153)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 145) ))= flt_C0003DB4[(int)(result)];
  return result;
}
uint32_t sub_C0044F93(int a1)
{
  int v1; 
  double v2; 
  int v3; 
  double v4; 
  int i; 

  v1 = 1548 * ((a1 - dword_C00220C8 - 3888) / 37) + dword_C00220C8 + 24;
  sub_C0044573(1);
  v2 = (double)*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7) ))* dbl_C00000C8 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 4)));
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33) ))= v2;
  switch ( v3 )
  {
    case 1:
      v4 = v2 + v2;
      goto LABEL_9;
    case 2:
      v4 = v2 * flt_C00000D4;
      goto LABEL_9;
    case 3:
      v4 = v2 * flt_C00000D8;
      goto LABEL_9;
    case 4:
      v4 = v2 * flt_C00000DC;
      goto LABEL_9;
    case 5:
      v4 = v2 * flt_C00000E0;
      goto LABEL_9;
    case 6:
      v4 = v2 * flt_C00000E4;
      goto LABEL_9;
    case 7:
      v4 = v2 * flt_C00000E8;
LABEL_9:
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33) ))= v4;
      break;
    default:
      break;
  }
  for ( i = 8; i != 0; --i )
  {
    sub_C0044E35(a1, v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6))), *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7))), *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 33))));
    v1 += 172;
  }
  return sub_C0044573(0);
}
char sub_C004507F(int a1)
{
  char result; 

  result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))!= 0 )
  {
    if ( (result & 4) != 0 )
      sub_C00451BD(a1);
    if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))& 0x10) != 0 )
      sub_C0045127(a1);
    if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))& 0x40) != 0 )
      sub_C0044928(a1);
    result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
    if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))& 0x20) != 0 )
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 145) ))= flt_C0003DB4[(int)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 153))))];
    if ( (result & 2) != 0 )
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 67) ))= flt_C0003DB4[(int)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2))))];
    if ( (result & 1) != 0 )
      result = sub_C00450EC(a1);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))= 0;
  }
  return result;
}
int16_t sub_C00450EC(int a1)
{
  return sub_C0044E7F(a1, *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((37 * ((a1 - dword_C00220C8 - 24) / 172 / 9) + dword_C00220C8 + 3921))));
}
void sub_C0045127(int a1)
{
  double v2; 
  int v3; 
  double v4; 
  float v5; 

  v2 = (double)*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 84) ))* dbl_C00000F0 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 4)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7) ))= v2;
  if ( v2 > flt_C00000F8 )
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7) ))= 0.0;
  v5 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7) ))* flt_C00000B8;
  v3 = sub_C0044642(a1);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2 * sub_C0044676(a1) + 48) ))= (int)v5;
  v4 = (double)*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 84) ))* dbl_C00000F0 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 4)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 121) ))= v4;
  if ( v4 > flt_C0000098 )
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 121) ))= 0.0;
}
uint32_t *sub_C00451BD(int a1)
{
  int v1; 
  uint32_t *result; 

  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 87)));
  result = &dword_C001E08C[1025 * v1];
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 31) ))= (uint32_t)(uintptr_t)&dword_C0010A3C[1379 * v1];
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 39) ))= (uint32_t)(uintptr_t)result;
  return result;
}
int sub_C00451E8(char *a1, int a2, float a3)
{
  if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220C8 ))== flt_C00000FC )
    return -1;
  sub_C0044633();
  sub_C0044573(1);
  sub_C00470A0();
  sub_C0044573(0);
  byte_C0022460 = 0;
  while ( a2 > 0 )
  {
    if ( byte_C0022460 != 0 )
    {
      memset(a1, 0, 2 * a2);
      break;
    }
    if ( word_C002209C == 1 )
    {
      if ( byte_C00220A0 != 0 )
        sub_C0045E45((uint16_t *)a1, a2, a3);
      else
        sub_C00452C9((uint16_t *)a1, a2, a3);
    }
    else if ( word_C002209C == 2 )
    {
      if ( byte_C00220A0 != 0 )
        sub_C0046B6B((int16_t *)a1, a2, a3);
      else
        sub_C0045FA3((int16_t *)a1, a2, a3);
    }
    else
    {
      sub_C004462E();
    }
    a1 += 2 * a2;
    a2 = 0;
  }
  sub_C0044633();
  return 0;
}
uint32_t sub_C00452C9(uint16_t *a1, int a2, float a3)
{
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  float *v7; 
  int i; 
  double v10; 
  int v12; 
  int v13; 
  float v14; 

  v12 = 0;
  memset(dword_C00220D4, 0, 4 * a2);
  v3 = dword_C00220C8;
  v4 = dword_C00220C8 + 24;
  do
  {
    if ( (&byte_C00220A4)[v12 % 9] != 0 )
    {
      sub_C0044573(1);
      sub_C004544C(37 * ((v4 - dword_C00220C8 - 24) / 172 / 9) + dword_C00220C8 + 3888, v4, a2, a3);
      sub_C0044573(0);
      v3 = dword_C00220C8;
    }
    ++v12;
    v4 += 172;
  }
  while ( v12 < 18 );
  v13 = 0;
  v5 = v3 + 24;
  do
  {
    if ( (&byte_C00220B4)[v13 % 9] != 0 )
    {
      v6 = 37 * ((v5 - v3 - 24) / 172 / 9) + v3 + 3888;
      sub_C0044573(1);
      sub_C0045996(v6, v5, a2, a3);
      sub_C0044573(0);
      v3 = dword_C00220C8;
    }
    ++v13;
    v5 += 172;
  }
  while ( v13 < 18 );
  sub_C0044573(1);
  v7 = (float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220D4));
  if ( a2 - 1 >= 0 )
  {
    for ( i = a2; i != 0; --i )
    {
      if ( byte_C0022464 != 0 )
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))* flt_C0000100;
      v10 = *v7++ * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C));
      if ( v10 >= flt_C0000104 )
      {
        if ( v10 > flt_C0000108 )
          v10 = 1.0;
      }
      else
      {
        v10 = flt_C0000104;
      }
      v14 = v10 * flt_C0000078;
      *a1++ = (int)v14;
    }
  }
  return sub_C0044573(0);
}
int sub_C004544C(int a1, int a2, int a3, float a4)
{
  int result; 
  double v5; 
  double v6; 
  float *v7; 
  int i; 
  double v10; 
  double v11; 
  double v12; 
  double v13; 
  double v14; 
  double v15; 
  double v16; 
  float v17; 

  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result ))= COERCE_FLOAT(sub_C0045642(a1, a2, a4));
  if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result ))!= 0.0 )
    return result;
  if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))!= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67) )))
  {
    if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))>= (double)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67) )))
    {
      v6 = flt_C0022470 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71)));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))= v6;
      if ( v6 < *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67) )))
LABEL_7:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67)));
    }
    else
    {
      v5 = flt_C0022474 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71)));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))= v5;
      if ( v5 > *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67) )))
        goto LABEL_7;
    }
  }
  v7 = (float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220D4));
  if ( a3 - 1 >= 0 )
  {
    for ( i = a3; i != 0; --i )
    {
      v17 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 31) ))+ 4 * (int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 47) ))* flt_C0022480))
          ))* *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 27) ))+ 4 * (int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 51) ))* flt_C0022480))));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 168) ))= (*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 31) ))+ 4 * (int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 59) ))* flt_C0022480))
                            ))* *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 27) ))+ 4 * (int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 63) ))* flt_C0022480))
                            ))+ v17)
                           * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71)
                           ))* flt_C0003DB4[(int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75))))];
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 79)));
      v10 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 51) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 7)));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 51) ))= v10 - (double)(int)v10;
      v11 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 47) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 19)));
      if ( v11 > flt_C002246C )
        v11 = flt_C002246C;
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 47) ))= v11;
      v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 15)));
      if ( v12 >= flt_C002246C )
      {
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 47) ))= 0.0;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 51) ))= 0.0;
        v12 = v12 - (double)(int)v12;
      }
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43) ))= v12;
      v13 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 63) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 7)));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 63) ))= v13 - (double)(int)v13;
      v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 59) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 19)));
      if ( v14 > flt_C002246C )
        v14 = flt_C002246C;
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 59) ))= v14;
      v15 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 55) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 15)));
      if ( v15 >= flt_C002246C )
      {
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 59) ))= 0.0;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 63) ))= 0.0;
        v15 = v15 - (double)(int)v15;
      }
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 55) ))= v15;
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 83) ))!= 0 )
        v16 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 168)));
      else
        v16 = 0.0;
      *v7 = *v7 + v16;
      ++v7;
    }
  }
  result = *(int *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 55)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43) ))- (double)(int)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 55) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result ))- (double)(int)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result));
  return result;
}
int sub_C0045642(int a1, int a2, float a3)
{
  uint16_t *v3; 
  int v4; 
  int16_t v5; 
  double v6; 
  int v7; 
  double v8; 
  double v9; 
  double v10; 
  double v11; 
  int16_t v12; 
  double v13; 
  double v14; 
  double v15; 
  int v16; 
  double v17; 
  int16_t v19; 
  int v20; 
  int v21; 
  float v22; 
  float v23; 
  float v24; 
  float v25; 

  v3 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0044642(a2)));
  if ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3) ))!= 1 )
  {
    v4 = a1;
    switch ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3) )))
    {
      case 2:
        v5 = word_C002209C;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) ))= 1140850688;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 168) ))= 0.0;
        if ( v5 == 1 )
        {
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67)));
        }
        else if ( v5 == 2 )
        {
          v6 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67)));
          v7 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 239)));
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 71) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 67)));
          v8 = v6 * flt_C0000078;
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 243) ))= v7;
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 415) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 411)));
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 587) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 583)));
          v22 = v8;
          v9 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 243) ))* flt_C0000078;
          v3[20] = (int)v22;
          v23 = v9;
          v10 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 415) ))* flt_C0000078;
          v3[21] = (int)v23;
          v24 = v10;
          v11 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 587) ))* flt_C0000078;
          v3[22] = (int)v24;
          v25 = v11;
          v3[23] = (int)v25;
        }
        else
        {
          sub_C004462E();
        }
        v12 = word_C002209C;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3) ))= 3;
        if ( v12 == 1 )
        {
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 55) ))= 1056964608;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 63) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 51) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 47) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 59) ))= 1.0;
        }
        else if ( v12 == 2 )
        {
          v3[7] = -1;
          v3[6] = -1;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 63) ))= 0.0;
          v3[5] = -1;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 51) ))= 0.0;
          v3[4] = -1;
          v3[11] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 47) ))= 0.0;
          v3[10] = 0;
          v3[9] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 43) ))= 0.0;
          v13 = flt_C0000098;
          v3[8] = 0;
          v3[15] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 55) ))= v13;
          v3[14] = 0;
          v3[13] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 59) ))= 1.0;
          v3[12] = 0;
          v3[19] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 235) ))= 0.0;
          v3[18] = 0;
          v3[17] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 223) ))= 0.0;
          v3[16] = 0;
          v3[3] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 219) ))= 0.0;
          v3[2] = 0;
          v3[1] = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 215) ))= 0.0;
          *v3 = 0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 227) ))= v13;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 231) ))= 1.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 407) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 395) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 391) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 387) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 399) ))= v13;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 403) ))= 1.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 579) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 567) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 563) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 559) ))= 0.0;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 571) ))= v13;
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 575) ))= 1.0;
        }
        else
        {
          sub_C004462E();
        }
        break;
      case 3:
        break;
      case 4:
LABEL_20:
        v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 17) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75)));
        if ( v14 >= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 25) )))
        {
          if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 25) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 25) ))<= v14 + *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) )))
          {
            v16 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 25)));
            *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3) ))= 5;
            *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) ))= v16;
LABEL_23:
            *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 29) ))= 0.0;
            v17 = 0.0;
LABEL_26:
            *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 79) ))= v17;
            return 0;
          }
          v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 25)));
        }
LABEL_25:
        v17 = (v14 - *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75)))) * a3;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 29) ))= v17;
        goto LABEL_26;
      case 5:
        goto LABEL_23;
      default:
        return -1;
    }
    v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 13) ))* *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75)));
    if ( v14 >= flt_C0000108 )
      goto LABEL_25;
    v15 = v14 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75)));
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3) ))= 4;
    v14 = 0.0;
    if ( v15 > flt_C0000108 )
      goto LABEL_25;
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) ))= 0.0;
    goto LABEL_20;
  }
  v4 = a1;
  v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 21) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75)));
  if ( v14 < flt_C0000090 )
    goto LABEL_25;
  v19 = word_C002209C;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3) ))= 0;
  if ( v19 == 1 )
  {
    v21 = 1;
    v20 = (a2 - dword_C00220C8 - 24) / 172;
LABEL_32:
    dword_C00220C0 &= ~(v21 << v20);
    goto LABEL_33;
  }
  if ( v19 == 2 )
  {
    v21 = 15;
    v20 = (a2 - dword_C00220C8 - 24) / 172;
    goto LABEL_32;
  }
LABEL_33:
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 75) ))= 0.0;
  return -1;
}
int sub_C0045996(int a1, int a2, int a3, float a4)
{
  int result; 
  double v5; 
  double v6; 
  float *v7; 
  int v8; 
  long double v9; 
  double v10; 
  double v11; 
  double v12; 
  double v13; 
  double v14; 
  double v15; 
  double v16; 
  double v17; 
  int i; 

  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result ))= COERCE_FLOAT(sub_C0045BFA(a1, a2, a4));
  if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result ))!= 0.0 )
    return result;
  if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))!= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145) )))
  {
    if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))>= (double)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145) )))
    {
      v6 = flt_C0022470 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149)));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))= v6;
      if ( v6 < *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145) )))
LABEL_7:
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145)));
    }
    else
    {
      v5 = flt_C0022474 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149)));
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))= v5;
      if ( v5 > *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145) )))
        goto LABEL_7;
    }
  }
  v7 = (float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220D4));
  if ( a3 - 1 >= 0 )
  {
    for ( i = a3; i != 0; --i )
    {
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 96) ))!= 0 )
      {
        v8 = dword_C0000060 + dword_C000005C * *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 125)));
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 125) ))= v8;
        v9 = __FSCALE__((double)(int16_t)v8, flt_C0000054);
        v10 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 101)));
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 101) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 97)));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 97) ))= (v9 - *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 101)))) * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 129) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 101)));
        v11 = v10 + *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 133)));
        if ( v11 > flt_C002246C )
          v11 = flt_C002246C;
        v12 = (v11 + flt_C002246C) * flt_C0000058;
        v13 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 141) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 137)));
        if ( v13 > flt_C002246C )
          v13 = flt_C002246C;
        v14 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 141) ))- *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 137)));
        if ( v14 < flt_C0000050 )
          v14 = flt_C0000050;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 141) ))= v14 + (v13 - v14) * v12;
        v15 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 109)
                       ))+ 4 * (int)((*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))- (double)(int)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117)))) * flt_C0022480))
            ))* *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 141)));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 121)));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 154)));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 164) ))= v15 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))* flt_C0003DB4[(int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158))))];
      }
      else
      {
        v16 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 109)
                       ))+ 4 * (int)((*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))- (double)(int)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117)))) * flt_C0022480))));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 121)));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 154)));
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 164) ))= v16 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))* flt_C0003DB4[(int)(*(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158))))];
      }
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 163) ))!= 0 )
        v17 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 164)));
      else
        v17 = 0.0;
      *v7 = *v7 + v17;
      ++v7;
    }
  }
  result = *(int *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117)));
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result ))- (double)(int)*(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&result));
  return result;
}
int sub_C0045BFA(int a1, int a2, float a3)
{
  uint16_t *v3; 
  int16_t v5; 
  double v6; 
  int v7; 
  double v8; 
  double v9; 
  double v10; 
  double v11; 
  double v12; 
  double v13; 
  int v14; 
  double v15; 
  int16_t v17; 
  int v18; 
  bool v19; 
  int v20; 
  int v21; 
  float v22; 
  float v23; 
  float v24; 
  float v25; 

  v3 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0044642(a2)));
  if ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 105) ))!= 1 )
  {
    switch ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 105) )))
    {
      case 2:
        v5 = word_C002209C;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))= 1140850688;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 164) ))= 0.0;
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 117) ))= 0.0;
        if ( v5 == 1 )
        {
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145)));
        }
        else if ( v5 == 2 )
        {
          v6 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145)));
          v7 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 317)));
          *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 149) ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 145)));
          v8 = v6 * flt_C0000078;
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 321) ))= v7;
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 493) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 489)));
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 665) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 661)));
          v22 = v8;
          v9 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 321) ))* flt_C0000078;
          v3[60] = (int)v22;
          v23 = v9;
          v10 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 493) ))* flt_C0000078;
          v3[61] = (int)v23;
          v24 = v10;
          v11 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 665) ))* flt_C0000078;
          v3[62] = (int)v24;
          v25 = v11;
          v3[63] = (int)v25;
        }
        else
        {
          sub_C004462E();
        }
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 105) ))= 3;
        break;
      case 3:
        break;
      case 4:
LABEL_16:
        v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 17) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158)));
        if ( v12 >= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 25) )))
        {
          if ( *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 25) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 25) ))<= v12 + *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) )))
          {
            v14 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 25)));
            *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 105) ))= 5;
            *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))= v14;
LABEL_19:
            v15 = 0.0;
LABEL_22:
            *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 154) ))= v15;
            return 0;
          }
          v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 25)));
        }
LABEL_21:
        v15 = (v12 - *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158)))) * a3;
        goto LABEL_22;
      case 5:
        goto LABEL_19;
      default:
        return -1;
    }
    v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 13) ))* *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158)));
    if ( v12 >= flt_C0000108 )
      goto LABEL_21;
    v13 = v12 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158)));
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 105) ))= 4;
    v12 = 0.0;
    if ( v13 > flt_C0000108 )
      goto LABEL_21;
    *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))= 0.0;
    goto LABEL_16;
  }
  v12 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 21) ))+ *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158)));
  if ( v12 < flt_C0000090 )
    goto LABEL_21;
  v17 = word_C002209C;
  v18 = dword_C00220C8;
  v19 = word_C002209C == 1;
  *(float *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 158) ))= 0.0;
  if ( v19 )
  {
    v21 = 1;
    v20 = (a2 - v18 - 24) / 172;
LABEL_28:
    dword_C00220C4 &= ~(v21 << v20);
    goto LABEL_29;
  }
  if ( v17 == 2 )
  {
    v21 = 15;
    v20 = (a2 - v18 - 24) / 172;
    goto LABEL_28;
  }
LABEL_29:
  dword_C00220C4 &= ~(1 << ((a2 - v18 - 24) / 172));
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 105) ))= 0;
  return -1;
}
uint32_t sub_C0045E45(uint16_t *a1, int a2, float a3)
{
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  float *v7; 
  int i; 
  double v10; 
  int v12; 
  int v13; 
  float v14; 

  v12 = 18;
  memset(dword_C00220D4, 0, 4 * a2);
  v3 = dword_C00220C8 + 24;
  do
  {
    sub_C0044573(1);
    sub_C004544C(37 * ((v3 - dword_C00220C8 - 24) / 172 / 9) + dword_C00220C8 + 3888, v3, a2, a3);
    sub_C0044573(0);
    v3 += 172;
    --v12;
  }
  while ( v12 != 0 );
  v4 = dword_C00220C8;
  v13 = 18;
  v5 = dword_C00220C8 + 24;
  while ( 1 )
  {
    v6 = 37 * ((v5 - v4 - 24) / 172 / 9) + v4 + 3888;
    sub_C0044573(1);
    sub_C0045996(v6, v5, a2, a3);
    sub_C0044573(0);
    v5 += 172;
    if ( --v13 == 0 )
      break;
    v4 = dword_C00220C8;
  }
  sub_C0044573(1);
  v7 = (float *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00220D4));
  if ( a2 - 1 >= 0 )
  {
    for ( i = a2; i != 0; --i )
    {
      if ( byte_C0022464 != 0 )
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))* flt_C0000100;
      v10 = *v7++ * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C));
      if ( v10 >= flt_C0000104 )
      {
        if ( v10 > flt_C0000108 )
          v10 = 1.0;
      }
      else
      {
        v10 = flt_C0000104;
      }
      v14 = v10 * flt_C0000078;
      *a1++ = (int)v14;
    }
  }
  return sub_C0044573(0);
}
uint32_t sub_C0045FA3(int16_t *a1, int a2, float a3)
{
  int v3; 
  int v4; 
  int *v6; 
  float v8; 
  int *v9; 

  memset(dword_C0022294, 0, 4 * a2);
  v3 = dword_C00220C8;
  v4 = dword_C00220C8 + 24;
  if ( ((uint8_t)byte_C00220A6 | (uint8_t)(byte_C00220A7 | (&byte_C00220A4)[0] | byte_C00220A5)) != 0 )
  {
    sub_C0046279(dword_C00220C8 + 3888, dword_C00220C8 + 24, a2, a3);
    sub_C0046279(37 * ((v4 - dword_C00220C8 + 1524) / 172 / 9) + dword_C00220C8 + 3888, v4 + 1548, a2, a3);
    v3 = dword_C00220C8;
  }
  if ( ((uint8_t)byte_C00220AA | (uint8_t)(byte_C00220AB | byte_C00220A8 | byte_C00220A9)) != 0 )
  {
    sub_C0046279(37 * ((v4 - v3 + 664) / 172 / 9) + v3 + 3888, v4 + 688, a2, a3);
    sub_C0046279(37 * ((v4 - dword_C00220C8 + 2212) / 172 / 9) + dword_C00220C8 + 3888, v4 + 2236, a2, a3);
    v3 = dword_C00220C8;
  }
  if ( ((uint8_t)byte_C00220B6 | (uint8_t)(byte_C00220B7 | (&byte_C00220B4)[0] | byte_C00220B5)) != 0 )
  {
    sub_C00466F7(37 * ((v4 - v3 - 24) / 172 / 9) + v3 + 3888, v4, a2, a3);
    sub_C00466F7(37 * ((v4 - dword_C00220C8 + 1524) / 172 / 9) + dword_C00220C8 + 3888, v4 + 1548, a2, a3);
    v3 = dword_C00220C8;
  }
  if ( word_C00220B8 != 0 )
  {
    sub_C00466F7(37 * ((v4 - v3 + 664) / 172 / 9) + v3 + 3888, v4 + 688, a2, a3);
    sub_C00466F7(37 * ((v4 - dword_C00220C8 + 2212) / 172 / 9) + dword_C00220C8 + 3888, v4 + 2236, a2, a3);
  }
  sub_C0044573(1);
  v9 = dword_C0022294;
  if ( a2 - 1 >= 0 )
  {
    do
    {
      if ( byte_C0022464 != 0 )
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))* flt_C0000100;
      v6 = v9++;
      v8 = (double)*v6 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C));
      *a1++ = sub_C00445F0(v8);
      --a2;
    }
    while ( a2 != 0 );
  }
  return sub_C0044573(0);
}
uint32_t sub_C0046B6B(int16_t *a1, int a2, float a3)
{
  int v3; 
  int v4; 
  int *v5; 
  double v6; 
  int16_t v7; 
  int16_t *v8; 
  bool v9; 
  float v11; 
  int v12; 

  memset(dword_C0022294, 0, 4 * a2);
  v3 = dword_C00220C8 + 24;
  sub_C0044573(1);
  sub_C0046E1A(37 * ((v3 - dword_C00220C8 - 24) / 172 / 9) + dword_C00220C8 + 3888, v3, a2, a3);
  sub_C0046E1A(37 * ((v3 - dword_C00220C8 + 664) / 172 / 9) + dword_C00220C8 + 3888, v3 + 688, a2, a3);
  sub_C0046E1A(37 * ((v3 - dword_C00220C8 + 1524) / 172 / 9) + dword_C00220C8 + 3888, v3 + 1548, a2, a3);
  sub_C0046E1A(37 * ((v3 - dword_C00220C8 + 2212) / 172 / 9) + dword_C00220C8 + 3888, v3 + 2236, a2, a3);
  sub_C0044573(0);
  v4 = dword_C00220C8 + 24;
  sub_C0044573(1);
  sub_C0046F39(37 * ((v4 - dword_C00220C8 - 24) / 172 / 9) + dword_C00220C8 + 3888, v4, a2, a3);
  sub_C0046F39(37 * ((v4 - dword_C00220C8 + 664) / 172 / 9) + dword_C00220C8 + 3888, v4 + 688, a2, a3);
  sub_C0046F39(37 * ((v4 - dword_C00220C8 + 1524) / 172 / 9) + dword_C00220C8 + 3888, v4 + 1548, a2, a3);
  sub_C0046F39(37 * ((v4 - dword_C00220C8 + 2212) / 172 / 9) + dword_C00220C8 + 3888, v4 + 2236, a2, a3);
  sub_C0044573(0);
  sub_C0044573(1);
  v5 = dword_C0022294;
  if ( a2 - 1 >= 0 )
  {
    v12 = a2;
    do
    {
      if ( byte_C0022464 != 0 )
        *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))= *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C ))* flt_C0000100;
      v6 = (double)*v5++;
      v11 = v6 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C002245C));
      v7 = sub_C00445F0(v11);
      v8 = a1++;
      v9 = v12-- == 1;
      *v8 = v7;
    }
    while ( !v9 );
  }
  return sub_C0044573(0);
}
void sub_C004705E()
{
  byte_C0022460 = 1;
}
void sub_C0047066()
{
  byte_C0022464 = 1;
}
uint32_t sub_C00470A0()
{
  int v0; 
  int i; 
  int v2; 
  char *v3; 

  sub_C0044573(1);
  v0 = dword_C00220C8 + 24;
  for ( i = 18; i != 0; --i )
  {
    sub_C004507F(v0);
    v0 += 172;
  }
  v2 = 2;
  v3 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00220C8 + 3888)));
  do
  {
    sub_C0044BCB(v3);
    v3 += 37;
    --v2;
  }
  while ( v2 != 0 );
  return sub_C0044573(0);
}
int sub_C0047151(char a1)
{
  byte_C0000000 = a1;
  return 0;
}
int sub_C0047160()
{
  nullsub_4();
  return sub_C0047177(0, 1);
}
void nullsub_4()
{
  ;
}
int sub_C0047177(uint8_t a1, char a2)
{
  int result; 

  if ( a1 <= 1u && a2 == 1 )
    return sub_C004A5C6(NULL);
  return result;
}
void sub_C00471D7()
{
  ;
}
void sub_C00471DC()
{
  sub_C004463D();
}
char sub_C00471EA(int64_t a1)
{
  uint8_t v1; 
  int v3; 
  int v4; 
  int v5; 
  bool v6; 
  int v7; 
  uint8_t *v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  char v14; 

  v14 = 0;
  if ( BYTE1(a1) < 0x20u )
  {
    v1 = 2;
    while ( BYTE2(a1) < (unsigned int)(uint8_t)(&dword_C00228A8)[4 * v1]
         || BYTE2(a1) > (unsigned int)(uint8_t)dword_C00228AC[4 * v1] )
    {
      if ( ++v1 > 5u )
        goto LABEL_8;
    }
    v14 = 1;
LABEL_8:
    if ( v14 != 0 )
    {
      v3 = v1;
      v4 = dword_C00266E8;
      switch ( v3 )
      {
        case 2:
          v5 = dword_C00266E8 + 120 * BYTE1(a1);
          break;
        case 3:
          v5 = 120 * BYTE1(a1) + dword_C00266E8 + 41;
          break;
        case 4:
          v5 = 120 * BYTE1(a1) + dword_C00266E8 + 104;
          break;
        case 5:
          v5 = 120 * BYTE1(a1) + dword_C00266E8 + 108;
          break;
        default:
          v5 = HIDWORD(a1);
          break;
      }
      if ( BYTE2(a1) == 1 || BYTE2(a1) == 2 )
      {
        if ( HIBYTE(a1) != 0 )
          goto LABEL_28;
        v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 28) ))== 0;
      }
      else
      {
        if ( BYTE2(a1) != 3 || HIBYTE(a1) != 0 )
          goto LABEL_28;
        v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 27) ))== 0;
      }
      if ( v6 )
        return 1;
LABEL_28:
      v7 = BYTE2(a1) - (uint8_t)(&dword_C00228A8)[4 * v3];
      v8 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + v5) ))= BYTE3(a1);
      if ( BYTE1(a1) == *v8 )
      {
        v9 = BYTE1(a1);
        v10 = (int)&v8[345 * BYTE1(a1) + 2];
        if ( BYTE2(a1) > 4u )
        {
          if ( BYTE2(a1) > 0x35u )
          {
            if ( BYTE2(a1) > 0x59u )
            {
              switch ( BYTE2(a1) )
              {
                case 'Z':
                  LOBYTE(v9) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 341)));
                  sub_C0050732(v9);
                  break;
                case '\\':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 85) ))= BYTE3(a1);
                  sub_C005078C(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 341))));
                  break;
                case ']':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 86) ))= BYTE3(a1);
                  sub_C005086A(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 341))));
                  break;
                case '_':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 88) ))= BYTE3(a1);
                  sub_C0050927(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 341))));
                  break;
                case '`':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 89) ))= BYTE3(a1);
                  break;
                case 'a':
                  v13 = 120 * BYTE1(a1);
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v13 + v4 + 90) ))= BYTE3(a1);
                  LOBYTE(v13) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 342)));
                  sub_C00507CE(v13);
                  break;
                case 'c':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 92) ))= BYTE3(a1);
                  sub_C0050828(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 342))));
                  break;
                case 'd':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 93) ))= BYTE3(a1);
                  sub_C00508A8(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 342))));
                  break;
                case 'f':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 95) ))= BYTE3(a1);
                  sub_C0050965(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 342))));
                  break;
                default:
                  break;
              }
            }
            else
            {
              switch ( BYTE2(a1) )
              {
                case 'Y':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 82) ))= BYTE3(a1);
                  break;
                case 'M':
                  v12 = 120 * BYTE1(a1);
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + v4 + 70) ))= BYTE3(a1);
                  LOBYTE(v12) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 340)));
                  sub_C0050696(v12);
                  break;
                case 'O':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 72) ))= BYTE3(a1);
                  sub_C00506F0(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 340))));
                  break;
                case 'P':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 73) ))= BYTE3(a1);
                  sub_C00508E9(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 340))));
                  break;
                case 'R':
                  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 75) ))= BYTE3(a1);
                  sub_C00509A6(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 340))));
                  break;
                default:
                  break;
              }
            }
          }
          else if ( BYTE2(a1) == 53 )
          {
            if ( BYTE3(a1) == 0 )
              sub_C004D0E1(1);
          }
          else if ( BYTE2(a1) > 0x15u )
          {
            switch ( BYTE2(a1) )
            {
              case 0x1D:
                v11 = 120 * BYTE1(a1);
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + v4 + 29) ))= BYTE3(a1);
                LOBYTE(v11) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 339)));
                sub_C00509E4(v11);
                break;
              case 0x1F:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 31) ))= BYTE3(a1);
                sub_C0050A3E(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 339))));
                break;
              case 0x20:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 32) ))= BYTE3(a1);
                sub_C0050A80(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 339))));
                break;
              case 0x22:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 34) ))= BYTE3(a1);
                sub_C0050ABE(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 339))));
                break;
              case 0x23:
                LOWORD(v9) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 337)));
                sub_C0050538(v9);
                break;
              case 0x25:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 37) ))= BYTE3(a1);
                sub_C00505A0(*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 337))));
                break;
              case 0x26:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 38) ))= BYTE3(a1);
                sub_C00505EE(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 338))));
                break;
              case 0x28:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 40) ))= BYTE3(a1);
                sub_C0050642(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 338))));
                break;
              default:
                break;
            }
          }
          else if ( BYTE2(a1) == 21 )
          {
            sub_C0047C63(v4);
          }
          else if ( BYTE2(a1) > 0xEu )
          {
            switch ( BYTE2(a1) )
            {
              case 0x11u:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 17) ))= BYTE3(a1);
                break;
              case 0x12u:
                byte_C0042970 = BYTE3(a1);
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 18) ))= BYTE3(a1);
                break;
              case 0x13u:
                byte_C0042974 = BYTE3(a1);
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 19) ))= BYTE3(a1);
                break;
              case 0x14u:
                byte_C0042978 = BYTE3(a1);
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 20) ))= BYTE3(a1);
                break;
              default:
                break;
            }
          }
          else
          {
            switch ( BYTE2(a1) )
            {
              case 0xEu:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 14) ))= BYTE3(a1);
                byte_C004296C = BYTE3(a1);
                if ( BYTE3(a1) == 0 )
                  byte_C004296C = 64;
                sub_C00532D5();
                break;
              case 5u:
                sub_C004D0E1(0);
                sub_C005144C(SBYTE1(a1));
                break;
              case 7u:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 7) ))= BYTE3(a1);
                sub_C004797D(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))));
                break;
              case 8u:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 8) ))= BYTE3(a1);
                sub_C0053080(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))));
                break;
              case 0xBu:
                *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * BYTE1(a1) + v4 + 11) ))= BYTE3(a1);
                sub_C005327B();
                break;
              default:
                break;
            }
          }
        }
        else if ( BYTE2(a1) == 4 )
        {
          *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v10 ))= 0;
          sub_C004D0E1(0);
          if ( BYTE3(a1) < 0x10u )
            sub_C00520FC(SBYTE3(a1), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * BYTE3(a1) + dword_C003F374 + 12))));
        }
      }
      if ( BYTE2(a1) == 3 )
        sub_C0047930(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 3))));
      return v14;
    }
  }
  return 0;
}
char sub_C00476EC(int a1)
{
  char result; 
  char v2; 
  uint8_t v3; 
  char v4; 
  char v5; 
  uint8_t v6[4]; 
  int v7; 
  uint8_t v8; 
  uint8_t v9; 
  char v10; 
  char v11; 
  uint8_t v13; 

  LOBYTE(v7) = HIBYTE(a1);
  if ( HIBYTE(a1) > 0xFu )
    LOBYTE(v7) = 127;
  v6[3] = 76;
  v6[1] = BYTE1(a1);
  v6[2] = a1;
  result = BYTE2(a1);
  v6[0] = BYTE2(a1);
  if ( BYTE2(a1) < 0x10u )
  {
    v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
    v13 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((BYTE2(a1) + dword_C00266E0)));
    v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 25)));
    v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 24)));
    v11 = v2;
    result = sub_C0049BAA(v6);
    if ( result == 1 )
    {
      sub_C004D0E1(0);
      v5 = v7;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6[0] + dword_C00266E0) ))= v7;
      if ( (uint8_t)sub_C0049BDC(v5) != 0 )
      {
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((uint8_t)v7 + dword_C003DCD0 + 2) ))|= 2u;
        sub_C00471DC();
        sub_C00471DC();
        sub_C00471DC();
        sub_C00471DC();
        sub_C00471DC();
        sub_C00471DC();
        sub_C004CFE4(0);
      }
      else
      {
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * v8 + dword_C00266F4 + 4) ))!= 0 )
        {
          sub_C00471DC();
          sub_C00471DC();
          sub_C00471DC();
          sub_C00471DC();
          sub_C00471DC();
          sub_C00471DC();
        }
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((uint8_t)v7 + dword_C003DCD0 + 2) ))&= ~2u;
        sub_C004CFE4(1);
      }
      return sub_C004A474(v7);
    }
    else if ( result == 2 )
    {
      sub_C004D0E1(0);
      if ( v13 != (uint8_t)v7 )
      {
        v3 = v6[0];
        while ( 1 )
        {
          v10 = ++v3;
          if ( v3 >= v9 )
            break;
          v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + dword_C00266E0)));
          if ( v4 == v13 )
          {
            if ( v3 == v11 )
            {
              if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * v8 + dword_C00266F4 + 4) ))!= 0 )
              {
                sub_C00471DC();
                sub_C00471DC();
                sub_C00471DC();
                sub_C00471DC();
                sub_C00471DC();
                sub_C00471DC();
              }
              *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v13 + dword_C003DCD0 + 2) ))&= ~2u;
              sub_C004CFE4(1);
              break;
            }
          }
          else if ( v4 == (uint8_t)v7 && v3 == v11 )
          {
            *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((uint8_t)v7 + dword_C003DCD0 + 2) ))|= 2u;
            sub_C00471DC();
            sub_C00471DC();
            sub_C00471DC();
            sub_C00471DC();
            sub_C00471DC();
            sub_C00471DC();
            sub_C004CFE4(0);
            v3 = v10;
          }
        }
      }
      result = v6[0];
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6[0] + dword_C00266E0) ))= v7;
    }
  }
  return result;
}
int sub_C0047930(int a1, int a2)
{
  int v2; 
  uint8_t *v3; 
  int result; 

  v2 = 345 * (uint8_t)a1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * (uint8_t)a1 + dword_C00266E8 + 3) ))= a2;
  v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + dword_C00266F0 + 3) ))|= 0x80u;
  result = (int)&v3[v2 + 3];
  if ( (uint8_t)a1 == *v3 )
  {
    sub_C004D0E1(0);
    return sub_C0051CC2(a1, a2);
  }
  return result;
}
int sub_C004797D(uint8_t a1)
{
  int result; 
  int v2; 
  uint8_t *v3; 
  char v4; 
  char v5; 
  char v6; 

  result = dword_C00266F0;
  if ( a1 == *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 )))
  {
    sub_C004D0E1(0);
    v2 = a1;
    v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * a1)));
    v5 = v3[1];
    v6 = v3[2];
    v4 = v3[3];
    if ( v3[7] != 0 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + v2 + 2) ))|= 1u;
      return sub_C004CFE4(0);
    }
    else
    {
      result = sub_C0049EE6(v5, v6);
      if ( (uint8_t)result == 1 )
      {
        result = sub_C0049E75(v5, v6, v4);
        if ( (uint8_t)result != 0xFF )
        {
          *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + v2 + 2) ))&= ~1u;
          return sub_C004CFE4(1);
        }
      }
    }
  }
  return result;
}
int sub_C0047A14(uint8_t *a1)
{
  uint8_t v1; 
  int result; 
  int v3; 

  v1 = a1[2];
  if ( v1 <= 6u )
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + dword_C00266E4) ))= a1[3];
  result = v1;
  if ( v1 != 0 )
  {
    switch ( v1 )
    {
      case 3u:
      case 6u:
        v3 = dword_C00266F0;
        LOBYTE(v3) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
        return sub_C0053080(v3);
      case 4u:
        return sub_C0047A9F(a1[3]);
      default:
        result = v1 - 126;
        if ( v1 == 126 )
        {
          if ( a1[7] == 0 )
          {
            result = dword_C002299C;
            if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 29) ))== 1 )
            {
              sub_C004A166();
              sub_C004A191();
              sub_C0047AB5();
              result = dword_C003DCD0;
              *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCD0 ))= 0;
            }
          }
        }
        else
        {
          result = v1 - 127;
          if ( v1 == 127 )
            return sub_C0047AB5();
        }
        break;
    }
  }
  return result;
}
int sub_C0047A9F(char a1)
{
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 4) ))= a1;
  return sub_C005327B();
}
int sub_C0047AB5()
{
  uint8_t v0; 
  bool v1; 
  uint8_t *v2; 
  int v4; 
  char i; 
  char j; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  LOBYTE(v4) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  sub_C004D0E1(0);
  sub_C004CCE0();
  sub_C004A1B9();
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCD0 ))= 0;
  v1 = (uint8_t)sub_C0049BDC(v4) == 0;
  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + v0 + 2)));
  if ( v1 )
  {
    *v2 &= ~2u;
    sub_C004CFE4(1);
  }
  else
  {
    *v2 |= 2u;
    sub_C004CFE4(0);
  }
  for ( i = 0; (uint8_t)i < 0x10u; ++i )
  {
    sub_C00522AE(i);
    sub_C0052486(i, 1);
  }
  sub_C00524F0();
  for ( j = 0; (uint8_t)j < 0x20u; ++j )
    sub_C005144C(j);
  sub_C0053063();
  sub_C0048474((uint8_t *)sg_host_ptr(dword_C00228A4));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))= 0;
  return sub_C0047930(v4, 0);
}
uint8_t *sub_C0047B71()
{
  uint8_t v0; 
  bool v1; 
  uint8_t *v2; 
  uint8_t *result; 
  int k; 
  int v5; 
  char i; 
  char j; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  LOBYTE(v5) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  sub_C004D0E1(0);
  sub_C004CCE0();
  sub_C004A1B9();
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCD0 ))= 1;
  v1 = (uint8_t)sub_C0049BDC(v5) == 0;
  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + dword_C003DCD0 + 2)));
  if ( v1 )
  {
    *v2 &= ~2u;
    sub_C004CFE4(1);
  }
  else
  {
    *v2 |= 2u;
    sub_C004CFE4(0);
  }
  for ( i = 0; (uint8_t)i < 0x10u; ++i )
  {
    sub_C00522AE(i);
    sub_C0052486(i, 1);
  }
  sub_C00524F0();
  for ( j = 0; (uint8_t)j < 0x20u; ++j )
    sub_C005144C(j);
  sub_C0053063();
  sub_C0048474((uint8_t *)sg_host_ptr(dword_C00228A4));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))= 0;
  sub_C0047930(v5, 0);
  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 48)));
  for ( k = 32; k != 0; --k )
  {
    result[9] = 0;
    *result = 0;
    result += 120;
  }
  return result;
}
int sub_C0047C45(uint8_t a1, char a2)
{
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * a1 + dword_C00266E8 + 21) ))= a2;
  return sub_C0047C63(a2);
}
int16_t sub_C0047C63()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int16_t result; 
  char v5; 

  v5 = 0;
  v0 = 0;
  v1 = 4;
  do
  {
    HIWORD(v2) = HIWORD(dword_C00266F8);
    v3 = dword_C00266F8 + v0;
    LOWORD(v2) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v0 + 41)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 33) ))= (uint8_t)sub_C0053FAC(v5, 2, v2);
    LOBYTE(result) = sub_C0053D21(v5++, 2, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 33))));
    v0 += 92;
    result = (uint8_t)result;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v1 + 45) ))= (uint8_t)result;
    v1 += 92;
  }
  while ( (uint8_t)v5 < 2u );
  return result;
}
int sub_C0047CCA(uint8_t a1, char a2)
{
  int result; 

  result = 120 * a1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266E8 + 22) ))= a2;
  return result;
}
int sub_C0047CE3(uint8_t a1, char a2)
{
  int result; 

  result = 120 * a1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266E8 + 23) ))= a2;
  return result;
}
int sub_C0047CFD(int a1)
{
  int result; 

  byte_C0022830 = a1;
  if ( (uint8_t)a1 == 0xFE )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 116) ))|= 0x80u;
  }
  else if ( (uint8_t)a1 != 0xFF )
  {
    sub_C00484A0(a1);
  }
  result = dword_C00228A4;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 115) ))= 80;
  return result;
}
int sub_C0047D39()
{
  sub_C004462E(); return 0;
}
void sub_C0047D49()
{
  sub_C004462E();
}
uint8_t *sub_C0047D55()
{
  uint8_t *result; 
  char v1; 
  char v2; 
  char v3; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 4 )
  {
    v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17)));
    BYTE2(dword_C0022894) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
    BYTE1(dword_C0022894) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2)));
    v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
    HIWORD(dword_C0022894) = BYTE2(dword_C0022894);
    LOBYTE(dword_C0022894) = v3;
    word_C0022898 = 0;
    if ( v2 == 5 )
    {
      if ( dword_C0022894 == 126 )
      {
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17) ))= 12;
      }
      else if ( dword_C0022894 == 127 )
      {
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17) ))= 13;
      }
    }
    result[18] = 5;
    result[15] = 1;
    result[16] = 2;
  }
  else if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 5 )
  {
    v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17)));
    if ( v1 == 5 || v1 == 10 )
      sub_C0048960(&dword_C0022894, 17, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))));
    else
      sub_C0048960(&dword_C0022894, 33, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))));
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4));
    LOBYTE(dword_C0022894) = dword_C0022894 + 1;
    ++word_C0022898;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 15) ))= 1;
  }
  else
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  }
  return result;
}
int sub_C0047E0C()
{
  int result; 
  uint8_t v1; 

  result = dword_C002299C;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 30) ))== 1 )
  {
    v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17)));
    if ( v1 == 0 )
      return (uint32_t)(uintptr_t)sub_C00482A7(&dword_C0022894, (uint8_t *)sg_host_ptr(dword_C00228A4), (uint8_t *)&word_C003F364);
    if ( v1 > 0x11u )
    {
      if ( v1 == 127 )
      {
        sub_C004F621((uint8_t *)sg_host_ptr(dword_C00228A4));
LABEL_25:
        result = dword_C00228A4;
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 1 )
          return sub_C0048540();
        return result;
      }
      if ( v1 <= 0x91u || v1 > 0x94u && v1 != 150 )
        goto LABEL_25;
    }
    else if ( v1 != 17 )
    {
      switch ( v1 )
      {
        case 1u:
          sub_C004817A();
          break;
        case 2u:
          sub_C0048247();
          break;
        case 3u:
          sub_C00481C0();
          break;
        case 4u:
        case 5u:
          sub_C0047D55();
          break;
        case 6u:
        case 7u:
          sub_C0047F57();
          break;
        case 8u:
        case 9u:
          if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 31) ))== 1 )
            sub_C0048066();
          break;
        case 0xAu:
        case 0xBu:
          if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 31) ))== 1 )
            sub_C00480CB();
          break;
        case 0xCu:
          sub_C0048130();
          break;
        case 0xDu:
          sub_C0048155();
          break;
        default:
          goto LABEL_25;
      }
      goto LABEL_25;
    }
    sub_C004F60F((uint32_t)(uintptr_t)&dword_C0022894, dword_C00228A4);
    goto LABEL_25;
  }
  return result;
}
int sub_C0047F18()
{
  char v0; 
  char v1; 
  int result; 

  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 30) ))== 1 )
  {
    v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18)));
    if ( v0 != 2 )
    {
      v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17)));
      if ( v1 != 0 && (v1 != 4 && v1 != 5 || v0 != 5) )
        sub_C0048540();
    }
  }
  result = dword_C00228A4;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 18) ))= 0;
  return result;
}
uint8_t *sub_C0047F57()
{
  uint8_t *result; 
  char v1; 
  char v2; 
  char v3; 
  char v4; 
  char v5; 
  char v6; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4));
  switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) )))
  {
    case 4:
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
      HIBYTE(word_C0022898) = 0;
      BYTE2(dword_C0022894) = v5;
      BYTE1(dword_C0022894) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2)));
      v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 5;
      result[15] = 1;
      LOBYTE(dword_C0022894) = v6;
      LOBYTE(word_C0022898) = v6;
      result[16] = 2;
      break;
    case 5:
      if ( word_C002288C != 0 )
      {
        v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17) ))== 7 )
          sub_C0048960(&dword_C0022894, 18, v3);
        else
          sub_C0048960(&dword_C0022894, 34, v3);
        result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4));
      }
      v4 = result[1];
      LOBYTE(dword_C0022894) = dword_C0022894 + 1;
      ++word_C0022898;
      byte_C0022890 += v4;
      if ( --word_C002288C == 0 )
        result[18] = 7;
      result[15] = 1;
      break;
    case 6:
      v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
      v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 4;
      result[15] = 1;
      result[16] = 4;
      word_C002288C = (v2 & 0x7F) + ((v1 & 0x7F) << 7);
      byte_C0022890 = v1 + v2;
      break;
    case 7:
      byte_C0022890 += *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= ((byte_C0022890 & 0x7F) == 0) + 1;
      break;
    default:
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
      break;
  }
  return result;
}
int sub_C0048066()
{
  int result; 
  char v1; 
  int v2; 

  result = dword_C00228A4;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17)));
  if ( v1 == 8 )
  {
    LOBYTE(v2) = 5;
  }
  else if ( v1 == 9 )
  {
    LOBYTE(v2) = 4;
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 4 )
  {
    HIBYTE(v2) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v2 ))+ 1) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
    sub_C00487D3(v2, 0);
    result = dword_C00228A4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
  }
  else
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  }
  return result;
}
int sub_C00480CB()
{
  int result; 
  char v1; 
  int v2; 

  result = dword_C00228A4;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 17)));
  if ( v1 == 10 )
  {
    LOBYTE(v2) = 7;
  }
  else if ( v1 == 11 )
  {
    LOBYTE(v2) = 6;
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 4 )
  {
    HIBYTE(v2) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v2 ))+ 1) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
    sub_C00487D3(v2, 0);
    result = dword_C00228A4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
  }
  else
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  }
  return result;
}
int sub_C0048130()
{
  int result; 

  result = dword_C00228A4;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))!= 5 || *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1) ))!= 0 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  }
  else
  {
    sub_C00489A4();
    result = dword_C00228A4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
  }
  return result;
}
int sub_C0048155()
{
  int result; 

  result = dword_C00228A4;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))!= 5 || *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1) ))!= 0 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  }
  else
  {
    sub_C00489D4();
    result = dword_C00228A4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
  }
  return result;
}
int sub_C004817A()
{
  int result; 
  int v1; 

  result = dword_C00228A4;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 3 )
  {
    LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 4)));
    BYTE1(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
    BYTE2(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2)));
    HIBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
    if ( v1 == 2122254593 )
    {
      sub_C0048A04();
      result = dword_C00228A4;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
    }
    else
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
    }
  }
  return result;
}
int sub_C00481C0()
{
  int result; 
  int v1; 

  result = dword_C00228A4;
  HIBYTE(v1) = 0;
  switch ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) )))
  {
    case 3:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
      BYTE1(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2)));
      BYTE2(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
      if ( v1 == 3145728 )
      {
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 5;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 15) ))= 1;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 16) ))= 3;
        return result;
      }
      break;
    case 5:
      LOWORD(result) = (uint8_t)((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2) ))& 0xF) + 16 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))));
      sub_C0048A34(10 * (result + 6528));
      result = dword_C00228A4;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 7;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 15) ))= 1;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 16) ))= 2;
      return result;
    case 7:
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
      return result;
    default:
      break;
  }
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  return result;
}
int sub_C0048247()
{
  int result; 
  int v1; 

  result = dword_C00228A4;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 3 )
  {
    HIBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
    BYTE2(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2)));
    BYTE1(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 3)));
    LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 4)));
    if ( v1 == 2139030529 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 5;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 15) ))= 1;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 16) ))= 3;
      return result;
    }
  }
  else if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))== 5 )
  {
    sub_C0048B11(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2))));
    result = dword_C00228A4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 2;
    return result;
  }
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 18) ))= 1;
  return result;
}
uint8_t *sub_C00482A7(uint32_t *a1, uint8_t *a2, uint8_t *a3)
{
  uint8_t *result; 
  uint8_t v4; 
  char v5; 
  unsigned int v6; 
  unsigned int v7; 
  char v8; 

  result = a2;
  v4 = a2[1];
  HIWORD(v7) = v4;
  LOBYTE(v7) = a2[3];
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C ))== 127 )
  {
    v5 = a2[2];
  }
  else
  {
    v8 = a2[2];
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C ))!= (v8 & 0xF) )
      return result;
    v5 = v8;
  }
  BYTE1(v7) = v5 & 0xF0;
  if ( v4 == 67 )
  {
    v6 = v7;
    LOBYTE(v6) = 0;
    if ( v6 == 4407296 )
    {
      result[17] = -106;
      result[18] = 13;
      *a3 = v7;
      result[15] = 1;
      result[16] = 2;
    }
    else
    {
      if ( v7 <= 0x43005D )
      {
        if ( v7 == 4391005 )
        {
          result[17] = 6;
          *a1 = 0;
        }
        else
        {
          if ( v7 != 4390988 )
            return result;
          result[17] = 7;
          *a1 = 0;
        }
        result[18] = 6;
LABEL_17:
        result[15] = 1;
        result[16] = 3;
        return result;
      }
      if ( v7 > 0x431027 )
      {
        switch ( v7 )
        {
          case 0x43104Cu:
            result[17] = 5;
            break;
          case 0x43104Eu:
            result[17] = 17;
            break;
          case 0x43105Du:
            result[17] = 4;
            break;
          case 0x43204Cu:
            result[17] = 10;
            break;
          case 0x43204Eu:
            result[17] = -110;
            break;
          case 0x43205Du:
            result[17] = 11;
            break;
          case 0x43304Cu:
            result[17] = 8;
            break;
          case 0x43304Eu:
            result[17] = -109;
            break;
          case 0x43304Fu:
            result[17] = -108;
            break;
          case 0x43305Du:
            result[17] = 9;
            break;
          default:
            return result;
        }
        result[18] = 4;
      }
      else
      {
        if ( v7 != 4395047 )
        {
          if ( v7 != 4395032 )
            return result;
          result[17] = 127;
          result[18] = 5;
          goto LABEL_17;
        }
        result[17] = 3;
        result[18] = 3;
      }
      result[15] = 1;
      result[16] = 4;
    }
  }
  else
  {
    if ( v4 == 126 )
    {
      result[17] = 1;
    }
    else
    {
      if ( v4 != 127 )
        return result;
      result[17] = 2;
    }
    result[18] = 3;
    result[16] = 5;
  }
  return result;
}
int sub_C0048431()
{
  return (uint32_t)(uintptr_t)sub_C0048474((uint8_t *)sg_host_ptr(dword_C00228A4));
}
int sub_C0048442()
{
  return (uint32_t)(uintptr_t)sub_C0048474((uint8_t *)sg_host_ptr(dword_C00228A4));
}
uint16_t *sub_C004844F()
{
  uint16_t *result; 
  int i; 

  result = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 51)));
  for ( i = 16; i != 0; --i )
  {
    *(result - 16) = 0;
    *result = 32639;
    result[16] = -129;
    ++result;
  }
  return result;
}
uint16_t *sub_C0048474(uint8_t *a1)
{
  uint16_t *result; 

  a1[17] = 0;
  a1[18] = 0;
  result = sub_C004844F();
  a1[16] = -1;
  a1[115] = 0;
  a1[116] = 0;
  a1[15] = 0;
  a1[117] = 32;
  return result;
}
int sub_C00484A0(int a1)
{
  int result; 

  if ( (uint8_t)a1 >= 0xF8u )
    return sub_C00484CE(a1);
  sub_C00484EE(a1);
  result = dword_C00228A4;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 16) ))<= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 15) )))
    return sub_C00485EB();
  return result;
}
int sub_C00484CE(uint8_t a1)
{
  int result; 

  if ( a1 == 248 )
    return sub_C004D5A2();
  result = a1 - 250;
  if ( a1 == 250 )
    return sub_C004D4BB();
  return result;
}
uint8_t *sub_C00484EE(char a1)
{
  int v1; 
  uint8_t *result; 
  int v3; 
  uint8_t v4; 

  if ( a1 >= 0 )
  {
    v3 = dword_C00228A4;
    v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 15)));
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 15)));
    if ( v4 >= 0xFu )
      *result = v4 - 1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + (uint8_t)(*result)++) ))= a1;
  }
  else
  {
    v1 = dword_C00228A4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4 ))= a1;
    if ( a1 == -16 )
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 17) ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 15) ))= 1;
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0048552(a1)));
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 16) ))= (uint8_t)result;
  }
  return result;
}
int sub_C0048540()
{
  int result; 

  result = dword_C00228A4;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 16) ))= -1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 17) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 18) ))= 0;
  return result;
}
char sub_C0048552(uint8_t a1)
{
  char result; 

  if ( a1 >= 0xF0u )
  {
    switch ( a1 )
    {
      case 0xF0u:
        result = 4;
        break;
      case 0xF1u:
      case 0xF3u:
      case 0xF5u:
        return 2;
      case 0xF2u:
        return 3;
      case 0xF4u:
      case 0xF6u:
      case 0xF7u:
      case 0xF8u:
      case 0xF9u:
      case 0xFAu:
      case 0xFBu:
      case 0xFCu:
      case 0xFDu:
      case 0xFEu:
      case 0xFFu:
        result = 1;
        break;
    }
  }
  else
  {
    switch ( a1 & 0xF0 )
    {
      case 128:
      case 144:
      case 160:
      case 176:
      case 224:
        return 3;
      case 192:
      case 208:
        return 2;
      default:
        return -1;
    }
  }
  return result;
}
char sub_C00485EB()
{
  int v0; 
  char v1; 
  uint8_t v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 

  v0 = dword_C00228A4;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4));
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00228A4 ))< 0xF0u )
    v2 &= 0xF0u;
  if ( v2 > 0x90u )
  {
    if ( v2 <= 0xB0u )
    {
      if ( v2 != 176 )
      {
        if ( v2 != 160 || (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 118) ))& 1) != 1 && (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F36C + 118) ))& 1) != 1 )
          goto LABEL_39;
        sub_C004A032((uint8_t *)sg_host_ptr(dword_C00228A4));
        goto LABEL_38;
      }
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C00487E5(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2))));
        goto LABEL_38;
      }
      return v0;
    }
    v3 = v2 - 192;
    if ( v3 == 0 )
    {
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C0048850(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))));
        goto LABEL_38;
      }
      return v0;
    }
    v4 = v3 - 16;
    if ( v4 == 0 )
    {
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C004881C(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))));
        goto LABEL_38;
      }
      return v0;
    }
    v5 = v4 - 16;
    if ( v5 == 0 )
    {
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C0048884(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2))));
        goto LABEL_38;
      }
      return v0;
    }
    v6 = v5 - 16;
    if ( v6 == 0 )
    {
      LOBYTE(v0) = dword_C002299C;
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
        LOBYTE(v0) = sub_C0047E0C();
      return v0;
    }
    v7 = v6 - 2;
    if ( v7 == 0 )
    {
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C00488BB(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2))));
        goto LABEL_38;
      }
      return v0;
    }
    v8 = v7 - 3;
    if ( v8 == 0 )
    {
      LOBYTE(v0) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))= v0;
      return v0;
    }
    if ( v8 == 2 )
    {
      LOBYTE(v0) = dword_C002299C;
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C0047F18();
        LOBYTE(v0) = dword_C00228A4;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 16) ))= -1;
      }
      return v0;
    }
    goto LABEL_39;
  }
  if ( v2 != 144 )
  {
    if ( v2 == 128 )
    {
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
      {
        sub_C0048929(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2))));
LABEL_38:
        v0 = dword_C00228A4;
        goto LABEL_39;
      }
      return v0;
    }
LABEL_39:
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 15) ))= 1;
    return v0;
  }
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))& 0xFE) == 0 )
  {
    sub_C00488F2(v1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 1))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2))));
    goto LABEL_38;
  }
  return v0;
}
int sub_C00487A7(int a1)
{
  int result; 
  char v2; 
  char v3; 
  char v4; 

  result = a1;
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 115)));
  if ( v2 != 0 )
  {
    v3 = v2 - 1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 115) ))= v3;
    if ( v3 == 0 )
    {
      v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 116)));
      if ( v4 < 0 )
      {
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 116) ))= v4 & 0x7F;
        return sub_C004D0E1(1);
      }
    }
  }
  return result;
}
int sub_C00487D3(int a1, int a2)
{
  return sub_C0048B44(a1, a2);
}
int sub_C00487E5(char a1, char a2, uint8_t a3)
{
  int v4; 

  LOBYTE(v4) = a1;
  BYTE1(v4) = a2;
  HIWORD(v4) = a3;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C004881C(char a1, uint8_t a2)
{
  int v3; 

  LOBYTE(v3) = a1;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v3 ))+ 1) ))= a2;
  HIBYTE(v3) = 0;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v3) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C0048850(char a1, uint8_t a2)
{
  int v3;  

  LOBYTE(v3) = a1;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v3 ))+ 1) ))= a2;
  HIBYTE(v3) = 0;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v3) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C0048884(char a1, char a2, uint8_t a3)
{
  int v4; 

  LOBYTE(v4) = a1;
  BYTE1(v4) = a2;
  HIWORD(v4) = a3;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C00488BB(char a1, char a2, uint8_t a3)
{
  int v4; 

  LOBYTE(v4) = a1;
  BYTE1(v4) = a2;
  HIWORD(v4) = a3;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C00488F2(char a1, char a2, uint8_t a3)
{
  int v4; 

  LOBYTE(v4) = a1;
  BYTE1(v4) = a2;
  HIWORD(v4) = a3;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C0048929(char a1, char a2, uint8_t a3)
{
  int v4; 

  LOBYTE(v4) = a1;
  BYTE1(v4) = a2;
  HIWORD(v4) = a3;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(0) << 32))); return 0;
}
int sub_C0048960(uint8_t *a1, char a2, char a3)
{
  int v4; 
  int v5; 

  LOBYTE(v4) = a1[2];
  BYTE1(v4) = a1[1];
  BYTE2(v4) = *a1;
  HIBYTE(v4) = a3;
  LOBYTE(v5) = a2;
  BYTE1(v5) = a1[5];
  HIWORD(v5) = (uint8_t)a1[4];
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(v5) << 32))); return 0;
}
int sub_C00489A4()
{
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(8257536) | ((uint64_t)(uint32_t)(16) << 32))); return 0;
}
int sub_C00489D4()
{
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(8323072) | ((uint64_t)(uint32_t)(16) << 32))); return 0;
}
int sub_C0048A04()
{
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(126) | ((uint64_t)(uint32_t)(64) << 32))); return 0;
}
int sub_C0048A34(int16_t a1)
{
  int v2; 
  int v3; 
  int v4; 

  if ( a1 >= 0 )
  {
    if ( a1 > 2047 )
      a1 = 2047;
  }
  else
  {
    a1 = 0;
  }
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(0) | ((uint64_t)(uint32_t)(16) << 32)));
  LOWORD(v2) = 0;
  BYTE2(v2) = 1;
  HIBYTE(v2) = HIBYTE(a1) & 0xF;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v2) | ((uint64_t)(uint32_t)(16) << 32)));
  LOWORD(v3) = 0;
  BYTE2(v3) = 2;
  HIBYTE(v3) = (uint8_t)a1 >> 4;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v3) | ((uint64_t)(uint32_t)(16) << 32)));
  LOWORD(v4) = 0;
  BYTE2(v4) = 3;
  HIBYTE(v4) = a1 & 0xF;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(16) << 32))); return 0;
}
int sub_C0048B11(char a1)
{
  int v2; 

  LOWORD(v2) = 0;
  BYTE2(v2) = 4;
  HIBYTE(v2) = a1;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v2) | ((uint64_t)(uint32_t)(16) << 32))); return 0;
}
int sub_C0048B44(int a1, int a2)
{
  int result; 

  result = a1;
  if ( (char)a1 > 4 && (uint8_t)a1 <= 8u )
    return sub_C0048F1C(a1, a2);
  return result;
}
bool sub_C0048F70(uint8_t a1)
{
  return (a1 & *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C0022998 + 259)))) != 0;
}
void sub_C0048F8A(char a1, int a2, char a3)
{
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + (uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 256))))++) ))= a1;
  if ( a3 == 0 )
    sub_C0047D49();
}
void sub_C0048FD0(char a1, int a2, char a3)
{
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C ))== 127 )
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 256)))) ))= a1;
  else
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 256)))) ))= a1 | *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
  ++*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 256)));
  if ( a3 == 0 )
    sub_C0047D49();
}
void sub_C0049031(char a1, int a2)
{
  if ( a1 >= 0 )
  {
    sub_C0048F8A(a1, dword_C0022998, 0);
  }
  else if ( (uint8_t)a1 >= 0xF0u )
  {
    sub_C0048F8A(a1, dword_C0022998, 0);
    if ( a1 != -8 && a1 != -2 )
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 258) ))= 0;
  }
  else if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 258) ))!= a1 )
  {
    sub_C0048F8A(a1, dword_C0022998, 0);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 258) ))= a1;
  }
}
void sub_C00490A5(int a1, int a2)
{
  int v2; 
  int i; 
  uint8_t v4; 
  uint8_t v5[2]; 
  char v6[6]; 

  v6[4] = BYTE1(a1);
  v6[5] = a1;
  v6[2] = HIBYTE(a1);
  v6[3] = BYTE2(a1);
  v4 = sub_C0049C14(&v6[2]);
  if ( v4 != 0 )
  {
    sub_C0049031(240, dword_C0022998);
    sub_C0048F8A(67, dword_C0022998, 0);
    sub_C0048FD0(16, dword_C0022998, 0);
    sub_C0048F8A(a1, dword_C0022998, 0);
    sub_C0048F8A(SBYTE1(a1), dword_C0022998, 0);
    sub_C0048F8A(SBYTE2(a1), dword_C0022998, 0);
    sub_C0048F8A(SHIBYTE(a1), dword_C0022998, 0);
    strcpy(v6, "@");
    v5[1] = 0;
    v5[0] = 0;
    LOBYTE(a2) = sub_C0049C77(&v6[2]);
    v2 = sub_C0049A24(&v6[2], v5, (char *)(uintptr_t)v4, a2, 0);
    a2 = sub_C0049F00(v2, v4);
    for ( i = 4 - v4; i < 4; ++i )
      sub_C0048F8A(*((uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(&a2 ))+ i), dword_C0022998, 0);
    sub_C0048F8A(247, dword_C0022998, 0);
  }
}
void sub_C00491CF()
{
  memcpy((void *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C)), dword_C0022DB0, 32);
}
char sub_C00491E4(int a1)
{
  int v1; 
  int v2; 
  int v3; 
  uint8_t *v4; 
  uint8_t *v5; 
  uint8_t *v6; 
  char v8; 
  char v9; 
  char v10; 

  v1 = a1;
  switch ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 )))
  {
    case 0x4E001000:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C ))= v1;
      break;
    case 0x4E001001:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 1) ))= v1;
      LOBYTE(v1) = sub_C00496CA(v1);
      break;
    case 0x4E001002:
      v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 2) ))= v8;
      LOBYTE(v1) = sub_C00496D7(v8);
      break;
    case 0x4E001003:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 3) ))= v1;
      LOBYTE(v1) = sub_C00496EE(v1);
      break;
    case 0x4E001004:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 4) ))= v1;
      LOBYTE(v1) = sub_C00496F3(v1);
      break;
    case 0x4E001006:
      v2 = dword_C002299C;
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 6) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 7) ))= v1;
      v9 = v1;
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 6)));
      LOBYTE(v1) = sub_C00496F8(v1, v9);
      break;
    case 0x4E001008:
      v3 = dword_C002299C;
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 8) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 9) ))= v1;
      v10 = v1;
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 8)));
      LOBYTE(v1) = sub_C0049737(v1, v10);
      break;
    case 0x4E00100A:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))= v1;
      break;
    case 0x4E00100B:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 11) ))= v1;
      break;
    case 0x4E00100C:
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 12) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      v4[13] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5)));
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7)));
      v4[14] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6)));
      v4[15] = v1;
      break;
    case 0x4E001010:
      v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 16) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      v5[17] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5)));
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7)));
      v5[18] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6)));
      v5[19] = v1;
      break;
    case 0x4E001014:
      v6 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 20) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      v6[21] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5)));
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7)));
      v6[22] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6)));
      v6[23] = v1;
      break;
    case 0x4E001018:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 24) ))= v1;
      break;
    case 0x4E001019:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 25) ))= v1;
      break;
    case 0x4E00101A:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 26) ))= v1;
      break;
    case 0x4E00101B:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 27) ))= v1;
      break;
    case 0x4E00101C:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 28) ))= v1;
      break;
    case 0x4E00101D:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 29) ))= v1;
      break;
    case 0x4E00101E:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 30) ))= v1;
      break;
    case 0x4E00101F:
      LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 31) ))= v1;
      break;
    default:
      return v1;
  }
  return v1;
}
int sub_C0049404(int a1)
{
  int result; 

  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 3) ))== 78 )
    return sub_C004950D(a1);
  result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 3) ))- 79;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 3) ))== 79 )
    return sub_C00495D5(a1);
  return result;
}
int sub_C0049427(int *a1)
{
  int result; 

  result = *a1;
  dword_C00229A0 = *a1;
  if ( dword_C00229A0 == 1308688384 )
    return sub_C00496B6(&dword_C00229A0, aPlg100Sg, 16);
  return result;
}
int sub_C0049451(char a1, int a2)
{
  int result; 
  char v3; 
  char v4; 
  char v5; 
  char v6; 

  result = a2;
  dword_C00229A0 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a2));
  switch ( a1 )
  {
    case 0:
      return sub_C00497BC(&dword_C00229A0);
    case 1:
      return sub_C004984C(&dword_C00229A0);
    case 2:
      return sub_C0049905(&dword_C00229A0, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 4))));
    case 3:
      byte_C00229A6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 4)));
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 5)));
      v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 6)));
      byte_C00229A7 = 0;
      byte_C00229A5 = v5;
      byte_C00229A4 = v6;
      return sub_C0049991((uint32_t)(uintptr_t)&dword_C00229A0, (uint32_t)(uintptr_t)&byte_C00229A4);
    case 4:
      byte_C00229A6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 4)));
      v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 5)));
      v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 6)));
      byte_C00229A7 = 0;
      byte_C00229A5 = v3;
      byte_C00229A4 = v4;
      return sub_C00499A6((uint32_t)(uintptr_t)&dword_C00229A0, (uint32_t)(uintptr_t)&byte_C00229A4);
    default:
      break;
  }
  return result;
}
int sub_C004950D(int a1)
{
  int result; 

  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2) ))== 0 )
    return sub_C0049530((int *)sg_host_ptr((uint32_t)a1));
  result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2) ))- 1;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2) ))== 1 )
    return sub_C004956C((int *)sg_host_ptr((uint32_t)a1));
  return result;
}
int sub_C0049530(int *a1)
{
  int result; 
  int v2; 
  int v3; 

  result = *a1;
  v2 = (uint8_t)*a1;
  dword_C00229A0 = *a1;
  if ( byte_C0022A00[v2] != 0 )
  {
    v3 = dword_C002299C;
    if ( (uint8_t)result != 0 )
      v3 = v2 + dword_C002299C;
    LOBYTE(a1) = byte_C0022A00[v2];
    return sub_C00496B1(&dword_C00229A0, v3, a1);
  }
  return result;
}
int sub_C004956C(int *a1)
{
  int result; 
  char *v2; 

  result = *a1;
  dword_C00229A0 = *a1;
  if ( BYTE1(dword_C00229A0) == 0 )
  {
    LOBYTE(a1) = byte_C0022A20[(uint8_t)result];
    if ( (uint8_t)a1 == 0 )
      return result;
    v2 = aPlg100Sg;
    if ( (uint8_t)result != 0 )
      v2 = &aPlg100Sg[(uint8_t)result];
    return sub_C00496B1(&dword_C00229A0, v2, a1);
  }
  if ( BYTE1(result) == 16 )
  {
    LOBYTE(a1) = byte_C0022A60[(uint8_t)result];
    if ( (uint8_t)a1 != 0 )
    {
      v2 = byte_C0022AC0;
      if ( (uint8_t)result != 0 )
        v2 = &byte_C0022AC0[(uint8_t)result];
      return sub_C00496B1(&dword_C00229A0, v2, a1);
    }
  }
  return result;
}
int sub_C00495D5(int a1)
{
  int result; 
  char v2; 

  result = a1;
  dword_C00229A0 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
  switch ( dword_C00229A0 )
  {
    case 1333723136:
      LOBYTE(result) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      return sub_C0049776(&dword_C00229A0, result);
    case 1333723137:
      LOBYTE(result) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      return sub_C004977B(&dword_C00229A0, result);
    case 1333723138:
      LOBYTE(result) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      return sub_C0049780(&dword_C00229A0, result);
    case 1333727232:
      byte_C00229A7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      byte_C00229A6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5)));
      v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 7)));
      byte_C00229A5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 6)));
      byte_C00229A4 = v2;
      return sub_C0049785((uint32_t)(uintptr_t)&dword_C00229A0, &byte_C00229A4);
    case 1333727233:
      LOBYTE(result) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      return sub_C00497AD(&dword_C00229A0, result);
    case 1333727234:
      LOBYTE(result) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      return sub_C00497B2(&dword_C00229A0, result);
    case 1333731328:
      LOBYTE(result) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4)));
      return sub_C00497B7(&dword_C00229A0, result, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5))));
    default:
      break;
  }
  return result;
}
int sub_C00496B1()
{
  ;
}
int sub_C00496B6()
{
  ;
}
void sub_C00496BB()
{
  ;
}
void sub_C00496C0()
{
  ;
}
void sub_C00496C5()
{
  ;
}
int sub_C00496CA()
{
  return sub_C004D0E1(0);
}
int sub_C00496D7()
{
  sub_C0047D39();
}
int sub_C00496EE()
{
  ;
}
int sub_C00496F3()
{
  ;
}
int sub_C00496F8(int a1, uint8_t a2)
{
  int result; 

  if ( a2 <= 1u )
  {
    sub_C004D0E1(1);
    sub_C0048431();
  }
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))= 0;
  result = dword_C003F36C;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F36C + 17) ))= 0;
  return result;
}
int sub_C0049737(int a1, char a2)
{
  int result; 

  if ( a2 != 0 )
  {
    if ( a2 == 1 )
    {
      sub_C004D0E1(1);
      sub_C004FB81(1);
    }
  }
  else
  {
    sub_C004D0E1(1);
    sub_C004FB81(0);
  }
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 10) ))= 0;
  result = dword_C003F36C;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F36C + 17) ))= 0;
  return result;
}
int sub_C0049776()
{
  ;
}
int sub_C004977B()
{
  ;
}
int sub_C0049780()
{
  ;
}
int sub_C0049785(int a1, uint8_t *a2)
{
  uint8_t v2; 
  int result; 

  v2 = *a2;
  result = (uint32_t)(uintptr_t)sub_C0049DDF((uint32_t)(uintptr_t)a2);
  if ( result != 0 )
  {
    LOWORD(result) = v2;
    return sub_C004C65A(result, 0, 8);
  }
  return result;
}
int sub_C00497AD()
{
  ;
}
int sub_C00497B2()
{
  ;
}
int sub_C00497B7()
{
  ;
}
int sub_C00497BC(uint8_t *a1)
{
  uint8_t v1; 
  uint8_t v2; 
  char *v3; 
  char *v4; 
  uint8_t v5; 

  v1 = a1[3];
  if ( v1 == 93 )
  {
    v2 = a1[2];
    if ( v2 != 0 )
    {
      if ( v2 != 80 )
        return;
      v3 = &byte_C0024F60[47 * *a1];
LABEL_11:
      if ( *v3 == 0 )
        return;
      goto LABEL_16;
    }
    v4 = &byte_C00234F0[47 * *a1];
    goto LABEL_14;
  }
  if ( v1 != 76 )
    return;
  v5 = a1[2];
  if ( v5 == 0 )
  {
    v4 = &byte_C00234F0[47 * *a1];
    if ( *a1 > 6u )
      return;
LABEL_14:
    if ( *v4 != 0 && a1[1] == 0 )
    {
LABEL_16:
      sub_C00496BB();
      return;
    }
    return;
  }
  if ( v5 == 112 && (uint8_t)sub_C0049BAA(a1) == 1 )
  {
    v3 = &byte_C0023200[47 * *a1];
    goto LABEL_11;
  }
}
int sub_C004984C(uint8_t *a1)
{
  uint8_t v1; 
  uint8_t v2; 
  char v3; 
  uint8_t v4; 

  v1 = a1[3];
  if ( v1 == 93 )
  {
    v2 = a1[2];
    if ( v2 != 0 )
    {
      if ( v2 != 80 )
        return;
      v3 = byte_C0024F60[47 * *a1];
      goto LABEL_15;
    }
    v3 = byte_C00234F0[47 * *a1];
    if ( v3 != 0 && a1[1] == 0 )
    {
LABEL_15:
      if ( (uint8_t)v3 <= 4u || v3 == 0 )
        sub_C00496C5();
    }
  }
  else
  {
    if ( v1 != 76 )
      return;
    v4 = a1[2];
    if ( v4 == 0 )
    {
      v3 = byte_C00234F0[47 * *a1];
      if ( *a1 > 6u )
        return;
      goto LABEL_15;
    }
    if ( v4 == 112 && (uint8_t)sub_C0049BAA(a1) == 1 )
    {
      v3 = byte_C0023200[47 * *a1];
      if ( v3 != 0 )
        goto LABEL_15;
    }
  }
}
int sub_C0049905(uint8_t *a1, char a2)
{
  char v2; 
  char v3; 
  char v4; 

  if ( a2 == 0 )
  {
    v2 = a1[3];
    if ( v2 == 93 )
    {
      v3 = a1[2];
      if ( v3 == 0 || v3 == 80 )
        goto LABEL_13;
    }
    else
    {
      if ( v2 != 76 )
        return;
      v4 = a1[2];
      if ( v4 == 0 )
      {
        if ( *a1 > 6u )
          return;
        goto LABEL_13;
      }
      if ( v4 == 112 && (uint8_t)sub_C0049BAA(a1) == 1 )
LABEL_13:
        sub_C00496C0();
    }
  }
}
int sub_C0049991(int a1, int a2)
{
  return sub_C00499BB(a1, a2, 0);
}
int sub_C00499A6(int a1, int a2)
{
  return sub_C00499BB(a1, a2, 1);
}
int sub_C00499BB(int a1, int a2, char a3)
{
  int v3; 
  int result; 
  char v5; 
  int v7; 
  char v8; 
  char v9; 

  v3 = a1;
  result = sub_C0049C14((uint8_t *)sg_host_ptr((uint32_t)a1));
  v5 = result;
  LOBYTE(a1) = result;
  v8 = result;
  if ( (uint8_t)result != 0 )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 1) ))< (uint8_t)result )
    {
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 1)));
      LOBYTE(a1) = v5;
    }
    v9 = sub_C0049C77((uint8_t *)sg_host_ptr((uint32_t)v3));
    if ( v5 != 0 )
      v7 = sub_C0049A24((uint8_t *)sg_host_ptr((uint32_t)v3), (uint8_t *)sg_host_ptr((uint32_t)a2), (char *)(uintptr_t)a1, v9, a3);
    else
      v7 = sub_C0049A24((uint8_t *)sg_host_ptr((uint32_t)v3), (uint8_t *)sg_host_ptr((uint32_t)a2), (char *)(uintptr_t)v8, v9, a3);
    sub_C0049F00(v7, a1);
    return sub_C0049CDA((uint8_t *)sg_host_ptr((uint32_t)v3));
  }
  return result;
}
int sub_C0049A24(uint8_t *a1, uint8_t *a2, char *a3, char a4, char a5)
{
  uint8_t v5; 
  uint8_t v6; 
  char *v7; 
  int v8; 
  char *v9; 
  char *v10; 
  int v11; 
  int v12; 
  int v13; 
  char v14; 
  int v15; 
  int v16; 
  int v18; 

  v5 = a1[3];
  if ( v5 == 93 || v5 == 76 )
  {
    v6 = a1[2];
    if ( v6 != 0 )
    {
      if ( v6 == 8 )
      {
        v7 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E8 + 120 * a1[1])));
        v11 = 47 * *a1;
        v9 = &byte_C00237E1[v11];
        v10 = &byte_C00237E5[v11];
      }
      else if ( (uint8_t)sub_C0049BAA(a1) == 1 )
      {
        v7 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E0)));
        v12 = 47 * *a1;
        v9 = &byte_C0023201[v12];
        v10 = &byte_C0023205[v12];
      }
      else
      {
        v7 = a3;
        v9 = a3;
        v10 = a3;
      }
    }
    else
    {
      v7 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E4)));
      v8 = 47 * *a1;
      v9 = &byte_C00234F1[v8];
      v10 = &byte_C00234F5[v8];
    }
    if ( a1[3] == 93 && a1[2] == 80 )
    {
      v7 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E8 + ((a1[1] + 31) << 7))));
      v13 = 47 * *a1;
      v9 = &byte_C0024F61[v13];
      v10 = &byte_C0024F65[v13];
    }
  }
  else
  {
    v7 = a3;
    v9 = a3;
    v10 = a3;
  }
  if ( a5 == 0 )
  {
    v14 = a2[2] - 64;
    switch ( (uint8_t)a3 )
    {
      case 1:
        v15 = v14 + (uint8_t)*v7;
        goto LABEL_23;
      case 2:
        v16 = 16 * (*v7 & 0xF) + (v7[1] & 0xF);
        break;
      case 4:
        v14 = a2[2] - 64;
        v16 = (v7[3] & 0xF) + 16 * ((v7[2] & 0xF) + 16 * (16 * (*v7 & 0xF) + (v7[1] & 0xF)));
        break;
      default:
        v15 = (int)a3;
LABEL_23:
        if ( a4 != 9 )
          return sub_C004C5F0(v15, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v9)), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v10)));
        if ( v14 < 0 )
        {
          if ( v15 > 15 )
          {
            v18 = 15;
LABEL_31:
            v15 = v18;
            return sub_C004C5F0(v15, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v9)), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v10)));
          }
          return sub_C004C5F0(v15, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v9)), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v10)));
        }
LABEL_29:
        if ( v15 > 15 )
        {
          v18 = 127;
          goto LABEL_31;
        }
        return sub_C004C5F0(v15, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v9)), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v10)));
    }
    v15 = v16 + v14;
    goto LABEL_23;
  }
  if ( a5 == 1 )
  {
    v15 = a2[2];
    if ( a4 != 9 )
      return sub_C004C5F0(v15, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v9)), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v10)));
    goto LABEL_29;
  }
  return 0;
}
char sub_C0049BAA(uint8_t *a1)
{
  if ( a1[3] == 76 && a1[2] == 112 && byte_C0022AC1 == a1[1] )
    return (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 25) ))!= *a1) + 1;
  else
    return 0;
}
char sub_C0049BDC(char a1)
{
  uint8_t v1; 
  uint8_t v2; 

  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 25)));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 24) ))<= 1u )
    return 0;
  v2 = 0;
  if ( v1 == 0 )
    return 0;
  while ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E0 + v2) ))!= a1 )
  {
    if ( ++v2 >= v1 )
      return 0;
  }
  return 1;
}
char sub_C0049C14(uint8_t *a1)
{
  char v1; 
  uint8_t v2; 
  uint8_t v3; 

  v1 = 0;
  v2 = a1[3];
  if ( v2 == 93 || v2 == 76 )
  {
    v3 = a1[2];
    if ( v3 != 0 && v3 != 8 )
    {
      if ( sub_C0049BAA(a1) == 1 )
        v1 = byte_C0023200[47 * *a1];
    }
    else
    {
      v1 = byte_C00234F0[47 * *a1];
    }
    if ( a1[3] == 93 && a1[2] == 80 )
      return byte_C0024F60[47 * *a1];
  }
  return v1;
}
char sub_C0049C77(uint8_t *a1)
{
  char v1; 
  uint8_t v2; 
  uint8_t v3; 

  v1 = 127;
  v2 = a1[3];
  if ( v2 == 93 || v2 == 76 )
  {
    v3 = a1[2];
    if ( v3 != 0 && v3 != 8 )
    {
      if ( sub_C0049BAA(a1) == 1 )
        v1 = byte_C002320D[47 * *a1];
    }
    else
    {
      v1 = byte_C00234FD[47 * *a1];
    }
    if ( a1[3] == 93 && a1[2] == 80 )
      return byte_C0024F6D[47 * *a1];
  }
  return v1;
}
char sub_C0049CDA(uint8_t *a1)
{
  return byte_C0022EE8[(uint8_t)sub_C0049C77(a1)];
}
char *sub_C0049DDF(int a1)
{
  uint8_t v1; 

  if ( (uint8_t)sub_C0049EE6(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 3))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2)))) != 1 )
    return NULL;
  v1 = byte_C0023100[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1)))];
  if ( v1 == 0xFF )
    return NULL;
  else
    return &aMMale[320 * v1];
}
char sub_C0049E75(char a1, uint8_t a2, uint8_t a3)
{
  int v3; 
  bool v4; 

  if ( a1 == 82 )
  {
    v3 = a3;
    v4 = ((8 >> (a3 % 4)) & (uint8_t)byte_C00230C0[32 * a2 + (a3 >> 2)]) == 0;
  }
  else
  {
    if ( a1 != 98 )
      return -1;
    v3 = a3;
    v4 = ((8 >> (a3 % 4)) & (uint8_t)byte_C00230E0[32 * a2 + (a3 >> 2)]) == 0;
  }
  if ( !v4 )
    return byte_C0023100[v3];
  return -1;
}
char sub_C0049EE6(char a1, char a2)
{
  char result; 

  result = 0;
  if ( (a1 == 82 || a1 == 98) && a2 == 0 )
    return 1;
  return result;
}
int sub_C0049F00(unsigned int a1, int a2)
{
  char v2; 
  unsigned int v3; 
  char v4; 

  switch ( (uint8_t)a2 )
  {
    case 1:
      v2 = a1;
LABEL_8:
      LOBYTE(a2) = v2;
      return a2;
    case 2:
      v3 = a1;
LABEL_7:
      v4 = (v3 >> 4) & 0xF;
      v2 = v3 & 0xF;
      BYTE1(a2) = v4;
      goto LABEL_8;
    case 4:
      v3 = a1;
      HIBYTE(a2) = (a1 >> 12) & 0xF;
      BYTE2(a2) = BYTE1(a1) & 0xF;
      goto LABEL_7;
    default:
      return a2;
  }
}
int sub_C0049F4D(uint8_t *a1)
{
  uint8_t v1; 
  uint8_t v2; 
  uint8_t *v3; 
  int v4; 
  char *v5; 
  char *v6; 
  int v7; 
  int v8; 
  int v9; 
  int result; 

  v1 = a1[3];
  if ( v1 == 93 || v1 == 76 )
  {
    v2 = a1[2];
    if ( v2 != 0 )
    {
      if ( v2 == 8 )
      {
        v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E8 + 120 * a1[1])));
        v7 = 47 * *a1;
        v5 = &byte_C00237E1[v7];
        v6 = &byte_C00237E5[v7];
      }
      else if ( sub_C0049BAA(a1) == 1 )
      {
        v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E0)));
        v8 = 47 * *a1;
        v5 = &byte_C0023201[v8];
        v6 = &byte_C0023205[v8];
      }
      else
      {
        v3 = a1;
        v5 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
        v6 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
      }
    }
    else
    {
      v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E4)));
      v4 = 47 * *a1;
      v5 = &byte_C00234F1[v4];
      v6 = &byte_C00234F5[v4];
    }
    if ( a1[3] == 93 && a1[2] == 80 )
    {
      v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*a1 + dword_C00266E8 + ((a1[1] + 31) << 7))));
      v9 = 47 * *a1;
      v5 = &byte_C0024F61[v9];
      v6 = &byte_C0024F65[v9];
    }
  }
  else
  {
    v3 = a1;
    v5 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
    v6 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)(a1));
  }
  LOBYTE(result) = sub_C004C5F0((uint8_t)*v3, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v5)), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v6)));
  *v3 = result;
  return (uint8_t)result;
}
char sub_C004A032(uint8_t *a1)
{
  uint8_t *v1; 
  uint8_t v2; 
  int v3; 
  int v4; 

  if ( byte_C0032734 == 1 )
    sub_C004A11D(0);
  v1 = a1;
  if ( *a1 != 0xA0 )
  {
    if ( *a1 == 0xAA && a1[1] == 80 && a1[2] == 95 )
    {
      LOBYTE(v1) = byte_C0032730;
      if ( byte_C0032730 != 0 )
      {
        LOBYTE(v1) = sub_C004A161(v1, 1);
        byte_C0032730 = 0;
      }
    }
    return (char)v1;
  }
  v2 = a1[1];
  if ( v2 == 17 )
  {
    a1[118] &= ~1u;
    return (char)v1;
  }
  v3 = v2 - 65;
  if ( v2 != 65 )
  {
    if ( v2 == 66 )
    {
LABEL_12:
      LOBYTE(v1) = sub_C004A106(v2);
      return (char)v1;
    }
    if ( v2 == 67 )
    {
LABEL_11:
      LOBYTE(v1) = sub_C004A11D(1);
      return (char)v1;
    }
    v3 = v2 - 81;
    if ( v2 != 81 )
    {
      if ( v2 == 82 )
        goto LABEL_12;
      if ( v2 == 83 )
        goto LABEL_11;
      return (char)v1;
    }
  }
  v4 = sub_C004A0F2(v3);
  LOBYTE(v1) = sub_C004A161(v2, v4);
  return (char)v1;
}
char sub_C004A0F2()
{
  memset(dword_C00326B0, 0xAAu, sizeof(dword_C00326B0));
  return 1;
}
char sub_C004A106(char a1)
{
  dword_C0032738 = 100;
  byte_C0032730 = a1;
  return a1;
}
int sub_C004A11D(char a1)
{
  byte_C0032734 = a1;
  if ( a1 == 1 )
  {
    sub_C0047177(0, 1);
    sub_C00471D7();
    sub_C00543C4(0);
  }
  else if ( a1 == 0 )
  {
    sub_C0047177(0, 1);
    sub_C00471D7();
  }
}
int sub_C004A161()
{
  ;
}
uint8_t *sub_C004A166()
{
  uint32_t *v0; 
  uint32_t *v1; 
  uint8_t *result; 

  v0 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266E4));
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266E4 ))= dword_C0026700[0];
  *++v0 = dword_C0026700[1];
  *++v0 = dword_C0026700[2];
  v0[1] = dword_C0026700[3];
  v1 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266E0));
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266E0 ))= dword_C0026720[0];
  *++v1 = dword_C0026720[1];
  ++v1;
  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  *v1 = dword_C0026720[2];
  *result = 0;
  v1[1] = dword_C0026720[3];
  return result;
}
int sub_C004A191()
{
  uint32_t *v0; 

  v0 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + 2)));
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + 2) ))= 0;
  *++v0 = 0;
  *++v0 = 0;
  v0[1] = 0;
  return 0;
}
void sub_C004A1A2()
{
  memcpy((void *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266E8)), dword_C0026730, 8064);
}
int sub_C004A1B9()
{
  int v0; 

  sub_C004A1A2();
  v0 = dword_C00266F0;
  LOBYTE(v0) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  return sub_C004A1CD(v0);
}
int sub_C004A1CD()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  uint8_t v5; 
  uint8_t v7; 
  char v8; 
  char i; 
  char v10; 

  v7 = 0;
  v0 = 0;
  do
  {
    sub_C004CB66(v7);
    sub_C004CACC(v0);
    sub_C004CA9C(v0);
    ++v7;
    ++v0;
  }
  while ( v7 < 2u );
  for ( i = 1; (uint8_t)i <= 8u; ++i )
  {
    sub_C004D16C(i);
    sub_C004D293(i);
  }
  v10 = 1;
  v1 = 6;
  do
    sub_C004D341(v10++);
  while ( (uint8_t)v10 <= 6u );
  sub_C00531F6();
  sub_C004D3CA();
  sub_C004D455();
  v8 = 0;
  v2 = 0;
  do
  {
    HIWORD(v3) = HIWORD(dword_C00266F8);
    v4 = dword_C00266F8 + v2;
    LOWORD(v3) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v2 + 43)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 35) ))= (uint8_t)sub_C0053FAC(v8, 3, v3);
    v5 = sub_C0053D21(v8++, 3, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 35))));
    v2 += 92;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v1 + 45) ))= v5;
    v1 += 92;
  }
  while ( (uint8_t)v8 < 2u );
  return sub_C004B3BB();
}
int sub_C004A2A4(int a1)
{
  int v1; 
  char *v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int16_t v7; 
  int v8; 
  int v9; 
  int v10; 
  int16_t v11; 
  int v12; 
  int v13; 
  int v14; 
  int16_t v15; 
  int v16; 
  int result; 
  char i; 
  char j; 

  v1 = 320 * (uint8_t)a1;
  memcpy((void *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266EC)), &aMMale[v1], 320);
  v2 = &byte_C00286B9[v1];
  LOBYTE(v1) = byte_C00286B9[v1];
  sub_C004CC50(v1);
  sub_C004D3CA();
  sub_C004D455();
  sub_C00531F6();
  sub_C004CCAD(*v2);
  sub_C004B3BB();
  LOBYTE(a1) = 0;
  v3 = dword_C00266F8;
  v4 = 0;
  v5 = 0;
  do
  {
    v6 = v3 + v4;
    LOWORD(v3) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + v4 + 37)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 29) ))= (uint8_t)sub_C0053FAC(a1, 0, v3);
    v7 = (uint8_t)sub_C0053D21(a1, 0, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 29))));
    v3 = dword_C00266F8;
    LOBYTE(a1) = a1 + 1;
    v4 += 92;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v5 + 45) ))= v7;
    v5 += 92;
  }
  while ( (uint8_t)a1 < 2u );
  LOBYTE(a1) = 0;
  v8 = 0;
  v9 = 2;
  do
  {
    v10 = v3 + v8;
    LOWORD(v3) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + v8 + 39)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 31) ))= (uint8_t)sub_C0053FAC(a1, 1, v3);
    v11 = (uint8_t)sub_C0053D21(a1, 1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 31))));
    v3 = dword_C00266F8;
    LOBYTE(a1) = a1 + 1;
    v8 += 92;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v9 + 45) ))= v11;
    v9 += 92;
  }
  while ( (uint8_t)a1 < 2u );
  LOBYTE(a1) = 0;
  v12 = 0;
  v13 = 4;
  do
  {
    v14 = v3 + v12;
    LOWORD(v3) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + v12 + 41)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v14 + 33) ))= (uint8_t)sub_C0053FAC(a1, 2, v3);
    v15 = (uint8_t)sub_C0053D21(a1, 2, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v14 + 33))));
    v3 = dword_C00266F8;
    LOBYTE(a1) = a1 + 1;
    v12 += 92;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v13 + 45) ))= v15;
    v13 += 92;
  }
  while ( (uint8_t)a1 < 2u );
  LOBYTE(a1) = 0;
  v16 = 0;
  do
  {
    sub_C00545E0(a1);
    sub_C005467B(v16);
    LOBYTE(a1) = a1 + 1;
    ++v16;
  }
  while ( (uint8_t)a1 < 2u );
  for ( i = 1; (uint8_t)i <= 8u; ++i )
  {
    sub_C004D16C(i);
    sub_C004D293(i);
  }
  for ( j = 1; (uint8_t)j <= 6u; ++j )
    sub_C004D341(j);
  LOBYTE(a1) = 0;
  do
  {
    result = sub_C004CB66(a1);
    LOBYTE(a1) = a1 + 1;
  }
  while ( (uint8_t)a1 < 2u );
  return result;
}
int sub_C004A474(int a1)
{
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  char v12; 

  sub_C004D0E1(0);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))= a1;
  sub_C004A1CD();
  v1 = 120 * (uint8_t)a1;
  v2 = 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v1 + 4)));
  v12 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v1 + 4)));
  HIWORD(v3) = HIWORD(dword_C003F374);
  v4 = dword_C003F374 + v2;
  if ( *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2 + 1) ))< 0 )
  {
    LOWORD(v3) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2)));
    sub_C005175C(v12, v3);
  }
  v5 = dword_C003F374;
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2 + 1) ))& 0x40) != 0 )
  {
    LOBYTE(v5) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4)));
    sub_C0051DD3(v12, v5);
  }
  v6 = dword_C003F374;
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2 + 1) ))& 0x20) != 0 )
  {
    LOBYTE(v6) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 5)));
    sub_C0051803(v12, v6);
  }
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2) ))& 0x40) != 0 )
    sub_C0051FE5(v12, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 7))));
  v7 = dword_C003F374;
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2) ))& 0x20) != 0 )
  {
    LOBYTE(v7) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 8)));
    sub_C0051F41(v12, v7);
  }
  sub_C0052055(v12, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 11))));
  v8 = dword_C003F374;
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2) ))& 8) != 0 )
  {
    LOBYTE(v8) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 6)));
    sub_C0051EDB(v12, v8);
  }
  v9 = dword_C003F374;
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2) ))& 0x10) != 0 )
  {
    LOBYTE(v9) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 9)));
    sub_C0051E75(v12, v9);
  }
  if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v2) ))& 4) != 0 )
    sub_C00520FC(v12, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 12))));
  sub_C005144C(a1);
  v10 = dword_C00266E8;
  LOBYTE(v10) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v1 + 3)));
  return sub_C0047930(a1, v10);
}
int sub_C004A5AB(char a1)
{
  return sub_C0050AFC(a1, 64);
}
int sub_C004A5BC()
{
  sub_C0053063();
  return sub_C0054293();
}
int sub_C004A5C6(void *self)
{
  char i; 

  sub_C00542F4(self);
  sub_C004A166();
  sub_C004A1B9();
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 1) ))= 82;
  sub_C004A2A4(0);
  for ( i = 0; (uint8_t)i < 2u; ++i )
    sub_C004A5AB(i);
  sub_C004A5BC();
  return sub_C004CCE0();
}
void sub_C004A619(int a1, char a2)
{
  char v2; 
  uint8_t v3[4]; 
  char i; 

  if ( (a2 & 0x20) != 0 )
  {
    v3[2] = a1;
    v3[3] = 93;
    v3[1] = BYTE1(a1);
    v3[0] = BYTE2(a1);
    v2 = HIBYTE(a1);
    if ( BYTE2(a1) < 0x10u )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + BYTE2(a1)) ))= HIBYTE(a1);
      if ( sub_C0049C14(v3) == 1 )
        v2 = sub_C0049F4D(v3);
      if ( BYTE2(a1) != 7 )
      {
        if ( BYTE2(a1) == 10 )
        {
          for ( i = 0; (uint8_t)i < 0x10u; ++i )
            sub_C004CBCA(v2, i);
        }
        else if ( BYTE2(a1) == 14 )
        {
          sub_C0043B38();
        }
      }
    }
  }
}
void sub_C004A6A3(int a1, int a2)
{
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  uint8_t v7; 
  char v8; 
  char j; 
  char i; 
  char k; 

  if ( BYTE1(a1) >= 0x20u )
    return;
  v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  v2 = 345 * BYTE1(a1) + dword_C00266F0 + 2;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((BYTE1(a1) + 31) << 7) + BYTE2(a1)) ))= HIBYTE(a1);
  if ( BYTE2(a1) > 0xFu )
  {
    if ( BYTE2(a1) <= 0x1Du )
    {
      if ( BYTE2(a1) == 29 )
      {
        for ( i = 1; (uint8_t)i <= 8u; ++i )
          sub_C004D293(i);
      }
      else
      {
        if ( BYTE2(a1) < 0x12u )
          return;
        if ( BYTE2(a1) <= 0x13u )
        {
          LOBYTE(a2) = 0;
          do
          {
            sub_C004CB66(a2);
            LOBYTE(a2) = a2 + 1;
          }
          while ( (uint8_t)a2 < 2u );
          for ( j = 1; (uint8_t)j <= 8u; ++j )
            sub_C004D16C(j);
        }
        else
        {
          if ( BYTE2(a1) > 0x1Bu )
            return;
          sub_C004D293(byte_C003F3B4[(uint8_t)(BYTE2(a1) - 20)]);
        }
      }
      goto LABEL_39;
    }
    if ( BYTE2(a1) > 0x27u )
    {
      if ( BYTE2(a1) > 0x39u )
      {
        if ( BYTE2(a1) > 0x71u )
        {
          if ( BYTE2(a1) > 0x76u )
          {
            if ( BYTE2(a1) <= 0x7Au )
            {
              sub_C004FF53(SBYTE1(a1), 1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 344))));
            }
            else if ( BYTE2(a1) > 0x7Cu && BYTE2(a1) <= 0x7Fu )
            {
              sub_C00527F3(SBYTE2(a1));
            }
            return;
          }
        }
        else
        {
          if ( BYTE2(a1) >= 0x6Eu )
          {
            sub_C004FF53(SBYTE1(a1), 0, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 343))));
            return;
          }
          if ( BYTE2(a1) < 0x69u )
            return;
        }
        sub_C00523D2(SBYTE1(a1));
        return;
      }
      if ( BYTE2(a1) == 57 )
      {
        LOBYTE(a2) = 0;
        v3 = 0;
        v4 = 6;
        do
        {
          HIWORD(v5) = HIWORD(dword_C00266F8);
          v6 = dword_C00266F8 + v3;
          LOWORD(v5) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v3 + 43)));
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 35) ))= (uint8_t)sub_C0053FAC(a2, 3, v5);
          v7 = sub_C0053D21(a2, 3, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 35))));
          LOBYTE(a2) = a2 + 1;
          v3 += 92;
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v4 + 45) ))= v7;
          v4 += 92;
        }
        while ( (uint8_t)a2 < 2u );
      }
      else if ( BYTE2(a1) == 48 )
      {
        sub_C00531F6();
      }
      else
      {
        if ( BYTE2(a1) <= 0x30u )
          return;
        if ( BYTE2(a1) <= 0x32u )
        {
          sub_C004B3BB();
        }
        else
        {
          if ( BYTE2(a1) == 52 )
          {
            sub_C004D3CA();
            goto LABEL_39;
          }
          if ( BYTE2(a1) == 53 )
            sub_C004D455();
        }
      }
    }
    else
    {
      if ( BYTE2(a1) == 39 )
      {
        for ( k = 1; (uint8_t)k <= 6u; ++k )
          sub_C004D341(k);
        goto LABEL_39;
      }
      if ( BYTE2(a1) >= 0x1Fu && BYTE2(a1) <= 0x24u )
      {
        sub_C004D341(byte_C003F3BC[(uint8_t)(BYTE2(a1) - 30)]);
        goto LABEL_39;
      }
    }
  }
  else
  {
    if ( BYTE2(a1) < 0xAu )
    {
      sub_C004D16C(byte_C003F3B4[BYTE2(a1) >> 1]);
LABEL_39:
      sub_C004CA77(v8);
      return;
    }
    sub_C004D16C(byte_C003F3B4[BYTE2(a1) >> 1]);
    LOBYTE(a2) = 0;
    do
    {
      sub_C004CB66(a2);
      LOBYTE(a2) = a2 + 1;
    }
    while ( (uint8_t)a2 < 2u );
  }
}
int16_t sub_C004A91B(int64_t a1)
{
  char v1; 
  uint8_t v2; 
  char v3; 
  uint8_t *v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int i; 
  char v20; 
  char v21; 

  v1 = (BYTE1(a1) >> 4) & 3;
  v2 = BYTE1(a1) & 7;
  v21 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  if ( v1 != 0 )
  {
    if ( v1 == 1 )
    {
      v3 = byte_C003F3B4[v2];
      v20 = v3;
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * v2 + BYTE2(a1) + 96)));
      goto LABEL_9;
    }
    if ( v1 == 2 )
    {
      v3 = byte_C003F3BC[v2];
      v20 = v3;
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((BYTE2(a1) + dword_C00266EC + 10 * (v2 + 24))));
      goto LABEL_9;
    }
    v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(HIDWORD(a1)));
  }
  else
  {
    v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((BYTE2(a1) + dword_C00266EC)));
  }
  v3 = v20;
LABEL_9:
  *v4 = BYTE3(a1);
  if ( v1 != 0 )
  {
    if ( v1 != 1 )
    {
      if ( v1 == 2 )
      {
        if ( BYTE2(a1) == 6 )
        {
          LOWORD(v4) = sub_C004D341(v20);
          return (int16_t)v4;
        }
        if ( BYTE2(a1) == 7 )
        {
          if ( v3 == 1 || v3 == 2 || v3 == 3 || v3 == 4 )
          {
            sub_C004AFC9(v21, 1);
            LOWORD(v4) = sub_C004F1AE(v21, 1);
            return (int16_t)v4;
          }
        }
        else
        {
          LOWORD(v4) = BYTE2(a1) - 8;
          if ( BYTE2(a1) != 8 )
            return (int16_t)v4;
        }
        BYTE4(a1) = 0;
        do
        {
          LOWORD(v4) = sub_C004CB66(HIDWORD(a1));
          ++BYTE4(a1);
        }
        while ( BYTE4(a1) < 2u );
      }
      return (int16_t)v4;
    }
    if ( BYTE2(a1) <= 0xBu )
    {
      if ( BYTE2(a1) >= 0xAu )
      {
        LOWORD(v4) = sub_C004D16C(v20);
        if ( v3 == 5 || v3 == 6 || v3 == 7 )
        {
          BYTE4(a1) = 0;
          do
          {
            LOWORD(v4) = sub_C004CB66(HIDWORD(a1));
            ++BYTE4(a1);
          }
          while ( BYTE4(a1) < 2u );
        }
      }
      else
      {
        v17 = 0;
        if ( BYTE2(a1) != 0 )
        {
          if ( BYTE2(a1) == 1 )
          {
            BYTE4(a1) = 0;
            do
            {
              LOWORD(v4) = sub_C00545E0(HIDWORD(a1));
              ++BYTE4(a1);
            }
            while ( BYTE4(a1) < 2u );
          }
          else
          {
            LOWORD(v4) = BYTE2(a1) - 2;
            if ( BYTE2(a1) == 2 && (v3 == 5 || v3 == 6 || v3 == 7) )
            {
              BYTE4(a1) = 0;
              do
              {
                LOWORD(v4) = sub_C004CB66(HIDWORD(a1));
                ++BYTE4(a1);
              }
              while ( BYTE4(a1) < 2u );
            }
          }
        }
        else
        {
          for ( i = 2; i != 0; --i )
            LOWORD(v4) = sub_C005467B(v17++);
        }
      }
      return (int16_t)v4;
    }
    if ( BYTE2(a1) == 12 )
    {
      LOWORD(v4) = sub_C004D293(v20);
      return (int16_t)v4;
    }
    if ( BYTE2(a1) != 13 )
    {
      LOWORD(v4) = BYTE2(a1) - 14;
      if ( BYTE2(a1) != 14 )
        return (int16_t)v4;
      goto LABEL_70;
    }
    if ( v3 == 1 || v3 == 2 || v3 == 3 || v3 == 4 )
    {
      sub_C004AEAC(v21, 1);
    }
    else
    {
      if ( v3 != 8 )
      {
LABEL_70:
        BYTE4(a1) = 0;
        do
        {
          LOWORD(v4) = sub_C004CB66(HIDWORD(a1));
          ++BYTE4(a1);
        }
        while ( BYTE4(a1) < 2u );
        return (int16_t)v4;
      }
      sub_C004B0E0(v21);
    }
    LOWORD(v4) = sub_C004F1AE(v21, 0);
    return (int16_t)v4;
  }
  LOWORD(v4) = BYTE2(a1);
  if ( BYTE2(a1) > 0x1Fu )
  {
    switch ( BYTE2(a1) )
    {
      case '(':
        BYTE4(a1) = 0;
        v13 = 0;
        v14 = 0;
        do
        {
          HIWORD(v15) = HIWORD(dword_C00266F8);
          v16 = dword_C00266F8 + v13;
          LOWORD(v15) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v13 + 37)));
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v16 + 29) ))= (uint8_t)sub_C0053FAC(HIDWORD(a1), 0, v15);
          LOBYTE(v4) = sub_C0053D21(SBYTE4(a1), 0, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v16 + 29))));
          ++BYTE4(a1);
          v13 += 92;
          LOWORD(v4) = (uint8_t)v4;
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v14 + 45) ))= (uint8_t)v4;
          v14 += 92;
        }
        while ( BYTE4(a1) < 2u );
        break;
      case ':':
        BYTE4(a1) = 0;
        v9 = 0;
        v10 = 2;
        do
        {
          HIWORD(v11) = HIWORD(dword_C00266F8);
          v12 = dword_C00266F8 + v9;
          LOWORD(v11) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v9 + 39)));
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 31) ))= (uint8_t)sub_C0053FAC(HIDWORD(a1), 1, v11);
          LOBYTE(v4) = sub_C0053D21(SBYTE4(a1), 1, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 31))));
          ++BYTE4(a1);
          v9 += 92;
          LOWORD(v4) = (uint8_t)v4;
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v10 + 45) ))= (uint8_t)v4;
          v10 += 92;
        }
        while ( BYTE4(a1) < 2u );
        break;
      case 'L':
        BYTE4(a1) = 0;
        v5 = 0;
        v6 = 4;
        do
        {
          HIWORD(v7) = HIWORD(dword_C00266F8);
          v8 = dword_C00266F8 + v5;
          LOWORD(v7) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v5 + 41)));
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 33) ))= (uint8_t)sub_C0053FAC(HIDWORD(a1), 2, v7);
          LOBYTE(v4) = sub_C0053D21(SBYTE4(a1), 2, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 33))));
          ++BYTE4(a1);
          v5 += 92;
          LOWORD(v4) = (uint8_t)v4;
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v6 + 45) ))= (uint8_t)v4;
          v6 += 92;
        }
        while ( BYTE4(a1) < 2u );
        break;
      default:
        break;
    }
  }
  else
  {
    if ( BYTE2(a1) >= 0x1Eu )
      goto LABEL_23;
    switch ( BYTE2(a1) )
    {
      case 9u:
        LOWORD(v4) = sub_C004CC50(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 3))));
        return (int16_t)v4;
      case 0xAu:
        LOWORD(v4) = sub_C004CCAD(SBYTE3(a1));
        return (int16_t)v4;
      case 0xDu:
        sub_C004D3CA();
        LOWORD(v4) = sub_C004CA77(v21);
        return (int16_t)v4;
      case 0xEu:
        LOWORD(v4) = sub_C004D455();
        return (int16_t)v4;
      case 0xFu:
LABEL_23:
        LOWORD(v4) = sub_C004B3BB();
        return (int16_t)v4;
      default:
        break;
    }
    LOWORD(v4) = BYTE2(a1) - 17;
    if ( BYTE2(a1) == 17 )
      LOWORD(v4) = sub_C00531F6();
  }
  return (int16_t)v4;
}
int sub_C004ACD4()
{
  int16_t v1; 

  v1 = 256;
  return sub_C005334D(v1);
}
void sub_C004ACEB()
{
  sub_C00487A7(dword_C00228A4);
  sub_C00487A7(dword_C003F36C);
  sub_C004D141();
  if ( ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F36C + 118) ))| *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 118)))) & 1) == 1 && byte_C0032730 != 0 )
  {
    if ( dword_C0032738 != 0 )
    {
      --dword_C0032738;
    }
    else
    {
      sub_C004A161();
      byte_C0032730 = 0;
    }
  }
}
char sub_C004AD25(uint8_t a1, char a2)
{
  char result; 
  int v3; 
  int v4; 
  int v5; 
  int16_t v6; 
  int16_t v7; 
  int v8; 
  int v9; 
  uint8_t v10; 

  result = dword_C00266FC + 110 * a1;
  v3 = dword_C003DCC8 + 65 * a1;
  v4 = dword_C00266FC + 110 * a1;
  v9 = v4;
  if ( a2 == 2 )
  {
    v10 = 5;
    v5 = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 8;
    while ( 1 )
    {
      v6 = sub_C004C5F0(
             *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * v10 + 20)
           ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * v10 + 38)
           ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v5)
           ))+ 2
           * ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 2 * (uint8_t)(v10 - 5)) ))<< 7)
            + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 2 * (uint8_t)(v10 - 5) + 1)))),
             0,
             31916);
      v7 = sub_C004B8C1(v6);
      v8 = v3 + v10++;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 2) ))^= (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 2) ))^ HIBYTE(v7)) & 3;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 11) ))= v7;
      v5 += 2;
      result = v10 - 1;
      if ( (uint8_t)(v10 - 1) >= 6u )
        break;
      v4 = v9;
    }
  }
  return result;
}
int sub_C004ADFF(uint8_t a1)
{
  int v1; 
  int16_t v2; 
  int result; 
  char v4; 

  v1 = dword_C003DCC8 + 65 * a1;
  v2 = sub_C004C5F0(
         (uint16_t)(*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 14)
                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((110 * a1 + dword_C00266FC + 34)
                          ))+ 2
                          * ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 4) ))<< 7) + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 5))))),
         0,
         31916);
  result = sub_C004B8C1(v2);
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 9)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 18) ))= result;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 9) ))= v4 ^ (v4 ^ BYTE1(result)) & 3;
  return result;
}
void sub_C004AEAC(uint8_t a1, char a2)
{
  int v2; 
  uint8_t v3; 
  int v4; 
  char v5; 
  char v6; 
  uint8_t *v7; 
  uint8_t v8; 
  uint8_t v9; 
  char v10; 
  char v11; 
  uint8_t *v12; 
  unsigned int v13; 

  v2 = dword_C003DCC8 + 65 * a1;
  if ( a2 == 1 )
  {
    v13 = 0;
    v3 = 1;
    do
    {
      v4 = 32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))+ dword_C003DCBC - 8;
      if ( ((v3 - 1) & 1) != 0 )
        v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((v13 >> 1) + v4 + 12) ))& 0xF;
      else
        v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((v13 >> 1) + v4 + 12) ))>> 4;
      v6 = sub_C004C5F0(
             (char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F394[v3] + 109) ))- 64),
             0,
             7);
      v7 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v3++ + 2)));
      ++v13;
      *v7 = (*v7 & 0xE3) + 4 * v6;
    }
    while ( (uint8_t)(v3 - 1) < 4u );
  }
  else if ( a2 == 2 )
  {
    v8 = 5;
    do
    {
      v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 6)));
      if ( ((v8 - 1) & 1) != 0 )
        v10 = v9 & 0xF;
      else
        v10 = v9 >> 4;
      v11 = sub_C004C5F0(
              (char)(v10 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F394[v8] + 109) ))- 64),
              0,
              7);
      v12 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v8++ + 2)));
      *v12 = (*v12 & 0xE3) + 4 * v11;
    }
    while ( (uint8_t)(v8 - 1) < 6u );
  }
}
void sub_C004AFC9(uint8_t a1, char a2)
{
  int v2; 
  uint8_t v3; 
  uint8_t v4; 
  uint8_t v5; 
  int v6; 
  int v7; 
  uint8_t v8; 
  char v9; 
  uint8_t v10; 
  uint8_t v11; 
  char v12; 
  char v13; 
  uint8_t *v14; 
  uint8_t v15; 
  uint8_t v16; 

  v2 = dword_C003DCC8 + 65 * a1;
  if ( a2 == 1 )
  {
    v3 = 0;
    v16 = 0;
    do
    {
      v4 = v3 >> 1;
      v5 = v3 + 1;
      v6 = v5;
      v15 = v5;
      v7 = dword_C00266EC + 10 * ((uint8_t)byte_C003F3A4[v5] + 24);
      v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))+ dword_C003DCBC - 8 + v4 + 14)));
      if ( (v16 & 1) != 0 )
        v9 = v8 & 0xF;
      else
        v9 = v8 >> 4;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v6 + 38) ))= (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v6 + 38) ))& 0xE3)
                               + 4 * sub_C004C5F0((char)(v9 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 7) ))- 64), 0, 7);
      v3 = v15;
      v16 = v15;
    }
    while ( v15 < 4u );
  }
  else if ( a2 == 2 )
  {
    v10 = 5;
    do
    {
      v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 8)));
      if ( ((v10 - 1) & 1) != 0 )
        v12 = v11 & 0xF;
      else
        v12 = v11 >> 4;
      v13 = sub_C004C5F0(
              (char)(v12 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)byte_C003F3A4[v10] + 24) + 7) ))- 64),
              0,
              7);
      v14 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v10++ + 38)));
      *v14 = (*v14 & 0xE3) + 4 * v13;
    }
    while ( (uint8_t)(v10 - 1) < 6u );
  }
}
char sub_C004B0E0(uint8_t a1)
{
  int v1; 
  char result; 

  v1 = dword_C003DCC8 + 65 * a1;
  result = (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 10) ))& 0xE3)
         + 4
         * sub_C004C5F0(
             (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))+ dword_C003DCBC + 3)
                  ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39C + 109)
                  ))- 64),
             0,
             7);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 10) ))= result;
  return result;
}
char sub_C004B13F(uint8_t a1, char a2)
{
  int v2; 
  char result; 

  v2 = dword_C003DCC8 + 65 * a1;
  result = dword_C00266EC + 18 * byte_C003F39B + 96;
  if ( a2 == 2 )
  {
    result = (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 9) ))& 0xE3)
           + 4
           * sub_C004C5F0(
               (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 7)
                    ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39B + 109)
                    ))- 64),
               0,
               7);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 9) ))= result;
  }
  return result;
}
void sub_C004B19F(uint8_t a1, char a2)
{
  int v2; 
  uint8_t v3; 
  int v4; 
  uint8_t v5; 
  char v6; 
  char v7; 
  char v8; 
  char v9; 

  v2 = dword_C003DCC8 + 65 * a1;
  if ( a2 == 2 )
  {
    v3 = 0;
    do
    {
      v9 = v3 + 1;
      v4 = (uint8_t)(v3 + 1);
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + (v3 >> 1) + 10)));
      if ( (v3 & 1) != 0 )
        v6 = v5 & 0xF;
      else
        v6 = v5 >> 4;
      v7 = sub_C004C5F0(
             (char)(v6 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F394[v4] + 110) ))- 64),
             0,
             3);
      v8 = sub_C00440FC(a1, 1, v9);
      v3 = v9;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v4 + 29) ))= v8 + (v7 << 6);
    }
    while ( (uint8_t)v9 < 6u );
  }
}
void sub_C004B23F(uint8_t a1, char a2)
{
  int v2; 
  uint8_t v3; 
  int v4; 
  uint8_t v5; 
  char v6; 
  char v7; 
  char v8; 
  char v9; 

  v2 = dword_C003DCC8 + 65 * a1;
  if ( a2 == 2 )
  {
    v3 = 0;
    do
    {
      v9 = v3 + 1;
      v4 = (uint8_t)(v3 + 1);
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + (v3 >> 1) + 14)));
      if ( (v3 & 1) != 0 )
        v6 = v5 & 0xF;
      else
        v6 = v5 >> 4;
      v7 = sub_C004C5F0(
             (char)(v6 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)byte_C003F3A4[v4] + 24) + 8) ))- 64),
             0,
             3);
      v8 = sub_C00440FC(a1, 2, v9);
      v3 = v9;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + v4 + 56) ))= v8 + (v7 << 6);
    }
    while ( (uint8_t)v9 < 6u );
  }
}
char sub_C004B2E1(uint8_t a1, char a2)
{
  int v2; 
  char result; 
  char v4; 

  v2 = dword_C003DCC8 + 65 * a1;
  result = dword_C00266EC + 18 * byte_C003F39C + 96;
  if ( a2 == 2 )
  {
    v4 = sub_C004C5F0(
           (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 9)
                ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39C + 110)
                ))- 64),
           0,
           3);
    result = sub_C00440FC(a1, 1, 8);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 37) ))= result + (v4 << 6);
  }
  return result;
}
char sub_C004B34E(uint8_t a1, char a2)
{
  int v2; 
  char result; 
  char v4; 

  v2 = dword_C003DCC8 + 65 * a1;
  result = dword_C00266EC + 18 * byte_C003F39B + 96;
  if ( a2 == 2 )
  {
    v4 = sub_C004C5F0(
           (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 13)
                ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39B + 110)
                ))- 64),
           0,
           3);
    result = sub_C00440FC(a1, 1, 7);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 36) ))= result + (v4 << 6);
  }
  return result;
}
int sub_C004B3BB()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int result; 
  int v5; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = dword_C00266EC;
  v2 = dword_C003DCCC;
  v3 = dword_C00266E8 + ((v0 + 31) << 7);
  v5 = dword_C003E120[(char)sub_C004C5F0(
                              (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 15)
                                   ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 50)
                                   ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v0 + dword_C00266F0 + 333)
                                   ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v0 + dword_C00266F0 + 332)
                                   ))+ 0x80),
                              -64,
                              63)];
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 13) ))= ((uint8_t)sub_C004C5F0(
                                                        (int16_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 30)
                                                                ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 2)
                                                                ))- 64),
                                                        0,
                                                        127) << 16)
                                  / v5;
  result = ((uint8_t)sub_C004C5F0(
                               (int16_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 3)
                                       ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 31)
                                       ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 49)
                                       ))- 128),
                               0,
                               127) << 16)
         / v5;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 14) ))= result;
  return result;
}
int sub_C004B48D(int a1, int a2)
{
  int v2; 
  uint8_t v3; 
  uint16_t v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  uint8_t *v9; 
  char v11; 
  uint8_t *v12; 

  v2 = dword_C003DCDC;
  v12 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCCC));
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 13)));
  v4 = v3 + *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 5)));
  if ( (uint8_t)a2 == 1 )
  {
    v5 = dword_C003DCC0;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))== 125 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 200) ))= 0;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 201) ))= 0;
    }
    else
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 200) ))= v3;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 201) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 14)));
    }
    v6 = 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 58;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v5 ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 98)));
    v7 = sub_C004CF5A(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 17))))
       + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 17) ))% 12 + v6)
       ))- 64;
    v8 = dword_C003DCC0;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 98) ))= v7;
  }
  else
  {
    v8 = dword_C003DCC0;
  }
  v9 = v12;
  v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 200)));
  LOBYTE(v9) = *v12;
  LOBYTE(a2) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 201)));
  LOBYTE(v8) = v11 + a2;
  return sub_C004C0A5(a1, v8, v11, a2, v4, (uint8_t)v9);
}
void sub_C004B563(int a1, int a2, char a3)
{
  int v3; 
  int v4; 
  uint16_t v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  uint8_t v12; 
  char *v13; 
  char v14; 

  v3 = dword_C003DCDC;
  v4 = 1;
  if ( (uint8_t)a3 > 1u )
    v5 = a2;
  else
    v5 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 9)));
  if ( (uint8_t)a2 != 0 )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 15) ))!= 0 )
    {
      v12 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 11)));
      if ( v12 >= 8u )
      {
        while ( 1 )
          ;
      }
      v13 = &aXZyc[4024 * v12];
      if ( (uint8_t)a2 == 1 )
      {
        sub_C004DDE6(a1, 1, (uint32_t)(uintptr_t)&aXZyc[4024 * v12]);
        sub_C004E168(a1, (uint32_t)(uintptr_t)v13);
        sub_C004DFA1(a1, 1, (uint32_t)(uintptr_t)v13);
      }
      else if ( (uint8_t)a2 == 2 )
      {
        sub_C004E6F9(a1, (uint32_t)(uintptr_t)&aXZyc[4024 * v12]);
        sub_C004DDE6(a1, 2, (uint32_t)(uintptr_t)v13);
        sub_C004DFA1(a1, 2, (uint32_t)(uintptr_t)v13);
        sub_C004E207(a1, 2, (uint32_t)(uintptr_t)v13);
        sub_C004E2A5(a1, 2, (uint32_t)(uintptr_t)v13);
        sub_C004E39D(a1, 2, (uint32_t)(uintptr_t)v13);
        sub_C004E497(a1, 2, (uint32_t)(uintptr_t)v13);
        sub_C004E542(a1, 2, (uint32_t)(uintptr_t)v13);
      }
    }
    else if ( (uint8_t)a2 == 1 )
    {
      sub_C004AEAC(a1, 1);
      sub_C004B0E0(a1);
      sub_C004AFC9(a1, 1);
    }
    else
    {
      if ( (uint8_t)a2 != 2 )
      {
        while ( 1 )
          ;
      }
      sub_C004ADFF(a1);
      sub_C004AEAC(a1, 2);
      sub_C004AFC9(a1, 2);
      sub_C004B13F(a1, 2);
      sub_C004B19F(a1, 2);
      sub_C004B23F(a1, 2);
      sub_C004B2E1(a1, 2);
      sub_C004B34E(a1, 2);
    }
  }
  else
  {
    LOBYTE(v3) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 23)));
    v6 = v5;
    v14 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 22)));
    LOBYTE(a2) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 21)));
    LOBYTE(v4) = a2 + v14;
    sub_C004C004(a1, v4, a2, v14, v5, v3);
    v7 = dword_C003DCDC;
    LOBYTE(v7) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 23)));
    sub_C004BED7(a1, v4, a2, v14, v6, v7);
    v8 = dword_C003DCDC;
    LOBYTE(v8) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 24)));
    sub_C004BAB3(a1, v4, a2, v14, v6, v8, a3);
    v9 = dword_C003DCDC;
    LOBYTE(v9) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 24)));
    sub_C004BCF7(a1, v4, a2, v14, v6, v9, a3);
    v10 = dword_C003DCDC;
    LOBYTE(v10) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 24)));
    sub_C004BDE5(a1, v4, a2, v14, v6, v10, a3);
    v11 = dword_C003DCDC;
    LOBYTE(v11) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 24)));
    sub_C004BBD5(a1, v4, a2, v14, v6, v11, a3);
  }
}
int sub_C004B782(int a1, int a2)
{
  char v2; 
  int v3; 
  int v4; 

  v2 = a2 / 1200 - 1;
  v3 = a2 % 1200;
  v4 = a2 % 1200 / 100;
  if ( v2 >= 0 )
  {
    if ( v2 <= 7 )
    {
      LOBYTE(a2) = a2 / 1200 - 1;
      v4 += 12;
    }
    else
    {
      v4 += 24;
      LOBYTE(a2) = 7;
      if ( v2 != 8 || v4 > 29 )
        v4 = 29;
    }
  }
  else
  {
    LOBYTE(a2) = 0;
  }
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a2 ))+ 1) ))= (dword_C003E220[v4] + v3 % 100 * ((dword_C003E224[v4] - dword_C003E220[v4]) / 0x64u))
                              / 0x64;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))= a2;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2) ))= BYTE2(a2);
  return a1;
}
unsigned int sub_C004B8C1(uint16_t a1)
{
  int v2; 

  if ( a1 < 0x5400u )
    return 0;
  v2 = (uint16_t)word_C003E928[a1 % 1024];
  if ( a1 >> 10 == 20 )
    return (v2 + 0x10000) / 0x24000u;
  else
    return (uint16_t)word_C003E908[(uint16_t)((a1 >> 10) - 20)] * (v2 + 0x10000) / 147456;
}
int sub_C004BA28(char a1, char a2, uint8_t *a3, uint8_t *a4, uint8_t *a5, uint8_t *a6)
{
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 16) ))!= 0 )
    return sub_C004E7AC(a1, a2, a3, a4, a5, a6);
  else
    return sub_C004BA59(a1, a2, a3, a4, a5, a6);
}
char sub_C004BA59(uint8_t a1, uint8_t a2, uint8_t *a3, uint8_t *a4, uint8_t *a5, uint8_t *a6)
{
  int16_t v6; 
  uint8_t *v7; 
  char v9; 
  char v10; 

  v6 = 0;
  while ( 1 )
  {
    v7 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + 12 * v6 + 8)));
    if ( (a1 & *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + 12 * v6 + 9)))) == *v7
      && (a2 & *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + 12 * v6 + 11)))) == *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + 12 * v6 + 10) )))
    {
      break;
    }
    if ( ++v6 >= 148 )
      return 0;
  }
  *a3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + 12 * v6 + 12)));
  *a4 = v7[5];
  v9 = v7[6];
  v10 = v7[10];
  *a5 = v9;
  *a6 = v10;
  return 1;
}
char sub_C004BCF7(int a1, char a2, int a3, int a4, int16_t a5, char a6, char a7)
{
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  char result; 
  int16_t v17; 
  int v18; 

  HIWORD(v7) = HIWORD(dword_C003DCC0);
  v8 = dword_C003DCC8 + 65 * (uint8_t)a1;
  v9 = dword_C00266FC + 110 * (uint8_t)a1;
  v10 = dword_C003DCC0 + 98;
  LOWORD(a1) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 28)));
  v17 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 126)));
  if ( a7 == 1 && *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 126) ))== 127 )
  {
    v11 = 127;
  }
  else if ( a6 == 2 )
  {
    v18 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 80)));
    v13 = sub_C004C483(a2, a5, a3, a4, 2);
    HIWORD(v7) = 0;
    v11 = dword_C003E508[(uint8_t)((uint16_t)(v18
                                                            + ((unsigned int)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 80) ))- v18) * v13) >> 16)) >> 8)]
        / 256;
  }
  else
  {
    v12 = sub_C004C483(a2, a5, a3, a4, a6);
    v7 = (int16_t)a1;
    v11 = a1 + ((unsigned int)((v17 - (int16_t)a1) * v12) >> 16);
  }
  LOWORD(v7) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 73)));
  v14 = sub_C004C65A(v11 + v7, 0, 127);
  LOWORD(v15) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 64)));
  result = sub_C004C65A(v14 + v15, 0, 127) & 0x7F;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 28) ))= result;
  return result;
}
char sub_C004BDE5(int a1, char a2, int a3, int a4, int16_t a5, char a6, char a7)
{
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  char result; 
  int v18; 
  int16_t v19; 

  HIWORD(v7) = HIWORD(dword_C003DCC0);
  v8 = dword_C003DCC8 + 65 * (uint8_t)a1;
  v9 = dword_C00266FC + 110 * (uint8_t)a1;
  LOWORD(a1) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 30)));
  v18 = v9;
  v19 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 128)));
  if ( a7 == 1 && *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 128) ))== 127 )
  {
    v11 = 127;
  }
  else if ( a6 == 2 )
  {
    v13 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 84)));
    v10 = dword_C003DCC0 + 98;
    v14 = v13 + ((unsigned int)((*(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 84) ))- v13) * sub_C004C483(a2, a5, a3, a4, 2)) >> 16);
    v9 = v18;
    HIWORD(v7) = 0;
    v11 = dword_C003E508[BYTE1(v14)] / 256;
  }
  else
  {
    v12 = sub_C004C483(a2, a5, a3, a4, a6);
    v7 = v19 - (int16_t)a1;
    v11 = a1 + ((unsigned int)(v7 * v12) >> 16);
  }
  LOWORD(v7) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 72)));
  v15 = sub_C004C65A(v11 + v7, 0, 127);
  LOWORD(v16) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 63)));
  result = sub_C004C65A(v15 + v16, 0, 127) & 0x7F;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 27) ))= result;
  return result;
}
unsigned int sub_C004C004(int16_t a1, char a2, int a3, int a4, int16_t a5, char a6)
{
  int v6; 
  uint16_t v7; 
  int v8; 
  int v9; 
  int v10; 
  uint16_t v11; 
  uint16_t v12; 
  unsigned int result; 
  char v14; 
  uint16_t v15; 

  v6 = dword_C003DCC8 + 65 * (uint8_t)a1;
  v7 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 96)));
  v8 = dword_C00266FC + 110 * (uint8_t)a1;
  v15 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 194)));
  v9 = sub_C004C483(a2, a5, a3, a4, a6);
  v10 = v7;
  LOWORD(v10) = v7 + (((v15 - (unsigned int)v7) * v9) >> 16) + *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 36)));
  v11 = sub_C004C429(v10, 8);
  v12 = sub_C004C5F0(v11, 0, 31916);
  result = sub_C004B8C1(v12);
  v14 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 10)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 19) ))= result;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 10) ))= v14 ^ (v14 ^ BYTE1(result)) & 3;
  return result;
}
int16_t sub_C004C0A5(uint8_t a1, uint8_t a2, int a3, int a4, int16_t a5, char a6)
{
  int v6; 
  uint8_t *v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  uint16_t v12; 
  int v13; 
  int v15; 
  int16_t *v16; 
  uint8_t v17[3]; 

  v6 = dword_C00266FC + 110 * a1;
  v7 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC8 + 65 * a1)));
  v8 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCC0));
  v9 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 98) ))- *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCC0));
  v16 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v6));
  if ( v9 < 0 )
  {
    LOBYTE(v6) = (uint8_t)a4 >> 1;
    v15 = v6;
    LOBYTE(v6) = (uint8_t)a3 >> 1;
    v10 = sub_C004C483(a2 >> 1, a5, v6, v15, a6);
  }
  else
  {
    v10 = sub_C004C483(a2, a5, a3, a4, a6);
  }
  v11 = v8 + ((unsigned int)(v9 * v10) >> 16);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 196) ))= (v11 << 16) / 76808 + 21097;
  v12 = sub_C004C65A(*v16 + ((unsigned int)(11272 * *v16) >> 16) + v11, 0, 11479);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 198) ))= v12;
  v13 = sub_C004B782((int)(uintptr_t)(g_arena + 0x01F00000u), v12);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v17 ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v13));
  v17[2] = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v13 + 2)));
  *v7 = v17[1];
  v7[1] = (v17[2] + 4 * v17[0]) & 0x1F;
  return *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(&v17[1]));
}
int16_t sub_C004C429(int a1, uint8_t a2)
{
  uint8_t *v2; 
  int v3; 

  if ( a2 == 8 )
    v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCE4));
  else
    v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + dword_C003DCE4)));
  if ( v2[3] == 1 && *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 196) ))<= (uint16_t)a1 )
    LOWORD(v3) = a1;
  else
    return a1 + (*v2 - 50) * (*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 196) ))- (uint16_t)a1) / 50;
  return v3;
}
unsigned int sub_C004C483(uint8_t a1, uint16_t a2, int a3, int a4, char a5)
{
  if ( a1 != 0 )
  {
    if ( a5 == 1 || a5 == 2 )
    {
      if ( a2 < a1 )
        return dword_C003F128[(uint8_t)(127 * a2 / a1)];
    }
    else if ( a5 == 0 && a2 < a1 )
    {
      return (a2 << 16) / (unsigned int)a1;
    }
  }
  return 0x10000;
}
double sub_C004C4E3(uint8_t a1, uint16_t a2, int a3, int a4, char a5)
{
  int v5; 
  float v7; 
  float v8; 
  float v9; 
  float v10; 
  float v11; 

  if ( a1 == 0 )
    return 1.0;
  if ( a5 != 1 && a5 != 2 )
  {
    if ( a5 == 0 && a2 < a1 )
    {
      sub_C0044573(1);
      v10 = (double)a1 * dbl_C0000120;
      v7 = ((double)a2 - v10) * flt_C0000128;
      v5 = sub_C00445E1(v7);
      v8 = v10 * flt_C000012C;
      v11 = (double)(v5 / sub_C00445E1(v8) + 500) * flt_C0000130;
      sub_C0044573(0);
      return v11;
    }
    return 1.0;
  }
  if ( a2 >= a1 )
    return 1.0;
  v9 = dbl_C0000120 - (double)(127000 * a2 / a1) * flt_C0000134;
  return flt_C003E308[(uint8_t)sub_C004461F(v9)];
}
int sub_C004C5F0(int a1, int a2, int a3)
{
  int result; 

  result = a1;
  if ( a1 > a3 )
    return a3;
  if ( a1 < a2 )
    return a2;
  return result;
}
int sub_C004C65A(int a1, int a2, int a3)
{
  int result; 

  result = a1;
  if ( (int16_t)a1 > (int16_t)a3 )
    return a3;
  if ( (int16_t)a1 < (int16_t)a2 )
    return a2;
  return result;
}
int sub_C004C676(uint8_t a1)
{
  int v1; 
  int v2; 
  uint8_t *v3; 
  uint16_t *v4; 
  int v5; 
  int v6; 
  uint8_t v7; 
  uint16_t *v8; 
  int v9; 
  int v10; 
  int v11; 
  uint8_t v12; 
  uint16_t *v13; 
  uint32_t *v14; 
  int v15; 
  int v16; 
  int v17; 
  uint8_t v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  uint8_t v23; 
  int v24; 
  uint16_t *v25; 
  uint8_t *v26; 
  int16_t v27; 
  int result; 
  int v29; 
  uint8_t *v30; 
  int v31; 
  uint8_t *j; 
  int v33; 
  uint8_t *v34; 
  int v35; 
  int v36; 
  uint16_t *i; 
  uint32_t *v38; 
  uint16_t *v39; 
  uint32_t *v40; 
  uint16_t *v41; 
  uint16_t *v42; 
  int v43; 
  bool v44; 
  uint8_t v45; 
  uint8_t v46; 
  uint8_t v47; 

  v1 = dword_C00266FC + 110 * a1;
  v2 = dword_C003DCC0 + 98;
  v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))+ dword_C003DCBC - 8)));
  v43 = dword_C003DCC0;
  v44 = (*v3 & 0x38) != 0 && (*v3 & 0x40) == 0x40;
  v45 = 0;
  v36 = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v33 = v36;
  v30 = v3 + 17;
  v40 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 32)));
  v4 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 4)));
  for ( i = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC0 + 4))); ; v4 = i )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
    {
      *v4 = 127;
      *v40 = 0;
    }
    else
    {
      *v4 = v4[49];
      *v40 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v40 ))+ 98)));
    }
    HIWORD(v5) = HIWORD(dword_C003DCD4);
    ++v45;
    LOWORD(v5) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v33 + 16)));
    HIWORD(v6) = HIWORD(v30);
    LOWORD(v6) = *v30;
    v7 = sub_C004C65A(v6 + (uint16_t)*(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + v45 + 74) ))+ v5, 0, 127);
    i[49] = v7;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v40 ))+ 98) ))= dword_C003E708[v7];
    if ( !v44 )
    {
      *i = i[49];
      *v40 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v40 ))+ 98)));
    }
    ++i;
    ++v40;
    ++v33;
    ++v30;
    if ( v45 >= 6u )
      break;
  }
  v46 = 0;
  v31 = v36;
  v34 = v3 + 24;
  v38 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 56)));
  v8 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 16)));
  v9 = v43 - v2;
  v41 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 16)));
  while ( 1 )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v8 ))+ v9) ))= 127;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v38 ))+ v9) ))= 0;
    }
    else
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v8 ))+ v9) ))= *v8;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v38 ))+ v9) ))= *v38;
    }
    HIWORD(v10) = HIWORD(dword_C003DCD4);
    ++v46;
    LOWORD(v10) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v31 + 24)));
    HIWORD(v11) = HIWORD(v34);
    LOWORD(v11) = *v34;
    v12 = sub_C004C65A(v11 + (uint16_t)*(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + v46 + 101) ))+ v10, 0, 127);
    v13 = v41++;
    *v13 = v12;
    v14 = v38++;
    ++v31;
    ++v34;
    *v14 = dword_C003E708[v12];
    if ( v46 >= 6u )
      break;
    v8 = v41;
    v9 = v43 - v2;
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 80) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 28) ))= 127;
  }
  else
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 28) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 28)));
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 80) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 80)));
  }
  HIWORD(v15) = HIWORD(dword_C003DCD4);
  HIWORD(v16) = HIWORD(v36);
  LOWORD(v15) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v36 + 22)));
  LOWORD(v16) = v3[16];
  v17 = v16 + v15;
  LOWORD(v16) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 82)));
  v18 = sub_C004C65A(v16 + v17, 0, 127);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 28) ))= v18;
  v19 = dword_C003E708[v18];
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 80) ))= v19;
  if ( !v44 )
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 28) ))= v18;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 80) ))= v19;
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 84) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 30) ))= 127;
  }
  else
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 30) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 30)));
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 84) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 84)));
  }
  HIWORD(v20) = HIWORD(dword_C003DCD4);
  HIWORD(v21) = HIWORD(v36);
  LOWORD(v20) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v36 + 23)));
  LOWORD(v21) = v3[23];
  v22 = v21 + v20;
  LOWORD(v21) = *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 81)));
  v23 = sub_C004C65A(v21 + v22, 0, 127);
  v24 = dword_C003E708[v23];
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 30) ))= v23;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 84) ))= v24;
  if ( !v44 )
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 30) ))= v23;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 84) ))= v24;
  }
  v47 = 0;
  v35 = v36;
  v25 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 88)));
  v26 = v3 + 4;
  v39 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 88)));
  for ( j = v3 + 4; ; v26 = j )
  {
    v42 = v25 + 49;
    *v25 = v25[49];
    v27 = sub_C004C5F0(
            *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 2 * ++v47 + 38) ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v35) ))+ 2 * (*v26 + (*(v26 - 1) << 7)),
            0,
            31916);
    *v42 = v27;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))== 125 )
      *v39 = v27;
    j += 2;
    v35 += 2;
    ++v39;
    if ( v47 >= 4u )
      break;
    v25 = v39;
  }
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 96) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96)));
  result = sub_C004C5F0(
             *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 54) ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v36 + 12) ))+ 2 * ((v3[1] << 7) + v3[2]),
             0,
             31916);
  v29 = dword_C003DCDC;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96) ))= result;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v29 + 26) ))== 125 )
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v43 + 96) ))= result;
  return result;
}
int sub_C004CA77(char a1)
{
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 15) ))!= 0 )
    return sub_C004D8AD(a1);
  else
    return sub_C004C676(a1);
}
int sub_C004CA9C(int a1)
{
  sub_C004B563(a1, 1, *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11) ))== 0);
  return sub_C004F1AE(a1, 1);
}
int sub_C004CACC(int a1)
{
  int v1; 
  char v2; 
  char v3; 
  bool v4; 
  char v5; 

  v1 = dword_C003DCDC;
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 19)));
  v3 = v2 - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 37)));
  if ( v2 == 0 || (v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 19) ))== *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 37))), v3 <= 0) )
  {
    v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 19)));
    v4 = v2 == 0;
  }
  if ( !v4 && v3 <= (int)*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 9) )))
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11) ))+= 2;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 9) ))= 0;
    sub_C004ED77();
    sub_C004CA77(a1);
    sub_C004CA9C(a1);
    v1 = dword_C003DCDC;
  }
  v5 = sub_C004E906(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 18))));
  
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))== 125 && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC ))== 0x81 || v5 != (char)0x80 )
    return sub_C004D0E1(0);
  if ( *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11) ))!= 0 )
    sub_C004B563(a1, 0, 0);
  else
    sub_C004B563(a1, 0, 1);
  return sub_C004F1AE(a1, 0);
}
int sub_C004CB66(int a1)
{
  sub_C004B563(a1, 2, 0);
  return sub_C004F1AE(a1, 2);
}
int sub_C004CB86(uint8_t a1, char a2)
{
  int result; 

  result = 24596 * a1 + dword_C003DCDC + 41;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 24595) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 24577) ))= 0;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 24587) ))= 0;
  if ( a2 == 0 )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 24579) ))= 0;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 24583) ))= 0;
  }
  return result;
}
int sub_C004CBCA(uint8_t a1, uint8_t a2)
{
  int16_t v2; 
  uint8_t *v3; 
  uint8_t *v4; 
  int v5; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 

  v2 = 0;
  v3 = (uint8_t *)sg_host_ptr(*(&off_C003DD28 + a1));
  if ( *v3 != 0 )
  {
    HIBYTE(v9) = 0;
    LOBYTE(v7) = 3;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v7 ))+ 1) ))= a2;
    LOBYTE(v9) = 1;
    v4 = v3 + 1;
    v5 = (uint8_t)*v3;
    do
    {
      BYTE1(v9) = HIBYTE(v2);
      BYTE2(v9) = v2;
      HIBYTE(v7) = *v4;
      sub_C004D6D8(v7, v9);
      ++v2;
      ++v4;
      --v5;
    }
    while ( v5 != 0 );
  }
  LOBYTE(v10) = 1;
  BYTE1(v10) = HIBYTE(v2);
  HIWORD(v10) = (uint8_t)v2;
  LOBYTE(v8) = 3;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v8 ))+ 1) ))= a2;
  HIBYTE(v8) = 126;
  return sub_C004D6D8(v8, v10);
}
int sub_C004CC50(int a1)
{
  const void *v1; 

  v1 = (const void *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C004CC91(a1)));
  LOBYTE(a1) = 0;
  memcpy((void *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCBC)), v1, 4024);
  do
  {
    sub_C004CB66(a1);
    LOBYTE(a1) = a1 + 1;
  }
  while ( (uint8_t)a1 < 2u );
  sub_C004F096();
  return sub_C004F12C();
}
char *sub_C004CC91(uint8_t a1)
{
  if ( a1 >= 8u )
  {
    while ( 1 )
      ;
  }
  return &aXZyc[4024 * a1];
}
int sub_C004CCAD(uint8_t a1)
{
  if ( a1 >= 8u )
  {
    while ( 1 )
      ;
  }
  memcpy((void *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCCC)), &dword_C003273C[446 * a1], 1784);
  return sub_C004B3BB();
}
int sub_C004CCE0()
{
  int v0; 
  int v1; 
  int v2; 
  uint8_t *v3; 
  int v4; 
  int result; 
  int v6; 
  uint8_t v7; 

  v0 = dword_C00266EC;
  sub_C004CC50(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 9))));
  sub_C004CCAD(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 10))));
  v1 = dword_C003DCDC;
  v7 = 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 17) ))= 48;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 18) ))= 125;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 20) ))= 0;
  v6 = 0;
  v2 = 0;
  while ( 1 )
  {
    v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + v2 + 41)));
    *v3 = 0;
    sub_C004CB86(v7, 0);
    sub_C004CBCA(0, v7);
    v2 += 24596;
    v4 = v6;
    v6 += 13;
    result = v4 + dword_C003DCE0;
    ++v7;
    v3[24595] = 1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))= 0;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 1) ))= 0;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 5) ))= 0;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 9) ))= 0;
    if ( v7 >= 0x10u )
      break;
    v1 = dword_C003DCDC;
  }
  return result;
}
int sub_C004CD73(uint8_t a1)
{
  int result; 
  int v2; 

  sub_C0043B3D();
  result = dword_C003DCDC;
  v2 = dword_C00266F4;
  word_C003DCC4 = 1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 25) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 17)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 17) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + v2)));
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 11) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 21) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 22) ))= 3;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 23) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 24) ))= 0;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 5) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 9) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 1) ))= 0;
  return result;
}
char sub_C004CDD1(char a1)
{
  int v1; 
  int v3; 

  LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  LOBYTE(v3) = v1;
  if ( (a1 & 2) != 0 )
  {
    LOBYTE(v1) = sub_C004CE84((uint8_t)v1);
  }
  else if ( (a1 & 4) != 0 )
  {
    LOBYTE(v1) = sub_C004CEF8((uint8_t)v1);
  }
  else if ( (a1 & 8) != 0 )
  {
    v1 = 104 * (uint8_t)v1;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + dword_C00266F4 + 4) ))!= 0 )
    {
      sub_C004B48D(v3, 0);
      LOBYTE(v1) = sub_C004F175((uint8_t)v3, 0);
    }
  }
  return v1;
}
int sub_C004CE33()
{
  int result; 
  int v1; 

  LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  result = 104 * (uint8_t)v1;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266F4 + 4) ))!= 0 )
  {
    sub_C004B48D(v1, 0);
    sub_C004CACC(v1);
    sub_C004F175((uint8_t)v1, 0);
    result = dword_C003DCDC;
    ++*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 5)));
    ++*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 9)));
  }
  return result;
}
int sub_C004CE84(int a1)
{
  int result; 

  sub_C004ED77();
  result = 104 * (uint8_t)a1;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266F4 + 4) ))!= 0 )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 14) ))== 0 )
      sub_C00532D5();
    sub_C004CA77(a1);
    sub_C004CA9C(a1);
    sub_C004B48D(a1, 1);
    sub_C004CACC(a1);
    sub_C004F175(a1, 1);
    result = dword_C003DCDC;
    ++*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 5)));
    ++*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 9)));
  }
  return result;
}
int sub_C004CEF8()
{
  int result; 
  char v1; 

  result = dword_C003DCDC;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC ))== 126 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))= 125;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 20) ))= 0;
  }
  else if ( (v1 & 0x7F) == 0x7F )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))= 125;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 20) ))= 0;
    return sub_C004CBCA(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 10))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)));
  }
  else if ( v1 == -126 )
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 1) ))= word_C003DD50[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 8)))];
  }
  return result;
}
int sub_C004CF5A(uint8_t a1)
{
  int v1; 
  int v2; 

  v1 = 100 * a1;
  if ( 16
     * (((16 * (*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9) ))& 0xF))
       | HIBYTE(*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9)))) & 0xF)
      - 128) != 0 )
  {
    if ( ((((16 * (*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9) ))& 0xF))
          | HIBYTE(*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9)))) & 0xF)
         - 128)
        & 0x8000000) != 0 )
      v2 = 26000
         * (((16 * (*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9) ))& 0xF))
           | HIBYTE(*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9)))) & 0xF)
          - 128);
    else
      v2 = 25504
         * (((16 * (*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9) ))& 0xF))
           | HIBYTE(*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 9)))) & 0xF)
          - 128);
    v1 += v2 / 0x10000;
  }
  return v1;
}
int sub_C004CFE4(char a1)
{
  uint8_t v1; 
  int result; 
  uint8_t v3; 
  char k; 
  char m; 
  char i; 
  char j; 

  v3 = 0;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  do
  {
    if ( a1 != 0 )
    {
      result = v1;
      if ( (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + dword_C003DCD0 + 2) ))& 3) == 0 )
      {
        for ( i = 1; (uint8_t)i <= 8u; ++i )
          sub_C0043C9B(v3, 1, i);
        for ( j = 1; (uint8_t)j <= 6u; ++j )
          result = sub_C0043C9B(v3, 2, j);
      }
    }
    else
    {
      for ( k = 1; (uint8_t)k <= 8u; ++k )
        sub_C0043D19(v3, 1, k);
      for ( m = 1; (uint8_t)m <= 6u; ++m )
        result = sub_C0043D19(v3, 2, m);
    }
    ++v3;
  }
  while ( v3 < 2u );
  return result;
}
int sub_C004D0E1(char a1)
{
  int v1; 
  int v2; 
  int result; 
  char v4; 

  v1 = dword_C003DCDC;
  v4 = 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))= 125;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 20) ))= 0;
  v2 = 0;
  do
  {
    if ( a1 != 0 )
      sub_C0050B59(dword_C00266F4 + v2 + 48, 8);
    else
      sub_C0050B59(dword_C00266F4 + v2 + 48, 11);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + v2 + 4) ))= 0;
    sub_C0054205(v4);
    result = sub_C004A5AB(v4++);
    v2 += 104;
  }
  while ( (uint8_t)v4 < 2u );
  return result;
}
uint8_t *sub_C004D141()
{
  uint8_t *result; 
  int16_t v1; 
  int16_t v2; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC));
  v1 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 1)));
  if ( v1 != 0 )
  {
    v2 = v1 - 1;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 1) ))= v2;
    if ( v2 == 0 && *result == 0x82 )
      return (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C004D0E1(1)));
  }
  return result;
}
int sub_C004D16C(uint8_t a1)
{
  int v1; 
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int result; 
  float v6; 
  int16_t v7; 
  int16_t v8; 

  v1 = (uint8_t)byte_C003F394[a1];
  v2 = dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7);
  v3 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 2 * v1)));
  v7 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 18)));
  v8 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * v1 + 106)));
  sub_C0044573(1);
  v6 = (double)(int16_t)(10
                       * ((HIBYTE(v8) & 0xF | (16 * (v8 & 0xF)))
                        + (HIBYTE(v3) & 0xF | (16 * (v3 & 0xF)))
                        + (HIBYTE(v7) & 0xF | (16 * (v7 & 0xF)))
                        - 384))
     * flt_C0000138;
  v4 = sub_C00445E1(v6);
  sub_C0044573(0);
  if ( a1 != 0 && a1 <= 6u )
  {
    result = dword_C003DCD4;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + 2 * ((uint8_t)(a1 - 1) + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))) ))= v4;
  }
  else if ( a1 == 8 )
  {
    result = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C003DCD4 + 12) ))= v4;
  }
  else
  {
    if ( a1 != 7 )
    {
      while ( 1 )
        ;
    }
    result = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C003DCD4 + 14) ))= v4;
  }
  return result;
}
int sub_C004D293(uint8_t a1)
{
  int v1; 
  int16_t v2; 
  int result; 
  char v4; 

  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v2 = 2
     * (192
      - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * ((uint8_t)byte_C003F394[a1] + 6))
      ))- *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((v1 + 31) << 7) + (uint8_t)byte_C003F394[a1] + 20)
      ))- *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((v1 + 31) << 7) + 29))));
  if ( v2 < -127 )
  {
    v4 = -127;
LABEL_5:
    LOBYTE(v2) = v4;
    goto LABEL_6;
  }
  if ( v2 > 127 )
  {
    v4 = 127;
    goto LABEL_5;
  }
LABEL_6:
  if ( a1 != 0 && a1 <= 6u )
  {
    result = (uint8_t)(a1 - 1);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v1 + result + dword_C003DCD4 + 16) ))= v2;
  }
  else if ( a1 == 8 )
  {
    result = dword_C003DCD4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v1 + dword_C003DCD4 + 22) ))= v2;
  }
  else
  {
    if ( a1 != 7 )
    {
      while ( 1 )
        ;
    }
    result = dword_C003DCD4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v1 + dword_C003DCD4 + 23) ))= v2;
  }
  return result;
}
int16_t sub_C004D341(uint8_t a1)
{
  int v1; 
  int v2; 
  int16_t v3; 
  int v4; 
  int16_t v5; 
  char v7; 

  v1 = (uint8_t)byte_C003F3A4[a1];
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v4 = dword_C00266E8 + ((v2 + 31) << 7);
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + v1 + 30)));
  LOWORD(v4) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 39)));
  v5 = 2 * (192 - v3 - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * v1 + 246) ))- v4);
  if ( v5 < -127 )
  {
    v7 = -127;
LABEL_5:
    LOBYTE(v5) = v7;
    goto LABEL_6;
  }
  if ( v5 > 127 )
  {
    v7 = 127;
    goto LABEL_5;
  }
LABEL_6:
  if ( a1 != 0 && a1 <= 6u )
  {
    v4 = (uint8_t)(a1 - 1);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v2 + v4 + dword_C003DCD4 + 24) ))= v5;
  }
  return v4;
}
int sub_C004D3CA()
{
  int v0; 
  int v1; 
  int v3; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  HIWORD(v1) = HIWORD(dword_C00266EC);
  LOWORD(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 13)));
  LOBYTE(v3) = 0;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v0 + dword_C003DCD4 + 30) ))= ((int16_t)sub_C004C65A(
                                                           v1
                                                         + 100
                                                         * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((v0 << 7) + dword_C00266E8 + 4020) ))- 64)
                                                         / 64,
                                                           0,
                                                           100) << 16)
                                             / 100;
  do
  {
    sub_C004CB66(v3);
    LOBYTE(v3) = v3 + 1;
  }
  while ( (uint8_t)v3 < 2u );
  sub_C004E8B1();
  sub_C004F096();
  return sub_C004F12C();
}
int sub_C004D455()
{
  int v0; 
  int v1; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  HIWORD(v1) = HIWORD(dword_C00266EC);
  LOWORD(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 14)));
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v0 + dword_C003DCD4 + 34) ))= ((int16_t)sub_C004C65A(
                                                           v1
                                                         + 100
                                                         * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((v0 << 7) + dword_C00266E8 + 4021) ))- 64)
                                                         / 64,
                                                           0,
                                                           100) << 16)
                                             / 100;
  return sub_C004E8B1();
}
int sub_C004D4BB()
{
  int v0; 
  int result; 
  int v2; 
  uint8_t i; 

  v0 = 0;
  for ( i = 0; i < 0x10u; ++i )
  {
    result = dword_C003DCDC;
    v2 = dword_C003DCDC + v0 + 41;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v2 ))== 1 )
    {
      sub_C004CB86(i, 1);
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 24579) ))= 2;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 24583) ))= 2;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 24595) ))= 1;
      result = sub_C004EF57(i, 2);
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 24587) ))= result;
    }
    v0 += 24596;
  }
  return result;
}
int sub_C004D51E(uint8_t a1, uint8_t a2)
{
  int result; 
  int v3; 
  int v4; 
  uint8_t *v5; 
  uint8_t i; 

  for ( i = 0; i < 0x10u; ++i )
  {
    result = 24596 * i;
    v3 = result + dword_C003DCDC + 41;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v3 ))== 1 )
    {
      v4 = sub_C004EF96(i, a1 + (a2 << 8));
      if ( v4 == 0xFFFF )
      {
        while ( 1 )
          ;
      }
      v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 24595)));
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 24595) ))== 0 )
        *v5 = 1;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 4 * ((uint8_t)*v5 >> 1) + 24579) ))= v4;
      result = sub_C004EF57(i, v4);
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 24587) ))= result;
    }
  }
  return result;
}
int sub_C004D5A2()
{
  int result; 
  int v1; 
  int v2; 
  int v3; 
  uint8_t v4; 

  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  result = 24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = result + dword_C003DCDC + 41;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v1 ))== 1 )
  {
    v2 = 13 * v4;
    result = v2 + dword_C003DCE0;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + dword_C003DCE0) ))== 1 && ++*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 5) ))>= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 1) )))
    {
      v3 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 9)));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 24595) ))= 1;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 24579) ))= v3;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 24587) ))= sub_C004EF57(v4, v3);
      result = v2 + dword_C003DCE0;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))= 0;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 5) ))= 0;
    }
  }
  return result;
}
uint8_t sub_C004D61B(int a1)
{
  uint8_t result; 
  uint8_t v2; 
  uint8_t *v3; 

  result = BYTE1(a1) & 0x7F | (2 * (BYTE2(a1) & 0xC0));
  v2 = BYTE2(a1) & 0x3F;
  if ( result != 0 )
    v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + 12 * result + v2 - 4)));
  else
    v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + dword_C003DCCC)));
  *v3 = HIBYTE(a1);
  if ( result == 0 && v2 >= 2u && v2 <= 3u )
    return sub_C004B3BB();
  return result;
}
uint8_t *sub_C004D671(int a1, int a2)
{
  uint8_t v2; 
  uint8_t *result; 

  v2 = BYTE1(a1) & 0x7F;
  if ( (a1 & 0x7F00) != 0 )
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 32 * v2 + BYTE2(a1) - 8)));
  else
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((BYTE2(a1) + dword_C003DCBC)));
  *result = HIBYTE(a1);
  if ( v2 == 0 )
  {
    if ( BYTE2(a1) >= 0x11u )
    {
      if ( BYTE2(a1) <= 0x13u )
      {
        sub_C004F096();
      }
      else if ( BYTE2(a1) <= 0x16u )
      {
        sub_C004F12C();
      }
    }
    LOBYTE(a2) = 0;
    do
    {
      result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C004CB66(a2)));
      LOBYTE(a2) = a2 + 1;
    }
    while ( (uint8_t)a2 < 2u );
  }
  return result;
}
int sub_C004D6D8(int a1, int a2)
{
  int v2; 
  int result; 
  int v4; 
  uint8_t v5; 
  char v6; 
  char v7; 
  int v8; 
  int v9; 
  int v10; 
  char v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  char v16; 
  char v17; 

  v2 = BYTE2(a2) + (BYTE1(a2) << 8);
  result = 24596 * BYTE1(a1);
  v4 = result + dword_C003DCDC + 41;
  if ( (a2 & 1) != 0 )
  {
    if ( v2 == 0 )
    {
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v4 ))== 1 )
      {
        sub_C004CB86(BYTE1(a1), 1);
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v4 ))= 0;
      }
      else if ( HIBYTE(a1) == 127 )
      {
        sub_C004D0E1(1);
      }
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24595)));
      v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577)));
      if ( ((uint8_t)(1 << v6) & v5) != 0 )
      {
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24578) ))= v6;
      }
      else
      {
        v7 = v6 ^ 1;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24578) ))= v7;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24595) ))= v5 | (1 << v7);
      }
    }
    v8 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24578) ))+ 24579)));
    v15 = v4 + 1;
    v14 = 24576;
    v13 = v2 + v8;
    v16 = HIBYTE(a1);
    v17 = BYTE1(a1);
    v9 = sub_C004D879_parts(&v13, v14, v15, v16);
    v16 = 0;
    v13 = v9;
    v10 = sub_C004D879_parts(&v13, v14, v15, v16);
    v16 = 0;
    v13 = v10;
    result = sub_C004D879_parts(&v13, v14, v15, v16);
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24587) ))= result;
  }
  else if ( (a2 & 2) != 0 )
  {
    if ( v2 == 0 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v4 ))= 1;
      sub_C004CB86(BYTE1(a1), 1);
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24595) ))= 1;
    }
    if ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24587) ))== 0 && v2 != 0 && (a2 & 0x10000) == 0 )
    {
      v11 = sub_C004E906(SHIBYTE(a1));
      if ( v11 != (char)0x80 )
      {
        if ( v11 != 0 )
        {
          if ( v11 == -16 )
          {
            while ( 1 )
              ;
          }
          v12 = v2 + 2;
        }
        else
        {
          v12 = v2 + 1;
        }
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24587) ))= v12;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24579) ))= 2;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24583) ))= 2;
      }
    }
    v13 = BYTE2(a2) + (BYTE1(a2) << 8);
    v15 = v4 + 1;
    v16 = HIBYTE(a1);
    v17 = BYTE1(a1);
    v14 = 24576;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24591) ))= sub_C004D879_parts(&v13, v14, v15, v16);
    v16 = 0;
    v13 = v2 + 2;
    return sub_C004D879_parts(&v13, v14, v15, v16);
  }
  return result;
}
int sub_C004D879(int a1)
{
  int result; 

  result = (*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 4) ))- 1) & (*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))+ 1);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))+ *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 8)))) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 12)));
  return result;
}
char sub_C004D899(uint32_t *a1)
{
  return *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1[2] + (*a1 & (a1[1] - 1)))));
}
int sub_C004D8AD(uint8_t a1)
{
  int v1; 
  int v2; 
  char *v3; 
  int v4; 
  int v5; 
  int v6; 
  uint8_t *v7; 
  int v8; 
  uint16_t *v9; 
  int v10; 
  uint16_t v11; 
  uint16_t *v12; 
  uint32_t *v13; 
  uint16_t v14; 
  int v15; 
  uint16_t v16; 
  int v17; 
  int v18; 
  uint16_t *v19; 
  uint8_t *v20; 
  int16_t v21; 
  uint16_t v22; 
  int v23; 
  int result; 
  int v25; 
  int v26; 
  uint16_t v27; 
  uint8_t *v28; 
  int v29; 
  uint8_t *v30; 
  uint8_t *v31; 
  uint8_t *v32; 
  int v33; 
  int v34; 
  uint8_t *v35; 
  int v36; 
  uint8_t *v37; 
  uint32_t *v38; 
  uint32_t *v39; 
  uint16_t *v40; 
  uint16_t *v41; 
  uint16_t *i; 
  int v43; 
  int v44; 
  int v45; 
  uint8_t v46; 
  bool v47; 
  uint8_t v48; 
  uint8_t v49; 
  uint8_t v50; 

  v46 = a1 & 1;
  v1 = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v44 = dword_C003DCC0;
  v26 = v1;
  v2 = dword_C003DCC0 + 98;
  v36 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v1 + 30)));
  v3 = sub_C004CC91(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 11))));
  v4 = dword_C00266FC + 110 * a1;
  v5 = 32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18)));
  v6 = (int)&v3[v5 - 8];
  v35 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + v5 - 8)));
  v37 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v6));
  v47 = (*v35 & 0x38) != 0 && (*v35 & 0x40) == 0x40;
  v48 = 0;
  v7 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 17)));
  v43 = v2 - v44;
  v38 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 32)));
  v29 = v1;
  v8 = v35 - v37;
  v32 = v7;
  v41 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 4)));
  while ( 1 )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
    {
      *v41 = 127;
      *v38 = 0;
    }
    else
    {
      *v41 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v41 ))+ v43)));
      *v38 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v38 ))+ v43)));
      v8 = v35 - v37;
    }
    v27 = sub_C004C5F0(
            v36 * (*v7 - v7[v8]) / 0x10000 + v7[v8] + *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v29 + 16) ))+ *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + ++v48 + 74))),
            0,
            127);
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v41 ))+ v43) ))= v27;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v38 ))+ v43) ))= dword_C003E708[v27];
    if ( !v47 )
    {
      *v41 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v41 ))+ v43)));
      *v38 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v38 ))+ v43)));
    }
    ++v41;
    ++v38;
    ++v32;
    ++v29;
    if ( v48 >= 6u )
      break;
    v8 = v35 - v37;
    v7 = v32;
  }
  v49 = 0;
  v9 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 16)));
  v30 = v37 + 24;
  v39 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 56)));
  v10 = v44 - v2;
  v33 = v1;
  for ( i = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 16))); ; v9 = i )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v9 ))+ v10) ))= 127;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v39 ))+ v10) ))= 0;
    }
    else
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v9 ))+ v10) ))= *v9;
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v39 ))+ v10) ))= *v39;
    }
    v11 = sub_C004C5F0(
            v36 * (*v30 - v30[v35 - v37]) / 0x10000
          + v30[v35 - v37]
          + *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v33 + 24)
          ))+ *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + ++v49 + 101))),
            0,
            127);
    v12 = i++;
    *v12 = v11;
    v13 = v39++;
    ++v30;
    ++v33;
    *v13 = dword_C003E708[v11];
    if ( v49 >= 6u )
      break;
    v10 = v44 - v2;
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 80) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 28) ))= 127;
  }
  else
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 28) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 28)));
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 80) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 80)));
  }
  v14 = sub_C004C5F0(
          v36 * (v37[16] - (uint8_t)v35[16]) / 0x10000
        + (uint8_t)v35[16]
        + *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v1 + 22)
        ))+ *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 82))),
          0,
          127);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 28) ))= v14;
  v15 = dword_C003E708[v14];
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 80) ))= v15;
  if ( !v47 )
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 28) ))= v14;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 80) ))= v15;
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))>= 0x7Du )
  {
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 84) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 30) ))= 127;
  }
  else
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 30) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 30)));
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 84) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 84)));
  }
  v16 = sub_C004C5F0(
          v36 * (v37[23] - (uint8_t)v35[23]) / 0x10000
        + (uint8_t)v35[23]
        + *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v1 + 23)
        ))+ *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 81))),
          0,
          127);
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 30) ))= v16;
  v17 = dword_C003E708[v16];
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 84) ))= v17;
  if ( !v47 )
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 30) ))= v16;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 84) ))= v17;
  }
  v34 = v1;
  v18 = 55 * v46;
  v50 = 0;
  v31 = v37 + 3;
  v40 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 88)));
  v19 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 88)));
  v20 = v35 + 4;
  v28 = v35 + 4;
  while ( 1 )
  {
    *v19 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v19 ))+ v43)));
    v45 = (uint16_t)(2 * (*v20 + (*(v20 - 1) << 7)));
    v21 = sub_C004C5F0(
            v36 * ((uint16_t)(2 * ((*v31 << 7) + v20[v37 - v35])) - v45) / 0x10000
          + v45
          + *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266FC + 2 * (++v50 + v18) + 38)
          ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v34))),
            0,
            31916);
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v19 ))+ v43) ))= v21;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))== 125 )
      *v40 = v21;
    v31 += 2;
    v34 += 2;
    v20 = v28 + 2;
    v19 = v40 + 1;
    v28 += 2;
    ++v40;
    if ( v50 >= 4u )
      break;
    v18 = 55 * v46;
  }
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 96) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96)));
  v22 = 2 * ((uint8_t)v35[2] + ((uint8_t)v35[1] << 7));
  v23 = v36 * ((uint16_t)(2 * (v37[2] + (v37[1] << 7))) - v22) / 0x10000;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96) ))= v23 + v22;
  result = sub_C004C5F0(v22 + *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v26 + 12) ))+ v23 + *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 54))), 0, 31916);
  v25 = dword_C003DCD0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96) ))= result;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v25 + 1) ))== 1 )
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v44 + 96) ))= result;
  return result;
}
char sub_C004DDE6(uint8_t a1, char a2, int a3)
{
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  uint8_t v9; 
  int v10; 
  int v11; 
  bool v12; 
  char v13; 
  uint8_t v14; 
  char v15; 
  char v16; 
  int v17; 
  uint8_t v18; 
  char v19; 
  char v20; 
  char v21; 
  int v23; 
  int v24; 
  int v25; 
  uint8_t v26; 
  uint8_t v27; 

  v3 = dword_C003DCBC;
  v24 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)));
  v4 = a3;
  v5 = dword_C003DCC8 + 65 * a1;
  v6 = 32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18)));
  v7 = dword_C003DCBC + v6 - 8;
  v8 = a3 + v6 - 8;
  v23 = v7;
  v25 = v8;
  if ( a2 == 1 )
  {
    v9 = 0;
    while ( 1 )
    {
      v26 = v9 + 1;
      v10 = (uint8_t)(v9 + 1);
      v11 = v9 >> 1;
      v12 = (v9 & 1) == 0;
      v13 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F394[v10] + 109)));
      v14 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + v11 + 12)));
      if ( v12 )
      {
        v15 = v13 + (v14 >> 4) - 64;
        v16 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v25 + v11 + 12) ))>> 4;
      }
      else
      {
        v15 = v13 + (v14 & 0xF) - 64;
        v16 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v25 + v11 + 12) ))& 0xF;
      }
      LOBYTE(v8) = sub_C004C5F0(
                     (int16_t)(v15 + (uint16_t)(v24 * ((char)(v13 + v16 - 64) - v15) / 0x10000)),
                     0,
                     7);
      v9 = v26;
      LOBYTE(v8) = (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v10 + 2) ))& 0xE3) + 4 * v8;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v10 + 2) ))= v8;
      if ( v26 >= 4u )
        break;
      v7 = v23;
    }
  }
  else if ( a2 == 2 )
  {
    v27 = 5;
    while ( 1 )
    {
      v17 = v27;
      v18 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 6)));
      v19 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F394[v27] + 109)));
      if ( ((v27 - 1) & 1) != 0 )
      {
        v20 = v19 + (v18 & 0xF) - 64;
        v21 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 6) ))& 0xF;
      }
      else
      {
        v20 = v19 + (v18 >> 4) - 64;
        v21 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 6) ))>> 4;
      }
      ++v27;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v17 + 2) ))= (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v17 + 2) ))& 0xE3)
                               + 4
                               * sub_C004C5F0(
                                   (int16_t)(v20 + (uint16_t)(v24 * ((char)(v19 + v21 - 64) - v20) / 0x10000)),
                                   0,
                                   7);
      LOBYTE(v8) = v27 - 1;
      if ( (uint8_t)(v27 - 1) >= 6u )
        break;
      v3 = dword_C003DCBC;
      v4 = a3;
    }
  }
  return v8;
}
char sub_C004DFA1(uint8_t a1, char a2, int a3)
{
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  char v11; 
  uint8_t v12; 
  char v13; 
  char v14; 
  int v15; 
  uint8_t v16; 
  char v17; 
  char v18; 
  char v19; 
  int v21; 
  int v22; 
  int v23; 
  uint8_t v24; 
  uint8_t v25; 
  uint8_t v26; 

  v3 = dword_C003DCBC;
  v22 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)));
  v4 = a3;
  v5 = dword_C003DCC8 + 65 * a1;
  v6 = 32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18)));
  v7 = dword_C003DCBC + v6 - 8;
  v8 = a3 + v6 - 8;
  v21 = v7;
  v23 = v8;
  if ( a2 == 1 )
  {
    v25 = 0;
    while ( 1 )
    {
      v9 = (uint8_t)(v25 + 1);
      v24 = v25 + 1;
      v10 = v25 >> 1;
      v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)byte_C003F3A4[v9] + 24) + 7)));
      v12 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + v10 + 14)));
      if ( (v25 & 1) != 0 )
      {
        v13 = v11 + (v12 & 0xF) - 64;
        v14 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v23 + v10 + 14) ))& 0xF;
      }
      else
      {
        v13 = v11 + (v12 >> 4) - 64;
        v14 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v23 + v10 + 14) ))>> 4;
      }
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v9 + 38) ))= (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v9 + 38) ))& 0xE3)
                               + 4
                               * sub_C004C5F0(
                                   (int16_t)(v13 + (uint16_t)(v22 * ((char)(v11 + v14 - 64) - v13) / 0x10000)),
                                   0,
                                   7);
      LOBYTE(v8) = ++v25;
      if ( v24 >= 4u )
        break;
      v7 = v21;
    }
  }
  else if ( a2 == 2 )
  {
    v26 = 5;
    while ( 1 )
    {
      v15 = v26;
      v16 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 8)));
      v17 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)byte_C003F3A4[v26] + 24) + 7)));
      if ( ((v26 - 1) & 1) != 0 )
      {
        v18 = v17 + (v16 & 0xF) - 64;
        v19 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 8) ))& 0xF;
      }
      else
      {
        v18 = v17 + (v16 >> 4) - 64;
        v19 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 8) ))>> 4;
      }
      ++v26;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v15 + 38) ))= (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + v15 + 38) ))& 0xE3)
                                + 4
                                * sub_C004C5F0(
                                    (int16_t)(v18 + (uint16_t)(v22 * ((char)(v17 + v19 - 64) - v18) / 0x10000)),
                                    0,
                                    7);
      LOBYTE(v8) = v26 - 1;
      if ( (uint8_t)(v26 - 1) >= 6u )
        break;
      v3 = dword_C003DCBC;
      v4 = a3;
    }
  }
  return v8;
}
char sub_C004E168(uint8_t a1, int a2)
{
  char v2; 
  int v3; 
  int v4; 
  char v5; 
  char result; 

  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39C + 109)));
  v3 = 32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18)));
  v4 = dword_C003DCC8 + 65 * a1;
  v5 = v2 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + v3 + 3) ))- 64;
  result = (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 10) ))& 0xE3)
         + 4
         * sub_C004C5F0(
             (int16_t)(v5
                     + (uint16_t)(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)
                                        ))* ((char)(v2 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + v3 + 3) ))- 64) - v5)
                                        / 0x10000)),
             0,
             7);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 10) ))= result;
  return result;
}
char sub_C004E207(uint8_t a1, char a2, int a3)
{
  int v3; 
  char result; 
  char v5; 

  v3 = dword_C003DCC8 + 65 * a1;
  result = dword_C00266EC + 18 * byte_C003F39B + 96;
  if ( a2 == 2 )
  {
    v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39B + 109)));
    result = (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 9) ))& 0xE3)
           + 4
           * sub_C004C5F0(
               (int16_t)((char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 7) ))- 64)
                       + (uint16_t)(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)
                                          ))* ((char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + 7) ))- 64)
                                           - (char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 7) ))- 64))
                                          / 0x10000)),
               0,
               7);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 9) ))= result;
  }
  return result;
}
char sub_C004E2A5(uint8_t a1, char a2, int a3)
{
  int v3; 
  uint8_t v4; 
  uint8_t *v5; 
  bool v6; 
  int v7; 
  char v8; 
  uint8_t v9; 
  char v10; 
  char v11; 
  char v12; 
  int v14; 
  char v15; 

  v14 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)));
  v3 = dword_C003DCC8 + 65 * a1;
  if ( a2 == 2 )
  {
    v4 = 0;
    v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 30)));
    do
    {
      v15 = v4 + 1;
      v6 = (v4 & 1) == 0;
      v7 = v4 >> 1;
      v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F394[(uint8_t)(v4 + 1)] + 110)));
      v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + v7 + 10)));
      if ( v6 )
      {
        v10 = v8 + (v9 >> 4) - 64;
        v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + v7 + 10) ))>> 4;
      }
      else
      {
        v10 = v8 + (v9 & 0xF) - 64;
        v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + v7 + 10) ))& 0xF;
      }
      v12 = sub_C004C5F0((int16_t)(v10 + (uint16_t)(v14 * ((char)(v8 + v11 - 64) - v10) / 0x10000)), 0, 3);
      LOBYTE(v3) = sub_C00440FC(a1, 1, v15);
      v4 = v15;
      *v5++ = v3 + (v12 << 6);
    }
    while ( (uint8_t)v15 < 6u );
  }
  return v3;
}
char sub_C004E39D(uint8_t a1, char a2, int a3)
{
  int v3; 
  int v4; 
  uint8_t v5; 
  int v6; 
  int v7; 
  char v8; 
  uint8_t v9; 
  char v10; 
  char v11; 
  char v12; 
  int v14; 
  char v15; 

  v3 = dword_C003DCC8 + 65 * a1;
  v4 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)));
  v14 = v4;
  if ( a2 == 2 )
  {
    v5 = 0;
    do
    {
      v15 = v5 + 1;
      v6 = (uint8_t)(v5 + 1);
      v7 = v5 >> 1;
      v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)byte_C003F3A4[v6] + 24) + 8)));
      v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + v7 + 14)));
      if ( (v5 & 1) != 0 )
      {
        v10 = v8 + (v9 & 0xF) - 64;
        v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + v7 + 14) ))& 0xF;
      }
      else
      {
        v10 = v8 + (v9 >> 4) - 64;
        v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + v7 + 14) ))>> 4;
      }
      v12 = sub_C004C5F0((int16_t)(v10 + (uint16_t)(v14 * ((char)(v8 + v11 - 64) - v10) / 0x10000)), 0, 3);
      LOBYTE(v4) = sub_C00440FC(a1, 2, v15);
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + v6 + 56) ))= v4 + (v12 << 6);
      v5 = v15;
    }
    while ( (uint8_t)v15 < 6u );
  }
  return v4;
}
char sub_C004E497(uint8_t a1, char a2, int a3)
{
  int v3; 
  char result; 
  char v5; 
  char v6; 

  v3 = dword_C003DCC8 + 65 * a1;
  result = dword_C00266EC + 18 * byte_C003F39C + 96;
  if ( a2 == 2 )
  {
    v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39C + 110)));
    v6 = sub_C004C5F0(
           (int16_t)((char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 9) ))- 64)
                   + (uint16_t)(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)
                                      ))* ((char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + 9) ))- 64)
                                       - (char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 9) ))- 64))
                                      / 0x10000)),
           0,
           3);
    result = sub_C00440FC(a1, 1, 8);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 37) ))= result + (v6 << 6);
  }
  return result;
}
char sub_C004E542(uint8_t a1, char a2, int a3)
{
  int v3; 
  char result; 
  char v5; 
  char v6; 

  v3 = dword_C003DCC8 + 65 * a1;
  result = dword_C00266EC + 18 * byte_C003F39B + 96;
  if ( a2 == 2 )
  {
    v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)byte_C003F39B + 110)));
    v6 = sub_C004C5F0(
           (int16_t)((char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 13) ))- 64)
                   + (uint16_t)(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)
                                      ))* ((char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + 13) ))- 64)
                                       - (char)(v5 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 13) ))- 64))
                                      / 0x10000)),
           0,
           3);
    result = sub_C00440FC(a1, 1, 7);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 36) ))= result + (v6 << 6);
  }
  return result;
}
char sub_C004E5ED(uint8_t a1, char a2, int a3)
{
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int16_t v7; 
  uint16_t v8; 
  int16_t v9; 
  int v10; 
  char result; 
  int v12; 
  int v13; 
  uint8_t v14; 
  int v15; 

  v3 = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v12 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v3 + 30)));
  v4 = dword_C003DCC8 + 65 * a1;
  v5 = dword_C00266FC + 110 * a1;
  if ( a2 != 2 )
  {
    while ( 1 )
      ;
  }
  v14 = 5;
  v15 = v3 + 8;
  do
  {
    v6 = 2 * (uint8_t)(v14 - 5);
    v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + dword_C003DCBC + 1)));
    v13 = (uint16_t)(2 * (v7 + (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + dword_C003DCBC) ))<< 7)));
    v8 = sub_C004C5F0(
           *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD4 + v15)
         ))+ v12 * ((uint16_t)(2 * (v7 + (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a3 + v6) ))<< 7))) - v13) / 0x10000
         + v13
         + *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 2 * v14 + 38)
         ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 2 * v14 + 20))),
           0,
           31916);
    v9 = sub_C004B8C1(v8);
    v10 = v4 + v14;
    v15 += 2;
    ++v14;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 2) ))^= (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 2) ))^ HIBYTE(v9)) & 3;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 11) ))= v9;
    result = v14 - 1;
  }
  while ( (uint8_t)(v14 - 1) < 6u );
  return result;
}
unsigned int sub_C004E6F9(uint8_t a1, int a2)
{
  int v2; 
  int16_t v3; 
  int v4; 
  uint16_t v5; 
  unsigned int result; 
  char v7; 
  int v8; 

  v2 = a1;
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 5)));
  v8 = (uint16_t)(2 * (v3 + (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 4) ))<< 7)));
  v4 = dword_C003DCC8 + 65 * v2;
  v5 = sub_C004C5F0(
         *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30)
       ))* ((uint16_t)(2 * (v3 + (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 4) ))<< 7))) - v8)
       / 0x10000
       + v8
       + *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((110 * v2 + dword_C00266FC + 34)
       ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 14))),
         0,
         31916);
  result = sub_C004B8C1(v5);
  v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 9)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 18) ))= result;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 9) ))= v7 ^ (v7 ^ BYTE1(result)) & 3;
  return result;
}
int sub_C004E7AC(char a1, uint8_t a2, uint8_t *a3, uint8_t *a4, uint8_t *a5, uint8_t *a6)
{
  uint8_t v6; 
  int *v7; 
  int16_t v8; 
  int v9; 
  uint8_t *v10; 
  char v11; 
  uint8_t *v12; 
  uint8_t v14; 
  int v15; 
  uint8_t v16; 
  uint8_t v17; 

  v15 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 34)));
  v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 12)));
  if ( v6 >= 8u )
    v7 = dword_C0035804;
  else
    v7 = &dword_C003273C[446 * v6];
  v8 = 0;
  while ( 1 )
  {
    v9 = 12 * v8;
    v10 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + v9 + 8)));
    v11 = a1 & *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCCC + v9 + 9)));
    v12 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(&v7[v9 / 4u + 2]));
    if ( v11 == *v10 && (a2 & v10[3]) == v10[2] )
      break;
    if ( ++v8 >= 148 )
      return 0;
  }
  v17 = v10[5];
  v14 = v10[6];
  v16 = v10[10];
  *a3 = v10[4] + v15 * (v12[4] - (uint8_t)v10[4]) / 0x10000;
  *a4 = v17 + v15 * (v12[5] - v17) / 0x10000;
  *a5 = v14 + v15 * (v12[6] - v14) / 0x10000;
  *a6 = v16 + v15 * (v12[10] - v16) / 0x10000;
  return 1;
}
int sub_C004E8B1()
{
  int v0; 
  int v1; 
  int result; 

  v0 = dword_C00266EC;
  v1 = 38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4;
  if ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 30) ))== 0 || *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 9) ))== *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 11) )))
  {
    result = dword_C003DCDC;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 15) ))= 0;
  }
  else
  {
    result = dword_C003DCDC;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 15) ))= 1;
  }
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 16) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 34) ))!= 0 && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 10) ))!= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 12)));
  return result;
}
char sub_C004E906(uint8_t a1)
{
  char result; 

  result = a1;
  if ( a1 != 0 )
  {
    if ( a1 > 0x7Du )
    {
      if ( a1 != 127 )
        return a1 != 126 ? -16 : 126;
    }
    else
    {
      return 0x80;
    }
  }
  return result;
}
uint8_t *sub_C004E92F()
{
  int v0; 
  uint8_t v1; 
  int v2; 
  char v3; 
  int v4; 
  uint8_t *result; 
  char v6; 
  char v7; 
  uint8_t v8; 
  uint8_t v9; 

  v0 = dword_C003DCBC;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v2 = dword_C003DCDC;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 28) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 20)));
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((32 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 18) ))+ v0 - 8)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 20) ))= v3;
  if ( *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 11) ))!= 0 )
  {
    v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 37)));
    v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 38)));
    v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 39)));
    v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 40)));
  }
  else if ( (uint8_t)sub_C004BA28(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 28))), v3, &v8, &v9, &v7, &v6) == 0 )
  {
    v8 = 0;
    v7 = 0;
    v6 = 0;
    v9 = 3;
  }
  v4 = dword_C003E120[(char)sub_C004C5F0(
                              (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 345 * v1 + 332)
                                   ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 345 * v1 + 333)
                                   ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 15)
                                   ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((v1 << 7) + dword_C00266E8 + 4018)
                                   ))+ 0x80),
                              -64,
                              63)];
  v9 = (v9 << 16) / v4;
  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 21) ))= (v8 << 16) / v4;
  result[22] = v9;
  result[23] = v7;
  result[24] = v6;
  return result;
}
char sub_C004EA35()
{
  int v0; 
  uint8_t *v1; 
  int v2; 
  int v3; 
  int v4; 
  char v5; 
  int v6; 
  uint8_t v7; 
  int v8; 
  char v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  char v15; 
  int v16; 
  int v17; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  uint8_t v24; 
  char v25; 
  char v26; 
  uint8_t v27; 
  uint8_t v28; 

  v0 = 24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 2)));
  v2 = v0 + dword_C003DCDC + 41;
  v3 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11)));
  v4 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + dword_C003DCDC + 24618) ))+ 24579)));
  v20 = 24576;
  v19 = v4 + v3 + 2;
  v22 = v0 + dword_C003DCDC + 42;
  v21 = v22;
  LOBYTE(v23) = sub_C004D899_parts(v19, v20, v21);
  v5 = sub_C004E906(v23);
  if ( v5 == (char)0x80 || v5 > 125 )
  {
    v6 = dword_C003DCDC;
    v7 = v23;
    v8 = dword_C003DCBC;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 34) ))= v23;
    v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((32 * v7 + v8 - 8)));
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 36) ))= v9;
    if ( (uint8_t)sub_C004BA28(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 20))), v9, &v28, &v27, &v26, &v25) != 0 )
      goto LABEL_7;
    v28 = 0;
    v27 = 3;
  }
  else
  {
    v28 = 0;
    v27 = 0;
  }
  v26 = 0;
  v25 = 0;
LABEL_7:
  v10 = dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7);
  
  
  v23 = dword_C00266EC;
  v11 = dword_C003E120[(char)sub_C004C5F0(
                               (char)(v1[330] + v1[331] + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 15) ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 50) ))+ 0x80),
                               -64,
                               63)];
  v28 = (v28 << 16) / v11;
  v27 = (v27 << 16) / v11;
  v12 = dword_C003DCDC;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 37) ))= v28;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 38) ))= v27;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 39) ))= v26;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 40) ))= v25;
  
  v13 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 11)));
  v14 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 24577) ))+ 24579)));
  v20 = 24576;
  v19 = v14 + v13 + 1;
  v21 = v22;
  v24 = sub_C004D899_parts(v19, v20, v21);
  if ( v24 != 0 )
  {
    v15 = sub_C004C5F0((char)(v1[328] + v1[329] + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v23 + 16) ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v10 + 51) ))+ 0x80), -64, 63);
    v16 = dword_C003DCDC;
    if ( *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11) ))!= 0 )
      LOBYTE(v17) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 21) ))+ (v24 << 16) / dword_C003DF20[v15];
    else
      v17 = (v24 << 16) / dword_C003DF20[v15];
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 19) ))= v17;
    if ( (uint8_t)v17 == 0 )
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v16 + 19) ))= 1;
  }
  else
  {
    LOBYTE(v17) = dword_C003DCDC;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 19) ))= 0;
  }
  return v17;
}
char sub_C004EC30()
{
  int v0; 
  int v1; 
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int v5; 
  uint8_t v6; 
  char v7; 
  int v8; 
  float v10; 
  float v11; 
  uint32_t v12[4]; 
  int v13; 
  int v14; 
  char v15; 

  v0 = 24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCDC + 41;
  v15 = sub_C004C5F0(
          (int16_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 19) ))- *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 21)))),
          0,
          127);
  v1 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11)));
  v2 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 24577) ))+ 24579)));
  v12[1] = 24576;
  v12[2] = v0 + 1;
  v12[0] = v2 + v1 + 1;
  LOBYTE(v3) = sub_C004D899(v12);
  if ( (uint8_t)v3 != 0 )
  {
    v4 = v15;
    v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 22)));
    if ( (int16_t)(v3 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 37)))) > v15 )
    {
      sub_C0044573(1);
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 22) ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 37)));
      v13 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 22)));
      v14 = 1000 * v15 / v5;
      *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&v14 ))= (double)v14 * flt_C0000140;
      v10 = (double)v13 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&v14 ))- dbl_C0000148;
      v6 = sub_C00445E1(v10);
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 22) ))= v6;
      v7 = sub_C004C5F0((int16_t)(v4 - v6), 0, 127);
      v8 = dword_C003DCDC;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 37) ))= v7;
      v13 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 38)));
      v11 = (double)v13 * *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&v14 ))- dbl_C0000148;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 38) ))= sub_C00445E1(v11);
      LOBYTE(v3) = sub_C0044573(0);
    }
  }
  
  return v3;
}
char sub_C004ED77()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  char v5; 
  uint8_t *v6; 
  uint32_t v8[4]; 

  v0 = 24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + dword_C003DCDC + 24618)));
  v2 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11)));
  v3 = v0 + dword_C003DCDC + 41;
  v4 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 4 * v1 + 24579)));
  v8[1] = 24576;
  v8[0] = v2 + v4;
  v8[2] = v3 + 1;
  v5 = sub_C004D899(v8);
  v6 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 26) ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18)));
  if ( v5 > 125 )
    v6[18] = 125;
  else
    v6[18] = v5;
  
  if ( v5 != 0 )
  {
    if ( (uint8_t)v5 > 0x7Du )
    {
      v6[27] = v6[19];
      v6[19] = 0;
      if ( v5 == 126 )
      {
        v6[20] = 0;
        return 126;
      }
      else
      {
        return -16;
      }
    }
    else
    {
      v6[27] = v6[19];
      sub_C004E92F();
      sub_C004EA35();
      sub_C004EC30();
      return 0x80;
    }
  }
  else
  {
    v6[27] = v6[19];
    v6[19] = 0;
    return 0;
  }
}
char sub_C004EE28()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  char v8; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  char v15; 

  v15 = 0;
  HIWORD(v0) = HIWORD(dword_C003DCDC);
  v1 = 24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCDC + 41;
  LOWORD(v0) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11)));
  v2 = (uint16_t)v0;
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCDC + 24618)));
  v14 = v0;
  v4 = v1 + 1;
  v5 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4 * v3 + 24579)));
  v12 = v1 + 1;
  v11 = 24576;
  v10 = v2 + v5;
  LOBYTE(v13) = sub_C004D899_parts(v10, v11, v12);
  while ( sub_C004E906(v13) == (char)0x80 )
  {
    v6 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 24577) ))+ 24579)));
    v12 = v1 + 1;
    v11 = 24576;
    v10 = v6 + (uint16_t)v14 + 1;
    if ( sub_C004D899_parts(v10, v11, v12) == 0 )
    {
      v14 += 2;
      v15 = 1;
      break;
    }
    v14 += 2;
  }
  v7 = (uint16_t)v14 + *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 24577) ))+ 24579)));
  v12 = v4;
  v11 = 24576;
  v10 = v7;
  LOBYTE(v13) = sub_C004D899_parts(v10, v11, v12);
  v8 = sub_C004E906(v13);
  v15 = v8;
  if ( v8 == (char)0x80 )
  {
    v15 = -127;
  }
  else if ( v8 != 0 )
  {
    if ( v8 == 126 )
    {
      v12 = v4;
      v11 = 24576;
      v10 = v7 + 1;
      LOBYTE(v13) = sub_C004D899_parts(v10, v11, v12);
      if ( sub_C004E906(v13) == 127 )
        v15 = -1;
    }
  }
  else
  {
    v15 = -126;
  }
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 3) ))= v14;
  return v15;
}
int sub_C004EF57(uint8_t a1, int a2)
{
  int v3; 
  char v4; 

  v3 = 24596 * a1 + dword_C003DCDC + 41;
  while ( 1 )
  {
    v4 = sub_C004E906(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + v3 + 1))));
    if ( v4 != (char)0x80 )
    {
      if ( v4 == 0 )
        return a2 + 1;
      if ( v4 != -16 )
        break;
    }
    a2 += 2;
  }
  return ++a2 + 1;
}
int sub_C004EF96(uint8_t a1, uint16_t a2)
{
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int v5; 
  unsigned int v6; 
  unsigned int v7; 
  int result; 
  uint16_t v9; 
  unsigned int v10; 
  int v11; 
  int v12; 
  unsigned int v13; 
  unsigned int v14; 
  uint16_t v15; 
  uint16_t v16; 

  v2 = 24596 * a1;
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + dword_C003DCDC + 43)));
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + dword_C003DCDC + 42)));
  v5 = v2 + dword_C003DCDC + 41;
  v6 = 0;
  v7 = 0;
  v13 = 0;
  v16 = 0;
  v15 = 0;
  if ( (uint16_t)(v4 + (v3 << 8)) >= a2 )
    return 2;
  if ( *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 24591) ))!= 0 )
  {
    while ( 1 )
    {
      v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + v5 + 1) ))+ (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + v5 + 2) ))<< 8);
      if ( v9 == a2 )
        return v6 + 2;
      if ( v9 > a2 && v15 <= a2 )
      {
        v11 = 6 * v9 - 6 * a2 - 5;
        v12 = 13 * a1 + dword_C003DCE0;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 1) ))= v11;
        if ( v11 != 0 && a1 == *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 )))
        {
          *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 9) ))= v6 + 2;
          v6 = v13;
          *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v12 ))= 1;
        }
        return v6 + 2;
      }
      v10 = v13;
      v13 = v6;
      v14 = v10;
      v16 = v15;
      v15 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + v5 + 1) ))+ (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + v5 + 2) ))<< 8);
      v6 = sub_C004EF57(a1, v6 + 2);
      if ( v6 >= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 24591) )))
      {
        v7 = v14;
        goto LABEL_9;
      }
    }
  }
  else
  {
LABEL_9:
    result = v7 + 2;
    if ( v16 >= a2 )
      return 0xFFFF;
  }
  return result;
}
char sub_C004F096()
{
  uint8_t v0; 
  uint8_t *v1; 
  int v2; 
  int v3; 
  int v4; 
  char v5; 
  char result; 
  int v7; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C004CC91(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 11))))));
  v2 = dword_C003DCBC;
  v7 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * v0 + dword_C003DCD4 + 30)));
  v3 = dword_C003DCE4;
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 18)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCE4 ))= *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 17)
                           ))+ v7 * (v1[17] - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCBC + 17)))) / 0x10000;
  v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 18) ))+ v7 * (v1[18] - v4) / 0x10000;
  LOBYTE(v2) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 19)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 1) ))= v5;
  result = v2 + v7 * (v1[19] - (uint8_t)v2) / 0x10000;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2) ))= result;
  return result;
}
char sub_C004F12C()
{
  char *v0; 
  int v1; 
  char v2; 
  char result; 

  v0 = sub_C004CC91(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 11))));
  if ( *(int *)(uintptr_t)sg_host_ptr((uintptr_t)((38 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C003DCD4 + 30) ))< 0x8000 )
    v0 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCBC));
  v1 = dword_C003DCE4;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCE4 + 3) ))= v0[20];
  v2 = v0[21];
  result = v0[22];
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 4) ))= v2;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 5) ))= result;
  return result;
}
int sub_C004F175(uint8_t a1, char a2)
{
  uint8_t *v2; 
  char v3; 
  uint16_t v4; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC8 + 65 * a1)));
  v3 = v2[1] | sub_C0043C82(a1);
  if ( a2 == 1 )
    v3 |= 0x20u;
  HIBYTE(v4) = v3;
  LOBYTE(v4) = *v2;
  return sub_C004435A(a1, v4);
}
uint8_t sub_C004F1AE(uint8_t a1, char a2)
{
  uint8_t *v3; 
  uint8_t *v4; 
  uint8_t *v5; 
  uint16_t v6; 
  uint8_t *v7; 
  uint16_t v8; 
  uint16_t v9; 
  uint8_t result; 
  uint16_t v11; 
  char v12; 
  char v13; 
  uint8_t v14; 
  uint8_t v15; 
  uint8_t v16; 
  uint8_t v17; 
  uint8_t v18; 
  uint8_t v19; 
  uint8_t v20; 
  uint8_t v21; 
  uint8_t v22; 

  
  v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCC8 + 65 * a1)));
  v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7))));
  switch ( a2 )
  {
    case 0:
      v12 = 0;
      v19 = v4[125];
      v14 = 1;
      do
      {
        if ( ((1 << v12) & v19) != 0 )
          sub_C0044173(a1, 1, v14, 63);
        else
          sub_C0044173(a1, 1, v14, (v3[v14 + 20] >> 1) & 0x3F);
        ++v14;
        ++v12;
      }
      while ( (uint8_t)(v14 - 1) < 6u );
      v13 = 0;
      v15 = 1;
      do
      {
        if ( ((1 << v13) & (uint8_t)v4[127]) != 0 )
          sub_C0044173(a1, 2, v15, 63);
        else
          sub_C0044173(a1, 2, v15, (v3[v15 + 47] >> 1) & 0x3F);
        ++v15;
        ++v13;
      }
      while ( (uint8_t)(v15 - 1) < 6u );
      v16 = 1;
      do
      {
        v5 = &v3[v16];
        HIBYTE(v6) = v5[2];
        LOBYTE(v6) = v5[11];
        sub_C00443B5(a1, 1, v16++, v6);
      }
      while ( (uint8_t)(v16 - 1) < 4u );
      v17 = 5;
      do
      {
        v7 = &v3[v17];
        HIBYTE(v8) = v7[2];
        LOBYTE(v8) = v7[11];
        sub_C00443B5(a1, 1, v17++, v8);
      }
      while ( (uint8_t)(v17 - 1) < 6u );
      v18 = 1;
      do
      {
        sub_C0043F7D(a1, 2, v18, v3[v18 + 38]);
        ++v18;
      }
      while ( (uint8_t)(v18 - 1) < 4u );
      if ( (v4[126] & 1) != 0 )
        sub_C0044173(a1, 1, 8, 63);
      else
        sub_C0044173(a1, 1, 8, (v3[28] >> 1) & 0x3F);
      HIBYTE(v9) = v3[10];
      LOBYTE(v9) = v3[19];
      sub_C00443B5(a1, 1, 8, v9);
      if ( (v19 & 0x40) != 0 )
        return sub_C0044173(a1, 1, 7, 63);
      else
        return sub_C0044173(a1, 1, 7, (v3[27] >> 1) & 0x3F);
    case 1:
      v22 = 5;
      do
      {
        sub_C0043F7D(a1, 2, v22, v3[v22 + 38]);
        result = v22++;
      }
      while ( (uint8_t)(v22 - 1) < 6u );
      break;
    case 2:
      HIBYTE(v11) = v3[9];
      LOBYTE(v11) = v3[18];
      sub_C00443B5(a1, 1, 7, v11);
      v20 = 1;
      do
      {
        sub_C00442BB(a1, 1, v20, v3[v20 + 29]);
        ++v20;
      }
      while ( (uint8_t)(v20 - 1) < 6u );
      v21 = 1;
      do
      {
        sub_C00442BB(a1, 2, v21, v3[v21 + 29]);
        ++v21;
      }
      while ( (uint8_t)(v21 - 1) < 6u );
      sub_C00442BB(a1, 1, 8, v3[37]);
      return sub_C00442BB(a1, 1, 7, v3[36]);
    default:
      while ( 1 )
        ;
  }
  return result;
}
void nullsub_20()
{
  ;
}
void sub_C004F42F()
{
  sub_C004462E();
}
char sub_C004F579(uint8_t *a1, int a2)
{
  char v2; 
  uint8_t v3; 
  char v4; 
  uint8_t v5; 
  uint8_t v6; 

  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 17)));
  if ( v2 >= 0 )
  {
    v3 = a1[2];
    if ( v3 == 0 )
    {
      v4 = byte_C0022A00[*a1];
      return v4 + 1;
    }
    if ( v3 != 1 )
      return (char)a1;
    v5 = a1[1];
    if ( v5 == 0 )
    {
      v4 = byte_C0022A20[*a1];
      return v4 + 1;
    }
    if ( v5 == 16 )
    {
      v4 = byte_C0022A60[*a1];
      return v4 + 1;
    }
LABEL_14:
    sub_C004F902();
    return (char)a1;
  }
  if ( v2 == -108 )
  {
    v6 = a1[1];
    if ( v6 == 0 )
    {
      v4 = byte_C00229A8[*a1];
      return v4 + 1;
    }
    if ( v6 == 16 )
    {
      v4 = byte_C00229B8[*a1];
      return v4 + 1;
    }
    goto LABEL_14;
  }
  if ( v2 == -106 )
  {
    v4 = byte_C00229F8[word_C003F364 & 0xF];
    return v4 + 1;
  }
  return 1;
}
int sub_C004F60F(int a1, int a2)
{
  return sub_C004F6DD(a1, (uint8_t *)sg_host_ptr((uint32_t)a2));
}
uint8_t *sub_C004F621(uint8_t *a1)
{
  uint8_t *result; 

  result = a1;
  if ( a1[1] == 90 && a1[2] == 0 )
    a1[118] = 1;
  return result;
}
char sub_C004F6DD(int a1, uint8_t *a2)
{
  uint8_t *v2; 
  char result; 
  char v4; 
  int v5; 
  int v6; 

  v2 = a2;
  if ( a2[18] == 4 )
  {
    v6 = (int)a2;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 2) ))= (uint8_t)a2[1];
    v4 = v2[2];
    v2[18] = 5;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1) ))= v4;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1 ))= v2[3];
    v2[15] = 1;
    result = sub_C004F579((uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), v6);
    v2[16] = result;
    if ( result == 1 )
      return sub_C004F43B((char *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a2)), (int)v2);
  }
  else if ( a2[18] == 5 )
  {
    v5 = (int)a2;
    HIBYTE(a2) = a2[1];
    BYTE2(a2) = v2[2];
    BYTE1(a2) = v2[3];
    LOBYTE(a2) = v2[4];
    result = sub_C004F43B((char *)(uintptr_t)sg_host_ptr((uintptr_t)(a1)), (char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a2)), v5);
    v2[15] = 1;
  }
  else
  {
    result = a2[18] - 13;
    if ( a2[18] == 13 )
    {
      result = a2[1];
      a2[18] = 4;
      HIBYTE(word_C003F364) = result;
      v2[15] = 1;
      v2[16] = 4;
    }
    else
    {
      a2[18] = 1;
    }
  }
  return result;
}
int sub_C004F902()
{
  int result; 

  sub_C004CBCA(5u, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)));
  sub_C0050EC3(60, 127);
  result = dword_C003F36C;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F36C + 16) ))= -1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 17) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 18) ))= 0;
  return result;
}
int sub_C004FA29(char a1, int a2)
{
  int v3; 

  LOBYTE(v3) = a1;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&v3 ))+ 1) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(a2));
  HIBYTE(v3) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 2)));
  return sub_C004FB92(v3, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a2 + 3))));
}
uint16_t *sub_C004FB81()
{
  return sub_C0048474((uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003F36C)));
}
int sub_C004FB92(char a1, ...)
{
  return sub_C004FC44(a1);
}
int sub_C004FBA4(uint8_t *a1, uint8_t a2, char a3)
{
  int v4; 

  LOBYTE(v4) = a1[2];
  BYTE1(v4) = a1[1];
  BYTE2(v4) = *a1;
  HIBYTE(v4) = a3;
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(v4) | ((uint64_t)(uint32_t)(a2 | 0x1000000) << 32))); return 0;
}
int sub_C004FBE4()
{
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(8257536) | ((uint64_t)(uint32_t)(16) << 32))); return 0;
}
int sub_C004FC14()
{
  sub_C0051476((int64_t)((uint64_t)(uint32_t)(8323072) | ((uint64_t)(uint32_t)(16) << 32))); return 0;
}
int sub_C004FC44(uint8_t a1)
{
  int result; 

  if ( a1 < 0x80u )
  {
    if ( a1 == 3 )
      return sub_C004FC6A(&a1);
    if ( a1 == 5 )
      return sub_C004FC6A(&a1);
    result = a1 - 7;
    if ( a1 == 7 )
      return sub_C004FC6A(&a1);
  }
  return result;
}
char sub_C004FC6A(char *a1)
{
  char result; 

  result = sub_C004FDAF(32);
  if ( result == 1 )
  {
    result = *a1;
    if ( *a1 != 0 && result == 3 )
    {
      sub_C004FD54(240);
      sub_C004FCD6(67);
      sub_C004FCFC(48);
      sub_C004FCD6(76);
      sub_C004FCD6(a1[1]);
      sub_C004FCD6(a1[2]);
      sub_C004FCD6(a1[3]);
      sub_C004FCD6(247); return 0;
    }
  }
  return result;
}
void sub_C004FCD6(char a1)
{
  uint8_t *v1; 

  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 256)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 256)))) ))= a1;
  ++*v1;
  sub_C004F42F();
}
void sub_C004FCFC(char a1)
{
  uint8_t *v1; 

  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 256)));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C ))== 127 )
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 256)))) ))= a1;
  else
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 256)))) ))= a1 | *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
  ++*v1;
  *v1 = *v1;
  sub_C004F42F();
}
void sub_C004FD54(char a1)
{
  if ( a1 >= 0 )
  {
    sub_C004FCD6(a1);
  }
  else if ( (uint8_t)a1 >= 0xF0u )
  {
    sub_C004FCD6(a1);
    if ( a1 != -8 && a1 != -2 )
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 258) ))= 0;
  }
  else if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 258) ))!= a1 )
  {
    sub_C004FCD6(a1);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 258) ))= a1;
  }
}
bool sub_C004FDAF(uint8_t a1)
{
  return (a1 & *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F370 + 259)))) != 0;
}
int sub_C004FE20(uint8_t a1, char a2, int a3)
{
  int result; 
  int v4; 
  uint8_t *v5; 
  int v6; 

  result = dword_C00266F0;
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * v4 + dword_C00266E8)));
  if ( v5[4] == a1 && v5[44] == 1 )
  {
    if ( v5[82] == a2 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1 + 1) ))|= 8u;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v4 + result + 343) ))= a3;
      sub_C0050732(a3);
      sub_C005078C(a3);
      sub_C005086A(a3);
      sub_C0050927(a3);
      result = dword_C00266F0;
    }
    if ( v5[89] == a2 )
    {
      v6 = dword_C003F374 + 19 * a1;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v4 + result + 344) ))= a3;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 1) ))|= 4u;
      sub_C00507CE(a3);
      sub_C0050828(a3);
      sub_C00508A8(a3);
      return sub_C0050965(a3);
    }
  }
  return result;
}
int sub_C004FEE8(char a1, char a2)
{
  int result; 
  int v3; 
  int v4; 
  char v5; 

  v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  result = 345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v3 = dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7);
  v4 = result + dword_C00266F0 + 2;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 105) ))== a1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266F0 + 345) ))= a2;
    result = sub_C004FF53(v5, 0, a2);
  }
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 114) ))== a1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 344) ))= a2;
    return sub_C004FF53(v5, 1, a2);
  }
  return result;
}
int sub_C004FF53(uint8_t a1, char a2, char a3)
{
  int v3; 
  uint8_t *v4; 
  uint8_t *v5; 
  int result; 
  uint8_t v7; 
  int16_t v8; 
  bool v9; 
  uint8_t v10; 
  int16_t *v11; 
  int16_t v12; 
  int v13; 
  uint8_t v14; 
  int16_t v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int16_t v21; 
  int v22; 
  uint8_t *v23; 
  uint8_t *v24; 
  int v25; 
  uint8_t v26; 
  int16_t v27; 
  int16_t v28; 
  int16_t v29; 
  int16_t v30; 
  int16_t v31; 
  int v32; 
  int v33; 
  int v34; 
  int v35; 
  int v36; 
  int v37; 
  int v38; 
  int v39; 
  uint32_t *v40; 
  uint8_t v41[32]; 
  int i; 
  char *v43; 
  char *v44; 
  char *v45; 
  int v46; 
  char *v47; 
  int v48; 
  int16_t *v49; 
  int v50; 
  int v51; 
  int v52; 
  int v53; 
  uint8_t *v54; 
  uint8_t v55; 
  uint8_t *v56; 

  memset(v41, 0, 29);
  v3 = dword_C00266E8 + ((a1 + 31) << 7);
  if ( a2 != 0 )
  {
    v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 115)));
    v54 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 119)));
    v50 = 345 * a1 + dword_C00266F0 + 194;
    v49 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 212)));
    v48 = 345 * a1 + dword_C00266F0 + 216;
    v47 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 214)));
    v46 = 345 * a1 + dword_C00266F0 + 225;
    v45 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 215)));
    v43 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 331)));
    v44 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 333)));
    v53 = 345 * a1 + dword_C00266F0 + 282;
    result = 345 * a1 + dword_C00266F0 + 314;
    v52 = 345 * a1 + dword_C00266F0 + 298;
    v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 119)));
    v56 = v4;
  }
  else
  {
    v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 106)));
    v50 = 345 * a1 + dword_C00266F0 + 154;
    v49 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 172)));
    v48 = 345 * a1 + dword_C00266F0 + 176;
    v47 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 174)));
    v46 = 345 * a1 + dword_C00266F0 + 185;
    v45 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 175)));
    v43 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 330)));
    v44 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 332)));
    v53 = 345 * a1 + dword_C00266F0 + 234;
    v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 110)));
    result = 345 * a1 + dword_C00266F0 + 266;
    v56 = v4;
    v54 = v5;
    v52 = 345 * a1 + dword_C00266F0 + 250;
  }
  v51 = result;
  for ( i = 4; i != 0; --i )
  {
    v7 = *v4;
    if ( *v4 == 0 )
    {
      ++v4;
      ++v5;
      v56 = v4;
      v54 = v5;
      continue;
    }
    if ( v7 >= 6u )
    {
      if ( v7 < 7u )
      {
        v12 = *v5 - 64;
        if ( v41[v7] == 0 )
        {
          *v49 = ((v12 * a3) << 10) / 8128;
          goto LABEL_60;
        }
        v11 = v49;
        result = sub_C004C5F0(*v49 + (int16_t)(((v12 * a3) << 10) / 8128), -1024, 1024);
        goto LABEL_15;
      }
      if ( v7 < 0xCu )
      {
        v13 = v7;
        v14 = byte_C003F3AD[v7];
        v15 = 64 - *v5;
        if ( v41[v13] == 0 )
        {
          v16 = 127 * v15 * a3 / 8128;
          v17 = v48;
          v18 = v14;
LABEL_27:
          *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v17 + v18) ))= v16;
          goto LABEL_60;
        }
        v19 = v48;
        v20 = v14;
LABEL_29:
        v24 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v19 + v20)));
        result = sub_C004C5F0(*(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v19 + v20) ))+ (char)(127 * v15 * a3 / 8128), -127, 127);
        goto LABEL_43;
      }
      if ( v7 < 0xDu )
      {
        v21 = 64 - *v5;
        if ( v41[v7] != 0 )
        {
          v24 = v47;
          result = sub_C004C5F0(*v47 + (char)(127 * v21 * a3 / 8128), -127, 127);
LABEL_43:
          *v24 = result;
          goto LABEL_76;
        }
        v22 = 127 * v21 * a3 / 8128;
        v23 = v47;
LABEL_41:
        *v23 = v22;
        goto LABEL_60;
      }
      if ( v7 < 0x11u )
      {
        v25 = v7;
        v26 = byte_C003F3B0[v7];
        v15 = 64 - *v5;
        if ( v41[v25] == 0 )
        {
          v16 = 127 * v15 * a3 / 8128;
          v17 = v46;
          v18 = v26;
          goto LABEL_27;
        }
        v19 = v46;
        v20 = v26;
        goto LABEL_29;
      }
      if ( v7 < 0x12u )
      {
        v27 = 64 - *v5;
        if ( v41[v7] != 0 )
        {
          v24 = v45;
          result = sub_C004C5F0(*v45 + (char)(127 * v27 * a3 / 8128), -127, 127);
          goto LABEL_43;
        }
        v22 = 127 * v27 * a3 / 8128;
        v23 = v45;
        goto LABEL_41;
      }
      if ( v7 < 0x13u )
      {
        v28 = *v5 - 64;
        if ( v41[v7] != 0 )
        {
          v24 = v44;
          result = sub_C004C5F0(*v44 + (char)(((v28 * a3) << 6) / 8128), -64, 63);
          goto LABEL_43;
        }
        v22 = ((v28 * a3) << 6) / 8128;
        v23 = v44;
        goto LABEL_41;
      }
      if ( v7 < 0x14u )
      {
        v29 = *v5 - 64;
        if ( v41[v7] != 0 )
        {
          v24 = v43;
          result = sub_C004C5F0(*v43 + (char)(((v29 * a3) << 6) / 8128), -64, 63);
          goto LABEL_43;
        }
        v22 = ((v29 * a3) << 6) / 8128;
        v23 = v43;
        goto LABEL_41;
      }
      v55 = (uint8_t)(v7 - 20) / 3;
      v30 = (uint8_t)(v7 - 20) % 3;
      result = v7;
      v31 = *v54 - 64;
      if ( v41[v7] == 0 )
      {
        switch ( (uint8_t)v30 )
        {
          case 0:
            if ( v55 != 2 )
            {
              v32 = ((v31 * a3) << 16) / 8128;
              v33 = v55;
              v34 = v53;
LABEL_56:
              *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v34 + 4 * v33) ))= v32;
              goto LABEL_59;
            }
            v35 = ((v31 * a3) << 16) / 8128;
            v36 = v53;
            break;
          case 1:
            if ( v55 != 2 )
            {
              v32 = ((v31 * a3) << 16) / 8128;
              v33 = v55;
              v34 = v52;
              goto LABEL_56;
            }
            v35 = ((v31 * a3) << 16) / 8128;
            v36 = v52;
            break;
          case 2:
            if ( v55 != 2 )
            {
              v32 = ((v31 * a3) << 16) / 8128;
              v33 = v55;
              v34 = v51;
              goto LABEL_56;
            }
            v35 = ((v31 * a3) << 16) / 8128;
            v36 = v51;
            break;
          default:
LABEL_59:
            v4 = v56;
            goto LABEL_60;
        }
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v36 + 12) ))= v35;
        goto LABEL_59;
      }
      switch ( (uint8_t)v30 )
      {
        case 0:
          if ( v55 != 2 )
          {
            v37 = v55;
            v38 = v53;
LABEL_72:
            v40 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v38 + 4 * v37)));
            result = sub_C004C5F0(*v40 + ((v31 * a3) << 16) / 8128, -65536, 0x10000);
            *v40 = result;
            goto LABEL_75;
          }
          v39 = v53;
          result = sub_C004C5F0(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v53 + 12) ))+ ((v31 * a3) << 16) / 8128, -65536, 0x10000);
          break;
        case 1:
          if ( v55 != 2 )
          {
            v37 = v55;
            v38 = v52;
            goto LABEL_72;
          }
          v39 = v52;
          result = sub_C004C5F0(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v52 + 12) ))+ ((v31 * a3) << 16) / 8128, -65536, 0x10000);
          break;
        case 2:
          if ( v55 != 2 )
          {
            v37 = v55;
            v38 = v51;
            goto LABEL_72;
          }
          v39 = v51;
          result = sub_C004C5F0(*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v51 + 12) ))+ ((v31 * a3) << 16) / 8128, -65536, 0x10000);
          break;
        default:
LABEL_75:
          v4 = v56;
          goto LABEL_76;
      }
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v39 + 12) ))= result;
      goto LABEL_75;
    }
    v8 = *v5 - 64;
    v9 = v41[v7] == 0;
    v10 = byte_C003F3B3[v7];
    if ( v9 )
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 2 * v10) ))= ((v8 * a3) << 10) / 8128;
LABEL_60:
      result = *v4;
      v41[result] = 1;
      goto LABEL_76;
    }
    v11 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 2 * v10)));
    result = sub_C004C5F0(*v11 + (int16_t)(((v8 * a3) << 10) / 8128), -1024, 1024);
LABEL_15:
    *v11 = result;
LABEL_76:
    ++v4;
    v5 = ++v54;
    v56 = v4;
  }
  return result;
}
int sub_C0050538(int16_t a1)
{
  int v1; 
  int v2; 
  int v3; 
  int result; 
  char v5; 

  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v2 = 345 * v1;
  v3 = ((uint8_t)a1 + ((HIBYTE(a1) - 64) << 7))
     * (int16_t)(85 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * v1 + dword_C00266E8 + 35) ))- 64))
     / 0x2000;
  v5 = 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + dword_C00266F0 + 10) ))= v3;
  do
    result = sub_C0052B1F(v5++);
  while ( (uint8_t)v5 < 2u );
  return result;
}
int sub_C00505A0(int16_t a1)
{
  int result; 

  result = 3
         * ((uint8_t)a1 + ((HIBYTE(a1) - 64) << 7))
         * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 37) ))- 64)
         / 0x4000;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 12) ))= result;
  return result;
}
int sub_C00505EE(uint8_t a1)
{
  int v1; 
  int result; 

  if ( a1 < 0x40u )
    v1 = 64 - a1;
  else
    v1 = a1 - 64;
  result = ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 38) ))* v1) << 16) / 8128;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 22) ))= result;
  return result;
}
int sub_C0050642(uint8_t a1)
{
  int v1; 
  int result; 

  if ( a1 < 0x40u )
    v1 = 64 - a1;
  else
    v1 = a1 - 64;
  result = ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 40) ))* v1) << 16) / 8128;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 34) ))= result;
  return result;
}
int sub_C0050696(uint8_t a1)
{
  int v1; 
  int result; 
  char v3; 

  v1 = a1
     * (int16_t)(85 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 70) ))- 64))
     / 127;
  v3 = 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 90) ))= v1;
  do
    result = sub_C0052B1F(v3++);
  while ( (uint8_t)v3 < 2u );
  return result;
}
int sub_C00506F0(uint8_t a1)
{
  int result; 

  result = 3 * a1 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 72) ))- 64) / 256;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 92) ))= result;
  return result;
}
int sub_C0050732(uint8_t a1)
{
  int v1; 
  int result; 
  char v3; 

  v1 = a1
     * (int16_t)(85 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 83) ))- 64))
     / 127;
  v3 = 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 98) ))= v1;
  do
    result = sub_C0052B1F(v3++);
  while ( (uint8_t)v3 < 2u );
  return result;
}
int sub_C005078C(uint8_t a1)
{
  int result; 

  result = 3 * a1 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 85) ))- 64) / 256;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 102) ))= result;
  return result;
}
int sub_C00507CE(uint8_t a1)
{
  int v1; 
  int result; 
  char v3; 

  v1 = a1
     * (int16_t)(85 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 90) ))- 64))
     / 127;
  v3 = 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 100) ))= v1;
  do
    result = sub_C0052B1F(v3++);
  while ( (uint8_t)v3 < 2u );
  return result;
}
int sub_C0050828(uint8_t a1)
{
  int result; 

  result = 3 * a1 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 92) ))- 64) / 256;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 104) ))= result;
  return result;
}
int sub_C005086A(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 86)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 114) ))= result;
  return result;
}
int sub_C00508A8(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 93)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 138) ))= result;
  return result;
}
int sub_C00508E9(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 73)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 46) ))= result;
  return result;
}
int sub_C0050927(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 88)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 126) ))= result;
  return result;
}
int sub_C0050965(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 95)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 150) ))= result;
  return result;
}
int sub_C00509A6(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 75)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 58) ))= result;
  return result;
}
int sub_C00509E4(uint8_t a1)
{
  int v1; 
  int result; 
  char v3; 

  v1 = a1
     * (int16_t)(85 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 29) ))- 64))
     / 127;
  v3 = 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 86) ))= v1;
  do
    result = sub_C0052B1F(v3++);
  while ( (uint8_t)v3 < 2u );
  return result;
}
int sub_C0050A3E(uint8_t a1)
{
  int result; 

  result = 3 * a1 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 31) ))- 64) / 256;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 88) ))= result;
  return result;
}
int sub_C0050A80(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 32)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 70) ))= result;
  return result;
}
int sub_C0050ABE(uint8_t a1)
{
  int result; 

  result = ((a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 34)))) << 16) / 16129;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 82) ))= result;
  return result;
}
int sub_C0050AFC(uint8_t a1, char a2)
{
  return sub_C0050B1D(104 * a1 + dword_C00266F4 + 48, a2);
}
int16_t sub_C0050B1D(int a1, uint8_t a2)
{
  int v2; 
  char v3; 
  int v4; 
  int v5; 

  v2 = a2 - 64;
  if ( a2 >= 0x40u )
    v2 *= 2;
  v3 = v2 / 64 + 8;
  if ( v3 >= 0 )
  {
    if ( v3 > 15 )
      v3 = 15;
  }
  else
  {
    v3 = 0;
  }
  HIWORD(v4) = HIWORD(a1);
  LOBYTE(v4) = v3;
  BYTE1(v4) = v3;
  v5 = v4 << 16;
  LOWORD(v5) = v4;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1) ))= v5;
  *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 5) ))= v5;
  return v5;
}
uint8_t sub_C0050B59(int a1, uint8_t a2)
{
  uint8_t result; 

  result = a2;
  if ( a2 > 0xFu )
    result = 15;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((a1 + 1) ))= result;
  return result;
}
int sub_C0050B6D(uint8_t a1)
{
  return sub_C004C5F0(
           (int16_t)(a1 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 12) ))/ 64
                   + (char)(2 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 13) ))- 64))),
           0,
           127);
}
int sub_C0050BB4(int a1, int a2, uint8_t a3)
{
  char v4; 

  v4 = sub_C0050B6D(a3);
  sub_C0050BF8(a1, a2, v4);
  sub_C0050CA9(a1, a2, v4);
  return sub_C0050DB5(a1, a2, v4);
}
int sub_C0050BF8(uint8_t a1, uint8_t a2, uint8_t a3)
{
  int v3; 
  char *v4; 
  uint16_t *v5; 
  int result; 
  int v7; 
  int v8; 
  int i; 

  v3 = 110 * a1 + dword_C00266FC + 38;
  v8 = 104 * a1 + dword_C00266F4 + 12 - v3;
  v7 = a2 - 60;
  v4 = byte_C003F395;
  v5 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2)));
  for ( i = 8; i != 0; --i )
  {
    result = sub_C004C5F0(
               ((a3 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)*v4 + 101) ))- 64)) << 10) / 889
             + 85 * v7 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)*v4 + 98) ))- 64) / 64,
               -31916,
               31916);
    ++v4;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v5 ))+ v8) ))= result;
    *v5++ = result;
  }
  return result;
}
char sub_C0050CA9(uint8_t a1, uint8_t a2, uint8_t a3)
{
  int v3; 
  int v4; 
  char *v5; 
  uint8_t v6; 
  int v7; 
  int v8; 
  uint8_t v9; 
  int v10; 
  int16_t v11; 
  char result; 
  int i; 
  int v14; 
  char *v15; 

  v3 = 110 * a1;
  v4 = 104 * a1 + dword_C00266F4 + 30;
  v15 = &byte_C003F394[-v4];
  v14 = v3 + dword_C00266FC + 74 - v4;
  v5 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 1)));
  for ( i = 8; i != 0; --i )
  {
    v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sg_add32ptr(v5, (uint32_t)(uintptr_t)v15)))) + 102)));
    if ( v6 < 0x40u )
      v7 = (64 - v6) * (127 * a3 / 127);
    else
      v7 = (v6 - 64) * (127 - 127 * a3 / 127);
    v8 = v7 / 7;
    v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sg_add32ptr(v5, (uint32_t)(uintptr_t)v15)))) + 103)));
    if ( a2 <= v9 )
      v10 = 127
          * (v9 - a2)
          * (127 - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sg_add32ptr(v5, (uint32_t)(uintptr_t)v15)))) + 104))))
          / (127
           * v9);
    else
      v10 = 127
          * (a2 - v9)
          * (127 - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sg_add32ptr(v5, (uint32_t)(uintptr_t)v15)))) + 105))))
          / (127
           * (127 - v9));
    v11 = v10 + v8;
    if ( v11 <= 127 )
      *v5 = v11;
    else
      *v5 = 127;
    result = *v5;
    v5[v14] = *v5;
    ++v5;
  }
  return result;
}
char sub_C0050DB5(uint8_t a1, uint8_t a2, uint8_t a3)
{
  int v3; 
  int v4; 
  char *v5; 
  uint8_t v6; 
  uint8_t *v7; 
  int v8; 
  int v9; 
  uint8_t v10; 
  int v11; 
  int16_t v12; 
  char result; 
  int i; 
  int v15; 
  char *v16; 

  v3 = 110 * a1;
  v4 = 104 * a1 + dword_C00266F4 + 39;
  v16 = &byte_C003F3A4[-v4];
  v15 = v3 + dword_C00266FC + 101 - v4;
  v5 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 1)));
  for ( i = 6; i != 0; --i )
  {
    v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sg_add32ptr(v5, (uint32_t)(uintptr_t)v16)))) + 24) + 1)));
    v7 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10 * ((uint8_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sg_add32ptr(v5, (uint32_t)(uintptr_t)v16)))) + 24))));
    if ( v6 < 0x40u )
      v8 = (64 - v6) * (127 * a3 / 127);
    else
      v8 = (v6 - 64) * (127 - 127 * a3 / 127);
    v9 = v8 / 7;
    v10 = v7[3];
    if ( a2 <= v10 )
      v11 = 127 * (v10 - a2) * (127 - (uint8_t)v7[4]) / (127 * v10);
    else
      v11 = 127 * (a2 - v10) * (127 - (uint8_t)v7[5]) / (127 * (127 - v10));
    v12 = v11 + v9;
    if ( v12 <= 127 )
      *v5 = v12;
    else
      *v5 = 127;
    result = *v5;
    v5[v15] = *v5;
    ++v5;
  }
  return result;
}
char sub_C0050EC3(int a1, uint8_t a2)
{
  int v2; 
  int v3; 
  int v4; 
  uint8_t v5; 
  uint8_t v6; 
  bool v7; 
  char v8; 
  uint8_t v9; 
  char v10; 
  uint8_t v11; 
  int v12; 
  uint8_t *v13; 
  int v14; 
  int v15; 
  char result; 
  int v17; 
  uint8_t v18; 
  uint8_t v19; 
  bool v20; 
  uint8_t v21; 

  v2 = dword_C00266F0;
  v20 = false;
  v19 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  v18 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v3 = 24596 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v4 = v3 + dword_C003DCDC + 41;
  v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + dword_C003DCDC + 24636)));
  v6 = v5 >> 1;
  if ( ((v5 ^ (v5 >> 1)) & 1) != 0 )
  {
    v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v4 ))== 1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577) ))= v6;
    if ( v7 )
    {
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4 * (v6 ^ 1) + 24579) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24587) ))+ 2;
      v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577) ))^ 1) + 24579) ))+ 1)));
      if ( v8 == 127 || v8 == 0 )
      {
        v20 = true;
      }
      else
      {
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24587) ))= sub_C004EF57(
                                    v18,
                                    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577) ))^ 1) + 24579))));
        v2 = dword_C00266F0;
      }
    }
    else
    {
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4 * (v6 ^ 1) + 24579) ))= *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24587)));
    }
  }
  else
  {
    v20 = v5 == 0;
  }
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24595) ))&= ~(1 << *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577))));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v4 ))== 1 && !v20 )
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24595) ))|= 1 << (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577) ))^ 1);
  v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((*(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 24577) ))+ 24579) ))+ v4 + 1)));
  v21 = v9;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 18) ))!= 125
    && (v9 == 0 || v9 > 0x7Du || ((v10 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((32 * v9 + dword_C003DCBC - 8)))) & 0x40) == 0x40 && (v10 & 0x38) != 0) )
  {
    v11 = v19;
    LOBYTE(v17) = v19;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + 1) ))= 0;
  }
  else
  {
    v11 = v19 ^ 1;
    LOBYTE(v17) = v19 ^ 1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + 1) ))= 1;
  }
  v12 = v11;
  v13 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + 104 * v11)));
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 1) ))= v11;
  v13[4] = 1;
  *v13 = a1;
  v13[1] = a2;
  sub_C0050BB4(v17, a1, a2);
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((92 * v12 + dword_C00266F8) ))= 1;
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + 1) ))== 1 )
  {
    v14 = 104 * v19;
    v15 = v14 + dword_C00266F4;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v14 + dword_C00266F4 + 3) ))== 1 )
    {
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v15 + 4) ))== 1 )
        sub_C0050AFC(v19, 64);
      else
        sub_C0050AFC(v19, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v15 + 2))));
    }
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + v14 + 4) ))= 0;
    sub_C0054205(v19);
  }
  BYTE1(a1) = 2;
  result = sub_C005334D(a1);
  if ( v21 != 127 && v21 != 0 )
  {
    sub_C004CD73(v17);
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC ))= sub_C004EE28();
    return sub_C004CDD1(2);
  }
  return result;
}
int sub_C00510ED(char a1, char a2, char a3)
{
  int result; 
  uint8_t v4; 
  int i; 
  int v6; 
  int v7; 
  int v8; 
  char v9; 
  int v10; 
  uint8_t v11; 

  result = dword_C00266F0;
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  v11 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  LOBYTE(v10) = v4;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * v4 + dword_C00266F4 + 3) ))= a3 == 1;
  for ( i = 2; i != 0; --i )
  {
    v6 = 104 * v4;
    v7 = v6 + dword_C00266F4;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + dword_C00266F4) ))== a1 && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 4) ))== 1 )
    {
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v11 + result + 2) ))== 0 )
      {
        v8 = dword_C003DCDC;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 2) ))= a2;
        v9 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v8));
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v8 ))== 126 )
        {
          if ( a3 == 1 )
LABEL_13:
            sub_C0050AFC(v10, a2);
        }
        else
        {
          if ( (v9 & 0x7F) != 0x7F )
          {
            if ( v9 == -127 )
            {
              *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 11) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 3)));
              *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v8 + 9) ))= 0;
              sub_C004ED77();
              sub_C004CA77(v10);
              sub_C004CA9C(v10);
            }
            goto LABEL_17;
          }
          if ( a3 == 1 )
            goto LABEL_13;
        }
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + v6 + 4) ))= 0;
        sub_C0054205((uint8_t)v10);
LABEL_17:
        sub_C004CDD1(4);
        result = dword_C00266F0;
        goto LABEL_19;
      }
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 4) ))= 2;
    }
LABEL_19:
    v4 ^= 1u;
    LOBYTE(v10) = v4;
  }
  return result;
}
bool sub_C0051201(uint8_t a1)
{
  int v1; 

  v1 = dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  return *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 15) ))<= a1 && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 16) ))>= a1;
}
bool sub_C005122A(uint8_t a1)
{
  return *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 102) ))<= a1
      && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 103) ))>= a1;
}
uint8_t sub_C0051257()
{
  uint8_t result; 
  int16_t v1; 
  uint8_t *v2; 

  result = 0xFFu;
  v1 = 0;
  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  do
  {
    if ( *v2 != 0xFF )
    {
      if ( result == 0xFF )
        result = v1;
      if ( (uint8_t)*v2
         - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 2 * result) ))<= 0 )
        result = v1;
    }
    ++v1;
    v2 += 2;
  }
  while ( v1 < 8 );
  return result;
}
uint8_t sub_C005129D(char a1)
{
  int16_t v1; 
  uint8_t result; 
  uint8_t *v3; 
  uint8_t v4; 
  int16_t v5; 

  v1 = 0;
  v5 = 0;
  result = 0xFFu;
  v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  do
  {
    v4 = *v3;
    if ( *v3 != 0xFF )
    {
      if ( v4 != a1 || v5 != 0 )
      {
        if ( result == 0xFF )
          result = v1;
        if ( v4 - *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 2 * result) ))> 0 )
          result = v1;
      }
      else
      {
        v5 = 1;
      }
    }
    ++v1;
    v3 += 2;
  }
  while ( v1 < 8 );
  return result;
}
char sub_C0051300(char a1)
{
  uint8_t *v1; 
  char result; 
  int16_t i; 

  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  result = -1;
  for ( i = 0; i < 8; ++i )
  {
    if ( *v1 == a1 )
      result = i;
    v1 += 2;
  }
  return result;
}
char sub_C005132E(int a1, uint8_t a2)
{
  uint8_t *v2; 
  int16_t v3; 
  int v4; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  v3 = 0;
  while ( 1 )
  {
    v4 = a1;
    if ( v2[2 * v3] == 0xFF )
    {
      v2[2 * v3] = a1;
      v2[2 * v3 + 1] = a2;
      ++v2[18];
      v4 = a1;
      v2[16] = v3;
      return sub_C0050EC3(v4, a2);
    }
    if ( v3 == 7 )
      break;
    if ( ++v3 >= 8 )
      return sub_C0050EC3(v4, a2);
  }
  v2[2 * (uint8_t)v2[17]] = a1;
  v2[2 * (uint8_t)v2[17] + 1] = a2;
  v2[16] = v2[17];
  v2[17] = sub_C0051257();
  return sub_C0050EC3(v4, a2);
}
char sub_C00513AA(char a1, int a2, char a3)
{
  uint8_t *v3; 
  int v4; 
  char v5; 
  uint8_t *v6; 
  int i; 
  uint8_t v8; 
  uint8_t *v9; 

  LOBYTE(v3) = dword_C00266F0;
  v4 = dword_C003F378 + 19 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 18)));
  if ( v5 != 0 )
  {
    v6 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 16))))));
    if ( *v6 == a1 || *v6 == 0xFF )
    {
      if ( v5 == 1 )
      {
        sub_C00510ED(a1, v6[1], a3);
        *v6 = -1;
        v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v4));
        for ( i = 8; i != 0; --i )
        {
          *v3 = -1;
          v3 += 2;
        }
      }
      else
      {
        v8 = sub_C005129D(a1);
        v9 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * v8)));
        LOBYTE(v9) = *v9;
        LOBYTE(v3) = sub_C0050EC3((int)v9, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * v8 + 1))));
        *v6 = -1;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 16) ))= v8;
      }
      goto LABEL_11;
    }
    LOBYTE(v3) = sub_C0051300(a1);
    if ( (uint8_t)v3 != 255 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * (uint8_t)v3) ))= -1;
LABEL_11:
      --*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 18)));
    }
  }
  return (char)v3;
}
uint8_t *sub_C005144C(uint8_t a1)
{
  uint8_t *result; 
  int v2; 
  uint8_t *v3; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F378 + 19 * a1)));
  v2 = 8;
  v3 = result;
  do
  {
    *v3 = -1;
    v3 += 2;
    --v2;
  }
  while ( v2 != 0 );
  result[16] = 0;
  result[17] = 0;
  result[18] = 0;
  return result;
}
void sub_C0051476(int64_t a1)
{
  uint8_t v1; 
  char v2; 

  if ( (uint8_t)a1 >= 0x80u )
  {
    v1 = a1 & 0xF0;
    if ( (a1 & 0xF0) == 0xF0 )
    {
      if ( (uint8_t)a1 == 242 )
        sub_C004D51E(BYTE1(a1), BYTE2(a1));
    }
    else
    {
      v2 = a1 & 0xF;
      switch ( v1 )
      {
        case 0x80u:
          sub_C00516F5(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))), 1);
          break;
        case 0x90u:
          if ( BYTE2(a1) != 0 )
            sub_C005169C(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))), *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
          else
            sub_C00516F5(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))), 64, 0);
          break;
        case 0xB0u:
          sub_C0051877(a1, HIDWORD(a1));
          break;
        case 0xC0u: 
          sub_C0051C52(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))));
          break;
        case 0xD0u:
          sub_C00517DA(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))));
          break;
        case 0xE0u:
          sub_C0051731(v2, *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 1))));
          break;
        default:
          break;
      }
    }
    return;
  }
  if ( (a1 & 0x2000000000LL) != 0 )
  {
    if ( (uint8_t)a1 == 0 )
    {
      sub_C004A619(a1, SBYTE4(a1));
      return;
    }
    if ( (uint8_t)a1 == 3 )
    {
      sub_C004D6D8(a1, SHIDWORD(a1));
      return;
    }
    if ( (uint8_t)a1 != 8 )
    {
      switch ( (uint8_t)a1 )
      {
        case 'P':
          sub_C004A6A3(a1, SHIDWORD(a1));
          break;
        case 'Q':
          sub_C004A91B(a1);
          break;
        case 'R':
          sub_C004D671(a1, SHIDWORD(a1));
          break;
        case 'S':
          sub_C004D61B(a1);
          break;
        default:
          break;
      }
      return;
    }
    BYTE4(a1) |= 0x20u;
LABEL_32:
    sub_C00471EA(a1);
    return;
  }
  if ( (a1 & 0x1000000000LL) != 0 )
  {
    switch ( (uint8_t)a1 )
    {
      case 0:
        sub_C0047A14(&a1);
        return;
      case 8:
        goto LABEL_32;
      case 0x70:
        sub_C00476EC(a1);
        break;
      default:
        break;
    }
  }
  else if ( (a1 & 0x4000000000LL) != 0 && (uint8_t)a1 == 126 && HIBYTE(a1) == 0 && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 29) ))== 1 )
  {
    sub_C004A166();
    sub_C004A191();
    sub_C0047B71();
  }
}
BOOL sub_C005164E(char a1)
{
  uint8_t i; 

  for ( i = 0; i < 0x20u; ++i )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * i + dword_C00266E8 + 4) ))== a1 )
      break;
  }
  return i != *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0
      ))|| sub_C0049EE6(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * i + 1))), *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * i + 2)))) != 1;
}
char sub_C005169C(char a1, int a2, uint8_t a3)
{
  uint8_t *v3; 
  char result; 

  v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  result = v3[4];
  if ( result == a1 && v3[46] == 1 )
  {
    result = sub_C0051201(a2);
    if ( result == 1 )
    {
      result = sub_C005122A(a3);
      if ( result == 1 )
      {
        if ( v3[5] == 1 )
          return sub_C0050EC3(a2, a3);
        else
          return sub_C005132E(a2, a3);
      }
    }
  }
  return result;
}
char sub_C00516F5(char a1, char a2, int a3, char a4)
{
  int v4; 

  v4 = dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 4) ))== a1 )
  {
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 5) ))== 1 )
      LOBYTE(v4) = sub_C00510ED(a2, a3, a4);
    else
      LOBYTE(v4) = sub_C00513AA(a2, a3, a4);
  }
  return v4;
}
int sub_C0051731(uint8_t a1, int a2)
{
  uint16_t *v2; 

  v2 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[1] = a2;
  *v2 |= 0x8000u;
  return sub_C005175C(a1, a2);
}
int sub_C005175C(uint8_t a1, int16_t a2)
{
  int result; 

  result = dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 4) ))== a1 && *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 41) ))== 1 )
  {
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 339) ))= a2;
    sub_C0050538(a2);
    sub_C00505A0(a2);
    sub_C00505EE(HIBYTE(a2));
    sub_C0050642(HIBYTE(a2));
    sub_C004FEE8(6, HIBYTE(a2) - 64);
    result = dword_C003F374 + 19 * a1;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))&= ~0x8000u;
  }
  return result;
}
int sub_C00517DA(uint8_t a1, int a2)
{
  int v2; 

  v2 = dword_C003F374 + 19 * a1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 5) ))= a2;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 1) ))|= 0x20u;
  return (uint32_t)(uintptr_t)sub_C0051803(a1, a2);
}
uint8_t *sub_C0051803(uint8_t a1, char a2)
{
  uint8_t *result; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  if ( result[4] == a1 && result[42] == 1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 342) ))= a2;
    sub_C0050696(a2);
    sub_C00506F0(a2);
    sub_C00508E9(a2);
    sub_C00509A6(a2);
    sub_C004FEE8(5, a2);
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
    result[1] &= ~0x20u;
  }
  return result;
}
int sub_C0051877(int64_t a1, ...)
{
  int result; 
  char v2; 

  v2 = a1 & 0xF;
  sub_C004FE20(a1 & 0xF, SBYTE1(a1), *(int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
  result = BYTE1(a1);
  if ( BYTE1(a1) > 0x20u )
  {
    if ( BYTE1(a1) > 0x40u )
    {
      if ( BYTE1(a1) > 0x5Bu )
      {
        if ( BYTE1(a1) > 0x78u )
        {
          if ( BYTE1(a1) == 121 )
          {
            return sub_C00522AE(v2);
          }
          else if ( BYTE1(a1) > 0x7Bu )
          {
            if ( BYTE1(a1) <= 0x7Du )
            {
              return sub_C005255C(v2);
            }
            else if ( BYTE1(a1) == 126 )
            {
              sub_C0052259(v2);
              return (uint32_t)(uintptr_t)sub_C0051C29(v2, 0);
            }
            else if ( BYTE1(a1) == 127 )
            {
              sub_C0052259(v2);
              return (uint32_t)(uintptr_t)sub_C0051C29(v2, 1);
            }
          }
        }
        else if ( BYTE1(a1) == 120 )
        {
          return sub_C0052259(v2);
        }
        else
        {
          result = BYTE1(a1) - 93;
          switch ( BYTE1(a1) )
          {
            case ']':
              result = (uint32_t)(uintptr_t)sub_C0052A34(v2, SBYTE2(a1));
              break;
            case '^':
              result = (uint32_t)(uintptr_t)sub_C0052A94(v2, SBYTE2(a1));
              break;
            case '`':
              result = sub_C005259F(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))), 2);
              break;
            case 'a':
              result = sub_C005259F(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))), 3);
              break;
            case 'b':
              result = sub_C0051B03(v2, SBYTE2(a1));
              break;
            case 'c':
              result = sub_C0051B4F(v2, SBYTE2(a1));
              break;
            case 'd':
              result = sub_C0051B96(v2, SBYTE2(a1));
              break;
            case 'e':
              result = sub_C0051BE2(v2, SBYTE2(a1));
              break;
            default:
              return result;
          }
        }
      }
      else if ( BYTE1(a1) == 91 )
      {
        return (uint32_t)(uintptr_t)sub_C0052A64(v2, SBYTE2(a1));
      }
      else if ( BYTE1(a1) == 72 )
      {
        return sub_C00520D4(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
      }
    }
    else if ( BYTE1(a1) == 64 )
    {
      return sub_C005214D(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
    }
    else if ( BYTE1(a1) == 38 )
    {
      return sub_C005259F(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))), 1);
    }
  }
  else if ( BYTE1(a1) == 32 )
  {
    return (uint32_t)(uintptr_t)sub_C0051AB6(v2, SBYTE2(a1));
  }
  else
  {
    switch ( BYTE1(a1) )
    {
      case 0:
        result = (uint32_t)(uintptr_t)sub_C0051A69(v2, SBYTE2(a1));
        break;
      case 1:
        result = sub_C0051DAA(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
        break;
      case 2:
        result = sub_C0051E4D(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
        break;
      case 4:
        result = sub_C0051EB3(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
        break;
      case 6:
        result = sub_C005259F(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))), 0);
        break;
      case 7:
        result = sub_C0051FBD(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
        break;
      case 0xA:
        result = sub_C005202D(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
        break;
      case 0xB:
        result = sub_C0051F19(v2, *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&a1 ))+ 2))));
        break;
      default:
        return result;
    }
  }
  return result;
}
uint8_t *sub_C0051A69(uint8_t a1, char a2)
{
  uint8_t *result; 
  int i; 
  int v4; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 28) ))== 1 )
  {
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 57)));
    for ( i = 32; i != 0; --i )
    {
      if ( a1 == *(result - 53) && *result == 1 && *(result - 13) == 1 )
      {
        v4 = dword_C00228A4;
        *(result - 56) = a2;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * a1 + 20) ))= a2;
      }
      result += 120;
    }
  }
  return result;
}
uint8_t *sub_C0051AB6(uint8_t a1, char a2)
{
  uint8_t *result; 
  int i; 
  int v4; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 28) ))== 1 )
  {
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 57)));
    for ( i = 32; i != 0; --i )
    {
      if ( a1 == *(result - 53) && *result == 1 && *(result - 13) == 1 )
      {
        v4 = dword_C00228A4;
        *(result - 55) = a2;
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2 * a1 + 19) ))= a2;
      }
      result += 120;
    }
  }
  return result;
}
int sub_C0051B03(uint8_t a1, char a2)
{
  uint8_t *v2; 
  int result; 
  int i; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 48)));
  result = dword_C00228A4;
  for ( i = 32; i != 0; --i )
  {
    if ( a1 == *(v2 - 44) && *v2 == 1 && *(v2 - 4) == 1 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 83) ))= a2;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 84) ))&= ~0x80u;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 52) ))|= 0x80u;
    }
    v2 += 120;
  }
  return result;
}
int sub_C0051B4F(uint8_t a1, char a2)
{
  uint8_t *v2; 
  int result; 
  int i; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 48)));
  result = dword_C00228A4;
  for ( i = 32; i != 0; --i )
  {
    if ( a1 == *(v2 - 44) && *v2 == 1 && *(v2 - 4) == 1 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 84) ))= a2;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 52) ))|= 0x80u;
    }
    v2 += 120;
  }
  return result;
}
int sub_C0051B96(uint8_t a1, char a2)
{
  uint8_t *v2; 
  int result; 
  int i; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 47)));
  result = dword_C00228A4;
  for ( i = 32; i != 0; --i )
  {
    if ( a1 == *(v2 - 43) && *v2 == 1 && *(v2 - 3) == 1 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 51) ))= a2;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 52) ))&= ~0x80u;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 84) ))|= 0x80u;
    }
    v2 += 120;
  }
  return result;
}
int sub_C0051BE2(uint8_t a1, char a2)
{
  uint8_t *v2; 
  int result; 
  int i; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 47)));
  result = dword_C00228A4;
  for ( i = 32; i != 0; --i )
  {
    if ( a1 == *(v2 - 43) && *v2 == 1 && *(v2 - 3) == 1 )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 52) ))= a2;
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2 * a1 + 84) ))|= 0x80u;
    }
    v2 += 120;
  }
  return result;
}
uint8_t *sub_C0051C29(char a1, char a2)
{
  uint8_t *result; 
  int i; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 44)));
  for ( i = 32; i != 0; --i )
  {
    if ( a1 == *(result - 40) && *result == 1 )
      *(result - 39) = a2;
    result += 120;
  }
  return result;
}
uint8_t *sub_C0051C52(char a1, int a2)
{
  int v2; 
  uint8_t *result; 
  int v4; 
  int v5; 
  int v6; 

  
  v6 = 0;
  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C002299C));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C002299C + 27) ))== 1 )
  {
    LOBYTE(v6) = 0;
    v4 = 0;
    v5 = 0;
    do
    {
      result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + dword_C00266E8)));
      if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + dword_C00266E8 + 4) ))== a1 && result[43] == 1 )
      {
        result[3] = a2;
        result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
        *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + v4 + 3) ))|= 0x80u;
        if ( (uint8_t)v6 == *result )
        {
          sub_C004D0E1(0);
          result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0051CC2(v6, a2)));
        }
      }
      LOBYTE(v6) = v6 + 1;
      v5 += 120;
      v4 += 345;
    }
    while ( (uint8_t)v6 < 0x20u );
  }
  return result;
}
char sub_C0051CC2(int a1, uint8_t a2)
{
  char result; 
  int v3; 
  int v4; 
  int v5; 
  char v6; 
  char v7; 
  char v8; 

  result = a1;
  if ( (uint8_t)a1 == *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 )))
  {
    v3 = (uint8_t)a1;
    v4 = dword_C00266E8 + 120 * (uint8_t)a1;
    v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 2)));
    v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 1)));
    if ( sub_C0049EE6(v7, v8) != 1 || (LOBYTE(a1) = sub_C0049E75(v7, v8, a2), (uint8_t)a1 == 0xFF) )
    {
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      sub_C00471DC();
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + v3 + 2) ))|= 1u;
      sub_C004CFE4(0);
    }
    else
    {
      sub_C004A2A4(a1);
      sub_C004A5BC();
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCD0 + v3 + 2) ))&= ~1u;
      sub_C004CFE4(1);
    }
    v5 = 345 * v3;
    v6 = dword_C00266F0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + dword_C00266F0 + 3) ))&= ~0x80u;
    return v5 + v6 + 3;
  }
  return result;
}
int sub_C0051DAA(uint8_t a1, int a2)
{
  int v2; 

  v2 = dword_C003F374 + 19 * a1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 4) ))= a2;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 1) ))|= 0x40u;
  return (uint32_t)(uintptr_t)sub_C0051DD3(a1, a2);
}
uint8_t *sub_C0051DD3(uint8_t a1, char a2)
{
  uint8_t *result; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  if ( result[4] == a1 && result[49] == 1 && result[44] == 1 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 341) ))= a2;
    sub_C00509E4(a2);
    sub_C0050A3E(a2);
    sub_C0050A80(a2);
    sub_C0050ABE(a2);
    sub_C004FEE8(1, a2);
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
    result[1] &= ~0x40u;
  }
  return result;
}
int sub_C0051E4D(uint8_t a1, int a2)
{
  uint8_t *v2; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[9] = a2;
  *v2 |= 0x10u;
  return sub_C0051E75(a1, a2);
}
int sub_C0051E75(uint8_t a1, char a2)
{
  int result; 

  result = 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266E8 + 4) ))== a1 )
  {
    sub_C004FEE8(2, a2);
    result = dword_C003F374 + 19 * a1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))&= ~0x10u;
  }
  return result;
}
int sub_C0051EB3(uint8_t a1, int a2)
{
  uint8_t *v2; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[6] = a2;
  *v2 |= 8u;
  return sub_C0051EDB(a1, a2);
}
int sub_C0051EDB(uint8_t a1, char a2)
{
  int result; 

  result = 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266E8 + 4) ))== a1 )
  {
    sub_C004FEE8(3, a2);
    result = dword_C003F374 + 19 * a1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))&= ~8u;
  }
  return result;
}
int sub_C0051F19(uint8_t a1, int a2)
{
  uint8_t *v2; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[8] = a2;
  *v2 |= 0x20u;
  return (uint32_t)(uintptr_t)sub_C0051F41(a1, a2);
}
uint8_t *sub_C0051F41(uint8_t a1, char a2)
{
  int v2; 
  uint8_t *result; 

  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * v2)));
  if ( result[4] == a1 && result[52] == 1 && result[44] == 1 )
  {
    sub_C004FEE8(4, a2);
    if ( a2 != 0 )
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v2 + dword_C00266F0 + 336) ))= a2 + 1;
    else
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v2 + dword_C00266F0 + 336) ))= 0;
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
    *result &= ~0x20u;
  }
  return result;
}
int sub_C0051FBD(uint8_t a1, char a2)
{
  uint8_t *v2; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[7] = a2;
  *v2 |= 0x40u;
  return (uint32_t)(uintptr_t)sub_C0051FE5(a1, a2);
}
uint8_t *sub_C0051FE5(uint8_t a1, char a2)
{
  uint8_t *result; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  if ( result[4] == a1 && result[50] == 1 && result[44] == 1 )
  {
    result[11] = a2;
    sub_C005327B();
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
    *result &= ~0x40u;
  }
  return result;
}
int sub_C005202D(uint8_t a1, char a2)
{
  uint8_t *v2; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[11] = a2;
  *v2 |= 0x80u;
  return (uint32_t)(uintptr_t)sub_C0052055(a1, a2);
}
uint8_t *sub_C0052055(uint8_t a1, uint8_t a2)
{
  int v2; 
  uint8_t *result; 
  char v4; 

  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * v2)));
  if ( result[4] == a1 && result[51] == 1 && result[44] == 1 )
  {
    byte_C004296C = a2;
    if ( a2 == 0 )
      byte_C004296C = 64;
    v4 = 7 * a2 / 127 - 3;
    if ( v4 > 3 )
      v4 = 3;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v2 + dword_C00266F0 + 334) ))= v4 & 7;
    sub_C0054277();
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
    *result &= ~0x80u;
  }
  return result;
}
int sub_C00520D4(uint8_t a1, char a2)
{
  uint8_t *v2; 

  v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
  v2[12] = a2;
  *v2 |= 4u;
  return sub_C00520FC(a1, a2);
}
int sub_C00520FC(uint8_t a1, char a2)
{
  int result; 
  uint8_t i; 

  result = 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266E8 + 4) ))== a1 )
  {
    for ( i = 0; i < 2u; ++i )
      sub_C0050AFC(i, 127 - a2);
    result = dword_C003F374 + 19 * a1;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))&= ~4u;
  }
  return result;
}
int sub_C005214D(uint8_t a1, char a2)
{
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * a1 + dword_C003F374 + 10) ))= a2;
  return sub_C0052171(a1, a2);
}
char sub_C0052171(char a1, uint8_t a2)
{
  int v2; 
  int v3; 
  uint8_t *v4; 
  int i; 
  int v6; 
  int v7; 
  char v8; 
  uint8_t v10; 

  LOBYTE(v2) = dword_C00266F0;
  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v10 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * v3)));
  if ( v4[4] == a1 && v4[53] == 1 && v4[44] == 1 )
  {
    if ( a2 > 0x3Fu )
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v3 + dword_C00266F0 + 2) ))= 1;
    }
    else
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v3 + dword_C00266F0 + 2) ))= 0;
      for ( i = 2; i != 0; --i )
      {
        v6 = 104 * v10;
        v2 = v6 + dword_C00266F4;
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + dword_C00266F4 + 4) ))== 2 )
        {
          v7 = dword_C003DCDC;
          v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC));
          if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C003DCDC ))== 126 || (v8 & 0x7F) == 0x7F )
          {
            sub_C0050AFC(v10, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 2))));
            *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + v6 + 4) ))= 0;
            sub_C0054205(v10);
          }
          else if ( v8 == -127 )
          {
            *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 11) ))= *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003DCDC + 3)));
            *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v7 + 9) ))= 0;
            sub_C004ED77();
            sub_C004CA77(v10);
          }
          LOBYTE(v2) = sub_C004CDD1(4);
        }
        v10 ^= 1u;
      }
    }
  }
  return v2;
}
char sub_C0052259(int a1)
{
  char result; 
  int v2; 

  result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 4)));
  if ( result == (uint8_t)a1 )
  {
    sub_C005144C(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)));
    LOBYTE(a1) = 0;
    v2 = 0;
    do
    {
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + v2 + 4) ))= 0;
      result = sub_C0054205(a1);
      LOBYTE(a1) = a1 + 1;
      v2 += 104;
    }
    while ( (uint8_t)a1 < 2u );
  }
  return result;
}
int sub_C00522AE(char a1)
{
  int v1; 
  int result; 
  int v3; 
  uint8_t v4; 

  v4 = 0;
  v1 = 0;
  do
  {
    result = dword_C00266E8;
    v3 = dword_C00266E8 + v1;
    if ( a1 == *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v1 + 4) )))
    {
      sub_C00522FF(v4);
      sub_C0052171(a1, 0);
      result = (uint32_t)(uintptr_t)sub_C0052486(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 4) ))& 0xF, 0);
    }
    ++v4;
    v1 += 120;
  }
  while ( v4 < 0x20u );
  return result;
}
int sub_C00522FF(uint8_t a1)
{
  int v1; 
  int v2; 
  uint32_t *v3; 
  int i; 

  v1 = dword_C00266F0;
  v2 = dword_C00266F0 + 345 * a1;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 340) ))= 64;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 339) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 341) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 342) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 343) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 344) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * (a1 + 1) + v1) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 346) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 10) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 12) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 336) ))= 0x80;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 335) ))= 0x80;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 86) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 88) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 90) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 92) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 94) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 96) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 2) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 98) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 100) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 102) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 104) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 337) ))= 0x80;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 338) ))= 0x80;
  v3 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 26)));
  for ( i = 3; i != 0; --i )
  {
    *(v3 - 3) = 0;
    *v3 = 0;
    v3[9] = 0;
    v3[12] = 0;
    v3[3] = 0;
    v3[6] = 0;
    v3[20] = 0;
    v3[23] = 0;
    v3[26] = 0;
    v3[29] = 0;
    ++v3;
  }
  return sub_C00523D2(a1);
}
int64_t sub_C00523D2(uint8_t a1)
{
  int64_t result; 
  int v2; 
  uint16_t *v3; 
  uint8_t *v4; 
  int i; 
  uint8_t *v6; 
  int j; 
  uint32_t *v8; 
  int k; 

  result = 345 * (unsigned int)a1 + dword_C00266F0 + 2;
  v2 = 9;
  v3 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * a1 + dword_C00266F0 + 194)));
  do
  {
    *(v3 - 20) = 0;
    *v3++ = 0;
    --v2;
  }
  while ( v2 != 0 );
  v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 214)));
  for ( i = 9; i != 0; --i )
  {
    *(v4 - 40) = 0;
    *v4++ = 0;
  }
  v6 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 223)));
  for ( j = 9; j != 0; --j )
  {
    *(v6 - 40) = 0;
    *v6++ = 0;
  }
  v8 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 248)));
  for ( k = 4; k != 0; --k )
  {
    *(v8 - 4) = 0;
    *v8 = 0;
    v8[4] = 0;
    v8[8] = 0;
    v8[12] = 0;
    v8[16] = 0;
    ++v8;
  }
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 170) ))= 0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 210) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 172) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 212) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 173) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 213) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 328) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 329) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 330) ))= 0;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 331) ))= 0;
  return result;
}
uint8_t *sub_C0052486(uint8_t a1, char a2)
{
  int v2; 
  int v3; 
  uint8_t *result; 

  v2 = dword_C003F374;
  if ( a2 == 0 )
  {
    v3 = dword_C00228A4 + 2 * a1;
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + 19 * a1)));
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 51) ))= 32639;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 83) ))= -129;
    result[3] = 64;
    result[2] = 0;
    result[4] = 0;
    result[8] = 0;
    result[10] = 0;
  }
  if ( a2 == 1 )
  {
    result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 19 * a1)));
    result[5] = 0;
    result[9] = 0;
    result[7] = 0;
    result[11] = 0;
    result[12] = 0;
    result[16] = 64;
    result[17] = 0;
    result[18] = 0;
  }
  return result;
}
int sub_C00524F0()
{
  int result; 
  int i; 
  uint8_t *v2; 
  uint16_t *v3; 
  int j; 
  uint8_t *v5; 
  int k; 

  result = dword_C00266F4 + 2;
  for ( i = 2; i != 0; --i )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result - 2) ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result - 1) ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(result ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 1) ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 2) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 3) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 5) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 7) ))= 0;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 9) ))= 0;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 55) ))= 0;
    v2 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 47)));
    v3 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 59)));
    for ( j = 8; j != 0; --j )
    {
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v3 ))- 47) ))= 0;
      *(v2 - 18) = 0;
      *v2 = 8;
      *v3 = 0;
      v2[38] = 0;
      ++v3;
      ++v2;
    }
    v5 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + 76)));
    for ( k = 6; k != 0; --k )
    {
      *(v5 - 38) = 0;
      *v5 = 0;
      v5[18] = 0;
      ++v5;
    }
    result += 104;
  }
  return result;
}
char sub_C005255C(char a1)
{
  char result; 
  int v2; 
  int i; 

  result = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 4)));
  if ( result == a1 )
  {
    v2 = 0;
    for ( i = 2; i != 0; --i )
    {
      result = sub_C00510ED(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F4 + v2))), 64, 0);
      v2 += 104;
    }
  }
  return result;
}
char sub_C005259F(uint8_t a1, char a2, int a3)
{
  uint8_t *v3; 
  int v4; 
  char v5; 
  char v6; 
  int v7; 
  int v8; 
  int v10; 
  uint8_t v11; 

  v11 = 0;
  v10 = 0;
  do
  {
    v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v10)));
    LOBYTE(v4) = a1;
    if ( a1 == *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v10 + 4) )))
    {
      LOBYTE(v4) = a1;
      v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2 * a1 + 84)));
      if ( v5 >= 0 )
      {
        LOBYTE(v4) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2 * a1 + 83)));
        if ( v5 == 1 && v3[48] == 1 && v3[44] == 1 && (uint8_t)a3 == 0 )
        {
          v7 = (uint8_t)v4 - 8;
          if ( v7 != 0 )
          {
            v8 = v7 - 1;
            if ( v8 != 0 )
            {
              v4 = v8 - 1;
              if ( v4 == 0 )
                LOBYTE(v4) = sub_C0047CE3(v11, a2);
            }
            else
            {
              LOBYTE(v4) = sub_C0047CCA(v11, a2);
            }
          }
          else
          {
            LOBYTE(v4) = sub_C0047C45(v11, a2);
          }
        }
      }
      else
      {
        v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2 * a1 + 51)));
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00228A4 + 2 * a1 + 52) ))== 0 && v3[47] == 1 && v3[44] == 1 )
        {
          if ( v6 != 0 )
          {
            if ( v6 == 1 )
            {
              LOBYTE(v4) = sub_C00526DC(v11, a2, a3);
            }
            else
            {
              LOBYTE(v4) = v6 - 2;
              if ( v6 == 2 )
                LOBYTE(v4) = sub_C005276F(v11, a2, a3);
            }
          }
          else
          {
            LOBYTE(v4) = sub_C005268D(v11, a2, a3);
          }
        }
      }
    }
    ++v11;
    v10 += 120;
  }
  while ( v11 < 0x20u );
  return v4;
}
char sub_C005268D(uint8_t a1, uint8_t a2, int a3)
{
  int v3; 
  int v4; 
  char result; 

  v3 = dword_C00266E8 + 120 * a1;
  if ( (uint8_t)a3 != 0 )
  {
    if ( (uint8_t)a3 == 2 )
    {
      v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 35) ))+ 1;
    }
    else if ( (uint8_t)a3 == 3 )
    {
      v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 35) ))- 1;
    }
    else
    {
      v4 = a3;
    }
  }
  else
  {
    v4 = a2;
  }
  result = sub_C004C5F0(v4, 0, 24) + 64;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 35) ))= result;
  return result;
}
int sub_C00526DC(int a1, char a2, char a3)
{
  uint8_t v3; 
  uint8_t *v4; 
  char v5; 

  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * (uint8_t)a1 + dword_C00266E8 + 4)));
  switch ( a3 )
  {
    case 0:
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 16) ))= a2;
      return sub_C0053080(a1);
    case 1:
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 17) ))= a2;
      return sub_C0053080(a1);
    case 2:
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 16)));
      if ( *v4 == 127 )
        return sub_C0053080(a1);
      v5 = *v4 + 1;
LABEL_11:
      *v4 = v5;
      return sub_C0053080(a1);
    case 3:
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 16)));
      if ( *v4 != 0 )
      {
        v5 = *v4 - 1;
        goto LABEL_11;
      }
      break;
    default:
      break;
  }
  return sub_C0053080(a1);
}
int sub_C005276F(int a1, char a2, char a3)
{
  uint8_t v3; 
  uint8_t *v4; 
  char v5; 

  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * (uint8_t)a1 + dword_C00266E8 + 4)));
  switch ( a3 )
  {
    case 0:
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 18) ))= a2 - 64;
      return sub_C0053080(a1);
    case 2:
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 18)));
      if ( *v4 == 63 )
        return sub_C0053080(a1);
      v5 = *v4 + 1;
LABEL_9:
      *v4 = v5;
      return sub_C0053080(a1);
    case 3:
      v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((19 * v3 + dword_C003F374 + 18)));
      if ( (char)*v4 != 192 )
      {
        v5 = *v4 - 1;
        goto LABEL_9;
      }
      break;
    default:
      break;
  }
  return sub_C0053080(a1);
}
uint8_t *sub_C00527F3(char a1)
{
  uint8_t *result; 
  int v2; 
  int n; 
  uint8_t ii; 
  uint8_t jj; 
  uint8_t k; 
  uint8_t m; 
  uint8_t i; 
  uint8_t j; 
  uint8_t v10; 
  uint8_t v11; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7))));
  switch ( a1 )
  {
    case '}':
      v2 = 8;
      v11 = result[125];
      do
      {
        if ( (v11 & 1) != 0 )
        {
          for ( i = 0; i < 2u; ++i )
          {
            sub_C0043DF8(i, 1, 0, 0);
            sub_C0043DF8(i, 1, 1, 15);
            sub_C0043DF8(i, 1, 2, 15);
            result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0043DF8(i, 1, 3, 15)));
          }
        }
        else
        {
          for ( j = 0; j < 2u; ++j )
          {
            sub_C0043DF8(j, 1, 0, 10);
            sub_C0043DF8(j, 1, 1, 15);
            sub_C0043DF8(j, 1, 2, 0);
            result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0043DF8(j, 1, 3, 8)));
          }
        }
        v11 >>= 1;
        --v2;
      }
      while ( v2 != 0 );
      break;
    case '~':
      if ( (result[126] & 1) != 0 )
      {
        for ( k = 0; k < 2u; ++k )
        {
          sub_C0043DF8(k, 1, 0, 0);
          sub_C0043DF8(k, 1, 1, 15);
          sub_C0043DF8(k, 1, 2, 15);
          result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0043DF8(k, 1, 3, 15)));
        }
      }
      else
      {
        for ( m = 0; m < 2u; ++m )
        {
          sub_C0043DF8(m, 1, 0, 10);
          sub_C0043DF8(m, 1, 1, 15);
          sub_C0043DF8(m, 1, 2, 0);
          result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0043DF8(m, 1, 3, 8)));
        }
      }
      break;
    case '\x7F':
      v10 = result[127];
      for ( n = 6; n != 0; --n )
      {
        if ( (v10 & 1) != 0 )
        {
          for ( ii = 0; ii < 2u; ++ii )
          {
            sub_C0043DF8(ii, 2, 0, 0);
            sub_C0043DF8(ii, 2, 1, 15);
            sub_C0043DF8(ii, 2, 2, 15);
            result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0043DF8(ii, 2, 3, 15)));
          }
        }
        else
        {
          for ( jj = 0; jj < 2u; ++jj )
          {
            sub_C0043DF8(jj, 2, 0, 8);
            sub_C0043DF8(jj, 2, 1, 15);
            sub_C0043DF8(jj, 2, 2, 0);
            result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(sub_C0043DF8(jj, 2, 3, 8)));
          }
        }
        v10 >>= 1;
      }
      break;
    default:
      break;
  }
  return result;
}
uint8_t *sub_C0052A34(char a1, char a2)
{
  uint8_t *result; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  if ( result[4] == a1 && result[44] == 1 )
  {
    byte_C0042970 = a2;
    result[18] = a2;
  }
  return result;
}
uint8_t *sub_C0052A64(char a1, char a2)
{
  uint8_t *result; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  if ( result[4] == a1 && result[44] == 1 )
  {
    byte_C0042974 = a2;
    result[19] = a2;
  }
  return result;
}
uint8_t *sub_C0052A94(char a1, char a2)
{
  uint8_t *result; 

  result = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0)))));
  if ( result[4] == a1 && result[44] == 1 )
  {
    byte_C0042978 = a2;
    result[20] = a2;
  }
  return result;
}
int sub_C0052B1F(uint8_t a1)
{
  int v1; 
  int16_t v2; 
  uint16_t *v3; 
  int result; 

  v1 = 345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v2 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + dword_C00266F0 + 100)));
  v3 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + dword_C00266F0 + 2)));
  result = dword_C00266FC;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((110 * a1 + dword_C00266FC) ))= v3[4]
                                        + v3[1]
                                        + v3[44]
                                        + *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 92 * a1 + 81)
                                        ))+ v3[42]
                                        + *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 92 * a1 + 79)
                                        ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 92 * a1 + 77)
                                        ))+ v3[48]
                                        + v2;
  return result;
}
int sub_C0052B8A(uint8_t a1)
{
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int16_t *v8; 
  int result; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int16_t v15; 
  int v16; 
  int16_t v17; 
  char *v18; 
  int v19; 
  int v20; 

  v1 = 345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v2 = v1 + dword_C00266F0 + 2;
  v17 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + dword_C00266F0 + 172)));
  v3 = v1 + dword_C00266F0 + 154;
  v4 = v2 + 192;
  v5 = dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7);
  v15 = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 210)));
  v6 = dword_C00266F8 + 92 * a1;
  v7 = 110 * a1 + dword_C00266FC + 20;
  v20 = v4 - v3;
  v13 = dword_C00266EC;
  v14 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 87)));
  v19 = v7 - v3;
  v12 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 83) ))+ *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + 85)));
  v8 = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2)));
  v11 = v15;
  v16 = 8;
  v10 = v17;
  v18 = byte_C003F395;
  do
  {
    result = sub_C004C5F0(
               v10
             + v12 * word_C003F37C[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v13 + 18 * (uint8_t)*v18 + 99)))] / 256
             + v14 * word_C003F37C[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + (uint8_t)*v18 + 72)))] / 256
             + v11
             + *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v8 ))+ v20)
             ))+ *v8,
               -31916,
               31916);
    ++v18;
    *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v8++ ))+ v19) ))= result;
    --v16;
  }
  while ( v16 != 0 );
  return result;
}
int sub_C0052CCB(uint8_t a1)
{
  int v1; 
  int v2; 
  uint8_t *v3; 
  int v4; 
  char *v5; 
  int result; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int16_t v11; 
  int v12; 
  int v13; 
  int i; 
  uint8_t v15; 
  uint8_t v16; 
  uint8_t v17; 

  v1 = 345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 2;
  v2 = dword_C00266FC + 110 * a1;
  v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 92 * a1)));
  v4 = dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7);
  v12 = v2 + 56;
  v15 = v3[89];
  v17 = v3[91];
  v13 = v2 + 65;
  v7 = (uint8_t)byte_C003F38F * (uint8_t)v3[90] / 8;
  v11 = (uint8_t)byte_C003FC4C[(int16_t)sub_C004C5F0(
                                                  (int16_t)((int16_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345
                                                                                         * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0
                                                                                         ))+ dword_C00266F0
                                                                                         + 336)
                                                                    ))* *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 333)
                                                                    ))/ 128)
                                                          * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 335)
                                                          ))/ 128
                                                          + *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 90)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 86)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 102)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 100)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0
                                                                     ))+ dword_C00266F0
                                                                     + 12)))),
                                                  0,
                                                  127)];
  v9 = dword_C00266EC;
  v8 = v15;
  v10 = v13 - (v1 + 214);
  v5 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 215)));
  for ( i = 8; i != 0; --i )
  {
    v16 = byte_C003F394[(uint32_t)v5 - 214 - v1];
    v5[v10] = sub_C004C5F0((int16_t)(*v5 + *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 212) ))+ *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v1 + 172) ))+ v11 + *(v5 - 40)), -127, 127);
    result = sub_C004C5F0(
               (int16_t)(v8 * (uint8_t)byte_C003F38C[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 18 * v16 + 100)))] / 8
                       + v7
                       + v17 * (uint8_t)byte_C003F38C[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + v16 + 82)))] / 8),
               0,
               127);
    (v5++)[v12 - (v1 + 214)] = result;
  }
  return result;
}
int sub_C0052E97(uint8_t a1)
{
  int v1; 
  int v2; 
  int v3; 
  uint8_t *v4; 
  int v5; 
  int v6; 
  char *v7; 
  int result; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int16_t v13; 
  int v14; 
  int v15; 
  int i; 
  uint8_t v17; 
  uint8_t v18; 
  uint8_t v19; 

  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v2 = v1 + 31;
  v3 = 345 * v1 + dword_C00266F0 + 2;
  v4 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 92 * a1)));
  v5 = dword_C00266FC + 110 * a1;
  v6 = dword_C00266E8 + (v2 << 7);
  v17 = v4[89];
  v19 = v4[91];
  v9 = (uint8_t)byte_C003F38F * (uint8_t)v4[90] / 8;
  v15 = v5 + 92;
  v14 = v5 + 83;
  v13 = (uint8_t)byte_C003FC4C[(int16_t)sub_C004C5F0(
                                                  (int16_t)((int16_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 333)
                                                                    ))* *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 334)
                                                                    ))/ 128)
                                                          * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 336)
                                                          ))/ 128
                                                          + *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 100)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 102)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 86)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 90)
                                                          ))+ *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 10)))),
                                                  0,
                                                  128)];
  v11 = dword_C00266EC;
  v10 = v17;
  v12 = v15 - (v3 + 223);
  v7 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 224)));
  for ( i = 6; i != 0; --i )
  {
    v18 = byte_C003F3A4[(uint32_t)v7 - 223 - v3];
    v7[v12] = sub_C004C5F0((int16_t)(*v7 + *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 213) ))+ *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 173) ))+ v13 + *(v7 - 40)), -127, 127);
    result = sub_C004C5F0(
               (int16_t)(v10 * (uint8_t)byte_C003F38C[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v11 + 10 * (v18 + 24))))] / 8
                       + v9
                       + v19 * (uint8_t)byte_C003F38C[*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v6 + v18 + 92)))] / 8),
               0,
               127);
    (v7++)[v14 - (v3 + 223)] = result;
  }
  return result;
}
int sub_C0053063()
{
  int v0; 

  v0 = dword_C00266F0;
  LOBYTE(v0) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  sub_C0053080(v0);
  sub_C00531F6();
  sub_C005327B();
  return sub_C00532D5();
}
int sub_C0053080(uint8_t a1)
{
  int v1; 
  int v2; 
  uint16_t v3; 
  int v4; 
  int v5; 
  int result; 
  float v7; 
  float v8; 
  float v9; 
  float v10; 
  float v11; 
  int v12; 
  int v13; 
  int v14; 
  uint8_t v15; 

  v1 = a1;
  v2 = 120 * a1;
  v15 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v2 + 4)));
  v3 = (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 3) ))& 0xF)
     + 16
     * ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 2) ))& 0xF)
      + 16 * (16 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266E4 ))& 0xF) + (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 1) ))& 0xF)));
  sub_C0044573(1);
  v7 = (double)(v3 - 1024) * flt_C0000150;
  v12 = sub_C00445E1(v7);
  v8 = dbl_C0000160 - (double)(100 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 6) ))- 64)) * dbl_C0000158;
  v13 = sub_C00445E1(v8) + v12;
  v9 = dbl_C0000160 - (double)(100 * (*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + v2 + 8) ))- 64)) * dbl_C0000158;
  v14 = sub_C00445E1(v9) + v13;
  v4 = 19 * v15;
  v10 = dbl_C0000160 - (double)(100 * *(char *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v4 + 18)))) * dbl_C0000158;
  v5 = sub_C00445E1(v10) + v14;
  sub_C0044573(0);
  v11 = (double)(int16_t)(((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v4 + 16) ))<< 7)
                         | *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C003F374 + v4 + 17))))
                        - 0x2000)
      * flt_C0000168
      * flt_C000016C;
  LOWORD(v5) = sub_C00445E1(v11) + v5;
  result = dword_C00266F0;
  *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v1 + dword_C00266F0 + 4) ))= v5;
  return result;
}
char sub_C00531F6()
{
  int v0; 
  int v1; 

  v0 = 345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 2;
  LOWORD(v1) = sub_C004C5F0(
                 (int16_t)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))<< 7) + dword_C00266E8 + 4016)
                         ))+ *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 17)
                         ))- 128),
                 -64,
                 63);
  if ( (v1 & 0x8000u) != 0 )
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 336) ))= 0x80;
    LOBYTE(v1) = 127 * (int16_t)v1 / 64 + 0x80;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 335) ))= v1;
  }
  else
  {
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 335) ))= 0x80;
    v1 = 127 * (int16_t)v1 / 64;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + 336) ))= 0x80 - v1;
  }
  return v1;
}
int sub_C005327B()
{
  char v0; 
  uint8_t v1; 
  uint8_t v2; 
  int v3; 
  char v4; 
  uint8_t v5; 
  int result; 

  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E4 + 4)));
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  if ( v0 != 0 )
    v2 = v0 + 1;
  else
    v2 = 0;
  v3 = v1;
  v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * v1 + dword_C00266E8 + 11)));
  if ( v4 != 0 )
    v5 = v4 + 1;
  else
    v5 = 0;
  result = v2 * v5 / 128;
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v3 + dword_C00266F0 + 335) ))= result;
  return result;
}
int sub_C00532D5()
{
  *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 334) ))= (7
                                                                               * (char)(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120
                                                                                                 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0
                                                                                                 ))+ dword_C00266E8
                                                                                                 + 14)
                                                                                      ))- 64)
                                                                               / 127)
                                                                              & 7;
  return sub_C0054277();
}
double sub_C0053314()
{
  dword_C0040340 = 113515245 * dword_C0040340 + 12345;
  return (double)((dword_C0040340 / 0x10000) & 0x7FFFLL) * flt_C0000170;
}
char sub_C005334D(int a1)
{
  char result; 
  uint8_t i; 

  result = BYTE1(a1) & 2;
  if ( (a1 & 0x200) != 0 || (a1 & 0x100) != 0 )
  {
    if ( result != 0 )
      result = sub_C00533B4(a1);
    if ( byte_C004033C == 0 )
    {
      sub_C0053577();
      sub_C0053964();
      for ( i = 0; i < 2u; ++i )
      {
        sub_C0052B1F(i);
        sub_C0052B8A(i);
        sub_C0052CCB(i);
        result = sub_C0052E97(i);
      }
    }
    byte_C004033C ^= 1u;
  }
  return result;
}
int sub_C00533B4(char a1)
{
  uint8_t *v1; 
  int result; 
  int v3; 
  char v4; 
  char v5; 
  char v6; 
  int64_t v7; 
  int v8; 
  int v9; 
  float v10; 
  float v11; 
  int v12; 
  uint8_t *v13; 
  int v14; 
  char v15; 
  uint8_t v16; 

  v15 = 0;
  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7))));
  v14 = 0;
  v12 = dword_C00266EC;
  v13 = v1;
  do
  {
    result = dword_C00266F8;
    v3 = dword_C00266F8 + v14;
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v14) ))!= 1 )
      goto LABEL_26;
    v16 = 0;
    while ( 1 )
    {
      if ( v16 == 3 )
      {
        v4 = v1[60];
        v5 = v1[61];
      }
      else
      {
        v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 18 * v16 + 43)));
        v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 18 * v16 + 44)));
      }
      v6 = v5 - 64;
      if ( v4 != 0 )
      {
        if ( v6 > 0 )
        {
          v7 = 750 * (360 - (uint8_t)byte_C003F444[v6]);
LABEL_13:
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2 * v16 + 13) ))= v7 / 360;
          goto LABEL_24;
        }
        if ( v6 < 0 )
        {
          v7 = 750 * (uint8_t)byte_C003F444[-v6];
          goto LABEL_13;
        }
LABEL_23:
        *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2 * v16 + 13) ))= 0;
        goto LABEL_24;
      }
      if ( v16 != 3 )
      {
        if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 18 * v16 + 37) ))!= 5 )
        {
          if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v12 + 18 * v16 + 40) ))!= 0 )
            goto LABEL_24;
          goto LABEL_23;
        }
        sub_C0044573(1);
        v11 = sub_C0053314() * flt_C0000174;
        *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 2 * v16 + 13) ))= (int)v11;
LABEL_21:
        sub_C0044573(0);
        goto LABEL_24;
      }
      if ( v1[54] == 5 )
      {
        sub_C0044573(1);
        v10 = sub_C0053314() * flt_C0000174;
        *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 19) ))= (int)v10;
        goto LABEL_21;
      }
      if ( v1[57] == 0 )
        *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 19) ))= 0;
LABEL_24:
      v8 = sub_C0054037(v15, v16, a1);
      v9 = v3 + 2 * v16;
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 37) ))= v8;
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 29) ))= (uint8_t)sub_C0053FAC(v15, v16, v8);
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 45) ))= (uint8_t)sub_C0053D21(v15, v16, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 29))));
      *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + v16 + 1) ))= 0;
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v9 + 5) ))= 0;
      if ( ++v16 >= 4u )
        break;
      v1 = v13;
    }
    result = v14;
    v1 = v13;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v14) ))= 0;
LABEL_26:
    ++v15;
    v14 += 92;
  }
  while ( (uint8_t)v15 < 2u );
  return result;
}
int sub_C0053577()
{
  int v0; 
  uint32_t *v1; 
  int v2; 
  uint8_t *v3; 
  int v4; 
  uint8_t v5; 
  int v6; 
  char v7; 
  int v8; 
  int v9; 
  uint8_t v10; 
  char v11; 
  char v12; 
  int v13; 
  int v14; 
  int v15; 
  bool v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int v25; 
  int v26; 
  int v27; 
  int result; 
  bool v29; 
  int v30; 
  int vv[9]; char v31; 
  
  
  
  
  
  
  
  
  
  int v41; 
  int v42; 
  int v43; 
  int v44; 
  int v45; 
  int v46; 
  int v47; 
  int v48; 
  int v49; 
  int v50; 
  int v51; 
  char v52; 

  LOBYTE(v46) = 0;
  v41 = dword_C00266EC;
  v42 = dword_C00266EC;
  v0 = 345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v45 = 0;
  v1 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v0 + dword_C00266F0 + 2)));
  do
  {
    LOBYTE(v51) = 0;
    v50 = v45 + dword_C00266F8;
    do
    {
      v2 = (uint8_t)v51;
      v3 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v42 + 18 * (uint8_t)v51 + 37)));
      v4 = v50 + 2 * (uint8_t)v51;
      v47 = v4;
      v48 = v4 + 13;
      if ( *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 13) ))>= 750 - (uint16_t)word_C003FED4[*(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 45)))] )
      {
        if ( *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 69) ))>= 2048 )
          *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 69) ))= 0;
        ++*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 69)));
        v5 = sub_C0053D21(v46, v51, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 29))));
        v31 = v51;
        *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v47 + 45) ))= v5;
        *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 4 * v2 + 53) ))= sub_C0053D99(v46, v31);
        v4 = v47;
      }
      v49 = sub_C0053BE7(v3[1], v3[2], v3[5], v3[4], (int16_t *)sg_host_ptr((uint32_t)(v4 + 5)), (uint8_t *)sg_host_ptr((uint32_t)(v50 + v2 + 1)), v51);
      v6 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v47 + 45)));
      LOWORD(v6) = word_C003FED4[v6];
      v30 = v6;
      LOBYTE(v6) = *v3;
      v43 = sub_C0053E07(v6, v30, (int16_t *)sg_host_ptr((uint32_t)v48), (int16_t *)sg_host_ptr((uint32_t)(v47 + 21)));
      v7 = v3[12];
      if ( (uint8_t)v51 == 2 )
      {
        v10 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 22)));
        v11 = byte_C0040224[2 * v10];
        v52 = v11;
        if ( v10 < 0x40u )
        {
          v7 -= v11;
        }
        else if ( (uint8_t)v11 >= v7 )
        {
          v7 = v52;
        }
        v12 = sub_C004C5F0(v7, 0, 127);
        v47 = *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 61)));
        v44 = v49 + v47;
        v13 = v47 + v1[28] + v1[17] + v1[11] + v1[5] + v1[34];
        v49 = (v49 + v47) * v12 / 127;
        if ( v49 <= v13 )
          v49 = v13;
        v14 = v47 + v1[31] + v1[20] + v1[14] + v1[8] + v1[37];
        v48 = v44 * (uint8_t)v3[13] / 127;
        if ( v48 <= v14 )
          v48 = v14;
        v15 = v47;
        v16 = v44 * (uint8_t)v3[14] / 127 <= v47;
        v47 = v44 * (uint8_t)v3[14] / 127;
        if ( v16 )
          v47 = v15;
      }
      else
      {
        v8 = (v49 + *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 4 * v2 + 53)))) * v7;
        v47 = v49 + *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 4 * v2 + 53)));
        v49 = v1[v2 + 70] + v1[v2 + 58] + v8 / 127;
        v44 = v1[v2 + 74] + v1[v2 + 62];
        v9 = v47 * (uint8_t)v3[14];
        v48 = v47 * (uint8_t)v3[13] / 127 + v44;
        v47 = v1[v2 + 66] + v1[v2 + 78] + v9 / 127;
      }
      v49 = sub_C004C5F0(v49, 0, 0x10000);
      v48 = sub_C004C5F0(v48, 0, 0x10000);
      v47 = sub_C004C5F0(v47, 0, 0x10000);
      v17 = v43 >> 1;
      v18 = 4 * v2;
      v19 = (v49 >> 1) * ((v43 >> 1) + (((uint8_t)v3[7] - 64) << 15) / 7) / 0x8000;
      v20 = v48 >> 1;
      *(int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&vv[6] ))+ v18) ))= 2 * v19;
      v21 = v17 * (v47 >> 1) / 0x8000;
      *(int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&vv[0] ))+ v18) ))= ((unsigned int)((((v43 + 0x10000) / 2) >> 1) * v20) >> 14) & 0x3FFFE;
      LOBYTE(v51) = v51 + 1;
      *(int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(&vv[3] ))+ v18) ))= 2 * v21;
    }
    while ( (uint8_t)v51 < 3u );
    v22 = vv[0] + vv[1];
    v48 = vv[0] + vv[1];
    v23 = vv[7] + vv[6];
    v24 = vv[3] + vv[4];
    v25 = 0x20000;
    v47 = vv[3] + vv[4];
    if ( vv[7] + vv[6] > 0x20000 || (v25 = -131072, v23 < -131072) )
      v23 = v25;
    if ( v24 <= 0x10000 )
    {
      if ( v24 < -65536 )
        v47 = -65536;
    }
    else
    {
      v47 = 0x10000;
    }
    if ( v22 <= 0x10000 )
    {
      if ( v22 < 0 )
        v48 = 0;
    }
    else
    {
      v48 = 0x10000;
    }
    v26 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v41 + 21)));
    v45 += 92;
    v27 = v50;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v50 + 77) ))= word_C004032C[v26] * ((v23 << 11) / 0x10000) / 256;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v27 + 83) ))= (v47 << 11) / 0x10000;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v27 + 89) ))= 63 * v48 / 0x10000;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v27 + 79) ))= 178 * vv[8] / 0x10000;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v27 + 85) ))= (vv[5] << 11) / 0x10000;
    result = 63 * vv[2] / 0x10000;
    LOBYTE(v46) = v46 + 1;
    v29 = (uint8_t)v46 < 2u;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v27 + 90) ))= result;
  }
  while ( v29 );
  return result;
}
int sub_C0053964()
{
  int v0; 
  uint8_t *v1; 
  uint32_t *v2; 
  int v3; 
  char v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  signed int v9; 
  int v10; 
  int result; 
  int v12; 
  uint32_t *i; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  char v24; 

  v24 = 0;
  v0 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266E8 + ((v0 + 31) << 7))));
  v17 = 0;
  v2 = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * v0 + dword_C00266F0 + 2)));
  for ( i = v2; ; v2 = i )
  {
    v3 = dword_C00266F8 + v17;
    if ( *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + v17 + 19) ))>= 750
                                                  - (uint16_t)word_C003FED4[*(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8
                                                                                               + v17
                                                                                               + 51)))] )
    {
      if ( *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 75) ))>= 2048 )
        *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 75) ))= 0;
      v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 35)));
      ++*(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 75)));
      *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 51) ))= (uint8_t)sub_C0053D21(v24, 3, v4);
      *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 65) ))= sub_C0053D99(v24, 3);
    }
    v15 = sub_C0053BE7(v1[55], v1[56], v1[59], v1[58], (int16_t *)sg_host_ptr((uint32_t)(v3 + 11)), (uint8_t *)sg_host_ptr((uint32_t)(v3 + 4)), 3);
    v5 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 51)));
    LOWORD(v5) = word_C003FED4[v5];
    v12 = v5;
    LOBYTE(v5) = v1[54];
    v14 = sub_C0053E07(v5, v12, (int16_t *)sg_host_ptr((uint32_t)(v3 + 19)), (int16_t *)sg_host_ptr((uint32_t)(v3 + 27)));
    v16 = v15 + *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 65)));
    v18 = v2[65] + v2[77] + (uint8_t)v1[67] * v16 / 127;
    v21 = v2[81] + v2[69] + (uint8_t)v1[68] * v16 / 127;
    v6 = sub_C004C5F0(v2[73] + v2[61] + (char)v1[66] * v16 / 127, 0, 0x10000);
    v19 = sub_C004C5F0(v18, 0, 0x10000);
    v22 = sub_C004C5F0(v21, 0, 0x10000);
    v7 = 2 * ((v6 >> 1) * ((v14 >> 1) + (((uint8_t)v1[61] - 64) << 15) / 7) / 0x8000);
    v8 = 0x20000;
    v9 = ((unsigned int)((v19 >> 1) * (((v14 + 0x10000) / 2) >> 1)) >> 14) & 0x3FFFE;
    v10 = 2 * ((v14 >> 1) * (v22 >> 1) / 0x8000);
    v23 = v10;
    v20 = v9;
    if ( v7 > 0x20000 || (v8 = -131072, v7 < -131072) )
      v7 = v8;
    if ( v10 <= 0x10000 )
    {
      if ( v10 < -65536 )
        v23 = -65536;
    }
    else
    {
      v23 = 0x10000;
    }
    if ( v9 > 0x10000 )
      v20 = 0x10000;
    v17 += 92;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 81) ))= word_C004032C[(uint8_t)v1[71]] * ((v7 << 11) / 0x10000) / 256;
    *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 87) ))= (v23 << 11) / 0x10000;
    result = 63 * v20 / 0x10000;
    ++v24;
    *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 91) ))= result;
    if ( (uint8_t)v24 >= 2u )
      break;
  }
  return result;
}
int sub_C0053BE7(
        char a1,
        uint8_t a2,
        uint8_t a3,
        uint8_t a4,
        int16_t *a5,
        uint8_t *a6,
        char a7)
{
  uint8_t v8; 
  uint16_t v9; 
  uint16_t v10; 
  int16_t v11; 
  int v12; 
  int64_t v13; 

  ++*a5;
  switch ( *a6 )
  {
    case 0:
      if ( a7 == 2 )
      {
        v8 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 23)));
        if ( v8 > 0x40u )
        {
          v9 = word_C003FCD4[v8];
          v10 = word_C003FDD4[a2];
          if ( v9 > v10 )
            goto LABEL_13;
LABEL_11:
          v9 = v10;
          goto LABEL_13;
        }
        if ( v8 != 64 )
        {
          v9 = word_C003FCD4[v8];
          v10 = word_C003FDD4[a2];
          if ( v9 < v10 )
            goto LABEL_13;
          goto LABEL_11;
        }
      }
      v9 = word_C003FDD4[a2];
LABEL_13:
      if ( v9 != 0 && *a5 < (int)v9 )
        return a1 != 0 ? 0x10000 : 0;
      *a5 = 0;
      *a6 = 1;
      break;
    case 1:
      break;
    case 2:
      goto LABEL_23;
    default:
      return 0;
  }
  if ( a4 != 0 )
  {
    v11 = *a5;
    if ( *a5 < a4 )
    {
      if ( a1 != 0 )
        return 0x10000 - v11 * (0x10000 - (a3 << 16) / 127) / a4;
      v12 = a4;
      v13 = v11 << 16;
      return v13 / v12;
    }
  }
  *a5 = 0;
  ++*a6;
LABEL_23:
  if ( a1 == 0 )
    return 0x10000;
  v13 = a3 << 16;
  v12 = 127;
  return v13 / v12;
}
char sub_C0053D21(uint8_t a1, uint8_t a2, uint8_t a3)
{
  uint8_t v3; 

  if ( a2 == 3 )
    v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))<< 7) + dword_C00266E8 + 4032)));
  else
    v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * a2 + 47)));
  return a3
       + 8
       * (int16_t)((uint8_t)byte_C003F44C[*(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 2 * (a2 + 46 * a1) + 69)))] - 128)
       * v3
       * a3
       / 163840;
}
int sub_C0053D99(uint8_t a1, uint8_t a2)
{
  uint8_t v2; 

  if ( a2 == 3 )
    v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))<< 7) + dword_C00266E8 + 4033)));
  else
    v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * a2 + 48)));
  return ((v2 * (int16_t)((uint8_t)byte_C003F4CB[*(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F8 + 2 * (a2 + 46 * a1) + 69)))] - 128)) << 16)
       / 0x4000;
}
int sub_C0053E07(char a1, uint16_t a2, int16_t *a3, int16_t *a4)
{
  int v4; 
  int v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t *v8; 
  int16_t v9; 
  int v10; 
  int16_t v12; 

  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      v8 = a3;
      v9 = *a3;
      v10 = sub_C00540B8((*a3 << 8) / 750);
    }
    else if ( a1 == 2 )
    {
      v8 = a3;
      v9 = *a3;
      v10 = sub_C00540EA((*a3 << 8) / 750);
    }
    else if ( a1 == 3 )
    {
      v8 = a3;
      v9 = *a3;
      v10 = sub_C00540FC((*a3 << 8) / 750);
    }
    else
    {
      if ( a1 != 4 )
      {
        if ( a1 == 5 )
        {
          v6 = *a3;
          v4 = sub_C0054125(*a3);
          if ( a2 != 0 )
          {
            v7 = --*a4;
            if ( a2 > 0x32u )
              *a3 = v6 + 1;
            if ( v7 <= 0 )
            {
              v12 = a2 > 0x32u ? 100 : 50;
              ++*a3;
              *a4 = v12 - a2;
              if ( *a3 >= 2048 )
                *a3 = 0;
            }
          }
        }
        else if ( a1 == 6 )
        {
          if ( *a3 < 750 )
          {
            v4 = ((*a4 - 128) << 16) / 127;
          }
          else
          {
            v5 = sub_C0054147(a4);
            *a3 = 0;
            v4 = v5;
          }
          *a3 += a2;
        }
        else
        {
          return 0;
        }
        return v4;
      }
      v8 = a3;
      v9 = *a3;
      v10 = sub_C0054110((*a3 << 8) / 750);
    }
  }
  else
  {
    v8 = a3;
    v9 = *a3;
    v10 = sub_C005408E((*a3 << 8) / 750);
  }
  v4 = v10;
  *v8 = a2 + v9;
  if ( (int16_t)(a2 + v9) >= 750 )
    *v8 = a2 + v9 - 750;
  return v4;
}
int sub_C0053FAC(int a1, uint8_t a2, int16_t a3)
{
  int v3; 
  int v4; 
  int v5; 
  int16_t v6; 
  uint8_t v7; 
  int16_t v8; 
  uint8_t v9; 
  int16_t v10; 

  v3 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v4 = dword_C00266E8 + ((v3 + 31) << 7);
  v5 = dword_C00266E8 + 120 * v3;
  if ( a2 == 3 )
  {
    v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v4 + 57)));
    goto LABEL_9;
  }
  if ( a2 != 2 )
  {
    v6 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * a2 + 40)));
LABEL_9:
    v10 = a3 + v6;
    return sub_C004C5F0(v10, 0, 127);
  }
  v7 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v5 + 21)));
  LOBYTE(v8) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 76)));
  v9 = byte_C003FFD4[2 * v7];
  if ( v7 <= 0x40u )
  {
    if ( v7 == 64 || v9 > (uint8_t)v8 )
      goto LABEL_6;
LABEL_13:
    v8 = v9;
    goto LABEL_7;
  }
  if ( v9 >= (uint8_t)v8 )
    goto LABEL_13;
LABEL_6:
  v8 = (uint8_t)v8;
LABEL_7:
  v10 = v8 + a3;
  return sub_C004C5F0(v10, 0, 127);
}
int sub_C0054037(int a1, uint8_t a2, uint8_t a3)
{
  int v3; 
  uint8_t v4; 
  char v5; 

  v3 = dword_C00266E8 + ((*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ 31) << 7);
  if ( a2 == 3 )
  {
    v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 62)));
    v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v3 + 63)));
  }
  else
  {
    v4 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * a2 + 45)));
    v5 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * a2 + 46)));
  }
  return (char)(v5 - 64) * (a3 - v4) / 64;
}
int sub_C005408E(uint8_t a1)
{
  int v1; 

  if ( a1 >= 0x80u )
    v1 = -(uint8_t)aScisettxenable[a1 + 4];
  else
    v1 = (uint8_t)byte_C003F3C4[a1];
  return (v1 << 16) / 127;
}
int sub_C00540B8(uint8_t a1)
{
  int v1; 

  if ( a1 > 0x40u )
  {
    if ( a1 > 0xC0u )
      v1 = a1 - 256;
    else
      v1 = 128 - a1;
  }
  else
  {
    v1 = a1;
  }
  return (v1 << 16) / 64;
}
int sub_C00540EA(char a1)
{
  return (a1 << 16) / 127;
}
int sub_C00540FC(char a1)
{
  return -65536 * a1 / 127;
}
int sub_C0054110(uint8_t a1)
{
  return a1 < 0x80u ? 0x10000 : -65536;
}
int sub_C0054125(int16_t a1)
{
  return ((int16_t)((uint8_t)byte_C003F44C[a1] - 128) << 16) / 127;
}
int sub_C0054147(uint16_t *a1)
{
  int16_t v1; 

  v1 = (int16_t)(179 * *a1 + 17) % 256;
  *a1 = v1;
  return ((v1 - 128) << 16) / 127;
}
int sub_C005417B()
{
  sub_C0047160();
  sub_C00491CF();
  return sub_C0047AB5();
}
int sub_C0054205(int a1)
{
  char v1; 

  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * (uint8_t)a1 + dword_C00266F4 + 4)));
  if ( v1 == 1 )
  {
    sub_C00544C0(a1);
    sub_C0054564(a1);
    sub_C00545A3(a1);
    sub_C00544EA(a1);
    sub_C0054527(a1);
    if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266E8 + 14) ))== 0 )
      sub_C00532D5();
  }
  else if ( v1 == 0 )
  {
    sub_C00546B5(a1);
  }
  return sub_C0054497(a1);
}
int sub_C0054277()
{
  int result; 
  uint8_t i; 

  for ( i = 0; i < 2u; ++i )
    result = sub_C005461C(i);
  return result;
}
int sub_C0054293()
{
  int v0; 
  int v1; 
  int v3; 

  v0 = 2;
  LOBYTE(v3) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266F0 + 1)));
  do
  {
    sub_C00546DB((uint8_t)v3);
    sub_C004CB66(v3);
    LOBYTE(v3) = v3 ^ 1;
    --v0;
  }
  while ( v0 != 0 );
  v1 = dword_C00266EC;
  LOBYTE(v1) = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 9)));
  sub_C004CC50(v1);
  sub_C004D3CA();
  sub_C00531F6();
  sub_C004CCAD(*(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 10))));
  sub_C004D455();
  return sub_C004B3BB();
}
int sub_C00542F4()
{
  sub_C0054305(0);
  return sub_C0054305(1);
}
int sub_C0054305(char a1)
{
  char i; 

  for ( i = 1; (uint8_t)i < 9u; ++i )
  {
    sub_C0044173(a1, 1, i, 63);
    sub_C0044173(a1, 2, i, 63);
    sub_C0043DF8(a1, 1, 0, 10);
    sub_C0043DF8(a1, 1, 1, 15);
    sub_C0043DF8(a1, 1, 2, 0);
    sub_C0043DF8(a1, 1, 3, 8);
    sub_C0044276(a1, i, 0);
    sub_C00441F4(a1, i, 1);
    sub_C0043C9B(a1, 1, i);
    sub_C0043C9B(a1, 2, i);
  }
  sub_C0043D19(a1, 2, 7);
  return sub_C0043D19(a1, 2, 8);
}
int sub_C00543C4(char a1)
{
  int result; 
  char i; 

  i = 1; for ( ; i == 1; ++i )
  {
    sub_C0044173(a1, 1, i, 1);
    sub_C0043DF8(a1, 1, 0, 10);
    sub_C0043DF8(a1, 1, 1, 15);
    sub_C0043DF8(a1, 2, 0, 8);
    sub_C0043DF8(a1, 2, 1, 8);
    sub_C0043DF8(a1, 1, 2, 0);
    sub_C0043DF8(a1, 1, 3, 8);
    sub_C0043DF8(a1, 2, 2, 0);
    sub_C0043DF8(a1, 2, 3, 0);
    sub_C0044276(a1, i, 0);
    sub_C00441F4(a1, i, 1);
    sub_C0043C9B(a1, 1, i);
    result = sub_C004435A(a1, 0x1696u);
  }
  return result;
}
int sub_C0054497(uint8_t a1)
{
  if ( *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + dword_C00266F4 + 4) ))!= 0 )
    return sub_C0043C11(a1);
  else
    return sub_C0043C4A(a1);
}
int sub_C00544C0(uint8_t a1)
{
  bool v1; 
  unsigned int v2; 

  v2 = dword_C00266F4 + 104 * a1;
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 4) ))== 0;
  LOWORD(v2) = *(uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((v2 + 57)));
  if ( !v1 )
    BYTE1(v2) |= 0x20u;
  return sub_C004435A(a1, v2);
}
int sub_C00544EA(uint8_t a1)
{
  char *v1; 
  int result; 
  char v3; 

  v3 = 1;
  v1 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + dword_C00266F4 + 87)));
  do
    result = sub_C0044173(a1, 1, v3++, *v1++);
  while ( (uint8_t)v3 <= 8u );
  return result;
}
int sub_C0054527(uint8_t a1)
{
  char *v1; 
  int result; 
  char v3; 

  v3 = 1;
  v1 = (char *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + dword_C00266F4 + 96)));
  do
    result = sub_C0044173(a1, 2, v3++, *v1++);
  while ( (uint8_t)v3 <= 6u );
  return result;
}
unsigned int sub_C0054564(uint8_t a1)
{
  unsigned int result; 
  uint16_t *v2; 
  char v3; 

  v3 = 1;
  result = 104 * a1 + dword_C00266F4 + 59;
  v2 = (uint16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + dword_C00266F4 + 61)));
  do
  {
    LOWORD(result) = *v2;
    result = sub_C00443B5(a1, 1, v3++, result);
    ++v2;
  }
  while ( (uint8_t)v3 <= 8u );
  return result;
}
int sub_C00545A3(uint8_t a1)
{
  uint8_t *v1; 
  int result; 
  char v3; 

  v3 = 1;
  v1 = (uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + dword_C00266F4 + 78)));
  do
    result = sub_C0043F7D(a1, 2, v3++, *v1++);
  while ( (uint8_t)v3 <= 6u );
  return result;
}
int sub_C00545E0(char a1)
{
  char *v1; 
  int result; 
  char v3; 

  v3 = 1;
  v1 = byte_C003F395;
  do
    result = sub_C00441F4(a1, v3++, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)*v1++ + 97) ))& 0xF);
  while ( (uint8_t)v3 <= 8u );
  return result;
}
int sub_C005461C(uint8_t a1)
{
  int result; 
  char v2; 
  char v3; 
  char i; 

  v3 = 1;
  v2 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((345 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0 ))+ dword_C00266F0 + 334)));
  do
    sub_C004407A(a1, 1, v3++, v2);
  while ( (uint8_t)v3 <= 8u );
  for ( i = 1; (uint8_t)i <= 6u; ++i )
    result = sub_C004407A(a1, 2, i, v2);
  return result;
}
int sub_C005467B(uint8_t a1)
{
  char *v1; 
  int result; 
  char v3; 

  v3 = 1;
  v1 = byte_C003F395;
  do
    result = sub_C0043D97(a1, v3++, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((dword_C00266EC + 18 * (uint8_t)*v1++ + 96))));
  while ( (uint8_t)v3 <= 8u );
  return result;
}
int sub_C00546B5(uint8_t a1)
{
  return sub_C0043DF8(a1, 1, 3, *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((104 * a1 + dword_C00266F4 + 49))));
}
int sub_C00546DB(char a1)
{
  sub_C005467B(a1);
  sub_C00545E0(a1);
  sub_C005461C(a1);
  sub_C00544C0(a1);
  sub_C0054564(a1);
  sub_C00545A3(a1);
  sub_C00544EA(a1);
  return sub_C0054527(a1);
}
int sub_C0054720()
{
  return 0;
}
int sub_C0054723()
{
  return sub_C0044699(dword_C0041524);
}
int sub_C0054730()
{
  sub_C00447D5();
  return 0;
}
int sub_C0054738()
{
  sub_C00447E3();
  return 0;
}
int sub_C0054740()
{
  return 8;
}
int sub_C0054744()
{
  return 8;
}
int sub_C0054758(int a1)
{
  switch ( a1 )
  {
    case 11025:
      dword_C0041528 = 28;
      dword_C004152C = 1024608549;
      break;
    case 22050:
      dword_C0041528 = 56;
      dword_C004152C = 1016219941;
      break;
    case 33075:
      dword_C0041528 = 84;
      dword_C004152C = 1011026993;
      break;
    case 44100:
      dword_C0041528 = 112;
      dword_C004152C = 1007831333;
      break;
    default:
      break;
  }
  sub_C004462E();
  dword_C0041524 = a1;
  sub_C004480C(a1);
  return 0;
}
int sub_C0054801()
{
  sub_C00448EB();
  return 0;
}
int sub_C0054811(char *a1)
{
  int v1; 

  ++dword_C0041530;
  ++dword_C0041534;
  if ( (dword_C0041530 & 3) == 0 )
  {
    sub_C0043AF8();
    sub_C004ACEB();
  }
  if ( word_C003DCC4 != 0 )
  {
    word_C003DCC4 = 0;
    dword_C0041534 = 0;
  }
  else if ( dword_C0041534 % 3u == 0 )
  {
    sub_C004CE33();
  }
  v1 = sub_C00451E8((char *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C004154C)), dword_C0041528, *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C004152C)));
  if ( v1 < 0 )
    return 1;
  sub_C00438C3((char *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C004154C)), a1, dword_C0041528, dword_C0041538, dword_C0041544);
  return v1;
}
void sub_C00548B2()
{
  dword_C0041540 = 0;
  sub_C0048442();
  sub_C005417B();
  sub_C00471D7();
}
void nullsub_21()
{
  ;
}
int sub_C00548C9()
{
  int result; 
  int16_t v1; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  double v6; 
  int16_t v7; 
  double v8; 
  int v9; 
  float v10; 
  int v11; 
  float v12; 
  float v13; 
  float v14; 
  float v15; 
  float v16; 
  float v17; 
  float v18; 
  float v19; 
  float v20; 
  float v21; 
  float v22; 
  float v23; 

  result = 120 * *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C00266F0));
  v1 = *(uint8_t *)(uintptr_t)sg_host_ptr((uintptr_t)((result + dword_C00266E8 + 17)));
  if ( v1 != word_C004298C )
  {
    sub_C0044573(1);
    word_C004298C = v1;
    flt_C004297C = (float)v1;
    v12 = flt_C00429A4 * flt_C004297C;
    word_C004254C = sub_C0047090(v12);
    v13 = flt_C00429A8 * flt_C004297C;
    word_C0042550 = sub_C0047090(v13);
    result = sub_C0044573(0);
  }
  v2 = (uint8_t)byte_C0042970;
  if ( (uint8_t)byte_C0042970 != word_C0042994 )
  {
    sub_C0044573(1);
    word_C0042994 = v2;
    flt_C0042984 = (float)v2;
    v14 = flt_C00429A4 * flt_C0042984;
    word_C0042558 = sub_C0047090(v14);
    v15 = flt_C00429A8 * flt_C0042984;
    word_C004255C = sub_C0047090(v15);
    result = sub_C0044573(0);
  }
  v3 = (uint8_t)byte_C0042974;
  if ( (uint8_t)byte_C0042974 != word_C0042990 )
  {
    sub_C0044573(1);
    word_C0042990 = v3;
    flt_C0042980 = (float)v3;
    word_C0042554 = sub_C0047090(flt_C0042980);
    result = sub_C0044573(0);
  }
  v4 = (uint8_t)byte_C0042978;
  if ( (uint8_t)byte_C0042978 != word_C0042998 )
  {
    sub_C0044573(1);
    word_C0042998 = v4;
    flt_C0042988 = (float)v4;
    v16 = flt_C00429A4 * flt_C0042988;
    word_C0042560 = sub_C0047090(v16);
    v17 = flt_C00429A8 * flt_C0042988;
    word_C0042564 = sub_C0047090(v17);
    result = sub_C0044573(0);
  }
  v5 = (uint8_t)byte_C004296C;
  if ( (uint8_t)byte_C004296C != word_C00429A0 )
  {
    sub_C0044573(1);
    v6 = flt_C004299C;
    if ( v5 <= word_C00429A0 )
    {
      flt_C004299C = v6 - *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C004153C));
      v7 = (uint8_t)sub_C004461F(flt_C004299C);
      word_C00429A0 = (uint8_t)v7;
      if ( v5 >= (uint8_t)v7 )
      {
        v7 = v5;
        v8 = (double)v5;
        word_C00429A0 = v5;
        goto LABEL_15;
      }
    }
    else
    {
      flt_C004299C = v6 + *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C004153C));
      v7 = sub_C004460F(flt_C004299C);
      word_C00429A0 = v7;
      if ( v5 <= v7 )
      {
        v7 = v5;
        v8 = (double)v5;
        word_C00429A0 = v5;
LABEL_15:
        flt_C004299C = v8;
      }
    }
    v9 = v7;
    v10 = *(float *)(uintptr_t)sg_host_ptr((uintptr_t)(&dword_C004256C[v9]));
    v11 = dword_C004276C[v9];
    flt_C00429A4 = v10;
    LODWORD(flt_C00429A8) = v11;
    v18 = v10 * flt_C004297C;
    word_C004254C = sub_C0047090(v18);
    v19 = flt_C00429A8 * flt_C004297C;
    word_C0042550 = sub_C0047090(v19);
    v20 = flt_C00429A4 * flt_C0042984;
    word_C0042558 = sub_C0047090(v20);
    v21 = flt_C00429A8 * flt_C0042984;
    word_C004255C = sub_C0047090(v21);
    v22 = flt_C00429A4 * flt_C0042988;
    word_C0042560 = sub_C0047090(v22);
    v23 = flt_C00429A8 * flt_C0042988;
    word_C0042564 = sub_C0047090(v23);
    return sub_C0044573(0);
  }
  return result;
}
int sub_C0054BDE(uint16_t *a1, unsigned int a2)
{
  uint16_t *v2; 
  uint16_t *v3; 
  uint16_t *v4; 
  unsigned int i; 
  int v6; 
  int16_t v7; 
  int v8; 
  uint16_t *v9; 
  int16_t v10; 
  int v11; 
  uint16_t *v12; 
  int16_t v13; 
  int v14; 
  int16_t v15; 
  int v16; 
  uint16_t *v17; 
  int result; 
  int v19; 
  unsigned int j; 
  int *v21; 

  v2 = a1 + 4096;
  v3 = a1 + 0x2000;
  v21 = dword_C0040524;
  v4 = a1 + 12288;
  if ( dword_C0041540 < a2 )
  {
    for ( i = 2 * dword_C0041538; ; i = v19 )
    {
      memset(dword_C0040344, 0, i);
      sub_C0044573(1);
      sub_C0054811((char *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C0040344)));
      sub_C0044573(0);
      v6 = dword_C0041540;
      dword_C0041540 += dword_C0041538;
      v19 = 2 * dword_C0041538;
      memcpy((char *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C0040524 ))+ 2 * v6, dword_C0040344, 2 * dword_C0041538);
      if ( dword_C0041540 >= a2 )
        break;
    }
    v3 = a1 + 0x2000;
    v4 = a1 + 12288;
  }
  if ( a2 != 0 )
  {
    for ( j = a2; j != 0; --j )
    {
      sub_C00548C9();
      *a1 += *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21 ))* (uint16_t)word_C004254C / 127;
      a1[1] += *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21 ))* (uint16_t)word_C0042550 / 127;
      a1 += 2;
      v7 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21 ))* (uint16_t)word_C0042554 / 127;
      v8 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21));
      *v2 += v7;
      v9 = v2 + 1;
      *v9 += v7;
      v2 = v9 + 1;
      v10 = v8 * (uint16_t)word_C0042558 / 127;
      v11 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21));
      *v3 += v10;
      v12 = v3 + 1;
      v13 = v11 * (uint16_t)word_C004255C / 127;
      v14 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21));
      *v12 += v13;
      v3 = v12 + 1;
      v15 = v14 * (uint16_t)word_C0042560 / 127;
      v16 = *(int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)(v21));
      *v4 += v15;
      v17 = v4 + 1;
      v21 = (int *)(uintptr_t)sg_host_ptr((uintptr_t)(((char *)(uintptr_t)sg_host_ptr((uintptr_t)(v21 ))+ 2)));
      *v17 += v16 * (uint16_t)word_C0042564 / 127;
      v4 = v17 + 1;
    }
  }
  dword_C0041540 -= a2;
  result = 2 * dword_C0041540;
  memcpy(dword_C0040524, (char *)(uintptr_t)sg_host_ptr((uintptr_t)(dword_C0040524 ))+ 2 * a2, 2 * dword_C0041540);
  return result;
}
/* public C API */

uint32_t sg_boot(void) {
    ControlDispatcher(0,0,0,0); ControlDispatcher(1,0,0,0); ControlDispatcher(2,0,0,0);
    if (ControlDispatcher(27,0,0,0) != 1) return 0;
    return 1;
}
void sg_set_rate(int rate) { sub_C00429F8(5, 0, 0); (void)rate; }
void sg_open(int rate) {
    sub_C0044699(rate);
    sub_C004306E(17, 5);
    sub_C004306E(17, 0x20);
    sub_C004A11D(1);
}
void sg_send_short(uint32_t packed) {
    sub_C004306E(0x60, (int)packed);
    sub_C0043109();
}
void sg_send_long(const uint8_t* data, uint32_t size) {
    if (size > 0x00100000u) return;
    uint8_t* sbuf = g_arena + 0x01D00000u;
    if (size) memcpy(sbuf, data, size);
    uint32_t hdr = (uint32_t)(uintptr_t)(g_arena + 0x01F01000u);
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)hdr ))= (uint32_t)(uintptr_t)sbuf;
    *(uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(hdr + 4) ))= size;
    sub_C004306E(0x61, (int)hdr);
    sub_C0043109();
}
int sg_process_events(void) { return sub_C0043109(); }
int sg_render_host(uint32_t* request) {
    uint32_t state[2]; state[0]=0; state[1]=1;
    return sub_C00470F9((int)(uintptr_t)state, (uint32_t)(uintptr_t)request);
}
int sg_render_host_planes(int16_t* out, uint32_t frames) {
    uint32_t base = (uint32_t)(uintptr_t)(g_arena + 0x01F02000u);
    uint32_t* state = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)base));
    uint32_t* req = (uint32_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(base + 0x100u)));
    int16_t* planes = (int16_t *)(uintptr_t)sg_host_ptr((uintptr_t)((uintptr_t)(g_arena + 0x01F10000u)));
    state[0]=0; state[1]=1;
    req[0]=0; req[1]=frames; req[2]=0; req[3]=(uint32_t)(uintptr_t)planes; req[4]=0;
    memset(planes, 0, 4u * 4096u * sizeof(int16_t));
    int rc = sub_C00470F9((int)base, base + 0x100u);
    if (out) {
        for (uint32_t p = 0; p < 4; ++p)
            memcpy(out + (size_t)p * frames * 2u, planes + (size_t)p * 4096u, (size_t)frames * 2u * sizeof(int16_t));
    }
    return rc;
}
uint32_t sg_route_mask(void) {
    uint32_t mask = 0;
    for (uint32_t ch = 0; ch < 16; ++ch) if (sub_C005164E(ch) == 0) mask |= 1u << ch;
    return mask;
}
