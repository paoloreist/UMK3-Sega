/* AUTO-GENERATED static C. See generate_actions74.py and ACTION74_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions74_instructions;
static void render_nz(uint32_t value,unsigned n){
 uint32_t mask=n==1?255u:n==2?65535u:0xffffffffu;value&=mask;
 g_cpu.SR&=(uint16_t)~15u;
 if(!value)g_cpu.SR|=4;
 if(value&(n==1?128u:n==2?32768u:0x80000000u))g_cpu.SR|=8;
}
static void render_arith(uint32_t a,uint32_t b,uint32_t value,unsigned n,int add,int cmp){
 uint32_t mask=n==1?255u:n==2?65535u:0xffffffffu,sign=n==1?128u:n==2?32768u:0x80000000u;
 uint32_t r=value&mask;uint16_t x=g_cpu.SR&16;
 int carry=add?((uint64_t)a+b>mask):(b>a);
 int overflow=add?((~(a^b)&(a^r)&sign)!=0):(((a^b)&(a^r)&sign)!=0);
 g_cpu.SR&=(uint16_t)~31u;
 if(!r)g_cpu.SR|=4;if(r&sign)g_cpu.SR|=8;if(overflow)g_cpu.SR|=2;
 if(carry)g_cpu.SR|=1;
 if(cmp)g_cpu.SR|=x;else if(carry)g_cpu.SR|=16;
}

static const unsigned pcs[]={0xb37e,0xb384,0xb396,0x113c2,0x113c6,0x113cc,0x113d2,0x113d4,0x113dc,0x113e0,0x113e4,0x113ea,0x113f0,0x113f4,0x113fc,0x11400,0x11406,0x1140c,0x11412,0x11414,0x11416,0x1141a,0x1141e,0x15bd8,0x15bdc,0x15bde,0x15be2,0x15be8,0x1605a,0x1605c,0x17b06,0x17b0a,0x17b10,0x17cde,0x17ce2,0x17ce8,0x17cfa,0x17d00,0x17d06,0x17d0a,0x17d0c,0x17d10,0x17d16,0x17d1c,0x17da6,0x17dac,0x17db0,0x17db4,0x17dba,0x18596,0x1859c,0x185a4,0x185a8,0x185ac,0x185b0,0x185b4,0x1872e,0x18730,0x18bb6,0x18bb8,0x18bbe,0x18bc2,0x18d08,0x18d0e,0x18d10,0x18d16,0x18d1c,0x18d22,0x18d28,0x18d2a,0x18d2e,0x18d30,0x18d34,0x18d3a,0x18d40,0x18d46,0x18d48,0x18d4e,0x18d50,0x18d52,0x18d58,0x18d70,0x18d72,0x18d78,0x18d7e,0x18d84,0x18d86,0x18d8a,0x18d8c,0x18d90,0x18d96,0x18d9c,0x19c0c,0x19c10,0x19c14,0x19c18,0x19c1e,0x19c22,0x19cf0,0x19cf2,0x19cf6,0x19cfc,0x1a176,0x1a178,0x1a17c,0x1a180,0x1a186,0x1a18a,0x1a18c,0x1a192,0x1a194,0x1a19a,0x1a1b4,0x1a1ba,0x1a1be,0x1a1c0,0x1a1c4,0x1a1ca,0x1a1d0,0x1a1d4,0x1a1d6,0x1a1da,0x1a1e0,0x1a1e4,0x1a1ea,0x1a3e2,0x1a3e8,0x1a3ec,0x1a3f2,0x1a3f8,0x1a3fe,0x1a404,0x1a40a,0x1a410,0x1a414,0x1a416,0x1a41a,0x1a420,0x1a58a,0x1a590,0x1a596,0x1a59c,0x1a59e,0x1a5a4,0x1a5a8,0x1a5ae,0x1a5b4,0x1a5ba,0x1a5be,0x1a5c0,0x1a5c4,0x1a5ca,0x1a67c,0x1a682,0x1a688,0x1a68c,0x1a692,0x1a6d6,0x1a6d8,0x1a6de,0x1a6e0,0x1a6e2,0x1a6e6,0x1a6e8,0x1a708,0x1a70a,0x1a70e,0x23be6,0x23bec,0x23bf0,0x23bf2,0x23bf6,0x23bfc,0x23c00,0x23c02,0x23c06,0x23c0c,0x23c12,0x23c18,0x23c1e,0x23c24,0x23c26,0x23c2c,0x23c32,0x23c38,0x23c3e,0x23c44,0x23c46,0x23c4c,0x23c4e,0x23c54,0x23c5a,0x23c60,0x23c66,0x23c68,0x23c6a,0x23c70,0x23c74,0x23c76,0x23c7a,0x23c80,0x23c86,0x23cbe,0x23cc4,0x23cca,0x23cce,0x23cd2,0x23cd4,0x23cda,0x23ce0,0x23ce6,0x23cec,0x23cee,0x23cf0,0x23cf6,0x23cf8,0x23cfc,0x23d02,0x23d06,0x23d08,0x23d0e,0x23d12,0x23d16,0x23d18,0x23d1c,0x23d22,0x23d28,0x23d2a,0x23d2c,0x23d32,0x23d34,0x23f7c,0x243cc,0x24b0a,0x25466,0x25550,0x25676,0x2567a,0x25680,0x25686,0x25688,0x2568c,0x2568e,0x25692,0x25698,0x2569a,0x256a0,0x25706,0x2570a,0x2570c,0x25710,0x25714,0x25716,0x2571a,0x25720,0x25722,0x25728,0x2572c,0x25732,0x25738,0x2573c,0x2573e,0x25742,0x25748,0x25a94,0x25a9a,0x25a9e,0x25aa4,0x25aa8,0x25aae,0x25ab4,0x25ab6,0x25ab8,0x25abe,0x25ac4,0x25aca,0x25acc,0x25ad2,0x25ad6,0x25ad8,0x25adc,0x25ae2,0x263ae,0x280d2,0x280d4,0x281e6,0x281e8,0x281ee,0x281f0,0x281f2,0x281f8,0x281fa,0x281fc,0x28592,0x28594,0x2859a,0x2859e,0x28b30,0x28b34,0x28b38,0x28c50,0x28c52,0x28c58,0x28c5e,0x28c62,0x28c64,0x28c68,0x28c6c,0x28c6e,0x28c70,0x28c76,0x28c78,0x29cfc,0x29cfe,0x29d04,0x29d0a,0x29d0e,0x29d10,0x29d12,0x29d18,0x29d1e,0x29d24,0x29d26,0x29d2c,0x29d2e,0x29d32,0x29d34,0x29d38,0x29d3e,0x29d48,0x29d4e,0x29d52,0x29d58,0x29d5a,0x29d60,0x29dde,0x29de0,0x29de2,0x29de6,0x29dec,0x29df2,0x29df4,0x29dfa,0x29dfe,0x29e00,0x29e06,0x29e08,0x29e0e,0x29e14,0x29e16,0x29e1c,0x29e1e,0x29e24,0x29e2a,0x29e2e,0x29e30,0x29e34,0x29e3a,0x29e40,0x29e46,0x29e4c,0x29e4e,0x29e52,0x29e54,0x29e58,0x29e5e,0x2a2d6,0x2a2d8,0x2a2da,0x2a2e0,0x2a2e6,0x2a2ec,0x2a2f2,0x2a2f8,0x2a302,0x2a306,0x2a308,0x2a30c,0x2a312,0x2a314,0x2a31a,0x2a320,0x2a326,0x2a328,0x2a32e,0x2a334,0x2a336,0x2a33c,0x2a33e,0x2a340,0x2a342,0x2a348,0x2a352,0x2a358,0x2a35a,0x2a35e,0x2a362,0x2a366,0x2a36a,0x2a36e,0x2a372,0x2a378,0x2a37e,0x2a388,0x2a38a,0x2a390,0x2a396,0x2a39a,0x2a39c,0x2a3a0,0x2a3a6,0x2a3a8,0x2a3ae,0x2a3b6,0x2a3b8,0x2a3ba,0x2a3c0,0x2a3c4,0x2a3cc,0x2a3d0,0x2a3d6,0x2a3d8,0x2a3de,0x2b0d8,0x2b0da,0x2b0de,0x2b0e4,0x2b0e8,0x2b0ea,0x2b0ee,0x2b0f4,0x2b0f6,0x2b0f8,0x2b0fe,0x2b102,0x2b108,0x2b10a,0x2b10e,0x2b112,0x2b116,0x2b11a,0x2b11c,0x2b122,0x2b124,0x2b126,0x2b128,0x2b12e,0x2b138,0x2b13c,0x2b13e,0x2b144,0x2b146,0x2b148,0x2b14c,0x2b14e,0x2b152,0x2b158,0x2b15a,0x2b15c,0x2b162,0x2b164,0x2b168,0x2b16a,0x2b170,0x2b174,0x2b178,0x2b17c,0x2b17e,0x2b182,0x2b188,0x2b190,0x2b192,0x2b194,0x2b19a,0x2b19e,0x2b1a6,0x2b1aa,0x2b1ae,0x2b1b0,0x2b1b6,0x2b810,0x2b812,0x2b818,0x2b81e,0x2b822,0x2b826,0x2b82a,0x2b82c,0x2b830,0x2bb1e,0x2da8e,0x2da90,0x2da92,0x2da98,0x2da9a,0x2df8c,0x2df92,0x2df98,0x2df9a,0x2dfa0,0x2dfa6,0x2dfac,0x2dfae,0x2dfb4,0x2dfba,0x2dfc0,0x2dfc2,0x2dfc4,0x2dfc6,0x2dfcc,0x2dfce,0x2dfd4,0x2dfda,0x2dfe0,0x2dfe6,0x2dfec,0x2dff2,0x2dffa,0x2dffc,0x2e002,0x2e006,0x2e008,0x2e00e,0x2e010,0x2e012,0x2e028,0x2e02e,0x2e032,0x2e038,0x2e03c,0x2e040,0x2e046,0x2e048,0x2e04e,0x2e050,0x2e052,0x2e056,0x2e05c,0x2e062,0x2e068,0x2e06e,0x2e074,0x2e10e,0x2e114,0x2e11a,0x2e11c,0x2e122,0x2e128,0x2e12e,0x2e134,0x2e13c,0x2e13e,0x2e144,0x2e148,0x2e14e,0x2e152,0x2e154,0x2e158,0x2e15c,0x2e162,0x2e166,0x2e16a,0x2e170,0x2e176,0x2e178,0x2e17a,0x2e180,0x2e186,0x2e18a,0x2e18e,0x2e194,0x2e19a,0x2e1a0,0x2e1a6,0x2e1ac,0x2e1ae,0x2e1b0,0x2e1b6,0x2e1bc,0x2e1c2,0x2e1c8,0x2e1cc,0x2e1ce,0x2e1d2,0x2e206,0x2e208,0x2e20e,0x2e212,0x2e214,0x2e216,0x2e218,0x2e21e,0x2e224,0x2e228,0x2e22e,0x2e234,0x2e23a,0x2e23e,0x2e244,0x2e24a,0x2e24c,0x2e252,0x2e25c,0x2e262,0x2e264,0x2e26a,0x2e26c,0x2e270,0x2e272,0x2e276,0x2e27c,0x2e4c0,0x2e4c6,0x2e4ca,0x2e4cc,0x2e4d2,0x2e4d8,0x2e4de,0x2e4e4,0x2e4ea,0x2e4f0,0x2e4f6,0x2e4f8,0x2e4fe,0x2e504,0x2e50a,0x2e510,0x2e516,0x2e51c,0x2e522,0x2e528,0x2e52e,0x2e530,0x2e536,0x2e53c,0x2e540,0x2e542,0x2e546,0x2e54c,0x2e552,0x2e554,0x2e556,0x2e55c,0x2e55e,0x2e562,0x2e568,0x2e56c,0x2e570,0x2e572,0x2e574,0x2e57a,0x2e57c,0x2e580,0x2e584,0x2e588,0x2e58c,0x2e590,0x2e594,0x2e598,0x2e59c,0x2e59e,0x2e5a0,0x2e5a4,0x2e5a8,0x2e5aa,0x2e5ac,0x2e5b0,0x2e5b8,0x2e5be,0x2e5c4,0x2e5c6,0x2e5cc,0x2e5ce,0x2e5d4,0x2e5d8,0x2e5da,0x2e5dc,0x2e5e2,0x2e5e8,0x2e5ec,0x2e5f2,0x2e5f8,0x2e5fe,0x2e604,0x2e614,0x2e616,0x2e61c,0x2e61e,0x2e624,0x2e626,0x2e628,0x2e62c,0x2e62e,0x2e632,0x2e638,0x2eab4,0x2eaba,0x2eac0,0x2eac6,0x2eacc,0x2ead6,0x2eadc,0x2eae0,0x2eae4,0x2eae6,0x2eaec,0x2eaee,0x2eaf2,0x2eaf6,0x2eaf8,0x2eafe,0x2eb04,0x2eb06,0x2eb0c,0x2eb0e,0x2eb10,0x2eb16,0x2eb18,0x2eb1a,0x2eb1c,0x2eb22,0x2eb28,0x2eb2a,0x2eb30,0x2eb36,0x2eb3a,0x2eb3c,0x2eb42,0x2eb44,0x2eb4a,0x2eb50,0x2eb54,0x2eb56,0x2eb5a,0x2eb60,0x2eb86,0x2eb8c,0x2eb92,0x2eb94,0x2eb9a,0x2eb9e,0x2eba4,0x2eba6,0x2ebac,0x2ebb2,0x2ebb8,0x2f7de,0x2f7e4,0x2f7e8,0x2f7ee,0x2f7f0,0x2f7f6,0x2f7fa,0x2f800,0x2f806,0x2f80c,0x2f814,0x2f81c,0x2f81e,0x2f824,0x2f82a,0x2f830,0x2f834,0x2f83a,0x2f83e,0x2f842,0x2f844,0x2f846,0x2f848,0x2f84a,0x2f84c,0x2f84e,0x2f854,0x2f85a,0x2f85e,0x2f864,0x2f86c,0x2f874,0x2f878,0x2f87c,0x2f87e,0x2f884,0x2f886,0x2f88a,0x2f88c,0x2f892,0x2f898,0x2f89c,0x2f8a0,0x2f8a2,0x2f8a4,0x2f8a8,0x2f8aa,0x2f8ac,0x2f8ae,0x2f8b2,0x2f8b8,0x2f8bc,0x2f8c4,0x2f8c8,0x2f8ca,0x2f8cc,0x2f8ce,0x2f8d2,0x2f8d8,0x2f8dc,0x2f8de,0x2f8e2,0x2f8e8,0x2f8ee,0x2f8f2,0x2f8f4,0x2f8f8,0x2f8fa,0x2f900,0x2f902,0x2f908,0x2f90a,0x2f910,0x2f914,0x2f91a,0x30912,0x30918,0x3091a,0x3091e,0x30920,0x30924,0x3092a,0x3092c,0x30932,0x30938,0x3093a,0x3093e,0x30940,0x30944,0x3094a,0x30954,0x3095a,0x3095c,0x30962,0x30964,0x30968,0x3096a,0x3096e,0x30974,0x30976,0x30978,0x3097e,0x30980,0x3130e,0x31312,0x31314,0x31318,0x3131a,0x3131e,0x31324,0x31326,0x3132c,0x31332,0x31334,0x3133a,0x31340,0x31344,0x31346,0x3134a,0x3134c,0x31350,0x31356,0x31360,0x31364,0x31366,0x3136c,0x31372,0x31374,0x3137a,0x3137c,0x3137e,0x31384,0x31386,0x31560,0x31564,0x31566,0x3156c,0x3156e,0x31572,0x31574,0x31578,0x3157e,0x31580,0x31584,0x31586,0x3158a,0x31590,0x31592,0x31598,0x3159a,0x3159e,0x315a0,0x315a4,0x315aa,0x315b4,0x315b8,0x315ba,0x315c0,0x315c2,0x31632,0x31638,0x3163a,0x31640,0x31642,0x31646,0x31648,0x3164c,0x31652,0x31658,0x3165e,0x31660,0x31666,0x31742,0x31748,0x3174a,0x3174c,0x3174e,0x31754,0x3175a,0x31760,0x31766,0x31768,0x3176c,0x3176e,0x31772,0x31778,0x3177e,0x31782,0x31788,0x3178c,0x31792,0x31798,0x3179a,0x317a0,0x317a6,0x317aa,0x317ac,0x317b2,0x317b8,0x317be,0x317c4,0x317c8,0x317ca,0x317ce,0x317d4,0x317da,0x317e0,0x32d38,0x33502,0x33506,0x3350c,0x33516,0x3351c,0x3351e,0x33524,0x33526,0x33528,0x3352a,0x33530,0x33536,0x33538,0x3353e,0x33546,0x3354a,0x3354c,0x33552,0x33554,0x33556,0x3355a,0x3355c,0x33560,0x33566,0x3356a,0x3356e,0x33570,0x33572,0x33578,0x3357c,0x33584,0x33588,0x3358c,0x33590,0x33598,0x3359e,0x335a4,0x335b4,0x335ba,0x335c0,0x335c6,0x335cc,0x335ce,0x335d4,0x335d6,0x335dc,0x3d268,0x3d26a,0x3d26e,0x3d270,0x3d274,0x3d276,0x3d278,0x3d27a,0x3d27e,0x3d280,0x3d286,0x3d28c,0x3d28e,0x3d294,0x3d298,0x3d29e,0x3d2a0,0x3d2a6,0x3d2a8,0x3d2aa,0x3d2ac,0x3d2b0,0x3dd42,0x3dd46,0x3dd48,0x3dd4c,0x4659a,0x4659c,0x465a0,0x465a6,0x465a8,0x465ae,0x465b0,0x4ba22,0x4ba28,0x4ba2a,0x4ba30,0x4ba34,0x4ba36,0x4f36c,0x4f372,0x4f376,0x4f37a,0x4f37c,0x4f37e,0x4f382,0x4f388,0x4f38c,0x4f390,0x4f392,0x4f396,0x4f5e6,0x4f5ea,0x4f5f0,0x4f5f2,0x4f5f6,0x4f5fa,0x4f5fc,0x4f602,0x4f604,0x4f60a,0x4f60e,0x56876,0x5687c,0x56882,0x56888,0x5688c,0x5688e,0x56892,0x56898,0x5689a,0x568a0,0x568a6,0x568ac,0x568b2,0x568b4,0x568ba,0x568c0,0x568c4,0x568c6,0x568cc,0x568ea,0x568f0,0x568f6,0x568fc,0x56900,0x56902,0x56a52,0x56a58,0x56a5e,0x56a64,0x56a66,0x56a6c,0x56a86,0x56a8c,0x56a94,0x56a9c,0x56aa2,0x56aa6,0x56aaa,0x56ab0,0x56ab6,0x56ab8,0x56abe,0x56ac2,0x56ac8,0x56aca,0x56ace,0x56ad0,0x56ad6,0x56ad8,0x56ada,0x56ade,0x56ae0,0x56ae4,0x56aea,0x56aec,0x56aee,0x56af2,0x56af4,0x56af6,0x56afc,0x56b00,0x56b06,0x56b0c,0x56b0e,0x56b16,0x56b1e,0x56b22,0x56b28,0x56b2e,0x56b34,0x56b3a,0x56b40,0x56b46,0x56b4c,0x56b50,0x56b56,0x56b58,0x56b5c,0x56b62,0x56b68,0x56b6c,0x56b6e,0x56b74,0x56b7a,0x56b80,0x56b82,0x56b84,0x56b8c,0x56b90,0x56b92,0x56b96,0x56b9c,0x56b9e,0x56ba2,0x56ba8,0x56baa,0x56bae,0x56bb0,0x56bb4,0x56bb8,0x56bba,0x56bc0,0x56bc2,0x56bc4,0x56bc8,0x56bcc,0x56bd0,0x56bd6,0x56bdc,0x56be2,0x56be8,0x56bee,0x56bf0,0x56bf6,0x56bf8,0x56bfe,0x56c04,0x56c06,0x56c10,0x56c16,0x56c18,0x56c1c,0x56c1e,0x56c22,0x56c3a,0x56c3c,0x56c42,0x56c46,0x56c48,0x56c4c,0x56c52,0x56c54,0x56c5a,0x56c5e,0x56c60,0x56c64,0x56c6a,0x56c6c,0x56c72,0x56c76,0x56c78,0x56c7c,0x56c82,0x56c84,0x56c8a,0x56c8e,0x56c90,0x56c94,0x56c9a,0x56c9c,0x56ca2,0x56ca6,0x56ca8,0x56cac,0x56cb2,0x56cb4,0x56cba,0x56cbe,0x56cc0,0x56cc4,0x56cca,0x56ccc,0x56cd2,0x56cd6,0x56cd8,0x56cdc,0x56ce2,0x56ce4,0x56cea,0x56cee,0x56cf0,0x56cf4,0x56cfa,0x56cfc,0x56d02,0x56d06,0x56d08,0x56d0c,0x56d12,0x56d14,0x56d1a,0x56d1c,0x56d22,0x56d28,0x56d2e,0x56d34,0x56d3a,0x56d42,0x56d4a,0x56d4c,0x56d52,0x56d5a,0x56d60,0x56d62,0x56d68,0x56d6e,0x56d74,0x56d7c,0x56d84,0x56d88,0x56d8e,0x56d90,0x56d94,0x56d9a,0x56d9c,0x56da2,0x56daa,0x56db2,0x56db4,0x56db6,0x56db8,0x56dbe,0x56dc2,0x56dc8,0x56dce,0x56dd0,0x56dda,0x56de0,0x56de2,0x56de8,0x56dee,0x56df4,0x56dfa,0x56dfc,0x56e06,0x56e0c,0x56e0e,0x56e14,0x56e1a,0x56e20,0x56e26,0x56e28,0x56e32,0x56e38,0x56e3a,0x56e40,0x56e46,0x56e4c,0x56e52,0x56e54,0x56e5e,0x56e64,0x56e6a,0x56e70,0x56e72,0x56e7a,0x56e82,0x56e88,0x56e8e,0x56e94,0x56e9a,0x56e9e,0x56ea4,0x56eaa,0x56eb0,0x56eb2,0x56eb8,0x56ebe,0x56ec0,0x56ec8,0x56ed0,0x56ed6,0x56edc,0x56ee2,0x56ee8,0x56eee,0x56ef4,0x56efa,0x56f00,0x56f02,0x56f08,0x56f0a,0x56f10,0x56f12,0x56f1a,0x56f22,0x56f28,0x56f2e,0x56f34,0x56f3a,0x56f40,0x56f46,0x56f4c,0x56f52,0x56f58,0x56f5a,0x56f60,0x56f62,0x56f68,0x56f6a,0x56f72,0x56f7a,0x56f80,0x56f86,0x56f8c,0x56f92,0x56f98,0x56f9e,0x56fa4,0x56faa,0x56fac,0x56fb2,0x56fb4,0x56fba,0x56fbc,0x56fc4,0x56fcc,0x56fd2,0x56fd8,0x56fde,0x56fe4,0x56fea,0x56ff0,0x56ff6,0x56ffc,0x57002,0x57004,0x5700a,0x57054,0x57056,0x5705c,0x57062,0x57064,0x57066,0x5706c,0x57072,0x57078,0x5707e,0x57086,0x5708c,0x5708e,0x57094,0x5709c,0x5709e,0x570a0,0x570a6,0x570a8,0x570ac,0x570b2,0x570b8,0x570be,0x570c6,0x570cc,0x570ce,0x570d4,0x570d8,0x570de,0x570e4,0x570e6,0x570e8,0x570ec,0x570f0,0x570f8,0x570fa,0x570fc,0x57102,0x57104,0x57108,0x5710c,0x57112,0x57118,0x5711a,0x5711c,0x5711e,0x57122,0x5712a,0x57132,0x5713a,0x5713e,0x57140,0x57146,0x57148,0x5714e,0x57150,0x57156,0x57158,0x5715e,0x57160,0x57166,0x5716a,0x5716c};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions74_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x113dc:return 2;case 0x113e4:return 2;case 0x113ea:return 2;case 0x113fc:return 2;case 0x11400:return 2;case 0x1141e:return 3;case 0x17b06:return 2;case 0x17b0a:return 2;case 0x17cde:return 2;case 0x17d16:return 2;case 0x17dac:return 2;case 0x185a8:return 2;case 0x18bb8:return 2;case 0x18bc2:return 2;case 0x18d08:return 2;case 0x18d10:return 2;case 0x18d16:return 2;case 0x18d22:return 2;case 0x18d3a:return 2;case 0x18d40:return 2;case 0x18d48:return 2;case 0x18d52:return 2;case 0x18d72:return 2;case 0x18d78:return 2;case 0x18d7e:return 2;case 0x18d96:return 2;case 0x19c0c:return 2;case 0x19c14:return 2;case 0x19cf0:return 2;case 0x19cfc:return 2;case 0x1a176:return 2;case 0x1a17c:return 2;case 0x1a18c:return 2;case 0x1a1b4:return 2;case 0x1a1e0:return 2;case 0x1a3e2:return 2;case 0x1a3ec:return 2;case 0x1a3f8:return 2;case 0x1a404:return 2;case 0x1a58a:return 2;case 0x1a596:return 2;case 0x1a59e:return 2;case 0x1a5a4:return 2;case 0x1a5ae:return 2;case 0x1a682:return 2;case 0x1a6e8:return 3;case 0x23c12:return 2;case 0x23c1e:return 2;case 0x23c26:return 2;case 0x23c32:return 2;case 0x23c38:return 2;case 0x23c3e:return 2;case 0x23c46:return 2;case 0x23c4e:return 2;case 0x23c80:return 2;case 0x23cd4:return 2;case 0x23ce0:return 2;case 0x23ce6:return 2;case 0x23d08:return 2;case 0x23d1c:return 2;case 0x23d22:return 2;case 0x25676:return 2;case 0x25680:return 2;case 0x2569a:return 2;case 0x25706:return 2;case 0x25722:return 2;case 0x25728:return 2;case 0x2572c:return 2;case 0x25a94:return 2;case 0x25a9a:return 2;case 0x25aae:return 2;case 0x25ab6:return 2;case 0x280d4:return 2;case 0x281f2:return 2;case 0x28594:return 2;case 0x2859e:return 3;case 0x28c52:return 2;case 0x28c58:return 2;case 0x28c64:return 2;case 0x29cfe:return 2;case 0x29d04:return 2;case 0x29d12:return 2;case 0x29d1e:return 2;case 0x29d26:return 2;case 0x29d48:return 2;case 0x29d5a:return 2;case 0x29dec:return 2;case 0x29df4:return 2;case 0x29e00:return 2;case 0x29e08:return 2;case 0x29e16:return 2;case 0x29e3a:return 2;case 0x29e46:return 2;case 0x2a2da:return 2;case 0x2a2e6:return 2;case 0x2a2f2:return 2;case 0x2a314:return 2;case 0x2a320:return 2;case 0x2a328:return 2;case 0x2a336:return 2;case 0x2a342:return 2;case 0x2a352:return 2;case 0x2a378:return 2;case 0x2a38a:return 2;case 0x2a3a8:return 2;case 0x2a3ba:return 2;case 0x2a3d8:return 2;case 0x2b0da:return 2;case 0x2b0f8:return 2;case 0x2b102:return 2;case 0x2b10a:return 2;case 0x2b11c:return 2;case 0x2b128:return 2;case 0x2b138:return 2;case 0x2b13e:return 2;case 0x2b170:return 2;case 0x2b194:return 2;case 0x2b1b0:return 2;case 0x2b812:return 2;case 0x2b81e:return 2;case 0x2bb1e:return 2;case 0x2df92:return 2;case 0x2df9a:return 2;case 0x2dfa6:return 2;case 0x2dfae:return 2;case 0x2dfba:return 2;case 0x2dfc6:return 2;case 0x2dfce:return 2;case 0x2dfe6:return 2;case 0x2dfec:return 2;case 0x2dffc:return 2;case 0x2e008:return 2;case 0x2e032:return 2;case 0x2e040:return 2;case 0x2e048:return 2;case 0x2e056:return 2;case 0x2e05c:return 2;case 0x2e062:return 2;case 0x2e06e:return 2;case 0x2e114:return 2;case 0x2e11c:return 2;case 0x2e128:return 2;case 0x2e12e:return 2;case 0x2e13e:return 2;case 0x2e16a:return 2;case 0x2e170:return 2;case 0x2e17a:return 2;case 0x2e194:return 2;case 0x2e19a:return 2;case 0x2e1a6:return 2;case 0x2e208:return 2;case 0x2e212:return 3;case 0x2e218:return 2;case 0x2e25c:return 2;case 0x2e4c0:return 2;case 0x2e4cc:return 2;case 0x2e4d2:return 2;case 0x2e4d8:return 2;case 0x2e4e4:return 2;case 0x2e4f0:return 2;case 0x2e4f8:return 2;case 0x2e4fe:return 2;case 0x2e504:return 2;case 0x2e50a:return 2;case 0x2e510:return 2;case 0x2e516:return 2;case 0x2e54c:return 2;case 0x2e562:return 2;case 0x2e5b8:return 2;case 0x2e5be:return 2;case 0x2e5c4:return 3;case 0x2e5c6:return 2;case 0x2e5ce:return 2;case 0x2e5dc:return 2;case 0x2e5ec:return 2;case 0x2e5fe:return 2;case 0x2e616:return 2;case 0x2eaba:return 2;case 0x2ead6:return 2;case 0x2eae0:return 2;case 0x2eae6:return 2;case 0x2eaee:return 2;case 0x2eaf8:return 2;case 0x2eafe:return 2;case 0x2eb10:return 2;case 0x2eb30:return 2;case 0x2eb3c:return 2;case 0x2eb44:return 2;case 0x2eb4a:return 2;case 0x2eb8c:return 2;case 0x2eb94:return 2;case 0x2eb9e:return 2;case 0x2eba6:return 2;case 0x2ebb2:return 2;case 0x2f7e8:return 2;case 0x2f7f0:return 2;case 0x2f7fa:return 2;case 0x2f800:return 2;case 0x2f806:return 2;case 0x2f81e:return 2;case 0x2f824:return 2;case 0x2f834:return 2;case 0x2f84e:return 2;case 0x2f85e:return 2;case 0x2f878:return 2;case 0x2f87e:return 2;case 0x2f88c:return 2;case 0x2f892:return 2;case 0x2f8aa:return 2;case 0x2f902:return 2;case 0x2f91a:return 3;case 0x30912:return 2;case 0x3092c:return 2;case 0x30932:return 2;case 0x30954:return 2;case 0x3095c:return 2;case 0x3130e:return 2;case 0x31326:return 2;case 0x3132c:return 2;case 0x31334:return 2;case 0x3133a:return 2;case 0x31340:return 2;case 0x31360:return 2;case 0x31366:return 2;case 0x3136c:return 2;case 0x31374:return 2;case 0x31560:return 2;case 0x31566:return 2;case 0x31592:return 2;case 0x315b4:return 2;case 0x315ba:return 2;case 0x31658:return 2;case 0x31660:return 2;case 0x31748:return 2;case 0x3174e:return 2;case 0x31782:return 2;case 0x3178c:return 2;case 0x31792:return 2;case 0x3179a:return 2;case 0x317a0:return 2;case 0x317aa:return 3;case 0x317da:return 2;case 0x33516:return 2;case 0x3351e:return 2;case 0x33538:return 2;case 0x33572:return 2;case 0x335c0:return 2;case 0x335c6:return 2;case 0x335ce:return 2;case 0x335d6:return 2;case 0x3d26e:return 3;case 0x3d280:return 2;case 0x3d28e:return 2;case 0x3d29e:return 3;case 0x3d2a0:return 2;case 0x3d2b0:return 3;case 0x3dd46:return 3;case 0x3dd4c:return 3;case 0x465a8:return 2;case 0x465b0:return 3;case 0x4ba36:return 3;case 0x4f396:return 3;case 0x5687c:return 2;case 0x5689a:return 2;case 0x568a6:return 2;case 0x568b4:return 2;case 0x568ba:return 2;case 0x568c6:return 2;case 0x568f0:return 2;case 0x56902:return 2;case 0x56a86:return 2;case 0x56ab8:return 2;case 0x56ac2:return 2;case 0x56ad0:return 2;case 0x56af6:return 2;case 0x56b46:return 2;case 0x56b50:return 2;case 0x56b5c:return 2;case 0x56b62:return 2;case 0x56b6e:return 2;case 0x56b74:return 2;case 0x56b92:return 2;case 0x56bba:return 2;case 0x56bd0:return 2;case 0x56bd6:return 2;case 0x56be8:return 2;case 0x56bf0:return 2;case 0x56c10:return 2;case 0x56c3c:return 2;case 0x56c54:return 2;case 0x56c6c:return 2;case 0x56c84:return 2;case 0x56c9c:return 2;case 0x56cb4:return 2;case 0x56ccc:return 2;case 0x56ce4:return 2;case 0x56cfc:return 2;case 0x56d14:return 2;case 0x56d1c:return 2;case 0x56d28:return 2;case 0x56d4c:return 2;case 0x56d5a:return 2;case 0x56d62:return 2;case 0x56d88:return 2;case 0x56d94:return 2;case 0x56dda:return 2;case 0x56de2:return 2;case 0x56e06:return 2;case 0x56e0e:return 2;case 0x56e32:return 2;case 0x56e3a:return 2;case 0x56e5e:return 2;case 0x56e6a:return 2;case 0x56eb2:return 2;case 0x56eb8:return 2;case 0x56f02:return 2;case 0x56f08:return 3;case 0x56f0a:return 2;case 0x56f5a:return 2;case 0x56f60:return 3;case 0x56f62:return 2;case 0x56fac:return 2;case 0x56fb2:return 3;case 0x56fb4:return 2;case 0x57004:return 2;case 0x5700a:return 3;case 0x5705c:return 2;case 0x57064:return 3;case 0x57066:return 2;case 0x5706c:return 2;case 0x57072:return 2;case 0x57078:return 2;case 0x57086:return 2;case 0x5708e:return 2;case 0x570ac:return 2;case 0x570b2:return 2;case 0x570b8:return 2;case 0x570c6:return 2;case 0x570ce:return 2;case 0x5713e:return 3;case 0x5716c:return 3;default:return 0;}}
int umk3_native_actions74_step(unsigned pc){if(pc<0xb37e||pc>0x5716c)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0xb37e: { next=0xb384;
if(memcmp(g_rom+pc,"\x4d\xf9\x00\x00\xb9\xd4",6))return 0;
g_cpu.A[6]=0xb9d4u;
slot=0;break;}
case 0xb384: { next=0xb386;
if(memcmp(g_rom+pc,"\x60\x16",2))return 0;
next=(1)?0xb39cu:next;
slot=1;break;}
case 0xb396: { next=0xb39c;
if(memcmp(g_rom+pc,"\x4d\xf9\x00\x00\xbc\x34",6))return 0;
g_cpu.A[6]=0xbc34u;
slot=2;break;}
case 0x113c2: { next=0x113c6;
if(memcmp(g_rom+pc,"\x48\xe7\xff\xfe",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[6]);
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[4]);
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[7]);
base-=4;
m68k_write32(base,g_cpu.D[6]);
base-=4;
m68k_write32(base,g_cpu.D[5]);
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=3;break;}
case 0x113c6: { next=0x113cc;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x9f\x70",6))return 0;
uint32_t value=m68k_read16(0xff9f70u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=4;break;}
case 0x113cc: { next=0x113d2;
if(memcmp(g_rom+pc,"\xb0\x79\x00\xff\x9f\x70",6))return 0;
uint32_t b=m68k_read16(0xff9f70u);
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=5;break;}
case 0x113d2: { next=0x113d4;
if(memcmp(g_rom+pc,"\x67\xf8",2))return 0;
next=((g_cpu.SR&4)!=0)?0x113ccu:next;
slot=6;break;}
case 0x113d4: { next=0x113dc;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x44\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8144u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=7;break;}
case 0x113dc: { next=0x113e0;
if(memcmp(g_rom+pc,"\x61\x00\x06\x7a",4))return 0;
uint32_t target=0x11a58u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x113e0u);
next=target;
slot=8;break;}
case 0x113e0: { next=0x113e4;
if(memcmp(g_rom+pc,"\x48\xe7\xff\xfe",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[6]);
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[4]);
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[7]);
base-=4;
m68k_write32(base,g_cpu.D[6]);
base-=4;
m68k_write32(base,g_cpu.D[5]);
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=9;break;}
case 0x113e4: { next=0x113ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0d\x0c",6))return 0;
uint32_t target=0x10d0cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x113eau);
next=target;
slot=10;break;}
case 0x113ea: { next=0x113f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x1d\xcc",6))return 0;
uint32_t target=0x51dccu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x113f0u);
next=target;
slot=11;break;}
case 0x113f0: { next=0x113f4;
if(memcmp(g_rom+pc,"\x4c\xdf\x7f\xff",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.D[4]=m68k_read32(base);
base+=4;
g_cpu.D[5]=m68k_read32(base);
base+=4;
g_cpu.D[6]=m68k_read32(base);
base+=4;
g_cpu.D[7]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[4]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[6]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=12;break;}
case 0x113f4: { next=0x113fc;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=13;break;}
case 0x113fc: { next=0x11400;
if(memcmp(g_rom+pc,"\x61\x00\x05\xfc",4))return 0;
uint32_t target=0x119fau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x11400u);
next=target;
slot=14;break;}
case 0x11400: { next=0x11406;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xfb\x36",6))return 0;
uint32_t target=0x4fb36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x11406u);
next=target;
slot=15;break;}
case 0x11406: { next=0x1140c;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x26",6))return 0;
g_cpu.A[0]=0xff0026u;
slot=16;break;}
case 0x1140c: { next=0x11412;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[1]=0xff00a6u;
slot=17;break;}
case 0x11412: { next=0x11414;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=18;break;}
case 0x11414: { next=0x11416;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=19;break;}
case 0x11416: { next=0x1141a;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x11414u;
slot=20;break;}
case 0x1141a: { next=0x1141e;
if(memcmp(g_rom+pc,"\x4c\xdf\x7f\xff",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.D[4]=m68k_read32(base);
base+=4;
g_cpu.D[5]=m68k_read32(base);
base+=4;
g_cpu.D[6]=m68k_read32(base);
base+=4;
g_cpu.D[7]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[4]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[6]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=21;break;}
case 0x1141e: { next=0x11420;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=22;break;}
case 0x15bd8: { next=0x15bdc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x15be8u;
slot=23;break;}
case 0x15bdc: { next=0x15bde;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=24;break;}
case 0x15bde: { next=0x15be2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=25;break;}
case 0x15be2: { next=0x15be8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xfe",6))return 0;
next=0x1e5feu;
slot=26;break;}
case 0x15be8: { next=0x15bee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=27;break;}
case 0x1605a: { next=0x1605c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=28;break;}
case 0x1605c: { next=0x16062;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x01\x5b\xc2",6))return 0;
uint32_t value=0x15bc2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=29;break;}
case 0x17b06: { next=0x17b0a;
if(memcmp(g_rom+pc,"\x61\x00\x02\x9e",4))return 0;
uint32_t target=0x17da6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17b0au);
next=target;
slot=30;break;}
case 0x17b0a: { next=0x17b10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x60\x5a",6))return 0;
uint32_t target=0x1605au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17b10u);
next=target;
slot=31;break;}
case 0x17b10: { next=0x17b16;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5b\xd8",6))return 0;
next=0x15bd8u;
slot=32;break;}
case 0x17cde: { next=0x17ce2;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x8c",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17ce2u);
next=target;
slot=33;break;}
case 0x17ce2: { next=0x17ce8;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xe0",6))return 0;
uint32_t b=0xe0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=34;break;}
case 0x17ce8: { next=0x17cea;
if(memcmp(g_rom+pc,"\x65\x10",2))return 0;
next=((g_cpu.SR&1)!=0)?0x17cfau:next;
slot=35;break;}
case 0x17cfa: { next=0x17d00;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[2]=value;
slot=36;break;}
case 0x17d00: { next=0x17d06;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[3]=value;
slot=37;break;}
case 0x17d06: { next=0x17d0a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x17d16u;
slot=38;break;}
case 0x17d0a: { next=0x17d0c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=39;break;}
case 0x17d0c: { next=0x17d10;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x17d10: { next=0x17d16;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x52\x96",6))return 0;
next=0x15296u;
slot=41;break;}
case 0x17d16: { next=0x17d1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x82",6))return 0;
uint32_t target=0x16282u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17d1cu);
next=target;
slot=42;break;}
case 0x17d1c: { next=0x17d20;
if(memcmp(g_rom+pc,"\x64\x00\xd3\x86",4))return 0;
next=((g_cpu.SR&1)==0)?0x150a4u:next;
slot=43;break;}
case 0x17da6: { next=0x17dac;
if(memcmp(g_rom+pc,"\x23\xdf\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=44;break;}
case 0x17dac: { next=0x17db0;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xc0",4))return 0;
uint32_t target=0x1886eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17db0u);
next=target;
slot=45;break;}
case 0x17db0: { next=0x17db4;
if(memcmp(g_rom+pc,"\x64\x00\x09\x82",4))return 0;
next=((g_cpu.SR&1)==0)?0x18734u:next;
slot=46;break;}
case 0x17db4: { next=0x17dba;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=47;break;}
case 0x17dba: { next=0x17dbe;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=48;break;}
case 0x18596: { next=0x1859c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x01",6))return 0;
uint32_t value=0x101u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=49;break;}
case 0x1859c: { next=0x1859e;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x185a4u:next;
slot=50;break;}
case 0x185a4: { next=0x185a8;
if(memcmp(g_rom+pc,"\x48\xe7\x40\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=51;break;}
case 0x185a8: { next=0x185ac;
if(memcmp(g_rom+pc,"\x61\x00\x03\xc2",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x185acu);
next=target;
slot=52;break;}
case 0x185ac: { next=0x185b0;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x02",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=53;break;}
case 0x185b0: { next=0x185b4;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=54;break;}
case 0x185b4: { next=0x185b8;
if(memcmp(g_rom+pc,"\x62\x00\x01\x78",4))return 0;
next=((g_cpu.SR&5)==0)?0x1872eu:next;
slot=55;break;}
case 0x1872e: { next=0x18730;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=56;break;}
case 0x18730: { next=0x18734;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x2c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=57;break;}
case 0x18bb6: { next=0x18bb8;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=58;break;}
case 0x18bb8: { next=0x18bbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18bbeu);
next=target;
slot=59;break;}
case 0x18bbe: { next=0x18bc2;
if(memcmp(g_rom+pc,"\x65\x00\x01\x02",4))return 0;
next=((g_cpu.SR&1)!=0)?0x18cc2u:next;
slot=60;break;}
case 0x18bc2: { next=0x18bc6;
if(memcmp(g_rom+pc,"\x4e\xba\xd1\x6a",4))return 0;
uint32_t target=0x15d2eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18bc6u);
next=target;
slot=61;break;}
case 0x18d08: { next=0x18d0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x98",6))return 0;
uint32_t target=0x1f198u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d0eu);
next=target;
slot=62;break;}
case 0x18d0e: { next=0x18d10;
if(memcmp(g_rom+pc,"\x70\x27",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x27;
render_nz(g_cpu.D[0],4);
slot=63;break;}
case 0x18d10: { next=0x18d16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d16u);
next=target;
slot=64;break;}
case 0x18d16: { next=0x18d1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xf6",6))return 0;
uint32_t target=0x28bf6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d1cu);
next=target;
slot=65;break;}
case 0x18d1c: { next=0x18d22;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x05",6))return 0;
uint32_t value=0x5u & 0xffffffffu;
g_cpu.A[1]=value;
slot=66;break;}
case 0x18d22: { next=0x18d28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d28u);
next=target;
slot=67;break;}
case 0x18d28: { next=0x18d2a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=68;break;}
case 0x18d2a: { next=0x18d2e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18d3au;
slot=69;break;}
case 0x18d2e: { next=0x18d30;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=70;break;}
case 0x18d30: { next=0x18d34;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=71;break;}
case 0x18d34: { next=0x18d3a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=72;break;}
case 0x18d3a: { next=0x18d40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d40u);
next=target;
slot=73;break;}
case 0x18d40: { next=0x18d46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x5c",6))return 0;
uint32_t target=0x1635cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d46u);
next=target;
slot=74;break;}
case 0x18d46: { next=0x18d48;
if(memcmp(g_rom+pc,"\x65\x12",2))return 0;
next=((g_cpu.SR&1)!=0)?0x18d5au:next;
slot=75;break;}
case 0x18d48: { next=0x18d4e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d4eu);
next=target;
slot=76;break;}
case 0x18d4e: { next=0x18d50;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=77;break;}
case 0x18d50: { next=0x18d52;
if(memcmp(g_rom+pc,"\x70\x90",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x90;
render_nz(g_cpu.D[0],4);
slot=78;break;}
case 0x18d52: { next=0x18d58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d58u);
next=target;
slot=79;break;}
case 0x18d58: { next=0x18d5a;
if(memcmp(g_rom+pc,"\x60\x16",2))return 0;
next=(1)?0x18d70u:next;
slot=80;break;}
case 0x18d70: { next=0x18d72;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=81;break;}
case 0x18d72: { next=0x18d78;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d78u);
next=target;
slot=82;break;}
case 0x18d78: { next=0x18d7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d7eu);
next=target;
slot=83;break;}
case 0x18d7e: { next=0x18d84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d84u);
next=target;
slot=84;break;}
case 0x18d84: { next=0x18d86;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=85;break;}
case 0x18d86: { next=0x18d8a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18d96u;
slot=86;break;}
case 0x18d8a: { next=0x18d8c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=87;break;}
case 0x18d8c: { next=0x18d90;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=88;break;}
case 0x18d90: { next=0x18d96;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=89;break;}
case 0x18d96: { next=0x18d9c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xec",6))return 0;
uint32_t target=0x28becu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d9cu);
next=target;
slot=90;break;}
case 0x18d9c: { next=0x18da0;
if(memcmp(g_rom+pc,"\x60\x00\x19\x64",4))return 0;
next=(1)?0x1a702u:next;
slot=91;break;}
case 0x19c0c: { next=0x19c10;
if(memcmp(g_rom+pc,"\x61\x00\x00\xe2",4))return 0;
uint32_t target=0x19cf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19c10u);
next=target;
slot=92;break;}
case 0x19c10: { next=0x19c14;
if(memcmp(g_rom+pc,"\x64\x00\x0a\xfc",4))return 0;
next=((g_cpu.SR&1)==0)?0x1a70eu:next;
slot=93;break;}
case 0x19c14: { next=0x19c18;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xfe",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19c18u);
next=target;
slot=94;break;}
case 0x19c18: { next=0x19c1e;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x70",6))return 0;
uint32_t b=0x70u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=95;break;}
case 0x19c1e: { next=0x19c22;
if(memcmp(g_rom+pc,"\x62\x00\x0a\xe8",4))return 0;
next=((g_cpu.SR&5)==0)?0x1a708u:next;
slot=96;break;}
case 0x19c22: { next=0x19c28;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x60\x70",6))return 0;
next=0x16070u;
slot=97;break;}
case 0x19cf0: { next=0x19cf2;
if(memcmp(g_rom+pc,"\x61\x34",2))return 0;
uint32_t target=0x19d26u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19cf2u);
next=target;
slot=98;break;}
case 0x19cf2: { next=0x19cf6;
if(memcmp(g_rom+pc,"\x65\x00\xff\xf8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x19cecu:next;
slot=99;break;}
case 0x19cf6: { next=0x19cfc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x9d\x06",6))return 0;
uint32_t value=0x19d06u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=100;break;}
case 0x19cfc: { next=0x19d00;
if(memcmp(g_rom+pc,"\x61\x00\x09\xd8",4))return 0;
uint32_t target=0x1a6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19d00u);
next=target;
slot=101;break;}
case 0x1a176: { next=0x1a178;
if(memcmp(g_rom+pc,"\x61\x14",2))return 0;
uint32_t target=0x1a18cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a178u);
next=target;
slot=102;break;}
case 0x1a178: { next=0x1a17c;
if(memcmp(g_rom+pc,"\x64\x00\x05\x94",4))return 0;
next=((g_cpu.SR&1)==0)?0x1a70eu:next;
slot=103;break;}
case 0x1a17c: { next=0x1a180;
if(memcmp(g_rom+pc,"\x61\x00\x05\x96",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a180u);
next=target;
slot=104;break;}
case 0x1a180: { next=0x1a186;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x8a",6))return 0;
uint32_t b=0x8au & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=105;break;}
case 0x1a186: { next=0x1a18a;
if(memcmp(g_rom+pc,"\x62\x00\x05\x80",4))return 0;
next=((g_cpu.SR&5)==0)?0x1a708u:next;
slot=106;break;}
case 0x1a18a: { next=0x1a18c;
if(memcmp(g_rom+pc,"\x60\x28",2))return 0;
next=(1)?0x1a1b4u:next;
slot=107;break;}
case 0x1a18c: { next=0x1a192;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x9d\x26",6))return 0;
uint32_t target=0x19d26u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a192u);
next=target;
slot=108;break;}
case 0x1a192: { next=0x1a194;
if(memcmp(g_rom+pc,"\x65\x0c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1a1a0u:next;
slot=109;break;}
case 0x1a194: { next=0x1a19a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\xf4",6))return 0;
uint32_t value=0x1f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=110;break;}
case 0x1a19a: { next=0x1a1a0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x89\xae",6))return 0;
next=0x289aeu;
slot=111;break;}
case 0x1a1b4: { next=0x1a1ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a1bau);
next=target;
slot=112;break;}
case 0x1a1ba: { next=0x1a1be;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a1cau;
slot=113;break;}
case 0x1a1be: { next=0x1a1c0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=114;break;}
case 0x1a1c0: { next=0x1a1c4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=115;break;}
case 0x1a1c4: { next=0x1a1ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe8\x3a",6))return 0;
next=0x1e83au;
slot=116;break;}
case 0x1a1ca: { next=0x1a1d0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[2]=value;
slot=117;break;}
case 0x1a1d0: { next=0x1a1d4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a1e0u;
slot=118;break;}
case 0x1a1d4: { next=0x1a1d6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=119;break;}
case 0x1a1d6: { next=0x1a1da;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=120;break;}
case 0x1a1da: { next=0x1a1e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5d\xe8",6))return 0;
next=0x15de8u;
slot=121;break;}
case 0x1a1e0: { next=0x1a1e4;
if(memcmp(g_rom+pc,"\x61\x00\x05\x32",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a1e4u);
next=target;
slot=122;break;}
case 0x1a1e4: { next=0x1a1ea;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=123;break;}
case 0x1a1ea: { next=0x1a1ee;
if(memcmp(g_rom+pc,"\x65\x00\xf5\x32",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1971eu:next;
slot=124;break;}
case 0x1a3e2: { next=0x1a3e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a3e8u);
next=target;
slot=125;break;}
case 0x1a3e8: { next=0x1a3ec;
if(memcmp(g_rom+pc,"\x65\x00\xfe\x72",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a25cu:next;
slot=126;break;}
case 0x1a3ec: { next=0x1a3f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a3f2u);
next=target;
slot=127;break;}
case 0x1a3f2: { next=0x1a3f8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x02",6))return 0;
uint32_t value=0x30002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=128;break;}
case 0x1a3f8: { next=0x1a3fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xe6",6))return 0;
uint32_t target=0x281e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a3feu);
next=target;
slot=129;break;}
case 0x1a3fe: { next=0x1a404;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=130;break;}
case 0x1a404: { next=0x1a40a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a40au);
next=target;
slot=131;break;}
case 0x1a40a: { next=0x1a410;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x1c",6))return 0;
uint32_t value=0x3001cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=132;break;}
case 0x1a410: { next=0x1a414;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a420u;
slot=133;break;}
case 0x1a414: { next=0x1a416;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=134;break;}
case 0x1a416: { next=0x1a41a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=135;break;}
case 0x1a41a: { next=0x1a420;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=136;break;}
case 0x1a420: { next=0x1a424;
if(memcmp(g_rom+pc,"\x60\x00\x02\xe0",4))return 0;
next=(1)?0x1a702u:next;
slot=137;break;}
case 0x1a58a: { next=0x1a590;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a590u);
next=target;
slot=138;break;}
case 0x1a590: { next=0x1a596;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[3]=value;
slot=139;break;}
case 0x1a596: { next=0x1a59c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a59cu);
next=target;
slot=140;break;}
case 0x1a59c: { next=0x1a59e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=141;break;}
case 0x1a59e: { next=0x1a5a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a5a4u);
next=target;
slot=142;break;}
case 0x1a5a4: { next=0x1a5a8;
if(memcmp(g_rom+pc,"\x61\x00\x00\xd6",4))return 0;
uint32_t target=0x1a67cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a5a8u);
next=target;
slot=143;break;}
case 0x1a5a8: { next=0x1a5ae;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=144;break;}
case 0x1a5ae: { next=0x1a5b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a5b4u);
next=target;
slot=145;break;}
case 0x1a5b4: { next=0x1a5ba;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x1c",6))return 0;
uint32_t value=0x4001cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=146;break;}
case 0x1a5ba: { next=0x1a5be;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a5cau;
slot=147;break;}
case 0x1a5be: { next=0x1a5c0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=148;break;}
case 0x1a5c0: { next=0x1a5c4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=149;break;}
case 0x1a5c4: { next=0x1a5ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=150;break;}
case 0x1a5ca: { next=0x1a5ce;
if(memcmp(g_rom+pc,"\x60\x00\x01\x36",4))return 0;
next=(1)?0x1a702u:next;
slot=151;break;}
case 0x1a67c: { next=0x1a682;
if(memcmp(g_rom+pc,"\x23\xdf\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=152;break;}
case 0x1a682: { next=0x1a688;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a688u);
next=target;
slot=153;break;}
case 0x1a688: { next=0x1a68c;
if(memcmp(g_rom+pc,"\x65\x00\xff\x5e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a5e8u:next;
slot=154;break;}
case 0x1a68c: { next=0x1a692;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=155;break;}
case 0x1a692: { next=0x1a696;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=156;break;}
case 0x1a6d6: { next=0x1a6d8;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=157;break;}
case 0x1a6d8: { next=0x1a6de;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\x2e",6))return 0;
uint32_t value=m68k_read16(0xff012eu);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=158;break;}
case 0x1a6de: { next=0x1a6e0;
if(memcmp(g_rom+pc,"\xd2\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[1]=value;
slot=159;break;}
case 0x1a6e0: { next=0x1a6e2;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=160;break;}
case 0x1a6e2: { next=0x1a6e6;
if(memcmp(g_rom+pc,"\x30\x36\x08\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=161;break;}
case 0x1a6e6: { next=0x1a6e8;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=162;break;}
case 0x1a6e8: { next=0x1a6ea;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=163;break;}
case 0x1a708: { next=0x1a70a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=164;break;}
case 0x1a70a: { next=0x1a70e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x2c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=165;break;}
case 0x1a70e: { next=0x1a714;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x87\x34",6))return 0;
next=0x18734u;
slot=166;break;}
case 0x23be6: { next=0x23bec;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x8u & 0xffffffffu;
g_cpu.A[2]=value;
slot=167;break;}
case 0x23bec: { next=0x23bf0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23bfcu;
slot=168;break;}
case 0x23bf0: { next=0x23bf2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=169;break;}
case 0x23bf2: { next=0x23bf6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=170;break;}
case 0x23bf6: { next=0x23bfc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xbe",6))return 0;
next=0x23cbeu;
slot=171;break;}
case 0x23bfc: { next=0x23c00;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23c0cu;
slot=172;break;}
case 0x23c00: { next=0x23c02;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=173;break;}
case 0x23c02: { next=0x23c06;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=174;break;}
case 0x23c06: { next=0x23c0c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xfc",6))return 0;
next=0x23cfcu;
slot=175;break;}
case 0x23c0c: { next=0x23c12;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x09",6))return 0;
uint32_t value=0x9u & 0xffffffffu;
g_cpu.A[2]=value;
slot=176;break;}
case 0x23c12: { next=0x23c18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c18u);
next=target;
slot=177;break;}
case 0x23c18: { next=0x23c1e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=178;break;}
case 0x23c1e: { next=0x23c24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c24u);
next=target;
slot=179;break;}
case 0x23c24: { next=0x23c26;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=180;break;}
case 0x23c26: { next=0x23c2c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c2cu);
next=target;
slot=181;break;}
case 0x23c2c: { next=0x23c32;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x0c",6))return 0;
uint32_t value=0x8000cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=182;break;}
case 0x23c32: { next=0x23c38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c38u);
next=target;
slot=183;break;}
case 0x23c38: { next=0x23c3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc2",6))return 0;
uint32_t target=0x293c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c3eu);
next=target;
slot=184;break;}
case 0x23c3e: { next=0x23c44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xee",6))return 0;
uint32_t target=0x280eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c44u);
next=target;
slot=185;break;}
case 0x23c44: { next=0x23c46;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=186;break;}
case 0x23c46: { next=0x23c4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c4cu);
next=target;
slot=187;break;}
case 0x23c4c: { next=0x23c4e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=188;break;}
case 0x23c4e: { next=0x23c54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c54u);
next=target;
slot=189;break;}
case 0x23c54: { next=0x23c5a;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfc\x80\x00",6))return 0;
uint32_t value=0xfffc8000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=190;break;}
case 0x23c5a: { next=0x23c60;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=191;break;}
case 0x23c60: { next=0x23c66;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=192;break;}
case 0x23c66: { next=0x23c68;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=193;break;}
case 0x23c68: { next=0x23c6a;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=194;break;}
case 0x23c6a: { next=0x23c70;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x46",6))return 0;
uint32_t value=0x46u & 0xffffffffu;
g_cpu.A[1]=value;
slot=195;break;}
case 0x23c70: { next=0x23c74;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23c80u;
slot=196;break;}
case 0x23c74: { next=0x23c76;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=197;break;}
case 0x23c76: { next=0x23c7a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=198;break;}
case 0x23c7a: { next=0x23c80;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=199;break;}
case 0x23c80: { next=0x23c86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c86u);
next=target;
slot=200;break;}
case 0x23c86: { next=0x23c8a;
if(memcmp(g_rom+pc,"\x60\x00\x2f\x80",4))return 0;
next=(1)?0x26c08u:next;
slot=201;break;}
case 0x23cbe: { next=0x23cc4;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfc\x00\x00",6))return 0;
uint32_t value=0xfffc0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=202;break;}
case 0x23cc4: { next=0x23cca;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=203;break;}
case 0x23cca: { next=0x23cce;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=204;break;}
case 0x23cce: { next=0x23cd2;
if(memcmp(g_rom+pc,"\x21\x41\x00\x04",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=205;break;}
case 0x23cd2: { next=0x23cd4;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=206;break;}
case 0x23cd4: { next=0x23cda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23cdau);
next=target;
slot=207;break;}
case 0x23cda: { next=0x23ce0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=208;break;}
case 0x23ce0: { next=0x23ce6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23ce6u);
next=target;
slot=209;break;}
case 0x23ce6: { next=0x23cec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23cecu);
next=target;
slot=210;break;}
case 0x23cec: { next=0x23cee;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=211;break;}
case 0x23cee: { next=0x23cf0;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=212;break;}
case 0x23cf0: { next=0x23cf6;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=213;break;}
case 0x23cf6: { next=0x23cf8;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=214;break;}
case 0x23cf8: { next=0x23cfc;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=215;break;}
case 0x23cfc: { next=0x23d02;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=216;break;}
case 0x23d02: { next=0x23d06;
if(memcmp(g_rom+pc,"\x21\x41\x00\x04",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=217;break;}
case 0x23d06: { next=0x23d08;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=218;break;}
case 0x23d08: { next=0x23d0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d0eu);
next=target;
slot=219;break;}
case 0x23d0e: { next=0x23d12;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=220;break;}
case 0x23d12: { next=0x23d16;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=221;break;}
case 0x23d16: { next=0x23d18;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=222;break;}
case 0x23d18: { next=0x23d1c;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xec",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x23d06u:next;
slot=223;break;}
case 0x23d1c: { next=0x23d22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d22u);
next=target;
slot=224;break;}
case 0x23d22: { next=0x23d28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d28u);
next=target;
slot=225;break;}
case 0x23d28: { next=0x23d2a;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=226;break;}
case 0x23d2a: { next=0x23d2c;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=227;break;}
case 0x23d2c: { next=0x23d32;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=228;break;}
case 0x23d32: { next=0x23d34;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=229;break;}
case 0x23d34: { next=0x23d38;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=230;break;}
case 0x23f7c: { next=0x23f80;
if(memcmp(g_rom+pc,"\x60\x00\x2c\x8a",4))return 0;
next=(1)?0x26c08u:next;
slot=231;break;}
case 0x243cc: { next=0x243d0;
if(memcmp(g_rom+pc,"\x60\x00\x28\x3a",4))return 0;
next=(1)?0x26c08u:next;
slot=232;break;}
case 0x24b0a: { next=0x24b0e;
if(memcmp(g_rom+pc,"\x60\x00\x20\xd0",4))return 0;
next=(1)?0x26bdcu:next;
slot=233;break;}
case 0x25466: { next=0x2546a;
if(memcmp(g_rom+pc,"\x60\x00\x17\xa0",4))return 0;
next=(1)?0x26c08u:next;
slot=234;break;}
case 0x25550: { next=0x25554;
if(memcmp(g_rom+pc,"\x60\x00\x16\xb6",4))return 0;
next=(1)?0x26c08u:next;
slot=235;break;}
case 0x25676: { next=0x2567a;
if(memcmp(g_rom+pc,"\x61\x00\x17\x28",4))return 0;
uint32_t target=0x26da0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2567au);
next=target;
slot=236;break;}
case 0x2567a: { next=0x25680;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=237;break;}
case 0x25680: { next=0x25686;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25686u);
next=target;
slot=238;break;}
case 0x25686: { next=0x25688;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=239;break;}
case 0x25688: { next=0x2568c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25698u;
slot=240;break;}
case 0x2568c: { next=0x2568e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=241;break;}
case 0x2568e: { next=0x25692;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=242;break;}
case 0x25692: { next=0x25698;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=243;break;}
case 0x25698: { next=0x2569a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=244;break;}
case 0x2569a: { next=0x256a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256a0u);
next=target;
slot=245;break;}
case 0x256a0: { next=0x256a4;
if(memcmp(g_rom+pc,"\x60\x00\x15\x92",4))return 0;
next=(1)?0x26c34u:next;
slot=246;break;}
case 0x25706: { next=0x2570a;
if(memcmp(g_rom+pc,"\x61\x00\x16\x98",4))return 0;
uint32_t target=0x26da0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2570au);
next=target;
slot=247;break;}
case 0x2570a: { next=0x2570c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=248;break;}
case 0x2570c: { next=0x25710;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=249;break;}
case 0x25710: { next=0x25714;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25720u;
slot=250;break;}
case 0x25714: { next=0x25716;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=251;break;}
case 0x25716: { next=0x2571a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=252;break;}
case 0x2571a: { next=0x25720;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6d\xee",6))return 0;
next=0x26deeu;
slot=253;break;}
case 0x25720: { next=0x25722;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=254;break;}
case 0x25722: { next=0x25728;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25728u);
next=target;
slot=255;break;}
case 0x25728: { next=0x2572c;
if(memcmp(g_rom+pc,"\x61\x00\x16\x4e",4))return 0;
uint32_t target=0x26d78u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2572cu);
next=target;
slot=256;break;}
case 0x2572c: { next=0x25732;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb8\x66",6))return 0;
uint32_t target=0x1b866u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25732u);
next=target;
slot=257;break;}
case 0x25732: { next=0x25738;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x21",6))return 0;
uint32_t value=0x40021u & 0xffffffffu;
g_cpu.A[1]=value;
slot=258;break;}
case 0x25738: { next=0x2573c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25748u;
slot=259;break;}
case 0x2573c: { next=0x2573e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=260;break;}
case 0x2573e: { next=0x25742;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=261;break;}
case 0x25742: { next=0x25748;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=262;break;}
case 0x25748: { next=0x2574c;
if(memcmp(g_rom+pc,"\x60\x00\x16\xe2",4))return 0;
next=(1)?0x26e2cu:next;
slot=263;break;}
case 0x25a94: { next=0x25a9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a9au);
next=target;
slot=264;break;}
case 0x25a9a: { next=0x25a9e;
if(memcmp(g_rom+pc,"\x61\x00\x13\x96",4))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a9eu);
next=target;
slot=265;break;}
case 0x25a9e: { next=0x25aa4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x19",6))return 0;
uint32_t value=0x619u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=266;break;}
case 0x25aa4: { next=0x25aa8;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=267;break;}
case 0x25aa8: { next=0x25aae;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xad\x92",6))return 0;
uint32_t value=0x1ad92u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=268;break;}
case 0x25aae: { next=0x25ab4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25ab4u);
next=target;
slot=269;break;}
case 0x25ab4: { next=0x25ab6;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=270;break;}
case 0x25ab6: { next=0x25ab8;
if(memcmp(g_rom+pc,"\x61\x2e",2))return 0;
uint32_t target=0x25ae6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25ab8u);
next=target;
slot=271;break;}
case 0x25ab8: { next=0x25abe;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=272;break;}
case 0x25abe: { next=0x25ac4;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=273;break;}
case 0x25ac4: { next=0x25aca;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x70\x00",6))return 0;
uint32_t value=0x7000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=274;break;}
case 0x25aca: { next=0x25acc;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=275;break;}
case 0x25acc: { next=0x25ad2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=276;break;}
case 0x25ad2: { next=0x25ad6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25ae2u;
slot=277;break;}
case 0x25ad6: { next=0x25ad8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=278;break;}
case 0x25ad8: { next=0x25adc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=279;break;}
case 0x25adc: { next=0x25ae2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=280;break;}
case 0x25ae2: { next=0x25ae6;
if(memcmp(g_rom+pc,"\x60\x00\x11\x24",4))return 0;
next=(1)?0x26c08u:next;
slot=281;break;}
case 0x263ae: { next=0x263b2;
if(memcmp(g_rom+pc,"\x60\x00\x0a\x7c",4))return 0;
next=(1)?0x26e2cu:next;
slot=282;break;}
case 0x280d2: { next=0x280d4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=283;break;}
case 0x280d4: { next=0x280d8;
if(memcmp(g_rom+pc,"\x4e\xba\x00\x36",4))return 0;
uint32_t target=0x2810cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x280d8u);
next=target;
slot=284;break;}
case 0x281e6: { next=0x281e8;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=285;break;}
case 0x281e8: { next=0x281ee;
if(memcmp(g_rom+pc,"\x02\x80\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=286;break;}
case 0x281ee: { next=0x281f0;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=287;break;}
case 0x281f0: { next=0x281f2;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=288;break;}
case 0x281f2: { next=0x281f8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x281f8u);
next=target;
slot=289;break;}
case 0x281f8: { next=0x281fa;
if(memcmp(g_rom+pc,"\x53\x80",2))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=290;break;}
case 0x281fa: { next=0x281fc;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=291;break;}
case 0x281fc: { next=0x28202;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x81\xa4",6))return 0;
next=0x281a4u;
slot=292;break;}
case 0x28592: { next=0x28594;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=293;break;}
case 0x28594: { next=0x2859a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2859au);
next=target;
slot=294;break;}
case 0x2859a: { next=0x2859e;
if(memcmp(g_rom+pc,"\x2d\x8d\x08\x46",4))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (70)),(uint32_t)(value));
render_nz(value,4);
slot=295;break;}
case 0x2859e: { next=0x285a0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=296;break;}
case 0x28b30: { next=0x28b34;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=297;break;}
case 0x28b34: { next=0x28b38;
if(memcmp(g_rom+pc,"\x02\x47\xfb\xff",4))return 0;
uint32_t b=0xfbffu & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=298;break;}
case 0x28b38: { next=0x28b3c;
if(memcmp(g_rom+pc,"\x60\x00\x00\xe2",4))return 0;
next=(1)?0x28c1cu:next;
slot=299;break;}
case 0x28c50: { next=0x28c52;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=300;break;}
case 0x28c52: { next=0x28c58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28c58u);
next=target;
slot=301;break;}
case 0x28c58: { next=0x28c5e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28c5eu);
next=target;
slot=302;break;}
case 0x28c5e: { next=0x28c62;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x10",4))return 0;
uint32_t b=0x610u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=303;break;}
case 0x28c62: { next=0x28c64;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x28c6cu:next;
slot=304;break;}
case 0x28c64: { next=0x28c68;
if(memcmp(g_rom+pc,"\x61\x00\x01\x64",4))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28c68u);
next=target;
slot=305;break;}
case 0x28c68: { next=0x28c6c;
if(memcmp(g_rom+pc,"\x65\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&1)!=0)?0x28c50u:next;
slot=306;break;}
case 0x28c6c: { next=0x28c6e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=307;break;}
case 0x28c6e: { next=0x28c70;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=308;break;}
case 0x28c70: { next=0x28c76;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=309;break;}
case 0x28c76: { next=0x28c78;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=310;break;}
case 0x28c78: { next=0x28c7c;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=311;break;}
case 0x29cfc: { next=0x29cfe;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=312;break;}
case 0x29cfe: { next=0x29d04;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d04u);
next=target;
slot=313;break;}
case 0x29d04: { next=0x29d0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d0au);
next=target;
slot=314;break;}
case 0x29d0a: { next=0x29d0e;
if(memcmp(g_rom+pc,"\x65\x00\x00\x58",4))return 0;
next=((g_cpu.SR&1)!=0)?0x29d64u:next;
slot=315;break;}
case 0x29d0e: { next=0x29d10;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=316;break;}
case 0x29d10: { next=0x29d12;
if(memcmp(g_rom+pc,"\x72\x24",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[1],4);
slot=317;break;}
case 0x29d12: { next=0x29d18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d18u);
next=target;
slot=318;break;}
case 0x29d18: { next=0x29d1e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[1]=value;
slot=319;break;}
case 0x29d1e: { next=0x29d24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d24u);
next=target;
slot=320;break;}
case 0x29d24: { next=0x29d26;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=321;break;}
case 0x29d26: { next=0x29d2c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d2cu);
next=target;
slot=322;break;}
case 0x29d2c: { next=0x29d2e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=323;break;}
case 0x29d2e: { next=0x29d32;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29d3eu;
slot=324;break;}
case 0x29d32: { next=0x29d34;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=325;break;}
case 0x29d34: { next=0x29d38;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=326;break;}
case 0x29d38: { next=0x29d3e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=327;break;}
case 0x29d3e: { next=0x29d48;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x9d\xde\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x29ddeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=328;break;}
case 0x29d48: { next=0x29d4e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d4eu);
next=target;
slot=329;break;}
case 0x29d4e: { next=0x29d52;
if(memcmp(g_rom+pc,"\x2d\x88\x08\x08",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=330;break;}
case 0x29d52: { next=0x29d58;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x04\x00\x3e",6))return 0;
uint32_t value=0x604u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=331;break;}
case 0x29d58: { next=0x29d5a;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=332;break;}
case 0x29d5a: { next=0x29d60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d60u);
next=target;
slot=333;break;}
case 0x29d60: { next=0x29d64;
if(memcmp(g_rom+pc,"\x60\x00\x3d\x2c",4))return 0;
next=(1)?0x2da8eu:next;
slot=334;break;}
case 0x29dde: { next=0x29de0;
if(memcmp(g_rom+pc,"\x70\x3a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3a;
render_nz(g_cpu.D[0],4);
slot=335;break;}
case 0x29de0: { next=0x29de2;
if(memcmp(g_rom+pc,"\x72\x16",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[1],4);
slot=336;break;}
case 0x29de2: { next=0x29de6;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=337;break;}
case 0x29de6: { next=0x29dec;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x15",6))return 0;
uint32_t value=0x15u & 0xffffffffu;
g_cpu.A[1]=value;
slot=338;break;}
case 0x29dec: { next=0x29df2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29df2u);
next=target;
slot=339;break;}
case 0x29df2: { next=0x29df4;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=340;break;}
case 0x29df4: { next=0x29dfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd6\x8e",6))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29dfau);
next=target;
slot=341;break;}
case 0x29dfa: { next=0x29dfe;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=342;break;}
case 0x29dfe: { next=0x29e00;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=343;break;}
case 0x29e00: { next=0x29e06;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e06u);
next=target;
slot=344;break;}
case 0x29e06: { next=0x29e08;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=345;break;}
case 0x29e08: { next=0x29e0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e0eu);
next=target;
slot=346;break;}
case 0x29e0e: { next=0x29e14;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0b\x00\x00",6))return 0;
uint32_t value=0xb0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=347;break;}
case 0x29e14: { next=0x29e16;
if(memcmp(g_rom+pc,"\x72\x04",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[1],4);
slot=348;break;}
case 0x29e16: { next=0x29e1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e1cu);
next=target;
slot=349;break;}
case 0x29e1c: { next=0x29e1e;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=350;break;}
case 0x29e1e: { next=0x29e24;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x17",6))return 0;
uint32_t value=0x17u & 0xffffffffu;
g_cpu.A[3]=value;
slot=351;break;}
case 0x29e24: { next=0x29e2a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x03",6))return 0;
uint32_t value=0x3u & 0xffffffffu;
g_cpu.A[2]=value;
slot=352;break;}
case 0x29e2a: { next=0x29e2e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29e3au;
slot=353;break;}
case 0x29e2e: { next=0x29e30;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=354;break;}
case 0x29e30: { next=0x29e34;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=355;break;}
case 0x29e34: { next=0x29e3a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=356;break;}
case 0x29e3a: { next=0x29e40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e40u);
next=target;
slot=357;break;}
case 0x29e40: { next=0x29e46;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x15",6))return 0;
uint32_t value=0x15u & 0xffffffffu;
g_cpu.A[1]=value;
slot=358;break;}
case 0x29e46: { next=0x29e4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e4cu);
next=target;
slot=359;break;}
case 0x29e4c: { next=0x29e4e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=360;break;}
case 0x29e4e: { next=0x29e52;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29e5eu;
slot=361;break;}
case 0x29e52: { next=0x29e54;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=362;break;}
case 0x29e54: { next=0x29e58;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=363;break;}
case 0x29e58: { next=0x29e5e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=364;break;}
case 0x29e5e: { next=0x29e62;
if(memcmp(g_rom+pc,"\x60\x00\x3a\x10",4))return 0;
next=(1)?0x2d870u:next;
slot=365;break;}
case 0x2a2d6: { next=0x2a2d8;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=366;break;}
case 0x2a2d8: { next=0x2a2da;
if(memcmp(g_rom+pc,"\x72\x27",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x27;
render_nz(g_cpu.D[1],4);
slot=367;break;}
case 0x2a2da: { next=0x2a2e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a2e0u);
next=target;
slot=368;break;}
case 0x2a2e0: { next=0x2a2e6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x11",6))return 0;
uint32_t value=0x11u & 0xffffffffu;
g_cpu.A[1]=value;
slot=369;break;}
case 0x2a2e6: { next=0x2a2ec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a2ecu);
next=target;
slot=370;break;}
case 0x2a2ec: { next=0x2a2f2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x03",6))return 0;
uint32_t value=0x40003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=371;break;}
case 0x2a2f2: { next=0x2a2f8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xa3\x5e",6))return 0;
uint32_t target=0x2a35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a2f8u);
next=target;
slot=372;break;}
case 0x2a2f8: { next=0x2a2fc;
if(memcmp(g_rom+pc,"\x64\x00\x00\x08",4))return 0;
next=((g_cpu.SR&1)==0)?0x2a302u:next;
slot=373;break;}
case 0x2a302: { next=0x2a306;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a312u;
slot=374;break;}
case 0x2a306: { next=0x2a308;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=375;break;}
case 0x2a308: { next=0x2a30c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=376;break;}
case 0x2a30c: { next=0x2a312;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=377;break;}
case 0x2a312: { next=0x2a314;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=378;break;}
case 0x2a314: { next=0x2a31a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a31au);
next=target;
slot=379;break;}
case 0x2a31a: { next=0x2a320;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x13",6))return 0;
uint32_t value=0x13u & 0xffffffffu;
g_cpu.A[1]=value;
slot=380;break;}
case 0x2a320: { next=0x2a326;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a326u);
next=target;
slot=381;break;}
case 0x2a326: { next=0x2a328;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=382;break;}
case 0x2a328: { next=0x2a32e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd6\x8e",6))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a32eu);
next=target;
slot=383;break;}
case 0x2a32e: { next=0x2a334;
if(memcmp(g_rom+pc,"\x00\x6a\x02\x00\x00\x1e",6))return 0;
uint32_t b=0x200u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=384;break;}
case 0x2a334: { next=0x2a336;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=385;break;}
case 0x2a336: { next=0x2a33c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a33cu);
next=target;
slot=386;break;}
case 0x2a33c: { next=0x2a33e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=387;break;}
case 0x2a33e: { next=0x2a340;
if(memcmp(g_rom+pc,"\x72\xe8",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe8;
render_nz(g_cpu.D[1],4);
slot=388;break;}
case 0x2a340: { next=0x2a342;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=389;break;}
case 0x2a342: { next=0x2a348;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a348u);
next=target;
slot=390;break;}
case 0x2a348: { next=0x2a352;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xa3\x72\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2a372u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=391;break;}
case 0x2a352: { next=0x2a358;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a358u);
next=target;
slot=392;break;}
case 0x2a358: { next=0x2a35a;
if(memcmp(g_rom+pc,"\x72\x23",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x23;
render_nz(g_cpu.D[1],4);
slot=393;break;}
case 0x2a35a: { next=0x2a35e;
if(memcmp(g_rom+pc,"\x60\x00\x35\x8a",4))return 0;
next=(1)?0x2d8e6u:next;
slot=394;break;}
case 0x2a35e: { next=0x2a362;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=395;break;}
case 0x2a362: { next=0x2a366;
if(memcmp(g_rom+pc,"\x32\x36\x18\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=396;break;}
case 0x2a366: { next=0x2a36a;
if(memcmp(g_rom+pc,"\x0c\x41\x05\x07",4))return 0;
uint32_t b=0x507u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=397;break;}
case 0x2a36a: { next=0x2a36e;
if(memcmp(g_rom+pc,"\x67\x00\x36\xe0",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2da4cu:next;
slot=398;break;}
case 0x2a36e: { next=0x2a372;
if(memcmp(g_rom+pc,"\x60\x00\x36\xe2",4))return 0;
next=(1)?0x2da52u:next;
slot=399;break;}
case 0x2a372: { next=0x2a378;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=400;break;}
case 0x2a378: { next=0x2a37e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xa3\x5e",6))return 0;
uint32_t target=0x2a35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a37eu);
next=target;
slot=401;break;}
case 0x2a37e: { next=0x2a382;
if(memcmp(g_rom+pc,"\x64\x00\x00\x08",4))return 0;
next=((g_cpu.SR&1)==0)?0x2a388u:next;
slot=402;break;}
case 0x2a388: { next=0x2a38a;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=403;break;}
case 0x2a38a: { next=0x2a390;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a390u);
next=target;
slot=404;break;}
case 0x2a390: { next=0x2a396;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x19",6))return 0;
uint32_t value=0x19u & 0xffffffffu;
g_cpu.A[3]=value;
slot=405;break;}
case 0x2a396: { next=0x2a39a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a3a6u;
slot=406;break;}
case 0x2a39a: { next=0x2a39c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=407;break;}
case 0x2a39c: { next=0x2a3a0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=408;break;}
case 0x2a3a0: { next=0x2a3a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=409;break;}
case 0x2a3a6: { next=0x2a3a8;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=410;break;}
case 0x2a3a8: { next=0x2a3ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a3aeu);
next=target;
slot=411;break;}
case 0x2a3ae: { next=0x2a3b6;
if(memcmp(g_rom+pc,"\x33\xe8\x00\x10\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16(0xffc4a0u,(uint16_t)(value));
render_nz(value,2);
slot=412;break;}
case 0x2a3b6: { next=0x2a3b8;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=413;break;}
case 0x2a3b8: { next=0x2a3ba;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=414;break;}
case 0x2a3ba: { next=0x2a3c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a3c0u);
next=target;
slot=415;break;}
case 0x2a3c0: { next=0x2a3c4;
if(memcmp(g_rom+pc,"\x34\x68\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=416;break;}
case 0x2a3c4: { next=0x2a3cc;
if(memcmp(g_rom+pc,"\x31\x79\x00\xff\xc4\xa0\x00\x10",8))return 0;
uint32_t value=m68k_read16(0xffc4a0u);
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=417;break;}
case 0x2a3cc: { next=0x2a3d0;
if(memcmp(g_rom+pc,"\x36\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=418;break;}
case 0x2a3d0: { next=0x2a3d6;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[3]+=value;
slot=419;break;}
case 0x2a3d6: { next=0x2a3d8;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=420;break;}
case 0x2a3d8: { next=0x2a3de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a3deu);
next=target;
slot=421;break;}
case 0x2a3de: { next=0x2a3e2;
if(memcmp(g_rom+pc,"\x60\x00\x34\x90",4))return 0;
next=(1)?0x2d870u:next;
slot=422;break;}
case 0x2b0d8: { next=0x2b0da;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=423;break;}
case 0x2b0da: { next=0x2b0de;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x42",4))return 0;
uint32_t target=0x2bb1eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b0deu);
next=target;
slot=424;break;}
case 0x2b0de: { next=0x2b0e4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x24",6))return 0;
uint32_t value=0x30024u & 0xffffffffu;
g_cpu.A[1]=value;
slot=425;break;}
case 0x2b0e4: { next=0x2b0e8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b0f4u;
slot=426;break;}
case 0x2b0e8: { next=0x2b0ea;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=427;break;}
case 0x2b0ea: { next=0x2b0ee;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=428;break;}
case 0x2b0ee: { next=0x2b0f4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=429;break;}
case 0x2b0f4: { next=0x2b0f6;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=430;break;}
case 0x2b0f6: { next=0x2b0f8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=431;break;}
case 0x2b0f8: { next=0x2b0fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b0feu);
next=target;
slot=432;break;}
case 0x2b0fe: { next=0x2b102;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x17",4))return 0;
uint32_t value=0x17u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=433;break;}
case 0x2b102: { next=0x2b108;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b108u);
next=target;
slot=434;break;}
case 0x2b108: { next=0x2b10a;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=435;break;}
case 0x2b10a: { next=0x2b10e;
if(memcmp(g_rom+pc,"\x61\x00\x25\x82",4))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b10eu);
next=target;
slot=436;break;}
case 0x2b10e: { next=0x2b112;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=437;break;}
case 0x2b112: { next=0x2b116;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x09",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<9))?0:4);
g_cpu.D[0]|=(1u<<9);
slot=438;break;}
case 0x2b116: { next=0x2b11a;
if(memcmp(g_rom+pc,"\x35\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=439;break;}
case 0x2b11a: { next=0x2b11c;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=440;break;}
case 0x2b11c: { next=0x2b122;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b122u);
next=target;
slot=441;break;}
case 0x2b122: { next=0x2b124;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=442;break;}
case 0x2b124: { next=0x2b126;
if(memcmp(g_rom+pc,"\x70\xf6",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf6;
render_nz(g_cpu.D[0],4);
slot=443;break;}
case 0x2b126: { next=0x2b128;
if(memcmp(g_rom+pc,"\x72\xca",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xca;
render_nz(g_cpu.D[1],4);
slot=444;break;}
case 0x2b128: { next=0x2b12e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b12eu);
next=target;
slot=445;break;}
case 0x2b12e: { next=0x2b138;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xb1\x68\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2b168u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=446;break;}
case 0x2b138: { next=0x2b13c;
if(memcmp(g_rom+pc,"\x61\x00\x27\xca",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b13cu);
next=target;
slot=447;break;}
case 0x2b13c: { next=0x2b13e;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=448;break;}
case 0x2b13e: { next=0x2b144;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b144u);
next=target;
slot=449;break;}
case 0x2b144: { next=0x2b146;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=450;break;}
case 0x2b146: { next=0x2b148;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=451;break;}
case 0x2b148: { next=0x2b14c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b158u;
slot=452;break;}
case 0x2b14c: { next=0x2b14e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=453;break;}
case 0x2b14e: { next=0x2b152;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=454;break;}
case 0x2b152: { next=0x2b158;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=455;break;}
case 0x2b158: { next=0x2b15a;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=456;break;}
case 0x2b15a: { next=0x2b15c;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=457;break;}
case 0x2b15c: { next=0x2b162;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=458;break;}
case 0x2b162: { next=0x2b164;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=459;break;}
case 0x2b164: { next=0x2b168;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=460;break;}
case 0x2b168: { next=0x2b16a;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=461;break;}
case 0x2b16a: { next=0x2b170;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=462;break;}
case 0x2b170: { next=0x2b174;
if(memcmp(g_rom+pc,"\x61\x00\x27\x54",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b174u);
next=target;
slot=463;break;}
case 0x2b174: { next=0x2b178;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=464;break;}
case 0x2b178: { next=0x2b17c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b188u;
slot=465;break;}
case 0x2b17c: { next=0x2b17e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=466;break;}
case 0x2b17e: { next=0x2b182;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=467;break;}
case 0x2b182: { next=0x2b188;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=468;break;}
case 0x2b188: { next=0x2b190;
if(memcmp(g_rom+pc,"\x33\xe8\x00\x10\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16(0xffc4a0u,(uint16_t)(value));
render_nz(value,2);
slot=469;break;}
case 0x2b190: { next=0x2b192;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=470;break;}
case 0x2b192: { next=0x2b194;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=471;break;}
case 0x2b194: { next=0x2b19a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b19au);
next=target;
slot=472;break;}
case 0x2b19a: { next=0x2b19e;
if(memcmp(g_rom+pc,"\x34\x68\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=473;break;}
case 0x2b19e: { next=0x2b1a6;
if(memcmp(g_rom+pc,"\x31\x79\x00\xff\xc4\xa0\x00\x10",8))return 0;
uint32_t value=m68k_read16(0xffc4a0u);
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=474;break;}
case 0x2b1a6: { next=0x2b1aa;
if(memcmp(g_rom+pc,"\x36\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=475;break;}
case 0x2b1aa: { next=0x2b1ae;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x30",4))return 0;
uint32_t value=0x30u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=476;break;}
case 0x2b1ae: { next=0x2b1b0;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=477;break;}
case 0x2b1b0: { next=0x2b1b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b1b6u);
next=target;
slot=478;break;}
case 0x2b1b6: { next=0x2b1ba;
if(memcmp(g_rom+pc,"\x60\x00\x26\xb8",4))return 0;
next=(1)?0x2d870u:next;
slot=479;break;}
case 0x2b810: { next=0x2b812;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=480;break;}
case 0x2b812: { next=0x2b818;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b818u);
next=target;
slot=481;break;}
case 0x2b818: { next=0x2b81e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=482;break;}
case 0x2b81e: { next=0x2b822;
if(memcmp(g_rom+pc,"\x61\x00\x20\xa6",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b822u);
next=target;
slot=483;break;}
case 0x2b822: { next=0x2b826;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x13",4))return 0;
uint32_t value=0x13u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=484;break;}
case 0x2b826: { next=0x2b82a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b836u;
slot=485;break;}
case 0x2b82a: { next=0x2b82c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=486;break;}
case 0x2b82c: { next=0x2b830;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=487;break;}
case 0x2b830: { next=0x2b836;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=488;break;}
case 0x2bb1e: { next=0x2bb24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x98",6))return 0;
uint32_t target=0x1f198u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bb24u);
next=target;
slot=489;break;}
case 0x2da8e: { next=0x2da90;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=490;break;}
case 0x2da90: { next=0x2da92;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=491;break;}
case 0x2da92: { next=0x2da98;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=492;break;}
case 0x2da98: { next=0x2da9a;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=493;break;}
case 0x2da9a: { next=0x2da9e;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=494;break;}
case 0x2df8c: { next=0x2df92;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x19",6))return 0;
uint32_t value=0x219u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=495;break;}
case 0x2df92: { next=0x2df98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2df98u);
next=target;
slot=496;break;}
case 0x2df98: { next=0x2df9a;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=497;break;}
case 0x2df9a: { next=0x2dfa0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfa0u);
next=target;
slot=498;break;}
case 0x2dfa0: { next=0x2dfa6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[1]=value;
slot=499;break;}
case 0x2dfa6: { next=0x2dfac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x1c",6))return 0;
uint32_t target=0x1bd1cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfacu);
next=target;
slot=500;break;}
case 0x2dfac: { next=0x2dfae;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=501;break;}
case 0x2dfae: { next=0x2dfb4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfb4u);
next=target;
slot=502;break;}
case 0x2dfb4: { next=0x2dfba;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1a",6))return 0;
uint32_t value=0x1au & 0xffffffffu;
g_cpu.A[1]=value;
slot=503;break;}
case 0x2dfba: { next=0x2dfc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfc0u);
next=target;
slot=504;break;}
case 0x2dfc0: { next=0x2dfc2;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=505;break;}
case 0x2dfc2: { next=0x2dfc4;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=506;break;}
case 0x2dfc4: { next=0x2dfc6;
if(memcmp(g_rom+pc,"\x72\x4a",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x4a;
render_nz(g_cpu.D[1],4);
slot=507;break;}
case 0x2dfc6: { next=0x2dfcc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfccu);
next=target;
slot=508;break;}
case 0x2dfcc: { next=0x2dfce;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=509;break;}
case 0x2dfce: { next=0x2dfd4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfd4u);
next=target;
slot=510;break;}
case 0x2dfd4: { next=0x2dfda;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x05",6))return 0;
uint32_t value=0x5u & 0xffffffffu;
g_cpu.A[3]=value;
slot=511;break;}
case 0x2dfda: { next=0x2dfe0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x18",6))return 0;
uint32_t value=0x18u & 0xffffffffu;
g_cpu.A[2]=value;
slot=512;break;}
case 0x2dfe0: { next=0x2dfe6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=513;break;}
case 0x2dfe6: { next=0x2dfec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dfecu);
next=target;
slot=514;break;}
case 0x2dfec: { next=0x2dff2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dff2u);
next=target;
slot=515;break;}
case 0x2dff2: { next=0x2dffa;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x10\x00\xff\xf5\x00",8))return 0;
uint32_t value=0x10u & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=516;break;}
case 0x2dffa: { next=0x2dffc;
if(memcmp(g_rom+pc,"\x70\x16",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[0],4);
slot=517;break;}
case 0x2dffc: { next=0x2e002;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e002u);
next=target;
slot=518;break;}
case 0x2e002: { next=0x2e006;
if(memcmp(g_rom+pc,"\x65\x00\x00\x24",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2e028u:next;
slot=519;break;}
case 0x2e006: { next=0x2e008;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=520;break;}
case 0x2e008: { next=0x2e00e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e00eu);
next=target;
slot=521;break;}
case 0x2e00e: { next=0x2e010;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=522;break;}
case 0x2e010: { next=0x2e012;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=523;break;}
case 0x2e012: { next=0x2e016;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd8",4))return 0;
next=((g_cpu.SR&4)==0)?0x2dfecu:next;
slot=524;break;}
case 0x2e028: { next=0x2e02e;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=525;break;}
case 0x2e02e: { next=0x2e032;
if(memcmp(g_rom+pc,"\x66\x00\x00\x4a",4))return 0;
next=((g_cpu.SR&4)==0)?0x2e07au:next;
slot=526;break;}
case 0x2e032: { next=0x2e038;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e038u);
next=target;
slot=527;break;}
case 0x2e038: { next=0x2e03c;
if(memcmp(g_rom+pc,"\x65\x00\x00\x40",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2e07au:next;
slot=528;break;}
case 0x2e03c: { next=0x2e040;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=529;break;}
case 0x2e040: { next=0x2e046;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e046u);
next=target;
slot=530;break;}
case 0x2e046: { next=0x2e048;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=531;break;}
case 0x2e048: { next=0x2e04e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e04eu);
next=target;
slot=532;break;}
case 0x2e04e: { next=0x2e050;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=533;break;}
case 0x2e050: { next=0x2e052;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=534;break;}
case 0x2e052: { next=0x2e056;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x2e040u:next;
slot=535;break;}
case 0x2e056: { next=0x2e05c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e05cu);
next=target;
slot=536;break;}
case 0x2e05c: { next=0x2e062;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e062u);
next=target;
slot=537;break;}
case 0x2e062: { next=0x2e068;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e068u);
next=target;
slot=538;break;}
case 0x2e068: { next=0x2e06e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf4",6))return 0;
uint32_t value=0xfff5f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=539;break;}
case 0x2e06e: { next=0x2e074;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e074u);
next=target;
slot=540;break;}
case 0x2e074: { next=0x2e07a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xa9\xee",6))return 0;
next=0x1a9eeu;
slot=541;break;}
case 0x2e10e: { next=0x2e114;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x18",6))return 0;
uint32_t value=0x218u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=542;break;}
case 0x2e114: { next=0x2e11a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e11au);
next=target;
slot=543;break;}
case 0x2e11a: { next=0x2e11c;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=544;break;}
case 0x2e11c: { next=0x2e122;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e122u);
next=target;
slot=545;break;}
case 0x2e122: { next=0x2e128;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x12",6))return 0;
uint32_t value=0x12u & 0xffffffffu;
g_cpu.A[1]=value;
slot=546;break;}
case 0x2e128: { next=0x2e12e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e12eu);
next=target;
slot=547;break;}
case 0x2e12e: { next=0x2e134;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e134u);
next=target;
slot=548;break;}
case 0x2e134: { next=0x2e13c;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x05\x00\x00\x00\x0c",8))return 0;
uint32_t value=0x50000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=549;break;}
case 0x2e13c: { next=0x2e13e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=550;break;}
case 0x2e13e: { next=0x2e144;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e144u);
next=target;
slot=551;break;}
case 0x2e144: { next=0x2e148;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=552;break;}
case 0x2e148: { next=0x2e14e;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\x36",6))return 0;
uint32_t value=m68k_read16(0xff0136u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=553;break;}
case 0x2e14e: { next=0x2e152;
if(memcmp(g_rom+pc,"\x06\x41\x00\xdd",4))return 0;
uint32_t b=0xddu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=554;break;}
case 0x2e152: { next=0x2e154;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=555;break;}
case 0x2e154: { next=0x2e158;
if(memcmp(g_rom+pc,"\x62\x00\x00\x14",4))return 0;
next=((g_cpu.SR&5)==0)?0x2e16au:next;
slot=556;break;}
case 0x2e158: { next=0x2e15c;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=557;break;}
case 0x2e15c: { next=0x2e162;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x60\x00",6))return 0;
uint32_t b=0x6000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=558;break;}
case 0x2e162: { next=0x2e166;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=559;break;}
case 0x2e166: { next=0x2e16a;
if(memcmp(g_rom+pc,"\x60\x00\xff\xd4",4))return 0;
next=(1)?0x2e13cu:next;
slot=560;break;}
case 0x2e16a: { next=0x2e170;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e170u);
next=target;
slot=561;break;}
case 0x2e170: { next=0x2e176;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e176u);
next=target;
slot=562;break;}
case 0x2e176: { next=0x2e178;
if(memcmp(g_rom+pc,"\x70\xb0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb0;
render_nz(g_cpu.D[0],4);
slot=563;break;}
case 0x2e178: { next=0x2e17a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=564;break;}
case 0x2e17a: { next=0x2e180;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e180u);
next=target;
slot=565;break;}
case 0x2e180: { next=0x2e186;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\x36",6))return 0;
uint32_t value=m68k_read16(0xff0136u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=566;break;}
case 0x2e186: { next=0x2e18a;
if(memcmp(g_rom+pc,"\x04\x41\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=567;break;}
case 0x2e18a: { next=0x2e18e;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=568;break;}
case 0x2e18e: { next=0x2e194;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x19",6))return 0;
uint32_t value=0x19u & 0xffffffffu;
g_cpu.A[1]=value;
slot=569;break;}
case 0x2e194: { next=0x2e19a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xfc",6))return 0;
uint32_t target=0x1bcfcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e19au);
next=target;
slot=570;break;}
case 0x2e19a: { next=0x2e1a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e1a0u);
next=target;
slot=571;break;}
case 0x2e1a0: { next=0x2e1a6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=572;break;}
case 0x2e1a6: { next=0x2e1ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e1acu);
next=target;
slot=573;break;}
case 0x2e1ac: { next=0x2e1ae;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=574;break;}
case 0x2e1ae: { next=0x2e1b0;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=575;break;}
case 0x2e1b0: { next=0x2e1b6;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=576;break;}
case 0x2e1b6: { next=0x2e1bc;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=577;break;}
case 0x2e1bc: { next=0x2e1c2;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\xe2\x06",6))return 0;
uint32_t value=0x2e206u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=578;break;}
case 0x2e1c2: { next=0x2e1c8;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x19",6))return 0;
uint32_t value=0x19u & 0xffffffffu;
g_cpu.A[1]=value;
slot=579;break;}
case 0x2e1c8: { next=0x2e1cc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e1d8u;
slot=580;break;}
case 0x2e1cc: { next=0x2e1ce;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=581;break;}
case 0x2e1ce: { next=0x2e1d2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=582;break;}
case 0x2e1d2: { next=0x2e1d8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=583;break;}
case 0x2e206: { next=0x2e208;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=584;break;}
case 0x2e208: { next=0x2e20e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e20eu);
next=target;
slot=585;break;}
case 0x2e20e: { next=0x2e212;
if(memcmp(g_rom+pc,"\x65\x00\x00\x04",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2e214u:next;
slot=586;break;}
case 0x2e212: { next=0x2e214;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=587;break;}
case 0x2e214: { next=0x2e216;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=588;break;}
case 0x2e216: { next=0x2e218;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=589;break;}
case 0x2e218: { next=0x2e21e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\xee",6))return 0;
uint32_t target=0x28eeeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e21eu);
next=target;
slot=590;break;}
case 0x2e21e: { next=0x2e224;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x27",6))return 0;
uint32_t value=0x627u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=591;break;}
case 0x2e224: { next=0x2e228;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=592;break;}
case 0x2e228: { next=0x2e22e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x50\x00",6))return 0;
uint32_t value=0x5000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=593;break;}
case 0x2e22e: { next=0x2e234;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=594;break;}
case 0x2e234: { next=0x2e23a;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=595;break;}
case 0x2e23a: { next=0x2e23e;
if(memcmp(g_rom+pc,"\x66\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)==0)?0x2e24au:next;
slot=596;break;}
case 0x2e23e: { next=0x2e244;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=597;break;}
case 0x2e244: { next=0x2e24a;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfb\x00\x00",6))return 0;
uint32_t value=0xfffb0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=598;break;}
case 0x2e24a: { next=0x2e24c;
if(memcmp(g_rom+pc,"\x2f\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=599;break;}
case 0x2e24c: { next=0x2e252;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x19",6))return 0;
uint32_t value=0x19u & 0xffffffffu;
g_cpu.A[1]=value;
slot=600;break;}
case 0x2e252: { next=0x2e25c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=601;break;}
case 0x2e25c: { next=0x2e262;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xc2",6))return 0;
uint32_t target=0x1bcc2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e262u);
next=target;
slot=602;break;}
case 0x2e262: { next=0x2e264;
if(memcmp(g_rom+pc,"\x22\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[1]=value;
render_nz(value,4);
slot=603;break;}
case 0x2e264: { next=0x2e26a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=604;break;}
case 0x2e26a: { next=0x2e26c;
if(memcmp(g_rom+pc,"\x76\x06",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[3],4);
slot=605;break;}
case 0x2e26c: { next=0x2e270;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e27cu;
slot=606;break;}
case 0x2e270: { next=0x2e272;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=607;break;}
case 0x2e272: { next=0x2e276;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=608;break;}
case 0x2e276: { next=0x2e27c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=609;break;}
case 0x2e27c: { next=0x2e282;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\x54",6))return 0;
next=0x1f254u;
slot=610;break;}
case 0x2e4c0: { next=0x2e4c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4c6u);
next=target;
slot=611;break;}
case 0x2e4c6: { next=0x2e4ca;
if(memcmp(g_rom+pc,"\x65\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2e4d2u:next;
slot=612;break;}
case 0x2e4ca: { next=0x2e4cc;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=613;break;}
case 0x2e4cc: { next=0x2e4d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4d2u);
next=target;
slot=614;break;}
case 0x2e4d2: { next=0x2e4d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4d8u);
next=target;
slot=615;break;}
case 0x2e4d8: { next=0x2e4de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x6c",6))return 0;
uint32_t target=0x28b6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4deu);
next=target;
slot=616;break;}
case 0x2e4de: { next=0x2e4e4;
if(memcmp(g_rom+pc,"\x3b\x7c\x02\x15\x00\x3e",6))return 0;
uint32_t value=0x215u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=617;break;}
case 0x2e4e4: { next=0x2e4ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x8c",6))return 0;
uint32_t target=0x1f18cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4eau);
next=target;
slot=618;break;}
case 0x2e4ea: { next=0x2e4f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xe4",6))return 0;
uint32_t value=0xfff5e4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=619;break;}
case 0x2e4f0: { next=0x2e4f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4f6u);
next=target;
slot=620;break;}
case 0x2e4f6: { next=0x2e4f8;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=621;break;}
case 0x2e4f8: { next=0x2e4fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e4feu);
next=target;
slot=622;break;}
case 0x2e4fe: { next=0x2e504;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e504u);
next=target;
slot=623;break;}
case 0x2e504: { next=0x2e50a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xe6\x3c",6))return 0;
uint32_t target=0x2e63cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e50au);
next=target;
slot=624;break;}
case 0x2e50a: { next=0x2e510;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e510u);
next=target;
slot=625;break;}
case 0x2e510: { next=0x2e516;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e516u);
next=target;
slot=626;break;}
case 0x2e516: { next=0x2e51c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x24",6))return 0;
uint32_t target=0x28b24u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e51cu);
next=target;
slot=627;break;}
case 0x2e51c: { next=0x2e522;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=628;break;}
case 0x2e522: { next=0x2e528;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=629;break;}
case 0x2e528: { next=0x2e52e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x50\x00",6))return 0;
uint32_t value=0x5000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=630;break;}
case 0x2e52e: { next=0x2e530;
if(memcmp(g_rom+pc,"\x76\x03",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[3],4);
slot=631;break;}
case 0x2e530: { next=0x2e536;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x01\x00\x08",6))return 0;
uint32_t value=0x10008u & 0xffffffffu;
g_cpu.A[1]=value;
slot=632;break;}
case 0x2e536: { next=0x2e53c;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\xe5\x62",6))return 0;
uint32_t value=0x2e562u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=633;break;}
case 0x2e53c: { next=0x2e540;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e54cu;
slot=634;break;}
case 0x2e540: { next=0x2e542;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=635;break;}
case 0x2e542: { next=0x2e546;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=636;break;}
case 0x2e546: { next=0x2e54c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=637;break;}
case 0x2e54c: { next=0x2e552;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e552u);
next=target;
slot=638;break;}
case 0x2e552: { next=0x2e554;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=639;break;}
case 0x2e554: { next=0x2e556;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=640;break;}
case 0x2e556: { next=0x2e55c;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=641;break;}
case 0x2e55c: { next=0x2e55e;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=642;break;}
case 0x2e55e: { next=0x2e562;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=643;break;}
case 0x2e562: { next=0x2e568;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e568u);
next=target;
slot=644;break;}
case 0x2e568: { next=0x2e56c;
if(memcmp(g_rom+pc,"\x30\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=645;break;}
case 0x2e56c: { next=0x2e570;
if(memcmp(g_rom+pc,"\xc1\xfc\x60\x00",4))return 0;
uint32_t value=0x6000u & 0xffffu;
g_cpu.D[0]=(uint32_t)((int32_t)(int16_t)g_cpu.D[0]*(int32_t)(int16_t)value);
render_nz(g_cpu.D[0],4);
slot=646;break;}
case 0x2e570: { next=0x2e572;
if(memcmp(g_rom+pc,"\xd0\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=647;break;}
case 0x2e572: { next=0x2e574;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=648;break;}
case 0x2e574: { next=0x2e57a;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\x32",6))return 0;
uint32_t value=m68k_read16(0xff0132u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=649;break;}
case 0x2e57a: { next=0x2e57c;
if(memcmp(g_rom+pc,"\x36\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=650;break;}
case 0x2e57c: { next=0x2e580;
if(memcmp(g_rom+pc,"\x06\x41\x00\x00",4))return 0;
uint32_t b=0x0u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=651;break;}
case 0x2e580: { next=0x2e584;
if(memcmp(g_rom+pc,"\x06\x43\x01\x40",4))return 0;
uint32_t b=0x140u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=652;break;}
case 0x2e584: { next=0x2e588;
if(memcmp(g_rom+pc,"\x4a\xa8\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
render_nz(value,4);
slot=653;break;}
case 0x2e588: { next=0x2e58c;
if(memcmp(g_rom+pc,"\x67\x00\x21\xf8",4))return 0;
next=((g_cpu.SR&4)!=0)?0x30782u:next;
slot=654;break;}
case 0x2e58c: { next=0x2e590;
if(memcmp(g_rom+pc,"\x6b\x00\x00\x10",4))return 0;
next=((g_cpu.SR&8)!=0)?0x2e59eu:next;
slot=655;break;}
case 0x2e590: { next=0x2e594;
if(memcmp(g_rom+pc,"\x06\x41\x01\x40",4))return 0;
uint32_t b=0x140u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=656;break;}
case 0x2e594: { next=0x2e598;
if(memcmp(g_rom+pc,"\x04\x41\x00\x00",4))return 0;
uint32_t b=0x0u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=657;break;}
case 0x2e598: { next=0x2e59c;
if(memcmp(g_rom+pc,"\x04\x43\x01\x40",4))return 0;
uint32_t b=0x140u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=658;break;}
case 0x2e59c: { next=0x2e59e;
if(memcmp(g_rom+pc,"\xc1\x41",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=g_cpu.D[1];
g_cpu.D[1]=value;
slot=659;break;}
case 0x2e59e: { next=0x2e5a0;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=660;break;}
case 0x2e5a0: { next=0x2e5a4;
if(memcmp(g_rom+pc,"\x6d\x00\x21\xe0",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x30782u:next;
slot=661;break;}
case 0x2e5a4: { next=0x2e5a8;
if(memcmp(g_rom+pc,"\xc7\xfc\x15\x55",4))return 0;
uint32_t value=0x1555u & 0xffffu;
g_cpu.D[3]=(uint32_t)((int32_t)(int16_t)g_cpu.D[3]*(int32_t)(int16_t)value);
render_nz(g_cpu.D[3],4);
slot=662;break;}
case 0x2e5a8: { next=0x2e5aa;
if(memcmp(g_rom+pc,"\xe9\x83",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<4;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[3]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=663;break;}
case 0x2e5aa: { next=0x2e5ac;
if(memcmp(g_rom+pc,"\x48\x43",2))return 0;
uint32_t value=g_cpu.D[3];
g_cpu.D[3]=(value>>16)|(value<<16);
render_nz(g_cpu.D[3],4);
slot=664;break;}
case 0x2e5ac: { next=0x2e5b0;
if(memcmp(g_rom+pc,"\x31\x43\x00\x10",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=665;break;}
case 0x2e5b0: { next=0x2e5b8;
if(memcmp(g_rom+pc,"\x2b\x7c\x00\x02\xe5\xc6\x00\x52",8))return 0;
uint32_t value=0x2e5c6u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=666;break;}
case 0x2e5b8: { next=0x2e5be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e5beu);
next=target;
slot=667;break;}
case 0x2e5be: { next=0x2e5c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x30",6))return 0;
uint32_t target=0x28b30u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e5c4u);
next=target;
slot=668;break;}
case 0x2e5c4: { next=0x2e5c6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=669;break;}
case 0x2e5c6: { next=0x2e5cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e5ccu);
next=target;
slot=670;break;}
case 0x2e5cc: { next=0x2e5ce;
if(memcmp(g_rom+pc,"\x70\x17",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x17;
render_nz(g_cpu.D[0],4);
slot=671;break;}
case 0x2e5ce: { next=0x2e5d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e5d4u);
next=target;
slot=672;break;}
case 0x2e5d4: { next=0x2e5d8;
if(memcmp(g_rom+pc,"\x64\x00\x21\xac",4))return 0;
next=((g_cpu.SR&1)==0)?0x30782u:next;
slot=673;break;}
case 0x2e5d8: { next=0x2e5da;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=674;break;}
case 0x2e5da: { next=0x2e5dc;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=675;break;}
case 0x2e5dc: { next=0x2e5e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\xee",6))return 0;
uint32_t target=0x28eeeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e5e2u);
next=target;
slot=676;break;}
case 0x2e5e2: { next=0x2e5e8;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=677;break;}
case 0x2e5e8: { next=0x2e5ec;
if(memcmp(g_rom+pc,"\x66\x00\x03\xc0",4))return 0;
next=((g_cpu.SR&4)==0)?0x2e9aau:next;
slot=678;break;}
case 0x2e5ec: { next=0x2e5f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e5f2u);
next=target;
slot=679;break;}
case 0x2e5f2: { next=0x2e5f8;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x06",6))return 0;
uint32_t value=0x6u & 0xffffffffu;
g_cpu.A[2]=value;
slot=680;break;}
case 0x2e5f8: { next=0x2e5fe;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=681;break;}
case 0x2e5fe: { next=0x2e604;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e604u);
next=target;
slot=682;break;}
case 0x2e604: { next=0x2e608;
if(memcmp(g_rom+pc,"\x64\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&1)==0)?0x2e614u:next;
slot=683;break;}
case 0x2e614: { next=0x2e616;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=684;break;}
case 0x2e616: { next=0x2e61c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e61cu);
next=target;
slot=685;break;}
case 0x2e61c: { next=0x2e61e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=686;break;}
case 0x2e61e: { next=0x2e624;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=687;break;}
case 0x2e624: { next=0x2e626;
if(memcmp(g_rom+pc,"\x24\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=688;break;}
case 0x2e626: { next=0x2e628;
if(memcmp(g_rom+pc,"\x76\x1e",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[3],4);
slot=689;break;}
case 0x2e628: { next=0x2e62c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e638u;
slot=690;break;}
case 0x2e62c: { next=0x2e62e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=691;break;}
case 0x2e62e: { next=0x2e632;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=692;break;}
case 0x2e632: { next=0x2e638;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=693;break;}
case 0x2e638: { next=0x2e63c;
if(memcmp(g_rom+pc,"\x60\x00\x21\x20",4))return 0;
next=(1)?0x3075au:next;
slot=694;break;}
case 0x2eab4: { next=0x2eaba;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x10",6))return 0;
uint32_t value=0x210u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=695;break;}
case 0x2eaba: { next=0x2eac0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eac0u);
next=target;
slot=696;break;}
case 0x2eac0: { next=0x2eac6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=697;break;}
case 0x2eac6: { next=0x2eacc;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x15\x00\x3e",6))return 0;
uint32_t b=0x15u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=698;break;}
case 0x2eacc: { next=0x2ead0;
if(memcmp(g_rom+pc,"\x66\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)==0)?0x2ead6u:next;
slot=699;break;}
case 0x2ead6: { next=0x2eadc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eadcu);
next=target;
slot=700;break;}
case 0x2eadc: { next=0x2eae0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=701;break;}
case 0x2eae0: { next=0x2eae4;
if(memcmp(g_rom+pc,"\x61\x00\x1c\x72",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eae4u);
next=target;
slot=702;break;}
case 0x2eae4: { next=0x2eae6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=703;break;}
case 0x2eae6: { next=0x2eaec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eaecu);
next=target;
slot=704;break;}
case 0x2eaec: { next=0x2eaee;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=705;break;}
case 0x2eaee: { next=0x2eaf2;
if(memcmp(g_rom+pc,"\x61\x00\x96\xb4",4))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eaf2u);
next=target;
slot=706;break;}
case 0x2eaf2: { next=0x2eaf6;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x1c",4))return 0;
uint32_t value=0x1cu & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=707;break;}
case 0x2eaf6: { next=0x2eaf8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=708;break;}
case 0x2eaf8: { next=0x2eafe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eafeu);
next=target;
slot=709;break;}
case 0x2eafe: { next=0x2eb04;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb04u);
next=target;
slot=710;break;}
case 0x2eb04: { next=0x2eb06;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=711;break;}
case 0x2eb06: { next=0x2eb0c;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x00\x00\x14",6))return 0;
uint32_t b=0x14u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=712;break;}
case 0x2eb0c: { next=0x2eb0e;
if(memcmp(g_rom+pc,"\x62\x0a",2))return 0;
next=((g_cpu.SR&5)==0)?0x2eb18u:next;
slot=713;break;}
case 0x2eb0e: { next=0x2eb10;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=714;break;}
case 0x2eb10: { next=0x2eb16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb16u);
next=target;
slot=715;break;}
case 0x2eb16: { next=0x2eb18;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2eb22u:next;
slot=716;break;}
case 0x2eb18: { next=0x2eb1a;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=717;break;}
case 0x2eb1a: { next=0x2eb1c;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=718;break;}
case 0x2eb1c: { next=0x2eb20;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd8",4))return 0;
next=((g_cpu.SR&4)==0)?0x2eaf6u:next;
slot=719;break;}
case 0x2eb22: { next=0x2eb28;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=720;break;}
case 0x2eb28: { next=0x2eb2a;
if(memcmp(g_rom+pc,"\x66\x38",2))return 0;
next=((g_cpu.SR&4)==0)?0x2eb62u:next;
slot=721;break;}
case 0x2eb2a: { next=0x2eb30;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x00\x02",6))return 0;
uint32_t value=0x20002u & 0xffffffffu;
g_cpu.A[1]=value;
slot=722;break;}
case 0x2eb30: { next=0x2eb36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb36u);
next=target;
slot=723;break;}
case 0x2eb36: { next=0x2eb3a;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=724;break;}
case 0x2eb3a: { next=0x2eb3c;
if(memcmp(g_rom+pc,"\xe2\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=725;break;}
case 0x2eb3c: { next=0x2eb42;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb42u);
next=target;
slot=726;break;}
case 0x2eb42: { next=0x2eb44;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=727;break;}
case 0x2eb44: { next=0x2eb4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb4au);
next=target;
slot=728;break;}
case 0x2eb4a: { next=0x2eb50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb50u);
next=target;
slot=729;break;}
case 0x2eb50: { next=0x2eb54;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2eb60u;
slot=730;break;}
case 0x2eb54: { next=0x2eb56;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=731;break;}
case 0x2eb56: { next=0x2eb5a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=732;break;}
case 0x2eb5a: { next=0x2eb60;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x8c\x50",6))return 0;
next=0x28c50u;
slot=733;break;}
case 0x2eb60: { next=0x2eb62;
if(memcmp(g_rom+pc,"\x60\x24",2))return 0;
next=(1)?0x2eb86u:next;
slot=734;break;}
case 0x2eb86: { next=0x2eb8c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x01\x00\x02",6))return 0;
uint32_t value=0x10002u & 0xffffffffu;
g_cpu.A[1]=value;
slot=735;break;}
case 0x2eb8c: { next=0x2eb92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb92u);
next=target;
slot=736;break;}
case 0x2eb92: { next=0x2eb94;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=737;break;}
case 0x2eb94: { next=0x2eb9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb9au);
next=target;
slot=738;break;}
case 0x2eb9a: { next=0x2eb9e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=739;break;}
case 0x2eb9e: { next=0x2eba4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eba4u);
next=target;
slot=740;break;}
case 0x2eba4: { next=0x2eba6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=741;break;}
case 0x2eba6: { next=0x2ebac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ebacu);
next=target;
slot=742;break;}
case 0x2ebac: { next=0x2ebb2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xc6",6))return 0;
uint32_t value=0xfff5c6u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=743;break;}
case 0x2ebb2: { next=0x2ebb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ebb8u);
next=target;
slot=744;break;}
case 0x2ebb8: { next=0x2ebbc;
if(memcmp(g_rom+pc,"\x60\x00\x1b\xa0",4))return 0;
next=(1)?0x3075au:next;
slot=745;break;}
case 0x2f7de: { next=0x2f7e4;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x08",6))return 0;
uint32_t value=0x208u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=746;break;}
case 0x2f7e4: { next=0x2f7e8;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=747;break;}
case 0x2f7e8: { next=0x2f7ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x8c",6))return 0;
uint32_t target=0x1f18cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f7eeu);
next=target;
slot=748;break;}
case 0x2f7ee: { next=0x2f7f0;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=749;break;}
case 0x2f7f0: { next=0x2f7f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f7f6u);
next=target;
slot=750;break;}
case 0x2f7f6: { next=0x2f7fa;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=751;break;}
case 0x2f7fa: { next=0x2f800;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f800u);
next=target;
slot=752;break;}
case 0x2f800: { next=0x2f806;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x02",6))return 0;
uint32_t target=0x1bd02u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f806u);
next=target;
slot=753;break;}
case 0x2f806: { next=0x2f80c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f80cu);
next=target;
slot=754;break;}
case 0x2f80c: { next=0x2f814;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x07\x00\x00\x00\x0c",8))return 0;
uint32_t value=0x70000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=755;break;}
case 0x2f814: { next=0x2f81c;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\xb0\x00\x00\x04",8))return 0;
uint32_t value=0xb000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=756;break;}
case 0x2f81c: { next=0x2f81e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=757;break;}
case 0x2f81e: { next=0x2f824;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f824u);
next=target;
slot=758;break;}
case 0x2f824: { next=0x2f82a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f82au);
next=target;
slot=759;break;}
case 0x2f82a: { next=0x2f830;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x00",6))return 0;
uint32_t b=0x0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=760;break;}
case 0x2f830: { next=0x2f834;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xea",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x2f81cu:next;
slot=761;break;}
case 0x2f834: { next=0x2f83a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f83au);
next=target;
slot=762;break;}
case 0x2f83a: { next=0x2f83e;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=763;break;}
case 0x2f83e: { next=0x2f842;
if(memcmp(g_rom+pc,"\x22\x36\x18\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (8)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=764;break;}
case 0x2f842: { next=0x2f844;
if(memcmp(g_rom+pc,"\xe9\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<4;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=765;break;}
case 0x2f844: { next=0x2f846;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=766;break;}
case 0x2f846: { next=0x2f848;
if(memcmp(g_rom+pc,"\x48\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[1]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[1],4);
slot=767;break;}
case 0x2f848: { next=0x2f84a;
if(memcmp(g_rom+pc,"\x70\xf8",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf8;
render_nz(g_cpu.D[0],4);
slot=768;break;}
case 0x2f84a: { next=0x2f84c;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=769;break;}
case 0x2f84c: { next=0x2f84e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=770;break;}
case 0x2f84e: { next=0x2f854;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f854u);
next=target;
slot=771;break;}
case 0x2f854: { next=0x2f85a;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=772;break;}
case 0x2f85a: { next=0x2f85e;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=773;break;}
case 0x2f85e: { next=0x2f864;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f864u);
next=target;
slot=774;break;}
case 0x2f864: { next=0x2f86c;
if(memcmp(g_rom+pc,"\x21\x7c\xff\xf7\x00\x00\x00\x0c",8))return 0;
uint32_t value=0xfff70000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=775;break;}
case 0x2f86c: { next=0x2f874;
if(memcmp(g_rom+pc,"\x21\x7c\xff\xff\xa0\x00\x00\x04",8))return 0;
uint32_t value=0xffffa000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=776;break;}
case 0x2f874: { next=0x2f878;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=777;break;}
case 0x2f878: { next=0x2f87c;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xda",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f87cu);
next=target;
slot=778;break;}
case 0x2f87c: { next=0x2f87e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=779;break;}
case 0x2f87e: { next=0x2f884;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f884u);
next=target;
slot=780;break;}
case 0x2f884: { next=0x2f886;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=781;break;}
case 0x2f886: { next=0x2f88a;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=782;break;}
case 0x2f88a: { next=0x2f88c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=783;break;}
case 0x2f88c: { next=0x2f892;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f892u);
next=target;
slot=784;break;}
case 0x2f892: { next=0x2f898;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f898u);
next=target;
slot=785;break;}
case 0x2f898: { next=0x2f89c;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=786;break;}
case 0x2f89c: { next=0x2f8a0;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=787;break;}
case 0x2f8a0: { next=0x2f8a2;
if(memcmp(g_rom+pc,"\x34\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=788;break;}
case 0x2f8a2: { next=0x2f8a4;
if(memcmp(g_rom+pc,"\x94\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=789;break;}
case 0x2f8a4: { next=0x2f8a8;
if(memcmp(g_rom+pc,"\x0c\x42\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=790;break;}
case 0x2f8a8: { next=0x2f8aa;
if(memcmp(g_rom+pc,"\x62\x02",2))return 0;
next=((g_cpu.SR&5)==0)?0x2f8acu:next;
slot=791;break;}
case 0x2f8aa: { next=0x2f8ac;
if(memcmp(g_rom+pc,"\x61\x48",2))return 0;
uint32_t target=0x2f8f4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f8acu);
next=target;
slot=792;break;}
case 0x2f8ac: { next=0x2f8ae;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=793;break;}
case 0x2f8ae: { next=0x2f8b2;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xda",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x2f88au:next;
slot=794;break;}
case 0x2f8b2: { next=0x2f8b8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\xf0\x00",6))return 0;
uint32_t value=0xf000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=795;break;}
case 0x2f8b8: { next=0x2f8bc;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=796;break;}
case 0x2f8bc: { next=0x2f8be;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2f8c4u:next;
slot=797;break;}
case 0x2f8c4: { next=0x2f8c8;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=798;break;}
case 0x2f8c8: { next=0x2f8ca;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=799;break;}
case 0x2f8ca: { next=0x2f8cc;
if(memcmp(g_rom+pc,"\x72\x0d",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[1],4);
slot=800;break;}
case 0x2f8cc: { next=0x2f8ce;
if(memcmp(g_rom+pc,"\x24\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=801;break;}
case 0x2f8ce: { next=0x2f8d2;
if(memcmp(g_rom+pc,"\x36\x2d\x00\x3a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (58)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=802;break;}
case 0x2f8d2: { next=0x2f8d8;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\xf8\xee",6))return 0;
uint32_t value=0x2f8eeu & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=803;break;}
case 0x2f8d8: { next=0x2f8dc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2f8e8u;
slot=804;break;}
case 0x2f8dc: { next=0x2f8de;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=805;break;}
case 0x2f8de: { next=0x2f8e2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=806;break;}
case 0x2f8e2: { next=0x2f8e8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=807;break;}
case 0x2f8e8: { next=0x2f8ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=808;break;}
case 0x2f8ee: { next=0x2f8f2;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=809;break;}
case 0x2f8f2: { next=0x2f8f4;
if(memcmp(g_rom+pc,"\x6a\x26",2))return 0;
next=((g_cpu.SR&8)==0)?0x2f91au:next;
slot=810;break;}
case 0x2f8f4: { next=0x2f8f8;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=811;break;}
case 0x2f8f8: { next=0x2f8fa;
if(memcmp(g_rom+pc,"\x66\x20",2))return 0;
next=((g_cpu.SR&4)==0)?0x2f91au:next;
slot=812;break;}
case 0x2f8fa: { next=0x2f900;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x22\x00\x3e",6))return 0;
uint32_t value=0x622u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=813;break;}
case 0x2f900: { next=0x2f902;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=814;break;}
case 0x2f902: { next=0x2f908;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f908u);
next=target;
slot=815;break;}
case 0x2f908: { next=0x2f90a;
if(memcmp(g_rom+pc,"\x64\x10",2))return 0;
next=((g_cpu.SR&1)==0)?0x2f91au:next;
slot=816;break;}
case 0x2f90a: { next=0x2f910;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=817;break;}
case 0x2f910: { next=0x2f914;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=818;break;}
case 0x2f914: { next=0x2f91a;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x01\x00\x46",6))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=819;break;}
case 0x2f91a: { next=0x2f91c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=820;break;}
case 0x30912: { next=0x30918;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xf6",6))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30918u);
next=target;
slot=821;break;}
case 0x30918: { next=0x3091a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=822;break;}
case 0x3091a: { next=0x3091e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3092au;
slot=823;break;}
case 0x3091e: { next=0x30920;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=824;break;}
case 0x30920: { next=0x30924;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=825;break;}
case 0x30924: { next=0x3092a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=826;break;}
case 0x3092a: { next=0x3092c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=827;break;}
case 0x3092c: { next=0x30932;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30932u);
next=target;
slot=828;break;}
case 0x30932: { next=0x30938;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x36",6))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30938u);
next=target;
slot=829;break;}
case 0x30938: { next=0x3093a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=830;break;}
case 0x3093a: { next=0x3093e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3094au;
slot=831;break;}
case 0x3093e: { next=0x30940;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=832;break;}
case 0x30940: { next=0x30944;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=833;break;}
case 0x30944: { next=0x3094a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=834;break;}
case 0x3094a: { next=0x30954;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x16\x32\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31632u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=835;break;}
case 0x30954: { next=0x3095a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xa8",6))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3095au);
next=target;
slot=836;break;}
case 0x3095a: { next=0x3095c;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=837;break;}
case 0x3095c: { next=0x30962;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30962u);
next=target;
slot=838;break;}
case 0x30962: { next=0x30964;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=839;break;}
case 0x30964: { next=0x30968;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30974u;
slot=840;break;}
case 0x30968: { next=0x3096a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=841;break;}
case 0x3096a: { next=0x3096e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=842;break;}
case 0x3096e: { next=0x30974;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=843;break;}
case 0x30974: { next=0x30976;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=844;break;}
case 0x30976: { next=0x30978;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=845;break;}
case 0x30978: { next=0x3097e;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=846;break;}
case 0x3097e: { next=0x30980;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=847;break;}
case 0x30980: { next=0x30984;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=848;break;}
case 0x3130e: { next=0x31312;
if(memcmp(g_rom+pc,"\x61\x00\x07\xe6",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31312u);
next=target;
slot=849;break;}
case 0x31312: { next=0x31314;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=850;break;}
case 0x31314: { next=0x31318;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31324u;
slot=851;break;}
case 0x31318: { next=0x3131a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=852;break;}
case 0x3131a: { next=0x3131e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=853;break;}
case 0x3131e: { next=0x31324;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=854;break;}
case 0x31324: { next=0x31326;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=855;break;}
case 0x31326: { next=0x3132c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3132cu);
next=target;
slot=856;break;}
case 0x3132c: { next=0x31332;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31332u);
next=target;
slot=857;break;}
case 0x31332: { next=0x31334;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=858;break;}
case 0x31334: { next=0x3133a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3133au);
next=target;
slot=859;break;}
case 0x3133a: { next=0x31340;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x20",6))return 0;
uint32_t target=0x1b920u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31340u);
next=target;
slot=860;break;}
case 0x31340: { next=0x31344;
if(memcmp(g_rom+pc,"\x61\x00\x08\xf4",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31344u);
next=target;
slot=861;break;}
case 0x31344: { next=0x31346;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=862;break;}
case 0x31346: { next=0x3134a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31356u;
slot=863;break;}
case 0x3134a: { next=0x3134c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=864;break;}
case 0x3134c: { next=0x31350;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=865;break;}
case 0x31350: { next=0x31356;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=866;break;}
case 0x31356: { next=0x31360;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\xac\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x317acu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=867;break;}
case 0x31360: { next=0x31364;
if(memcmp(g_rom+pc,"\x61\x00\x07\x46",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31364u);
next=target;
slot=868;break;}
case 0x31364: { next=0x31366;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=869;break;}
case 0x31366: { next=0x3136c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3136cu);
next=target;
slot=870;break;}
case 0x3136c: { next=0x31372;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31372u);
next=target;
slot=871;break;}
case 0x31372: { next=0x31374;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=872;break;}
case 0x31374: { next=0x3137a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3137au);
next=target;
slot=873;break;}
case 0x3137a: { next=0x3137c;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=874;break;}
case 0x3137c: { next=0x3137e;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=875;break;}
case 0x3137e: { next=0x31384;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=876;break;}
case 0x31384: { next=0x31386;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=877;break;}
case 0x31386: { next=0x3138a;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=878;break;}
case 0x31560: { next=0x31564;
if(memcmp(g_rom+pc,"\x61\x00\x05\x94",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31564u);
next=target;
slot=879;break;}
case 0x31564: { next=0x31566;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=880;break;}
case 0x31566: { next=0x3156c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3156cu);
next=target;
slot=881;break;}
case 0x3156c: { next=0x3156e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=882;break;}
case 0x3156e: { next=0x31572;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3157eu;
slot=883;break;}
case 0x31572: { next=0x31574;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=884;break;}
case 0x31574: { next=0x31578;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=885;break;}
case 0x31578: { next=0x3157e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=886;break;}
case 0x3157e: { next=0x31580;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=887;break;}
case 0x31580: { next=0x31584;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31590u;
slot=888;break;}
case 0x31584: { next=0x31586;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=889;break;}
case 0x31586: { next=0x3158a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=890;break;}
case 0x3158a: { next=0x31590;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=891;break;}
case 0x31590: { next=0x31592;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=892;break;}
case 0x31592: { next=0x31598;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31598u);
next=target;
slot=893;break;}
case 0x31598: { next=0x3159a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=894;break;}
case 0x3159a: { next=0x3159e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x315aau;
slot=895;break;}
case 0x3159e: { next=0x315a0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=896;break;}
case 0x315a0: { next=0x315a4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=897;break;}
case 0x315a4: { next=0x315aa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=898;break;}
case 0x315aa: { next=0x315b4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=899;break;}
case 0x315b4: { next=0x315b8;
if(memcmp(g_rom+pc,"\x61\x00\x04\xf2",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x315b8u);
next=target;
slot=900;break;}
case 0x315b8: { next=0x315ba;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=901;break;}
case 0x315ba: { next=0x315c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x315c0u);
next=target;
slot=902;break;}
case 0x315c0: { next=0x315c2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=903;break;}
case 0x315c2: { next=0x315c8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=904;break;}
case 0x31632: { next=0x31638;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x07\x00\x00",6))return 0;
uint32_t value=0x70000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=905;break;}
case 0x31638: { next=0x3163a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=906;break;}
case 0x3163a: { next=0x31640;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=907;break;}
case 0x31640: { next=0x31642;
if(memcmp(g_rom+pc,"\x76\x06",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[3],4);
slot=908;break;}
case 0x31642: { next=0x31646;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31652u;
slot=909;break;}
case 0x31646: { next=0x31648;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=910;break;}
case 0x31648: { next=0x3164c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=911;break;}
case 0x3164c: { next=0x31652;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=912;break;}
case 0x31652: { next=0x31658;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x08\x6c",6))return 0;
uint32_t value=0x3086cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=913;break;}
case 0x31658: { next=0x3165e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x60",6))return 0;
uint32_t target=0x29960u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3165eu);
next=target;
slot=914;break;}
case 0x3165e: { next=0x31660;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=915;break;}
case 0x31660: { next=0x31666;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31666u);
next=target;
slot=916;break;}
case 0x31666: { next=0x3166c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=917;break;}
case 0x31742: { next=0x31748;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[2]=value;
slot=918;break;}
case 0x31748: { next=0x3174a;
if(memcmp(g_rom+pc,"\x61\x34",2))return 0;
uint32_t target=0x3177eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3174au);
next=target;
slot=919;break;}
case 0x3174a: { next=0x3174c;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=920;break;}
case 0x3174c: { next=0x3174e;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x31754u:next;
slot=921;break;}
case 0x3174e: { next=0x31754;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31754u);
next=target;
slot=922;break;}
case 0x31754: { next=0x3175a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=923;break;}
case 0x3175a: { next=0x31760;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=924;break;}
case 0x31760: { next=0x31766;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=925;break;}
case 0x31766: { next=0x31768;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=926;break;}
case 0x31768: { next=0x3176c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31778u;
slot=927;break;}
case 0x3176c: { next=0x3176e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=928;break;}
case 0x3176e: { next=0x31772;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=929;break;}
case 0x31772: { next=0x31778;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=930;break;}
case 0x31778: { next=0x3177e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=931;break;}
case 0x3177e: { next=0x31782;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x20",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[2]);
g_cpu.A[7]=base;
slot=932;break;}
case 0x31782: { next=0x31788;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31788u);
next=target;
slot=933;break;}
case 0x31788: { next=0x3178c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=934;break;}
case 0x3178c: { next=0x31792;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31792u);
next=target;
slot=935;break;}
case 0x31792: { next=0x31798;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31798u);
next=target;
slot=936;break;}
case 0x31798: { next=0x3179a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=937;break;}
case 0x3179a: { next=0x317a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x317a0u);
next=target;
slot=938;break;}
case 0x317a0: { next=0x317a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x6d\xa0",6))return 0;
uint32_t target=0x26da0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x317a6u);
next=target;
slot=939;break;}
case 0x317a6: { next=0x317aa;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=940;break;}
case 0x317aa: { next=0x317ac;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=941;break;}
case 0x317ac: { next=0x317b2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=942;break;}
case 0x317b2: { next=0x317b8;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=943;break;}
case 0x317b8: { next=0x317be;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=944;break;}
case 0x317be: { next=0x317c4;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=945;break;}
case 0x317c4: { next=0x317c8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x317d4u;
slot=946;break;}
case 0x317c8: { next=0x317ca;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=947;break;}
case 0x317ca: { next=0x317ce;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=948;break;}
case 0x317ce: { next=0x317d4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=949;break;}
case 0x317d4: { next=0x317da;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x19",6))return 0;
uint32_t value=0x19u & 0xffffffffu;
g_cpu.A[2]=value;
slot=950;break;}
case 0x317da: { next=0x317e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x317e0u);
next=target;
slot=951;break;}
case 0x317e0: { next=0x317e6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=952;break;}
case 0x32d38: { next=0x32d3e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=953;break;}
case 0x33502: { next=0x33506;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x09",4))return 0;
uint32_t value=0x9u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=954;break;}
case 0x33506: { next=0x3350c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=955;break;}
case 0x3350c: { next=0x33516;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x35\x30\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x33530u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=956;break;}
case 0x33516: { next=0x3351c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3351cu);
next=target;
slot=957;break;}
case 0x3351c: { next=0x3351e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=958;break;}
case 0x3351e: { next=0x33524;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33524u);
next=target;
slot=959;break;}
case 0x33524: { next=0x33526;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=960;break;}
case 0x33526: { next=0x33528;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=961;break;}
case 0x33528: { next=0x3352a;
if(memcmp(g_rom+pc,"\x66\xdc",2))return 0;
next=((g_cpu.SR&4)==0)?0x33506u:next;
slot=962;break;}
case 0x3352a: { next=0x33530;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=963;break;}
case 0x33530: { next=0x33536;
if(memcmp(g_rom+pc,"\x3b\x7c\x01\x04\x00\x04",6))return 0;
uint32_t value=0x104u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=964;break;}
case 0x33536: { next=0x33538;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=965;break;}
case 0x33538: { next=0x3353e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3353eu);
next=target;
slot=966;break;}
case 0x3353e: { next=0x33546;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=967;break;}
case 0x33546: { next=0x3354a;
if(memcmp(g_rom+pc,"\x20\x2b\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (54)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=968;break;}
case 0x3354a: { next=0x3354c;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=969;break;}
case 0x3354c: { next=0x33552;
if(memcmp(g_rom+pc,"\x4d\xf9\x00\x00\x9c\x62",6))return 0;
g_cpu.A[6]=0x9c62u;
slot=970;break;}
case 0x33552: { next=0x33554;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=971;break;}
case 0x33554: { next=0x33556;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=972;break;}
case 0x33556: { next=0x3355a;
if(memcmp(g_rom+pc,"\x2c\x76\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.A[6]=value;
slot=973;break;}
case 0x3355a: { next=0x3355c;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=974;break;}
case 0x3355c: { next=0x33560;
if(memcmp(g_rom+pc,"\x2c\x6e\x00\x24",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (36)));
g_cpu.A[6]=value;
slot=975;break;}
case 0x33560: { next=0x33566;
if(memcmp(g_rom+pc,"\x11\x76\x00\x00\x00\x48",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=976;break;}
case 0x33566: { next=0x3356a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=977;break;}
case 0x3356a: { next=0x3356e;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x90",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=978;break;}
case 0x3356e: { next=0x33570;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=979;break;}
case 0x33570: { next=0x33572;
if(memcmp(g_rom+pc,"\x20\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[0]=value;
slot=980;break;}
case 0x33572: { next=0x33578;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33578u);
next=target;
slot=981;break;}
case 0x33578: { next=0x3357c;
if(memcmp(g_rom+pc,"\x4c\xdf\x09\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=982;break;}
case 0x3357c: { next=0x33584;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\x00\x03\x00\x18",8))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=983;break;}
case 0x33584: { next=0x33588;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=984;break;}
case 0x33588: { next=0x3358c;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x0a",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<10))?0:4);
g_cpu.D[0]|=(1u<<10);
slot=985;break;}
case 0x3358c: { next=0x33590;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=986;break;}
case 0x33590: { next=0x33598;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\xb3\x7e\x00\x32",8))return 0;
uint32_t value=0xb37eu & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=987;break;}
case 0x33598: { next=0x3359e;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=988;break;}
case 0x3359e: { next=0x335a4;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\x03\x00\x3e",6))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=989;break;}
case 0x335a4: { next=0x335a6;
if(memcmp(g_rom+pc,"\x66\x0e",2))return 0;
next=((g_cpu.SR&4)==0)?0x335b4u:next;
slot=990;break;}
case 0x335b4: { next=0x335ba;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=991;break;}
case 0x335ba: { next=0x335c0;
if(memcmp(g_rom+pc,"\x21\x6b\x00\x36\x00\x36",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (54)));
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=992;break;}
case 0x335c0: { next=0x335c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x335c6u);
next=target;
slot=993;break;}
case 0x335c6: { next=0x335cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\x22",6))return 0;
uint32_t target=0x34422u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x335ccu);
next=target;
slot=994;break;}
case 0x335cc: { next=0x335ce;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=995;break;}
case 0x335ce: { next=0x335d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x335d4u);
next=target;
slot=996;break;}
case 0x335d4: { next=0x335d6;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=997;break;}
case 0x335d6: { next=0x335dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\xac",6))return 0;
uint32_t target=0x345acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x335dcu);
next=target;
slot=998;break;}
case 0x335dc: { next=0x335e2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=999;break;}
case 0x3d268: { next=0x3d26a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1000;break;}
case 0x3d26a: { next=0x3d26e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1001;break;}
case 0x3d26e: { next=0x3d270;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1002;break;}
case 0x3d270: { next=0x3d274;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1003;break;}
case 0x3d274: { next=0x3d276;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1004;break;}
case 0x3d276: { next=0x3d278;
if(memcmp(g_rom+pc,"\x66\x1c",2))return 0;
next=((g_cpu.SR&4)==0)?0x3d294u:next;
slot=1005;break;}
case 0x3d278: { next=0x3d27a;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1006;break;}
case 0x3d27a: { next=0x3d27e;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3a",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (58)),(uint16_t)(value));
render_nz(value,2);
slot=1007;break;}
case 0x3d27e: { next=0x3d280;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=1008;break;}
case 0x3d280: { next=0x3d286;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4a\xec",6))return 0;
uint32_t target=0x14aecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3d286u);
next=target;
slot=1009;break;}
case 0x3d286: { next=0x3d28c;
if(memcmp(g_rom+pc,"\x93\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]-=value;
slot=1010;break;}
case 0x3d28c: { next=0x3d28e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1011;break;}
case 0x3d28e: { next=0x3d294;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3d294u);
next=target;
slot=1012;break;}
case 0x3d294: { next=0x3d298;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1013;break;}
case 0x3d298: { next=0x3d29e;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]+=value;
slot=1014;break;}
case 0x3d29e: { next=0x3d2a0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1015;break;}
case 0x3d2a0: { next=0x3d2a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3d2a6u);
next=target;
slot=1016;break;}
case 0x3d2a6: { next=0x3d2a8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1017;break;}
case 0x3d2a8: { next=0x3d2aa;
if(memcmp(g_rom+pc,"\x60\x02",2))return 0;
next=(1)?0x3d2acu:next;
slot=1018;break;}
case 0x3d2aa: { next=0x3d2ac;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1019;break;}
case 0x3d2ac: { next=0x3d2b0;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (58)),(uint16_t)(value));
render_nz(value,2);
slot=1020;break;}
case 0x3d2b0: { next=0x3d2b2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1021;break;}
case 0x3dd42: { next=0x3dd46;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=1022;break;}
case 0x3dd46: { next=0x3dd48;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1023;break;}
case 0x3dd48: { next=0x3dd4c;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[2]=value;
slot=1024;break;}
case 0x3dd4c: { next=0x3dd4e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1025;break;}
case 0x4659a: { next=0x4659c;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1026;break;}
case 0x4659c: { next=0x465a0;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=1027;break;}
case 0x465a0: { next=0x465a6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1028;break;}
case 0x465a6: { next=0x465a8;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1029;break;}
case 0x465a8: { next=0x465ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x465aeu);
next=target;
slot=1030;break;}
case 0x465ae: { next=0x465b0;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=1031;break;}
case 0x465b0: { next=0x465b2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1032;break;}
case 0x4ba22: { next=0x4ba28;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xef\x52",6))return 0;
uint32_t value=m68k_read32(0xffef52u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=1033;break;}
case 0x4ba28: { next=0x4ba2a;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4ba36u:next;
slot=1034;break;}
case 0x4ba2a: { next=0x4ba30;
if(memcmp(g_rom+pc,"\x00\x76\x00\x20\x08\x26",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1035;break;}
case 0x4ba30: { next=0x4ba34;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1036;break;}
case 0x4ba34: { next=0x4ba36;
if(memcmp(g_rom+pc,"\x66\xf4",2))return 0;
next=((g_cpu.SR&4)==0)?0x4ba2au:next;
slot=1037;break;}
case 0x4ba36: { next=0x4ba38;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1038;break;}
case 0x4f36c: { next=0x4f372;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x03\x00",6))return 0;
g_cpu.A[1]=0xff0300u;
slot=1039;break;}
case 0x4f372: { next=0x4f376;
if(memcmp(g_rom+pc,"\x30\x29\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1040;break;}
case 0x4f376: { next=0x4f37a;
if(memcmp(g_rom+pc,"\x32\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1041;break;}
case 0x4f37a: { next=0x4f37c;
if(memcmp(g_rom+pc,"\x92\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=1042;break;}
case 0x4f37c: { next=0x4f37e;
if(memcmp(g_rom+pc,"\xe2\x41",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x8000u);}
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=1043;break;}
case 0x4f37e: { next=0x4f382;
if(memcmp(g_rom+pc,"\x31\x41\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=1044;break;}
case 0x4f382: { next=0x4f388;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x03\x32",6))return 0;
g_cpu.A[1]=0xff0332u;
slot=1045;break;}
case 0x4f388: { next=0x4f38c;
if(memcmp(g_rom+pc,"\x30\x29\x00\x16",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (22)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1046;break;}
case 0x4f38c: { next=0x4f390;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1047;break;}
case 0x4f390: { next=0x4f392;
if(memcmp(g_rom+pc,"\x92\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=1048;break;}
case 0x4f392: { next=0x4f396;
if(memcmp(g_rom+pc,"\x31\x41\x00\x30",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=1049;break;}
case 0x4f396: { next=0x4f398;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1050;break;}
case 0x4f5e6: { next=0x4f5ea;
if(memcmp(g_rom+pc,"\x52\x28\x00\x4b",4))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[0] + (75)));
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8((uint32_t)(g_cpu.A[0] + (75)),(uint8_t)(value));
slot=1051;break;}
case 0x4f5ea: { next=0x4f5f0;
if(memcmp(g_rom+pc,"\x0c\x28\x00\x04\x00\x4b",6))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[0] + (75)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=1052;break;}
case 0x4f5f0: { next=0x4f5f2;
if(memcmp(g_rom+pc,"\x65\x1c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x4f60eu:next;
slot=1053;break;}
case 0x4f5f2: { next=0x4f5f6;
if(memcmp(g_rom+pc,"\x42\x28\x00\x4b",4))return 0;
m68k_write8((uint32_t)(g_cpu.A[0] + (75)),(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1054;break;}
case 0x4f5f6: { next=0x4f5fa;
if(memcmp(g_rom+pc,"\x20\x28\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (54)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1055;break;}
case 0x4f5fa: { next=0x4f5fc;
if(memcmp(g_rom+pc,"\x52\x80",2))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1056;break;}
case 0x4f5fc: { next=0x4f602;
if(memcmp(g_rom+pc,"\x0c\x80\x80\x17\x01\x47",6))return 0;
uint32_t b=0x80170147u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1057;break;}
case 0x4f602: { next=0x4f604;
if(memcmp(g_rom+pc,"\x63\x06",2))return 0;
next=((g_cpu.SR&5)!=0)?0x4f60au:next;
slot=1058;break;}
case 0x4f604: { next=0x4f60a;
if(memcmp(g_rom+pc,"\x20\x3c\x80\x17\x01\x40",6))return 0;
uint32_t value=0x80170140u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1059;break;}
case 0x4f60a: { next=0x4f60e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x36",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1060;break;}
case 0x4f60e: { next=0x4f614;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x1e\x2e",6))return 0;
next=0x11e2eu;
slot=1061;break;}
case 0x56876: { next=0x5687c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x1d",6))return 0;
uint32_t value=0x11du & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1062;break;}
case 0x5687c: { next=0x56882;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x67\x42",6))return 0;
uint32_t target=0x56742u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56882u);
next=target;
slot=1063;break;}
case 0x56882: { next=0x56888;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x00\x0c",6))return 0;
uint32_t value=0x2000cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1064;break;}
case 0x56888: { next=0x5688c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56898u;
slot=1065;break;}
case 0x5688c: { next=0x5688e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1066;break;}
case 0x5688e: { next=0x56892;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1067;break;}
case 0x56892: { next=0x56898;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=1068;break;}
case 0x56898: { next=0x5689a;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1069;break;}
case 0x5689a: { next=0x568a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568a0u);
next=target;
slot=1070;break;}
case 0x568a0: { next=0x568a6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x08",6))return 0;
uint32_t value=0x30008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1071;break;}
case 0x568a6: { next=0x568ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568acu);
next=target;
slot=1072;break;}
case 0x568ac: { next=0x568b2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x10",6))return 0;
uint32_t value=0x10u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1073;break;}
case 0x568b2: { next=0x568b4;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1074;break;}
case 0x568b4: { next=0x568ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568bau);
next=target;
slot=1075;break;}
case 0x568ba: { next=0x568c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568c0u);
next=target;
slot=1076;break;}
case 0x568c0: { next=0x568c4;
if(memcmp(g_rom+pc,"\x65\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x568d0u:next;
slot=1077;break;}
case 0x568c4: { next=0x568c6;
if(memcmp(g_rom+pc,"\x70\x1a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[0],4);
slot=1078;break;}
case 0x568c6: { next=0x568cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568ccu);
next=target;
slot=1079;break;}
case 0x568cc: { next=0x568d0;
if(memcmp(g_rom+pc,"\x65\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x568eau:next;
slot=1080;break;}
case 0x568ea: { next=0x568f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x04",6))return 0;
uint32_t value=0xfff604u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1081;break;}
case 0x568f0: { next=0x568f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568f6u);
next=target;
slot=1082;break;}
case 0x568f6: { next=0x568fc;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=1083;break;}
case 0x568fc: { next=0x56900;
if(memcmp(g_rom+pc,"\x66\x00\xff\xda",4))return 0;
next=((g_cpu.SR&4)==0)?0x568d8u:next;
slot=1084;break;}
case 0x56900: { next=0x56902;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1085;break;}
case 0x56902: { next=0x56908;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56908u);
next=target;
slot=1086;break;}
case 0x56a52: { next=0x56a58;
if(memcmp(g_rom+pc,"\x31\x7c\x02\x68\x00\x10",6))return 0;
uint32_t value=0x268u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1087;break;}
case 0x56a58: { next=0x56a5e;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xf6",6))return 0;
uint32_t value=m68k_read16(0xff01f6u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1088;break;}
case 0x56a5e: { next=0x56a64;
if(memcmp(g_rom+pc,"\xb2\x79\x00\xff\x01\x32",6))return 0;
uint32_t b=m68k_read16(0xff0132u);
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1089;break;}
case 0x56a64: { next=0x56a66;
if(memcmp(g_rom+pc,"\x66\x08",2))return 0;
next=((g_cpu.SR&4)==0)?0x56a6eu:next;
slot=1090;break;}
case 0x56a66: { next=0x56a6c;
if(memcmp(g_rom+pc,"\x06\x68\x00\x90\x00\x10",6))return 0;
uint32_t b=0x90u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
slot=1091;break;}
case 0x56a6c: { next=0x56a6e;
if(memcmp(g_rom+pc,"\x60\x18",2))return 0;
next=(1)?0x56a86u:next;
slot=1092;break;}
case 0x56a86: { next=0x56a8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x71\x40",6))return 0;
uint32_t target=0x57140u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56a8cu);
next=target;
slot=1093;break;}
case 0x56a8c: { next=0x56a94;
if(memcmp(g_rom+pc,"\x33\xfc\x05\x00\x00\xff\xf5\x00",8))return 0;
uint32_t value=0x500u & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=1094;break;}
case 0x56a94: { next=0x56a9c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x03\x00\xff\xa0\x2d",8))return 0;
uint32_t value=0x3u & 0xffu;
m68k_write8(0xffa02du,(uint8_t)(value));
render_nz(value,1);
slot=1095;break;}
case 0x56a9c: { next=0x56aa2;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1096;break;}
case 0x56aa2: { next=0x56aa6;
if(memcmp(g_rom+pc,"\x04\x40\x00\x90",4))return 0;
uint32_t b=0x90u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1097;break;}
case 0x56aa6: { next=0x56aaa;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1098;break;}
case 0x56aaa: { next=0x56ab0;
if(memcmp(g_rom+pc,"\x02\x68\xff\xdf\x00\x26",6))return 0;
uint32_t b=0xffdfu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
uint32_t value=a&b;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1099;break;}
case 0x56ab0: { next=0x56ab6;
if(memcmp(g_rom+pc,"\x02\x68\xff\xef\x00\x26",6))return 0;
uint32_t b=0xffefu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
uint32_t value=a&b;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1100;break;}
case 0x56ab6: { next=0x56ab8;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1101;break;}
case 0x56ab8: { next=0x56abe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56abeu);
next=target;
slot=1102;break;}
case 0x56abe: { next=0x56ac2;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1103;break;}
case 0x56ac2: { next=0x56ac8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56ac8u);
next=target;
slot=1104;break;}
case 0x56ac8: { next=0x56aca;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1105;break;}
case 0x56aca: { next=0x56ace;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1106;break;}
case 0x56ace: { next=0x56ad0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1107;break;}
case 0x56ad0: { next=0x56ad6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56ad6u);
next=target;
slot=1108;break;}
case 0x56ad6: { next=0x56ad8;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=1109;break;}
case 0x56ad8: { next=0x56ada;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1110;break;}
case 0x56ada: { next=0x56ade;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56aeau;
slot=1111;break;}
case 0x56ade: { next=0x56ae0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1112;break;}
case 0x56ae0: { next=0x56ae4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1113;break;}
case 0x56ae4: { next=0x56aea;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1114;break;}
case 0x56aea: { next=0x56aec;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1115;break;}
case 0x56aec: { next=0x56aee;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1116;break;}
case 0x56aee: { next=0x56af2;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x56aceu:next;
slot=1117;break;}
case 0x56af2: { next=0x56af4;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1118;break;}
case 0x56af4: { next=0x56af6;
if(memcmp(g_rom+pc,"\x29\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1119;break;}
case 0x56af6: { next=0x56afc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56afcu);
next=target;
slot=1120;break;}
case 0x56afc: { next=0x56b00;
if(memcmp(g_rom+pc,"\x3e\x3c\x00\x80",4))return 0;
uint32_t value=0x80u & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1121;break;}
case 0x56b00: { next=0x56b06;
if(memcmp(g_rom+pc,"\xb7\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[3];
render_arith(a,b,a-b,4,0,1);
slot=1122;break;}
case 0x56b06: { next=0x56b08;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x56b0cu:next;
slot=1123;break;}
case 0x56b0c: { next=0x56b0e;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1124;break;}
case 0x56b0e: { next=0x56b16;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x17\x01\x37\x00\x36",8))return 0;
uint32_t value=0x80170137u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1125;break;}
case 0x56b16: { next=0x56b1e;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1126;break;}
case 0x56b1e: { next=0x56b22;
if(memcmp(g_rom+pc,"\x31\x47\x00\x22",4))return 0;
uint32_t value=g_cpu.D[7] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1127;break;}
case 0x56b22: { next=0x56b28;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x52\x00\x48",6))return 0;
uint32_t value=0x52u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1128;break;}
case 0x56b28: { next=0x56b2e;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1129;break;}
case 0x56b2e: { next=0x56b34;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (20)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1130;break;}
case 0x56b34: { next=0x56b3a;
if(memcmp(g_rom+pc,"\x04\x68\x00\x2c\x00\x14",6))return 0;
uint32_t b=0x2cu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
slot=1131;break;}
case 0x56b3a: { next=0x56b40;
if(memcmp(g_rom+pc,"\x31\x7c\x60\x00\x00\x18",6))return 0;
uint32_t value=0x6000u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1132;break;}
case 0x56b40: { next=0x56b46;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1133;break;}
case 0x56b46: { next=0x56b4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b4cu);
next=target;
slot=1134;break;}
case 0x56b4c: { next=0x56b50;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x1d",4))return 0;
uint32_t value=0x1du & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1135;break;}
case 0x56b50: { next=0x56b56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b56u);
next=target;
slot=1136;break;}
case 0x56b56: { next=0x56b58;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1137;break;}
case 0x56b58: { next=0x56b5c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1138;break;}
case 0x56b5c: { next=0x56b62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b62u);
next=target;
slot=1139;break;}
case 0x56b62: { next=0x56b68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x70\x54",6))return 0;
uint32_t target=0x57054u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b68u);
next=target;
slot=1140;break;}
case 0x56b68: { next=0x56b6c;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1141;break;}
case 0x56b6c: { next=0x56b6e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1142;break;}
case 0x56b6e: { next=0x56b74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b74u);
next=target;
slot=1143;break;}
case 0x56b74: { next=0x56b7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b7au);
next=target;
slot=1144;break;}
case 0x56b7a: { next=0x56b80;
if(memcmp(g_rom+pc,"\x45\xf9\x00\x05\x70\x0c",6))return 0;
g_cpu.A[2]=0x5700cu;
slot=1145;break;}
case 0x56b80: { next=0x56b82;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1146;break;}
case 0x56b82: { next=0x56b84;
if(memcmp(g_rom+pc,"\xe7\x4f",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t carry=(a>>13)&1;
uint32_t value=(a<<3)&0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1147;break;}
case 0x56b84: { next=0x56b8c;
if(memcmp(g_rom+pc,"\x23\xf2\x70\x04\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (int32_t)(int16_t)g_cpu.D[7] + (4)));
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1148;break;}
case 0x56b8c: { next=0x56b90;
if(memcmp(g_rom+pc,"\x2e\x32\x70\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (int32_t)(int16_t)g_cpu.D[7] + (0)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=1149;break;}
case 0x56b90: { next=0x56b92;
if(memcmp(g_rom+pc,"\x6b\x04",2))return 0;
next=((g_cpu.SR&8)!=0)?0x56b96u:next;
slot=1150;break;}
case 0x56b92: { next=0x56b96;
if(memcmp(g_rom+pc,"\x4e\xb6\x78\x00",4))return 0;
uint32_t target=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56b96u);
next=target;
slot=1151;break;}
case 0x56b96: { next=0x56b9c;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=1152;break;}
case 0x56b9c: { next=0x56b9e;
if(memcmp(g_rom+pc,"\x67\x22",2))return 0;
next=((g_cpu.SR&4)!=0)?0x56bc0u:next;
slot=1153;break;}
case 0x56b9e: { next=0x56ba2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x18",4))return 0;
g_cpu.A[6]=0x56bb8u;
slot=1154;break;}
case 0x56ba2: { next=0x56ba8;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x05\x70\x66",6))return 0;
uint32_t b=0x57066u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1155;break;}
case 0x56ba8: { next=0x56baa;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x56baeu:next;
slot=1156;break;}
case 0x56baa: { next=0x56bae;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x14",4))return 0;
g_cpu.A[6]=0x56bc0u;
slot=1157;break;}
case 0x56bae: { next=0x56bb0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1158;break;}
case 0x56bb0: { next=0x56bb4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1159;break;}
case 0x56bb4: { next=0x56bb8;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1160;break;}
case 0x56bb8: { next=0x56bba;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=1161;break;}
case 0x56bba: { next=0x56bc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56bc0u);
next=target;
slot=1162;break;}
case 0x56bc0: { next=0x56bc2;
if(memcmp(g_rom+pc,"\x52\x4b",2))return 0;
g_cpu.A[3]+=1;
slot=1163;break;}
case 0x56bc2: { next=0x56bc4;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1164;break;}
case 0x56bc4: { next=0x56bc8;
if(memcmp(g_rom+pc,"\x0c\x47\x00\x09",4))return 0;
uint32_t b=0x9u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1165;break;}
case 0x56bc8: { next=0x56bcc;
if(memcmp(g_rom+pc,"\x66\x00\xff\xa2",4))return 0;
next=((g_cpu.SR&4)==0)?0x56b6cu:next;
slot=1166;break;}
case 0x56bcc: { next=0x56bd0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1167;break;}
case 0x56bd0: { next=0x56bd6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56bd6u);
next=target;
slot=1168;break;}
case 0x56bd6: { next=0x56bdc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56bdcu);
next=target;
slot=1169;break;}
case 0x56bdc: { next=0x56be2;
if(memcmp(g_rom+pc,"\x06\x68\x00\x18\x00\x14",6))return 0;
uint32_t b=0x18u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
slot=1170;break;}
case 0x56be2: { next=0x56be8;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x00\x00\x20",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (32)),(uint16_t)(value));
render_nz(value,2);
slot=1171;break;}
case 0x56be8: { next=0x56bee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56beeu);
next=target;
slot=1172;break;}
case 0x56bee: { next=0x56bf0;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=1173;break;}
case 0x56bf0: { next=0x56bf6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56bf6u);
next=target;
slot=1174;break;}
case 0x56bf6: { next=0x56bf8;
if(memcmp(g_rom+pc,"\x26\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[3]=value;
slot=1175;break;}
case 0x56bf8: { next=0x56bfe;
if(memcmp(g_rom+pc,"\x37\x7c\x00\x00\x00\x3e",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[3] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1176;break;}
case 0x56bfe: { next=0x56c04;
if(memcmp(g_rom+pc,"\x00\x6b\x00\x20\x00\x26",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (38)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[3] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1177;break;}
case 0x56c04: { next=0x56c06;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=1178;break;}
case 0x56c06: { next=0x56c10;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x6c\x3a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x56c3au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1179;break;}
case 0x56c10: { next=0x56c16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56c16u);
next=target;
slot=1180;break;}
case 0x56c16: { next=0x56c18;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1181;break;}
case 0x56c18: { next=0x56c1c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56c28u;
slot=1182;break;}
case 0x56c1c: { next=0x56c1e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1183;break;}
case 0x56c1e: { next=0x56c22;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1184;break;}
case 0x56c22: { next=0x56c28;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1185;break;}
case 0x56c3a: { next=0x56c3c;
if(memcmp(g_rom+pc,"\x70\x3c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3c;
render_nz(g_cpu.D[0],4);
slot=1186;break;}
case 0x56c3c: { next=0x56c42;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56c42u);
next=target;
slot=1187;break;}
case 0x56c42: { next=0x56c46;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56c52u;
slot=1188;break;}
case 0x56c46: { next=0x56c48;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1189;break;}
case 0x56c48: { next=0x56c4c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1190;break;}
case 0x56c4c: { next=0x56c52;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\x66",6))return 0;
next=0x57066u;
slot=1191;break;}
case 0x56c52: { next=0x56c54;
if(memcmp(g_rom+pc,"\x70\x2d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2d;
render_nz(g_cpu.D[0],4);
slot=1192;break;}
case 0x56c54: { next=0x56c5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56c5au);
next=target;
slot=1193;break;}
case 0x56c5a: { next=0x56c5e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56c6au;
slot=1194;break;}
case 0x56c5e: { next=0x56c60;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1195;break;}
case 0x56c60: { next=0x56c64;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1196;break;}
case 0x56c64: { next=0x56c6a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\xac",6))return 0;
next=0x570acu;
slot=1197;break;}
case 0x56c6a: { next=0x56c6c;
if(memcmp(g_rom+pc,"\x70\x2d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2d;
render_nz(g_cpu.D[0],4);
slot=1198;break;}
case 0x56c6c: { next=0x56c72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56c72u);
next=target;
slot=1199;break;}
case 0x56c72: { next=0x56c76;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56c82u;
slot=1200;break;}
case 0x56c76: { next=0x56c78;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1201;break;}
case 0x56c78: { next=0x56c7c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1202;break;}
case 0x56c7c: { next=0x56c82;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\x66",6))return 0;
next=0x57066u;
slot=1203;break;}
case 0x56c82: { next=0x56c84;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=1204;break;}
case 0x56c84: { next=0x56c8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56c8au);
next=target;
slot=1205;break;}
case 0x56c8a: { next=0x56c8e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56c9au;
slot=1206;break;}
case 0x56c8e: { next=0x56c90;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1207;break;}
case 0x56c90: { next=0x56c94;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1208;break;}
case 0x56c94: { next=0x56c9a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\xac",6))return 0;
next=0x570acu;
slot=1209;break;}
case 0x56c9a: { next=0x56c9c;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=1210;break;}
case 0x56c9c: { next=0x56ca2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56ca2u);
next=target;
slot=1211;break;}
case 0x56ca2: { next=0x56ca6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56cb2u;
slot=1212;break;}
case 0x56ca6: { next=0x56ca8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1213;break;}
case 0x56ca8: { next=0x56cac;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1214;break;}
case 0x56cac: { next=0x56cb2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\x66",6))return 0;
next=0x57066u;
slot=1215;break;}
case 0x56cb2: { next=0x56cb4;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1216;break;}
case 0x56cb4: { next=0x56cba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56cbau);
next=target;
slot=1217;break;}
case 0x56cba: { next=0x56cbe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56ccau;
slot=1218;break;}
case 0x56cbe: { next=0x56cc0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1219;break;}
case 0x56cc0: { next=0x56cc4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1220;break;}
case 0x56cc4: { next=0x56cca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\xac",6))return 0;
next=0x570acu;
slot=1221;break;}
case 0x56cca: { next=0x56ccc;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1222;break;}
case 0x56ccc: { next=0x56cd2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56cd2u);
next=target;
slot=1223;break;}
case 0x56cd2: { next=0x56cd6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56ce2u;
slot=1224;break;}
case 0x56cd6: { next=0x56cd8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1225;break;}
case 0x56cd8: { next=0x56cdc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1226;break;}
case 0x56cdc: { next=0x56ce2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\x66",6))return 0;
next=0x57066u;
slot=1227;break;}
case 0x56ce2: { next=0x56ce4;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1228;break;}
case 0x56ce4: { next=0x56cea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56ceau);
next=target;
slot=1229;break;}
case 0x56cea: { next=0x56cee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56cfau;
slot=1230;break;}
case 0x56cee: { next=0x56cf0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1231;break;}
case 0x56cf0: { next=0x56cf4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1232;break;}
case 0x56cf4: { next=0x56cfa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\xac",6))return 0;
next=0x570acu;
slot=1233;break;}
case 0x56cfa: { next=0x56cfc;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=1234;break;}
case 0x56cfc: { next=0x56d02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d02u);
next=target;
slot=1235;break;}
case 0x56d02: { next=0x56d06;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56d12u;
slot=1236;break;}
case 0x56d06: { next=0x56d08;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1237;break;}
case 0x56d08: { next=0x56d0c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1238;break;}
case 0x56d0c: { next=0x56d12;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x70\x66",6))return 0;
next=0x57066u;
slot=1239;break;}
case 0x56d12: { next=0x56d14;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=1240;break;}
case 0x56d14: { next=0x56d1a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d1au);
next=target;
slot=1241;break;}
case 0x56d1a: { next=0x56d1c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1242;break;}
case 0x56d1c: { next=0x56d22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d22u);
next=target;
slot=1243;break;}
case 0x56d22: { next=0x56d28;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x00",6))return 0;
uint32_t value=0x0u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1244;break;}
case 0x56d28: { next=0x56d2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d2eu);
next=target;
slot=1245;break;}
case 0x56d2e: { next=0x56d34;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1246;break;}
case 0x56d34: { next=0x56d3a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1247;break;}
case 0x56d3a: { next=0x56d42;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x0e\x00\xff\x02\x0d",8))return 0;
uint32_t value=0xeu & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1248;break;}
case 0x56d42: { next=0x56d4a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=1249;break;}
case 0x56d4a: { next=0x56d4c;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=1250;break;}
case 0x56d4c: { next=0x56d52;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d52u);
next=target;
slot=1251;break;}
case 0x56d52: { next=0x56d5a;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x0d\x00\xff\x01\x4c",8))return 0;
uint32_t value=0xdu & 0xffffu;
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1252;break;}
case 0x56d5a: { next=0x56d60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x13\xc2",6))return 0;
uint32_t target=0x113c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d60u);
next=target;
slot=1253;break;}
case 0x56d60: { next=0x56d62;
if(memcmp(g_rom+pc,"\x70\x28",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[0],4);
slot=1254;break;}
case 0x56d62: { next=0x56d68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d68u);
next=target;
slot=1255;break;}
case 0x56d68: { next=0x56d6e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1256;break;}
case 0x56d6e: { next=0x56d74;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1257;break;}
case 0x56d74: { next=0x56d7c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1258;break;}
case 0x56d7c: { next=0x56d84;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=1259;break;}
case 0x56d84: { next=0x56d88;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x65",4))return 0;
uint32_t value=0x65u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1260;break;}
case 0x56d88: { next=0x56d8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x50",6))return 0;
uint32_t target=0x10b50u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d8eu);
next=target;
slot=1261;break;}
case 0x56d8e: { next=0x56d90;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1262;break;}
case 0x56d90: { next=0x56d94;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x67",4))return 0;
uint32_t value=0x67u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1263;break;}
case 0x56d94: { next=0x56d9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56d9au);
next=target;
slot=1264;break;}
case 0x56d9a: { next=0x56d9c;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1265;break;}
case 0x56d9c: { next=0x56da2;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x01\x26",6))return 0;
g_cpu.A[1]=0xff0126u;
slot=1266;break;}
case 0x56da2: { next=0x56daa;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\xf5\x1e",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xfff51eu);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1267;break;}
case 0x56daa: { next=0x56dac;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x56db2u:next;
slot=1268;break;}
case 0x56db2: { next=0x56db4;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1269;break;}
case 0x56db4: { next=0x56db6;
if(memcmp(g_rom+pc,"\x30\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1270;break;}
case 0x56db6: { next=0x56db8;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1271;break;}
case 0x56db8: { next=0x56dbe;
if(memcmp(g_rom+pc,"\x06\x80\x00\x05\x4f\x80",6))return 0;
uint32_t b=0x54f80u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1272;break;}
case 0x56dbe: { next=0x56dc2;
if(memcmp(g_rom+pc,"\x22\x76\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.A[1]=value;
slot=1273;break;}
case 0x56dc2: { next=0x56dc8;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1274;break;}
case 0x56dc8: { next=0x56dce;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xff\x00\x40",6))return 0;
uint32_t value=0xffff0040u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1275;break;}
case 0x56dce: { next=0x56dd0;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=1276;break;}
case 0x56dd0: { next=0x56dda;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x1a\x18\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x51a18u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1277;break;}
case 0x56dda: { next=0x56de0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56de0u);
next=target;
slot=1278;break;}
case 0x56de0: { next=0x56de2;
if(memcmp(g_rom+pc,"\x70\x78",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x78;
render_nz(g_cpu.D[0],4);
slot=1279;break;}
case 0x56de2: { next=0x56de8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56de8u);
next=target;
slot=1280;break;}
case 0x56de8: { next=0x56dee;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\x71\x74",6))return 0;
g_cpu.A[1]=0x57174u;
slot=1281;break;}
case 0x56dee: { next=0x56df4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\xff\xff",6))return 0;
uint32_t value=0xffffu & 0xffffffffu;
g_cpu.A[2]=value;
slot=1282;break;}
case 0x56df4: { next=0x56dfa;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xff\x00\x60",6))return 0;
uint32_t value=0xffff0060u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1283;break;}
case 0x56dfa: { next=0x56dfc;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=1284;break;}
case 0x56dfc: { next=0x56e06;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x1a\x18\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x51a18u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1285;break;}
case 0x56e06: { next=0x56e0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56e0cu);
next=target;
slot=1286;break;}
case 0x56e0c: { next=0x56e0e;
if(memcmp(g_rom+pc,"\x70\x78",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x78;
render_nz(g_cpu.D[0],4);
slot=1287;break;}
case 0x56e0e: { next=0x56e14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56e14u);
next=target;
slot=1288;break;}
case 0x56e14: { next=0x56e1a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\x71\x89",6))return 0;
g_cpu.A[1]=0x57189u;
slot=1289;break;}
case 0x56e1a: { next=0x56e20;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\xff\xff",6))return 0;
uint32_t value=0xffffu & 0xffffffffu;
g_cpu.A[2]=value;
slot=1290;break;}
case 0x56e20: { next=0x56e26;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xff\x00\x90",6))return 0;
uint32_t value=0xffff0090u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1291;break;}
case 0x56e26: { next=0x56e28;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=1292;break;}
case 0x56e28: { next=0x56e32;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x1a\x18\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x51a18u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1293;break;}
case 0x56e32: { next=0x56e38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56e38u);
next=target;
slot=1294;break;}
case 0x56e38: { next=0x56e3a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1295;break;}
case 0x56e3a: { next=0x56e40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56e40u);
next=target;
slot=1296;break;}
case 0x56e40: { next=0x56e46;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\x71\x9e",6))return 0;
g_cpu.A[1]=0x5719eu;
slot=1297;break;}
case 0x56e46: { next=0x56e4c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\xff\xff",6))return 0;
uint32_t value=0xffffu & 0xffffffffu;
g_cpu.A[2]=value;
slot=1298;break;}
case 0x56e4c: { next=0x56e52;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xff\x00\xa0",6))return 0;
uint32_t value=0xffff00a0u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1299;break;}
case 0x56e52: { next=0x56e54;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=1300;break;}
case 0x56e54: { next=0x56e5e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x1a\x18\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x51a18u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1301;break;}
case 0x56e5e: { next=0x56e64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56e64u);
next=target;
slot=1302;break;}
case 0x56e64: { next=0x56e6a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1303;break;}
case 0x56e6a: { next=0x56e70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56e70u);
next=target;
slot=1304;break;}
case 0x56e70: { next=0x56e72;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1305;break;}
case 0x56e72: { next=0x56e7a;
if(memcmp(g_rom+pc,"\x25\x7c\x80\x17\x01\x34\x00\x36",8))return 0;
uint32_t value=0x80170134u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1306;break;}
case 0x56e7a: { next=0x56e82;
if(memcmp(g_rom+pc,"\x25\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1307;break;}
case 0x56e82: { next=0x56e88;
if(memcmp(g_rom+pc,"\x35\x68\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
m68k_write16((uint32_t)(g_cpu.A[2] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1308;break;}
case 0x56e88: { next=0x56e8e;
if(memcmp(g_rom+pc,"\x35\x68\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1309;break;}
case 0x56e8e: { next=0x56e94;
if(memcmp(g_rom+pc,"\x15\x7c\x00\x16\x00\x48",6))return 0;
uint32_t value=0x16u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1310;break;}
case 0x56e94: { next=0x56e9a;
if(memcmp(g_rom+pc,"\x35\x68\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1311;break;}
case 0x56e9a: { next=0x56e9e;
if(memcmp(g_rom+pc,"\x53\x6a\x00\x10",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
slot=1312;break;}
case 0x56e9e: { next=0x56ea4;
if(memcmp(g_rom+pc,"\x35\x68\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1313;break;}
case 0x56ea4: { next=0x56eaa;
if(memcmp(g_rom+pc,"\x04\x6a\x00\x60\x00\x14",6))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
slot=1314;break;}
case 0x56eaa: { next=0x56eb0;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x90\x00\x18",6))return 0;
uint32_t value=0x90u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1315;break;}
case 0x56eb0: { next=0x56eb2;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1316;break;}
case 0x56eb2: { next=0x56eb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56eb8u);
next=target;
slot=1317;break;}
case 0x56eb8: { next=0x56ebe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56ebeu);
next=target;
slot=1318;break;}
case 0x56ebe: { next=0x56ec0;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1319;break;}
case 0x56ec0: { next=0x56ec8;
if(memcmp(g_rom+pc,"\x25\x7c\x80\x17\x01\x35\x00\x36",8))return 0;
uint32_t value=0x80170135u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1320;break;}
case 0x56ec8: { next=0x56ed0;
if(memcmp(g_rom+pc,"\x25\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1321;break;}
case 0x56ed0: { next=0x56ed6;
if(memcmp(g_rom+pc,"\x35\x68\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
m68k_write16((uint32_t)(g_cpu.A[2] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1322;break;}
case 0x56ed6: { next=0x56edc;
if(memcmp(g_rom+pc,"\x35\x68\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1323;break;}
case 0x56edc: { next=0x56ee2;
if(memcmp(g_rom+pc,"\x15\x7c\x00\x24\x00\x48",6))return 0;
uint32_t value=0x24u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1324;break;}
case 0x56ee2: { next=0x56ee8;
if(memcmp(g_rom+pc,"\x35\x68\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1325;break;}
case 0x56ee8: { next=0x56eee;
if(memcmp(g_rom+pc,"\x06\x6a\x00\x6c\x00\x10",6))return 0;
uint32_t b=0x6cu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
slot=1326;break;}
case 0x56eee: { next=0x56ef4;
if(memcmp(g_rom+pc,"\x35\x68\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1327;break;}
case 0x56ef4: { next=0x56efa;
if(memcmp(g_rom+pc,"\x04\x6a\x00\x60\x00\x14",6))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
slot=1328;break;}
case 0x56efa: { next=0x56f00;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x90\x00\x18",6))return 0;
uint32_t value=0x90u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1329;break;}
case 0x56f00: { next=0x56f02;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1330;break;}
case 0x56f02: { next=0x56f08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56f08u);
next=target;
slot=1331;break;}
case 0x56f08: { next=0x56f0a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1332;break;}
case 0x56f0a: { next=0x56f10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56f10u);
next=target;
slot=1333;break;}
case 0x56f10: { next=0x56f12;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1334;break;}
case 0x56f12: { next=0x56f1a;
if(memcmp(g_rom+pc,"\x25\x7c\x80\x17\x01\x35\x00\x36",8))return 0;
uint32_t value=0x80170135u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1335;break;}
case 0x56f1a: { next=0x56f22;
if(memcmp(g_rom+pc,"\x25\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1336;break;}
case 0x56f22: { next=0x56f28;
if(memcmp(g_rom+pc,"\x35\x68\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
m68k_write16((uint32_t)(g_cpu.A[2] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1337;break;}
case 0x56f28: { next=0x56f2e;
if(memcmp(g_rom+pc,"\x35\x68\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1338;break;}
case 0x56f2e: { next=0x56f34;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x08\x00\x1e",6))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=1339;break;}
case 0x56f34: { next=0x56f3a;
if(memcmp(g_rom+pc,"\x15\x7c\x00\x24\x00\x48",6))return 0;
uint32_t value=0x24u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1340;break;}
case 0x56f3a: { next=0x56f40;
if(memcmp(g_rom+pc,"\x35\x68\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1341;break;}
case 0x56f40: { next=0x56f46;
if(memcmp(g_rom+pc,"\x04\x6a\x00\x6c\x00\x10",6))return 0;
uint32_t b=0x6cu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
slot=1342;break;}
case 0x56f46: { next=0x56f4c;
if(memcmp(g_rom+pc,"\x35\x68\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1343;break;}
case 0x56f4c: { next=0x56f52;
if(memcmp(g_rom+pc,"\x04\x6a\x00\x60\x00\x14",6))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
slot=1344;break;}
case 0x56f52: { next=0x56f58;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x90\x00\x18",6))return 0;
uint32_t value=0x90u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1345;break;}
case 0x56f58: { next=0x56f5a;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1346;break;}
case 0x56f5a: { next=0x56f60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56f60u);
next=target;
slot=1347;break;}
case 0x56f60: { next=0x56f62;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1348;break;}
case 0x56f62: { next=0x56f68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56f68u);
next=target;
slot=1349;break;}
case 0x56f68: { next=0x56f6a;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1350;break;}
case 0x56f6a: { next=0x56f72;
if(memcmp(g_rom+pc,"\x25\x7c\x80\x17\x01\x35\x00\x36",8))return 0;
uint32_t value=0x80170135u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1351;break;}
case 0x56f72: { next=0x56f7a;
if(memcmp(g_rom+pc,"\x25\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1352;break;}
case 0x56f7a: { next=0x56f80;
if(memcmp(g_rom+pc,"\x35\x68\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
m68k_write16((uint32_t)(g_cpu.A[2] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1353;break;}
case 0x56f80: { next=0x56f86;
if(memcmp(g_rom+pc,"\x35\x68\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1354;break;}
case 0x56f86: { next=0x56f8c;
if(memcmp(g_rom+pc,"\x15\x7c\x00\x24\x00\x48",6))return 0;
uint32_t value=0x24u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1355;break;}
case 0x56f8c: { next=0x56f92;
if(memcmp(g_rom+pc,"\x35\x68\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1356;break;}
case 0x56f92: { next=0x56f98;
if(memcmp(g_rom+pc,"\x04\x6a\x00\x50\x00\x10",6))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
slot=1357;break;}
case 0x56f98: { next=0x56f9e;
if(memcmp(g_rom+pc,"\x35\x68\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1358;break;}
case 0x56f9e: { next=0x56fa4;
if(memcmp(g_rom+pc,"\x06\x6a\x00\x50\x00\x14",6))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
slot=1359;break;}
case 0x56fa4: { next=0x56faa;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x90\x00\x18",6))return 0;
uint32_t value=0x90u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1360;break;}
case 0x56faa: { next=0x56fac;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1361;break;}
case 0x56fac: { next=0x56fb2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56fb2u);
next=target;
slot=1362;break;}
case 0x56fb2: { next=0x56fb4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1363;break;}
case 0x56fb4: { next=0x56fba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56fbau);
next=target;
slot=1364;break;}
case 0x56fba: { next=0x56fbc;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1365;break;}
case 0x56fbc: { next=0x56fc4;
if(memcmp(g_rom+pc,"\x25\x7c\x80\x17\x01\x36\x00\x36",8))return 0;
uint32_t value=0x80170136u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1366;break;}
case 0x56fc4: { next=0x56fcc;
if(memcmp(g_rom+pc,"\x25\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1367;break;}
case 0x56fcc: { next=0x56fd2;
if(memcmp(g_rom+pc,"\x35\x68\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
m68k_write16((uint32_t)(g_cpu.A[2] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1368;break;}
case 0x56fd2: { next=0x56fd8;
if(memcmp(g_rom+pc,"\x35\x68\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1369;break;}
case 0x56fd8: { next=0x56fde;
if(memcmp(g_rom+pc,"\x15\x7c\x00\x1f\x00\x48",6))return 0;
uint32_t value=0x1fu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1370;break;}
case 0x56fde: { next=0x56fe4;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x08\x00\x1e",6))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=1371;break;}
case 0x56fe4: { next=0x56fea;
if(memcmp(g_rom+pc,"\x35\x68\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1372;break;}
case 0x56fea: { next=0x56ff0;
if(memcmp(g_rom+pc,"\x06\x6a\x00\x78\x00\x10",6))return 0;
uint32_t b=0x78u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
slot=1373;break;}
case 0x56ff0: { next=0x56ff6;
if(memcmp(g_rom+pc,"\x35\x68\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1374;break;}
case 0x56ff6: { next=0x56ffc;
if(memcmp(g_rom+pc,"\x06\x6a\x00\x60\x00\x14",6))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
slot=1375;break;}
case 0x56ffc: { next=0x57002;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x90\x00\x18",6))return 0;
uint32_t value=0x90u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1376;break;}
case 0x57002: { next=0x57004;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1377;break;}
case 0x57004: { next=0x5700a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5700au);
next=target;
slot=1378;break;}
case 0x5700a: { next=0x5700c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1379;break;}
case 0x57054: { next=0x57056;
if(memcmp(g_rom+pc,"\x2f\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1380;break;}
case 0x57056: { next=0x5705c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x07\x00\xe0",6))return 0;
uint32_t value=0x700e0u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1381;break;}
case 0x5705c: { next=0x57062;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57062u);
next=target;
slot=1382;break;}
case 0x57062: { next=0x57064;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=1383;break;}
case 0x57064: { next=0x57066;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1384;break;}
case 0x57066: { next=0x5706c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xba\x22",6))return 0;
uint32_t target=0x4ba22u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5706cu);
next=target;
slot=1385;break;}
case 0x5706c: { next=0x57072;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x38\xc2",6))return 0;
uint32_t target=0x338c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57072u);
next=target;
slot=1386;break;}
case 0x57072: { next=0x57078;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x70\x54",6))return 0;
uint32_t target=0x57054u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57078u);
next=target;
slot=1387;break;}
case 0x57078: { next=0x5707e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x71\x08",6))return 0;
uint32_t target=0x57108u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5707eu);
next=target;
slot=1388;break;}
case 0x5707e: { next=0x57086;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x0c\x00\xff\x01\x4c",8))return 0;
uint32_t value=0xcu & 0xffffu;
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1389;break;}
case 0x57086: { next=0x5708c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x13\xc2",6))return 0;
uint32_t target=0x113c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5708cu);
next=target;
slot=1390;break;}
case 0x5708c: { next=0x5708e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1391;break;}
case 0x5708e: { next=0x57094;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57094u);
next=target;
slot=1392;break;}
case 0x57094: { next=0x5709c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x0e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff020eu,(uint8_t)(value));
render_nz(value,1);
slot=1393;break;}
case 0x5709c: { next=0x5709e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1394;break;}
case 0x5709e: { next=0x570a0;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1395;break;}
case 0x570a0: { next=0x570a6;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1396;break;}
case 0x570a6: { next=0x570a8;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1397;break;}
case 0x570a8: { next=0x570ac;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1398;break;}
case 0x570ac: { next=0x570b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x71\x40",6))return 0;
uint32_t target=0x57140u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x570b2u);
next=target;
slot=1399;break;}
case 0x570b2: { next=0x570b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x70\x54",6))return 0;
uint32_t target=0x57054u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x570b8u);
next=target;
slot=1400;break;}
case 0x570b8: { next=0x570be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x71\x08",6))return 0;
uint32_t target=0x57108u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x570beu);
next=target;
slot=1401;break;}
case 0x570be: { next=0x570c6;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x0a\x00\xff\x01\x4c",8))return 0;
uint32_t value=0xau & 0xffffu;
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1402;break;}
case 0x570c6: { next=0x570cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x13\xc2",6))return 0;
uint32_t target=0x113c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x570ccu);
next=target;
slot=1403;break;}
case 0x570cc: { next=0x570ce;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1404;break;}
case 0x570ce: { next=0x570d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x570d4u);
next=target;
slot=1405;break;}
case 0x570d4: { next=0x570d8;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1406;break;}
case 0x570d8: { next=0x570de;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x26",6))return 0;
g_cpu.A[0]=0xff0026u;
slot=1407;break;}
case 0x570de: { next=0x570e4;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\x28",6))return 0;
g_cpu.A[1]=0xff9728u;
slot=1408;break;}
case 0x570e4: { next=0x570e6;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=1409;break;}
case 0x570e6: { next=0x570e8;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1410;break;}
case 0x570e8: { next=0x570ec;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x570e6u;
slot=1411;break;}
case 0x570ec: { next=0x570f0;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1412;break;}
case 0x570f0: { next=0x570f8;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x0e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff020eu,(uint8_t)(value));
render_nz(value,1);
slot=1413;break;}
case 0x570f8: { next=0x570fa;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1414;break;}
case 0x570fa: { next=0x570fc;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1415;break;}
case 0x570fc: { next=0x57102;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1416;break;}
case 0x57102: { next=0x57104;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1417;break;}
case 0x57104: { next=0x57108;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1418;break;}
case 0x57108: { next=0x5710c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1419;break;}
case 0x5710c: { next=0x57112;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x26",6))return 0;
g_cpu.A[0]=0xff0026u;
slot=1420;break;}
case 0x57112: { next=0x57118;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[1]=0xff00a6u;
slot=1421;break;}
case 0x57118: { next=0x5711a;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=1422;break;}
case 0x5711a: { next=0x5711c;
if(memcmp(g_rom+pc,"\x42\x98",2))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(0));
g_cpu.A[0]+=4;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1423;break;}
case 0x5711c: { next=0x5711e;
if(memcmp(g_rom+pc,"\x42\x99",2))return 0;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(0));
g_cpu.A[1]+=4;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1424;break;}
case 0x5711e: { next=0x57122;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfa",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5711au;
slot=1425;break;}
case 0x57122: { next=0x5712a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x0e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff020eu,(uint8_t)(value));
render_nz(value,1);
slot=1426;break;}
case 0x5712a: { next=0x57132;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0c",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020cu,(uint8_t)(value));
render_nz(value,1);
slot=1427;break;}
case 0x57132: { next=0x5713a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1428;break;}
case 0x5713a: { next=0x5713e;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1429;break;}
case 0x5713e: { next=0x57140;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1430;break;}
case 0x57140: { next=0x57146;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xef\x52",6))return 0;
uint32_t value=m68k_read32(0xffef52u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=1431;break;}
case 0x57146: { next=0x57148;
if(memcmp(g_rom+pc,"\x67\x24",2))return 0;
next=((g_cpu.SR&4)!=0)?0x5716cu:next;
slot=1432;break;}
case 0x57148: { next=0x5714e;
if(memcmp(g_rom+pc,"\x0c\x76\x00\x1b\x08\x3e",6))return 0;
uint32_t b=0x1bu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1433;break;}
case 0x5714e: { next=0x57150;
if(memcmp(g_rom+pc,"\x67\x10",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57160u:next;
slot=1434;break;}
case 0x57150: { next=0x57156;
if(memcmp(g_rom+pc,"\x0c\x76\xff\xff\x08\x2c",6))return 0;
uint32_t b=0xffffu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (44)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1435;break;}
case 0x57156: { next=0x57158;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57160u:next;
slot=1436;break;}
case 0x57158: { next=0x5715e;
if(memcmp(g_rom+pc,"\x00\x76\x00\x20\x08\x26",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1437;break;}
case 0x5715e: { next=0x57160;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x57166u:next;
slot=1438;break;}
case 0x57160: { next=0x57166;
if(memcmp(g_rom+pc,"\x02\x76\xff\xdf\x08\x26",6))return 0;
uint32_t b=0xffdfu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)));
uint32_t value=a&b;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1439;break;}
case 0x57166: { next=0x5716a;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1440;break;}
case 0x5716a: { next=0x5716c;
if(memcmp(g_rom+pc,"\x66\xdc",2))return 0;
next=((g_cpu.SR&4)==0)?0x57148u:next;
slot=1441;break;}
case 0x5716c: { next=0x5716e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1442;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions74_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions74_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions74_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
