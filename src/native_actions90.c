/* AUTO-GENERATED static C. See generate_actions90.py and ACTION90_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions90_instructions;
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

static const unsigned pcs[]={0x1135e,0x11362,0x11368,0x1136e,0x11370,0x11378,0x1137c,0x11380,0x11386,0x1138c,0x11390,0x11398,0x1139e,0x113a4,0x113ac,0x113b4,0x113bc,0x113c0,0x1c23a,0x1c23e,0x1c242,0x1c248,0x1c24c,0x1e61a,0x1e61c,0x1e63e,0x1e640,0x262b2,0x262b6,0x262ba,0x262c0,0x262c2,0x262c8,0x262ce,0x262d0,0x262d6,0x262dc,0x262e2,0x262e8,0x262ee,0x262f2,0x262f4,0x262f8,0x262fe,0x265a0,0x265a4,0x26666,0x2666a,0x2666e,0x26672,0x2667a,0x26680,0x26684,0x275cc,0x275d2,0x275d8,0x275e2,0x275e8,0x275ea,0x275f0,0x275f2,0x275f4,0x275f8,0x275fa,0x27600,0x27606,0x2760c,0x27612,0x27618,0x2761e,0x27622,0x27628,0x27632,0x27638,0x2763e,0x27642,0x27648,0x2764c,0x27650,0x27652,0x27658,0x2765e,0x27664,0x2766a,0x27670,0x27676,0x2767c,0x27680,0x27686,0x27688,0x2768e,0x27694,0x2769a,0x276a0,0x276a6,0x276ac,0x276b2,0x276b6,0x276bc,0x276c6,0x276cc,0x276d2,0x276d6,0x276dc,0x276e0,0x276e4,0x276e6,0x276ec,0x276f2,0x276f8,0x276fe,0x27704,0x2770a,0x27710,0x27714,0x2817e,0x28aaa,0x28ab0,0x28ab6,0x28ab8,0x28aba,0x28ac0,0x28ac6,0x28ac8,0x28aca,0x28ace,0x28ad0,0x28ad4,0x28b78,0x28b7c,0x28b80,0x28f32,0x28f3a,0x28f40,0x2988c,0x29890,0x29894,0x29896,0x298e8,0x298ec,0x298f0,0x298f4,0x298fa,0x29938,0x2993c,0x29940,0x29944,0x2994a,0x299e6,0x299e8,0x299ec,0x299f0,0x299fe,0x29a04,0x29e7c,0x29e7e,0x29e82,0x29e84,0x29e86,0x29e8c,0x29e8e,0x29e94,0x29e96,0x29e9c,0x29e9e,0x29ea4,0x29eaa,0x29eb0,0x29eb6,0x29eb8,0x29ebe,0x29ec0,0x29ec4,0x29ec6,0x29eca,0x29ed0,0x29ed2,0x29ed6,0x29edc,0x29ee2,0x29ee4,0x29eee,0x29ef4,0x29efa,0x29f00,0x29f04,0x29f06,0x29f0c,0x29f0e,0x29f12,0x29f14,0x29f18,0x29f1e,0x29f20,0x29f22,0x29f28,0x29f2a,0x29f2e,0x29f34,0x29f3a,0x29f40,0x29f46,0x29f48,0x29f4e,0x29f54,0x29f5a,0x29f60,0x29f64,0x29f66,0x29f6a,0x29fda,0x29fe0,0x29fe4,0x2a012,0x2a016,0x2a018,0x2a01c,0x2a022,0x2a02c,0x2a032,0x2a034,0x2a038,0x2a03a,0x2a03c,0x2a03e,0x2a042,0x2a048,0x2a04e,0x2a054,0x2a056,0x2a05c,0x2a062,0x2a06a,0x2a070,0x2a076,0x2a078,0x2a07a,0x2a080,0x2a086,0x2a088,0x2a08c,0x2a08e,0x2a092,0x2a098,0x2a09a,0x2a0a0,0x2da58,0x2da9e,0x2f048,0x2f04e,0x2f054,0x2f056,0x2f05c,0x2f062,0x2f068,0x2f06a,0x2f070,0x2f076,0x2f07c,0x2f082,0x2f084,0x2f08a,0x2f08e,0x2f092,0x2f094,0x2f098,0x2f0ae,0x2f0b0,0x2f0b2,0x2f0b4,0x2f0b8,0x2f0ba,0x2f0c0,0x2f0c4,0x2f0c8,0x2f0cc,0x2f0ce,0x2f0d4,0x2f0da,0x2f0de,0x2f0e4,0x2f0ea,0x2f0ee,0x2f0f4,0x2f0fe,0x2f104,0x2f10a,0x2f11e,0x2f124,0x2f14c,0x2f152,0x2f158,0x2f15a,0x2f160,0x2f164,0x2f16a,0x2f170,0x2f172,0x2f178,0x2f17e,0x2f184,0x2f18a,0x2f18c,0x2f192,0x2f196,0x2f19a,0x2f19e,0x2f1a0,0x2f1a6,0x2f1a8,0x2f1ac,0x2f1ae,0x2f1b2,0x2f1b8,0x2f1bc,0x2f1be,0x2f1c0,0x2f1c6,0x2f1c8,0x2f1cc,0x2f1d0,0x2f1d4,0x2f1d6,0x2f1da,0x2f1e0,0x2f1e6,0x2f1ea,0x2f1ee,0x2f1f0,0x2f1f6,0x2f1f8,0x2f1fc,0x2f200,0x2f204,0x2f21a,0x2f21c,0x2f222,0x2f228,0x2f22c,0x2f22e,0x2f232,0x2f23c,0x2f242,0x2f244,0x2f246,0x2f24c,0x2f24e,0x2f252,0x2f254,0x2f258,0x2f25e,0x2f262,0x2f29a,0x2f2a0,0x2f2a6,0x2f2aa,0x30208,0x3020c,0x3020e,0x30214,0x3021a,0x30220,0x30224,0x3022a,0x30230,0x30232,0x30234,0x3023a,0x3023e,0x30244,0x30246,0x30248,0x3024e,0x30252,0x30254,0x3025a,0x3025c,0x30262,0x30264,0x30266,0x3026c,0x3026e,0x30274,0x30276,0x30278,0x3028c,0x30292,0x30296,0x3029c,0x302a2,0x302a8,0x302ae,0x302b2,0x302b6,0x302bc,0x302be,0x302c2,0x302c8,0x302d6,0x302dc,0x302de,0x302e2,0x302e4,0x302e8,0x302ee,0x30760,0x308a0,0x308a6,0x308a8,0x308ac,0x308ae,0x308b2,0x308b8,0x308ba,0x308c0,0x308c6,0x308c8,0x308cc,0x308ce,0x308d2,0x308d8,0x308e2,0x308e8,0x308ea,0x308f0,0x308f2,0x308f6,0x308f8,0x308fc,0x30902,0x30904,0x30906,0x3090c,0x3090e,0x30984,0x3098a,0x3098c,0x30990,0x30992,0x30996,0x3099c,0x3099e,0x309a4,0x309aa,0x309ac,0x309b0,0x309b2,0x309b6,0x309bc,0x309c6,0x309cc,0x309d2,0x309d4,0x309da,0x309e0,0x309e2,0x309e8,0x309ea,0x309ec,0x309f2,0x309f4,0x309f8,0x309fc,0x309fe,0x30a02,0x30a04,0x30a08,0x30a0e,0x30a12,0x30a14,0x30a18,0x30a1a,0x30a1e,0x30a24,0x30a2e,0x30a32,0x30a34,0x30a3a,0x30a3c,0x30a40,0x30a42,0x30a46,0x30a4c,0x30a4e,0x30a50,0x30a56,0x30a58,0x30a5c,0x30a60,0x30a62,0x30a66,0x30a68,0x30a6c,0x30a72,0x30a74,0x30a7a,0x30a7c,0x30a80,0x30a82,0x30a86,0x30a8c,0x30a96,0x30a9a,0x30a9c,0x30a9e,0x30aa4,0x30aa6,0x30aaa,0x30aac,0x30ab0,0x30ab6,0x31d46,0x31d4a,0x31d4c,0x31d4e,0x31d50,0x31d54,0x31d5a,0x31d5c,0x31d60,0x31d62,0x31d68,0x31d6a,0x31d6e,0x31d74,0x31d7c,0x31d82,0x31d86,0x31d8c,0x31d8e,0x31d90,0x31d92,0x31d98,0x31d9a,0x31d9c,0x31da2,0x31da8,0x31dae,0x31db8,0x31dbe,0x31dc4,0x31dca,0x31dcc,0x31dd2,0x31dd6,0x31ddc,0x31de2,0x31de8,0x31dea,0x31dec,0x31dee,0x31df0,0x31df6,0x31dfa,0x31dfc,0x31e00,0x31e06,0x31e0c,0x31e12,0x31e18,0x31e1a,0x31e1c,0x31e22,0x31e28,0x31e2e,0x31e30,0x31e36,0x31e3c,0x31e3e,0x31e40,0x31e44,0x31e46,0x31e4a,0x31e50,0x31e56,0x31e5c,0x31e62,0x31e64,0x31e66,0x31e68,0x31e6e,0x31e70,0x31e74,0x31e76,0x31e7a,0x31e80,0x31e86,0x32794,0x3279a,0x3279e,0x327a0,0x327a4,0x327aa,0x327ac,0x327b2,0x327b4,0x327b6,0x327ba,0x327be,0x327c0,0x327c2,0x327c8,0x327cc,0x327ce,0x327d0,0x327d2,0x327d4,0x327da,0x327e4,0x327e6,0x327e8,0x327f2,0x327f4,0x327fa,0x32800,0x328aa,0x328b0,0x328b6,0x328bc,0x328be,0x328c4,0x328ca,0x328d0,0x328d2,0x328d8,0x328da,0x328de,0x328e4,0x328ea,0x328f0,0x328f2,0x328f8,0x328fc,0x32900,0x32902,0x32908,0x3290c,0x3290e,0x32912,0x32918,0x3291e,0x32924,0x32928,0x3292a,0x3292e,0x32934,0x3293a,0x3293c,0x32942,0x32946,0x32948,0x3294c,0x32952,0x32958,0x3295c,0x3295e,0x32960,0x32966,0x3296a,0x3296c,0x32972,0x3297a,0x32980,0x32986,0x32988,0x3298c,0x3323e,0x33a88,0x33a8a,0x33a8e,0x33a94,0x33a9a,0x33aa4,0x33aaa,0x33aac,0x33ab2,0x33ab6,0x33ab8,0x33abc,0x33ac2,0x33bbe,0x33bc4,0x33bca,0x33bd4,0x33bda,0x33be0,0x33be6,0x33bf0,0x33bf6,0x33bfc,0x33c02,0x33c0c,0x33c12,0x33c18,0x33c1a,0x33c20,0x33c22,0x33c26,0x33c2c,0x33c2e,0x33c34,0x33c38,0x33c3a,0x33c3e,0x33c44,0x33c48,0x33c4a,0x33c50,0x33c52,0x33c58,0x33c5e,0x33c64,0x33c6e,0x33c74,0x33c7a,0x33c80,0x33c8a,0x33c90,0x33c96,0x33c9c,0x33ca6,0x33cac,0x34164,0x34166,0x34168,0x3416e,0x34170,0x34176,0x3417c,0x34182,0x34184,0x34186,0x3418c,0x3418e,0x34194,0x34196,0x34198,0x3419e,0x341a0,0x341a6,0x341a8,0x341aa,0x341b0,0x341b2,0x341b8,0x341be,0x341c2,0x341c4,0x341c6,0x341cc,0x341ce,0x341d4,0x341da,0x341e2,0x341e8,0x341ec,0x341f2,0x341f8,0x34202,0x34208,0x3420c,0x34210,0x34214,0x34216,0x3421a,0x3421c,0x3421e,0x34224,0x3422a,0x34230,0x34234,0x34238,0x3423e,0x34244,0x34248,0x3424e,0x34254,0x34258,0x3425a,0x3425e,0x34264,0x37bb0,0x37bb2,0x37bb6,0x37bba,0x37bbe,0x3c936,0x3c93a,0x3c940,0x3c946,0x40760,0x40762,0x40768,0x407a2,0x407a4,0x407a8,0x407ac,0x407b0,0x42e82,0x42e84,0x4447e,0x44480,0x44482,0x44486,0x49fa0,0x49fa4,0x49fa6,0x49faa,0x49fb0,0x49fb6,0x49fbc,0x49fc2,0x49fc6,0x49fc8,0x49fcc,0x49fd2,0x49fd4,0x49fda,0x49fe4,0x49fea,0x49ff0,0x49ff6,0x49ff8,0x49ffe,0x4a004,0x4a008,0x4a00a,0x4a00e,0x4a014,0x4a018,0x4a01e,0x4a028,0x4a02e,0x4a034,0x4a036,0x4a03c,0x4a042,0x4a046,0x4a04a,0x4a04e,0x4a050,0x4a056,0x4a058,0x4a05e,0x4a064,0x4a066,0x4a06c,0x4a072,0x4a074,0x4a076,0x4a07a,0x4a080,0x4a086,0x4a08c,0x4a092,0x4a094,0x4a096,0x4a09a,0x4a09c,0x4a0a0,0x4a0a6,0x4a0ac,0x4a0ae,0x4a0b0,0x4a0b6,0x4a0bc,0x4a0c0,0x4a0c6,0x4a0cc,0x4a0d2,0x4a0d8,0x4a0da,0x4a0de,0x4a0e0,0x4a0e4,0x4a0ea,0x4a0f0,0x4a110,0x4a114,0x4a116,0x4a11a,0x4a120,0x4a126,0x4a12c,0x4a130,0x4a132,0x4a136,0x4a13c,0x4a13e,0x4a144,0x4a14a,0x4a150,0x4a152,0x4a158,0x4a15c,0x4a160,0x4a164,0x4a168,0x4a16c,0x4a170,0x4a174,0x4a178,0x4a17e,0x4a184,0x4a186,0x4a190,0x4a196,0x4a198,0x4a19e,0x4a1a0,0x4a1a6,0x4a1ac,0x4a1b6,0x4a1bc,0x4a1c0,0x4a1c2,0x4a1c4,0x4a1c8,0x4a1ca,0x4a1ce,0x4a1d4,0x4a1da,0x4a1e0,0x4a1e6,0x4a3e2,0x4a3e6,0x4a3e8,0x4a3ec,0x4a3f2,0x4a3f8,0x4a3fe,0x4a404,0x4a406,0x4a40c,0x4a410,0x4a412,0x4a416,0x4a41c,0x4a41e,0x4a424,0x4a426,0x4a430,0x4a436,0x4a438,0x4a43a,0x4a440,0x4a442,0x4a446,0x4a448,0x4a44c,0x4a452,0x4a458,0x4a462,0x4a468,0x4a46e,0x4a474,0x4a478,0x4a47a,0x4a47e,0x4a484,0x4a486,0x4a48c,0x4a492,0x4a498,0x4a49e,0x4a4a0,0x4a4a4,0x4a4a6,0x4a4aa,0x4a4b0,0x4a4b2,0x4a4b8,0x4a4be,0x4a4c2,0x4a4c4,0x4a4ca,0x4a4d0,0x4a4da,0x4a4e0,0x4a4e2,0x4a4e8,0x4a4ee,0x4a4f8,0x4a4fe,0x4a500,0x4a506,0x4a50c,0x4a50e,0x4a510,0x4a514,0x4a51a,0x4a51c,0x4a522,0x4a52c,0x4a532,0x4a534,0x4a53a,0x4a542,0x4a548,0x4a54e,0x4a550,0x4a552,0x4a558,0x4a55a,0x4a55c,0x4a562,0x4a568,0x4a56e,0x4a574,0x4a57a,0x4a580,0x4a586,0x4a58a,0x4a58c,0x4a592,0x4a596,0x4a59a,0x4a59c,0x4a5a0,0x4a5a2,0x4a5a6,0x4a5f2,0x4a5f8,0x4a600,0x4a608,0x4a60e,0x4a614,0x4a616,0x4a618,0x4a61c,0x4a61e,0x4a622,0x4a628,0x4a62e,0x4a638,0x4a63e,0x4a644,0x4a64a,0x4a650,0x4a652,0x4a654,0x4a658,0x4a65a,0x4a65e,0x4a664,0x4a66a,0x4a670,0x4a676,0x4a678,0x4a67a,0x4a67e,0x4a680,0x4a684,0x4a68a,0x4a690,0x4a696,0x4a69c,0x4a69e,0x4a6a4,0x4a6a6,0x4a6ac,0x4a6ae,0x4a6b0,0x4a6b4,0x4a722,0x4a726,0x4a728,0x4a72c,0x4a732,0x4a736,0x4a738,0x4a73c,0x4a742,0x4a744,0x4a74a,0x4a750,0x4a756,0x4a75a,0x4a75c,0x4a760,0x4a766,0x4a76c,0x4a770,0x4a774,0x4a77e,0x4a784,0x4a78a,0x4a78c,0x4a792,0x4a794,0x4a79a,0x4a7a0,0x4a7a4,0x4a7a6,0x4a7aa,0x4a7b0,0x4a7b2,0x4a7b8,0x4a7ba,0x4a7c0,0x4a7c6,0x4a7ca,0x4a7cc,0x4a7d2,0x4a7d8,0x4a7de,0x4a7e4,0x4a7ea,0x4a7f0,0x4a7f6,0x4a7f8,0x4a7fa,0x4a800,0x4a804,0x4a806,0x4a80a,0x4a816,0x4a81c,0x4a820,0x4a824,0x4a82a,0x4a830,0x4a832,0x4a834,0x4a83a,0x4a840,0x4a842,0x4a848,0x4a84e,0x4a854,0x4a85a,0x4a860,0x4a866,0x4a868,0x4a86e,0x4a874,0x4a87a,0x4a880,0x4a886,0x4a88c,0x4a890,0x4a896,0x4a89a,0x4a89c,0x4a8a2,0x4a8a8,0x4a8ac,0x4a8b0,0x4a8b6,0x4a8bc,0x4a8c0,0x4a8c6,0x4a8cc,0x4a8d0,0x4a8d2,0x4a8d8,0x4a8da,0x4a8e0,0x4a8e2,0x4a8e8,0x4a8ee,0x4a8f4,0x4a8f6,0x4a8f8,0x4a8fc,0x4a8fe,0x4a902,0x4a904,0x4a90a,0x4aa90,0x4aa94,0x4aa96,0x4aa9a,0x4aaa0,0x4aaa4,0x4aaa6,0x4aaaa,0x4aab0,0x4aab4,0x4aab6,0x4aaba,0x4aac0,0x4aac6,0x4aacc,0x4aad2,0x4aad8,0x4aada,0x4aadc,0x4aae2,0x4aae8,0x4aaec,0x4aaee,0x4aaf2,0x4aaf4,0x4aaf8,0x4aafe,0x4ab04,0x4ab0e,0x4ab14,0x4ab16,0x4ab1c,0x4ab1e,0x4ab24,0x4ab28,0x4ab2c,0x4ab30,0x4ab32,0x4ab36,0x4ab3c,0x4ab3e,0x4ab44,0x4ab4a,0x4ab4e,0x4ab50,0x4ab54,0x4ab5a,0x4ab60,0x4ab64,0x4ab66,0x4ab6a,0x4ab70,0x4ab72,0x4ab78,0x4ab7e,0x4ab82,0x4ab86,0x4ab8c,0x4ab92,0x4ab98,0x4ab9a,0x4aba0,0x4aba4,0x4aba6,0x4abac,0x4abb0,0x4abb4,0x4abb6,0x4abbc,0x4abbe,0x4abc4,0x4abc8,0x4abcc,0x4abd0,0x4abd2,0x4abd6,0x4abdc,0x4abde,0x4abe0,0x4abe6,0x4abea,0x4abf0,0x4abf2,0x4abf6,0x4abf8,0x4abfc,0x4ac02,0x4ac08,0x4ac0a,0x4ac10,0x4ac14,0x4ac18,0x4ac1c,0x4ac1e,0x4ac22,0x4ac24,0x4ac28,0x4ac2e,0x4ac32,0x4ac36,0x4ac38,0x4ac3e,0x4ac44,0x4ac4a,0x4ac50,0x4ac56,0x4ac5c,0x4ac62,0x4ac68,0x4ac6e,0x4ac74,0x4ac76,0x4ac7c,0x4ac82,0x4ac84,0x4ac88,0x4ac8e,0x4ac92,0x4ac98,0x4ac9e,0x4aca2,0x4aca8,0x4acae,0x4acb0,0x4acb2,0x4acb6,0x4acb8,0x4acba,0x4acc0,0x4acc2,0x4acc6,0x4acc8,0x4acca,0x4acd0,0x4acd2,0x4acd8,0x4acda,0x4acdc,0x4ace2,0x4ace4,0x4ace8,0x4acec,0x4acf0,0x4acf4,0x4acfa,0x4acfe,0x4ad02,0x4ad04,0x4ad06,0x4ad08,0x4ad0e,0x4ad14,0x4ad18,0x4ad1c,0x4ad26,0x4ad2a,0x4ad2c,0x4ad2e,0x4ad32,0x4ad34,0x4ad38,0x4ad3a,0x4ad40,0x4ad42,0x4ad46,0x4ad48,0x4ad4e,0x4ad50,0x4ad54,0x4ad56,0x4ad58,0x4ad5c,0x4ad5e,0x4ad64,0x4ad66,0x4ad68,0x4ad6e,0x4ad70,0x4ad74,0x4ad76,0x4ad7c,0x4ad7e,0x4ad84,0x4ad8c,0x4ad92,0x4ad98,0x4ad9a,0x4ad9c,0x4ada2,0x4ada4,0x4ada8,0x4adaa,0x4adb0,0x4adb2,0x4adb8,0x4adba,0x4adbe,0x4adc0,0x4adc4,0x4adc6,0x4adcc,0x4adce,0x4add4,0x4add6,0x4adda,0x4addc,0x4ade0,0x4ade4,0x4adea,0x4adee,0x4ae38,0x4ae3e,0x4ae44,0x4ae48,0x4ae4a,0x4ae4e,0x4ae54,0x4ae56,0x4ae5c,0x4ae5e,0x4ae62,0x4ae64,0x4ae68,0x4ae6e,0x4ae78,0x4ae7e,0x4ae80,0x4ae86,0x4ae8c,0x4ae92,0x4ae98,0x4ae9e,0x4aea2,0x4aea6,0x4aeaa,0x4aeb0,0x4aeb2,0x4aeb4,0x4aeba,0x4aebe,0x4aec4,0x4aece,0x4aed4,0x4aed6,0x4aedc,0x4aee6,0x4aeec,0x4aeee,0x4aef4,0x4aefa,0x4af00,0x4af02,0x4af08,0x4af0a,0x4af10,0x4af16,0x4af18,0x4af1e,0x4af26,0x4af2c,0x4af32,0x4af36,0x4af3c,0x4af44,0x4af4a,0x4af50,0x4af52,0x4af54,0x4af5a,0x4af60,0x4af62,0x4af64,0x4af6a,0x4af70,0x4af72,0x4af76,0x4af78,0x4af7c,0x4af82,0x4af84,0x4af8a,0x4af8c,0x4af92,0x4af98,0x4af9e,0x4afa0,0x4afa2,0x4afa8,0x4afae,0x4afb0,0x4afb2,0x4afb8,0x4afbe,0x4afc0,0x4afc6,0x4afe0,0x4afe6,0x4afec,0x4aff2,0x4aff6,0x4aff8,0x4affc,0x4b002,0x4b006,0x4b00c,0x4b012,0x4b014,0x4b01a,0x4b022,0x4b028,0x4b02e,0x4b034,0x4b036,0x4b038,0x4b03e,0x4b044,0x4b046,0x4b048,0x4b04e,0x4b054,0x4b058,0x4b05c,0x4b060,0x4b066,0x4b06a,0x4b06c,0x4b070,0x4b076,0x4b078,0x4b07a,0x4b080,0x4b082,0x4b086,0x4b08c,0x4b092,0x4b098,0x4b09c,0x4b09e,0x4b0a2,0x4b0a8,0x4b0ac,0x4b0b0,0x4b0b2,0x4b0b8,0x4b0be,0x4b0c4,0x4b0ca,0x4b0cc,0x4b0ce,0x4b0d4,0x4b0da,0x4b0de,0x4b0e2,0x4b0e6,0x4b0ec,0x4b0f0,0x4b0f2,0x4b0f6,0x4b0fc,0x4b0fe,0x4b100,0x4b106,0x4b108,0x4b10c,0x4b112,0x4b118,0x4b11a,0x4b11c,0x4b120,0x4b122,0x4b126,0x4b132,0x4b138,0x4b13e,0x4b144,0x4b14a,0x4b38e,0x4b392,0x4b394,0x4b398,0x4b39e,0x4b3a4,0x4b3aa,0x4b3ae,0x4b3b0,0x4b3b4,0x4b3ba,0x4b3bc,0x4b3c2,0x4b3c8,0x4b3ce,0x4b3d4,0x4b3d6,0x4b3dc,0x4b3de,0x4b3e4,0x4b3e6,0x4b3e8,0x4b3ec,0x4b3ee,0x4b3f4,0x4b3f6,0x4b3fc,0x4b3fe,0x4b404,0x4b408,0x4b40e,0x4b414,0x4b41a,0x4b41c,0x4b41e,0x4b420,0x4b424,0x4b42c,0x4b434,0x4b43c,0x4b440,0x4b442,0x4b444,0x4b44a,0x4b452,0x4b45a,0x4b460,0x4b464,0x4b468,0x4b46c,0x4b472,0x4b476,0x4b47c,0x4b47e,0x4b484,0x4b488,0x4b48e,0x4b494,0x4b496,0x4b498,0x4b49c,0x4b4a0,0x4b4aa,0x4b4b0,0x4b4b6,0x4b4bc,0x4b4c4,0x4b4ca,0x4b4d0,0x4b4d6,0x4b4dc,0x4b4de,0x4b4e4,0x4b4e6,0x4b4ea,0x4b4ec,0x4b4f0,0x4b4f6,0x4b4f8,0x4b4fc,0x4b4fe,0x4b500,0x4b504,0x4b506,0x4b50a,0x4b510,0x4b512,0x4b514,0x4b518,0x4b51a,0x4b51e,0x4b520,0x4b524,0x4b52a,0x4b530,0x4b532,0x4b538,0x4b53c,0x4b542,0x4b544,0x4b546,0x4b54c,0x4b786,0x4b78a,0x4b78c,0x4b790,0x4b796,0x4b79a,0x4b79c,0x4b7a0,0x4b7a6,0x4b7a8,0x4b7ac,0x4b7b0,0x4b7b4,0x4b7ba,0x4b7bc,0x4b7be,0x4b7c4,0x4b7c6,0x4b7cc,0x4b7ce,0x4b7d4,0x4b7d6,0x4b7d8,0x4b7da,0x4b7e0,0x4b7e4,0x4b7e6,0x4b7f0,0x4b7f6,0x4b7f8,0x4b7fe,0x4b802,0x4b804,0x4b808,0x4b80a,0x4b810,0x4b814,0x4b816,0x4b81a,0x4b820,0x4b826,0x4b828,0x4b82e,0x4b830,0x4b836,0x4b83a,0x4b840,0x4b846,0x4b848,0x4b84a,0x4b84c,0x4b850,0x4b858,0x4b860,0x4b868,0x4b86c,0x4b86e,0x4b870,0x4b876,0x4b878,0x4b87e,0x4b882,0x4b884,0x4b88a,0x4b890,0x4b898,0x4b89e,0x4b8a4,0x4b8aa,0x4b8b0,0x4b8b8,0x4b8be,0x4b8c4,0x4b8ca,0x4b8d0,0x4b8d2,0x4b8d6,0x4b8dc,0x4b8e2,0x4b8e4,0x4b8e8,0x4b8ee,0x4b8f0,0x4b8f2,0x4b8f4,0x4b8f8,0x4b8fa,0x4b8fe,0x4b904,0x4b90a,0x4b910,0x4b916,0x4b918,0x4b91e,0x4b920,0x4b926,0x4b92a,0x4b92c,0x4b930,0x4b936,0x4b938,0x4b93e,0x4b944,0x4b94a,0x4b94c,0x4b952,0x4b956,0x4b95c,0x4b95e,0x4b964,0x4b96a,0x4b970,0x4b976,0x4b97c,0x4b980,0x4b984,0x4b986,0x4b98c,0x4b990,0x4b996,0x4b998,0x4b99c,0x4b99e,0x4b9a4,0x4b9a6,0x4b9ac,0x4b9ae,0x4b9b4,0x4b9ba,0x4b9be,0x4b9c2,0x4b9c4,0x4b9ca,0x4b9cc,0x4b9d0,0x4b9d2,0x4b9d8,0x4b9de,0x4b9e0,0x4b9e4,0x4b9ea,0x4b9ee,0x4b9f2,0x4b9f6,0x4b9fa,0x4b9fc,0x4ba00,0x4ba02,0x4ba06,0x4ba0a,0x4ba0c,0x4ba0e,0x4ba12,0x4ba16,0x4ba1a,0x4ba1c,0x4ba20,0x4bb9e,0x4bba2,0x4bba4,0x4bba8,0x4bbae,0x4bbb4,0x4bbbc,0x4bbc0,0x4bbc4,0x4bbca,0x4bbcc,0x4bbd2,0x4bbd4,0x4bbda,0x4bbde,0x4bbe0,0x4bbe4,0x4bbe6,0x4bbea,0x4bbf0,0x4bbfa,0x4bc00,0x4bc06,0x4bc0a,0x4bc0e,0x4bc10,0x4bc14,0x4bc16,0x4bc1a,0x4bc20,0x4bc26,0x4bc28,0x4bc2e,0x4bc34,0x4bc3a,0x4bc40,0x4bc46,0x4bc4a,0x4bc4e,0x4bc50,0x4bc54,0x4bc56,0x4bc5a,0x4bc60,0x4bc64,0x4bc68,0x4bc6e,0x4bc70,0x4bc76,0x4bfe2,0x4bfe6,0x4bfe8,0x4bfec,0x4bff2,0x4bff6,0x4bffc,0x4bffe,0x4c002,0x4c004,0x4c008,0x4c00e,0x4c010,0x4c016,0x4c018,0x4c01c,0x4c01e,0x4c022,0x4c028,0x4c02a,0x4c02c,0x4c032,0x4c03a,0x4c040,0x4c046,0x4c04c,0x4c04e,0x4c050,0x4c056,0x4c05c,0x4c05e,0x4c062,0x4c064,0x4c068,0x4c06a,0x4c06e,0x4c074,0x4c078,0x4c07a,0x4c07e,0x4c084,0x4c088,0x4c08a,0x4c08e,0x4c094,0x4c096,0x4c09a,0x4c09c,0x4c0a0,0x4c0a2,0x4c0a6,0x4c0ac,0x4c0b0,0x4c0b2,0x4c0b8,0x4c0bc,0x4c0be,0x4c0c2,0x4c0c4,0x4c0c8,0x4c0ce,0x4c0d0,0x4c0d6,0x4c0da,0x4c0dc,0x4c0e0,0x4c0e6,0x4c0ea,0x4c0ec,0x4c0f0,0x4c0f6,0x4c0fa,0x4c0fc,0x4c100,0x4c106,0x4c10a,0x4c114,0x4c11a,0x4c11e,0x4c120,0x4c124,0x4c126,0x4c12a,0x4c12c,0x4c130,0x4c136,0x4c13a,0x4c13c,0x4c140,0x4c146,0x4c14a,0x4c14c,0x4c150,0x4c156,0x4c15a,0x4c15c,0x4c160,0x4c166,0x4c168,0x4c16e,0x4c170,0x4c176,0x4c17a,0x4c17e,0x4c184,0x4c188,0x4c18e,0x4c190,0x4c19a,0x4c1a0,0x4c1a6,0x4c1aa,0x4c1b0,0x4c1b6,0x4c1bc,0x4c1be,0x4c1c0,0x4c1c4,0x4c1c6,0x4c1ca,0x4c1d0,0x4c1d6,0x4c1d8,0x4c1de,0x4c1e4,0x4c1e6,0x4c1ec,0x4c1ee,0x4c1f4,0x4c1f6,0x4c1f8,0x4c1fe,0x4c200,0x4c204,0x4c208,0x4c20a,0x4c20c,0x4c210,0x4c212,0x4c216,0x4c21c,0x4c21e,0x4c220,0x4c224,0x4c226,0x4c228,0x4c22e,0x4c230,0x4c234,0x4c238,0x4c23a,0x4c23c,0x4c242,0x4c244,0x4c246,0x4c24a,0x4c24c,0x4c24e,0x4c254,0x4c256,0x4c25c,0x4c264,0x4c26a,0x4c270,0x4c276,0x4c27e,0x4c282,0x4c284,0x4c286,0x4c28c,0x4c290,0x4c296,0x4c29c,0x4c2a0,0x4c2a6,0x4c2ac,0x4c2ae,0x4c2b4,0x4c2ba,0x4c2bc,0x4c2be,0x4c2c2,0x4c2c4,0x4c2c8,0x4c2ce,0x4c2d4,0x4c2d6,0x4c2dc,0x4c2e2,0x4c2e8,0x4c2ec,0x4c2f2,0x4c2f4,0x4c2f8,0x4c2fa,0x4c2fe,0x4c30a,0x4c30e,0x4c310,0x4c314,0x4c31a,0x4c320,0x4c326,0x4c32c,0x4c330,0x4c336,0x4c338,0x4c33c,0x4c33e,0x4c342,0x4c348,0x4c34a,0x4c354,0x4c35a,0x4c35e,0x4c360,0x4c362,0x4c366,0x4c368,0x4c36a,0x4c36e,0x4c370,0x4c374,0x4c37a,0x4c37c,0x4c37e,0x4c380,0x4c384,0x4c386,0x4c38a,0x4c38c,0x4c390,0x4c396,0x4c39c,0x4c3a2,0x4c3a6,0x4c3aa,0x4c3b0,0x4c3b4,0x4c3b6,0x4c3ba,0x4c3bc,0x4c3be,0x4c3c0,0x4c3c4,0x4c3c8,0x4c3ce,0x4c3d2,0x4c3d4,0x4c3d8,0x4c3da,0x4c3dc,0x4c3de,0x4c3e2,0x4c3e8,0x4c3ee,0x4c3f4,0x4c3f6,0x4c3fc,0x4c402,0x4c404,0x4c406,0x4c408,0x4c40e,0x4c416,0x4c41c,0x4c422,0x4c424,0x4c426,0x4c42c,0x4c432,0x4c438,0x4c444,0x4c44a,0x4c44c,0x4c44e,0x4c452,0x4c454,0x4c458,0x4c45e,0x4c460,0x4c466,0x4c468,0x4c46e,0x4c470,0x4c472,0x4c476,0x4c478,0x4c47c,0x4c47e,0x4c482,0x4c488,0x4c48a,0x4c48c,0x4c48e,0x4c492,0x4c494,0x4c498,0x4c49e,0x4c4a0,0x4c4a2,0x4c4a6,0x4c4a8,0x4c4ae,0x4c4b4,0x4c4b8,0x4c4be,0x4c4c0,0x4c4c2,0x4c4c6,0x4c4c8,0x4c4cc,0x4c4d2,0x4c4d8,0x4c4de,0x4c4e0,0x4c4e6,0x4c4ec,0x4c4f2,0x4c4f4,0x4c4fa,0x4c500,0x4c506,0x4c50c,0x4c510,0x4c512,0x4c516,0x4c51c,0x4c520,0x4c526,0x4c528,0x4c52e,0x4c530,0x4c534,0x4c536,0x4c53a,0x4c53c,0x4c540,0x4c546,0x4c54a,0x4c54c,0x4c550,0x4c552,0x4c558,0x4c55a,0x4c55c,0x4c55e,0x4c564,0x4c566,0x4c56c,0x4c576,0x4c57c,0x4c582,0x4c588,0x4c58c,0x4c58e,0x4c592,0x4c594,0x4c598,0x4c59e,0x4c5a2,0x4c5a6,0x4c5a8,0x4c5ac,0x4c5ae,0x4c5b2,0x4c5b8,0x4c5ba,0x4c5be,0x4c5c0,0x4c5c4,0x4c5ca,0x4c5cc,0x4c5d0,0x4c5d2,0x4c5d6,0x4c5dc,0x4c5e2,0x4c5e6,0x4c5e8,0x4c5ec,0x4c5f2,0x4c5f8,0x4c5fe,0x4c604,0x4c60a,0x4c60c,0x4c610,0x4c616,0x4c61c,0x4c622,0x4c628,0x4c62c,0x4c62e,0x4c632,0x4c634,0x4c63a,0x4c63e,0x4c642,0x4c646,0x4c648,0x4c64a,0x4c64c,0x4c650,0x4c654,0x4c65e,0x4c664,0x4c66a,0x4c66c,0x4c670,0x4c676,0x4c67c,0x4c67e,0x4c684,0x4c68a,0x4c68e,0x4c694,0x4c696,0x4c69c,0x4c69e,0x4c6a0,0x4c6a6,0x4c6a8,0x4c6ac,0x4c6ae,0x4c6b2,0x4c6b8,0x4c6ba,0x4c6c0,0x4c6c4,0x4c6ca,0x4c6d0,0x4c6d4,0x4c6da,0x4c6de,0x4c6e0,0x4c6e2,0x4c6e4,0x4c6e8,0x4c6ee,0x4c6f6,0x4c6fc,0x4c6fe,0x4c704,0x4c708,0x4c70a,0x4c70c,0x4c70e,0x4c714,0x4c718,0x4c71a,0x4c720,0x4c724,0x4c72a,0x4c72c,0x4c732,0x4c734,0x4c73a,0x4c740,0x4c744,0x4c74a,0x4c754,0x4c75a,0x4c760,0x4c766,0x4c76a,0x4c76c,0x4c76e,0x4c770,0x4c774,0x4c776,0x4c77c,0x4c780,0x4c782,0x4c786,0x4c78c,0x4c792,0x4c794,0x4c796,0x4c798,0x4c79c,0x4c7a2,0x4c7a8,0x4c7ac,0x4c7ae,0x4c7b2,0x4c7b8,0x4c7be,0x4ccb4,0x4ccb8,0x4ccba,0x4ccbe,0x4ccc4,0x4ccc8,0x4ccd2,0x4ccd8,0x4ccdc,0x4ccde,0x4cce0,0x4cce2,0x4cce6,0x4cce8,0x4ccec,0x4ccf2,0x4ccf8,0x4ccfa,0x4cd00,0x4cd06,0x4cd0c,0x4cd0e,0x4cd14,0x4cd1a,0x4cd1c,0x4cd22,0x4cd28,0x4cd2c,0x4cd34,0x4cd3c,0x4cd42,0x4cd48,0x4cd4c,0x4cd4e,0x4cd54,0x4cd56,0x4cd5c,0x4cd62,0x4cd6c,0x4cd72,0x4cd78,0x4cd7c,0x4cd82,0x4cd86,0x4cd88,0x4cd8e,0x4cd94,0x4cd96,0x4cd9a,0x4cda0,0x4cda4,0x4cda6,0x4cdaa,0x4cdac,0x4cdb0,0x4cdb6,0x4cdbc,0x4cdc2,0x4cdc4,0x4cdca,0x4cdce,0x4cdd2,0x4cdd6,0x4cddc,0x4cdde,0x4cde2,0x4cde4,0x4cde8,0x4cdee,0x4cdf4,0x4cdfa,0x4cdfc,0x4ce02,0x4ce04,0x4ce0a,0x4ce10,0x4ce16,0x4ce18,0x4ce1e,0x4ce24,0x4ce26,0x4ce2c,0x4ce30,0x4ce34,0x4ce3a,0x4ce3c,0x4ce3e,0x4ce40,0x4ce44,0x4ce46,0x4ce4a,0x4ce50,0x4d0d6,0x4d0da,0x4d0dc,0x4d0e0,0x4d0e6,0x4d0ec,0x4d0f0,0x4d0f2,0x4d0f6,0x4d0fc,0x4d106,0x4d10c,0x4d10e,0x4d114,0x4d11a,0x4d11c,0x4d122,0x4d128,0x4d12e,0x4d130,0x4d134,0x4d136,0x4d13a,0x4d140,0x4d146,0x4d14c,0x4d150,0x4d154,0x4d158,0x4d15a,0x4d15e,0x4d164,0x4d168,0x4d16c,0x4d172,0x4d17c,0x4d182,0x4d184,0x4d18a,0x4d18c,0x4d190,0x4d192,0x4d196,0x4d19c,0x4d19e,0x4d1a4,0x4d1ae,0x4d1b4,0x4d1b6,0x4d1ba,0x4d1bc,0x4d1c0,0x4d1c6,0x4d1c8,0x4d1ce,0x4d1d2,0x4d1d8,0x4d1de,0x4d1e0,0x4d1e6,0x4d1ea,0x4d1ee,0x4d1f4,0x4d1fa,0x4d200,0x4d202,0x4d208,0x4d20e,0x4d214,0x4d218,0x4d21e,0x4d224,0x4d228,0x4d22e,0x4d230,0x4d236,0x4d238,0x4d23e,0x4d244,0x4d24a,0x4d24e,0x4d252,0x4d254,0x4d258,0x4d25c,0x4d262,0x4d266,0x4d26a,0x4d270,0x4d272,0x4d278,0x4d27a,0x4d280,0x4d286,0x4d288,0x4d28a,0x4d28e,0x4d294,0x4d29a,0x4d29c,0x4d2a2,0x4d2a4,0x4d2aa,0x4d84e,0x4d852,0x4d854,0x4d858,0x4d85e,0x4d862,0x4d866,0x4d86c,0x4d870,0x4d874,0x4d878,0x4d87e,0x4d884,0x4d88a,0x4d88c,0x4d892,0x4d898,0x4d89c,0x4d8a0,0x4d8a6,0x4d8ac,0x4d8ae,0x4d8b4,0x4d8ba,0x4d8be,0x4d8c4,0x4d8c8,0x4d8ce,0x4d8d2,0x4d8d6,0x4d8d8,0x4d8de,0x4d8e4,0x4d8ea,0x4d8f0,0x4d8fa,0x4d900,0x4d902,0x4d904,0x4d906,0x4d90a,0x4d90e,0x4d910,0x4d914,0x4d918,0x4d91a,0x4d91e,0x4d922,0x4d924,0x4d92a,0x4d92c,0x4d932,0x4d934,0x4d93a,0x4d940,0x4d946,0x4d950,0x4d956,0x4d95a,0x4d960,0x4d966,0x4d968,0x4d96c,0x4d96e,0x4d972,0x4d978,0x4d97a,0x4d980,0x4d984,0x4d9b2,0x4d9b6,0x4d9bc,0x4d9be,0x4d9c0,0x4d9c2,0x4d9c4,0x4d9ca,0x4d9cc,0x4d9ce,0x4d9d0,0x4d9d2,0x4d9d8,0x4d9da,0x4d9de,0x4d9e0,0x4d9e4,0x4d9e8,0x4d9ec,0x4d9ee,0x4d9f2,0x4d9f4,0x4d9fc,0x4da02,0x4da06,0x4da0a,0x4da0e,0x4da12,0x4da18,0x4da1c,0x4da22,0x4da24,0x4da2a,0x4da30,0x4da36,0x4da38,0x4da3c,0x4da3e,0x4da42,0x4da48,0x4da4e,0x4da58,0x4da5e,0x4da60,0x4da66,0x4da6c,0x4da6e,0x4da72,0x4da74,0x4da78,0x4da7e,0x4da82,0x4da84,0x4da8a,0x4da8c,0x4da94,0x4da9a,0x4daa0,0x4daa6,0x4daac,0x4dab2,0x4dab6,0x4daba,0x4dabe,0x4dac4,0x4daca,0x4dacc,0x4dad0,0x4dad2,0x4dad6,0x4dadc,0x4db04,0x4db08,0x4db0a,0x4db0e,0x4db14,0x4db18,0x4db1e,0x4db20,0x4db24,0x4db26,0x4db2a,0x4db2c,0x4db30,0x4db36,0x4db40,0x4db46,0x4db4c,0x4db50,0x4db52,0x4db56,0x4db58,0x4db5c,0x4db62,0x4db68,0x4db6a,0x4db70,0x4db74,0x4db78,0x4db7a,0x4db80,0x4db86,0x4db8a,0x4db90,0x4db94,0x4db9a,0x4db9c,0x4db9e,0x4dba0,0x4dba4,0x4dba6,0x4dbaa,0x4dbb0,0x4dbb2,0x4dbb6,0x4dbb8,0x4dbbc,0x4dbc2,0x4dbc8,0x4dbce,0x4dbd0,0x4dbd6,0x4dbd8,0x4dbde,0x4dbe2,0x4dbe8,0x4dbea,0x4dbee,0x4dbf4,0x4dbfa,0x4dc00,0x4dc06,0x4dc08,0x4dc0c,0x4dc0e,0x4dc12,0x4dc18,0x4dc1e,0x4dce4,0x4dce8,0x4dcea,0x4dcee,0x4dcf4,0x4dcfa,0x4dcfe,0x4dd00,0x4dd04,0x4dd0a,0x4dd0c,0x4dd12,0x4dd14,0x4dd18,0x4dd1c,0x4dd20,0x4dd26,0x4dd2c,0x4dd34,0x4dd3a,0x4dd40,0x4dd44,0x4dd48,0x4dd4c,0x4dd52,0x4dd58,0x4dd5a,0x4dd5e,0x4dd64,0x4dd66,0x4dd68,0x4dd6e,0x4dd70,0x4dd7a,0x4dd80,0x4dd82,0x4dd8c,0x4dd92,0x4dd9c,0x4dda2,0x4dda6,0x4dda8,0x4ddac,0x4ddae,0x4ddb2,0x4ddb4,0x4ddb8,0x4ddbe,0x4ddc0,0x4ddc6,0x4ddc8,0x4ddcc,0x4ddce,0x4ddd4,0x4ddda,0x4dde0,0x4dde2,0x4dde6,0x4dde8,0x4ddee,0x4ddf0,0x4ddf4,0x4ddf6,0x4ddfc,0x4de00,0x4de04,0x4de0a,0x4de0c,0x4de12,0x4de18,0x4de1e,0x4de22,0x4de28,0x4de2e,0x4de30,0x4de34,0x4de36,0x4de3a,0x4de40,0x4de46,0x4de4c,0x4de52,0x4de54,0x4de5a,0x4de60,0x4de62,0x4de68,0x4de6c,0x4de72,0x4de78,0x4de7c,0x4de7e,0x4de82,0x4de88,0x4de8a,0x4de8e,0x4de90,0x4de94,0x4de9a,0x4de9c,0x4dea2,0x4debc,0x4dec2,0x4e314,0x4e31a,0x4e320,0x4e326,0x4e3ba,0x4e3be,0x4e3c4,0x4e3c6,0x4ea1a,0x4ea1e,0x4ea20,0x4ea24,0x4ea2a,0x4ea2e,0x4ea30,0x4ea34,0x4ea3a,0x4ea3c,0x4ea40,0x4ea44,0x4ea4a,0x4ea50,0x4ea56,0x4ea5a,0x4ea5e,0x4ea64,0x4ea66,0x4ea6a,0x4ea6c,0x4ea70,0x4ea76,0x4ea78,0x4ea7e,0x4ea80,0x4ea8a,0x4ea90,0x4ea92,0x4ea96,0x4ea98,0x4ea9c,0x4eaa2,0x4eaa4,0x4eaaa,0x4eaac,0x4eab0,0x4eab2,0x4eab6,0x4eabc,0x4eac0,0x4eac2,0x4eac6,0x4eacc,0x4ead0,0x4ead4,0x4eada,0x4eade,0x4eae4,0x4eaec,0x4eaee,0x4eaf4,0x4eafa,0x4eafc,0x4eb02,0x4eb08,0x4eb0a,0x4eb10,0x4eb16,0x4eb18,0x4eb1e,0x4eb24,0x4eb2a,0x4eb30,0x4eb32,0x4eb38,0x4eb3a,0x4eb40,0x4eb42,0x4eb48,0x4eb4c,0x4ece2,0x4ece8,0x55dea,0x55df0,0x55df4,0x55df6,0x55dfc,0x55dfe,0x55e02,0x55e04,0x55e08,0x55e0e,0x55e10,0x55e16,0x55e18,0x55e1e,0x55e20,0x55e26,0x55e28,0x55e2c,0x55e2e,0x55e32,0x55e38,0x55e3c,0x55e42,0x55e44,0x55e4a,0x55e4c,0x55e4e,0x55e54,0x55e5e,0x55e64,0x55e6a,0x55e70,0x55e72,0x55e76,0x55e7a,0x55e80,0x55e82,0x55e86,0x55e88,0x55e8c,0x55e92,0x55e98};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions90_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x11378:return 2;case 0x11380:return 2;case 0x11386:return 2;case 0x113c0:return 3;case 0x1c242:return 2;case 0x1c24c:return 3;case 0x262c8:return 2;case 0x262d0:return 2;case 0x262dc:return 2;case 0x2667a:return 2;case 0x26684:return 3;case 0x275e2:return 2;case 0x275ea:return 2;case 0x2761e:return 2;case 0x27632:return 2;case 0x2763e:return 2;case 0x27648:return 2;case 0x2767c:return 2;case 0x276b2:return 2;case 0x276c6:return 2;case 0x276d2:return 2;case 0x276dc:return 2;case 0x27710:return 2;case 0x28ad4:return 3;case 0x28f40:return 3;case 0x298f4:return 2;case 0x29944:return 2;case 0x299f0:return 3;case 0x29e86:return 2;case 0x29e8e:return 2;case 0x29e96:return 2;case 0x29e9e:return 2;case 0x29eaa:return 2;case 0x29eb0:return 2;case 0x29eb8:return 2;case 0x29edc:return 2;case 0x29eee:return 2;case 0x29f06:return 2;case 0x29f40:return 2;case 0x29f4e:return 2;case 0x29fda:return 2;case 0x2a02c:return 2;case 0x2a038:return 3;case 0x2a048:return 2;case 0x2a04e:return 2;case 0x2a056:return 2;case 0x2a07a:return 2;case 0x2a080:return 2;case 0x2a09a:return 2;case 0x2da58:return 3;case 0x2f04e:return 2;case 0x2f056:return 2;case 0x2f062:return 2;case 0x2f0ba:return 2;case 0x2f0ce:return 2;case 0x2f0e4:return 2;case 0x2f0ee:return 2;case 0x2f0fe:return 2;case 0x2f104:return 2;case 0x2f11e:return 2;case 0x2f14c:return 2;case 0x2f152:return 2;case 0x2f15a:return 2;case 0x2f164:return 2;case 0x2f16a:return 2;case 0x2f178:return 2;case 0x2f184:return 2;case 0x2f18c:return 2;case 0x2f19a:return 2;case 0x2f1a0:return 2;case 0x2f1b2:return 2;case 0x2f1c0:return 2;case 0x2f1e0:return 2;case 0x2f1f0:return 2;case 0x2f21c:return 2;case 0x2f222:return 2;case 0x2f23c:return 2;case 0x2f262:return 3;case 0x2f29a:return 2;case 0x30208:return 2;case 0x3020e:return 2;case 0x30214:return 2;case 0x3022a:return 2;case 0x30234:return 2;case 0x3023e:return 2;case 0x30248:return 2;case 0x30254:return 2;case 0x30266:return 2;case 0x3026e:return 2;case 0x3029c:return 2;case 0x302b6:return 2;case 0x308a0:return 2;case 0x308ba:return 2;case 0x308c0:return 2;case 0x308e2:return 2;case 0x308ea:return 2;case 0x30984:return 2;case 0x3099e:return 2;case 0x309a4:return 2;case 0x309c6:return 2;case 0x309cc:return 2;case 0x309d4:return 2;case 0x309da:return 2;case 0x309e2:return 2;case 0x309f8:return 2;case 0x30a0e:return 2;case 0x30a2e:return 2;case 0x30a34:return 2;case 0x30a5c:return 2;case 0x30a74:return 2;case 0x30a96:return 2;case 0x31d54:return 2;case 0x31d6e:return 2;case 0x31d92:return 2;case 0x31d9c:return 2;case 0x31da2:return 2;case 0x31db8:return 2;case 0x31dcc:return 2;case 0x31ddc:return 2;case 0x31e0c:return 2;case 0x31e22:return 2;case 0x31e30:return 2;case 0x31e5c:return 2;case 0x31e80:return 2;case 0x3279a:return 2;case 0x327a4:return 2;case 0x327b6:return 2;case 0x327c2:return 2;case 0x327d4:return 2;case 0x327f4:return 2;case 0x328b6:return 2;case 0x328ca:return 2;case 0x328d2:return 2;case 0x328ea:return 2;case 0x32902:return 2;case 0x32918:return 2;case 0x32952:return 2;case 0x3296c:return 2;case 0x33a8e:return 2;case 0x33aa4:return 2;case 0x33bd4:return 2;case 0x33bf0:return 2;case 0x33c0c:return 2;case 0x33c1a:return 2;case 0x33c26:return 2;case 0x33c4a:return 2;case 0x33c52:return 2;case 0x33c6e:return 2;case 0x33c8a:return 2;case 0x33ca6:return 2;case 0x34168:return 2;case 0x34170:return 2;case 0x3417c:return 2;case 0x3418e:return 2;case 0x341a0:return 2;case 0x341b2:return 2;case 0x341c6:return 2;case 0x341ec:return 2;case 0x34202:return 2;case 0x3421a:return 3;case 0x3421e:return 2;case 0x34224:return 2;case 0x3423e:return 2;case 0x3c93a:return 2;case 0x3c946:return 3;case 0x40762:return 2;case 0x40768:return 3;case 0x49fb0:return 2;case 0x49fb6:return 2;case 0x49fd4:return 2;case 0x49fe4:return 2;case 0x49ff0:return 2;case 0x49ff8:return 2;case 0x4a028:return 2;case 0x4a036:return 2;case 0x4a03c:return 2;case 0x4a050:return 2;case 0x4a058:return 2;case 0x4a05e:return 2;case 0x4a066:return 2;case 0x4a06c:return 2;case 0x4a080:return 2;case 0x4a086:return 2;case 0x4a0a6:return 2;case 0x4a0b0:return 2;case 0x4a0d2:return 2;case 0x4a0ea:return 2;case 0x4a120:return 2;case 0x4a13e:return 2;case 0x4a14a:return 2;case 0x4a17e:return 2;case 0x4a190:return 2;case 0x4a198:return 2;case 0x4a1a6:return 2;case 0x4a1b6:return 2;case 0x4a1da:return 2;case 0x4a1e0:return 2;case 0x4a3f2:return 2;case 0x4a3fe:return 2;case 0x4a41e:return 2;case 0x4a430:return 2;case 0x4a43a:return 2;case 0x4a462:return 2;case 0x4a486:return 2;case 0x4a492:return 2;case 0x4a4b2:return 2;case 0x4a4b8:return 2;case 0x4a4da:return 2;case 0x4a4e2:return 2;case 0x4a4f8:return 2;case 0x4a500:return 2;case 0x4a506:return 2;case 0x4a52c:return 2;case 0x4a534:return 2;case 0x4a552:return 2;case 0x4a55c:return 2;case 0x4a562:return 2;case 0x4a568:return 2;case 0x4a574:return 2;case 0x4a580:return 2;case 0x4a58c:return 2;case 0x4a5f2:return 2;case 0x4a608:return 2;case 0x4a638:return 2;case 0x4a644:return 2;case 0x4a66a:return 2;case 0x4a68a:return 2;case 0x4a69e:return 2;case 0x4a6a6:return 2;case 0x4a744:return 2;case 0x4a74a:return 2;case 0x4a766:return 2;case 0x4a77e:return 2;case 0x4a784:return 2;case 0x4a78c:return 2;case 0x4a794:return 2;case 0x4a7b2:return 2;case 0x4a7ba:return 2;case 0x4a7c0:return 2;case 0x4a7cc:return 2;case 0x4a7d8:return 2;case 0x4a7de:return 2;case 0x4a7e4:return 2;case 0x4a816:return 2;case 0x4a82a:return 2;case 0x4a834:return 2;case 0x4a83a:return 2;case 0x4a842:return 2;case 0x4a848:return 2;case 0x4a84e:return 2;case 0x4a854:return 2;case 0x4a860:return 2;case 0x4a86e:return 2;case 0x4a87a:return 2;case 0x4a880:return 2;case 0x4a89c:return 2;case 0x4a8a2:return 2;case 0x4a8b0:return 2;case 0x4a8b6:return 2;case 0x4a8c0:return 2;case 0x4a8c6:return 2;case 0x4a8d2:return 2;case 0x4a8da:return 2;case 0x4a8e2:return 2;case 0x4a8e8:return 2;case 0x4a8f4:return 3;case 0x4a904:return 2;case 0x4aac6:return 2;case 0x4aadc:return 2;case 0x4aae2:return 2;case 0x4aafe:return 2;case 0x4ab0e:return 2;case 0x4ab16:return 2;case 0x4ab1e:return 2;case 0x4ab3e:return 2;case 0x4ab72:return 2;case 0x4ab78:return 2;case 0x4ab86:return 2;case 0x4ab8c:return 2;case 0x4ab9a:return 2;case 0x4aba6:return 2;case 0x4abac:return 2;case 0x4abbe:return 2;case 0x4abe0:return 2;case 0x4ac02:return 2;case 0x4ac0a:return 2;case 0x4ac38:return 2;case 0x4ac3e:return 2;case 0x4ac44:return 2;case 0x4ac4a:return 2;case 0x4ac50:return 2;case 0x4ac56:return 2;case 0x4ac5c:return 2;case 0x4ac62:return 2;case 0x4ac68:return 2;case 0x4ac6e:return 2;case 0x4ac76:return 2;case 0x4ac7c:return 2;case 0x4ac88:return 2;case 0x4aca8:return 2;case 0x4acca:return 2;case 0x4acd2:return 2;case 0x4acf4:return 2;case 0x4ad02:return 3;case 0x4ad08:return 2;case 0x4ad0e:return 2;case 0x4ad26:return 2;case 0x4ad3a:return 2;case 0x4ad48:return 2;case 0x4ad50:return 2;case 0x4ad5e:return 2;case 0x4ad76:return 2;case 0x4ad7e:return 2;case 0x4ad9c:return 2;case 0x4ada2:return 3;case 0x4adaa:return 2;case 0x4adb2:return 2;case 0x4adbe:return 3;case 0x4adc6:return 2;case 0x4adce:return 2;case 0x4adda:return 3;case 0x4ade4:return 2;case 0x4adee:return 3;case 0x4ae56:return 2;case 0x4ae78:return 2;case 0x4ae80:return 2;case 0x4ae8c:return 2;case 0x4ae92:return 2;case 0x4ae98:return 2;case 0x4aeaa:return 2;case 0x4aeb4:return 2;case 0x4aece:return 2;case 0x4aed6:return 2;case 0x4aee6:return 2;case 0x4aeee:return 2;case 0x4aef4:return 2;case 0x4af02:return 2;case 0x4af10:return 2;case 0x4af18:return 2;case 0x4af36:return 2;case 0x4af54:return 2;case 0x4af64:return 2;case 0x4af6a:return 2;case 0x4af84:return 2;case 0x4af8c:return 2;case 0x4af98:return 2;case 0x4afa2:return 2;case 0x4afb2:return 2;case 0x4afb8:return 2;case 0x4afc0:return 2;case 0x4afe6:return 2;case 0x4b00c:return 2;case 0x4b014:return 2;case 0x4b038:return 2;case 0x4b048:return 2;case 0x4b04e:return 2;case 0x4b08c:return 2;case 0x4b0b8:return 2;case 0x4b0ce:return 2;case 0x4b0d4:return 2;case 0x4b10c:return 2;case 0x4b138:return 2;case 0x4b13e:return 2;case 0x4b144:return 2;case 0x4b14a:return 3;case 0x4b39e:return 2;case 0x4b3bc:return 2;case 0x4b3c8:return 2;case 0x4b3d6:return 2;case 0x4b3de:return 2;case 0x4b3ee:return 2;case 0x4b3f6:return 2;case 0x4b3fe:return 2;case 0x4b408:return 2;case 0x4b444:return 2;case 0x4b45a:return 2;case 0x4b46c:return 2;case 0x4b476:return 2;case 0x4b47e:return 2;case 0x4b4aa:return 2;case 0x4b4b6:return 2;case 0x4b4c4:return 2;case 0x4b4d6:return 2;case 0x4b4de:return 2;case 0x4b52a:return 2;case 0x4b532:return 2;case 0x4b53c:return 2;case 0x4b546:return 2;case 0x4b7b4:return 2;case 0x4b7be:return 2;case 0x4b7c6:return 2;case 0x4b7ce:return 2;case 0x4b7da:return 2;case 0x4b7f0:return 2;case 0x4b7f8:return 2;case 0x4b80a:return 2;case 0x4b820:return 2;case 0x4b830:return 2;case 0x4b870:return 2;case 0x4b878:return 2;case 0x4b87e:return 2;case 0x4b884:return 2;case 0x4b898:return 2;case 0x4b8aa:return 2;case 0x4b8d6:return 2;case 0x4b8dc:return 2;case 0x4b8e8:return 2;case 0x4b918:return 2;case 0x4b920:return 2;case 0x4b938:return 2;case 0x4b944:return 2;case 0x4b94c:return 2;case 0x4b952:return 2;case 0x4b964:return 2;case 0x4b970:return 2;case 0x4b986:return 2;case 0x4b990:return 2;case 0x4b99c:return 2;case 0x4b9a4:return 2;case 0x4b9ac:return 2;case 0x4b9ae:return 2;case 0x4b9c4:return 2;case 0x4b9d2:return 2;case 0x4b9d8:return 2;case 0x4ba12:return 2;case 0x4bbbc:return 2;case 0x4bbc4:return 2;case 0x4bbcc:return 2;case 0x4bbd4:return 2;case 0x4bbfa:return 2;case 0x4bc00:return 2;case 0x4bc0a:return 2;case 0x4bc20:return 2;case 0x4bc28:return 2;case 0x4bc3a:return 2;case 0x4bc40:return 2;case 0x4bc4a:return 2;case 0x4bc60:return 2;case 0x4bc68:return 2;case 0x4bc70:return 2;case 0x4bff6:return 2;case 0x4c010:return 2;case 0x4c022:return 2;case 0x4c02c:return 2;case 0x4c046:return 2;case 0x4c050:return 2;case 0x4c056:return 2;case 0x4c096:return 2;case 0x4c0b2:return 2;case 0x4c0d0:return 2;case 0x4c114:return 2;case 0x4c120:return 2;case 0x4c168:return 2;case 0x4c170:return 2;case 0x4c176:return 2;case 0x4c17e:return 2;case 0x4c188:return 2;case 0x4c19a:return 2;case 0x4c1a0:return 2;case 0x4c1a6:return 2;case 0x4c1b0:return 2;case 0x4c1d0:return 2;case 0x4c1d8:return 2;case 0x4c1e4:return 2;case 0x4c1e6:return 2;case 0x4c1ee:return 2;case 0x4c23c:return 2;case 0x4c24a:return 3;case 0x4c24e:return 2;case 0x4c256:return 2;case 0x4c286:return 2;case 0x4c296:return 2;case 0x4c2a0:return 2;case 0x4c2ae:return 2;case 0x4c2ce:return 2;case 0x4c2d6:return 2;case 0x4c2e2:return 2;case 0x4c2ec:return 2;case 0x4c320:return 2;case 0x4c326:return 2;case 0x4c330:return 2;case 0x4c354:return 2;case 0x4c362:return 2;case 0x4c39c:return 2;case 0x4c3a2:return 2;case 0x4c3aa:return 2;case 0x4c3c8:return 2;case 0x4c3e2:return 2;case 0x4c3e8:return 2;case 0x4c3f6:return 2;case 0x4c3fc:return 2;case 0x4c408:return 2;case 0x4c426:return 2;case 0x4c42c:return 2;case 0x4c444:return 2;case 0x4c460:return 2;case 0x4c468:return 2;case 0x4c4a8:return 2;case 0x4c4cc:return 2;case 0x4c4d2:return 2;case 0x4c4d8:return 2;case 0x4c4e0:return 2;case 0x4c4ec:return 2;case 0x4c4f4:return 2;case 0x4c506:return 2;case 0x4c520:return 2;case 0x4c528:return 2;case 0x4c530:return 2;case 0x4c546:return 2;case 0x4c552:return 2;case 0x4c55e:return 2;case 0x4c566:return 2;case 0x4c576:return 2;case 0x4c582:return 2;case 0x4c59e:return 2;case 0x4c5a6:return 2;case 0x4c604:return 2;case 0x4c60a:return 3;case 0x4c610:return 2;case 0x4c616:return 2;case 0x4c622:return 2;case 0x4c634:return 2;case 0x4c65e:return 2;case 0x4c66c:return 2;case 0x4c676:return 2;case 0x4c67e:return 2;case 0x4c684:return 2;case 0x4c68e:return 2;case 0x4c696:return 2;case 0x4c6ca:return 2;case 0x4c6d0:return 2;case 0x4c6e8:return 2;case 0x4c70e:return 2;case 0x4c71a:return 2;case 0x4c72c:return 2;case 0x4c734:return 2;case 0x4c754:return 2;case 0x4c78c:return 2;case 0x4c7b8:return 2;case 0x4ccc4:return 2;case 0x4ccd2:return 2;case 0x4ccd8:return 2;case 0x4ccfa:return 2;case 0x4cd06:return 2;case 0x4cd0e:return 2;case 0x4cd14:return 2;case 0x4cd1c:return 2;case 0x4cd42:return 2;case 0x4cd4e:return 2;case 0x4cd5c:return 2;case 0x4cd6c:return 2;case 0x4cd88:return 2;case 0x4cd8e:return 2;case 0x4cd9a:return 2;case 0x4cda6:return 2;case 0x4cdac:return 2;case 0x4cdb0:return 2;case 0x4cdbc:return 2;case 0x4cdc4:return 2;case 0x4cdca:return 2;case 0x4cdd6:return 2;case 0x4cdee:return 2;case 0x4cdf4:return 2;case 0x4cdfc:return 2;case 0x4ce04:return 2;case 0x4ce0a:return 2;case 0x4ce18:return 2;case 0x4ce1e:return 2;case 0x4ce26:return 2;case 0x4ce2c:return 2;case 0x4ce34:return 2;case 0x4d106:return 2;case 0x4d10e:return 2;case 0x4d114:return 2;case 0x4d11c:return 2;case 0x4d128:return 2;case 0x4d146:return 2;case 0x4d14c:return 2;case 0x4d168:return 2;case 0x4d17c:return 2;case 0x4d184:return 2;case 0x4d19e:return 2;case 0x4d1ae:return 2;case 0x4d1c8:return 2;case 0x4d1d2:return 2;case 0x4d1d8:return 2;case 0x4d1e0:return 2;case 0x4d1e6:return 2;case 0x4d1ee:return 2;case 0x4d1fa:return 2;case 0x4d202:return 2;case 0x4d208:return 2;case 0x4d218:return 2;case 0x4d224:return 2;case 0x4d228:return 2;case 0x4d230:return 2;case 0x4d238:return 2;case 0x4d244:return 2;case 0x4d25c:return 2;case 0x4d26a:return 2;case 0x4d27a:return 2;case 0x4d280:return 2;case 0x4d28e:return 2;case 0x4d294:return 2;case 0x4d29c:return 2;case 0x4d2a4:return 2;case 0x4d85e:return 2;case 0x4d866:return 2;case 0x4d86c:return 2;case 0x4d870:return 2;case 0x4d878:return 2;case 0x4d87e:return 2;case 0x4d884:return 2;case 0x4d88c:return 2;case 0x4d892:return 2;case 0x4d8a6:return 2;case 0x4d8b4:return 2;case 0x4d8be:return 2;case 0x4d8d8:return 2;case 0x4d8de:return 2;case 0x4d8ea:return 2;case 0x4d8fa:return 2;case 0x4d906:return 2;case 0x4d90a:return 2;case 0x4d910:return 2;case 0x4d914:return 2;case 0x4d91a:return 2;case 0x4d91e:return 2;case 0x4d924:return 2;case 0x4d92c:return 2;case 0x4d934:return 2;case 0x4d940:return 2;case 0x4d950:return 2;case 0x4d95a:return 2;case 0x4d960:return 2;case 0x4d97a:return 2;case 0x4d980:return 2;case 0x4d9b6:return 2;case 0x4d9c0:return 2;case 0x4d9c4:return 2;case 0x4d9ce:return 2;case 0x4d9d2:return 2;case 0x4d9f2:return 3;case 0x4da12:return 2;case 0x4da1c:return 2;case 0x4da24:return 2;case 0x4da58:return 2;case 0x4da60:return 2;case 0x4da84:return 2;case 0x4dabe:return 2;case 0x4db18:return 2;case 0x4db20:return 2;case 0x4db40:return 2;case 0x4db46:return 2;case 0x4db4c:return 2;case 0x4db62:return 2;case 0x4db6a:return 2;case 0x4db70:return 2;case 0x4db7a:return 2;case 0x4db80:return 2;case 0x4db86:return 2;case 0x4db8a:return 2;case 0x4db94:return 2;case 0x4dbc8:return 2;case 0x4dbd0:return 2;case 0x4dbd8:return 2;case 0x4dbe2:return 2;case 0x4dbee:return 2;case 0x4dbf4:return 2;case 0x4dc00:return 2;case 0x4dc18:return 2;case 0x4dd0c:return 2;case 0x4dd20:return 2;case 0x4dd26:return 2;case 0x4dd4c:return 2;case 0x4dd52:return 2;case 0x4dd5e:return 2;case 0x4dd68:return 2;case 0x4dd7a:return 2;case 0x4dd8c:return 2;case 0x4dd9c:return 2;case 0x4dda8:return 2;case 0x4ddc0:return 2;case 0x4ddc8:return 2;case 0x4ddce:return 2;case 0x4ddda:return 2;case 0x4dde2:return 2;case 0x4dde8:return 2;case 0x4ddf0:return 2;case 0x4ddf6:return 2;case 0x4ddfc:return 2;case 0x4de0c:return 2;case 0x4de22:return 2;case 0x4de4c:return 2;case 0x4de54:return 2;case 0x4de62:return 2;case 0x4de82:return 2;case 0x4de9c:return 2;case 0x4e314:return 2;case 0x4e31a:return 2;case 0x4e3be:return 2;case 0x4ea3c:return 2;case 0x4ea50:return 2;case 0x4ea5e:return 2;case 0x4ea78:return 2;case 0x4ea8a:return 2;case 0x4eaa4:return 2;case 0x4eacc:return 2;case 0x4ead4:return 2;case 0x4eade:return 2;case 0x4eaee:return 2;case 0x4eaf4:return 2;case 0x4eafc:return 2;case 0x4eb02:return 2;case 0x4eb0a:return 2;case 0x4eb10:return 2;case 0x4eb18:return 2;case 0x4eb1e:return 2;case 0x4eb24:return 2;case 0x4eb2a:return 2;case 0x4eb32:return 2;case 0x4eb3a:return 2;case 0x4eb42:return 2;case 0x4eb48:return 2;case 0x55df0:return 2;case 0x55df6:return 2;case 0x55e10:return 2;case 0x55e18:return 2;case 0x55e20:return 2;case 0x55e3c:return 2;case 0x55e44:return 2;case 0x55e4e:return 2;case 0x55e5e:return 2;case 0x55e6a:return 2;case 0x55e72:return 2;case 0x55e92:return 2;default:return 0;}}
int umk3_native_actions90_step(unsigned pc){if(pc<0x1135e||pc>0x55e98)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1135e: { next=0x11362;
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
slot=0;break;}
case 0x11362: { next=0x11368;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x9f\x70",6))return 0;
uint32_t value=m68k_read16(0xff9f70u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1;break;}
case 0x11368: { next=0x1136e;
if(memcmp(g_rom+pc,"\xb0\x79\x00\xff\x9f\x70",6))return 0;
uint32_t b=m68k_read16(0xff9f70u);
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=2;break;}
case 0x1136e: { next=0x11370;
if(memcmp(g_rom+pc,"\x67\xf8",2))return 0;
next=((g_cpu.SR&4)!=0)?0x11368u:next;
slot=3;break;}
case 0x11370: { next=0x11378;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x44\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8144u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=4;break;}
case 0x11378: { next=0x1137c;
if(memcmp(g_rom+pc,"\x61\x00\x06\xde",4))return 0;
uint32_t target=0x11a58u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1137cu);
next=target;
slot=5;break;}
case 0x1137c: { next=0x11380;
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
slot=6;break;}
case 0x11380: { next=0x11386;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0d\x0c",6))return 0;
uint32_t target=0x10d0cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x11386u);
next=target;
slot=7;break;}
case 0x11386: { next=0x1138c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x1d\xcc",6))return 0;
uint32_t target=0x51dccu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1138cu);
next=target;
slot=8;break;}
case 0x1138c: { next=0x11390;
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
slot=9;break;}
case 0x11390: { next=0x11398;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=10;break;}
case 0x11398: { next=0x1139e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=11;break;}
case 0x1139e: { next=0x113a4;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=12;break;}
case 0x113a4: { next=0x113ac;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x0a\x00\xff\x02\x0a",8))return 0;
uint32_t value=0xau & 0xffffu;
m68k_write16(0xff020au,(uint16_t)(value));
render_nz(value,2);
slot=13;break;}
case 0x113ac: { next=0x113b4;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=14;break;}
case 0x113b4: { next=0x113bc;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=15;break;}
case 0x113bc: { next=0x113c0;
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
slot=16;break;}
case 0x113c0: { next=0x113c2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=17;break;}
case 0x1c23a: { next=0x1c23e;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=18;break;}
case 0x1c23e: { next=0x1c242;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=19;break;}
case 0x1c242: { next=0x1c248;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1c248u);
next=target;
slot=20;break;}
case 0x1c248: { next=0x1c24c;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=21;break;}
case 0x1c24c: { next=0x1c24e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=22;break;}
case 0x1e61a: { next=0x1e61c;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=23;break;}
case 0x1e61c: { next=0x1e61e;
if(memcmp(g_rom+pc,"\x60\x1a",2))return 0;
next=(1)?0x1e638u:next;
slot=24;break;}
case 0x1e63e: { next=0x1e640;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=25;break;}
case 0x1e640: { next=0x1e644;
if(memcmp(g_rom+pc,"\x60\x00\x00\xa8",4))return 0;
next=(1)?0x1e6eau:next;
slot=26;break;}
case 0x262b2: { next=0x262b6;
if(memcmp(g_rom+pc,"\x30\x3c\x01\x13",4))return 0;
uint32_t value=0x113u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=27;break;}
case 0x262b6: { next=0x262ba;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=28;break;}
case 0x262ba: { next=0x262c0;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=29;break;}
case 0x262c0: { next=0x262c2;
if(memcmp(g_rom+pc,"\x7c\x06",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[6],4);
slot=30;break;}
case 0x262c2: { next=0x262c8;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=31;break;}
case 0x262c8: { next=0x262ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x262ceu);
next=target;
slot=32;break;}
case 0x262ce: { next=0x262d0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=33;break;}
case 0x262d0: { next=0x262d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x262d6u);
next=target;
slot=34;break;}
case 0x262d6: { next=0x262dc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x80\x00",6))return 0;
uint32_t value=0x28000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=35;break;}
case 0x262dc: { next=0x262e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x262e2u);
next=target;
slot=36;break;}
case 0x262e2: { next=0x262e8;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[2]=value;
slot=37;break;}
case 0x262e8: { next=0x262ee;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=38;break;}
case 0x262ee: { next=0x262f2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x262feu;
slot=39;break;}
case 0x262f2: { next=0x262f4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=40;break;}
case 0x262f4: { next=0x262f8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=41;break;}
case 0x262f8: { next=0x262fe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=42;break;}
case 0x262fe: { next=0x26302;
if(memcmp(g_rom+pc,"\x60\x00\x0b\x2c",4))return 0;
next=(1)?0x26e2cu:next;
slot=43;break;}
case 0x265a0: { next=0x265a4;
if(memcmp(g_rom+pc,"\x48\xe7\x06\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[6]);
base-=4;
m68k_write32(base,g_cpu.D[5]);
g_cpu.A[7]=base;
slot=44;break;}
case 0x265a4: { next=0x265a8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x7e",4))return 0;
next=(1)?0x26624u:next;
slot=45;break;}
case 0x26666: { next=0x2666a;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=46;break;}
case 0x2666a: { next=0x2666e;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=47;break;}
case 0x2666e: { next=0x26672;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=48;break;}
case 0x26672: { next=0x2667a;
if(memcmp(g_rom+pc,"\x3b\x79\x00\xff\xc4\xa0\x00\x6c",8))return 0;
uint32_t value=m68k_read16(0xffc4a0u);
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=49;break;}
case 0x2667a: { next=0x26680;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x65\xa0",6))return 0;
uint32_t target=0x265a0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26680u);
next=target;
slot=50;break;}
case 0x26680: { next=0x26684;
if(memcmp(g_rom+pc,"\x4c\xdf\x21\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=51;break;}
case 0x26684: { next=0x26686;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=52;break;}
case 0x275cc: { next=0x275d2;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x01",6))return 0;
uint32_t value=0x1u & 0xffffffffu;
g_cpu.A[3]=value;
slot=53;break;}
case 0x275d2: { next=0x275d8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=54;break;}
case 0x275d8: { next=0x275e2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x75\xf8\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x275f8u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=55;break;}
case 0x275e2: { next=0x275e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x275e8u);
next=target;
slot=56;break;}
case 0x275e8: { next=0x275ea;
if(memcmp(g_rom+pc,"\x70\x28",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[0],4);
slot=57;break;}
case 0x275ea: { next=0x275f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x275f0u);
next=target;
slot=58;break;}
case 0x275f0: { next=0x275f2;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=59;break;}
case 0x275f2: { next=0x275f4;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=60;break;}
case 0x275f4: { next=0x275f8;
if(memcmp(g_rom+pc,"\x66\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&4)==0)?0x275d2u:next;
slot=61;break;}
case 0x275f8: { next=0x275fa;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=62;break;}
case 0x275fa: { next=0x27600;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=63;break;}
case 0x27600: { next=0x27606;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=64;break;}
case 0x27606: { next=0x2760c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=65;break;}
case 0x2760c: { next=0x27612;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=66;break;}
case 0x27612: { next=0x27618;
if(memcmp(g_rom+pc,"\x28\x3c\x00\x1e\x00\x01",6))return 0;
uint32_t value=0x1e0001u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=67;break;}
case 0x27618: { next=0x2761e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=68;break;}
case 0x2761e: { next=0x27622;
if(memcmp(g_rom+pc,"\x61\x00\x04\x86",4))return 0;
uint32_t target=0x27aa6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27622u);
next=target;
slot=69;break;}
case 0x27622: { next=0x27628;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=70;break;}
case 0x27628: { next=0x27632;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x76\x3e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2763eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=71;break;}
case 0x27632: { next=0x27638;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27638u);
next=target;
slot=72;break;}
case 0x27638: { next=0x2763e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=73;break;}
case 0x2763e: { next=0x27642;
if(memcmp(g_rom+pc,"\x61\x00\x05\x94",4))return 0;
uint32_t target=0x27bd4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27642u);
next=target;
slot=74;break;}
case 0x27642: { next=0x27648;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x24\x00\x00",6))return 0;
uint32_t value=0x240000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=75;break;}
case 0x27648: { next=0x2764c;
if(memcmp(g_rom+pc,"\x61\x00\x01\x7a",4))return 0;
uint32_t target=0x277c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2764cu);
next=target;
slot=76;break;}
case 0x2764c: { next=0x27650;
if(memcmp(g_rom+pc,"\x60\x00\x01\x42",4))return 0;
next=(1)?0x27790u:next;
slot=77;break;}
case 0x27650: { next=0x27652;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=78;break;}
case 0x27652: { next=0x27658;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=79;break;}
case 0x27658: { next=0x2765e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=80;break;}
case 0x2765e: { next=0x27664;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=81;break;}
case 0x27664: { next=0x2766a;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=82;break;}
case 0x2766a: { next=0x27670;
if(memcmp(g_rom+pc,"\x28\x3c\xff\xad\x00\x01",6))return 0;
uint32_t value=0xffad0001u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=83;break;}
case 0x27670: { next=0x27676;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=84;break;}
case 0x27676: { next=0x2767c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x06",6))return 0;
uint32_t value=0x6u & 0xffffffffu;
g_cpu.A[2]=value;
slot=85;break;}
case 0x2767c: { next=0x27680;
if(memcmp(g_rom+pc,"\x61\x00\x04\x1a",4))return 0;
uint32_t target=0x27a98u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27680u);
next=target;
slot=86;break;}
case 0x27680: { next=0x27686;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=87;break;}
case 0x27686: { next=0x27688;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=88;break;}
case 0x27688: { next=0x2768e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=89;break;}
case 0x2768e: { next=0x27694;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=90;break;}
case 0x27694: { next=0x2769a;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=91;break;}
case 0x2769a: { next=0x276a0;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=92;break;}
case 0x276a0: { next=0x276a6;
if(memcmp(g_rom+pc,"\x28\x3c\x00\x20\x00\x20",6))return 0;
uint32_t value=0x200020u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=93;break;}
case 0x276a6: { next=0x276ac;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=94;break;}
case 0x276ac: { next=0x276b2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=95;break;}
case 0x276b2: { next=0x276b6;
if(memcmp(g_rom+pc,"\x61\x00\x03\xe4",4))return 0;
uint32_t target=0x27a98u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x276b6u);
next=target;
slot=96;break;}
case 0x276b6: { next=0x276bc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=97;break;}
case 0x276bc: { next=0x276c6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x76\xd2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x276d2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=98;break;}
case 0x276c6: { next=0x276cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x276ccu);
next=target;
slot=99;break;}
case 0x276cc: { next=0x276d2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=100;break;}
case 0x276d2: { next=0x276d6;
if(memcmp(g_rom+pc,"\x61\x00\x05\x00",4))return 0;
uint32_t target=0x27bd4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x276d6u);
next=target;
slot=101;break;}
case 0x276d6: { next=0x276dc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x20\x00\x20",6))return 0;
uint32_t value=0x200020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=102;break;}
case 0x276dc: { next=0x276e0;
if(memcmp(g_rom+pc,"\x61\x00\x00\xe6",4))return 0;
uint32_t target=0x277c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x276e0u);
next=target;
slot=103;break;}
case 0x276e0: { next=0x276e4;
if(memcmp(g_rom+pc,"\x60\x00\x00\xae",4))return 0;
next=(1)?0x27790u:next;
slot=104;break;}
case 0x276e4: { next=0x276e6;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=105;break;}
case 0x276e6: { next=0x276ec;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=106;break;}
case 0x276ec: { next=0x276f2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=107;break;}
case 0x276f2: { next=0x276f8;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=108;break;}
case 0x276f8: { next=0x276fe;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=109;break;}
case 0x276fe: { next=0x27704;
if(memcmp(g_rom+pc,"\x28\x3c\xff\xad\x00\x01",6))return 0;
uint32_t value=0xffad0001u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=110;break;}
case 0x27704: { next=0x2770a;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=111;break;}
case 0x2770a: { next=0x27710;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=112;break;}
case 0x27710: { next=0x27714;
if(memcmp(g_rom+pc,"\x61\x00\x03\x86",4))return 0;
uint32_t target=0x27a98u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27714u);
next=target;
slot=113;break;}
case 0x27714: { next=0x2771a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=114;break;}
case 0x2817e: { next=0x28188;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x81\x20\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x28120u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=115;break;}
case 0x28aaa: { next=0x28ab0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x24",6))return 0;
uint32_t value=0xfff224u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=116;break;}
case 0x28ab0: { next=0x28ab6;
if(memcmp(g_rom+pc,"\x24\x39\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.D[2]=value;
render_nz(value,4);
slot=117;break;}
case 0x28ab6: { next=0x28ab8;
if(memcmp(g_rom+pc,"\xb1\xc2",2))return 0;
uint32_t raw=g_cpu.D[2] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=118;break;}
case 0x28ab8: { next=0x28aba;
if(memcmp(g_rom+pc,"\x67\x1c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x28ad6u:next;
slot=119;break;}
case 0x28aba: { next=0x28ac0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\x96",6))return 0;
uint32_t value=0xfff396u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=120;break;}
case 0x28ac0: { next=0x28ac6;
if(memcmp(g_rom+pc,"\x24\x39\x00\xff\xf3\x8a",6))return 0;
uint32_t value=m68k_read32(0xfff38au);
g_cpu.D[2]=value;
render_nz(value,4);
slot=121;break;}
case 0x28ac6: { next=0x28ac8;
if(memcmp(g_rom+pc,"\xb1\xc2",2))return 0;
uint32_t raw=g_cpu.D[2] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=122;break;}
case 0x28ac8: { next=0x28aca;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x28ad6u:next;
slot=123;break;}
case 0x28aca: { next=0x28ace;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=124;break;}
case 0x28ace: { next=0x28ad0;
if(memcmp(g_rom+pc,"\xe2\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=125;break;}
case 0x28ad0: { next=0x28ad4;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=126;break;}
case 0x28ad4: { next=0x28ad6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=127;break;}
case 0x28b78: { next=0x28b7c;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=128;break;}
case 0x28b7c: { next=0x28b80;
if(memcmp(g_rom+pc,"\x00\x47\x00\x08",4))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=129;break;}
case 0x28b80: { next=0x28b84;
if(memcmp(g_rom+pc,"\x60\x00\x00\x9a",4))return 0;
next=(1)?0x28c1cu:next;
slot=130;break;}
case 0x28f32: { next=0x28f3a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x2d",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa02du,(uint8_t)(value));
render_nz(value,1);
slot=131;break;}
case 0x28f3a: { next=0x28f40;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\x9f\x28",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xff9f28u,(uint32_t)(value));
render_nz(value,4);
slot=132;break;}
case 0x28f40: { next=0x28f42;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=133;break;}
case 0x2988c: { next=0x29890;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=134;break;}
case 0x29890: { next=0x29894;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=135;break;}
case 0x29894: { next=0x29896;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=136;break;}
case 0x29896: { next=0x29898;
if(memcmp(g_rom+pc,"\x60\x08",2))return 0;
next=(1)?0x298a0u:next;
slot=137;break;}
case 0x298e8: { next=0x298ec;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=138;break;}
case 0x298ec: { next=0x298f0;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=139;break;}
case 0x298f0: { next=0x298f4;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=140;break;}
case 0x298f4: { next=0x298fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x298fau);
next=target;
slot=141;break;}
case 0x298fa: { next=0x298fc;
if(memcmp(g_rom+pc,"\x60\x76",2))return 0;
next=(1)?0x29972u:next;
slot=142;break;}
case 0x29938: { next=0x2993c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=143;break;}
case 0x2993c: { next=0x29940;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=144;break;}
case 0x29940: { next=0x29944;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=145;break;}
case 0x29944: { next=0x2994a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2994au);
next=target;
slot=146;break;}
case 0x2994a: { next=0x2994c;
if(memcmp(g_rom+pc,"\x60\x26",2))return 0;
next=(1)?0x29972u:next;
slot=147;break;}
case 0x299e6: { next=0x299e8;
if(memcmp(g_rom+pc,"\x70\x51",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x51;
render_nz(g_cpu.D[0],4);
slot=148;break;}
case 0x299e8: { next=0x299ea;
if(memcmp(g_rom+pc,"\x60\x02",2))return 0;
next=(1)?0x299ecu:next;
slot=149;break;}
case 0x299ec: { next=0x299f0;
if(memcmp(g_rom+pc,"\x2d\x80\x58\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=150;break;}
case 0x299f0: { next=0x299f2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=151;break;}
case 0x299fe: { next=0x29a04;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x9a\x0a",6))return 0;
uint32_t value=0x29a0au & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=152;break;}
case 0x29a04: { next=0x29a0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x90\xfc",6))return 0;
next=0x290fcu;
slot=153;break;}
case 0x29e7c: { next=0x29e7e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=154;break;}
case 0x29e7e: { next=0x29e82;
if(memcmp(g_rom+pc,"\x2b\x40\x00\x62",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (98)),(uint32_t)(value));
render_nz(value,4);
slot=155;break;}
case 0x29e82: { next=0x29e84;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=156;break;}
case 0x29e84: { next=0x29e86;
if(memcmp(g_rom+pc,"\x72\x20",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[1],4);
slot=157;break;}
case 0x29e86: { next=0x29e8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e8cu);
next=target;
slot=158;break;}
case 0x29e8c: { next=0x29e8e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=159;break;}
case 0x29e8e: { next=0x29e94;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e94u);
next=target;
slot=160;break;}
case 0x29e94: { next=0x29e96;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=161;break;}
case 0x29e96: { next=0x29e9c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29e9cu);
next=target;
slot=162;break;}
case 0x29e9c: { next=0x29e9e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=163;break;}
case 0x29e9e: { next=0x29ea4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29ea4u);
next=target;
slot=164;break;}
case 0x29ea4: { next=0x29eaa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x2u & 0xffffffffu;
g_cpu.A[1]=value;
slot=165;break;}
case 0x29eaa: { next=0x29eb0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29eb0u);
next=target;
slot=166;break;}
case 0x29eb0: { next=0x29eb6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29eb6u);
next=target;
slot=167;break;}
case 0x29eb6: { next=0x29eb8;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=168;break;}
case 0x29eb8: { next=0x29ebe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29ebeu);
next=target;
slot=169;break;}
case 0x29ebe: { next=0x29ec0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=170;break;}
case 0x29ec0: { next=0x29ec4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29ed0u;
slot=171;break;}
case 0x29ec4: { next=0x29ec6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=172;break;}
case 0x29ec6: { next=0x29eca;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=173;break;}
case 0x29eca: { next=0x29ed0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=174;break;}
case 0x29ed0: { next=0x29ed2;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=175;break;}
case 0x29ed2: { next=0x29ed6;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=176;break;}
case 0x29ed6: { next=0x29edc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x09\x00\x00",6))return 0;
uint32_t value=0x90000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=177;break;}
case 0x29edc: { next=0x29ee2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29ee2u);
next=target;
slot=178;break;}
case 0x29ee2: { next=0x29ee4;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=179;break;}
case 0x29ee4: { next=0x29eee;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x9f\x2e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x29f2eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=180;break;}
case 0x29eee: { next=0x29ef4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29ef4u);
next=target;
slot=181;break;}
case 0x29ef4: { next=0x29efa;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x62\x08\x62",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (98)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (98)),(uint32_t)(value));
render_nz(value,4);
slot=182;break;}
case 0x29efa: { next=0x29f00;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x04",6))return 0;
uint32_t value=0x604u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=183;break;}
case 0x29f00: { next=0x29f04;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=184;break;}
case 0x29f04: { next=0x29f06;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=185;break;}
case 0x29f06: { next=0x29f0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f0cu);
next=target;
slot=186;break;}
case 0x29f0c: { next=0x29f0e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=187;break;}
case 0x29f0e: { next=0x29f12;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29f1eu;
slot=188;break;}
case 0x29f12: { next=0x29f14;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=189;break;}
case 0x29f14: { next=0x29f18;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=190;break;}
case 0x29f18: { next=0x29f1e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=191;break;}
case 0x29f1e: { next=0x29f20;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=192;break;}
case 0x29f20: { next=0x29f22;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=193;break;}
case 0x29f22: { next=0x29f28;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=194;break;}
case 0x29f28: { next=0x29f2a;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=195;break;}
case 0x29f2a: { next=0x29f2e;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=196;break;}
case 0x29f2e: { next=0x29f34;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x04\x00\x2c",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (4)));
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=197;break;}
case 0x29f34: { next=0x29f3a;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x02\x00\x4a",6))return 0;
uint32_t value=0x2u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=198;break;}
case 0x29f3a: { next=0x29f40;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[1]=value;
slot=199;break;}
case 0x29f40: { next=0x29f46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f46u);
next=target;
slot=200;break;}
case 0x29f46: { next=0x29f48;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=201;break;}
case 0x29f48: { next=0x29f4e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x09\x00\x00",6))return 0;
uint32_t value=0x90000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=202;break;}
case 0x29f4e: { next=0x29f54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f54u);
next=target;
slot=203;break;}
case 0x29f54: { next=0x29f5a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[3]=value;
slot=204;break;}
case 0x29f5a: { next=0x29f60;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\x9f\xda",6))return 0;
uint32_t value=0x29fdau & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=205;break;}
case 0x29f60: { next=0x29f64;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29f70u;
slot=206;break;}
case 0x29f64: { next=0x29f66;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=207;break;}
case 0x29f66: { next=0x29f6a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=208;break;}
case 0x29f6a: { next=0x29f70;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x50",6))return 0;
next=0x2d750u;
slot=209;break;}
case 0x29fda: { next=0x29fe0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xa0\x12",6))return 0;
uint32_t target=0x2a012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29fe0u);
next=target;
slot=210;break;}
case 0x29fe0: { next=0x29fe4;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x62",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (98)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=211;break;}
case 0x29fe4: { next=0x29fe8;
if(memcmp(g_rom+pc,"\x67\x00\x3a\x72",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2da58u:next;
slot=212;break;}
case 0x2a012: { next=0x2a016;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=213;break;}
case 0x2a016: { next=0x2a018;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=214;break;}
case 0x2a018: { next=0x2a01c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x1a",4))return 0;
next=((g_cpu.SR&4)==0)?0x2a034u:next;
slot=215;break;}
case 0x2a01c: { next=0x2a022;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x1e",6))return 0;
uint32_t value=0x11eu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=216;break;}
case 0x2a022: { next=0x2a02c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xa0\x3a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2a03au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=217;break;}
case 0x2a02c: { next=0x2a032;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a032u);
next=target;
slot=218;break;}
case 0x2a032: { next=0x2a034;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=219;break;}
case 0x2a034: { next=0x2a038;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=220;break;}
case 0x2a038: { next=0x2a03a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=221;break;}
case 0x2a03a: { next=0x2a03c;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=222;break;}
case 0x2a03c: { next=0x2a03e;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=223;break;}
case 0x2a03e: { next=0x2a042;
if(memcmp(g_rom+pc,"\x31\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=224;break;}
case 0x2a042: { next=0x2a048;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[1]=value;
slot=225;break;}
case 0x2a048: { next=0x2a04e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a04eu);
next=target;
slot=226;break;}
case 0x2a04e: { next=0x2a054;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a054u);
next=target;
slot=227;break;}
case 0x2a054: { next=0x2a056;
if(memcmp(g_rom+pc,"\x2a\x19",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
g_cpu.D[5]=value;
render_nz(value,4);
slot=228;break;}
case 0x2a056: { next=0x2a05c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a05cu);
next=target;
slot=229;break;}
case 0x2a05c: { next=0x2a062;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x04\x00\x2c",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (4)));
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=230;break;}
case 0x2a062: { next=0x2a06a;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=231;break;}
case 0x2a06a: { next=0x2a070;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x08\x00\x48",6))return 0;
uint32_t value=0x8u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=232;break;}
case 0x2a070: { next=0x2a076;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=233;break;}
case 0x2a076: { next=0x2a078;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=234;break;}
case 0x2a078: { next=0x2a07a;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=235;break;}
case 0x2a07a: { next=0x2a080;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a080u);
next=target;
slot=236;break;}
case 0x2a080: { next=0x2a086;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a086u);
next=target;
slot=237;break;}
case 0x2a086: { next=0x2a088;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=238;break;}
case 0x2a088: { next=0x2a08c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a098u;
slot=239;break;}
case 0x2a08c: { next=0x2a08e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=240;break;}
case 0x2a08e: { next=0x2a092;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=241;break;}
case 0x2a092: { next=0x2a098;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=242;break;}
case 0x2a098: { next=0x2a09a;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=243;break;}
case 0x2a09a: { next=0x2a0a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a0a0u);
next=target;
slot=244;break;}
case 0x2a0a0: { next=0x2a0a4;
if(memcmp(g_rom+pc,"\x60\x00\x39\xfc",4))return 0;
next=(1)?0x2da9eu:next;
slot=245;break;}
case 0x2da58: { next=0x2da5a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=246;break;}
case 0x2da9e: { next=0x2daa4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=247;break;}
case 0x2f048: { next=0x2f04e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x0d",6))return 0;
uint32_t value=0x20du & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=248;break;}
case 0x2f04e: { next=0x2f054;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f054u);
next=target;
slot=249;break;}
case 0x2f054: { next=0x2f056;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=250;break;}
case 0x2f056: { next=0x2f05c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f05cu);
next=target;
slot=251;break;}
case 0x2f05c: { next=0x2f062;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf7\x00\x00",6))return 0;
uint32_t value=0xfff70000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=252;break;}
case 0x2f062: { next=0x2f068;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f068u);
next=target;
slot=253;break;}
case 0x2f068: { next=0x2f06a;
if(memcmp(g_rom+pc,"\x26\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=254;break;}
case 0x2f06a: { next=0x2f070;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x01\x00\x02",6))return 0;
uint32_t value=0x10002u & 0xffffffffu;
g_cpu.A[1]=value;
slot=255;break;}
case 0x2f070: { next=0x2f076;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf7\x00\x00",6))return 0;
uint32_t value=0xfff70000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=256;break;}
case 0x2f076: { next=0x2f07c;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfc\x80\x00",6))return 0;
uint32_t value=0xfffc8000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=257;break;}
case 0x2f07c: { next=0x2f082;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x30\x00",6))return 0;
uint32_t value=0x3000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=258;break;}
case 0x2f082: { next=0x2f084;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=259;break;}
case 0x2f084: { next=0x2f08a;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\xf0\xae",6))return 0;
uint32_t value=0x2f0aeu & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=260;break;}
case 0x2f08a: { next=0x2f08e;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=261;break;}
case 0x2f08e: { next=0x2f092;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2f09eu;
slot=262;break;}
case 0x2f092: { next=0x2f094;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=263;break;}
case 0x2f094: { next=0x2f098;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=264;break;}
case 0x2f098: { next=0x2f09e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=265;break;}
case 0x2f0ae: { next=0x2f0b0;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=266;break;}
case 0x2f0b0: { next=0x2f0b2;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2f0b8u:next;
slot=267;break;}
case 0x2f0b2: { next=0x2f0b4;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=268;break;}
case 0x2f0b4: { next=0x2f0b8;
if(memcmp(g_rom+pc,"\x60\x00\x01\xac",4))return 0;
next=(1)?0x2f262u:next;
slot=269;break;}
case 0x2f0b8: { next=0x2f0ba;
if(memcmp(g_rom+pc,"\x70\x12",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x12;
render_nz(g_cpu.D[0],4);
slot=270;break;}
case 0x2f0ba: { next=0x2f0c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f0c0u);
next=target;
slot=271;break;}
case 0x2f0c0: { next=0x2f0c4;
if(memcmp(g_rom+pc,"\x64\x00\x01\xa0",4))return 0;
next=((g_cpu.SR&1)==0)?0x2f262u:next;
slot=272;break;}
case 0x2f0c4: { next=0x2f0c8;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=273;break;}
case 0x2f0c8: { next=0x2f0cc;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=274;break;}
case 0x2f0cc: { next=0x2f0ce;
if(memcmp(g_rom+pc,"\x20\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=275;break;}
case 0x2f0ce: { next=0x2f0d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f0d4u);
next=target;
slot=276;break;}
case 0x2f0d4: { next=0x2f0da;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=277;break;}
case 0x2f0da: { next=0x2f0de;
if(memcmp(g_rom+pc,"\x66\x00\x01\x88",4))return 0;
next=((g_cpu.SR&4)==0)?0x2f264u:next;
slot=278;break;}
case 0x2f0de: { next=0x2f0e4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x0d",6))return 0;
uint32_t value=0x20du & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=279;break;}
case 0x2f0e4: { next=0x2f0ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x66\x66",6))return 0;
uint32_t target=0x26666u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f0eau);
next=target;
slot=280;break;}
case 0x2f0ea: { next=0x2f0ee;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=281;break;}
case 0x2f0ee: { next=0x2f0f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f0f4u);
next=target;
slot=282;break;}
case 0x2f0f4: { next=0x2f0fe;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xf2\x9a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2f29au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=283;break;}
case 0x2f0fe: { next=0x2f104;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f104u);
next=target;
slot=284;break;}
case 0x2f104: { next=0x2f10a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x4c",6))return 0;
uint32_t target=0x28e4cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f10au);
next=target;
slot=285;break;}
case 0x2f10a: { next=0x2f10c;
if(memcmp(g_rom+pc,"\x65\x12",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2f11eu:next;
slot=286;break;}
case 0x2f11e: { next=0x2f124;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f124u);
next=target;
slot=287;break;}
case 0x2f124: { next=0x2f126;
if(memcmp(g_rom+pc,"\x64\x26",2))return 0;
next=((g_cpu.SR&1)==0)?0x2f14cu:next;
slot=288;break;}
case 0x2f14c: { next=0x2f152;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x5c",6))return 0;
uint32_t target=0x2975cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f152u);
next=target;
slot=289;break;}
case 0x2f152: { next=0x2f158;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xe8",6))return 0;
uint32_t target=0x298e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f158u);
next=target;
slot=290;break;}
case 0x2f158: { next=0x2f15a;
if(memcmp(g_rom+pc,"\x70\xe0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe0;
render_nz(g_cpu.D[0],4);
slot=291;break;}
case 0x2f15a: { next=0x2f160;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x8c",6))return 0;
uint32_t target=0x2988cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f160u);
next=target;
slot=292;break;}
case 0x2f160: { next=0x2f164;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=293;break;}
case 0x2f164: { next=0x2f16a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x24",6))return 0;
uint32_t target=0x29924u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f16au);
next=target;
slot=294;break;}
case 0x2f16a: { next=0x2f170;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f170u);
next=target;
slot=295;break;}
case 0x2f170: { next=0x2f172;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=296;break;}
case 0x2f172: { next=0x2f178;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfb\x00\x00",6))return 0;
uint32_t value=0xfffb0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=297;break;}
case 0x2f178: { next=0x2f17e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f17eu);
next=target;
slot=298;break;}
case 0x2f17e: { next=0x2f184;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=299;break;}
case 0x2f184: { next=0x2f18a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xfc",6))return 0;
uint32_t target=0x298fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f18au);
next=target;
slot=300;break;}
case 0x2f18a: { next=0x2f18c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=301;break;}
case 0x2f18c: { next=0x2f192;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f192u);
next=target;
slot=302;break;}
case 0x2f192: { next=0x2f196;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=303;break;}
case 0x2f196: { next=0x2f19a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=304;break;}
case 0x2f19a: { next=0x2f19e;
if(memcmp(g_rom+pc,"\x61\x00\x15\xb8",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f19eu);
next=target;
slot=305;break;}
case 0x2f19e: { next=0x2f1a0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=306;break;}
case 0x2f1a0: { next=0x2f1a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f1a6u);
next=target;
slot=307;break;}
case 0x2f1a6: { next=0x2f1a8;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=308;break;}
case 0x2f1a8: { next=0x2f1ac;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=309;break;}
case 0x2f1ac: { next=0x2f1ae;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=310;break;}
case 0x2f1ae: { next=0x2f1b2;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=311;break;}
case 0x2f1b2: { next=0x2f1b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f1b8u);
next=target;
slot=312;break;}
case 0x2f1b8: { next=0x2f1bc;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=313;break;}
case 0x2f1bc: { next=0x2f1be;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=314;break;}
case 0x2f1be: { next=0x2f1c0;
if(memcmp(g_rom+pc,"\x66\x08",2))return 0;
next=((g_cpu.SR&4)==0)?0x2f1c8u:next;
slot=315;break;}
case 0x2f1c0: { next=0x2f1c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f1c6u);
next=target;
slot=316;break;}
case 0x2f1c6: { next=0x2f1c8;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=317;break;}
case 0x2f1c8: { next=0x2f1cc;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=318;break;}
case 0x2f1cc: { next=0x2f1d0;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (60)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=319;break;}
case 0x2f1d0: { next=0x2f1d4;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=320;break;}
case 0x2f1d4: { next=0x2f1d6;
if(memcmp(g_rom+pc,"\x66\x26",2))return 0;
next=((g_cpu.SR&4)==0)?0x2f1fcu:next;
slot=321;break;}
case 0x2f1d6: { next=0x2f1da;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x10",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
g_cpu.A[7]=base;
slot=322;break;}
case 0x2f1da: { next=0x2f1e0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x03",6))return 0;
uint32_t value=0x30003u & 0xffffffffu;
g_cpu.A[3]=value;
slot=323;break;}
case 0x2f1e0: { next=0x2f1e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f1e6u);
next=target;
slot=324;break;}
case 0x2f1e6: { next=0x2f1ea;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=325;break;}
case 0x2f1ea: { next=0x2f1ee;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x40",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[7]=base;
slot=326;break;}
case 0x2f1ee: { next=0x2f1f0;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=327;break;}
case 0x2f1f0: { next=0x2f1f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\x3a",6))return 0;
uint32_t target=0x1c23au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f1f6u);
next=target;
slot=328;break;}
case 0x2f1f6: { next=0x2f1f8;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=329;break;}
case 0x2f1f8: { next=0x2f1fc;
if(memcmp(g_rom+pc,"\x4c\xdf\x02\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=330;break;}
case 0x2f1fc: { next=0x2f200;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=331;break;}
case 0x2f200: { next=0x2f204;
if(memcmp(g_rom+pc,"\x20\x36\x08\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=332;break;}
case 0x2f204: { next=0x2f206;
if(memcmp(g_rom+pc,"\x66\x14",2))return 0;
next=((g_cpu.SR&4)==0)?0x2f21au:next;
slot=333;break;}
case 0x2f21a: { next=0x2f21c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=334;break;}
case 0x2f21c: { next=0x2f222;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f222u);
next=target;
slot=335;break;}
case 0x2f222: { next=0x2f228;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f228u);
next=target;
slot=336;break;}
case 0x2f228: { next=0x2f22c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=337;break;}
case 0x2f22c: { next=0x2f22e;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=338;break;}
case 0x2f22e: { next=0x2f232;
if(memcmp(g_rom+pc,"\x66\x00\xff\x7e",4))return 0;
next=((g_cpu.SR&4)==0)?0x2f1aeu:next;
slot=339;break;}
case 0x2f232: { next=0x2f23c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x44\xfc\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x244fcu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=340;break;}
case 0x2f23c: { next=0x2f242;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f242u);
next=target;
slot=341;break;}
case 0x2f242: { next=0x2f244;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=342;break;}
case 0x2f244: { next=0x2f246;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=343;break;}
case 0x2f246: { next=0x2f24c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=344;break;}
case 0x2f24c: { next=0x2f24e;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=345;break;}
case 0x2f24e: { next=0x2f252;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2f25eu;
slot=346;break;}
case 0x2f252: { next=0x2f254;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=347;break;}
case 0x2f254: { next=0x2f258;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=348;break;}
case 0x2f258: { next=0x2f25e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=349;break;}
case 0x2f25e: { next=0x2f262;
if(memcmp(g_rom+pc,"\x60\x00\x14\xfa",4))return 0;
next=(1)?0x3075au:next;
slot=350;break;}
case 0x2f262: { next=0x2f264;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=351;break;}
case 0x2f29a: { next=0x2f2a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x66\x86",6))return 0;
uint32_t target=0x26686u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f2a0u);
next=target;
slot=352;break;}
case 0x2f2a0: { next=0x2f2a6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x0d",6))return 0;
uint32_t value=0x20du & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=353;break;}
case 0x2f2a6: { next=0x2f2aa;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=354;break;}
case 0x2f2aa: { next=0x2f2b0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6b\x74",6))return 0;
next=0x26b74u;
slot=355;break;}
case 0x30208: { next=0x3020c;
if(memcmp(g_rom+pc,"\x61\x00\x05\x56",4))return 0;
uint32_t target=0x30760u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3020cu);
next=target;
slot=356;break;}
case 0x3020c: { next=0x3020e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=357;break;}
case 0x3020e: { next=0x30214;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30214u);
next=target;
slot=358;break;}
case 0x30214: { next=0x3021a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x78",6))return 0;
uint32_t target=0x28b78u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3021au);
next=target;
slot=359;break;}
case 0x3021a: { next=0x30220;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x0b",6))return 0;
uint32_t value=0x20bu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=360;break;}
case 0x30220: { next=0x30224;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=361;break;}
case 0x30224: { next=0x3022a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=362;break;}
case 0x3022a: { next=0x30230;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30230u);
next=target;
slot=363;break;}
case 0x30230: { next=0x30232;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=364;break;}
case 0x30232: { next=0x30234;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=365;break;}
case 0x30234: { next=0x3023a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3023au);
next=target;
slot=366;break;}
case 0x3023a: { next=0x3023e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1a",4))return 0;
uint32_t value=0x1au & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=367;break;}
case 0x3023e: { next=0x30244;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30244u);
next=target;
slot=368;break;}
case 0x30244: { next=0x30246;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=369;break;}
case 0x30246: { next=0x30248;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=370;break;}
case 0x30248: { next=0x3024e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3024eu);
next=target;
slot=371;break;}
case 0x3024e: { next=0x30252;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x1a",4))return 0;
uint32_t value=0x1au & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=372;break;}
case 0x30252: { next=0x30254;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=373;break;}
case 0x30254: { next=0x3025a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3025au);
next=target;
slot=374;break;}
case 0x3025a: { next=0x3025c;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=375;break;}
case 0x3025c: { next=0x30262;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x00\x00\x14",6))return 0;
uint32_t b=0x14u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=376;break;}
case 0x30262: { next=0x30264;
if(memcmp(g_rom+pc,"\x62\x0a",2))return 0;
next=((g_cpu.SR&5)==0)?0x3026eu:next;
slot=377;break;}
case 0x30264: { next=0x30266;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=378;break;}
case 0x30266: { next=0x3026c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3026cu);
next=target;
slot=379;break;}
case 0x3026c: { next=0x3026e;
if(memcmp(g_rom+pc,"\x65\x1e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x3028cu:next;
slot=380;break;}
case 0x3026e: { next=0x30274;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30274u);
next=target;
slot=381;break;}
case 0x30274: { next=0x30276;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=382;break;}
case 0x30276: { next=0x30278;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=383;break;}
case 0x30278: { next=0x3027c;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd8",4))return 0;
next=((g_cpu.SR&4)==0)?0x30252u:next;
slot=384;break;}
case 0x3028c: { next=0x30292;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x02",6))return 0;
uint32_t value=0x602u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=385;break;}
case 0x30292: { next=0x30296;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=386;break;}
case 0x30296: { next=0x3029c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x07\x00\x08",6))return 0;
uint32_t value=0x70008u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=387;break;}
case 0x3029c: { next=0x302a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x7e",6))return 0;
uint32_t target=0x2817eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x302a2u);
next=target;
slot=388;break;}
case 0x302a2: { next=0x302a8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=389;break;}
case 0x302a8: { next=0x302ae;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=390;break;}
case 0x302ae: { next=0x302b2;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=391;break;}
case 0x302b2: { next=0x302b6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1a",4))return 0;
uint32_t value=0x1au & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=392;break;}
case 0x302b6: { next=0x302bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x302bcu);
next=target;
slot=393;break;}
case 0x302bc: { next=0x302be;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=394;break;}
case 0x302be: { next=0x302c2;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=395;break;}
case 0x302c2: { next=0x302c8;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=396;break;}
case 0x302c8: { next=0x302ca;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x302d6u:next;
slot=397;break;}
case 0x302d6: { next=0x302dc;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=398;break;}
case 0x302dc: { next=0x302de;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=399;break;}
case 0x302de: { next=0x302e2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x302eeu;
slot=400;break;}
case 0x302e2: { next=0x302e4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=401;break;}
case 0x302e4: { next=0x302e8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=402;break;}
case 0x302e8: { next=0x302ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=403;break;}
case 0x302ee: { next=0x302f4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=404;break;}
case 0x30760: { next=0x30766;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf1\x98",6))return 0;
next=0x1f198u;
slot=405;break;}
case 0x308a0: { next=0x308a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xf6",6))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x308a6u);
next=target;
slot=406;break;}
case 0x308a6: { next=0x308a8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=407;break;}
case 0x308a8: { next=0x308ac;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x308b8u;
slot=408;break;}
case 0x308ac: { next=0x308ae;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=409;break;}
case 0x308ae: { next=0x308b2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=410;break;}
case 0x308b2: { next=0x308b8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=411;break;}
case 0x308b8: { next=0x308ba;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=412;break;}
case 0x308ba: { next=0x308c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x308c0u);
next=target;
slot=413;break;}
case 0x308c0: { next=0x308c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x36",6))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x308c6u);
next=target;
slot=414;break;}
case 0x308c6: { next=0x308c8;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=415;break;}
case 0x308c8: { next=0x308cc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x308d8u;
slot=416;break;}
case 0x308cc: { next=0x308ce;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=417;break;}
case 0x308ce: { next=0x308d2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=418;break;}
case 0x308d2: { next=0x308d8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=419;break;}
case 0x308d8: { next=0x308e2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=420;break;}
case 0x308e2: { next=0x308e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xa8",6))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x308e8u);
next=target;
slot=421;break;}
case 0x308e8: { next=0x308ea;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=422;break;}
case 0x308ea: { next=0x308f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x308f0u);
next=target;
slot=423;break;}
case 0x308f0: { next=0x308f2;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=424;break;}
case 0x308f2: { next=0x308f6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30902u;
slot=425;break;}
case 0x308f6: { next=0x308f8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=426;break;}
case 0x308f8: { next=0x308fc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=427;break;}
case 0x308fc: { next=0x30902;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=428;break;}
case 0x30902: { next=0x30904;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=429;break;}
case 0x30904: { next=0x30906;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=430;break;}
case 0x30906: { next=0x3090c;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=431;break;}
case 0x3090c: { next=0x3090e;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=432;break;}
case 0x3090e: { next=0x30912;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=433;break;}
case 0x30984: { next=0x3098a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xf6",6))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3098au);
next=target;
slot=434;break;}
case 0x3098a: { next=0x3098c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=435;break;}
case 0x3098c: { next=0x30990;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3099cu;
slot=436;break;}
case 0x30990: { next=0x30992;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=437;break;}
case 0x30992: { next=0x30996;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=438;break;}
case 0x30996: { next=0x3099c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=439;break;}
case 0x3099c: { next=0x3099e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=440;break;}
case 0x3099e: { next=0x309a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309a4u);
next=target;
slot=441;break;}
case 0x309a4: { next=0x309aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x36",6))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309aau);
next=target;
slot=442;break;}
case 0x309aa: { next=0x309ac;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=443;break;}
case 0x309ac: { next=0x309b0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x309bcu;
slot=444;break;}
case 0x309b0: { next=0x309b2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=445;break;}
case 0x309b2: { next=0x309b6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=446;break;}
case 0x309b6: { next=0x309bc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=447;break;}
case 0x309bc: { next=0x309c6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=448;break;}
case 0x309c6: { next=0x309cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xa8",6))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309ccu);
next=target;
slot=449;break;}
case 0x309cc: { next=0x309d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309d2u);
next=target;
slot=450;break;}
case 0x309d2: { next=0x309d4;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=451;break;}
case 0x309d4: { next=0x309da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309dau);
next=target;
slot=452;break;}
case 0x309da: { next=0x309e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309e0u);
next=target;
slot=453;break;}
case 0x309e0: { next=0x309e2;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=454;break;}
case 0x309e2: { next=0x309e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309e8u);
next=target;
slot=455;break;}
case 0x309e8: { next=0x309ea;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=456;break;}
case 0x309ea: { next=0x309ec;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=457;break;}
case 0x309ec: { next=0x309f2;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=458;break;}
case 0x309f2: { next=0x309f4;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=459;break;}
case 0x309f4: { next=0x309f8;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=460;break;}
case 0x309f8: { next=0x309fc;
if(memcmp(g_rom+pc,"\x61\x00\x10\xfc",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x309fcu);
next=target;
slot=461;break;}
case 0x309fc: { next=0x309fe;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=462;break;}
case 0x309fe: { next=0x30a02;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30a0eu;
slot=463;break;}
case 0x30a02: { next=0x30a04;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=464;break;}
case 0x30a04: { next=0x30a08;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=465;break;}
case 0x30a08: { next=0x30a0e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=466;break;}
case 0x30a0e: { next=0x30a12;
if(memcmp(g_rom+pc,"\x61\x00\x12\x26",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30a12u);
next=target;
slot=467;break;}
case 0x30a12: { next=0x30a14;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=468;break;}
case 0x30a14: { next=0x30a18;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30a24u;
slot=469;break;}
case 0x30a18: { next=0x30a1a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=470;break;}
case 0x30a1a: { next=0x30a1e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=471;break;}
case 0x30a1e: { next=0x30a24;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=472;break;}
case 0x30a24: { next=0x30a2e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=473;break;}
case 0x30a2e: { next=0x30a32;
if(memcmp(g_rom+pc,"\x61\x00\x10\x78",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30a32u);
next=target;
slot=474;break;}
case 0x30a32: { next=0x30a34;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=475;break;}
case 0x30a34: { next=0x30a3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30a3au);
next=target;
slot=476;break;}
case 0x30a3a: { next=0x30a3c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=477;break;}
case 0x30a3c: { next=0x30a40;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30a4cu;
slot=478;break;}
case 0x30a40: { next=0x30a42;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=479;break;}
case 0x30a42: { next=0x30a46;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=480;break;}
case 0x30a46: { next=0x30a4c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=481;break;}
case 0x30a4c: { next=0x30a4e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=482;break;}
case 0x30a4e: { next=0x30a50;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=483;break;}
case 0x30a50: { next=0x30a56;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=484;break;}
case 0x30a56: { next=0x30a58;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=485;break;}
case 0x30a58: { next=0x30a5c;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=486;break;}
case 0x30a5c: { next=0x30a60;
if(memcmp(g_rom+pc,"\x61\x00\x10\x98",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30a60u);
next=target;
slot=487;break;}
case 0x30a60: { next=0x30a62;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=488;break;}
case 0x30a62: { next=0x30a66;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30a72u;
slot=489;break;}
case 0x30a66: { next=0x30a68;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=490;break;}
case 0x30a68: { next=0x30a6c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=491;break;}
case 0x30a6c: { next=0x30a72;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=492;break;}
case 0x30a72: { next=0x30a74;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=493;break;}
case 0x30a74: { next=0x30a7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30a7au);
next=target;
slot=494;break;}
case 0x30a7a: { next=0x30a7c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=495;break;}
case 0x30a7c: { next=0x30a80;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30a8cu;
slot=496;break;}
case 0x30a80: { next=0x30a82;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=497;break;}
case 0x30a82: { next=0x30a86;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=498;break;}
case 0x30a86: { next=0x30a8c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=499;break;}
case 0x30a8c: { next=0x30a96;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=500;break;}
case 0x30a96: { next=0x30a9a;
if(memcmp(g_rom+pc,"\x61\x00\x10\x10",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30a9au);
next=target;
slot=501;break;}
case 0x30a9a: { next=0x30a9c;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=502;break;}
case 0x30a9c: { next=0x30a9e;
if(memcmp(g_rom+pc,"\x72\x0d",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[1],4);
slot=503;break;}
case 0x30a9e: { next=0x30aa4;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=504;break;}
case 0x30aa4: { next=0x30aa6;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=505;break;}
case 0x30aa6: { next=0x30aaa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30ab6u;
slot=506;break;}
case 0x30aaa: { next=0x30aac;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=507;break;}
case 0x30aac: { next=0x30ab0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=508;break;}
case 0x30ab0: { next=0x30ab6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=509;break;}
case 0x30ab6: { next=0x30abc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=510;break;}
case 0x31d46: { next=0x31d4a;
if(memcmp(g_rom+pc,"\x3b\x49\x00\x40",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=511;break;}
case 0x31d4a: { next=0x31d4c;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=512;break;}
case 0x31d4c: { next=0x31d4e;
if(memcmp(g_rom+pc,"\x20\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[0]=value;
slot=513;break;}
case 0x31d4e: { next=0x31d50;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=514;break;}
case 0x31d50: { next=0x31d54;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=515;break;}
case 0x31d54: { next=0x31d5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31d5au);
next=target;
slot=516;break;}
case 0x31d5a: { next=0x31d5c;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=517;break;}
case 0x31d5c: { next=0x31d60;
if(memcmp(g_rom+pc,"\x2b\x4b\x00\x46",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (70)),(uint32_t)(value));
render_nz(value,4);
slot=518;break;}
case 0x31d60: { next=0x31d62;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=519;break;}
case 0x31d62: { next=0x31d68;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x1e\x8c",6))return 0;
uint32_t value=0x31e8cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=520;break;}
case 0x31d68: { next=0x31d6a;
if(memcmp(g_rom+pc,"\x2a\x1b",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=4;
g_cpu.D[5]=value;
render_nz(value,4);
slot=521;break;}
case 0x31d6a: { next=0x31d6e;
if(memcmp(g_rom+pc,"\x67\x00\x1c\x3c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x339a8u:next;
slot=522;break;}
case 0x31d6e: { next=0x31d74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31d74u);
next=target;
slot=523;break;}
case 0x31d74: { next=0x31d7c;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=524;break;}
case 0x31d7c: { next=0x31d82;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x0c\x00\x48",6))return 0;
uint32_t value=0xcu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=525;break;}
case 0x31d82: { next=0x31d86;
if(memcmp(g_rom+pc,"\x2e\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=526;break;}
case 0x31d86: { next=0x31d8c;
if(memcmp(g_rom+pc,"\x31\x76\x78\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=527;break;}
case 0x31d8c: { next=0x31d8e;
if(memcmp(g_rom+pc,"\x22\x5b",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=4;
g_cpu.A[1]=value;
slot=528;break;}
case 0x31d8e: { next=0x31d90;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=529;break;}
case 0x31d90: { next=0x31d92;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=530;break;}
case 0x31d92: { next=0x31d98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31d98u);
next=target;
slot=531;break;}
case 0x31d98: { next=0x31d9a;
if(memcmp(g_rom+pc,"\x70\xcc",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xcc;
render_nz(g_cpu.D[0],4);
slot=532;break;}
case 0x31d9a: { next=0x31d9c;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=533;break;}
case 0x31d9c: { next=0x31da2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31da2u);
next=target;
slot=534;break;}
case 0x31da2: { next=0x31da8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31da8u);
next=target;
slot=535;break;}
case 0x31da8: { next=0x31dae;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=536;break;}
case 0x31dae: { next=0x31db8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x1d\xd6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31dd6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=537;break;}
case 0x31db8: { next=0x31dbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31dbeu);
next=target;
slot=538;break;}
case 0x31dbe: { next=0x31dc4;
if(memcmp(g_rom+pc,"\x3d\xad\x00\x40\x08\x40",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=539;break;}
case 0x31dc4: { next=0x31dca;
if(memcmp(g_rom+pc,"\x06\x76\x00\x48\x08\x40",6))return 0;
uint32_t b=0x48u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (64)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (64)),(uint16_t)(value));
slot=540;break;}
case 0x31dca: { next=0x31dcc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=541;break;}
case 0x31dcc: { next=0x31dd2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31dd2u);
next=target;
slot=542;break;}
case 0x31dd2: { next=0x31dd6;
if(memcmp(g_rom+pc,"\x60\x00\xff\x94",4))return 0;
next=(1)?0x31d68u:next;
slot=543;break;}
case 0x31dd6: { next=0x31ddc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=544;break;}
case 0x31ddc: { next=0x31de2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31de2u);
next=target;
slot=545;break;}
case 0x31de2: { next=0x31de8;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\xa0\x00",6))return 0;
uint32_t b=0xa000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=546;break;}
case 0x31de8: { next=0x31dea;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=547;break;}
case 0x31dea: { next=0x31dec;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=548;break;}
case 0x31dec: { next=0x31dee;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=549;break;}
case 0x31dee: { next=0x31df0;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=550;break;}
case 0x31df0: { next=0x31df6;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=551;break;}
case 0x31df6: { next=0x31dfa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31e06u;
slot=552;break;}
case 0x31dfa: { next=0x31dfc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=553;break;}
case 0x31dfc: { next=0x31e00;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=554;break;}
case 0x31e00: { next=0x31e06;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x91\xa4",6))return 0;
next=0x291a4u;
slot=555;break;}
case 0x31e06: { next=0x31e0c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=556;break;}
case 0x31e0c: { next=0x31e12;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31e12u);
next=target;
slot=557;break;}
case 0x31e12: { next=0x31e18;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x80\x00",6))return 0;
uint32_t b=0x8000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=558;break;}
case 0x31e18: { next=0x31e1a;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=559;break;}
case 0x31e1a: { next=0x31e1c;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=560;break;}
case 0x31e1c: { next=0x31e22;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=561;break;}
case 0x31e22: { next=0x31e28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31e28u);
next=target;
slot=562;break;}
case 0x31e28: { next=0x31e2e;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x40\x00",6))return 0;
uint32_t b=0x4000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=563;break;}
case 0x31e2e: { next=0x31e30;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=564;break;}
case 0x31e30: { next=0x31e36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31e36u);
next=target;
slot=565;break;}
case 0x31e36: { next=0x31e3c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=566;break;}
case 0x31e3c: { next=0x31e3e;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=567;break;}
case 0x31e3e: { next=0x31e40;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=568;break;}
case 0x31e40: { next=0x31e44;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31e50u;
slot=569;break;}
case 0x31e44: { next=0x31e46;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=570;break;}
case 0x31e46: { next=0x31e4a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=571;break;}
case 0x31e4a: { next=0x31e50;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x34\x0c",6))return 0;
next=0x3340cu;
slot=572;break;}
case 0x31e50: { next=0x31e56;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=573;break;}
case 0x31e56: { next=0x31e5c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=574;break;}
case 0x31e5c: { next=0x31e62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31e62u);
next=target;
slot=575;break;}
case 0x31e62: { next=0x31e64;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=576;break;}
case 0x31e64: { next=0x31e66;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=577;break;}
case 0x31e66: { next=0x31e68;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=578;break;}
case 0x31e68: { next=0x31e6e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=579;break;}
case 0x31e6e: { next=0x31e70;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=580;break;}
case 0x31e70: { next=0x31e74;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31e80u;
slot=581;break;}
case 0x31e74: { next=0x31e76;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=582;break;}
case 0x31e76: { next=0x31e7a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=583;break;}
case 0x31e7a: { next=0x31e80;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x34\x0c",6))return 0;
next=0x3340cu;
slot=584;break;}
case 0x31e80: { next=0x31e86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31e86u);
next=target;
slot=585;break;}
case 0x31e86: { next=0x31e8c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=586;break;}
case 0x32794: { next=0x3279a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x09\x00\x09",6))return 0;
uint32_t value=0x90009u & 0xffffffffu;
g_cpu.A[3]=value;
slot=587;break;}
case 0x3279a: { next=0x3279e;
if(memcmp(g_rom+pc,"\x61\x00\x11\xec",4))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3279eu);
next=target;
slot=588;break;}
case 0x3279e: { next=0x327a0;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=589;break;}
case 0x327a0: { next=0x327a4;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=590;break;}
case 0x327a4: { next=0x327aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x327aau);
next=target;
slot=591;break;}
case 0x327aa: { next=0x327ac;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=592;break;}
case 0x327ac: { next=0x327b2;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x28\x04",6))return 0;
uint32_t value=0x32804u & 0xffffffffu;
g_cpu.A[3]=value;
slot=593;break;}
case 0x327b2: { next=0x327b4;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=594;break;}
case 0x327b4: { next=0x327b6;
if(memcmp(g_rom+pc,"\x6b\x4a",2))return 0;
next=((g_cpu.SR&8)!=0)?0x32800u:next;
slot=595;break;}
case 0x327b6: { next=0x327ba;
if(memcmp(g_rom+pc,"\x61\x00\x01\xa4",4))return 0;
uint32_t target=0x3295cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x327bau);
next=target;
slot=596;break;}
case 0x327ba: { next=0x327be;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=597;break;}
case 0x327be: { next=0x327c0;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=598;break;}
case 0x327c0: { next=0x327c2;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=599;break;}
case 0x327c2: { next=0x327c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x327c8u);
next=target;
slot=600;break;}
case 0x327c8: { next=0x327cc;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=601;break;}
case 0x327cc: { next=0x327ce;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=602;break;}
case 0x327ce: { next=0x327d0;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=603;break;}
case 0x327d0: { next=0x327d2;
if(memcmp(g_rom+pc,"\x32\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=604;break;}
case 0x327d2: { next=0x327d4;
if(memcmp(g_rom+pc,"\x48\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[1]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[1],4);
slot=605;break;}
case 0x327d4: { next=0x327da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x327dau);
next=target;
slot=606;break;}
case 0x327da: { next=0x327e4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x28\xbe\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x328beu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=607;break;}
case 0x327e4: { next=0x327e6;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=608;break;}
case 0x327e6: { next=0x327e8;
if(memcmp(g_rom+pc,"\x67\x0a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x327f2u:next;
slot=609;break;}
case 0x327e8: { next=0x327f2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x28\xaa\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x328aau & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=610;break;}
case 0x327f2: { next=0x327f4;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=611;break;}
case 0x327f4: { next=0x327fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x327fau);
next=target;
slot=612;break;}
case 0x327fa: { next=0x32800;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x27\xb2",6))return 0;
next=0x327b2u;
slot=613;break;}
case 0x32800: { next=0x32804;
if(memcmp(g_rom+pc,"\x60\x00\x11\xa6",4))return 0;
next=(1)?0x339a8u:next;
slot=614;break;}
case 0x328aa: { next=0x328b0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=615;break;}
case 0x328b0: { next=0x328b6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=616;break;}
case 0x328b6: { next=0x328bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x328bcu);
next=target;
slot=617;break;}
case 0x328bc: { next=0x328be;
if(memcmp(g_rom+pc,"\x60\x14",2))return 0;
next=(1)?0x328d2u:next;
slot=618;break;}
case 0x328be: { next=0x328c4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=619;break;}
case 0x328c4: { next=0x328ca;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=620;break;}
case 0x328ca: { next=0x328d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x328d0u);
next=target;
slot=621;break;}
case 0x328d0: { next=0x328d2;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=622;break;}
case 0x328d2: { next=0x328d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x328d8u);
next=target;
slot=623;break;}
case 0x328d8: { next=0x328da;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=624;break;}
case 0x328da: { next=0x328de;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=625;break;}
case 0x328de: { next=0x328e4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=626;break;}
case 0x328e4: { next=0x328ea;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x20\x00",6))return 0;
uint32_t value=0x2000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=627;break;}
case 0x328ea: { next=0x328f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x328f0u);
next=target;
slot=628;break;}
case 0x328f0: { next=0x328f2;
if(memcmp(g_rom+pc,"\x26\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=629;break;}
case 0x328f2: { next=0x328f8;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=630;break;}
case 0x328f8: { next=0x328fc;
if(memcmp(g_rom+pc,"\x04\x40\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=631;break;}
case 0x328fc: { next=0x32900;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x40",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=632;break;}
case 0x32900: { next=0x32902;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=633;break;}
case 0x32902: { next=0x32908;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32908u);
next=target;
slot=634;break;}
case 0x32908: { next=0x3290c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32918u;
slot=635;break;}
case 0x3290c: { next=0x3290e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=636;break;}
case 0x3290e: { next=0x32912;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=637;break;}
case 0x32912: { next=0x32918;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x32\x42",6))return 0;
next=0x33242u;
slot=638;break;}
case 0x32918: { next=0x3291e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\xaa",6))return 0;
uint32_t target=0x28aaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3291eu);
next=target;
slot=639;break;}
case 0x3291e: { next=0x32924;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=640;break;}
case 0x32924: { next=0x32928;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32934u;
slot=641;break;}
case 0x32928: { next=0x3292a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=642;break;}
case 0x3292a: { next=0x3292e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=643;break;}
case 0x3292e: { next=0x32934;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x32\x3e",6))return 0;
next=0x3323eu;
slot=644;break;}
case 0x32934: { next=0x3293a;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\x02\xfa",6))return 0;
uint32_t value=m68k_read32(0xff02fau);
g_cpu.D[0]=value;
render_nz(value,4);
slot=645;break;}
case 0x3293a: { next=0x3293c;
if(memcmp(g_rom+pc,"\x6b\x16",2))return 0;
next=((g_cpu.SR&8)!=0)?0x32952u:next;
slot=646;break;}
case 0x3293c: { next=0x32942;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=647;break;}
case 0x32942: { next=0x32946;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32952u;
slot=648;break;}
case 0x32946: { next=0x32948;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=649;break;}
case 0x32948: { next=0x3294c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=650;break;}
case 0x3294c: { next=0x32952;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x32\x3e",6))return 0;
next=0x3323eu;
slot=651;break;}
case 0x32952: { next=0x32958;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32958u);
next=target;
slot=652;break;}
case 0x32958: { next=0x3295c;
if(memcmp(g_rom+pc,"\x60\x00\x10\x4e",4))return 0;
next=(1)?0x339a8u:next;
slot=653;break;}
case 0x3295c: { next=0x3295e;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=654;break;}
case 0x3295e: { next=0x32960;
if(memcmp(g_rom+pc,"\xe5\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=655;break;}
case 0x32960: { next=0x32966;
if(memcmp(g_rom+pc,"\x06\x80\x00\x03\x28\x86",6))return 0;
uint32_t b=0x32886u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=656;break;}
case 0x32966: { next=0x3296a;
if(memcmp(g_rom+pc,"\x22\x76\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.A[1]=value;
slot=657;break;}
case 0x3296a: { next=0x3296c;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=658;break;}
case 0x3296c: { next=0x32972;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32972u);
next=target;
slot=659;break;}
case 0x32972: { next=0x3297a;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=660;break;}
case 0x3297a: { next=0x32980;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x10\x00\x48",6))return 0;
uint32_t value=0x10u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=661;break;}
case 0x32980: { next=0x32986;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=662;break;}
case 0x32986: { next=0x32988;
if(memcmp(g_rom+pc,"\x70\x52",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x52;
render_nz(g_cpu.D[0],4);
slot=663;break;}
case 0x32988: { next=0x3298c;
if(memcmp(g_rom+pc,"\x21\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=664;break;}
case 0x3298c: { next=0x32992;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x95\x9a",6))return 0;
next=0x2959au;
slot=665;break;}
case 0x3323e: { next=0x33242;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=666;break;}
case 0x33a88: { next=0x33a8a;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=667;break;}
case 0x33a8a: { next=0x33a8e;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=668;break;}
case 0x33a8e: { next=0x33a94;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33a94u);
next=target;
slot=669;break;}
case 0x33a94: { next=0x33a9a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=670;break;}
case 0x33a9a: { next=0x33aa4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xae\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339aeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=671;break;}
case 0x33aa4: { next=0x33aaa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33aaau);
next=target;
slot=672;break;}
case 0x33aaa: { next=0x33aac;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=673;break;}
case 0x33aac: { next=0x33ab2;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x23\x4a",6))return 0;
uint32_t value=0x3234au & 0xffffffffu;
g_cpu.A[3]=value;
slot=674;break;}
case 0x33ab2: { next=0x33ab6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33ac2u;
slot=675;break;}
case 0x33ab6: { next=0x33ab8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=676;break;}
case 0x33ab8: { next=0x33abc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=677;break;}
case 0x33abc: { next=0x33ac2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=678;break;}
case 0x33ac2: { next=0x33ac6;
if(memcmp(g_rom+pc,"\x60\x00\xfe\xe4",4))return 0;
next=(1)?0x339a8u:next;
slot=679;break;}
case 0x33bbe: { next=0x33bc4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x30\xff\xf0",6))return 0;
uint32_t value=0x30fff0u & 0xffffffffu;
g_cpu.A[2]=value;
slot=680;break;}
case 0x33bc4: { next=0x33bca;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=681;break;}
case 0x33bca: { next=0x33bd4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=682;break;}
case 0x33bd4: { next=0x33bda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33bdau);
next=target;
slot=683;break;}
case 0x33bda: { next=0x33be0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x30\x00\x00",6))return 0;
uint32_t value=0x300000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=684;break;}
case 0x33be0: { next=0x33be6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=685;break;}
case 0x33be6: { next=0x33bf0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=686;break;}
case 0x33bf0: { next=0x33bf6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33bf6u);
next=target;
slot=687;break;}
case 0x33bf6: { next=0x33bfc;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x30\x00\x10",6))return 0;
uint32_t value=0x300010u & 0xffffffffu;
g_cpu.A[2]=value;
slot=688;break;}
case 0x33bfc: { next=0x33c02;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=689;break;}
case 0x33c02: { next=0x33c0c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=690;break;}
case 0x33c0c: { next=0x33c12;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c12u);
next=target;
slot=691;break;}
case 0x33c12: { next=0x33c18;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=692;break;}
case 0x33c18: { next=0x33c1a;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=693;break;}
case 0x33c1a: { next=0x33c20;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c20u);
next=target;
slot=694;break;}
case 0x33c20: { next=0x33c22;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=695;break;}
case 0x33c22: { next=0x33c26;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=696;break;}
case 0x33c26: { next=0x33c2c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c2cu);
next=target;
slot=697;break;}
case 0x33c2c: { next=0x33c2e;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=698;break;}
case 0x33c2e: { next=0x33c34;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x23\x8a",6))return 0;
uint32_t value=0x3238au & 0xffffffffu;
g_cpu.A[3]=value;
slot=699;break;}
case 0x33c34: { next=0x33c38;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33c44u;
slot=700;break;}
case 0x33c38: { next=0x33c3a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=701;break;}
case 0x33c3a: { next=0x33c3e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=702;break;}
case 0x33c3e: { next=0x33c44;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=703;break;}
case 0x33c44: { next=0x33c48;
if(memcmp(g_rom+pc,"\x60\x00\xfd\x62",4))return 0;
next=(1)?0x339a8u:next;
slot=704;break;}
case 0x33c48: { next=0x33c4a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=705;break;}
case 0x33c4a: { next=0x33c50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c50u);
next=target;
slot=706;break;}
case 0x33c50: { next=0x33c52;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=707;break;}
case 0x33c52: { next=0x33c58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c58u);
next=target;
slot=708;break;}
case 0x33c58: { next=0x33c5e;
if(memcmp(g_rom+pc,"\x24\x7c\xff\xd8\xff\xe0",6))return 0;
uint32_t value=0xffd8ffe0u & 0xffffffffu;
g_cpu.A[2]=value;
slot=709;break;}
case 0x33c5e: { next=0x33c64;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=710;break;}
case 0x33c64: { next=0x33c6e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=711;break;}
case 0x33c6e: { next=0x33c74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c74u);
next=target;
slot=712;break;}
case 0x33c74: { next=0x33c7a;
if(memcmp(g_rom+pc,"\x24\x7c\xff\xd8\x00\x00",6))return 0;
uint32_t value=0xffd80000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=713;break;}
case 0x33c7a: { next=0x33c80;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=714;break;}
case 0x33c80: { next=0x33c8a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=715;break;}
case 0x33c8a: { next=0x33c90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33c90u);
next=target;
slot=716;break;}
case 0x33c90: { next=0x33c96;
if(memcmp(g_rom+pc,"\x24\x7c\xff\xd8\x00\x20",6))return 0;
uint32_t value=0xffd80020u & 0xffffffffu;
g_cpu.A[2]=value;
slot=717;break;}
case 0x33c96: { next=0x33c9c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=718;break;}
case 0x33c9c: { next=0x33ca6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=719;break;}
case 0x33ca6: { next=0x33cac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33cacu);
next=target;
slot=720;break;}
case 0x33cac: { next=0x33cb2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=721;break;}
case 0x34164: { next=0x34166;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=722;break;}
case 0x34166: { next=0x34168;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=723;break;}
case 0x34168: { next=0x3416e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3416eu);
next=target;
slot=724;break;}
case 0x3416e: { next=0x34170;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=725;break;}
case 0x34170: { next=0x34176;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34176u);
next=target;
slot=726;break;}
case 0x34176: { next=0x3417c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x10",6))return 0;
uint32_t value=0xa0010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=727;break;}
case 0x3417c: { next=0x34182;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34182u);
next=target;
slot=728;break;}
case 0x34182: { next=0x34184;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=729;break;}
case 0x34184: { next=0x34186;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=730;break;}
case 0x34186: { next=0x3418c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x34\x6e",6))return 0;
uint32_t value=0x3346eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=731;break;}
case 0x3418c: { next=0x3418e;
if(memcmp(g_rom+pc,"\x7e\x06",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[7],4);
slot=732;break;}
case 0x3418e: { next=0x34194;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x41\xbe",6))return 0;
uint32_t target=0x341beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34194u);
next=target;
slot=733;break;}
case 0x34194: { next=0x34196;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=734;break;}
case 0x34196: { next=0x34198;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=735;break;}
case 0x34198: { next=0x3419e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x34\x8e",6))return 0;
uint32_t value=0x3348eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=736;break;}
case 0x3419e: { next=0x341a0;
if(memcmp(g_rom+pc,"\x7e\x06",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[7],4);
slot=737;break;}
case 0x341a0: { next=0x341a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x41\xbe",6))return 0;
uint32_t target=0x341beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x341a6u);
next=target;
slot=738;break;}
case 0x341a6: { next=0x341a8;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=739;break;}
case 0x341a8: { next=0x341aa;
if(memcmp(g_rom+pc,"\x7c\x02",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[6],4);
slot=740;break;}
case 0x341aa: { next=0x341b0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x34\xae",6))return 0;
uint32_t value=0x334aeu & 0xffffffffu;
g_cpu.A[3]=value;
slot=741;break;}
case 0x341b0: { next=0x341b2;
if(memcmp(g_rom+pc,"\x7e\x18",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[7],4);
slot=742;break;}
case 0x341b2: { next=0x341b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x41\xbe",6))return 0;
uint32_t target=0x341beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x341b8u);
next=target;
slot=743;break;}
case 0x341b8: { next=0x341be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=744;break;}
case 0x341be: { next=0x341c2;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=745;break;}
case 0x341c2: { next=0x341c4;
if(memcmp(g_rom+pc,"\x2a\x13",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=746;break;}
case 0x341c4: { next=0x341c6;
if(memcmp(g_rom+pc,"\x2f\x07",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=747;break;}
case 0x341c6: { next=0x341cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x341ccu);
next=target;
slot=748;break;}
case 0x341cc: { next=0x341ce;
if(memcmp(g_rom+pc,"\x2e\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=749;break;}
case 0x341ce: { next=0x341d4;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=750;break;}
case 0x341d4: { next=0x341da;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=751;break;}
case 0x341da: { next=0x341e2;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=752;break;}
case 0x341e2: { next=0x341e8;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xc0\x00\x22",6))return 0;
uint32_t value=0xc0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=753;break;}
case 0x341e8: { next=0x341ec;
if(memcmp(g_rom+pc,"\x11\x47\x00\x48",4))return 0;
uint32_t value=g_cpu.D[7] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=754;break;}
case 0x341ec: { next=0x341f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x341f2u);
next=target;
slot=755;break;}
case 0x341f2: { next=0x341f8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=756;break;}
case 0x341f8: { next=0x34202;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x42\x1c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x3421cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=757;break;}
case 0x34202: { next=0x34208;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34208u);
next=target;
slot=758;break;}
case 0x34208: { next=0x3420c;
if(memcmp(g_rom+pc,"\x3d\x86\x08\x46",4))return 0;
uint32_t value=g_cpu.D[6] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=759;break;}
case 0x3420c: { next=0x34210;
if(memcmp(g_rom+pc,"\x2d\x8b\x08\x0c",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=760;break;}
case 0x34210: { next=0x34214;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=761;break;}
case 0x34214: { next=0x34216;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=762;break;}
case 0x34216: { next=0x3421a;
if(memcmp(g_rom+pc,"\x66\x00\xff\xa6",4))return 0;
next=((g_cpu.SR&4)==0)?0x341beu:next;
slot=763;break;}
case 0x3421a: { next=0x3421c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=764;break;}
case 0x3421c: { next=0x3421e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=765;break;}
case 0x3421e: { next=0x34224;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34224u);
next=target;
slot=766;break;}
case 0x34224: { next=0x3422a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3422au);
next=target;
slot=767;break;}
case 0x3422a: { next=0x34230;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=768;break;}
case 0x34230: { next=0x34234;
if(memcmp(g_rom+pc,"\x04\x40\x00\x54",4))return 0;
uint32_t b=0x54u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=769;break;}
case 0x34234: { next=0x34238;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x40",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=770;break;}
case 0x34238: { next=0x3423e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=771;break;}
case 0x3423e: { next=0x34244;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x98",6))return 0;
uint32_t target=0x28998u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34244u);
next=target;
slot=772;break;}
case 0x34244: { next=0x34248;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=773;break;}
case 0x34248: { next=0x3424e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=774;break;}
case 0x3424e: { next=0x34254;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[2]=value;
slot=775;break;}
case 0x34254: { next=0x34258;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x34264u;
slot=776;break;}
case 0x34258: { next=0x3425a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=777;break;}
case 0x3425a: { next=0x3425e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=778;break;}
case 0x3425e: { next=0x34264;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x32\x42",6))return 0;
next=0x33242u;
slot=779;break;}
case 0x34264: { next=0x34268;
if(memcmp(g_rom+pc,"\x60\x00\xef\xc2",4))return 0;
next=(1)?0x33228u:next;
slot=780;break;}
case 0x37bb0: { next=0x37bb2;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=781;break;}
case 0x37bb2: { next=0x37bb6;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=782;break;}
case 0x37bb6: { next=0x37bba;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=783;break;}
case 0x37bba: { next=0x37bbc;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x37bbeu:next;
slot=784;break;}
case 0x37bbe: { next=0x37bc4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=785;break;}
case 0x3c936: { next=0x3c93a;
if(memcmp(g_rom+pc,"\x10\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=786;break;}
case 0x3c93a: { next=0x3c940;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4a\xec",6))return 0;
uint32_t target=0x14aecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3c940u);
next=target;
slot=787;break;}
case 0x3c940: { next=0x3c946;
if(memcmp(g_rom+pc,"\x11\x7c\x00\xff\x00\x47",6))return 0;
uint32_t value=0xffu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (71)),(uint8_t)(value));
render_nz(value,1);
slot=788;break;}
case 0x3c946: { next=0x3c948;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=789;break;}
case 0x40760: { next=0x40762;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=790;break;}
case 0x40762: { next=0x40768;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x40768u);
next=target;
slot=791;break;}
case 0x40768: { next=0x4076a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=792;break;}
case 0x407a2: { next=0x407a4;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=793;break;}
case 0x407a4: { next=0x407a8;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=794;break;}
case 0x407a8: { next=0x407ac;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=795;break;}
case 0x407ac: { next=0x407ae;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x407b0u:next;
slot=796;break;}
case 0x407b0: { next=0x407b6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=797;break;}
case 0x42e82: { next=0x42e84;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=798;break;}
case 0x42e84: { next=0x42e8a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=799;break;}
case 0x4447e: { next=0x44480;
if(memcmp(g_rom+pc,"\x70\x48",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x48;
render_nz(g_cpu.D[0],4);
slot=800;break;}
case 0x44480: { next=0x44482;
if(memcmp(g_rom+pc,"\x72\x20",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[1],4);
slot=801;break;}
case 0x44482: { next=0x44486;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=802;break;}
case 0x44486: { next=0x4448c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc3\x50",6))return 0;
next=0x1c350u;
slot=803;break;}
case 0x49fa0: { next=0x49fa4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x49fb0u;
slot=804;break;}
case 0x49fa4: { next=0x49fa6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=805;break;}
case 0x49fa6: { next=0x49faa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=806;break;}
case 0x49faa: { next=0x49fb0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=807;break;}
case 0x49fb0: { next=0x49fb6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x9a\xfc",6))return 0;
uint32_t target=0x29afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49fb6u);
next=target;
slot=808;break;}
case 0x49fb6: { next=0x49fbc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xeb\xde",6))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49fbcu);
next=target;
slot=809;break;}
case 0x49fbc: { next=0x49fc2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[1]=value;
slot=810;break;}
case 0x49fc2: { next=0x49fc6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x49fd2u;
slot=811;break;}
case 0x49fc6: { next=0x49fc8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=812;break;}
case 0x49fc8: { next=0x49fcc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=813;break;}
case 0x49fcc: { next=0x49fd2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=814;break;}
case 0x49fd2: { next=0x49fd4;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=815;break;}
case 0x49fd4: { next=0x49fda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49fdau);
next=target;
slot=816;break;}
case 0x49fda: { next=0x49fe4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa0\x80\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a080u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=817;break;}
case 0x49fe4: { next=0x49fea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49feau);
next=target;
slot=818;break;}
case 0x49fea: { next=0x49ff0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x87",6))return 0;
uint32_t value=0x87u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=819;break;}
case 0x49ff0: { next=0x49ff6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49ff6u);
next=target;
slot=820;break;}
case 0x49ff6: { next=0x49ff8;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=821;break;}
case 0x49ff8: { next=0x49ffe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49ffeu);
next=target;
slot=822;break;}
case 0x49ffe: { next=0x4a004;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x18",6))return 0;
uint32_t value=0x40018u & 0xffffffffu;
g_cpu.A[1]=value;
slot=823;break;}
case 0x4a004: { next=0x4a008;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a014u;
slot=824;break;}
case 0x4a008: { next=0x4a00a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=825;break;}
case 0x4a00a: { next=0x4a00e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=826;break;}
case 0x4a00e: { next=0x4a014;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=827;break;}
case 0x4a014: { next=0x4a018;
if(memcmp(g_rom+pc,"\x26\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[3]=value;
slot=828;break;}
case 0x4a018: { next=0x4a01e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=829;break;}
case 0x4a01e: { next=0x4a028;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa0\x46\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a046u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=830;break;}
case 0x4a028: { next=0x4a02e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a02eu);
next=target;
slot=831;break;}
case 0x4a02e: { next=0x4a034;
if(memcmp(g_rom+pc,"\x3d\xad\x00\x40\x08\x40",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=832;break;}
case 0x4a034: { next=0x4a036;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=833;break;}
case 0x4a036: { next=0x4a03c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a03cu);
next=target;
slot=834;break;}
case 0x4a03c: { next=0x4a042;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a042u);
next=target;
slot=835;break;}
case 0x4a042: { next=0x4a046;
if(memcmp(g_rom+pc,"\x60\x00\x4c\xba",4))return 0;
next=(1)?0x4ecfeu:next;
slot=836;break;}
case 0x4a046: { next=0x4a04a;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=837;break;}
case 0x4a04a: { next=0x4a04e;
if(memcmp(g_rom+pc,"\x32\x6d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=838;break;}
case 0x4a04e: { next=0x4a050;
if(memcmp(g_rom+pc,"\x70\x33",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x33;
render_nz(g_cpu.D[0],4);
slot=839;break;}
case 0x4a050: { next=0x4a056;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a056u);
next=target;
slot=840;break;}
case 0x4a056: { next=0x4a058;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=841;break;}
case 0x4a058: { next=0x4a05e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a05eu);
next=target;
slot=842;break;}
case 0x4a05e: { next=0x4a064;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a064u);
next=target;
slot=843;break;}
case 0x4a064: { next=0x4a066;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=844;break;}
case 0x4a066: { next=0x4a06c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a06cu);
next=target;
slot=845;break;}
case 0x4a06c: { next=0x4a072;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a072u);
next=target;
slot=846;break;}
case 0x4a072: { next=0x4a074;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=847;break;}
case 0x4a074: { next=0x4a076;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=848;break;}
case 0x4a076: { next=0x4a07a;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd2",4))return 0;
next=((g_cpu.SR&4)==0)?0x4a04au:next;
slot=849;break;}
case 0x4a07a: { next=0x4a080;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=850;break;}
case 0x4a080: { next=0x4a086;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xeb\xde",6))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a086u);
next=target;
slot=851;break;}
case 0x4a086: { next=0x4a08c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a08cu);
next=target;
slot=852;break;}
case 0x4a08c: { next=0x4a092;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x02",6))return 0;
uint32_t value=0x20002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=853;break;}
case 0x4a092: { next=0x4a094;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=854;break;}
case 0x4a094: { next=0x4a096;
if(memcmp(g_rom+pc,"\x74\x08",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[2],4);
slot=855;break;}
case 0x4a096: { next=0x4a09a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a0a6u;
slot=856;break;}
case 0x4a09a: { next=0x4a09c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=857;break;}
case 0x4a09c: { next=0x4a0a0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=858;break;}
case 0x4a0a0: { next=0x4a0a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=859;break;}
case 0x4a0a6: { next=0x4a0ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a0acu);
next=target;
slot=860;break;}
case 0x4a0ac: { next=0x4a0ae;
if(memcmp(g_rom+pc,"\x70\xca",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xca;
render_nz(g_cpu.D[0],4);
slot=861;break;}
case 0x4a0ae: { next=0x4a0b0;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=862;break;}
case 0x4a0b0: { next=0x4a0b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a0b6u);
next=target;
slot=863;break;}
case 0x4a0b6: { next=0x4a0bc;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x04\xa0\xf6",6))return 0;
g_cpu.A[1]=0x4a0f6u;
slot=864;break;}
case 0x4a0bc: { next=0x4a0c0;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=865;break;}
case 0x4a0c0: { next=0x4a0c6;
if(memcmp(g_rom+pc,"\x11\x71\x00\x00\x00\x46",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=866;break;}
case 0x4a0c6: { next=0x4a0cc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x17",6))return 0;
uint32_t value=0x17u & 0xffffffffu;
g_cpu.A[1]=value;
slot=867;break;}
case 0x4a0cc: { next=0x4a0d2;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x11\x00\x3e",6))return 0;
uint32_t value=0x11u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=868;break;}
case 0x4a0d2: { next=0x4a0d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a0d8u);
next=target;
slot=869;break;}
case 0x4a0d8: { next=0x4a0da;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=870;break;}
case 0x4a0da: { next=0x4a0de;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a0eau;
slot=871;break;}
case 0x4a0de: { next=0x4a0e0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=872;break;}
case 0x4a0e0: { next=0x4a0e4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=873;break;}
case 0x4a0e4: { next=0x4a0ea;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=874;break;}
case 0x4a0ea: { next=0x4a0f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a0f0u);
next=target;
slot=875;break;}
case 0x4a0f0: { next=0x4a0f6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=876;break;}
case 0x4a110: { next=0x4a114;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a120u;
slot=877;break;}
case 0x4a114: { next=0x4a116;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=878;break;}
case 0x4a116: { next=0x4a11a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=879;break;}
case 0x4a11a: { next=0x4a120;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=880;break;}
case 0x4a120: { next=0x4a126;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xeb\xde",6))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a126u);
next=target;
slot=881;break;}
case 0x4a126: { next=0x4a12c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[1]=value;
slot=882;break;}
case 0x4a12c: { next=0x4a130;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a13cu;
slot=883;break;}
case 0x4a130: { next=0x4a132;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=884;break;}
case 0x4a132: { next=0x4a136;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=885;break;}
case 0x4a136: { next=0x4a13c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=886;break;}
case 0x4a13c: { next=0x4a13e;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=887;break;}
case 0x4a13e: { next=0x4a144;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a144u);
next=target;
slot=888;break;}
case 0x4a144: { next=0x4a14a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x4b\x00",6))return 0;
uint32_t value=0x14b00u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=889;break;}
case 0x4a14a: { next=0x4a150;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a150u);
next=target;
slot=890;break;}
case 0x4a150: { next=0x4a152;
if(memcmp(g_rom+pc,"\x2f\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=891;break;}
case 0x4a152: { next=0x4a158;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x07\x00\x25",6))return 0;
uint32_t value=0x70025u & 0xffffffffu;
g_cpu.A[1]=value;
slot=892;break;}
case 0x4a158: { next=0x4a15c;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=893;break;}
case 0x4a15c: { next=0x4a160;
if(memcmp(g_rom+pc,"\x30\x36\x08\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=894;break;}
case 0x4a160: { next=0x4a164;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x07",4))return 0;
uint32_t b=0x7u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=895;break;}
case 0x4a164: { next=0x4a168;
if(memcmp(g_rom+pc,"\x67\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)!=0)?0x4a17eu:next;
slot=896;break;}
case 0x4a168: { next=0x4a16c;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x08",4))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=897;break;}
case 0x4a16c: { next=0x4a170;
if(memcmp(g_rom+pc,"\x67\x00\x00\x10",4))return 0;
next=((g_cpu.SR&4)!=0)?0x4a17eu:next;
slot=898;break;}
case 0x4a170: { next=0x4a174;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0e",4))return 0;
uint32_t b=0xeu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=899;break;}
case 0x4a174: { next=0x4a178;
if(memcmp(g_rom+pc,"\x67\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)!=0)?0x4a17eu:next;
slot=900;break;}
case 0x4a178: { next=0x4a17e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x25",6))return 0;
uint32_t value=0x25u & 0xffffffffu;
g_cpu.A[1]=value;
slot=901;break;}
case 0x4a17e: { next=0x4a184;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\xb6",6))return 0;
uint32_t target=0x1bfb6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a184u);
next=target;
slot=902;break;}
case 0x4a184: { next=0x4a186;
if(memcmp(g_rom+pc,"\x22\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[1]=value;
slot=903;break;}
case 0x4a186: { next=0x4a190;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x97\x4e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2974eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=904;break;}
case 0x4a190: { next=0x4a196;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a196u);
next=target;
slot=905;break;}
case 0x4a196: { next=0x4a198;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=906;break;}
case 0x4a198: { next=0x4a19e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a19eu);
next=target;
slot=907;break;}
case 0x4a19e: { next=0x4a1a0;
if(memcmp(g_rom+pc,"\x2f\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=908;break;}
case 0x4a1a0: { next=0x4a1a6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x07",6))return 0;
uint32_t value=0x7u & 0xffffffffu;
g_cpu.A[1]=value;
slot=909;break;}
case 0x4a1a6: { next=0x4a1ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a1acu);
next=target;
slot=910;break;}
case 0x4a1ac: { next=0x4a1b6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc3\xaa\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c3aau & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=911;break;}
case 0x4a1b6: { next=0x4a1bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a1bcu);
next=target;
slot=912;break;}
case 0x4a1bc: { next=0x4a1c0;
if(memcmp(g_rom+pc,"\x2d\x89\x08\x14",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=913;break;}
case 0x4a1c0: { next=0x4a1c2;
if(memcmp(g_rom+pc,"\x22\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[1]=value;
slot=914;break;}
case 0x4a1c2: { next=0x4a1c4;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=915;break;}
case 0x4a1c4: { next=0x4a1c8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a1d4u;
slot=916;break;}
case 0x4a1c8: { next=0x4a1ca;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=917;break;}
case 0x4a1ca: { next=0x4a1ce;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=918;break;}
case 0x4a1ce: { next=0x4a1d4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=919;break;}
case 0x4a1d4: { next=0x4a1da;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\x20",6))return 0;
uint32_t value=0x120u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=920;break;}
case 0x4a1da: { next=0x4a1e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a1e0u);
next=target;
slot=921;break;}
case 0x4a1e0: { next=0x4a1e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a1e6u);
next=target;
slot=922;break;}
case 0x4a1e6: { next=0x4a1ea;
if(memcmp(g_rom+pc,"\x60\x00\x4b\x16",4))return 0;
next=(1)?0x4ecfeu:next;
slot=923;break;}
case 0x4a3e2: { next=0x4a3e6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a3f2u;
slot=924;break;}
case 0x4a3e6: { next=0x4a3e8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=925;break;}
case 0x4a3e8: { next=0x4a3ec;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=926;break;}
case 0x4a3ec: { next=0x4a3f2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=927;break;}
case 0x4a3f2: { next=0x4a3f8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x9a\xfc",6))return 0;
uint32_t target=0x29afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a3f8u);
next=target;
slot=928;break;}
case 0x4a3f8: { next=0x4a3fe;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x16",6))return 0;
uint32_t value=0x16u & 0xffffffffu;
g_cpu.A[1]=value;
slot=929;break;}
case 0x4a3fe: { next=0x4a404;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a404u);
next=target;
slot=930;break;}
case 0x4a404: { next=0x4a406;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=931;break;}
case 0x4a406: { next=0x4a40c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x24",6))return 0;
uint32_t value=0x20024u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=932;break;}
case 0x4a40c: { next=0x4a410;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a41cu;
slot=933;break;}
case 0x4a410: { next=0x4a412;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=934;break;}
case 0x4a412: { next=0x4a416;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=935;break;}
case 0x4a416: { next=0x4a41c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=936;break;}
case 0x4a41c: { next=0x4a41e;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=937;break;}
case 0x4a41e: { next=0x4a424;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a424u);
next=target;
slot=938;break;}
case 0x4a424: { next=0x4a426;
if(memcmp(g_rom+pc,"\x2f\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=939;break;}
case 0x4a426: { next=0x4a430;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa5\xf2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a5f2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=940;break;}
case 0x4a430: { next=0x4a436;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a436u);
next=target;
slot=941;break;}
case 0x4a436: { next=0x4a438;
if(memcmp(g_rom+pc,"\x24\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[2]=value;
slot=942;break;}
case 0x4a438: { next=0x4a43a;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=943;break;}
case 0x4a43a: { next=0x4a440;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a440u);
next=target;
slot=944;break;}
case 0x4a440: { next=0x4a442;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=945;break;}
case 0x4a442: { next=0x4a446;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a452u;
slot=946;break;}
case 0x4a446: { next=0x4a448;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=947;break;}
case 0x4a448: { next=0x4a44c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=948;break;}
case 0x4a44c: { next=0x4a452;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=949;break;}
case 0x4a452: { next=0x4a458;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=950;break;}
case 0x4a458: { next=0x4a462;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa4\xc2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a4c2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=951;break;}
case 0x4a462: { next=0x4a468;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a468u);
next=target;
slot=952;break;}
case 0x4a468: { next=0x4a46e;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x28\x08\x14",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=953;break;}
case 0x4a46e: { next=0x4a474;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x15",6))return 0;
uint32_t value=0x40015u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=954;break;}
case 0x4a474: { next=0x4a478;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a484u;
slot=955;break;}
case 0x4a478: { next=0x4a47a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=956;break;}
case 0x4a47a: { next=0x4a47e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=957;break;}
case 0x4a47e: { next=0x4a484;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=958;break;}
case 0x4a484: { next=0x4a486;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=959;break;}
case 0x4a486: { next=0x4a48c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a48cu);
next=target;
slot=960;break;}
case 0x4a48c: { next=0x4a492;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x06",6))return 0;
uint32_t value=0x6u & 0xffffffffu;
g_cpu.A[1]=value;
slot=961;break;}
case 0x4a492: { next=0x4a498;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a498u);
next=target;
slot=962;break;}
case 0x4a498: { next=0x4a49e;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x10",6))return 0;
uint32_t value=0x10u & 0xffffffffu;
g_cpu.A[1]+=value;
slot=963;break;}
case 0x4a49e: { next=0x4a4a0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=964;break;}
case 0x4a4a0: { next=0x4a4a4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a4b0u;
slot=965;break;}
case 0x4a4a4: { next=0x4a4a6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=966;break;}
case 0x4a4a6: { next=0x4a4aa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=967;break;}
case 0x4a4aa: { next=0x4a4b0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=968;break;}
case 0x4a4b0: { next=0x4a4b2;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=969;break;}
case 0x4a4b2: { next=0x4a4b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a4b8u);
next=target;
slot=970;break;}
case 0x4a4b8: { next=0x4a4be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a4beu);
next=target;
slot=971;break;}
case 0x4a4be: { next=0x4a4c2;
if(memcmp(g_rom+pc,"\x60\x00\x48\x3e",4))return 0;
next=(1)?0x4ecfeu:next;
slot=972;break;}
case 0x4a4c2: { next=0x4a4c4;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=973;break;}
case 0x4a4c4: { next=0x4a4ca;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x28",6))return 0;
uint32_t value=0x28u & 0xffffffffu;
g_cpu.A[2]=value;
slot=974;break;}
case 0x4a4ca: { next=0x4a4d0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=975;break;}
case 0x4a4d0: { next=0x4a4da;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa5\x1a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a51au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=976;break;}
case 0x4a4da: { next=0x4a4e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a4e0u);
next=target;
slot=977;break;}
case 0x4a4e0: { next=0x4a4e2;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=978;break;}
case 0x4a4e2: { next=0x4a4e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a4e8u);
next=target;
slot=979;break;}
case 0x4a4e8: { next=0x4a4ee;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=980;break;}
case 0x4a4ee: { next=0x4a4f8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa5\x1a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a51au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=981;break;}
case 0x4a4f8: { next=0x4a4fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a4feu);
next=target;
slot=982;break;}
case 0x4a4fe: { next=0x4a500;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=983;break;}
case 0x4a500: { next=0x4a506;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a506u);
next=target;
slot=984;break;}
case 0x4a506: { next=0x4a50c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x92",6))return 0;
uint32_t target=0x28092u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a50cu);
next=target;
slot=985;break;}
case 0x4a50c: { next=0x4a50e;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=986;break;}
case 0x4a50e: { next=0x4a510;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=987;break;}
case 0x4a510: { next=0x4a514;
if(memcmp(g_rom+pc,"\x66\x00\xff\xb8",4))return 0;
next=((g_cpu.SR&4)==0)?0x4a4cau:next;
slot=988;break;}
case 0x4a514: { next=0x4a51a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=989;break;}
case 0x4a51a: { next=0x4a51c;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=990;break;}
case 0x4a51c: { next=0x4a522;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x16",6))return 0;
uint32_t value=0x16u & 0xffffffffu;
g_cpu.A[1]=value;
slot=991;break;}
case 0x4a522: { next=0x4a52c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x04\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=992;break;}
case 0x4a52c: { next=0x4a532;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a532u);
next=target;
slot=993;break;}
case 0x4a532: { next=0x4a534;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=994;break;}
case 0x4a534: { next=0x4a53a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a53au);
next=target;
slot=995;break;}
case 0x4a53a: { next=0x4a542;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=996;break;}
case 0x4a542: { next=0x4a548;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x06\x00\x48",6))return 0;
uint32_t value=0x6u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=997;break;}
case 0x4a548: { next=0x4a54e;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=998;break;}
case 0x4a54e: { next=0x4a550;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=999;break;}
case 0x4a550: { next=0x4a552;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1000;break;}
case 0x4a552: { next=0x4a558;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a558u);
next=target;
slot=1001;break;}
case 0x4a558: { next=0x4a55a;
if(memcmp(g_rom+pc,"\x70\x2a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2a;
render_nz(g_cpu.D[0],4);
slot=1002;break;}
case 0x4a55a: { next=0x4a55c;
if(memcmp(g_rom+pc,"\x72\xfa",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xfa;
render_nz(g_cpu.D[1],4);
slot=1003;break;}
case 0x4a55c: { next=0x4a562;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a562u);
next=target;
slot=1004;break;}
case 0x4a562: { next=0x4a568;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a568u);
next=target;
slot=1005;break;}
case 0x4a568: { next=0x4a56e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a56eu);
next=target;
slot=1006;break;}
case 0x4a56e: { next=0x4a574;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0c\x00\x00",6))return 0;
uint32_t value=0xc0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1007;break;}
case 0x4a574: { next=0x4a57a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a57au);
next=target;
slot=1008;break;}
case 0x4a57a: { next=0x4a580;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1009;break;}
case 0x4a580: { next=0x4a586;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a586u);
next=target;
slot=1010;break;}
case 0x4a586: { next=0x4a58a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1011;break;}
case 0x4a58a: { next=0x4a58c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1012;break;}
case 0x4a58c: { next=0x4a592;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a592u);
next=target;
slot=1013;break;}
case 0x4a592: { next=0x4a596;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (16)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1014;break;}
case 0x4a596: { next=0x4a59a;
if(memcmp(g_rom+pc,"\x32\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1015;break;}
case 0x4a59a: { next=0x4a59c;
if(memcmp(g_rom+pc,"\x90\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1016;break;}
case 0x4a59c: { next=0x4a5a0;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x4a5a2u:next;
slot=1017;break;}
case 0x4a5a0: { next=0x4a5a2;
if(memcmp(g_rom+pc,"\x44\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1018;break;}
case 0x4a5a2: { next=0x4a5a6;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0f",4))return 0;
uint32_t b=0xfu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1019;break;}
case 0x4a5a6: { next=0x4a5aa;
if(memcmp(g_rom+pc,"\x62\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&5)==0)?0x4a58au:next;
slot=1020;break;}
case 0x4a5f2: { next=0x4a5f8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x24",6))return 0;
uint32_t target=0x28b24u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a5f8u);
next=target;
slot=1021;break;}
case 0x4a5f8: { next=0x4a600;
if(memcmp(g_rom+pc,"\x33\xfc\x03\xe8\x00\xff\xf5\x00",8))return 0;
uint32_t value=0x3e8u & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=1022;break;}
case 0x4a600: { next=0x4a608;
if(memcmp(g_rom+pc,"\x33\xfc\x03\xe8\x00\xff\x9f\xc0",8))return 0;
uint32_t value=0x3e8u & 0xffffu;
m68k_write16(0xff9fc0u,(uint16_t)(value));
render_nz(value,2);
slot=1023;break;}
case 0x4a608: { next=0x4a60e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xb1\x32",6))return 0;
uint32_t target=0x4b132u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a60eu);
next=target;
slot=1024;break;}
case 0x4a60e: { next=0x4a614;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x07\x00\x07",6))return 0;
uint32_t value=0x70007u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1025;break;}
case 0x4a614: { next=0x4a616;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1026;break;}
case 0x4a616: { next=0x4a618;
if(memcmp(g_rom+pc,"\x74\x08",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[2],4);
slot=1027;break;}
case 0x4a618: { next=0x4a61c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a628u;
slot=1028;break;}
case 0x4a61c: { next=0x4a61e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1029;break;}
case 0x4a61e: { next=0x4a622;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1030;break;}
case 0x4a622: { next=0x4a628;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=1031;break;}
case 0x4a628: { next=0x4a62e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1032;break;}
case 0x4a62e: { next=0x4a638;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa6\x96\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a696u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1033;break;}
case 0x4a638: { next=0x4a63e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a63eu);
next=target;
slot=1034;break;}
case 0x4a63e: { next=0x4a644;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x10",6))return 0;
uint32_t value=0x60010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1035;break;}
case 0x4a644: { next=0x4a64a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a64au);
next=target;
slot=1036;break;}
case 0x4a64a: { next=0x4a650;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1037;break;}
case 0x4a650: { next=0x4a652;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1038;break;}
case 0x4a652: { next=0x4a654;
if(memcmp(g_rom+pc,"\x74\x03",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[2],4);
slot=1039;break;}
case 0x4a654: { next=0x4a658;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a664u;
slot=1040;break;}
case 0x4a658: { next=0x4a65a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1041;break;}
case 0x4a65a: { next=0x4a65e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1042;break;}
case 0x4a65e: { next=0x4a664;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=1043;break;}
case 0x4a664: { next=0x4a66a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1044;break;}
case 0x4a66a: { next=0x4a670;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a670u);
next=target;
slot=1045;break;}
case 0x4a670: { next=0x4a676;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1046;break;}
case 0x4a676: { next=0x4a678;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1047;break;}
case 0x4a678: { next=0x4a67a;
if(memcmp(g_rom+pc,"\x74\x14",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[2],4);
slot=1048;break;}
case 0x4a67a: { next=0x4a67e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a68au;
slot=1049;break;}
case 0x4a67e: { next=0x4a680;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1050;break;}
case 0x4a680: { next=0x4a684;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1051;break;}
case 0x4a684: { next=0x4a68a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=1052;break;}
case 0x4a68a: { next=0x4a690;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a690u);
next=target;
slot=1053;break;}
case 0x4a690: { next=0x4a696;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=1054;break;}
case 0x4a696: { next=0x4a69c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[2]=value;
slot=1055;break;}
case 0x4a69c: { next=0x4a69e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1056;break;}
case 0x4a69e: { next=0x4a6a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a6a4u);
next=target;
slot=1057;break;}
case 0x4a6a4: { next=0x4a6a6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1058;break;}
case 0x4a6a6: { next=0x4a6ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a6acu);
next=target;
slot=1059;break;}
case 0x4a6ac: { next=0x4a6ae;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=1060;break;}
case 0x4a6ae: { next=0x4a6b0;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1061;break;}
case 0x4a6b0: { next=0x4a6b4;
if(memcmp(g_rom+pc,"\x66\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)==0)?0x4a69cu:next;
slot=1062;break;}
case 0x4a6b4: { next=0x4a6ba;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1063;break;}
case 0x4a722: { next=0x4a726;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a732u;
slot=1064;break;}
case 0x4a726: { next=0x4a728;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1065;break;}
case 0x4a728: { next=0x4a72c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1066;break;}
case 0x4a72c: { next=0x4a732;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1067;break;}
case 0x4a732: { next=0x4a736;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a742u;
slot=1068;break;}
case 0x4a736: { next=0x4a738;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1069;break;}
case 0x4a738: { next=0x4a73c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1070;break;}
case 0x4a73c: { next=0x4a742;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xaa\x00",6))return 0;
next=0x1aa00u;
slot=1071;break;}
case 0x4a742: { next=0x4a744;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1072;break;}
case 0x4a744: { next=0x4a74a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a74au);
next=target;
slot=1073;break;}
case 0x4a74a: { next=0x4a750;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xfe",6))return 0;
uint32_t target=0x280feu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a750u);
next=target;
slot=1074;break;}
case 0x4a750: { next=0x4a756;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x00\x0b",6))return 0;
uint32_t value=0x2000bu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1075;break;}
case 0x4a756: { next=0x4a75a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a766u;
slot=1076;break;}
case 0x4a75a: { next=0x4a75c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1077;break;}
case 0x4a75c: { next=0x4a760;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1078;break;}
case 0x4a760: { next=0x4a766;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=1079;break;}
case 0x4a766: { next=0x4a76c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a76cu);
next=target;
slot=1080;break;}
case 0x4a76c: { next=0x4a770;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1081;break;}
case 0x4a770: { next=0x4a774;
if(memcmp(g_rom+pc,"\x62\x00\x45\x8c",4))return 0;
next=((g_cpu.SR&5)==0)?0x4ecfeu:next;
slot=1082;break;}
case 0x4a774: { next=0x4a77e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa7\xca\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a7cau & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1083;break;}
case 0x4a77e: { next=0x4a784;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a784u);
next=target;
slot=1084;break;}
case 0x4a784: { next=0x4a78a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xeb\xde",6))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a78au);
next=target;
slot=1085;break;}
case 0x4a78a: { next=0x4a78c;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=1086;break;}
case 0x4a78c: { next=0x4a792;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a792u);
next=target;
slot=1087;break;}
case 0x4a792: { next=0x4a794;
if(memcmp(g_rom+pc,"\x70\x27",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x27;
render_nz(g_cpu.D[0],4);
slot=1088;break;}
case 0x4a794: { next=0x4a79a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a79au);
next=target;
slot=1089;break;}
case 0x4a79a: { next=0x4a7a0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x0b",6))return 0;
uint32_t value=0x4000bu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1090;break;}
case 0x4a7a0: { next=0x4a7a4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a7b0u;
slot=1091;break;}
case 0x4a7a4: { next=0x4a7a6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1092;break;}
case 0x4a7a6: { next=0x4a7aa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1093;break;}
case 0x4a7aa: { next=0x4a7b0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=1094;break;}
case 0x4a7b0: { next=0x4a7b2;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1095;break;}
case 0x4a7b2: { next=0x4a7b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7b8u);
next=target;
slot=1096;break;}
case 0x4a7b8: { next=0x4a7ba;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=1097;break;}
case 0x4a7ba: { next=0x4a7c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7c0u);
next=target;
slot=1098;break;}
case 0x4a7c0: { next=0x4a7c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7c6u);
next=target;
slot=1099;break;}
case 0x4a7c6: { next=0x4a7ca;
if(memcmp(g_rom+pc,"\x60\x00\x45\x3c",4))return 0;
next=(1)?0x4ed04u:next;
slot=1100;break;}
case 0x4a7ca: { next=0x4a7cc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1101;break;}
case 0x4a7cc: { next=0x4a7d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7d2u);
next=target;
slot=1102;break;}
case 0x4a7d2: { next=0x4a7d8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1103;break;}
case 0x4a7d8: { next=0x4a7de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7deu);
next=target;
slot=1104;break;}
case 0x4a7de: { next=0x4a7e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7e4u);
next=target;
slot=1105;break;}
case 0x4a7e4: { next=0x4a7ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a7eau);
next=target;
slot=1106;break;}
case 0x4a7ea: { next=0x4a7f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1107;break;}
case 0x4a7f0: { next=0x4a7f6;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf0\x00\x00",6))return 0;
uint32_t value=0xfff00000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1108;break;}
case 0x4a7f6: { next=0x4a7f8;
if(memcmp(g_rom+pc,"\x74\x00",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[2],4);
slot=1109;break;}
case 0x4a7f8: { next=0x4a7fa;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=1110;break;}
case 0x4a7fa: { next=0x4a800;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x04\xa8\x16",6))return 0;
uint32_t value=0x4a816u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=1111;break;}
case 0x4a800: { next=0x4a804;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a810u;
slot=1112;break;}
case 0x4a804: { next=0x4a806;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1113;break;}
case 0x4a806: { next=0x4a80a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1114;break;}
case 0x4a80a: { next=0x4a810;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=1115;break;}
case 0x4a816: { next=0x4a81c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a81cu);
next=target;
slot=1116;break;}
case 0x4a81c: { next=0x4a820;
if(memcmp(g_rom+pc,"\x0c\x40\x01\xa0",4))return 0;
uint32_t b=0x1a0u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1117;break;}
case 0x4a820: { next=0x4a824;
if(memcmp(g_rom+pc,"\x65\x00\x00\xd2",4))return 0;
next=((g_cpu.SR&1)!=0)?0x4a8f4u:next;
slot=1118;break;}
case 0x4a824: { next=0x4a82a;
if(memcmp(g_rom+pc,"\x00\x6d\x00\x20\x00\x42",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[5] + (66)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[5] + (66)),(uint16_t)(value));
render_nz(value,2);
slot=1119;break;}
case 0x4a82a: { next=0x4a830;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a830u);
next=target;
slot=1120;break;}
case 0x4a830: { next=0x4a832;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1121;break;}
case 0x4a832: { next=0x4a834;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1122;break;}
case 0x4a834: { next=0x4a83a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\xee",6))return 0;
uint32_t target=0x28eeeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a83au);
next=target;
slot=1123;break;}
case 0x4a83a: { next=0x4a840;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a840u);
next=target;
slot=1124;break;}
case 0x4a840: { next=0x4a842;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=1125;break;}
case 0x4a842: { next=0x4a848;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a848u);
next=target;
slot=1126;break;}
case 0x4a848: { next=0x4a84e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a84eu);
next=target;
slot=1127;break;}
case 0x4a84e: { next=0x4a854;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a854u);
next=target;
slot=1128;break;}
case 0x4a854: { next=0x4a85a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a85au);
next=target;
slot=1129;break;}
case 0x4a85a: { next=0x4a860;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xa9\x0c",6))return 0;
uint32_t value=0x4a90cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1130;break;}
case 0x4a860: { next=0x4a866;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x28",6))return 0;
uint32_t target=0x29128u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a866u);
next=target;
slot=1131;break;}
case 0x4a866: { next=0x4a868;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=1132;break;}
case 0x4a868: { next=0x4a86e;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xff\xfe\xf0",6))return 0;
uint32_t value=0xfffffef0u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1133;break;}
case 0x4a86e: { next=0x4a874;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a874u);
next=target;
slot=1134;break;}
case 0x4a874: { next=0x4a87a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1135;break;}
case 0x4a87a: { next=0x4a880;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a880u);
next=target;
slot=1136;break;}
case 0x4a880: { next=0x4a886;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a886u);
next=target;
slot=1137;break;}
case 0x4a886: { next=0x4a88c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1138;break;}
case 0x4a88c: { next=0x4a890;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1139;break;}
case 0x4a890: { next=0x4a896;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1140;break;}
case 0x4a896: { next=0x4a89a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1141;break;}
case 0x4a89a: { next=0x4a89c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1142;break;}
case 0x4a89c: { next=0x4a8a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8a2u);
next=target;
slot=1143;break;}
case 0x4a8a2: { next=0x4a8a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8a8u);
next=target;
slot=1144;break;}
case 0x4a8a8: { next=0x4a8ac;
if(memcmp(g_rom+pc,"\x0c\x40\x01\x30",4))return 0;
uint32_t b=0x130u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1145;break;}
case 0x4a8ac: { next=0x4a8b0;
if(memcmp(g_rom+pc,"\x62\x00\xff\xec",4))return 0;
next=((g_cpu.SR&5)==0)?0x4a89au:next;
slot=1146;break;}
case 0x4a8b0: { next=0x4a8b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8b6u);
next=target;
slot=1147;break;}
case 0x4a8b6: { next=0x4a8bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8bcu);
next=target;
slot=1148;break;}
case 0x4a8bc: { next=0x4a8c0;
if(memcmp(g_rom+pc,"\x42\xa8\x00\x04",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1149;break;}
case 0x4a8c0: { next=0x4a8c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xa8\xf6",6))return 0;
uint32_t target=0x4a8f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8c6u);
next=target;
slot=1150;break;}
case 0x4a8c6: { next=0x4a8cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xa8\xf6",6))return 0;
uint32_t target=0x4a8f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8ccu);
next=target;
slot=1151;break;}
case 0x4a8cc: { next=0x4a8d0;
if(memcmp(g_rom+pc,"\x42\xa8\x00\x0c",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1152;break;}
case 0x4a8d0: { next=0x4a8d2;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1153;break;}
case 0x4a8d2: { next=0x4a8d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8d8u);
next=target;
slot=1154;break;}
case 0x4a8d8: { next=0x4a8da;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1155;break;}
case 0x4a8da: { next=0x4a8e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8e0u);
next=target;
slot=1156;break;}
case 0x4a8e0: { next=0x4a8e2;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1157;break;}
case 0x4a8e2: { next=0x4a8e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8e8u);
next=target;
slot=1158;break;}
case 0x4a8e8: { next=0x4a8ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a8eeu);
next=target;
slot=1159;break;}
case 0x4a8ee: { next=0x4a8f4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=1160;break;}
case 0x4a8f4: { next=0x4a8f6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1161;break;}
case 0x4a8f6: { next=0x4a8f8;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=1162;break;}
case 0x4a8f8: { next=0x4a8fc;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1163;break;}
case 0x4a8fc: { next=0x4a8fe;
if(memcmp(g_rom+pc,"\xe2\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=1164;break;}
case 0x4a8fe: { next=0x4a902;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1165;break;}
case 0x4a902: { next=0x4a904;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1166;break;}
case 0x4a904: { next=0x4a90a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a90au);
next=target;
slot=1167;break;}
case 0x4a90a: { next=0x4a90c;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=1168;break;}
case 0x4aa90: { next=0x4aa94;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4aaa0u;
slot=1169;break;}
case 0x4aa94: { next=0x4aa96;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1170;break;}
case 0x4aa96: { next=0x4aa9a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1171;break;}
case 0x4aa9a: { next=0x4aaa0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1172;break;}
case 0x4aaa0: { next=0x4aaa4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4aab0u;
slot=1173;break;}
case 0x4aaa4: { next=0x4aaa6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1174;break;}
case 0x4aaa6: { next=0x4aaaa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1175;break;}
case 0x4aaaa: { next=0x4aab0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xb0\x86",6))return 0;
next=0x4b086u;
slot=1176;break;}
case 0x4aab0: { next=0x4aab4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4aac0u;
slot=1177;break;}
case 0x4aab4: { next=0x4aab6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1178;break;}
case 0x4aab6: { next=0x4aaba;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1179;break;}
case 0x4aaba: { next=0x4aac0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xac\x14",6))return 0;
next=0x4ac14u;
slot=1180;break;}
case 0x4aac0: { next=0x4aac6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1181;break;}
case 0x4aac6: { next=0x4aacc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x74",6))return 0;
uint32_t target=0x4ad74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aaccu);
next=target;
slot=1182;break;}
case 0x4aacc: { next=0x4aad2;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x28\x00\x48",6))return 0;
uint32_t value=0x28u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1183;break;}
case 0x4aad2: { next=0x4aad8;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x00\x00\x18",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1184;break;}
case 0x4aad8: { next=0x4aada;
if(memcmp(g_rom+pc,"\x70\x6e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6e;
render_nz(g_cpu.D[0],4);
slot=1185;break;}
case 0x4aada: { next=0x4aadc;
if(memcmp(g_rom+pc,"\x72\xb2",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb2;
render_nz(g_cpu.D[1],4);
slot=1186;break;}
case 0x4aadc: { next=0x4aae2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aae2u);
next=target;
slot=1187;break;}
case 0x4aae2: { next=0x4aae8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aae8u);
next=target;
slot=1188;break;}
case 0x4aae8: { next=0x4aaec;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x4e",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (78)),(uint32_t)(value));
render_nz(value,4);
slot=1189;break;}
case 0x4aaec: { next=0x4aaee;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1190;break;}
case 0x4aaee: { next=0x4aaf2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4aafeu;
slot=1191;break;}
case 0x4aaf2: { next=0x4aaf4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1192;break;}
case 0x4aaf4: { next=0x4aaf8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1193;break;}
case 0x4aaf8: { next=0x4aafe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=1194;break;}
case 0x4aafe: { next=0x4ab04;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab04u);
next=target;
slot=1195;break;}
case 0x4ab04: { next=0x4ab0e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xab\x82\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4ab82u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1196;break;}
case 0x4ab0e: { next=0x4ab14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab14u);
next=target;
slot=1197;break;}
case 0x4ab14: { next=0x4ab16;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1198;break;}
case 0x4ab16: { next=0x4ab1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab1cu);
next=target;
slot=1199;break;}
case 0x4ab1c: { next=0x4ab1e;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=1200;break;}
case 0x4ab1e: { next=0x4ab24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab24u);
next=target;
slot=1201;break;}
case 0x4ab24: { next=0x4ab28;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1202;break;}
case 0x4ab28: { next=0x4ab2c;
if(memcmp(g_rom+pc,"\x24\x76\x08\x4a",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (74)));
g_cpu.A[2]=value;
slot=1203;break;}
case 0x4ab2c: { next=0x4ab30;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ab3cu;
slot=1204;break;}
case 0x4ab30: { next=0x4ab32;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1205;break;}
case 0x4ab32: { next=0x4ab36;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1206;break;}
case 0x4ab36: { next=0x4ab3c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xac\x36",6))return 0;
next=0x4ac36u;
slot=1207;break;}
case 0x4ab3c: { next=0x4ab3e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1208;break;}
case 0x4ab3e: { next=0x4ab44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab44u);
next=target;
slot=1209;break;}
case 0x4ab44: { next=0x4ab4a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1210;break;}
case 0x4ab4a: { next=0x4ab4e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ab5au;
slot=1211;break;}
case 0x4ab4e: { next=0x4ab50;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1212;break;}
case 0x4ab50: { next=0x4ab54;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1213;break;}
case 0x4ab54: { next=0x4ab5a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xab\xb4",6))return 0;
next=0x4abb4u;
slot=1214;break;}
case 0x4ab5a: { next=0x4ab60;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x10",6))return 0;
uint32_t value=0x10u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1215;break;}
case 0x4ab60: { next=0x4ab64;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ab70u;
slot=1216;break;}
case 0x4ab64: { next=0x4ab66;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1217;break;}
case 0x4ab66: { next=0x4ab6a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1218;break;}
case 0x4ab6a: { next=0x4ab70;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xab\xb4",6))return 0;
next=0x4abb4u;
slot=1219;break;}
case 0x4ab70: { next=0x4ab72;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=1220;break;}
case 0x4ab72: { next=0x4ab78;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab78u);
next=target;
slot=1221;break;}
case 0x4ab78: { next=0x4ab7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab7eu);
next=target;
slot=1222;break;}
case 0x4ab7e: { next=0x4ab82;
if(memcmp(g_rom+pc,"\x60\x00\x41\x84",4))return 0;
next=(1)?0x4ed04u:next;
slot=1223;break;}
case 0x4ab82: { next=0x4ab86;
if(memcmp(g_rom+pc,"\x36\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1224;break;}
case 0x4ab86: { next=0x4ab8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab8cu);
next=target;
slot=1225;break;}
case 0x4ab8c: { next=0x4ab92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ab92u);
next=target;
slot=1226;break;}
case 0x4ab92: { next=0x4ab98;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xff\xff\x38",6))return 0;
uint32_t value=0xffffff38u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1227;break;}
case 0x4ab98: { next=0x4ab9a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1228;break;}
case 0x4ab9a: { next=0x4aba0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aba0u);
next=target;
slot=1229;break;}
case 0x4aba0: { next=0x4aba4;
if(memcmp(g_rom+pc,"\x31\x4b\x00\x14",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1230;break;}
case 0x4aba4: { next=0x4aba6;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1231;break;}
case 0x4aba6: { next=0x4abac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4abacu);
next=target;
slot=1232;break;}
case 0x4abac: { next=0x4abb0;
if(memcmp(g_rom+pc,"\x61\x00\xf2\x60",4))return 0;
uint32_t target=0x49e0eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4abb0u);
next=target;
slot=1233;break;}
case 0x4abb0: { next=0x4abb4;
if(memcmp(g_rom+pc,"\x60\x00\x41\x52",4))return 0;
next=(1)?0x4ed04u:next;
slot=1234;break;}
case 0x4abb4: { next=0x4abb6;
if(memcmp(g_rom+pc,"\x29\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1235;break;}
case 0x4abb6: { next=0x4abbc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x11",6))return 0;
uint32_t value=0x11u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1236;break;}
case 0x4abbc: { next=0x4abbe;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1237;break;}
case 0x4abbe: { next=0x4abc4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\xdc",6))return 0;
uint32_t target=0x4addcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4abc4u);
next=target;
slot=1238;break;}
case 0x4abc4: { next=0x4abc8;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.A[0]=value;
slot=1239;break;}
case 0x4abc8: { next=0x4abcc;
if(memcmp(g_rom+pc,"\x21\x49\x00\x04",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1240;break;}
case 0x4abcc: { next=0x4abd0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4abdcu;
slot=1241;break;}
case 0x4abd0: { next=0x4abd2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1242;break;}
case 0x4abd2: { next=0x4abd6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1243;break;}
case 0x4abd6: { next=0x4abdc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xac\x14",6))return 0;
next=0x4ac14u;
slot=1244;break;}
case 0x4abdc: { next=0x4abde;
if(memcmp(g_rom+pc,"\x22\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[1]=value;
slot=1245;break;}
case 0x4abde: { next=0x4abe0;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1246;break;}
case 0x4abe0: { next=0x4abe6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\xdc",6))return 0;
uint32_t target=0x4addcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4abe6u);
next=target;
slot=1247;break;}
case 0x4abe6: { next=0x4abea;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x4e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (78)));
g_cpu.A[0]=value;
slot=1248;break;}
case 0x4abea: { next=0x4abf0;
if(memcmp(g_rom+pc,"\x31\x68\x00\x04\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (4)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1249;break;}
case 0x4abf0: { next=0x4abf2;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1250;break;}
case 0x4abf2: { next=0x4abf6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ac02u;
slot=1251;break;}
case 0x4abf6: { next=0x4abf8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1252;break;}
case 0x4abf8: { next=0x4abfc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1253;break;}
case 0x4abfc: { next=0x4ac02;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=1254;break;}
case 0x4ac02: { next=0x4ac08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac08u);
next=target;
slot=1255;break;}
case 0x4ac08: { next=0x4ac0a;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1256;break;}
case 0x4ac0a: { next=0x4ac10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac10u);
next=target;
slot=1257;break;}
case 0x4ac10: { next=0x4ac14;
if(memcmp(g_rom+pc,"\x60\x00\x00\x24",4))return 0;
next=(1)?0x4ac36u:next;
slot=1258;break;}
case 0x4ac14: { next=0x4ac18;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.A[0]=value;
slot=1259;break;}
case 0x4ac18: { next=0x4ac1c;
if(memcmp(g_rom+pc,"\x22\x68\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (4)));
g_cpu.A[1]=value;
slot=1260;break;}
case 0x4ac1c: { next=0x4ac1e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1261;break;}
case 0x4ac1e: { next=0x4ac22;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ac2eu;
slot=1262;break;}
case 0x4ac22: { next=0x4ac24;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1263;break;}
case 0x4ac24: { next=0x4ac28;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1264;break;}
case 0x4ac28: { next=0x4ac2e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=1265;break;}
case 0x4ac2e: { next=0x4ac32;
if(memcmp(g_rom+pc,"\x21\x49\x00\x04",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1266;break;}
case 0x4ac32: { next=0x4ac36;
if(memcmp(g_rom+pc,"\x60\x00\x00\x82",4))return 0;
next=(1)?0x4acb6u:next;
slot=1267;break;}
case 0x4ac36: { next=0x4ac38;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=1268;break;}
case 0x4ac38: { next=0x4ac3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac3eu);
next=target;
slot=1269;break;}
case 0x4ac3e: { next=0x4ac44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x04",6))return 0;
uint32_t target=0x4ad04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac44u);
next=target;
slot=1270;break;}
case 0x4ac44: { next=0x4ac4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xac\xe8",6))return 0;
uint32_t target=0x4ace8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac4au);
next=target;
slot=1271;break;}
case 0x4ac4a: { next=0x4ac50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x04",6))return 0;
uint32_t target=0x4ad04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac50u);
next=target;
slot=1272;break;}
case 0x4ac50: { next=0x4ac56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xac\xe8",6))return 0;
uint32_t target=0x4ace8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac56u);
next=target;
slot=1273;break;}
case 0x4ac56: { next=0x4ac5c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x04",6))return 0;
uint32_t target=0x4ad04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac5cu);
next=target;
slot=1274;break;}
case 0x4ac5c: { next=0x4ac62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xac\xe8",6))return 0;
uint32_t target=0x4ace8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac62u);
next=target;
slot=1275;break;}
case 0x4ac62: { next=0x4ac68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x04",6))return 0;
uint32_t target=0x4ad04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac68u);
next=target;
slot=1276;break;}
case 0x4ac68: { next=0x4ac6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xac\xe8",6))return 0;
uint32_t target=0x4ace8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac6eu);
next=target;
slot=1277;break;}
case 0x4ac6e: { next=0x4ac74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x04",6))return 0;
uint32_t target=0x4ad04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac74u);
next=target;
slot=1278;break;}
case 0x4ac74: { next=0x4ac76;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=1279;break;}
case 0x4ac76: { next=0x4ac7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac7cu);
next=target;
slot=1280;break;}
case 0x4ac7c: { next=0x4ac82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xae\x38",6))return 0;
uint32_t target=0x4ae38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac82u);
next=target;
slot=1281;break;}
case 0x4ac82: { next=0x4ac84;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1282;break;}
case 0x4ac84: { next=0x4ac88;
if(memcmp(g_rom+pc,"\x24\x6a\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (4)));
g_cpu.A[2]=value;
slot=1283;break;}
case 0x4ac88: { next=0x4ac8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ac8eu);
next=target;
slot=1284;break;}
case 0x4ac8e: { next=0x4ac92;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x4e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (78)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1285;break;}
case 0x4ac92: { next=0x4ac98;
if(memcmp(g_rom+pc,"\x3d\xb6\x08\x14\x08\x04",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=1286;break;}
case 0x4ac98: { next=0x4ac9e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x50\x00",6))return 0;
uint32_t value=0x5000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1287;break;}
case 0x4ac9e: { next=0x4aca2;
if(memcmp(g_rom+pc,"\x3d\x81\x08\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1288;break;}
case 0x4aca2: { next=0x4aca8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x07",6))return 0;
uint32_t value=0x7u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1289;break;}
case 0x4aca8: { next=0x4acae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xac\xc6",6))return 0;
uint32_t target=0x4acc6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4acaeu);
next=target;
slot=1290;break;}
case 0x4acae: { next=0x4acb0;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1291;break;}
case 0x4acb0: { next=0x4acb2;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1292;break;}
case 0x4acb2: { next=0x4acb6;
if(memcmp(g_rom+pc,"\x66\x00\xff\xf4",4))return 0;
next=((g_cpu.SR&4)==0)?0x4aca8u:next;
slot=1293;break;}
case 0x4acb6: { next=0x4acb8;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1294;break;}
case 0x4acb8: { next=0x4acba;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1295;break;}
case 0x4acba: { next=0x4acc0;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1296;break;}
case 0x4acc0: { next=0x4acc2;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1297;break;}
case 0x4acc2: { next=0x4acc6;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1298;break;}
case 0x4acc6: { next=0x4acc8;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1299;break;}
case 0x4acc8: { next=0x4acca;
if(memcmp(g_rom+pc,"\x29\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1300;break;}
case 0x4acca: { next=0x4acd0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xac\xe8",6))return 0;
uint32_t target=0x4ace8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4acd0u);
next=target;
slot=1301;break;}
case 0x4acd0: { next=0x4acd2;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1302;break;}
case 0x4acd2: { next=0x4acd8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4acd8u);
next=target;
slot=1303;break;}
case 0x4acd8: { next=0x4acda;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1304;break;}
case 0x4acda: { next=0x4acdc;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1305;break;}
case 0x4acdc: { next=0x4ace2;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1306;break;}
case 0x4ace2: { next=0x4ace4;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1307;break;}
case 0x4ace4: { next=0x4ace8;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1308;break;}
case 0x4ace8: { next=0x4acec;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1309;break;}
case 0x4acec: { next=0x4acf0;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.A[0]=value;
slot=1310;break;}
case 0x4acf0: { next=0x4acf4;
if(memcmp(g_rom+pc,"\x22\x68\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (4)));
g_cpu.A[1]=value;
slot=1311;break;}
case 0x4acf4: { next=0x4acfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4acfau);
next=target;
slot=1312;break;}
case 0x4acfa: { next=0x4acfe;
if(memcmp(g_rom+pc,"\x21\x49\x00\x04",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1313;break;}
case 0x4acfe: { next=0x4ad02;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1314;break;}
case 0x4ad02: { next=0x4ad04;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1315;break;}
case 0x4ad04: { next=0x4ad06;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1316;break;}
case 0x4ad06: { next=0x4ad08;
if(memcmp(g_rom+pc,"\x29\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1317;break;}
case 0x4ad08: { next=0x4ad0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad0eu);
next=target;
slot=1318;break;}
case 0x4ad0e: { next=0x4ad14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\xb8",6))return 0;
uint32_t target=0x1c4b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad14u);
next=target;
slot=1319;break;}
case 0x4ad14: { next=0x4ad18;
if(memcmp(g_rom+pc,"\x38\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1320;break;}
case 0x4ad18: { next=0x4ad1c;
if(memcmp(g_rom+pc,"\x08\x04\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=1321;break;}
case 0x4ad1c: { next=0x4ad20;
if(memcmp(g_rom+pc,"\x67\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)!=0)?0x4ad26u:next;
slot=1322;break;}
case 0x4ad26: { next=0x4ad2a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x7c",4))return 0;
uint32_t target=0x4ada4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad2au);
next=target;
slot=1323;break;}
case 0x4ad2a: { next=0x4ad2c;
if(memcmp(g_rom+pc,"\xe2\x4f",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t carry=(a>>0)&1;
uint32_t value=(a>>1)&0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1324;break;}
case 0x4ad2c: { next=0x4ad2e;
if(memcmp(g_rom+pc,"\x90\x47",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1325;break;}
case 0x4ad2e: { next=0x4ad32;
if(memcmp(g_rom+pc,"\x35\x40\x00\x10",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1326;break;}
case 0x4ad32: { next=0x4ad34;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1327;break;}
case 0x4ad34: { next=0x4ad38;
if(memcmp(g_rom+pc,"\x3e\x2a\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1328;break;}
case 0x4ad38: { next=0x4ad3a;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1329;break;}
case 0x4ad3a: { next=0x4ad40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xee",6))return 0;
uint32_t target=0x1c3eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad40u);
next=target;
slot=1330;break;}
case 0x4ad40: { next=0x4ad42;
if(memcmp(g_rom+pc,"\x90\x47",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1331;break;}
case 0x4ad42: { next=0x4ad46;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1332;break;}
case 0x4ad46: { next=0x4ad48;
if(memcmp(g_rom+pc,"\x36\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1333;break;}
case 0x4ad48: { next=0x4ad4e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\x2a",6))return 0;
uint32_t target=0x1c42au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad4eu);
next=target;
slot=1334;break;}
case 0x4ad4e: { next=0x4ad50;
if(memcmp(g_rom+pc,"\x90\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1335;break;}
case 0x4ad50: { next=0x4ad54;
if(memcmp(g_rom+pc,"\x61\x00\x00\x6e",4))return 0;
uint32_t target=0x4adc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad54u);
next=target;
slot=1336;break;}
case 0x4ad54: { next=0x4ad56;
if(memcmp(g_rom+pc,"\xe2\x4f",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t carry=(a>>0)&1;
uint32_t value=(a>>1)&0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1337;break;}
case 0x4ad56: { next=0x4ad58;
if(memcmp(g_rom+pc,"\x90\x47",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1338;break;}
case 0x4ad58: { next=0x4ad5c;
if(memcmp(g_rom+pc,"\x35\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1339;break;}
case 0x4ad5c: { next=0x4ad5e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1340;break;}
case 0x4ad5e: { next=0x4ad64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad64u);
next=target;
slot=1341;break;}
case 0x4ad64: { next=0x4ad66;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1342;break;}
case 0x4ad66: { next=0x4ad68;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1343;break;}
case 0x4ad68: { next=0x4ad6e;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1344;break;}
case 0x4ad6e: { next=0x4ad70;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1345;break;}
case 0x4ad70: { next=0x4ad74;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1346;break;}
case 0x4ad74: { next=0x4ad76;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1347;break;}
case 0x4ad76: { next=0x4ad7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\xdc",6))return 0;
uint32_t target=0x4addcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad7cu);
next=target;
slot=1348;break;}
case 0x4ad7c: { next=0x4ad7e;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=1349;break;}
case 0x4ad7e: { next=0x4ad84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ad84u);
next=target;
slot=1350;break;}
case 0x4ad84: { next=0x4ad8c;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1351;break;}
case 0x4ad8c: { next=0x4ad92;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x18\x00\x48",6))return 0;
uint32_t value=0x18u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1352;break;}
case 0x4ad92: { next=0x4ad98;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1353;break;}
case 0x4ad98: { next=0x4ad9a;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1354;break;}
case 0x4ad9a: { next=0x4ad9c;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1355;break;}
case 0x4ad9c: { next=0x4ada2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ada2u);
next=target;
slot=1356;break;}
case 0x4ada2: { next=0x4ada4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1357;break;}
case 0x4ada4: { next=0x4ada8;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1358;break;}
case 0x4ada8: { next=0x4adaa;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1359;break;}
case 0x4adaa: { next=0x4adb0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\xb8",6))return 0;
uint32_t target=0x1c4b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4adb0u);
next=target;
slot=1360;break;}
case 0x4adb0: { next=0x4adb2;
if(memcmp(g_rom+pc,"\x3e\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1361;break;}
case 0x4adb2: { next=0x4adb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\x66",6))return 0;
uint32_t target=0x1c466u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4adb8u);
next=target;
slot=1362;break;}
case 0x4adb8: { next=0x4adba;
if(memcmp(g_rom+pc,"\x9e\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
slot=1363;break;}
case 0x4adba: { next=0x4adbe;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1364;break;}
case 0x4adbe: { next=0x4adc0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1365;break;}
case 0x4adc0: { next=0x4adc4;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1366;break;}
case 0x4adc4: { next=0x4adc6;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1367;break;}
case 0x4adc6: { next=0x4adcc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\x2a",6))return 0;
uint32_t target=0x1c42au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4adccu);
next=target;
slot=1368;break;}
case 0x4adcc: { next=0x4adce;
if(memcmp(g_rom+pc,"\x3e\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1369;break;}
case 0x4adce: { next=0x4add4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xee",6))return 0;
uint32_t target=0x1c3eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4add4u);
next=target;
slot=1370;break;}
case 0x4add4: { next=0x4add6;
if(memcmp(g_rom+pc,"\x9e\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
slot=1371;break;}
case 0x4add6: { next=0x4adda;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1372;break;}
case 0x4adda: { next=0x4addc;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1373;break;}
case 0x4addc: { next=0x4ade0;
if(memcmp(g_rom+pc,"\x32\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1374;break;}
case 0x4ade0: { next=0x4ade4;
if(memcmp(g_rom+pc,"\x31\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1375;break;}
case 0x4ade4: { next=0x4adea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4adeau);
next=target;
slot=1376;break;}
case 0x4adea: { next=0x4adee;
if(memcmp(g_rom+pc,"\x31\x41\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1377;break;}
case 0x4adee: { next=0x4adf0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1378;break;}
case 0x4ae38: { next=0x4ae3e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xde\xa8",6))return 0;
uint32_t value=0x4dea8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1379;break;}
case 0x4ae3e: { next=0x4ae44;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x98\xd4",6))return 0;
next=0x298d4u;
slot=1380;break;}
case 0x4ae44: { next=0x4ae48;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ae54u;
slot=1381;break;}
case 0x4ae48: { next=0x4ae4a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1382;break;}
case 0x4ae4a: { next=0x4ae4e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1383;break;}
case 0x4ae4e: { next=0x4ae54;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1384;break;}
case 0x4ae54: { next=0x4ae56;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1385;break;}
case 0x4ae56: { next=0x4ae5c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ae5cu);
next=target;
slot=1386;break;}
case 0x4ae5c: { next=0x4ae5e;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1387;break;}
case 0x4ae5e: { next=0x4ae62;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ae6eu;
slot=1388;break;}
case 0x4ae62: { next=0x4ae64;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1389;break;}
case 0x4ae64: { next=0x4ae68;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1390;break;}
case 0x4ae68: { next=0x4ae6e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xaf\xe0",6))return 0;
next=0x4afe0u;
slot=1391;break;}
case 0x4ae6e: { next=0x4ae78;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xb1\x0c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4b10cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1392;break;}
case 0x4ae78: { next=0x4ae7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ae7eu);
next=target;
slot=1393;break;}
case 0x4ae7e: { next=0x4ae80;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=1394;break;}
case 0x4ae80: { next=0x4ae86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ae86u);
next=target;
slot=1395;break;}
case 0x4ae86: { next=0x4ae8c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1396;break;}
case 0x4ae8c: { next=0x4ae92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ae92u);
next=target;
slot=1397;break;}
case 0x4ae92: { next=0x4ae98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x02",6))return 0;
uint32_t target=0x1bd02u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ae98u);
next=target;
slot=1398;break;}
case 0x4ae98: { next=0x4ae9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ae9eu);
next=target;
slot=1399;break;}
case 0x4ae9e: { next=0x4aea2;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1400;break;}
case 0x4aea2: { next=0x4aea6;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x4a",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.A[0]=value;
slot=1401;break;}
case 0x4aea6: { next=0x4aeaa;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x0c",4))return 0;
uint32_t value=0xcu & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=1402;break;}
case 0x4aeaa: { next=0x4aeb0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aeb0u);
next=target;
slot=1403;break;}
case 0x4aeb0: { next=0x4aeb2;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1404;break;}
case 0x4aeb2: { next=0x4aeb4;
if(memcmp(g_rom+pc,"\x72\x18",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[1],4);
slot=1405;break;}
case 0x4aeb4: { next=0x4aeba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aebau);
next=target;
slot=1406;break;}
case 0x4aeba: { next=0x4aebe;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1407;break;}
case 0x4aebe: { next=0x4aec4;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1408;break;}
case 0x4aec4: { next=0x4aece;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xaf\x00\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4af00u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1409;break;}
case 0x4aece: { next=0x4aed4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aed4u);
next=target;
slot=1410;break;}
case 0x4aed4: { next=0x4aed6;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1411;break;}
case 0x4aed6: { next=0x4aedc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aedcu);
next=target;
slot=1412;break;}
case 0x4aedc: { next=0x4aee6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xbc\x68\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4bc68u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1413;break;}
case 0x4aee6: { next=0x4aeec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aeecu);
next=target;
slot=1414;break;}
case 0x4aeec: { next=0x4aeee;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=1415;break;}
case 0x4aeee: { next=0x4aef4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aef4u);
next=target;
slot=1416;break;}
case 0x4aef4: { next=0x4aefa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aefau);
next=target;
slot=1417;break;}
case 0x4aefa: { next=0x4af00;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=1418;break;}
case 0x4af00: { next=0x4af02;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=1419;break;}
case 0x4af02: { next=0x4af08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af08u);
next=target;
slot=1420;break;}
case 0x4af08: { next=0x4af0a;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1421;break;}
case 0x4af0a: { next=0x4af10;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1422;break;}
case 0x4af10: { next=0x4af16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af16u);
next=target;
slot=1423;break;}
case 0x4af16: { next=0x4af18;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=1424;break;}
case 0x4af18: { next=0x4af1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af1eu);
next=target;
slot=1425;break;}
case 0x4af1e: { next=0x4af26;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1426;break;}
case 0x4af26: { next=0x4af2c;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x18\x00\x48",6))return 0;
uint32_t value=0x18u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1427;break;}
case 0x4af2c: { next=0x4af32;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1428;break;}
case 0x4af32: { next=0x4af36;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x4e",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (78)),(uint32_t)(value));
render_nz(value,4);
slot=1429;break;}
case 0x4af36: { next=0x4af3c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af3cu);
next=target;
slot=1430;break;}
case 0x4af3c: { next=0x4af44;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1431;break;}
case 0x4af44: { next=0x4af4a;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x18\x00\x48",6))return 0;
uint32_t value=0x18u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1432;break;}
case 0x4af4a: { next=0x4af50;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1433;break;}
case 0x4af50: { next=0x4af52;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1434;break;}
case 0x4af52: { next=0x4af54;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1435;break;}
case 0x4af54: { next=0x4af5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af5au);
next=target;
slot=1436;break;}
case 0x4af5a: { next=0x4af60;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x64\x00\x18",6))return 0;
uint32_t value=0x64u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1437;break;}
case 0x4af60: { next=0x4af62;
if(memcmp(g_rom+pc,"\x70\xe4",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe4;
render_nz(g_cpu.D[0],4);
slot=1438;break;}
case 0x4af62: { next=0x4af64;
if(memcmp(g_rom+pc,"\x72\x0f",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[1],4);
slot=1439;break;}
case 0x4af64: { next=0x4af6a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af6au);
next=target;
slot=1440;break;}
case 0x4af6a: { next=0x4af70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af70u);
next=target;
slot=1441;break;}
case 0x4af70: { next=0x4af72;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1442;break;}
case 0x4af72: { next=0x4af76;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4af82u;
slot=1443;break;}
case 0x4af76: { next=0x4af78;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1444;break;}
case 0x4af78: { next=0x4af7c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1445;break;}
case 0x4af7c: { next=0x4af82;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=1446;break;}
case 0x4af82: { next=0x4af84;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1447;break;}
case 0x4af84: { next=0x4af8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xaf\xae",6))return 0;
uint32_t target=0x4afaeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af8au);
next=target;
slot=1448;break;}
case 0x4af8a: { next=0x4af8c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1449;break;}
case 0x4af8c: { next=0x4af92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xaf\xae",6))return 0;
uint32_t target=0x4afaeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af92u);
next=target;
slot=1450;break;}
case 0x4af92: { next=0x4af98;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x0d",6))return 0;
uint32_t value=0x8000du & 0xffffffffu;
g_cpu.A[3]=value;
slot=1451;break;}
case 0x4af98: { next=0x4af9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4af9eu);
next=target;
slot=1452;break;}
case 0x4af9e: { next=0x4afa0;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1453;break;}
case 0x4afa0: { next=0x4afa2;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1454;break;}
case 0x4afa2: { next=0x4afa8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4afa8u);
next=target;
slot=1455;break;}
case 0x4afa8: { next=0x4afae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1456;break;}
case 0x4afae: { next=0x4afb0;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=1457;break;}
case 0x4afb0: { next=0x4afb2;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1458;break;}
case 0x4afb2: { next=0x4afb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4afb8u);
next=target;
slot=1459;break;}
case 0x4afb8: { next=0x4afbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4afbeu);
next=target;
slot=1460;break;}
case 0x4afbe: { next=0x4afc0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1461;break;}
case 0x4afc0: { next=0x4afc6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4afc6u);
next=target;
slot=1462;break;}
case 0x4afc6: { next=0x4afc8;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=1463;break;}
case 0x4afe0: { next=0x4afe6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1464;break;}
case 0x4afe6: { next=0x4afec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4afecu);
next=target;
slot=1465;break;}
case 0x4afec: { next=0x4aff2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x02",6))return 0;
uint32_t value=0x50002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1466;break;}
case 0x4aff2: { next=0x4aff6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b002u;
slot=1467;break;}
case 0x4aff6: { next=0x4aff8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1468;break;}
case 0x4aff8: { next=0x4affc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1469;break;}
case 0x4affc: { next=0x4b002;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=1470;break;}
case 0x4b002: { next=0x4b006;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1471;break;}
case 0x4b006: { next=0x4b00c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1472;break;}
case 0x4b00c: { next=0x4b012;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b012u);
next=target;
slot=1473;break;}
case 0x4b012: { next=0x4b014;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=1474;break;}
case 0x4b014: { next=0x4b01a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b01au);
next=target;
slot=1475;break;}
case 0x4b01a: { next=0x4b022;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1476;break;}
case 0x4b022: { next=0x4b028;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x06\x00\x48",6))return 0;
uint32_t value=0x6u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1477;break;}
case 0x4b028: { next=0x4b02e;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1478;break;}
case 0x4b02e: { next=0x4b034;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x0e\x00\x46",6))return 0;
uint32_t value=0xeu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=1479;break;}
case 0x4b034: { next=0x4b036;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1480;break;}
case 0x4b036: { next=0x4b038;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1481;break;}
case 0x4b038: { next=0x4b03e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b03eu);
next=target;
slot=1482;break;}
case 0x4b03e: { next=0x4b044;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x64\x00\x18",6))return 0;
uint32_t value=0x64u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1483;break;}
case 0x4b044: { next=0x4b046;
if(memcmp(g_rom+pc,"\x70\xf8",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf8;
render_nz(g_cpu.D[0],4);
slot=1484;break;}
case 0x4b046: { next=0x4b048;
if(memcmp(g_rom+pc,"\x72\xf4",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xf4;
render_nz(g_cpu.D[1],4);
slot=1485;break;}
case 0x4b048: { next=0x4b04e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b04eu);
next=target;
slot=1486;break;}
case 0x4b04e: { next=0x4b054;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b054u);
next=target;
slot=1487;break;}
case 0x4b054: { next=0x4b058;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x4a",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (74)),(uint32_t)(value));
render_nz(value,4);
slot=1488;break;}
case 0x4b058: { next=0x4b05c;
if(memcmp(g_rom+pc,"\x21\x49\x00\x04",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1489;break;}
case 0x4b05c: { next=0x4b060;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1490;break;}
case 0x4b060: { next=0x4b066;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x03",6))return 0;
uint32_t value=0x50003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1491;break;}
case 0x4b066: { next=0x4b06a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b076u;
slot=1492;break;}
case 0x4b06a: { next=0x4b06c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1493;break;}
case 0x4b06c: { next=0x4b070;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1494;break;}
case 0x4b070: { next=0x4b076;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=1495;break;}
case 0x4b076: { next=0x4b078;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1496;break;}
case 0x4b078: { next=0x4b07a;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1497;break;}
case 0x4b07a: { next=0x4b080;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1498;break;}
case 0x4b080: { next=0x4b082;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1499;break;}
case 0x4b082: { next=0x4b086;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1500;break;}
case 0x4b086: { next=0x4b08c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1501;break;}
case 0x4b08c: { next=0x4b092;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b092u);
next=target;
slot=1502;break;}
case 0x4b092: { next=0x4b098;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x02",6))return 0;
uint32_t value=0x50002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1503;break;}
case 0x4b098: { next=0x4b09c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b0a8u;
slot=1504;break;}
case 0x4b09c: { next=0x4b09e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1505;break;}
case 0x4b09e: { next=0x4b0a2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1506;break;}
case 0x4b0a2: { next=0x4b0a8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=1507;break;}
case 0x4b0a8: { next=0x4b0ac;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1508;break;}
case 0x4b0ac: { next=0x4b0b0;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x46",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (70)),(uint32_t)(value));
render_nz(value,4);
slot=1509;break;}
case 0x4b0b0: { next=0x4b0b2;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1510;break;}
case 0x4b0b2: { next=0x4b0b8;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x11",6))return 0;
uint32_t value=0x11u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1511;break;}
case 0x4b0b8: { next=0x4b0be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\x74",6))return 0;
uint32_t target=0x4ad74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b0beu);
next=target;
slot=1512;break;}
case 0x4b0be: { next=0x4b0c4;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x36\x00\x48",6))return 0;
uint32_t value=0x36u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1513;break;}
case 0x4b0c4: { next=0x4b0ca;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x0f\x00\x46",6))return 0;
uint32_t value=0xfu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=1514;break;}
case 0x4b0ca: { next=0x4b0cc;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1515;break;}
case 0x4b0cc: { next=0x4b0ce;
if(memcmp(g_rom+pc,"\x72\xb2",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb2;
render_nz(g_cpu.D[1],4);
slot=1516;break;}
case 0x4b0ce: { next=0x4b0d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b0d4u);
next=target;
slot=1517;break;}
case 0x4b0d4: { next=0x4b0da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b0dau);
next=target;
slot=1518;break;}
case 0x4b0da: { next=0x4b0de;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x52",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=1519;break;}
case 0x4b0de: { next=0x4b0e2;
if(memcmp(g_rom+pc,"\x21\x49\x00\x04",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1520;break;}
case 0x4b0e2: { next=0x4b0e6;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1521;break;}
case 0x4b0e6: { next=0x4b0ec;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x02",6))return 0;
uint32_t value=0x50002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1522;break;}
case 0x4b0ec: { next=0x4b0f0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b0fcu;
slot=1523;break;}
case 0x4b0f0: { next=0x4b0f2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1524;break;}
case 0x4b0f2: { next=0x4b0f6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1525;break;}
case 0x4b0f6: { next=0x4b0fc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=1526;break;}
case 0x4b0fc: { next=0x4b0fe;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1527;break;}
case 0x4b0fe: { next=0x4b100;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1528;break;}
case 0x4b100: { next=0x4b106;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1529;break;}
case 0x4b106: { next=0x4b108;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1530;break;}
case 0x4b108: { next=0x4b10c;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1531;break;}
case 0x4b10c: { next=0x4b112;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xb1\x32",6))return 0;
uint32_t target=0x4b132u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b112u);
next=target;
slot=1532;break;}
case 0x4b112: { next=0x4b118;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1533;break;}
case 0x4b118: { next=0x4b11a;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1534;break;}
case 0x4b11a: { next=0x4b11c;
if(memcmp(g_rom+pc,"\x74\x0c",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[2],4);
slot=1535;break;}
case 0x4b11c: { next=0x4b120;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b12cu;
slot=1536;break;}
case 0x4b120: { next=0x4b122;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1537;break;}
case 0x4b122: { next=0x4b126;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1538;break;}
case 0x4b126: { next=0x4b12c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=1539;break;}
case 0x4b132: { next=0x4b138;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x4b",6))return 0;
uint32_t value=0x4bu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1540;break;}
case 0x4b138: { next=0x4b13e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b13eu);
next=target;
slot=1541;break;}
case 0x4b13e: { next=0x4b144;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b144u);
next=target;
slot=1542;break;}
case 0x4b144: { next=0x4b14a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b14au);
next=target;
slot=1543;break;}
case 0x4b14a: { next=0x4b14c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1544;break;}
case 0x4b38e: { next=0x4b392;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b39eu;
slot=1545;break;}
case 0x4b392: { next=0x4b394;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1546;break;}
case 0x4b394: { next=0x4b398;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1547;break;}
case 0x4b398: { next=0x4b39e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1548;break;}
case 0x4b39e: { next=0x4b3a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xbc",6))return 0;
uint32_t target=0x4debcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3a4u);
next=target;
slot=1549;break;}
case 0x4b3a4: { next=0x4b3aa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x00\x0d",6))return 0;
uint32_t value=0x5000du & 0xffffffffu;
g_cpu.A[1]=value;
slot=1550;break;}
case 0x4b3aa: { next=0x4b3ae;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b3bau;
slot=1551;break;}
case 0x4b3ae: { next=0x4b3b0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1552;break;}
case 0x4b3b0: { next=0x4b3b4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1553;break;}
case 0x4b3b4: { next=0x4b3ba;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=1554;break;}
case 0x4b3ba: { next=0x4b3bc;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1555;break;}
case 0x4b3bc: { next=0x4b3c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3c2u);
next=target;
slot=1556;break;}
case 0x4b3c2: { next=0x4b3c8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1557;break;}
case 0x4b3c8: { next=0x4b3ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3ceu);
next=target;
slot=1558;break;}
case 0x4b3ce: { next=0x4b3d4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1559;break;}
case 0x4b3d4: { next=0x4b3d6;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1560;break;}
case 0x4b3d6: { next=0x4b3dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xed\x0a",6))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3dcu);
next=target;
slot=1561;break;}
case 0x4b3dc: { next=0x4b3de;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=1562;break;}
case 0x4b3de: { next=0x4b3e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3e4u);
next=target;
slot=1563;break;}
case 0x4b3e4: { next=0x4b3e6;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=1564;break;}
case 0x4b3e6: { next=0x4b3e8;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1565;break;}
case 0x4b3e8: { next=0x4b3ec;
if(memcmp(g_rom+pc,"\x66\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)==0)?0x4b3d4u:next;
slot=1566;break;}
case 0x4b3ec: { next=0x4b3ee;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1567;break;}
case 0x4b3ee: { next=0x4b3f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3f4u);
next=target;
slot=1568;break;}
case 0x4b3f4: { next=0x4b3f6;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1569;break;}
case 0x4b3f6: { next=0x4b3fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b3fcu);
next=target;
slot=1570;break;}
case 0x4b3fc: { next=0x4b3fe;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=1571;break;}
case 0x4b3fe: { next=0x4b404;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b404u);
next=target;
slot=1572;break;}
case 0x4b404: { next=0x4b408;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1573;break;}
case 0x4b408: { next=0x4b40e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x38\xc2",6))return 0;
uint32_t target=0x338c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b40eu);
next=target;
slot=1574;break;}
case 0x4b40e: { next=0x4b414;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x26",6))return 0;
g_cpu.A[0]=0xff0026u;
slot=1575;break;}
case 0x4b414: { next=0x4b41a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[1]=0xff00a6u;
slot=1576;break;}
case 0x4b41a: { next=0x4b41c;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=1577;break;}
case 0x4b41c: { next=0x4b41e;
if(memcmp(g_rom+pc,"\x42\x98",2))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(0));
g_cpu.A[0]+=4;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1578;break;}
case 0x4b41e: { next=0x4b420;
if(memcmp(g_rom+pc,"\x42\x99",2))return 0;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(0));
g_cpu.A[1]+=4;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1579;break;}
case 0x4b420: { next=0x4b424;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfa",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4b41cu;
slot=1580;break;}
case 0x4b424: { next=0x4b42c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x0e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff020eu,(uint8_t)(value));
render_nz(value,1);
slot=1581;break;}
case 0x4b42c: { next=0x4b434;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0c",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020cu,(uint8_t)(value));
render_nz(value,1);
slot=1582;break;}
case 0x4b434: { next=0x4b43c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1583;break;}
case 0x4b43c: { next=0x4b440;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1584;break;}
case 0x4b440: { next=0x4b442;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1585;break;}
case 0x4b442: { next=0x4b444;
if(memcmp(g_rom+pc,"\x72\xff",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xff;
render_nz(g_cpu.D[1],4);
slot=1586;break;}
case 0x4b444: { next=0x4b44a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x22",6))return 0;
uint32_t target=0x14522u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b44au);
next=target;
slot=1587;break;}
case 0x4b44a: { next=0x4b452;
if(memcmp(g_rom+pc,"\x3b\x79\x00\xff\x01\x4c\x00\x46",8))return 0;
uint32_t value=m68k_read16(0xff014cu);
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1588;break;}
case 0x4b452: { next=0x4b45a;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x12\x00\xff\x01\x4c",8))return 0;
uint32_t value=0x12u & 0xffffu;
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1589;break;}
case 0x4b45a: { next=0x4b460;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x13\x5e",6))return 0;
uint32_t target=0x1135eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b460u);
next=target;
slot=1590;break;}
case 0x4b460: { next=0x4b464;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1591;break;}
case 0x4b464: { next=0x4b468;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=1592;break;}
case 0x4b468: { next=0x4b46c;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=1593;break;}
case 0x4b46c: { next=0x4b472;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4c\x88",6))return 0;
uint32_t target=0x14c88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b472u);
next=target;
slot=1594;break;}
case 0x4b472: { next=0x4b476;
if(memcmp(g_rom+pc,"\x4c\xdf\x21\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1595;break;}
case 0x4b476: { next=0x4b47c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4c\x88",6))return 0;
uint32_t target=0x14c88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b47cu);
next=target;
slot=1596;break;}
case 0x4b47c: { next=0x4b47e;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1597;break;}
case 0x4b47e: { next=0x4b484;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b484u);
next=target;
slot=1598;break;}
case 0x4b484: { next=0x4b488;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1599;break;}
case 0x4b488: { next=0x4b48e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[0]=0xff00a6u;
slot=1600;break;}
case 0x4b48e: { next=0x4b494;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\x28",6))return 0;
g_cpu.A[1]=0xff9728u;
slot=1601;break;}
case 0x4b494: { next=0x4b496;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=1602;break;}
case 0x4b496: { next=0x4b498;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1603;break;}
case 0x4b498: { next=0x4b49c;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4b496u;
slot=1604;break;}
case 0x4b49c: { next=0x4b4a0;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1605;break;}
case 0x4b4a0: { next=0x4b4aa;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xb4\xd0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4b4d0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1606;break;}
case 0x4b4aa: { next=0x4b4b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b4b0u);
next=target;
slot=1607;break;}
case 0x4b4b0: { next=0x4b4b6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1608;break;}
case 0x4b4b6: { next=0x4b4bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b4bcu);
next=target;
slot=1609;break;}
case 0x4b4bc: { next=0x4b4c4;
if(memcmp(g_rom+pc,"\x33\xed\x00\x46\x00\xff\x01\x4c",8))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1610;break;}
case 0x4b4c4: { next=0x4b4ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b4cau);
next=target;
slot=1611;break;}
case 0x4b4ca: { next=0x4b4d0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xed\x04",6))return 0;
next=0x4ed04u;
slot=1612;break;}
case 0x4b4d0: { next=0x4b4d6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\xe3\xca",6))return 0;
uint32_t value=0x4e3cau & 0xffffffffu;
g_cpu.A[1]=value;
slot=1613;break;}
case 0x4b4d6: { next=0x4b4dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b4dcu);
next=target;
slot=1614;break;}
case 0x4b4dc: { next=0x4b4de;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=1615;break;}
case 0x4b4de: { next=0x4b4e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b4e4u);
next=target;
slot=1616;break;}
case 0x4b4e4: { next=0x4b4e6;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1617;break;}
case 0x4b4e6: { next=0x4b4ea;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b4f6u;
slot=1618;break;}
case 0x4b4ea: { next=0x4b4ec;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1619;break;}
case 0x4b4ec: { next=0x4b4f0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1620;break;}
case 0x4b4f0: { next=0x4b4f6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1621;break;}
case 0x4b4f6: { next=0x4b4f8;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1622;break;}
case 0x4b4f8: { next=0x4b4fc;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1623;break;}
case 0x4b4fc: { next=0x4b4fe;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=1624;break;}
case 0x4b4fe: { next=0x4b500;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1625;break;}
case 0x4b500: { next=0x4b504;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b510u;
slot=1626;break;}
case 0x4b504: { next=0x4b506;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1627;break;}
case 0x4b506: { next=0x4b50a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1628;break;}
case 0x4b50a: { next=0x4b510;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1629;break;}
case 0x4b510: { next=0x4b512;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1630;break;}
case 0x4b512: { next=0x4b514;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1631;break;}
case 0x4b514: { next=0x4b518;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&4)==0)?0x4b4fcu:next;
slot=1632;break;}
case 0x4b518: { next=0x4b51a;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1633;break;}
case 0x4b51a: { next=0x4b51e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b52au;
slot=1634;break;}
case 0x4b51e: { next=0x4b520;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1635;break;}
case 0x4b520: { next=0x4b524;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1636;break;}
case 0x4b524: { next=0x4b52a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1637;break;}
case 0x4b52a: { next=0x4b530;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b530u);
next=target;
slot=1638;break;}
case 0x4b530: { next=0x4b532;
if(memcmp(g_rom+pc,"\x70\x21",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x21;
render_nz(g_cpu.D[0],4);
slot=1639;break;}
case 0x4b532: { next=0x4b538;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b538u);
next=target;
slot=1640;break;}
case 0x4b538: { next=0x4b53c;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xb2",4))return 0;
uint32_t value=0xb2u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1641;break;}
case 0x4b53c: { next=0x4b542;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x50",6))return 0;
uint32_t target=0x10b50u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b542u);
next=target;
slot=1642;break;}
case 0x4b542: { next=0x4b544;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1643;break;}
case 0x4b544: { next=0x4b546;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=1644;break;}
case 0x4b546: { next=0x4b54c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b54cu);
next=target;
slot=1645;break;}
case 0x4b54c: { next=0x4b550;
if(memcmp(g_rom+pc,"\x60\x00\x37\xb6",4))return 0;
next=(1)?0x4ed04u:next;
slot=1646;break;}
case 0x4b786: { next=0x4b78a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b796u;
slot=1647;break;}
case 0x4b78a: { next=0x4b78c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1648;break;}
case 0x4b78c: { next=0x4b790;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1649;break;}
case 0x4b790: { next=0x4b796;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1650;break;}
case 0x4b796: { next=0x4b79a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b7a6u;
slot=1651;break;}
case 0x4b79a: { next=0x4b79c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1652;break;}
case 0x4b79c: { next=0x4b7a0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1653;break;}
case 0x4b7a0: { next=0x4b7a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd0\x6c",6))return 0;
next=0x2d06cu;
slot=1654;break;}
case 0x4b7a6: { next=0x4b7a8;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=1655;break;}
case 0x4b7a8: { next=0x4b7ac;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (58)),(uint16_t)(value));
render_nz(value,2);
slot=1656;break;}
case 0x4b7ac: { next=0x4b7b0;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xd0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1657;break;}
case 0x4b7b0: { next=0x4b7b4;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1658;break;}
case 0x4b7b4: { next=0x4b7ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7bau);
next=target;
slot=1659;break;}
case 0x4b7ba: { next=0x4b7bc;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1660;break;}
case 0x4b7bc: { next=0x4b7be;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1661;break;}
case 0x4b7be: { next=0x4b7c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd6\x8e",6))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7c4u);
next=target;
slot=1662;break;}
case 0x4b7c4: { next=0x4b7c6;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1663;break;}
case 0x4b7c6: { next=0x4b7cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7ccu);
next=target;
slot=1664;break;}
case 0x4b7cc: { next=0x4b7ce;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1665;break;}
case 0x4b7ce: { next=0x4b7d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xe6",6))return 0;
uint32_t target=0x299e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7d4u);
next=target;
slot=1666;break;}
case 0x4b7d4: { next=0x4b7d6;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1667;break;}
case 0x4b7d6: { next=0x4b7d8;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1668;break;}
case 0x4b7d8: { next=0x4b7da;
if(memcmp(g_rom+pc,"\x72\x14",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[1],4);
slot=1669;break;}
case 0x4b7da: { next=0x4b7e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7e0u);
next=target;
slot=1670;break;}
case 0x4b7e0: { next=0x4b7e4;
if(memcmp(g_rom+pc,"\x4c\xdf\x0b\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1671;break;}
case 0x4b7e4: { next=0x4b7e6;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=1672;break;}
case 0x4b7e6: { next=0x4b7f0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xb9\x5c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4b95cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1673;break;}
case 0x4b7f0: { next=0x4b7f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7f6u);
next=target;
slot=1674;break;}
case 0x4b7f6: { next=0x4b7f8;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1675;break;}
case 0x4b7f8: { next=0x4b7fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b7feu);
next=target;
slot=1676;break;}
case 0x4b7fe: { next=0x4b802;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (58)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1677;break;}
case 0x4b802: { next=0x4b804;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1678;break;}
case 0x4b804: { next=0x4b808;
if(memcmp(g_rom+pc,"\x66\x00\xff\xa2",4))return 0;
next=((g_cpu.SR&4)==0)?0x4b7a8u:next;
slot=1679;break;}
case 0x4b808: { next=0x4b80a;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=1680;break;}
case 0x4b80a: { next=0x4b810;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b810u);
next=target;
slot=1681;break;}
case 0x4b810: { next=0x4b814;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b820u;
slot=1682;break;}
case 0x4b814: { next=0x4b816;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1683;break;}
case 0x4b816: { next=0x4b81a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1684;break;}
case 0x4b81a: { next=0x4b820;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd0\x8a",6))return 0;
next=0x2d08au;
slot=1685;break;}
case 0x4b820: { next=0x4b826;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xee",6))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b826u);
next=target;
slot=1686;break;}
case 0x4b826: { next=0x4b828;
if(memcmp(g_rom+pc,"\x70\x11",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x11;
render_nz(g_cpu.D[0],4);
slot=1687;break;}
case 0x4b828: { next=0x4b82e;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\xf2\x10",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xfff210u,(uint16_t)(value));
render_nz(value,2);
slot=1688;break;}
case 0x4b82e: { next=0x4b830;
if(memcmp(g_rom+pc,"\x70\x2a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2a;
render_nz(g_cpu.D[0],4);
slot=1689;break;}
case 0x4b830: { next=0x4b836;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b836u);
next=target;
slot=1690;break;}
case 0x4b836: { next=0x4b83a;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1691;break;}
case 0x4b83a: { next=0x4b840;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x26",6))return 0;
g_cpu.A[0]=0xff0026u;
slot=1692;break;}
case 0x4b840: { next=0x4b846;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[1]=0xff00a6u;
slot=1693;break;}
case 0x4b846: { next=0x4b848;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=1694;break;}
case 0x4b848: { next=0x4b84a;
if(memcmp(g_rom+pc,"\x42\x98",2))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(0));
g_cpu.A[0]+=4;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1695;break;}
case 0x4b84a: { next=0x4b84c;
if(memcmp(g_rom+pc,"\x42\x99",2))return 0;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(0));
g_cpu.A[1]+=4;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1696;break;}
case 0x4b84c: { next=0x4b850;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfa",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4b848u;
slot=1697;break;}
case 0x4b850: { next=0x4b858;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x0e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff020eu,(uint8_t)(value));
render_nz(value,1);
slot=1698;break;}
case 0x4b858: { next=0x4b860;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0c",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020cu,(uint8_t)(value));
render_nz(value,1);
slot=1699;break;}
case 0x4b860: { next=0x4b868;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1700;break;}
case 0x4b868: { next=0x4b86c;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1701;break;}
case 0x4b86c: { next=0x4b86e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1702;break;}
case 0x4b86e: { next=0x4b870;
if(memcmp(g_rom+pc,"\x72\xff",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xff;
render_nz(g_cpu.D[1],4);
slot=1703;break;}
case 0x4b870: { next=0x4b876;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x22",6))return 0;
uint32_t target=0x14522u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b876u);
next=target;
slot=1704;break;}
case 0x4b876: { next=0x4b878;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1705;break;}
case 0x4b878: { next=0x4b87e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b87eu);
next=target;
slot=1706;break;}
case 0x4b87e: { next=0x4b882;
if(memcmp(g_rom+pc,"\x61\x00\x01\xa2",4))return 0;
uint32_t target=0x4ba22u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b882u);
next=target;
slot=1707;break;}
case 0x4b882: { next=0x4b884;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1708;break;}
case 0x4b884: { next=0x4b88a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b88au);
next=target;
slot=1709;break;}
case 0x4b88a: { next=0x4b890;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\x4c",6))return 0;
uint32_t value=m68k_read16(0xff014cu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1710;break;}
case 0x4b890: { next=0x4b898;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x0b\x00\xff\x01\x4c",8))return 0;
uint32_t value=0xbu & 0xffffu;
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1711;break;}
case 0x4b898: { next=0x4b89e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x13\x5e",6))return 0;
uint32_t target=0x1135eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b89eu);
next=target;
slot=1712;break;}
case 0x4b89e: { next=0x4b8a4;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x01\x4c",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=1713;break;}
case 0x4b8a4: { next=0x4b8aa;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x17\x00\xdf",6))return 0;
uint32_t value=0x801700dfu & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1714;break;}
case 0x4b8aa: { next=0x4b8b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b8b0u);
next=target;
slot=1715;break;}
case 0x4b8b0: { next=0x4b8b8;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\xfa\x00\x40",8))return 0;
uint32_t value=0x11efau & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1716;break;}
case 0x4b8b8: { next=0x4b8be;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x54\x00\x48",6))return 0;
uint32_t value=0x54u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1717;break;}
case 0x4b8be: { next=0x4b8c4;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x80\x00\x22",6))return 0;
uint32_t value=0x80u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1718;break;}
case 0x4b8c4: { next=0x4b8ca;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xd5\x00\x10",6))return 0;
uint32_t value=0xd5u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1719;break;}
case 0x4b8ca: { next=0x4b8d0;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x95\x00\x14",6))return 0;
uint32_t value=0x95u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1720;break;}
case 0x4b8d0: { next=0x4b8d2;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=1721;break;}
case 0x4b8d2: { next=0x4b8d6;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1722;break;}
case 0x4b8d6: { next=0x4b8dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b8dcu);
next=target;
slot=1723;break;}
case 0x4b8dc: { next=0x4b8e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xa0",6))return 0;
uint32_t target=0x28ba0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b8e2u);
next=target;
slot=1724;break;}
case 0x4b8e2: { next=0x4b8e4;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=1725;break;}
case 0x4b8e4: { next=0x4b8e8;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=1726;break;}
case 0x4b8e8: { next=0x4b8ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b8eeu);
next=target;
slot=1727;break;}
case 0x4b8ee: { next=0x4b8f0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1728;break;}
case 0x4b8f0: { next=0x4b8f2;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1729;break;}
case 0x4b8f2: { next=0x4b8f4;
if(memcmp(g_rom+pc,"\x74\x08",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[2],4);
slot=1730;break;}
case 0x4b8f4: { next=0x4b8f8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b904u;
slot=1731;break;}
case 0x4b8f8: { next=0x4b8fa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1732;break;}
case 0x4b8fa: { next=0x4b8fe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1733;break;}
case 0x4b8fe: { next=0x4b904;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=1734;break;}
case 0x4b904: { next=0x4b90a;
if(memcmp(g_rom+pc,"\x00\x68\x00\x20\x00\x1e",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=1735;break;}
case 0x4b90a: { next=0x4b910;
if(memcmp(g_rom+pc,"\x31\x7c\xff\xe0\x00\x10",6))return 0;
uint32_t value=0xffe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1736;break;}
case 0x4b910: { next=0x4b916;
if(memcmp(g_rom+pc,"\x31\x7c\xff\xe0\x00\x14",6))return 0;
uint32_t value=0xffe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1737;break;}
case 0x4b916: { next=0x4b918;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1738;break;}
case 0x4b918: { next=0x4b91e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b91eu);
next=target;
slot=1739;break;}
case 0x4b91e: { next=0x4b920;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1740;break;}
case 0x4b920: { next=0x4b926;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b926u);
next=target;
slot=1741;break;}
case 0x4b926: { next=0x4b92a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b936u;
slot=1742;break;}
case 0x4b92a: { next=0x4b92c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1743;break;}
case 0x4b92c: { next=0x4b930;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1744;break;}
case 0x4b930: { next=0x4b936;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x88",6))return 0;
next=0x33888u;
slot=1745;break;}
case 0x4b936: { next=0x4b938;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1746;break;}
case 0x4b938: { next=0x4b93e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b93eu);
next=target;
slot=1747;break;}
case 0x4b93e: { next=0x4b944;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x10",6))return 0;
uint32_t value=0x80010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1748;break;}
case 0x4b944: { next=0x4b94a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b94au);
next=target;
slot=1749;break;}
case 0x4b94a: { next=0x4b94c;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=1750;break;}
case 0x4b94c: { next=0x4b952;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b952u);
next=target;
slot=1751;break;}
case 0x4b952: { next=0x4b956;
if(memcmp(g_rom+pc,"\x61\x00\x33\x56",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b956u);
next=target;
slot=1752;break;}
case 0x4b956: { next=0x4b95c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=1753;break;}
case 0x4b95c: { next=0x4b95e;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1754;break;}
case 0x4b95e: { next=0x4b964;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x09\x00\x00",6))return 0;
uint32_t value=0x90000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1755;break;}
case 0x4b964: { next=0x4b96a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b96au);
next=target;
slot=1756;break;}
case 0x4b96a: { next=0x4b970;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x80\x00",6))return 0;
uint32_t b=0x8000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1757;break;}
case 0x4b970: { next=0x4b976;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b976u);
next=target;
slot=1758;break;}
case 0x4b976: { next=0x4b97c;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1759;break;}
case 0x4b97c: { next=0x4b980;
if(memcmp(g_rom+pc,"\x04\x40\x00\x2a",4))return 0;
uint32_t b=0x2au & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1760;break;}
case 0x4b980: { next=0x4b984;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x40",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=1761;break;}
case 0x4b984: { next=0x4b986;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1762;break;}
case 0x4b986: { next=0x4b98c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b98cu);
next=target;
slot=1763;break;}
case 0x4b98c: { next=0x4b990;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1764;break;}
case 0x4b990: { next=0x4b996;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b996u);
next=target;
slot=1765;break;}
case 0x4b996: { next=0x4b998;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1766;break;}
case 0x4b998: { next=0x4b99c;
if(memcmp(g_rom+pc,"\x21\x41\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1767;break;}
case 0x4b99c: { next=0x4b99e;
if(memcmp(g_rom+pc,"\x61\x2e",2))return 0;
uint32_t target=0x4b9ccu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b99eu);
next=target;
slot=1768;break;}
case 0x4b99e: { next=0x4b9a4;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfb\x00\x00",6))return 0;
uint32_t value=0xfffb0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1769;break;}
case 0x4b9a4: { next=0x4b9a6;
if(memcmp(g_rom+pc,"\x61\x14",2))return 0;
uint32_t target=0x4b9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b9a6u);
next=target;
slot=1770;break;}
case 0x4b9a6: { next=0x4b9ac;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1771;break;}
case 0x4b9ac: { next=0x4b9ae;
if(memcmp(g_rom+pc,"\x61\x0c",2))return 0;
uint32_t target=0x4b9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b9aeu);
next=target;
slot=1772;break;}
case 0x4b9ae: { next=0x4b9b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b9b4u);
next=target;
slot=1773;break;}
case 0x4b9b4: { next=0x4b9ba;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1774;break;}
case 0x4b9ba: { next=0x4b9be;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1775;break;}
case 0x4b9be: { next=0x4b9c2;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1776;break;}
case 0x4b9c2: { next=0x4b9c4;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1777;break;}
case 0x4b9c4: { next=0x4b9ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b9cau);
next=target;
slot=1778;break;}
case 0x4b9ca: { next=0x4b9cc;
if(memcmp(g_rom+pc,"\x60\x04",2))return 0;
next=(1)?0x4b9d0u:next;
slot=1779;break;}
case 0x4b9cc: { next=0x4b9d0;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1780;break;}
case 0x4b9d0: { next=0x4b9d2;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1781;break;}
case 0x4b9d2: { next=0x4b9d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b9d8u);
next=target;
slot=1782;break;}
case 0x4b9d8: { next=0x4b9de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b9deu);
next=target;
slot=1783;break;}
case 0x4b9de: { next=0x4b9e0;
if(memcmp(g_rom+pc,"\x53\x8b",2))return 0;
g_cpu.A[3]-=1;
slot=1784;break;}
case 0x4b9e0: { next=0x4b9e4;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1785;break;}
case 0x4b9e4: { next=0x4b9ea;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x80\x00",6))return 0;
uint32_t b=0x8000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1786;break;}
case 0x4b9ea: { next=0x4b9ee;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1787;break;}
case 0x4b9ee: { next=0x4b9f2;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xe0",4))return 0;
next=((g_cpu.SR&8)!=0)?0x4b9d0u:next;
slot=1788;break;}
case 0x4b9f2: { next=0x4b9f6;
if(memcmp(g_rom+pc,"\x3a\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1789;break;}
case 0x4b9f6: { next=0x4b9fa;
if(memcmp(g_rom+pc,"\x3c\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1790;break;}
case 0x4b9fa: { next=0x4b9fc;
if(memcmp(g_rom+pc,"\xba\x46",2))return 0;
uint32_t b=g_cpu.D[6] & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1791;break;}
case 0x4b9fc: { next=0x4ba00;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xd2",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x4b9d0u:next;
slot=1792;break;}
case 0x4ba00: { next=0x4ba02;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1793;break;}
case 0x4ba02: { next=0x4ba06;
if(memcmp(g_rom+pc,"\x34\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1794;break;}
case 0x4ba06: { next=0x4ba0a;
if(memcmp(g_rom+pc,"\x0a\x42\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a^b;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1795;break;}
case 0x4ba0a: { next=0x4ba0c;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4ba0eu:next;
slot=1796;break;}
case 0x4ba0c: { next=0x4ba0e;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1797;break;}
case 0x4ba0e: { next=0x4ba12;
if(memcmp(g_rom+pc,"\x3b\x42\x00\x46",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1798;break;}
case 0x4ba12: { next=0x4ba16;
if(memcmp(g_rom+pc,"\x61\x00\x32\xf6",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ba16u);
next=target;
slot=1799;break;}
case 0x4ba16: { next=0x4ba1a;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1800;break;}
case 0x4ba1a: { next=0x4ba1c;
if(memcmp(g_rom+pc,"\xe2\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=1801;break;}
case 0x4ba1c: { next=0x4ba20;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=1802;break;}
case 0x4ba20: { next=0x4ba22;
if(memcmp(g_rom+pc,"\x4e\xd2",2))return 0;
next=(uint32_t)(g_cpu.A[2] + (0));
slot=1803;break;}
case 0x4bb9e: { next=0x4bba2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4bbaeu;
slot=1804;break;}
case 0x4bba2: { next=0x4bba4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1805;break;}
case 0x4bba4: { next=0x4bba8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1806;break;}
case 0x4bba8: { next=0x4bbae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1807;break;}
case 0x4bbae: { next=0x4bbb4;
if(memcmp(g_rom+pc,"\x3b\x68\x00\x10\x00\x52",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
m68k_write16((uint32_t)(g_cpu.A[5] + (82)),(uint16_t)(value));
render_nz(value,2);
slot=1808;break;}
case 0x4bbb4: { next=0x4bbbc;
if(memcmp(g_rom+pc,"\x33\xfc\x05\x00\x00\xff\xf5\x00",8))return 0;
uint32_t value=0x500u & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=1809;break;}
case 0x4bbbc: { next=0x4bbc0;
if(memcmp(g_rom+pc,"\x61\x00\x31\x30",4))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bbc0u);
next=target;
slot=1810;break;}
case 0x4bbc0: { next=0x4bbc4;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1811;break;}
case 0x4bbc4: { next=0x4bbca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x32",6))return 0;
uint32_t target=0x28f32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bbcau);
next=target;
slot=1812;break;}
case 0x4bbca: { next=0x4bbcc;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=1813;break;}
case 0x4bbcc: { next=0x4bbd2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bbd2u);
next=target;
slot=1814;break;}
case 0x4bbd2: { next=0x4bbd4;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1815;break;}
case 0x4bbd4: { next=0x4bbda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bbdau);
next=target;
slot=1816;break;}
case 0x4bbda: { next=0x4bbde;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1817;break;}
case 0x4bbde: { next=0x4bbe0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1818;break;}
case 0x4bbe0: { next=0x4bbe4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4bbf0u;
slot=1819;break;}
case 0x4bbe4: { next=0x4bbe6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1820;break;}
case 0x4bbe6: { next=0x4bbea;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1821;break;}
case 0x4bbea: { next=0x4bbf0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x28",6))return 0;
next=0x1c028u;
slot=1822;break;}
case 0x4bbf0: { next=0x4bbfa;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xbc\x68\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4bc68u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1823;break;}
case 0x4bbfa: { next=0x4bc00;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc00u);
next=target;
slot=1824;break;}
case 0x4bc00: { next=0x4bc06;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc06u);
next=target;
slot=1825;break;}
case 0x4bc06: { next=0x4bc0a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1826;break;}
case 0x4bc0a: { next=0x4bc0e;
if(memcmp(g_rom+pc,"\x61\x00\x31\x04",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc0eu);
next=target;
slot=1827;break;}
case 0x4bc0e: { next=0x4bc10;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1828;break;}
case 0x4bc10: { next=0x4bc14;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4bc20u;
slot=1829;break;}
case 0x4bc14: { next=0x4bc16;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1830;break;}
case 0x4bc16: { next=0x4bc1a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1831;break;}
case 0x4bc1a: { next=0x4bc20;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1832;break;}
case 0x4bc20: { next=0x4bc26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc26u);
next=target;
slot=1833;break;}
case 0x4bc26: { next=0x4bc28;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=1834;break;}
case 0x4bc28: { next=0x4bc2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc2eu);
next=target;
slot=1835;break;}
case 0x4bc2e: { next=0x4bc34;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x52\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (82)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1836;break;}
case 0x4bc34: { next=0x4bc3a;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x40\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1837;break;}
case 0x4bc3a: { next=0x4bc40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc40u);
next=target;
slot=1838;break;}
case 0x4bc40: { next=0x4bc46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc46u);
next=target;
slot=1839;break;}
case 0x4bc46: { next=0x4bc4a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1840;break;}
case 0x4bc4a: { next=0x4bc4e;
if(memcmp(g_rom+pc,"\x61\x00\x30\xc4",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc4eu);
next=target;
slot=1841;break;}
case 0x4bc4e: { next=0x4bc50;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1842;break;}
case 0x4bc50: { next=0x4bc54;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4bc60u;
slot=1843;break;}
case 0x4bc54: { next=0x4bc56;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1844;break;}
case 0x4bc56: { next=0x4bc5a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1845;break;}
case 0x4bc5a: { next=0x4bc60;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1846;break;}
case 0x4bc60: { next=0x4bc64;
if(memcmp(g_rom+pc,"\x61\x00\x30\x48",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc64u);
next=target;
slot=1847;break;}
case 0x4bc64: { next=0x4bc68;
if(memcmp(g_rom+pc,"\x60\x00\x30\x98",4))return 0;
next=(1)?0x4ecfeu:next;
slot=1848;break;}
case 0x4bc68: { next=0x4bc6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc6eu);
next=target;
slot=1849;break;}
case 0x4bc6e: { next=0x4bc70;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1850;break;}
case 0x4bc70: { next=0x4bc76;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bc76u);
next=target;
slot=1851;break;}
case 0x4bc76: { next=0x4bc7a;
if(memcmp(g_rom+pc,"\x60\x00\x26\xb0",4))return 0;
next=(1)?0x4e328u:next;
slot=1852;break;}
case 0x4bfe2: { next=0x4bfe6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4bff2u;
slot=1853;break;}
case 0x4bfe6: { next=0x4bfe8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1854;break;}
case 0x4bfe8: { next=0x4bfec;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1855;break;}
case 0x4bfec: { next=0x4bff2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=1856;break;}
case 0x4bff2: { next=0x4bff6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1857;break;}
case 0x4bff6: { next=0x4bffc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bffcu);
next=target;
slot=1858;break;}
case 0x4bffc: { next=0x4bffe;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1859;break;}
case 0x4bffe: { next=0x4c002;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c00eu;
slot=1860;break;}
case 0x4c002: { next=0x4c004;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1861;break;}
case 0x4c004: { next=0x4c008;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1862;break;}
case 0x4c008: { next=0x4c00e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1863;break;}
case 0x4c00e: { next=0x4c010;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1864;break;}
case 0x4c010: { next=0x4c016;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c016u);
next=target;
slot=1865;break;}
case 0x4c016: { next=0x4c018;
if(memcmp(g_rom+pc,"\x29\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1866;break;}
case 0x4c018: { next=0x4c01c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1867;break;}
case 0x4c01c: { next=0x4c01e;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1868;break;}
case 0x4c01e: { next=0x4c022;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x07",4))return 0;
uint32_t value=0x7u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1869;break;}
case 0x4c022: { next=0x4c028;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c028u);
next=target;
slot=1870;break;}
case 0x4c028: { next=0x4c02a;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=1871;break;}
case 0x4c02a: { next=0x4c02c;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1872;break;}
case 0x4c02c: { next=0x4c032;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c032u);
next=target;
slot=1873;break;}
case 0x4c032: { next=0x4c03a;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1874;break;}
case 0x4c03a: { next=0x4c040;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x21\x00\x48",6))return 0;
uint32_t value=0x21u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1875;break;}
case 0x4c040: { next=0x4c046;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1876;break;}
case 0x4c046: { next=0x4c04c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c04cu);
next=target;
slot=1877;break;}
case 0x4c04c: { next=0x4c04e;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1878;break;}
case 0x4c04e: { next=0x4c050;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1879;break;}
case 0x4c050: { next=0x4c056;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c056u);
next=target;
slot=1880;break;}
case 0x4c056: { next=0x4c05c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c05cu);
next=target;
slot=1881;break;}
case 0x4c05c: { next=0x4c05e;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1882;break;}
case 0x4c05e: { next=0x4c062;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1883;break;}
case 0x4c062: { next=0x4c064;
if(memcmp(g_rom+pc,"\x22\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[1]=value;
slot=1884;break;}
case 0x4c064: { next=0x4c068;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c074u;
slot=1885;break;}
case 0x4c068: { next=0x4c06a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1886;break;}
case 0x4c06a: { next=0x4c06e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1887;break;}
case 0x4c06e: { next=0x4c074;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1888;break;}
case 0x4c074: { next=0x4c078;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c084u;
slot=1889;break;}
case 0x4c078: { next=0x4c07a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1890;break;}
case 0x4c07a: { next=0x4c07e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1891;break;}
case 0x4c07e: { next=0x4c084;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1892;break;}
case 0x4c084: { next=0x4c088;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c094u;
slot=1893;break;}
case 0x4c088: { next=0x4c08a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1894;break;}
case 0x4c08a: { next=0x4c08e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1895;break;}
case 0x4c08e: { next=0x4c094;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1896;break;}
case 0x4c094: { next=0x4c096;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1897;break;}
case 0x4c096: { next=0x4c09a;
if(memcmp(g_rom+pc,"\x61\x00\x2c\x72",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c09au);
next=target;
slot=1898;break;}
case 0x4c09a: { next=0x4c09c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1899;break;}
case 0x4c09c: { next=0x4c0a0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c0acu;
slot=1900;break;}
case 0x4c0a0: { next=0x4c0a2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1901;break;}
case 0x4c0a2: { next=0x4c0a6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1902;break;}
case 0x4c0a6: { next=0x4c0ac;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc2\x04",6))return 0;
next=0x4c204u;
slot=1903;break;}
case 0x4c0ac: { next=0x4c0b0;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x40",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[7]=base;
slot=1904;break;}
case 0x4c0b0: { next=0x4c0b2;
if(memcmp(g_rom+pc,"\x51\x89",2))return 0;
g_cpu.A[1]-=8;
slot=1905;break;}
case 0x4c0b2: { next=0x4c0b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c0b8u);
next=target;
slot=1906;break;}
case 0x4c0b8: { next=0x4c0bc;
if(memcmp(g_rom+pc,"\x4c\xdf\x02\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1907;break;}
case 0x4c0bc: { next=0x4c0be;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1908;break;}
case 0x4c0be: { next=0x4c0c2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c0ceu;
slot=1909;break;}
case 0x4c0c2: { next=0x4c0c4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1910;break;}
case 0x4c0c4: { next=0x4c0c8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1911;break;}
case 0x4c0c8: { next=0x4c0ce;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc2\x04",6))return 0;
next=0x4c204u;
slot=1912;break;}
case 0x4c0ce: { next=0x4c0d0;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1913;break;}
case 0x4c0d0: { next=0x4c0d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c0d6u);
next=target;
slot=1914;break;}
case 0x4c0d6: { next=0x4c0da;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c0e6u;
slot=1915;break;}
case 0x4c0da: { next=0x4c0dc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1916;break;}
case 0x4c0dc: { next=0x4c0e0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1917;break;}
case 0x4c0e0: { next=0x4c0e6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1918;break;}
case 0x4c0e6: { next=0x4c0ea;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c0f6u;
slot=1919;break;}
case 0x4c0ea: { next=0x4c0ec;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1920;break;}
case 0x4c0ec: { next=0x4c0f0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1921;break;}
case 0x4c0f0: { next=0x4c0f6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1922;break;}
case 0x4c0f6: { next=0x4c0fa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c106u;
slot=1923;break;}
case 0x4c0fa: { next=0x4c0fc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1924;break;}
case 0x4c0fc: { next=0x4c100;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1925;break;}
case 0x4c100: { next=0x4c106;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1926;break;}
case 0x4c106: { next=0x4c10a;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xf0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1927;break;}
case 0x4c10a: { next=0x4c114;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc1\x7e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c17eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1928;break;}
case 0x4c114: { next=0x4c11a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c11au);
next=target;
slot=1929;break;}
case 0x4c11a: { next=0x4c11e;
if(memcmp(g_rom+pc,"\x4c\xdf\x0f\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1930;break;}
case 0x4c11e: { next=0x4c120;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1931;break;}
case 0x4c120: { next=0x4c124;
if(memcmp(g_rom+pc,"\x61\x00\x2b\xe8",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c124u);
next=target;
slot=1932;break;}
case 0x4c124: { next=0x4c126;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1933;break;}
case 0x4c126: { next=0x4c12a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c136u;
slot=1934;break;}
case 0x4c12a: { next=0x4c12c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1935;break;}
case 0x4c12c: { next=0x4c130;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1936;break;}
case 0x4c130: { next=0x4c136;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc2\x04",6))return 0;
next=0x4c204u;
slot=1937;break;}
case 0x4c136: { next=0x4c13a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c146u;
slot=1938;break;}
case 0x4c13a: { next=0x4c13c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1939;break;}
case 0x4c13c: { next=0x4c140;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1940;break;}
case 0x4c140: { next=0x4c146;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1941;break;}
case 0x4c146: { next=0x4c14a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c156u;
slot=1942;break;}
case 0x4c14a: { next=0x4c14c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1943;break;}
case 0x4c14c: { next=0x4c150;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1944;break;}
case 0x4c150: { next=0x4c156;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1945;break;}
case 0x4c156: { next=0x4c15a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c166u;
slot=1946;break;}
case 0x4c15a: { next=0x4c15c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1947;break;}
case 0x4c15c: { next=0x4c160;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1948;break;}
case 0x4c160: { next=0x4c166;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc1\xe4",6))return 0;
next=0x4c1e4u;
slot=1949;break;}
case 0x4c166: { next=0x4c168;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=1950;break;}
case 0x4c168: { next=0x4c16e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c16eu);
next=target;
slot=1951;break;}
case 0x4c16e: { next=0x4c170;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1952;break;}
case 0x4c170: { next=0x4c176;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c176u);
next=target;
slot=1953;break;}
case 0x4c176: { next=0x4c17a;
if(memcmp(g_rom+pc,"\x61\x00\x2b\x32",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c17au);
next=target;
slot=1954;break;}
case 0x4c17a: { next=0x4c17e;
if(memcmp(g_rom+pc,"\x60\x00\x2b\x82",4))return 0;
next=(1)?0x4ecfeu:next;
slot=1955;break;}
case 0x4c17e: { next=0x4c184;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c184u);
next=target;
slot=1956;break;}
case 0x4c184: { next=0x4c188;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x4b",4))return 0;
uint32_t value=0x4bu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1957;break;}
case 0x4c188: { next=0x4c18e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c18eu);
next=target;
slot=1958;break;}
case 0x4c18e: { next=0x4c190;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=1959;break;}
case 0x4c190: { next=0x4c19a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc2\x4c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c24cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1960;break;}
case 0x4c19a: { next=0x4c1a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1a0u);
next=target;
slot=1961;break;}
case 0x4c1a0: { next=0x4c1a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1a6u);
next=target;
slot=1962;break;}
case 0x4c1a6: { next=0x4c1aa;
if(memcmp(g_rom+pc,"\x61\x00\x1d\x00",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1aau);
next=target;
slot=1963;break;}
case 0x4c1aa: { next=0x4c1b0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1964;break;}
case 0x4c1b0: { next=0x4c1b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1b6u);
next=target;
slot=1965;break;}
case 0x4c1b6: { next=0x4c1bc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1966;break;}
case 0x4c1bc: { next=0x4c1be;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1967;break;}
case 0x4c1be: { next=0x4c1c0;
if(memcmp(g_rom+pc,"\x74\x0c",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[2],4);
slot=1968;break;}
case 0x4c1c0: { next=0x4c1c4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c1d0u;
slot=1969;break;}
case 0x4c1c4: { next=0x4c1c6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1970;break;}
case 0x4c1c6: { next=0x4c1ca;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1971;break;}
case 0x4c1ca: { next=0x4c1d0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=1972;break;}
case 0x4c1d0: { next=0x4c1d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1d6u);
next=target;
slot=1973;break;}
case 0x4c1d6: { next=0x4c1d8;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1974;break;}
case 0x4c1d8: { next=0x4c1de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1deu);
next=target;
slot=1975;break;}
case 0x4c1de: { next=0x4c1e4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x88\x9e",6))return 0;
next=0x2889eu;
slot=1976;break;}
case 0x4c1e4: { next=0x4c1e6;
if(memcmp(g_rom+pc,"\x61\x4e",2))return 0;
uint32_t target=0x4c234u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1e6u);
next=target;
slot=1977;break;}
case 0x4c1e6: { next=0x4c1ec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1ecu);
next=target;
slot=1978;break;}
case 0x4c1ec: { next=0x4c1ee;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1979;break;}
case 0x4c1ee: { next=0x4c1f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c1f4u);
next=target;
slot=1980;break;}
case 0x4c1f4: { next=0x4c1f6;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1981;break;}
case 0x4c1f6: { next=0x4c1f8;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1982;break;}
case 0x4c1f8: { next=0x4c1fe;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1983;break;}
case 0x4c1fe: { next=0x4c200;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1984;break;}
case 0x4c200: { next=0x4c204;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1985;break;}
case 0x4c204: { next=0x4c208;
if(memcmp(g_rom+pc,"\x48\xe4\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[4];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[4]=base;
slot=1986;break;}
case 0x4c208: { next=0x4c20a;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1987;break;}
case 0x4c20a: { next=0x4c20c;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=1988;break;}
case 0x4c20c: { next=0x4c210;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c21cu;
slot=1989;break;}
case 0x4c210: { next=0x4c212;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1990;break;}
case 0x4c212: { next=0x4c216;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1991;break;}
case 0x4c216: { next=0x4c21c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=1992;break;}
case 0x4c21c: { next=0x4c21e;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1993;break;}
case 0x4c21e: { next=0x4c220;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1994;break;}
case 0x4c220: { next=0x4c224;
if(memcmp(g_rom+pc,"\x4c\xdc\x03\x00",4))return 0;
uint32_t base=g_cpu.A[4];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[4]=base;
slot=1995;break;}
case 0x4c224: { next=0x4c226;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1996;break;}
case 0x4c226: { next=0x4c228;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1997;break;}
case 0x4c228: { next=0x4c22e;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1998;break;}
case 0x4c22e: { next=0x4c230;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1999;break;}
case 0x4c230: { next=0x4c234;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=2000;break;}
case 0x4c234: { next=0x4c238;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=2001;break;}
case 0x4c238: { next=0x4c23a;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=2002;break;}
case 0x4c23a: { next=0x4c23c;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2003;break;}
case 0x4c23c: { next=0x4c242;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c242u);
next=target;
slot=2004;break;}
case 0x4c242: { next=0x4c244;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2005;break;}
case 0x4c244: { next=0x4c246;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2006;break;}
case 0x4c246: { next=0x4c24a;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2007;break;}
case 0x4c24a: { next=0x4c24c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=2008;break;}
case 0x4c24c: { next=0x4c24e;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2009;break;}
case 0x4c24e: { next=0x4c254;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xfe",6))return 0;
uint32_t target=0x299feu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c254u);
next=target;
slot=2010;break;}
case 0x4c254: { next=0x4c256;
if(memcmp(g_rom+pc,"\x22\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2011;break;}
case 0x4c256: { next=0x4c25c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c25cu);
next=target;
slot=2012;break;}
case 0x4c25c: { next=0x4c264;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=2013;break;}
case 0x4c264: { next=0x4c26a;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x50\x00\x48",6))return 0;
uint32_t value=0x50u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=2014;break;}
case 0x4c26a: { next=0x4c270;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=2015;break;}
case 0x4c270: { next=0x4c276;
if(memcmp(g_rom+pc,"\x00\x68\x04\x00\x00\x1e",6))return 0;
uint32_t b=0x400u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2016;break;}
case 0x4c276: { next=0x4c27e;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\xb3\x7e\x00\x32",8))return 0;
uint32_t value=0xb37eu & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=2017;break;}
case 0x4c27e: { next=0x4c282;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=2018;break;}
case 0x4c282: { next=0x4c284;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2019;break;}
case 0x4c284: { next=0x4c286;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=2020;break;}
case 0x4c286: { next=0x4c28c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c28cu);
next=target;
slot=2021;break;}
case 0x4c28c: { next=0x4c290;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2022;break;}
case 0x4c290: { next=0x4c296;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=2023;break;}
case 0x4c296: { next=0x4c29c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c29cu);
next=target;
slot=2024;break;}
case 0x4c29c: { next=0x4c2a0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x4b",4))return 0;
uint32_t value=0x4bu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2025;break;}
case 0x4c2a0: { next=0x4c2a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c2a6u);
next=target;
slot=2026;break;}
case 0x4c2a6: { next=0x4c2ac;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2027;break;}
case 0x4c2ac: { next=0x4c2ae;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=2028;break;}
case 0x4c2ae: { next=0x4c2b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c2b4u);
next=target;
slot=2029;break;}
case 0x4c2b4: { next=0x4c2ba;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2030;break;}
case 0x4c2ba: { next=0x4c2bc;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=2031;break;}
case 0x4c2bc: { next=0x4c2be;
if(memcmp(g_rom+pc,"\x74\x0c",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[2],4);
slot=2032;break;}
case 0x4c2be: { next=0x4c2c2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c2ceu;
slot=2033;break;}
case 0x4c2c2: { next=0x4c2c4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2034;break;}
case 0x4c2c4: { next=0x4c2c8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2035;break;}
case 0x4c2c8: { next=0x4c2ce;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=2036;break;}
case 0x4c2ce: { next=0x4c2d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c2d4u);
next=target;
slot=2037;break;}
case 0x4c2d4: { next=0x4c2d6;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=2038;break;}
case 0x4c2d6: { next=0x4c2dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c2dcu);
next=target;
slot=2039;break;}
case 0x4c2dc: { next=0x4c2e2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2040;break;}
case 0x4c2e2: { next=0x4c2e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c2e8u);
next=target;
slot=2041;break;}
case 0x4c2e8: { next=0x4c2ec;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x49",4))return 0;
uint32_t value=0x49u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2042;break;}
case 0x4c2ec: { next=0x4c2f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c2f2u);
next=target;
slot=2043;break;}
case 0x4c2f2: { next=0x4c2f4;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2044;break;}
case 0x4c2f4: { next=0x4c2f8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c304u;
slot=2045;break;}
case 0x4c2f8: { next=0x4c2fa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2046;break;}
case 0x4c2fa: { next=0x4c2fe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2047;break;}
case 0x4c2fe: { next=0x4c304;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2048;break;}
case 0x4c30a: { next=0x4c30e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c31au;
slot=2049;break;}
case 0x4c30e: { next=0x4c310;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2050;break;}
case 0x4c310: { next=0x4c314;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2051;break;}
case 0x4c314: { next=0x4c31a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2052;break;}
case 0x4c31a: { next=0x4c320;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x89\xe6",6))return 0;
uint32_t value=0x289e6u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2053;break;}
case 0x4c320: { next=0x4c326;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c326u);
next=target;
slot=2054;break;}
case 0x4c326: { next=0x4c32c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\xfc",6))return 0;
uint32_t target=0x28afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c32cu);
next=target;
slot=2055;break;}
case 0x4c32c: { next=0x4c330;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2056;break;}
case 0x4c330: { next=0x4c336;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c336u);
next=target;
slot=2057;break;}
case 0x4c336: { next=0x4c338;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2058;break;}
case 0x4c338: { next=0x4c33c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c348u;
slot=2059;break;}
case 0x4c33c: { next=0x4c33e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2060;break;}
case 0x4c33e: { next=0x4c342;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2061;break;}
case 0x4c342: { next=0x4c348;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2062;break;}
case 0x4c348: { next=0x4c34a;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2063;break;}
case 0x4c34a: { next=0x4c354;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc3\xc8\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c3c8u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2064;break;}
case 0x4c354: { next=0x4c35a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c35au);
next=target;
slot=2065;break;}
case 0x4c35a: { next=0x4c35e;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=2066;break;}
case 0x4c35e: { next=0x4c360;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2067;break;}
case 0x4c360: { next=0x4c362;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=2068;break;}
case 0x4c362: { next=0x4c366;
if(memcmp(g_rom+pc,"\x61\x00\x29\xa6",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c366u);
next=target;
slot=2069;break;}
case 0x4c366: { next=0x4c368;
if(memcmp(g_rom+pc,"\x29\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2070;break;}
case 0x4c368: { next=0x4c36a;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2071;break;}
case 0x4c36a: { next=0x4c36e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c37au;
slot=2072;break;}
case 0x4c36e: { next=0x4c370;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2073;break;}
case 0x4c370: { next=0x4c374;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2074;break;}
case 0x4c374: { next=0x4c37a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2075;break;}
case 0x4c37a: { next=0x4c37c;
if(memcmp(g_rom+pc,"\x24\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[2]=value;
slot=2076;break;}
case 0x4c37c: { next=0x4c37e;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=2077;break;}
case 0x4c37e: { next=0x4c380;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2078;break;}
case 0x4c380: { next=0x4c384;
if(memcmp(g_rom+pc,"\x66\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&4)==0)?0x4c35eu:next;
slot=2079;break;}
case 0x4c384: { next=0x4c386;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2080;break;}
case 0x4c386: { next=0x4c38a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c396u;
slot=2081;break;}
case 0x4c38a: { next=0x4c38c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2082;break;}
case 0x4c38c: { next=0x4c390;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2083;break;}
case 0x4c390: { next=0x4c396;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2084;break;}
case 0x4c396: { next=0x4c39c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\xb0",6))return 0;
uint32_t value=0xb0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2085;break;}
case 0x4c39c: { next=0x4c3a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3a2u);
next=target;
slot=2086;break;}
case 0x4c3a2: { next=0x4c3a6;
if(memcmp(g_rom+pc,"\x61\x00\x29\x06",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3a6u);
next=target;
slot=2087;break;}
case 0x4c3a6: { next=0x4c3aa;
if(memcmp(g_rom+pc,"\x60\x00\x29\x56",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2088;break;}
case 0x4c3aa: { next=0x4c3b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3b0u);
next=target;
slot=2089;break;}
case 0x4c3b0: { next=0x4c3b4;
if(memcmp(g_rom+pc,"\x43\xfa\x2c\xac",4))return 0;
g_cpu.A[1]=0x4f05eu;
slot=2090;break;}
case 0x4c3b4: { next=0x4c3b6;
if(memcmp(g_rom+pc,"\x7e\x00",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[7],4);
slot=2091;break;}
case 0x4c3b6: { next=0x4c3ba;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2092;break;}
case 0x4c3ba: { next=0x4c3bc;
if(memcmp(g_rom+pc,"\xe5\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=2093;break;}
case 0x4c3bc: { next=0x4c3be;
if(memcmp(g_rom+pc,"\xd3\xc7",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[1]+=value;
slot=2094;break;}
case 0x4c3be: { next=0x4c3c0;
if(memcmp(g_rom+pc,"\x22\x51",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]=value;
slot=2095;break;}
case 0x4c3c0: { next=0x4c3c4;
if(memcmp(g_rom+pc,"\x21\x59\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=2096;break;}
case 0x4c3c4: { next=0x4c3c8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x36",4))return 0;
next=(1)?0x4c3fcu:next;
slot=2097;break;}
case 0x4c3c8: { next=0x4c3ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3ceu);
next=target;
slot=2098;break;}
case 0x4c3ce: { next=0x4c3d2;
if(memcmp(g_rom+pc,"\x43\xfa\x2c\x8e",4))return 0;
g_cpu.A[1]=0x4f05eu;
slot=2099;break;}
case 0x4c3d2: { next=0x4c3d4;
if(memcmp(g_rom+pc,"\x7e\x00",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[7],4);
slot=2100;break;}
case 0x4c3d4: { next=0x4c3d8;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2101;break;}
case 0x4c3d8: { next=0x4c3da;
if(memcmp(g_rom+pc,"\xe5\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=2102;break;}
case 0x4c3da: { next=0x4c3dc;
if(memcmp(g_rom+pc,"\xd3\xc7",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[1]+=value;
slot=2103;break;}
case 0x4c3dc: { next=0x4c3de;
if(memcmp(g_rom+pc,"\x22\x51",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]=value;
slot=2104;break;}
case 0x4c3de: { next=0x4c3e2;
if(memcmp(g_rom+pc,"\x21\x59\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=2105;break;}
case 0x4c3e2: { next=0x4c3e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3e8u);
next=target;
slot=2106;break;}
case 0x4c3e8: { next=0x4c3ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3eeu);
next=target;
slot=2107;break;}
case 0x4c3ee: { next=0x4c3f4;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xff\xff\x30",6))return 0;
uint32_t value=0xffffff30u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2108;break;}
case 0x4c3f4: { next=0x4c3f6;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=2109;break;}
case 0x4c3f6: { next=0x4c3fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c3fcu);
next=target;
slot=2110;break;}
case 0x4c3fc: { next=0x4c402;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c402u);
next=target;
slot=2111;break;}
case 0x4c402: { next=0x4c404;
if(memcmp(g_rom+pc,"\x29\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2112;break;}
case 0x4c404: { next=0x4c406;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2113;break;}
case 0x4c406: { next=0x4c408;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=2114;break;}
case 0x4c408: { next=0x4c40e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c40eu);
next=target;
slot=2115;break;}
case 0x4c40e: { next=0x4c416;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=2116;break;}
case 0x4c416: { next=0x4c41c;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x1e\x00\x48",6))return 0;
uint32_t value=0x1eu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=2117;break;}
case 0x4c41c: { next=0x4c422;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=2118;break;}
case 0x4c422: { next=0x4c424;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2119;break;}
case 0x4c424: { next=0x4c426;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2120;break;}
case 0x4c426: { next=0x4c42c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c42cu);
next=target;
slot=2121;break;}
case 0x4c42c: { next=0x4c432;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c432u);
next=target;
slot=2122;break;}
case 0x4c432: { next=0x4c438;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\x0c\x00\x3e",6))return 0;
uint32_t b=0xcu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=2123;break;}
case 0x4c438: { next=0x4c43a;
if(memcmp(g_rom+pc,"\x66\x0a",2))return 0;
next=((g_cpu.SR&4)==0)?0x4c444u:next;
slot=2124;break;}
case 0x4c444: { next=0x4c44a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c44au);
next=target;
slot=2125;break;}
case 0x4c44a: { next=0x4c44c;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2126;break;}
case 0x4c44c: { next=0x4c44e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=2127;break;}
case 0x4c44e: { next=0x4c452;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c45eu;
slot=2128;break;}
case 0x4c452: { next=0x4c454;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2129;break;}
case 0x4c454: { next=0x4c458;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2130;break;}
case 0x4c458: { next=0x4c45e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=2131;break;}
case 0x4c45e: { next=0x4c460;
if(memcmp(g_rom+pc,"\x59\x89",2))return 0;
g_cpu.A[1]-=4;
slot=2132;break;}
case 0x4c460: { next=0x4c466;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c466u);
next=target;
slot=2133;break;}
case 0x4c466: { next=0x4c468;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2134;break;}
case 0x4c468: { next=0x4c46e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c46eu);
next=target;
slot=2135;break;}
case 0x4c46e: { next=0x4c470;
if(memcmp(g_rom+pc,"\x51\x89",2))return 0;
g_cpu.A[1]-=8;
slot=2136;break;}
case 0x4c470: { next=0x4c472;
if(memcmp(g_rom+pc,"\xb5\xc9",2))return 0;
uint32_t raw=g_cpu.A[1] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[2];
render_arith(a,b,a-b,4,0,1);
slot=2137;break;}
case 0x4c472: { next=0x4c476;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x4c460u:next;
slot=2138;break;}
case 0x4c476: { next=0x4c478;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2139;break;}
case 0x4c478: { next=0x4c47c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c488u;
slot=2140;break;}
case 0x4c47c: { next=0x4c47e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2141;break;}
case 0x4c47e: { next=0x4c482;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2142;break;}
case 0x4c482: { next=0x4c488;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=2143;break;}
case 0x4c488: { next=0x4c48a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2144;break;}
case 0x4c48a: { next=0x4c48c;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=2145;break;}
case 0x4c48c: { next=0x4c48e;
if(memcmp(g_rom+pc,"\x74\x10",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[2],4);
slot=2146;break;}
case 0x4c48e: { next=0x4c492;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c49eu;
slot=2147;break;}
case 0x4c492: { next=0x4c494;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2148;break;}
case 0x4c494: { next=0x4c498;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2149;break;}
case 0x4c498: { next=0x4c49e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=2150;break;}
case 0x4c49e: { next=0x4c4a0;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2151;break;}
case 0x4c4a0: { next=0x4c4a2;
if(memcmp(g_rom+pc,"\x20\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[0]=value;
slot=2152;break;}
case 0x4c4a2: { next=0x4c4a6;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x50",4))return 0;
uint32_t value=0x50u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=2153;break;}
case 0x4c4a6: { next=0x4c4a8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2154;break;}
case 0x4c4a8: { next=0x4c4ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4aeu);
next=target;
slot=2155;break;}
case 0x4c4ae: { next=0x4c4b4;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xff\xe0\x00",6))return 0;
uint32_t value=0xffffe000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2156;break;}
case 0x4c4b4: { next=0x4c4b8;
if(memcmp(g_rom+pc,"\x21\x41\x00\x04",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=2157;break;}
case 0x4c4b8: { next=0x4c4be;
if(memcmp(g_rom+pc,"\x25\x68\x00\x0c\x00\x0c",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=2158;break;}
case 0x4c4be: { next=0x4c4c0;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=2159;break;}
case 0x4c4c0: { next=0x4c4c2;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2160;break;}
case 0x4c4c2: { next=0x4c4c6;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&4)==0)?0x4c4a6u:next;
slot=2161;break;}
case 0x4c4c6: { next=0x4c4c8;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2162;break;}
case 0x4c4c8: { next=0x4c4cc;
if(memcmp(g_rom+pc,"\x25\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=2163;break;}
case 0x4c4cc: { next=0x4c4d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4d2u);
next=target;
slot=2164;break;}
case 0x4c4d2: { next=0x4c4d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4d8u);
next=target;
slot=2165;break;}
case 0x4c4d8: { next=0x4c4de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4deu);
next=target;
slot=2166;break;}
case 0x4c4de: { next=0x4c4e0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2167;break;}
case 0x4c4e0: { next=0x4c4e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4e6u);
next=target;
slot=2168;break;}
case 0x4c4e6: { next=0x4c4ec;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x8c",6))return 0;
uint32_t value=0x8cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2169;break;}
case 0x4c4ec: { next=0x4c4f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4f2u);
next=target;
slot=2170;break;}
case 0x4c4f2: { next=0x4c4f4;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=2171;break;}
case 0x4c4f4: { next=0x4c4fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c4fau);
next=target;
slot=2172;break;}
case 0x4c4fa: { next=0x4c500;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2173;break;}
case 0x4c500: { next=0x4c506;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x89\xe6",6))return 0;
uint32_t value=0x289e6u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2174;break;}
case 0x4c506: { next=0x4c50c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c50cu);
next=target;
slot=2175;break;}
case 0x4c50c: { next=0x4c510;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c51cu;
slot=2176;break;}
case 0x4c510: { next=0x4c512;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2177;break;}
case 0x4c512: { next=0x4c516;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2178;break;}
case 0x4c516: { next=0x4c51c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2179;break;}
case 0x4c51c: { next=0x4c520;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2180;break;}
case 0x4c520: { next=0x4c526;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c526u);
next=target;
slot=2181;break;}
case 0x4c526: { next=0x4c528;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2182;break;}
case 0x4c528: { next=0x4c52e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c52eu);
next=target;
slot=2183;break;}
case 0x4c52e: { next=0x4c530;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2184;break;}
case 0x4c530: { next=0x4c534;
if(memcmp(g_rom+pc,"\x61\x00\x27\xd8",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c534u);
next=target;
slot=2185;break;}
case 0x4c534: { next=0x4c536;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2186;break;}
case 0x4c536: { next=0x4c53a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c546u;
slot=2187;break;}
case 0x4c53a: { next=0x4c53c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2188;break;}
case 0x4c53c: { next=0x4c540;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2189;break;}
case 0x4c540: { next=0x4c546;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2190;break;}
case 0x4c546: { next=0x4c54a;
if(memcmp(g_rom+pc,"\x61\x00\x27\xa6",4))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c54au);
next=target;
slot=2191;break;}
case 0x4c54a: { next=0x4c54c;
if(memcmp(g_rom+pc,"\x74\x00",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[2],4);
slot=2192;break;}
case 0x4c54c: { next=0x4c550;
if(memcmp(g_rom+pc,"\x2d\x82\x08\x14",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=2193;break;}
case 0x4c550: { next=0x4c552;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=2194;break;}
case 0x4c552: { next=0x4c558;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd6\x8e",6))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c558u);
next=target;
slot=2195;break;}
case 0x4c558: { next=0x4c55a;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=2196;break;}
case 0x4c55a: { next=0x4c55c;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=2197;break;}
case 0x4c55c: { next=0x4c55e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=2198;break;}
case 0x4c55e: { next=0x4c564;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c564u);
next=target;
slot=2199;break;}
case 0x4c564: { next=0x4c566;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2200;break;}
case 0x4c566: { next=0x4c56c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c56cu);
next=target;
slot=2201;break;}
case 0x4c56c: { next=0x4c576;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc5\xa6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c5a6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2202;break;}
case 0x4c576: { next=0x4c57c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c57cu);
next=target;
slot=2203;break;}
case 0x4c57c: { next=0x4c582;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\xc0",6))return 0;
uint32_t value=0xc0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2204;break;}
case 0x4c582: { next=0x4c588;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c588u);
next=target;
slot=2205;break;}
case 0x4c588: { next=0x4c58c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2206;break;}
case 0x4c58c: { next=0x4c58e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2207;break;}
case 0x4c58e: { next=0x4c592;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c59eu;
slot=2208;break;}
case 0x4c592: { next=0x4c594;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2209;break;}
case 0x4c594: { next=0x4c598;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2210;break;}
case 0x4c598: { next=0x4c59e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x28",6))return 0;
next=0x1c028u;
slot=2211;break;}
case 0x4c59e: { next=0x4c5a2;
if(memcmp(g_rom+pc,"\x61\x00\x27\x0a",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c5a2u);
next=target;
slot=2212;break;}
case 0x4c5a2: { next=0x4c5a6;
if(memcmp(g_rom+pc,"\x60\x00\x27\x5a",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2213;break;}
case 0x4c5a6: { next=0x4c5a8;
if(memcmp(g_rom+pc,"\x61\x50",2))return 0;
uint32_t target=0x4c5f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c5a8u);
next=target;
slot=2214;break;}
case 0x4c5a8: { next=0x4c5ac;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c5b8u;
slot=2215;break;}
case 0x4c5ac: { next=0x4c5ae;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2216;break;}
case 0x4c5ae: { next=0x4c5b2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2217;break;}
case 0x4c5b2: { next=0x4c5b8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc6\x32",6))return 0;
next=0x4c632u;
slot=2218;break;}
case 0x4c5b8: { next=0x4c5ba;
if(memcmp(g_rom+pc,"\x70\x48",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x48;
render_nz(g_cpu.D[0],4);
slot=2219;break;}
case 0x4c5ba: { next=0x4c5be;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c5cau;
slot=2220;break;}
case 0x4c5be: { next=0x4c5c0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2221;break;}
case 0x4c5c0: { next=0x4c5c4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2222;break;}
case 0x4c5c4: { next=0x4c5ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc6\x0c",6))return 0;
next=0x4c60cu;
slot=2223;break;}
case 0x4c5ca: { next=0x4c5cc;
if(memcmp(g_rom+pc,"\x70\x68",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x68;
render_nz(g_cpu.D[0],4);
slot=2224;break;}
case 0x4c5cc: { next=0x4c5d0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c5dcu;
slot=2225;break;}
case 0x4c5d0: { next=0x4c5d2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2226;break;}
case 0x4c5d2: { next=0x4c5d6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2227;break;}
case 0x4c5d6: { next=0x4c5dc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc6\x0c",6))return 0;
next=0x4c60cu;
slot=2228;break;}
case 0x4c5dc: { next=0x4c5e2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x90",6))return 0;
uint32_t value=0x90u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2229;break;}
case 0x4c5e2: { next=0x4c5e6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c5f2u;
slot=2230;break;}
case 0x4c5e6: { next=0x4c5e8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2231;break;}
case 0x4c5e8: { next=0x4c5ec;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2232;break;}
case 0x4c5ec: { next=0x4c5f2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc6\x0c",6))return 0;
next=0x4c60cu;
slot=2233;break;}
case 0x4c5f2: { next=0x4c5f8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=2234;break;}
case 0x4c5f8: { next=0x4c5fe;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0d\x00\x00",6))return 0;
uint32_t value=0xd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2235;break;}
case 0x4c5fe: { next=0x4c604;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2236;break;}
case 0x4c604: { next=0x4c60a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c60au);
next=target;
slot=2237;break;}
case 0x4c60a: { next=0x4c60c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=2238;break;}
case 0x4c60c: { next=0x4c610;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=2239;break;}
case 0x4c610: { next=0x4c616;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c616u);
next=target;
slot=2240;break;}
case 0x4c616: { next=0x4c61c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xc5\xf8",6))return 0;
uint32_t target=0x4c5f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c61cu);
next=target;
slot=2241;break;}
case 0x4c61c: { next=0x4c622;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xc3\xee",6))return 0;
uint32_t value=0x1c3eeu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2242;break;}
case 0x4c622: { next=0x4c628;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c628u);
next=target;
slot=2243;break;}
case 0x4c628: { next=0x4c62c;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x02",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2244;break;}
case 0x4c62c: { next=0x4c62e;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=2245;break;}
case 0x4c62e: { next=0x4c632;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=2246;break;}
case 0x4c632: { next=0x4c634;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2247;break;}
case 0x4c634: { next=0x4c63a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c63au);
next=target;
slot=2248;break;}
case 0x4c63a: { next=0x4c63e;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=2249;break;}
case 0x4c63e: { next=0x4c642;
if(memcmp(g_rom+pc,"\x32\x36\x18\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2250;break;}
case 0x4c642: { next=0x4c646;
if(memcmp(g_rom+pc,"\x30\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2251;break;}
case 0x4c646: { next=0x4c648;
if(memcmp(g_rom+pc,"\x92\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=2252;break;}
case 0x4c648: { next=0x4c64a;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x4c64cu:next;
slot=2253;break;}
case 0x4c64a: { next=0x4c64c;
if(memcmp(g_rom+pc,"\x44\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=2254;break;}
case 0x4c64c: { next=0x4c650;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x0a",4))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=2255;break;}
case 0x4c650: { next=0x4c654;
if(memcmp(g_rom+pc,"\x62\x00\xff\xe0",4))return 0;
next=((g_cpu.SR&5)==0)?0x4c632u:next;
slot=2256;break;}
case 0x4c654: { next=0x4c65e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc6\xac\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c6acu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2257;break;}
case 0x4c65e: { next=0x4c664;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c664u);
next=target;
slot=2258;break;}
case 0x4c664: { next=0x4c66a;
if(memcmp(g_rom+pc,"\x2d\xa8\x00\x08\x08\x52",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=2259;break;}
case 0x4c66a: { next=0x4c66c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=2260;break;}
case 0x4c66c: { next=0x4c670;
if(memcmp(g_rom+pc,"\x61\x00\x26\x9c",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c670u);
next=target;
slot=2261;break;}
case 0x4c670: { next=0x4c676;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xde\xa8",6))return 0;
uint32_t value=0x4dea8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2262;break;}
case 0x4c676: { next=0x4c67c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c67cu);
next=target;
slot=2263;break;}
case 0x4c67c: { next=0x4c67e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2264;break;}
case 0x4c67e: { next=0x4c684;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c684u);
next=target;
slot=2265;break;}
case 0x4c684: { next=0x4c68a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x6a",6))return 0;
uint32_t target=0x2d96au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c68au);
next=target;
slot=2266;break;}
case 0x4c68a: { next=0x4c68e;
if(memcmp(g_rom+pc,"\x65\x00\xff\xf0",4))return 0;
next=((g_cpu.SR&1)!=0)?0x4c67cu:next;
slot=2267;break;}
case 0x4c68e: { next=0x4c694;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c694u);
next=target;
slot=2268;break;}
case 0x4c694: { next=0x4c696;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2269;break;}
case 0x4c696: { next=0x4c69c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c69cu);
next=target;
slot=2270;break;}
case 0x4c69c: { next=0x4c69e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=2271;break;}
case 0x4c69e: { next=0x4c6a0;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=2272;break;}
case 0x4c6a0: { next=0x4c6a6;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2273;break;}
case 0x4c6a6: { next=0x4c6a8;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=2274;break;}
case 0x4c6a8: { next=0x4c6ac;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=2275;break;}
case 0x4c6ac: { next=0x4c6ae;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=2276;break;}
case 0x4c6ae: { next=0x4c6b2;
if(memcmp(g_rom+pc,"\x66\x00\x00\x90",4))return 0;
next=((g_cpu.SR&4)==0)?0x4c740u:next;
slot=2277;break;}
case 0x4c6b2: { next=0x4c6b8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[3]=value;
slot=2278;break;}
case 0x4c6b8: { next=0x4c6ba;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2279;break;}
case 0x4c6ba: { next=0x4c6c0;
if(memcmp(g_rom+pc,"\x22\x79\x00\xff\xc4\xc0",6))return 0;
uint32_t value=m68k_read32(0xffc4c0u);
g_cpu.A[1]=value;
slot=2280;break;}
case 0x4c6c0: { next=0x4c6c4;
if(memcmp(g_rom+pc,"\x2b\x49\x00\x5a",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (90)),(uint32_t)(value));
render_nz(value,4);
slot=2281;break;}
case 0x4c6c4: { next=0x4c6ca;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xed\xce",6))return 0;
uint32_t value=0x4edceu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2282;break;}
case 0x4c6ca: { next=0x4c6d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c6d0u);
next=target;
slot=2283;break;}
case 0x4c6d0: { next=0x4c6d4;
if(memcmp(g_rom+pc,"\x61\x00\x09\xc4",4))return 0;
uint32_t target=0x4d096u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c6d4u);
next=target;
slot=2284;break;}
case 0x4c6d4: { next=0x4c6da;
if(memcmp(g_rom+pc,"\x2e\x3c\x00\x04\xed\x7c",6))return 0;
uint32_t value=0x4ed7cu & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=2285;break;}
case 0x4c6da: { next=0x4c6de;
if(memcmp(g_rom+pc,"\x2a\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=2286;break;}
case 0x4c6de: { next=0x4c6e0;
if(memcmp(g_rom+pc,"\x58\x80",2))return 0;
uint32_t b=0x4u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=2287;break;}
case 0x4c6e0: { next=0x4c6e2;
if(memcmp(g_rom+pc,"\x4a\x85",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
render_nz(value,4);
slot=2288;break;}
case 0x4c6e2: { next=0x4c6e4;
if(memcmp(g_rom+pc,"\x67\x46",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4c72au:next;
slot=2289;break;}
case 0x4c6e4: { next=0x4c6e8;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=2290;break;}
case 0x4c6e8: { next=0x4c6ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c6eeu);
next=target;
slot=2291;break;}
case 0x4c6ee: { next=0x4c6f6;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=2292;break;}
case 0x4c6f6: { next=0x4c6fc;
if(memcmp(g_rom+pc,"\x11\x76\x78\x00\x00\x48",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=2293;break;}
case 0x4c6fc: { next=0x4c6fe;
if(memcmp(g_rom+pc,"\x52\x87",2))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[7]=value;
slot=2294;break;}
case 0x4c6fe: { next=0x4c704;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=2295;break;}
case 0x4c704: { next=0x4c708;
if(memcmp(g_rom+pc,"\x23\x48\x00\x04",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=2296;break;}
case 0x4c708: { next=0x4c70a;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2297;break;}
case 0x4c70a: { next=0x4c70c;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2298;break;}
case 0x4c70c: { next=0x4c70e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2299;break;}
case 0x4c70e: { next=0x4c714;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c714u);
next=target;
slot=2300;break;}
case 0x4c714: { next=0x4c718;
if(memcmp(g_rom+pc,"\x31\x4b\x00\x18",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=2301;break;}
case 0x4c718: { next=0x4c71a;
if(memcmp(g_rom+pc,"\x53\x8b",2))return 0;
g_cpu.A[3]-=1;
slot=2302;break;}
case 0x4c71a: { next=0x4c720;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c720u);
next=target;
slot=2303;break;}
case 0x4c720: { next=0x4c724;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2304;break;}
case 0x4c724: { next=0x4c72a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc6\xda",6))return 0;
next=0x4c6dau;
slot=2305;break;}
case 0x4c72a: { next=0x4c72c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2306;break;}
case 0x4c72c: { next=0x4c732;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c732u);
next=target;
slot=2307;break;}
case 0x4c732: { next=0x4c734;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=2308;break;}
case 0x4c734: { next=0x4c73a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c73au);
next=target;
slot=2309;break;}
case 0x4c73a: { next=0x4c740;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2310;break;}
case 0x4c740: { next=0x4c744;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x5a",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (90)));
g_cpu.A[0]=value;
slot=2311;break;}
case 0x4c744: { next=0x4c74a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2312;break;}
case 0x4c74a: { next=0x4c754;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc7\x6a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c76au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2313;break;}
case 0x4c754: { next=0x4c75a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c75au);
next=target;
slot=2314;break;}
case 0x4c75a: { next=0x4c760;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x52\x08\x14",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=2315;break;}
case 0x4c760: { next=0x4c766;
if(memcmp(g_rom+pc,"\x2b\x68\x00\x04\x00\x5a",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (4)));
m68k_write32((uint32_t)(g_cpu.A[5] + (90)),(uint32_t)(value));
render_nz(value,4);
slot=2316;break;}
case 0x4c766: { next=0x4c76a;
if(memcmp(g_rom+pc,"\x60\x00\x25\x9c",4))return 0;
next=(1)?0x4ed04u:next;
slot=2317;break;}
case 0x4c76a: { next=0x4c76c;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=2318;break;}
case 0x4c76c: { next=0x4c76e;
if(memcmp(g_rom+pc,"\xe2\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=2319;break;}
case 0x4c76e: { next=0x4c770;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2320;break;}
case 0x4c770: { next=0x4c774;
if(memcmp(g_rom+pc,"\x21\x4b\x00\x08",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=2321;break;}
case 0x4c774: { next=0x4c776;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=2322;break;}
case 0x4c776: { next=0x4c77c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=2323;break;}
case 0x4c77c: { next=0x4c780;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c78cu;
slot=2324;break;}
case 0x4c780: { next=0x4c782;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2325;break;}
case 0x4c782: { next=0x4c786;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2326;break;}
case 0x4c786: { next=0x4c78c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc7\xc4",6))return 0;
next=0x4c7c4u;
slot=2327;break;}
case 0x4c78c: { next=0x4c792;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c792u);
next=target;
slot=2328;break;}
case 0x4c792: { next=0x4c794;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=2329;break;}
case 0x4c794: { next=0x4c796;
if(memcmp(g_rom+pc,"\xe2\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=2330;break;}
case 0x4c796: { next=0x4c798;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2331;break;}
case 0x4c798: { next=0x4c79c;
if(memcmp(g_rom+pc,"\x21\x4b\x00\x08",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=2332;break;}
case 0x4c79c: { next=0x4c7a2;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2333;break;}
case 0x4c7a2: { next=0x4c7a8;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=2334;break;}
case 0x4c7a8: { next=0x4c7ac;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c7b8u;
slot=2335;break;}
case 0x4c7ac: { next=0x4c7ae;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2336;break;}
case 0x4c7ae: { next=0x4c7b2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2337;break;}
case 0x4c7b2: { next=0x4c7b8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc7\xc4",6))return 0;
next=0x4c7c4u;
slot=2338;break;}
case 0x4c7b8: { next=0x4c7be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c7beu);
next=target;
slot=2339;break;}
case 0x4c7be: { next=0x4c7c4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=2340;break;}
case 0x4ccb4: { next=0x4ccb8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ccc4u;
slot=2341;break;}
case 0x4ccb8: { next=0x4ccba;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2342;break;}
case 0x4ccba: { next=0x4ccbe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2343;break;}
case 0x4ccbe: { next=0x4ccc4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2344;break;}
case 0x4ccc4: { next=0x4ccc8;
if(memcmp(g_rom+pc,"\x61\x00\x1f\x18",4))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ccc8u);
next=target;
slot=2345;break;}
case 0x4ccc8: { next=0x4ccd2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xce\x16\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4ce16u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2346;break;}
case 0x4ccd2: { next=0x4ccd8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ccd8u);
next=target;
slot=2347;break;}
case 0x4ccd8: { next=0x4ccdc;
if(memcmp(g_rom+pc,"\x61\x00\x11\xe2",4))return 0;
uint32_t target=0x4debcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ccdcu);
next=target;
slot=2348;break;}
case 0x4ccdc: { next=0x4ccde;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2349;break;}
case 0x4ccde: { next=0x4cce0;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=2350;break;}
case 0x4cce0: { next=0x4cce2;
if(memcmp(g_rom+pc,"\x74\x0f",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[2],4);
slot=2351;break;}
case 0x4cce2: { next=0x4cce6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ccf2u;
slot=2352;break;}
case 0x4cce6: { next=0x4cce8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2353;break;}
case 0x4cce8: { next=0x4ccec;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2354;break;}
case 0x4ccec: { next=0x4ccf2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=2355;break;}
case 0x4ccf2: { next=0x4ccf8;
if(memcmp(g_rom+pc,"\x00\x68\x08\x00\x00\x1e",6))return 0;
uint32_t b=0x800u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2356;break;}
case 0x4ccf8: { next=0x4ccfa;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2357;break;}
case 0x4ccfa: { next=0x4cd00;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd00u);
next=target;
slot=2358;break;}
case 0x4cd00: { next=0x4cd06;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x8c",6))return 0;
uint32_t value=0x8cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2359;break;}
case 0x4cd06: { next=0x4cd0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd0cu);
next=target;
slot=2360;break;}
case 0x4cd0c: { next=0x4cd0e;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=2361;break;}
case 0x4cd0e: { next=0x4cd14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd14u);
next=target;
slot=2362;break;}
case 0x4cd14: { next=0x4cd1a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd1au);
next=target;
slot=2363;break;}
case 0x4cd1a: { next=0x4cd1c;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=2364;break;}
case 0x4cd1c: { next=0x4cd22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd22u);
next=target;
slot=2365;break;}
case 0x4cd22: { next=0x4cd28;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\x00",6))return 0;
uint32_t value=0x100u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2366;break;}
case 0x4cd28: { next=0x4cd2c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=2367;break;}
case 0x4cd2c: { next=0x4cd34;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=2368;break;}
case 0x4cd34: { next=0x4cd3c;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x02\x00\xe1\x00\x36",8))return 0;
uint32_t value=0x800200e1u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=2369;break;}
case 0x4cd3c: { next=0x4cd42;
if(memcmp(g_rom+pc,"\x0a\x68\x00\x08\x00\x1e",6))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a^b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2370;break;}
case 0x4cd42: { next=0x4cd48;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd48u);
next=target;
slot=2371;break;}
case 0x4cd48: { next=0x4cd4c;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=2372;break;}
case 0x4cd4c: { next=0x4cd4e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2373;break;}
case 0x4cd4e: { next=0x4cd54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd54u);
next=target;
slot=2374;break;}
case 0x4cd54: { next=0x4cd56;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2375;break;}
case 0x4cd56: { next=0x4cd5c;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xff\xff\x00",6))return 0;
uint32_t value=0xffffff00u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2376;break;}
case 0x4cd5c: { next=0x4cd62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd62u);
next=target;
slot=2377;break;}
case 0x4cd62: { next=0x4cd6c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xcd\xd2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4cdd2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2378;break;}
case 0x4cd6c: { next=0x4cd72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd72u);
next=target;
slot=2379;break;}
case 0x4cd72: { next=0x4cd78;
if(memcmp(g_rom+pc,"\x32\x79\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2380;break;}
case 0x4cd78: { next=0x4cd7c;
if(memcmp(g_rom+pc,"\x92\xfc\x00\xd0",4))return 0;
uint32_t value=0xd0u & 0xffffu;
g_cpu.A[1]-=(uint32_t)(int32_t)(int16_t)value;
slot=2381;break;}
case 0x4cd7c: { next=0x4cd82;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x14\x00\x00",6))return 0;
uint32_t value=0x140000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2382;break;}
case 0x4cd82: { next=0x4cd86;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=2383;break;}
case 0x4cd86: { next=0x4cd88;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2384;break;}
case 0x4cd88: { next=0x4cd8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd8eu);
next=target;
slot=2385;break;}
case 0x4cd8e: { next=0x4cd94;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\x2a",6))return 0;
uint32_t target=0x1c42au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cd94u);
next=target;
slot=2386;break;}
case 0x4cd94: { next=0x4cd96;
if(memcmp(g_rom+pc,"\xb0\x49",2))return 0;
uint32_t b=g_cpu.A[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=2387;break;}
case 0x4cd96: { next=0x4cd9a;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xee",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x4cd86u:next;
slot=2388;break;}
case 0x4cd9a: { next=0x4cda0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cda0u);
next=target;
slot=2389;break;}
case 0x4cda0: { next=0x4cda4;
if(memcmp(g_rom+pc,"\x31\x49\x00\x14",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=2390;break;}
case 0x4cda4: { next=0x4cda6;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=2391;break;}
case 0x4cda6: { next=0x4cdaa;
if(memcmp(g_rom+pc,"\x61\x00\x1f\x62",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdaau);
next=target;
slot=2392;break;}
case 0x4cdaa: { next=0x4cdac;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=2393;break;}
case 0x4cdac: { next=0x4cdb0;
if(memcmp(g_rom+pc,"\x61\x00\x1f\x5c",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdb0u);
next=target;
slot=2394;break;}
case 0x4cdb0: { next=0x4cdb6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xee",6))return 0;
uint32_t target=0x280eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdb6u);
next=target;
slot=2395;break;}
case 0x4cdb6: { next=0x4cdbc;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=2396;break;}
case 0x4cdbc: { next=0x4cdc2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdc2u);
next=target;
slot=2397;break;}
case 0x4cdc2: { next=0x4cdc4;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2398;break;}
case 0x4cdc4: { next=0x4cdca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdcau);
next=target;
slot=2399;break;}
case 0x4cdca: { next=0x4cdce;
if(memcmp(g_rom+pc,"\x61\x00\x1e\xde",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdceu);
next=target;
slot=2400;break;}
case 0x4cdce: { next=0x4cdd2;
if(memcmp(g_rom+pc,"\x60\x00\x1f\x34",4))return 0;
next=(1)?0x4ed04u:next;
slot=2401;break;}
case 0x4cdd2: { next=0x4cdd6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2402;break;}
case 0x4cdd6: { next=0x4cddc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cddcu);
next=target;
slot=2403;break;}
case 0x4cddc: { next=0x4cdde;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2404;break;}
case 0x4cdde: { next=0x4cde2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4cdeeu;
slot=2405;break;}
case 0x4cde2: { next=0x4cde4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2406;break;}
case 0x4cde4: { next=0x4cde8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2407;break;}
case 0x4cde8: { next=0x4cdee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2408;break;}
case 0x4cdee: { next=0x4cdf4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdf4u);
next=target;
slot=2409;break;}
case 0x4cdf4: { next=0x4cdfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cdfau);
next=target;
slot=2410;break;}
case 0x4cdfa: { next=0x4cdfc;
if(memcmp(g_rom+pc,"\x70\x21",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x21;
render_nz(g_cpu.D[0],4);
slot=2411;break;}
case 0x4cdfc: { next=0x4ce02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce02u);
next=target;
slot=2412;break;}
case 0x4ce02: { next=0x4ce04;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2413;break;}
case 0x4ce04: { next=0x4ce0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce0au);
next=target;
slot=2414;break;}
case 0x4ce0a: { next=0x4ce10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce10u);
next=target;
slot=2415;break;}
case 0x4ce10: { next=0x4ce16;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2416;break;}
case 0x4ce16: { next=0x4ce18;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2417;break;}
case 0x4ce18: { next=0x4ce1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce1eu);
next=target;
slot=2418;break;}
case 0x4ce1e: { next=0x4ce24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce24u);
next=target;
slot=2419;break;}
case 0x4ce24: { next=0x4ce26;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=2420;break;}
case 0x4ce26: { next=0x4ce2c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce2cu);
next=target;
slot=2421;break;}
case 0x4ce2c: { next=0x4ce30;
if(memcmp(g_rom+pc,"\x61\x00\x10\x7a",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce30u);
next=target;
slot=2422;break;}
case 0x4ce30: { next=0x4ce34;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x4b",4))return 0;
uint32_t value=0x4bu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2423;break;}
case 0x4ce34: { next=0x4ce3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce3au);
next=target;
slot=2424;break;}
case 0x4ce3a: { next=0x4ce3c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2425;break;}
case 0x4ce3c: { next=0x4ce3e;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=2426;break;}
case 0x4ce3e: { next=0x4ce40;
if(memcmp(g_rom+pc,"\x74\x09",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[2],4);
slot=2427;break;}
case 0x4ce40: { next=0x4ce44;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ce50u;
slot=2428;break;}
case 0x4ce44: { next=0x4ce46;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2429;break;}
case 0x4ce46: { next=0x4ce4a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2430;break;}
case 0x4ce4a: { next=0x4ce50;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=2431;break;}
case 0x4ce50: { next=0x4ce56;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2432;break;}
case 0x4d0d6: { next=0x4d0da;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d0e6u;
slot=2433;break;}
case 0x4d0da: { next=0x4d0dc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2434;break;}
case 0x4d0dc: { next=0x4d0e0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2435;break;}
case 0x4d0e0: { next=0x4d0e6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2436;break;}
case 0x4d0e6: { next=0x4d0ec;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x00\x0a",6))return 0;
uint32_t value=0x5000au & 0xffffffffu;
g_cpu.A[1]=value;
slot=2437;break;}
case 0x4d0ec: { next=0x4d0f0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d0fcu;
slot=2438;break;}
case 0x4d0f0: { next=0x4d0f2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2439;break;}
case 0x4d0f2: { next=0x4d0f6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2440;break;}
case 0x4d0f6: { next=0x4d0fc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=2441;break;}
case 0x4d0fc: { next=0x4d106;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe3\x14\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e314u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2442;break;}
case 0x4d106: { next=0x4d10c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d10cu);
next=target;
slot=2443;break;}
case 0x4d10c: { next=0x4d10e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2444;break;}
case 0x4d10e: { next=0x4d114;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d114u);
next=target;
slot=2445;break;}
case 0x4d114: { next=0x4d11a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d11au);
next=target;
slot=2446;break;}
case 0x4d11a: { next=0x4d11c;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=2447;break;}
case 0x4d11c: { next=0x4d122;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d122u);
next=target;
slot=2448;break;}
case 0x4d122: { next=0x4d128;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[1]=value;
slot=2449;break;}
case 0x4d128: { next=0x4d12e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d12eu);
next=target;
slot=2450;break;}
case 0x4d12e: { next=0x4d130;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2451;break;}
case 0x4d130: { next=0x4d134;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d140u;
slot=2452;break;}
case 0x4d134: { next=0x4d136;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2453;break;}
case 0x4d136: { next=0x4d13a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2454;break;}
case 0x4d13a: { next=0x4d140;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2455;break;}
case 0x4d140: { next=0x4d146;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2456;break;}
case 0x4d146: { next=0x4d14c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d14cu);
next=target;
slot=2457;break;}
case 0x4d14c: { next=0x4d150;
if(memcmp(g_rom+pc,"\x61\x00\x1b\x5c",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d150u);
next=target;
slot=2458;break;}
case 0x4d150: { next=0x4d154;
if(memcmp(g_rom+pc,"\x60\x00\x1b\xac",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2459;break;}
case 0x4d154: { next=0x4d158;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d164u;
slot=2460;break;}
case 0x4d158: { next=0x4d15a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2461;break;}
case 0x4d15a: { next=0x4d15e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2462;break;}
case 0x4d15e: { next=0x4d164;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2463;break;}
case 0x4d164: { next=0x4d168;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2464;break;}
case 0x4d168: { next=0x4d16c;
if(memcmp(g_rom+pc,"\x61\x00\x1b\xa6",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d16cu);
next=target;
slot=2465;break;}
case 0x4d16c: { next=0x4d172;
if(memcmp(g_rom+pc,"\x0a\x68\x00\x08\x00\x1e",6))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a^b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2466;break;}
case 0x4d172: { next=0x4d17c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd1\xee\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d1eeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2467;break;}
case 0x4d17c: { next=0x4d182;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d182u);
next=target;
slot=2468;break;}
case 0x4d182: { next=0x4d184;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2469;break;}
case 0x4d184: { next=0x4d18a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d18au);
next=target;
slot=2470;break;}
case 0x4d18a: { next=0x4d18c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2471;break;}
case 0x4d18c: { next=0x4d190;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d19cu;
slot=2472;break;}
case 0x4d190: { next=0x4d192;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2473;break;}
case 0x4d192: { next=0x4d196;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2474;break;}
case 0x4d196: { next=0x4d19c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2475;break;}
case 0x4d19c: { next=0x4d19e;
if(memcmp(g_rom+pc,"\x70\x42",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x42;
render_nz(g_cpu.D[0],4);
slot=2476;break;}
case 0x4d19e: { next=0x4d1a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1a4u);
next=target;
slot=2477;break;}
case 0x4d1a4: { next=0x4d1ae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd2\x24\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d224u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2478;break;}
case 0x4d1ae: { next=0x4d1b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1b4u);
next=target;
slot=2479;break;}
case 0x4d1b4: { next=0x4d1b6;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2480;break;}
case 0x4d1b6: { next=0x4d1ba;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d1c6u;
slot=2481;break;}
case 0x4d1ba: { next=0x4d1bc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2482;break;}
case 0x4d1bc: { next=0x4d1c0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2483;break;}
case 0x4d1c0: { next=0x4d1c6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2484;break;}
case 0x4d1c6: { next=0x4d1c8;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2485;break;}
case 0x4d1c8: { next=0x4d1ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1ceu);
next=target;
slot=2486;break;}
case 0x4d1ce: { next=0x4d1d2;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2487;break;}
case 0x4d1d2: { next=0x4d1d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1d8u);
next=target;
slot=2488;break;}
case 0x4d1d8: { next=0x4d1de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1deu);
next=target;
slot=2489;break;}
case 0x4d1de: { next=0x4d1e0;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=2490;break;}
case 0x4d1e0: { next=0x4d1e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1e6u);
next=target;
slot=2491;break;}
case 0x4d1e6: { next=0x4d1ea;
if(memcmp(g_rom+pc,"\x61\x00\x1a\xc2",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1eau);
next=target;
slot=2492;break;}
case 0x4d1ea: { next=0x4d1ee;
if(memcmp(g_rom+pc,"\x60\x00\x1b\x12",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2493;break;}
case 0x4d1ee: { next=0x4d1f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x24",6))return 0;
uint32_t target=0x28b24u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d1f4u);
next=target;
slot=2494;break;}
case 0x4d1f4: { next=0x4d1fa;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2495;break;}
case 0x4d1fa: { next=0x4d200;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d200u);
next=target;
slot=2496;break;}
case 0x4d200: { next=0x4d202;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2497;break;}
case 0x4d202: { next=0x4d208;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d208u);
next=target;
slot=2498;break;}
case 0x4d208: { next=0x4d20e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d20eu);
next=target;
slot=2499;break;}
case 0x4d20e: { next=0x4d214;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x7e",6))return 0;
uint32_t b=0x7eu & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=2500;break;}
case 0x4d214: { next=0x4d218;
if(memcmp(g_rom+pc,"\x65\x00\xff\xea",4))return 0;
next=((g_cpu.SR&1)!=0)?0x4d200u:next;
slot=2501;break;}
case 0x4d218: { next=0x4d21e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d21eu);
next=target;
slot=2502;break;}
case 0x4d21e: { next=0x4d224;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2503;break;}
case 0x4d224: { next=0x4d228;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x82",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d228u);
next=target;
slot=2504;break;}
case 0x4d228: { next=0x4d22e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d22eu);
next=target;
slot=2505;break;}
case 0x4d22e: { next=0x4d230;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=2506;break;}
case 0x4d230: { next=0x4d236;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d236u);
next=target;
slot=2507;break;}
case 0x4d236: { next=0x4d238;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=2508;break;}
case 0x4d238: { next=0x4d23e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d23eu);
next=target;
slot=2509;break;}
case 0x4d23e: { next=0x4d244;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x05\x00\x20",6))return 0;
uint32_t value=0x50020u & 0xffffffffu;
g_cpu.A[3]=value;
slot=2510;break;}
case 0x4d244: { next=0x4d24a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d24au);
next=target;
slot=2511;break;}
case 0x4d24a: { next=0x4d24e;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2512;break;}
case 0x4d24e: { next=0x4d252;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=2513;break;}
case 0x4d252: { next=0x4d254;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2514;break;}
case 0x4d254: { next=0x4d258;
if(memcmp(g_rom+pc,"\x31\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=2515;break;}
case 0x4d258: { next=0x4d25c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2516;break;}
case 0x4d25c: { next=0x4d262;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d262u);
next=target;
slot=2517;break;}
case 0x4d262: { next=0x4d266;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2518;break;}
case 0x4d266: { next=0x4d26a;
if(memcmp(g_rom+pc,"\x31\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=2519;break;}
case 0x4d26a: { next=0x4d270;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d270u);
next=target;
slot=2520;break;}
case 0x4d270: { next=0x4d272;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2521;break;}
case 0x4d272: { next=0x4d278;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x28",6))return 0;
uint32_t value=0x28u & 0xffffffffu;
g_cpu.A[2]=value;
slot=2522;break;}
case 0x4d278: { next=0x4d27a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2523;break;}
case 0x4d27a: { next=0x4d280;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d280u);
next=target;
slot=2524;break;}
case 0x4d280: { next=0x4d286;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d286u);
next=target;
slot=2525;break;}
case 0x4d286: { next=0x4d288;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=2526;break;}
case 0x4d288: { next=0x4d28a;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2527;break;}
case 0x4d28a: { next=0x4d28e;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x4d278u:next;
slot=2528;break;}
case 0x4d28e: { next=0x4d294;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d294u);
next=target;
slot=2529;break;}
case 0x4d294: { next=0x4d29a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d29au);
next=target;
slot=2530;break;}
case 0x4d29a: { next=0x4d29c;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=2531;break;}
case 0x4d29c: { next=0x4d2a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d2a2u);
next=target;
slot=2532;break;}
case 0x4d2a2: { next=0x4d2a4;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=2533;break;}
case 0x4d2a4: { next=0x4d2aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d2aau);
next=target;
slot=2534;break;}
case 0x4d2aa: { next=0x4d2ae;
if(memcmp(g_rom+pc,"\x60\x00\x1a\x58",4))return 0;
next=(1)?0x4ed04u:next;
slot=2535;break;}
case 0x4d84e: { next=0x4d852;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d85eu;
slot=2536;break;}
case 0x4d852: { next=0x4d854;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2537;break;}
case 0x4d854: { next=0x4d858;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2538;break;}
case 0x4d858: { next=0x4d85e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2539;break;}
case 0x4d85e: { next=0x4d862;
if(memcmp(g_rom+pc,"\x61\x00\x13\x7e",4))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d862u);
next=target;
slot=2540;break;}
case 0x4d862: { next=0x4d866;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2541;break;}
case 0x4d866: { next=0x4d86c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d86cu);
next=target;
slot=2542;break;}
case 0x4d86c: { next=0x4d870;
if(memcmp(g_rom+pc,"\x61\x00\x14\x80",4))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d870u);
next=target;
slot=2543;break;}
case 0x4d870: { next=0x4d874;
if(memcmp(g_rom+pc,"\x61\x00\x14\x70",4))return 0;
uint32_t target=0x4ece2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d874u);
next=target;
slot=2544;break;}
case 0x4d874: { next=0x4d878;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x31",4))return 0;
uint32_t value=0x31u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=2545;break;}
case 0x4d878: { next=0x4d87e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x10",6))return 0;
uint32_t target=0x29910u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d87eu);
next=target;
slot=2546;break;}
case 0x4d87e: { next=0x4d884;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x20",6))return 0;
uint32_t target=0x1b920u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d884u);
next=target;
slot=2547;break;}
case 0x4d884: { next=0x4d88a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d88au);
next=target;
slot=2548;break;}
case 0x4d88a: { next=0x4d88c;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2549;break;}
case 0x4d88c: { next=0x4d892;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d892u);
next=target;
slot=2550;break;}
case 0x4d892: { next=0x4d898;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d898u);
next=target;
slot=2551;break;}
case 0x4d898: { next=0x4d89c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x40",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[7]=base;
slot=2552;break;}
case 0x4d89c: { next=0x4d8a0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2553;break;}
case 0x4d8a0: { next=0x4d8a6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xbc\xa4",6))return 0;
uint32_t value=0x1bca4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2554;break;}
case 0x4d8a6: { next=0x4d8ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d8acu);
next=target;
slot=2555;break;}
case 0x4d8ac: { next=0x4d8ae;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=2556;break;}
case 0x4d8ae: { next=0x4d8b4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xbd\x38",6))return 0;
uint32_t value=0x1bd38u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2557;break;}
case 0x4d8b4: { next=0x4d8ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d8bau);
next=target;
slot=2558;break;}
case 0x4d8ba: { next=0x4d8be;
if(memcmp(g_rom+pc,"\x4c\xdf\x02\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2559;break;}
case 0x4d8be: { next=0x4d8c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x72",6))return 0;
uint32_t target=0x29772u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d8c4u);
next=target;
slot=2560;break;}
case 0x4d8c4: { next=0x4d8c8;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=2561;break;}
case 0x4d8c8: { next=0x4d8ce;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2562;break;}
case 0x4d8ce: { next=0x4d8d2;
if(memcmp(g_rom+pc,"\x04\x40\x01\x20",4))return 0;
uint32_t b=0x120u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=2563;break;}
case 0x4d8d2: { next=0x4d8d6;
if(memcmp(g_rom+pc,"\x35\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=2564;break;}
case 0x4d8d6: { next=0x4d8d8;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2565;break;}
case 0x4d8d8: { next=0x4d8de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d8deu);
next=target;
slot=2566;break;}
case 0x4d8de: { next=0x4d8e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d8e4u);
next=target;
slot=2567;break;}
case 0x4d8e4: { next=0x4d8ea;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x10",6))return 0;
uint32_t value=0xa0010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=2568;break;}
case 0x4d8ea: { next=0x4d8f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d8f0u);
next=target;
slot=2569;break;}
case 0x4d8f0: { next=0x4d8fa;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd9\xf4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d9f4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2570;break;}
case 0x4d8fa: { next=0x4d900;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d900u);
next=target;
slot=2571;break;}
case 0x4d900: { next=0x4d902;
if(memcmp(g_rom+pc,"\x59\x89",2))return 0;
g_cpu.A[1]-=4;
slot=2572;break;}
case 0x4d902: { next=0x4d904;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=2573;break;}
case 0x4d904: { next=0x4d906;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2574;break;}
case 0x4d906: { next=0x4d90a;
if(memcmp(g_rom+pc,"\x61\x00\x00\xaa",4))return 0;
uint32_t target=0x4d9b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d90au);
next=target;
slot=2575;break;}
case 0x4d90a: { next=0x4d90e;
if(memcmp(g_rom+pc,"\x61\x00\x00\xa6",4))return 0;
uint32_t target=0x4d9b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d90eu);
next=target;
slot=2576;break;}
case 0x4d90e: { next=0x4d910;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2577;break;}
case 0x4d910: { next=0x4d914;
if(memcmp(g_rom+pc,"\x61\x00\x00\xa0",4))return 0;
uint32_t target=0x4d9b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d914u);
next=target;
slot=2578;break;}
case 0x4d914: { next=0x4d918;
if(memcmp(g_rom+pc,"\x61\x00\x00\x9c",4))return 0;
uint32_t target=0x4d9b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d918u);
next=target;
slot=2579;break;}
case 0x4d918: { next=0x4d91a;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2580;break;}
case 0x4d91a: { next=0x4d91e;
if(memcmp(g_rom+pc,"\x61\x00\x00\x96",4))return 0;
uint32_t target=0x4d9b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d91eu);
next=target;
slot=2581;break;}
case 0x4d91e: { next=0x4d922;
if(memcmp(g_rom+pc,"\x61\x00\x00\x92",4))return 0;
uint32_t target=0x4d9b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d922u);
next=target;
slot=2582;break;}
case 0x4d922: { next=0x4d924;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=2583;break;}
case 0x4d924: { next=0x4d92a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d92au);
next=target;
slot=2584;break;}
case 0x4d92a: { next=0x4d92c;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=2585;break;}
case 0x4d92c: { next=0x4d932;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d932u);
next=target;
slot=2586;break;}
case 0x4d932: { next=0x4d934;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=2587;break;}
case 0x4d934: { next=0x4d93a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d93au);
next=target;
slot=2588;break;}
case 0x4d93a: { next=0x4d940;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=2589;break;}
case 0x4d940: { next=0x4d946;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d946u);
next=target;
slot=2590;break;}
case 0x4d946: { next=0x4d950;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xda\x1c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4da1cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2591;break;}
case 0x4d950: { next=0x4d956;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d956u);
next=target;
slot=2592;break;}
case 0x4d956: { next=0x4d95a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2593;break;}
case 0x4d95a: { next=0x4d960;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d960u);
next=target;
slot=2594;break;}
case 0x4d960: { next=0x4d966;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d966u);
next=target;
slot=2595;break;}
case 0x4d966: { next=0x4d968;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2596;break;}
case 0x4d968: { next=0x4d96c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d978u;
slot=2597;break;}
case 0x4d96c: { next=0x4d96e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2598;break;}
case 0x4d96e: { next=0x4d972;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2599;break;}
case 0x4d972: { next=0x4d978;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2600;break;}
case 0x4d978: { next=0x4d97a;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=2601;break;}
case 0x4d97a: { next=0x4d980;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d980u);
next=target;
slot=2602;break;}
case 0x4d980: { next=0x4d984;
if(memcmp(g_rom+pc,"\x61\x00\x13\x28",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d984u);
next=target;
slot=2603;break;}
case 0x4d984: { next=0x4d988;
if(memcmp(g_rom+pc,"\x60\x00\x13\x78",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2604;break;}
case 0x4d9b2: { next=0x4d9b6;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2605;break;}
case 0x4d9b6: { next=0x4d9bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d9bcu);
next=target;
slot=2606;break;}
case 0x4d9bc: { next=0x4d9be;
if(memcmp(g_rom+pc,"\x74\x03",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[2],4);
slot=2607;break;}
case 0x4d9be: { next=0x4d9c0;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2608;break;}
case 0x4d9c0: { next=0x4d9c2;
if(memcmp(g_rom+pc,"\x61\x18",2))return 0;
uint32_t target=0x4d9dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d9c2u);
next=target;
slot=2609;break;}
case 0x4d9c2: { next=0x4d9c4;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2610;break;}
case 0x4d9c4: { next=0x4d9ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d9cau);
next=target;
slot=2611;break;}
case 0x4d9ca: { next=0x4d9cc;
if(memcmp(g_rom+pc,"\x74\xfd",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xfd;
render_nz(g_cpu.D[2],4);
slot=2612;break;}
case 0x4d9cc: { next=0x4d9ce;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2613;break;}
case 0x4d9ce: { next=0x4d9d0;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0x4d9dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d9d0u);
next=target;
slot=2614;break;}
case 0x4d9d0: { next=0x4d9d2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2615;break;}
case 0x4d9d2: { next=0x4d9d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d9d8u);
next=target;
slot=2616;break;}
case 0x4d9d8: { next=0x4d9da;
if(memcmp(g_rom+pc,"\x4e\xd2",2))return 0;
next=(uint32_t)(g_cpu.A[2] + (0));
slot=2617;break;}
case 0x4d9da: { next=0x4d9de;
if(memcmp(g_rom+pc,"\x32\x36\x08\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2618;break;}
case 0x4d9de: { next=0x4d9e0;
if(memcmp(g_rom+pc,"\xd2\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=2619;break;}
case 0x4d9e0: { next=0x4d9e4;
if(memcmp(g_rom+pc,"\x3d\x81\x08\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=2620;break;}
case 0x4d9e4: { next=0x4d9e8;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=2621;break;}
case 0x4d9e8: { next=0x4d9ec;
if(memcmp(g_rom+pc,"\x32\x36\x08\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2622;break;}
case 0x4d9ec: { next=0x4d9ee;
if(memcmp(g_rom+pc,"\xd2\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=2623;break;}
case 0x4d9ee: { next=0x4d9f2;
if(memcmp(g_rom+pc,"\x3d\x81\x08\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=2624;break;}
case 0x4d9f2: { next=0x4d9f4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=2625;break;}
case 0x4d9f4: { next=0x4d9fc;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x04\x00\xcb\x00\x36",8))return 0;
uint32_t value=0x800400cbu & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=2626;break;}
case 0x4d9fc: { next=0x4da02;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2627;break;}
case 0x4da02: { next=0x4da06;
if(memcmp(g_rom+pc,"\x04\x40\x00\xc0",4))return 0;
uint32_t b=0xc0u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=2628;break;}
case 0x4da06: { next=0x4da0a;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=2629;break;}
case 0x4da0a: { next=0x4da0e;
if(memcmp(g_rom+pc,"\x10\x3c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=2630;break;}
case 0x4da0e: { next=0x4da12;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2631;break;}
case 0x4da12: { next=0x4da18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4da18u);
next=target;
slot=2632;break;}
case 0x4da18: { next=0x4da1c;
if(memcmp(g_rom+pc,"\x60\x00\x12\xea",4))return 0;
next=(1)?0x4ed04u:next;
slot=2633;break;}
case 0x4da1c: { next=0x4da22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4da22u);
next=target;
slot=2634;break;}
case 0x4da22: { next=0x4da24;
if(memcmp(g_rom+pc,"\x70\x2d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2d;
render_nz(g_cpu.D[0],4);
slot=2635;break;}
case 0x4da24: { next=0x4da2a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4da2au);
next=target;
slot=2636;break;}
case 0x4da2a: { next=0x4da30;
if(memcmp(g_rom+pc,"\x11\x68\x00\x47\x00\x46",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (71)));
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=2637;break;}
case 0x4da30: { next=0x4da36;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x04\xda\xe0",6))return 0;
g_cpu.A[1]=0x4dae0u;
slot=2638;break;}
case 0x4da36: { next=0x4da38;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2639;break;}
case 0x4da38: { next=0x4da3c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4da48u;
slot=2640;break;}
case 0x4da3c: { next=0x4da3e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2641;break;}
case 0x4da3e: { next=0x4da42;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2642;break;}
case 0x4da42: { next=0x4da48;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2643;break;}
case 0x4da48: { next=0x4da4e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x00",6))return 0;
uint32_t value=0x100u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2644;break;}
case 0x4da4e: { next=0x4da58;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xda\x82\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4da82u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2645;break;}
case 0x4da58: { next=0x4da5e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4da5eu);
next=target;
slot=2646;break;}
case 0x4da5e: { next=0x4da60;
if(memcmp(g_rom+pc,"\x70\x21",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x21;
render_nz(g_cpu.D[0],4);
slot=2647;break;}
case 0x4da60: { next=0x4da66;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4da66u);
next=target;
slot=2648;break;}
case 0x4da66: { next=0x4da6c;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x04\xda\xf4",6))return 0;
g_cpu.A[1]=0x4daf4u;
slot=2649;break;}
case 0x4da6c: { next=0x4da6e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2650;break;}
case 0x4da6e: { next=0x4da72;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4da7eu;
slot=2651;break;}
case 0x4da72: { next=0x4da74;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2652;break;}
case 0x4da74: { next=0x4da78;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2653;break;}
case 0x4da78: { next=0x4da7e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2654;break;}
case 0x4da7e: { next=0x4da82;
if(memcmp(g_rom+pc,"\x60\x00\x12\x84",4))return 0;
next=(1)?0x4ed04u:next;
slot=2655;break;}
case 0x4da82: { next=0x4da84;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2656;break;}
case 0x4da84: { next=0x4da8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4da8au);
next=target;
slot=2657;break;}
case 0x4da8a: { next=0x4da8c;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=2658;break;}
case 0x4da8c: { next=0x4da94;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=2659;break;}
case 0x4da94: { next=0x4da9a;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x28\x00\x48",6))return 0;
uint32_t value=0x28u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=2660;break;}
case 0x4da9a: { next=0x4daa0;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=2661;break;}
case 0x4daa0: { next=0x4daa6;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=2662;break;}
case 0x4daa6: { next=0x4daac;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=2663;break;}
case 0x4daac: { next=0x4dab2;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x18\x00\x18",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (24)));
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=2664;break;}
case 0x4dab2: { next=0x4dab6;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2665;break;}
case 0x4dab6: { next=0x4daba;
if(memcmp(g_rom+pc,"\x0a\x40\x00\x08",4))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a^b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2666;break;}
case 0x4daba: { next=0x4dabe;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2667;break;}
case 0x4dabe: { next=0x4dac4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dac4u);
next=target;
slot=2668;break;}
case 0x4dac4: { next=0x4daca;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x04\xda\xf4",6))return 0;
g_cpu.A[1]=0x4daf4u;
slot=2669;break;}
case 0x4daca: { next=0x4dacc;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2670;break;}
case 0x4dacc: { next=0x4dad0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dadcu;
slot=2671;break;}
case 0x4dad0: { next=0x4dad2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2672;break;}
case 0x4dad2: { next=0x4dad6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2673;break;}
case 0x4dad6: { next=0x4dadc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2674;break;}
case 0x4dadc: { next=0x4dae0;
if(memcmp(g_rom+pc,"\x60\x00\x12\x26",4))return 0;
next=(1)?0x4ed04u:next;
slot=2675;break;}
case 0x4db04: { next=0x4db08;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4db14u;
slot=2676;break;}
case 0x4db08: { next=0x4db0a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2677;break;}
case 0x4db0a: { next=0x4db0e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2678;break;}
case 0x4db0e: { next=0x4db14;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2679;break;}
case 0x4db14: { next=0x4db18;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2680;break;}
case 0x4db18: { next=0x4db1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db1eu);
next=target;
slot=2681;break;}
case 0x4db1e: { next=0x4db20;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=2682;break;}
case 0x4db20: { next=0x4db24;
if(memcmp(g_rom+pc,"\x61\x00\x11\xe8",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db24u);
next=target;
slot=2683;break;}
case 0x4db24: { next=0x4db26;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2684;break;}
case 0x4db26: { next=0x4db2a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4db36u;
slot=2685;break;}
case 0x4db2a: { next=0x4db2c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2686;break;}
case 0x4db2c: { next=0x4db30;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2687;break;}
case 0x4db30: { next=0x4db36;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2688;break;}
case 0x4db36: { next=0x4db40;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xdb\x78\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4db78u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2689;break;}
case 0x4db40: { next=0x4db46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db46u);
next=target;
slot=2690;break;}
case 0x4db46: { next=0x4db4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\xfc",6))return 0;
uint32_t target=0x28afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db4cu);
next=target;
slot=2691;break;}
case 0x4db4c: { next=0x4db50;
if(memcmp(g_rom+pc,"\x61\x00\x03\x6e",4))return 0;
uint32_t target=0x4debcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db50u);
next=target;
slot=2692;break;}
case 0x4db50: { next=0x4db52;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2693;break;}
case 0x4db52: { next=0x4db56;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4db62u;
slot=2694;break;}
case 0x4db56: { next=0x4db58;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2695;break;}
case 0x4db58: { next=0x4db5c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2696;break;}
case 0x4db5c: { next=0x4db62;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2697;break;}
case 0x4db62: { next=0x4db68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db68u);
next=target;
slot=2698;break;}
case 0x4db68: { next=0x4db6a;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=2699;break;}
case 0x4db6a: { next=0x4db70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db70u);
next=target;
slot=2700;break;}
case 0x4db70: { next=0x4db74;
if(memcmp(g_rom+pc,"\x61\x00\x11\x38",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db74u);
next=target;
slot=2701;break;}
case 0x4db74: { next=0x4db78;
if(memcmp(g_rom+pc,"\x60\x00\x11\x88",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2702;break;}
case 0x4db78: { next=0x4db7a;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=2703;break;}
case 0x4db7a: { next=0x4db80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db80u);
next=target;
slot=2704;break;}
case 0x4db80: { next=0x4db86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db86u);
next=target;
slot=2705;break;}
case 0x4db86: { next=0x4db8a;
if(memcmp(g_rom+pc,"\x61\x00\x03\x20",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db8au);
next=target;
slot=2706;break;}
case 0x4db8a: { next=0x4db90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4d\xf2",6))return 0;
uint32_t target=0x14df2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db90u);
next=target;
slot=2707;break;}
case 0x4db90: { next=0x4db94;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x4a",4))return 0;
uint32_t value=0x4au & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2708;break;}
case 0x4db94: { next=0x4db9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4db9au);
next=target;
slot=2709;break;}
case 0x4db9a: { next=0x4db9c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2710;break;}
case 0x4db9c: { next=0x4db9e;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=2711;break;}
case 0x4db9e: { next=0x4dba0;
if(memcmp(g_rom+pc,"\x74\x0a",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[2],4);
slot=2712;break;}
case 0x4dba0: { next=0x4dba4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dbb0u;
slot=2713;break;}
case 0x4dba4: { next=0x4dba6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2714;break;}
case 0x4dba6: { next=0x4dbaa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2715;break;}
case 0x4dbaa: { next=0x4dbb0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=2716;break;}
case 0x4dbb0: { next=0x4dbb2;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2717;break;}
case 0x4dbb2: { next=0x4dbb6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dbc2u;
slot=2718;break;}
case 0x4dbb6: { next=0x4dbb8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2719;break;}
case 0x4dbb8: { next=0x4dbbc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2720;break;}
case 0x4dbbc: { next=0x4dbc2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2721;break;}
case 0x4dbc2: { next=0x4dbc8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x10",6))return 0;
uint32_t value=0xa0010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=2722;break;}
case 0x4dbc8: { next=0x4dbce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dbceu);
next=target;
slot=2723;break;}
case 0x4dbce: { next=0x4dbd0;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2724;break;}
case 0x4dbd0: { next=0x4dbd6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dbd6u);
next=target;
slot=2725;break;}
case 0x4dbd6: { next=0x4dbd8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2726;break;}
case 0x4dbd8: { next=0x4dbde;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dbdeu);
next=target;
slot=2727;break;}
case 0x4dbde: { next=0x4dbe2;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2728;break;}
case 0x4dbe2: { next=0x4dbe8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x38",6))return 0;
uint32_t target=0x29938u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dbe8u);
next=target;
slot=2729;break;}
case 0x4dbe8: { next=0x4dbea;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=2730;break;}
case 0x4dbea: { next=0x4dbee;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2731;break;}
case 0x4dbee: { next=0x4dbf4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dbf4u);
next=target;
slot=2732;break;}
case 0x4dbf4: { next=0x4dbfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dbfau);
next=target;
slot=2733;break;}
case 0x4dbfa: { next=0x4dc00;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x80\x00",6))return 0;
uint32_t value=0x18000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2734;break;}
case 0x4dc00: { next=0x4dc06;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dc06u);
next=target;
slot=2735;break;}
case 0x4dc06: { next=0x4dc08;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2736;break;}
case 0x4dc08: { next=0x4dc0c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dc18u;
slot=2737;break;}
case 0x4dc0c: { next=0x4dc0e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2738;break;}
case 0x4dc0e: { next=0x4dc12;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2739;break;}
case 0x4dc12: { next=0x4dc18;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2740;break;}
case 0x4dc18: { next=0x4dc1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dc1eu);
next=target;
slot=2741;break;}
case 0x4dc1e: { next=0x4dc24;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2742;break;}
case 0x4dce4: { next=0x4dce8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dcf4u;
slot=2743;break;}
case 0x4dce8: { next=0x4dcea;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2744;break;}
case 0x4dcea: { next=0x4dcee;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2745;break;}
case 0x4dcee: { next=0x4dcf4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2746;break;}
case 0x4dcf4: { next=0x4dcfa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x06\x00\x05",6))return 0;
uint32_t value=0x60005u & 0xffffffffu;
g_cpu.A[1]=value;
slot=2747;break;}
case 0x4dcfa: { next=0x4dcfe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dd0au;
slot=2748;break;}
case 0x4dcfe: { next=0x4dd00;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2749;break;}
case 0x4dd00: { next=0x4dd04;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2750;break;}
case 0x4dd04: { next=0x4dd0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=2751;break;}
case 0x4dd0a: { next=0x4dd0c;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2752;break;}
case 0x4dd0c: { next=0x4dd12;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd12u);
next=target;
slot=2753;break;}
case 0x4dd12: { next=0x4dd14;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2754;break;}
case 0x4dd14: { next=0x4dd18;
if(memcmp(g_rom+pc,"\x26\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[3]=value;
slot=2755;break;}
case 0x4dd18: { next=0x4dd1c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=2756;break;}
case 0x4dd1c: { next=0x4dd20;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2757;break;}
case 0x4dd20: { next=0x4dd26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd26u);
next=target;
slot=2758;break;}
case 0x4dd26: { next=0x4dd2c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd2cu);
next=target;
slot=2759;break;}
case 0x4dd2c: { next=0x4dd34;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=2760;break;}
case 0x4dd34: { next=0x4dd3a;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x80\x00\x48",6))return 0;
uint32_t value=0x80u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=2761;break;}
case 0x4dd3a: { next=0x4dd40;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=2762;break;}
case 0x4dd40: { next=0x4dd44;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2763;break;}
case 0x4dd44: { next=0x4dd48;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x08",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<8))?0:4);
g_cpu.D[0]|=(1u<<8);
slot=2764;break;}
case 0x4dd48: { next=0x4dd4c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2765;break;}
case 0x4dd4c: { next=0x4dd52;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd52u);
next=target;
slot=2766;break;}
case 0x4dd52: { next=0x4dd58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd58u);
next=target;
slot=2767;break;}
case 0x4dd58: { next=0x4dd5a;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2768;break;}
case 0x4dd5a: { next=0x4dd5e;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=2769;break;}
case 0x4dd5e: { next=0x4dd64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x78",6))return 0;
uint32_t target=0x1c378u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd64u);
next=target;
slot=2770;break;}
case 0x4dd64: { next=0x4dd66;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2771;break;}
case 0x4dd66: { next=0x4dd68;
if(memcmp(g_rom+pc,"\x72\xb6",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb6;
render_nz(g_cpu.D[1],4);
slot=2772;break;}
case 0x4dd68: { next=0x4dd6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd6eu);
next=target;
slot=2773;break;}
case 0x4dd6e: { next=0x4dd70;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=2774;break;}
case 0x4dd70: { next=0x4dd7a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xde\x4c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4de4cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2775;break;}
case 0x4dd7a: { next=0x4dd80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd80u);
next=target;
slot=2776;break;}
case 0x4dd80: { next=0x4dd82;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=2777;break;}
case 0x4dd82: { next=0x4dd8c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xde\x04\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4de04u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2778;break;}
case 0x4dd8c: { next=0x4dd92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dd92u);
next=target;
slot=2779;break;}
case 0x4dd92: { next=0x4dd9c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xde\x0a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4de0au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2780;break;}
case 0x4dd9c: { next=0x4dda2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dda2u);
next=target;
slot=2781;break;}
case 0x4dda2: { next=0x4dda6;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2782;break;}
case 0x4dda6: { next=0x4dda8;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=2783;break;}
case 0x4dda8: { next=0x4ddac;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x60",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddacu);
next=target;
slot=2784;break;}
case 0x4ddac: { next=0x4ddae;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2785;break;}
case 0x4ddae: { next=0x4ddb2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ddbeu;
slot=2786;break;}
case 0x4ddb2: { next=0x4ddb4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2787;break;}
case 0x4ddb4: { next=0x4ddb8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2788;break;}
case 0x4ddb8: { next=0x4ddbe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2789;break;}
case 0x4ddbe: { next=0x4ddc0;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2790;break;}
case 0x4ddc0: { next=0x4ddc6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddc6u);
next=target;
slot=2791;break;}
case 0x4ddc6: { next=0x4ddc8;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=2792;break;}
case 0x4ddc8: { next=0x4ddcc;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x40",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddccu);
next=target;
slot=2793;break;}
case 0x4ddcc: { next=0x4ddce;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=2794;break;}
case 0x4ddce: { next=0x4ddd4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddd4u);
next=target;
slot=2795;break;}
case 0x4ddd4: { next=0x4ddda;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xde\xa8",6))return 0;
uint32_t value=0x4dea8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2796;break;}
case 0x4ddda: { next=0x4dde0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dde0u);
next=target;
slot=2797;break;}
case 0x4dde0: { next=0x4dde2;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=2798;break;}
case 0x4dde2: { next=0x4dde6;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x26",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dde6u);
next=target;
slot=2799;break;}
case 0x4dde6: { next=0x4dde8;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=2800;break;}
case 0x4dde8: { next=0x4ddee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddeeu);
next=target;
slot=2801;break;}
case 0x4ddee: { next=0x4ddf0;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=2802;break;}
case 0x4ddf0: { next=0x4ddf4;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x18",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddf4u);
next=target;
slot=2803;break;}
case 0x4ddf4: { next=0x4ddf6;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=2804;break;}
case 0x4ddf6: { next=0x4ddfc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ddfcu);
next=target;
slot=2805;break;}
case 0x4ddfc: { next=0x4de00;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xac",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de00u);
next=target;
slot=2806;break;}
case 0x4de00: { next=0x4de04;
if(memcmp(g_rom+pc,"\x60\x00\x0e\xfc",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2807;break;}
case 0x4de04: { next=0x4de0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=2808;break;}
case 0x4de0a: { next=0x4de0c;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2809;break;}
case 0x4de0c: { next=0x4de12;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de12u);
next=target;
slot=2810;break;}
case 0x4de12: { next=0x4de18;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x52\x00\x18",6))return 0;
uint32_t value=0x52u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=2811;break;}
case 0x4de18: { next=0x4de1e;
if(memcmp(g_rom+pc,"\x0a\x68\x00\x20\x00\x26",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
uint32_t value=a^b;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=2812;break;}
case 0x4de1e: { next=0x4de22;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2813;break;}
case 0x4de22: { next=0x4de28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x38",6))return 0;
uint32_t target=0x29938u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de28u);
next=target;
slot=2814;break;}
case 0x4de28: { next=0x4de2e;
if(memcmp(g_rom+pc,"\x04\x68\x00\x48\x00\x14",6))return 0;
uint32_t b=0x48u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
slot=2815;break;}
case 0x4de2e: { next=0x4de30;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2816;break;}
case 0x4de30: { next=0x4de34;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4de40u;
slot=2817;break;}
case 0x4de34: { next=0x4de36;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2818;break;}
case 0x4de36: { next=0x4de3a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2819;break;}
case 0x4de3a: { next=0x4de40;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2820;break;}
case 0x4de40: { next=0x4de46;
if(memcmp(g_rom+pc,"\x00\x68\x00\x20\x00\x26",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=2821;break;}
case 0x4de46: { next=0x4de4c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=2822;break;}
case 0x4de4c: { next=0x4de52;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de52u);
next=target;
slot=2823;break;}
case 0x4de52: { next=0x4de54;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2824;break;}
case 0x4de54: { next=0x4de5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de5au);
next=target;
slot=2825;break;}
case 0x4de5a: { next=0x4de60;
if(memcmp(g_rom+pc,"\x00\x6b\x00\x20\x00\x26",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (38)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[3] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=2826;break;}
case 0x4de60: { next=0x4de62;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=2827;break;}
case 0x4de62: { next=0x4de68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de68u);
next=target;
slot=2828;break;}
case 0x4de68: { next=0x4de6c;
if(memcmp(g_rom+pc,"\x30\x3c\x00\xa0",4))return 0;
uint32_t value=0xa0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2829;break;}
case 0x4de6c: { next=0x4de72;
if(memcmp(g_rom+pc,"\xb7\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[3];
render_arith(a,b,a-b,4,0,1);
slot=2830;break;}
case 0x4de72: { next=0x4de74;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x4de78u:next;
slot=2831;break;}
case 0x4de78: { next=0x4de7c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x22",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=2832;break;}
case 0x4de7c: { next=0x4de7e;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=2833;break;}
case 0x4de7e: { next=0x4de82;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=2834;break;}
case 0x4de82: { next=0x4de88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4de88u);
next=target;
slot=2835;break;}
case 0x4de88: { next=0x4de8a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2836;break;}
case 0x4de8a: { next=0x4de8e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4de9au;
slot=2837;break;}
case 0x4de8e: { next=0x4de90;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2838;break;}
case 0x4de90: { next=0x4de94;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2839;break;}
case 0x4de94: { next=0x4de9a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2840;break;}
case 0x4de9a: { next=0x4de9c;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2841;break;}
case 0x4de9c: { next=0x4dea2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dea2u);
next=target;
slot=2842;break;}
case 0x4dea2: { next=0x4dea8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=2843;break;}
case 0x4debc: { next=0x4dec2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x89\xe6",6))return 0;
uint32_t value=0x289e6u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2844;break;}
case 0x4dec2: { next=0x4dec8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x98\xd4",6))return 0;
next=0x298d4u;
slot=2845;break;}
case 0x4e314: { next=0x4e31a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e31au);
next=target;
slot=2846;break;}
case 0x4e31a: { next=0x4e320;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e320u);
next=target;
slot=2847;break;}
case 0x4e320: { next=0x4e326;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\xe3\xca",6))return 0;
uint32_t value=0x4e3cau & 0xffffffffu;
g_cpu.A[1]=value;
slot=2848;break;}
case 0x4e326: { next=0x4e328;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x4e32eu:next;
slot=2849;break;}
case 0x4e3ba: { next=0x4e3be;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xb2",4))return 0;
uint32_t value=0xb2u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=2850;break;}
case 0x4e3be: { next=0x4e3c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x50",6))return 0;
uint32_t target=0x10b50u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e3c4u);
next=target;
slot=2851;break;}
case 0x4e3c4: { next=0x4e3c6;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=2852;break;}
case 0x4e3c6: { next=0x4e3ca;
if(memcmp(g_rom+pc,"\x60\x00\x09\x3c",4))return 0;
next=(1)?0x4ed04u:next;
slot=2853;break;}
case 0x4ea1a: { next=0x4ea1e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ea2au;
slot=2854;break;}
case 0x4ea1e: { next=0x4ea20;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2855;break;}
case 0x4ea20: { next=0x4ea24;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2856;break;}
case 0x4ea24: { next=0x4ea2a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=2857;break;}
case 0x4ea2a: { next=0x4ea2e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ea3au;
slot=2858;break;}
case 0x4ea2e: { next=0x4ea30;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2859;break;}
case 0x4ea30: { next=0x4ea34;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2860;break;}
case 0x4ea34: { next=0x4ea3a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd0\x6c",6))return 0;
next=0x2d06cu;
slot=2861;break;}
case 0x4ea3a: { next=0x4ea3c;
if(memcmp(g_rom+pc,"\x70\x16",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[0],4);
slot=2862;break;}
case 0x4ea3c: { next=0x4ea40;
if(memcmp(g_rom+pc,"\x61\x00\x02\xcc",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ea40u);
next=target;
slot=2863;break;}
case 0x4ea40: { next=0x4ea44;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=2864;break;}
case 0x4ea44: { next=0x4ea4a;
if(memcmp(g_rom+pc,"\x3d\xbc\x00\x80\x08\x18",6))return 0;
uint32_t value=0x80u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=2865;break;}
case 0x4ea4a: { next=0x4ea50;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x89\xe6",6))return 0;
uint32_t value=0x289e6u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2866;break;}
case 0x4ea50: { next=0x4ea56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ea56u);
next=target;
slot=2867;break;}
case 0x4ea56: { next=0x4ea5a;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x52",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=2868;break;}
case 0x4ea5a: { next=0x4ea5e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2869;break;}
case 0x4ea5e: { next=0x4ea64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ea64u);
next=target;
slot=2870;break;}
case 0x4ea64: { next=0x4ea66;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2871;break;}
case 0x4ea66: { next=0x4ea6a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ea76u;
slot=2872;break;}
case 0x4ea6a: { next=0x4ea6c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2873;break;}
case 0x4ea6c: { next=0x4ea70;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2874;break;}
case 0x4ea70: { next=0x4ea76;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2875;break;}
case 0x4ea76: { next=0x4ea78;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=2876;break;}
case 0x4ea78: { next=0x4ea7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ea7eu);
next=target;
slot=2877;break;}
case 0x4ea7e: { next=0x4ea80;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2878;break;}
case 0x4ea80: { next=0x4ea8a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xea\xd4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4ead4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2879;break;}
case 0x4ea8a: { next=0x4ea90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ea90u);
next=target;
slot=2880;break;}
case 0x4ea90: { next=0x4ea92;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2881;break;}
case 0x4ea92: { next=0x4ea96;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4eaa2u;
slot=2882;break;}
case 0x4ea96: { next=0x4ea98;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2883;break;}
case 0x4ea98: { next=0x4ea9c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2884;break;}
case 0x4ea9c: { next=0x4eaa2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2885;break;}
case 0x4eaa2: { next=0x4eaa4;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=2886;break;}
case 0x4eaa4: { next=0x4eaaa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eaaau);
next=target;
slot=2887;break;}
case 0x4eaaa: { next=0x4eaac;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=2888;break;}
case 0x4eaac: { next=0x4eab0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4eabcu;
slot=2889;break;}
case 0x4eab0: { next=0x4eab2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2890;break;}
case 0x4eab2: { next=0x4eab6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2891;break;}
case 0x4eab6: { next=0x4eabc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2892;break;}
case 0x4eabc: { next=0x4eac0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4eaccu;
slot=2893;break;}
case 0x4eac0: { next=0x4eac2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2894;break;}
case 0x4eac2: { next=0x4eac6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2895;break;}
case 0x4eac6: { next=0x4eacc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd0\x8a",6))return 0;
next=0x2d08au;
slot=2896;break;}
case 0x4eacc: { next=0x4ead0;
if(memcmp(g_rom+pc,"\x61\x00\x01\xdc",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ead0u);
next=target;
slot=2897;break;}
case 0x4ead0: { next=0x4ead4;
if(memcmp(g_rom+pc,"\x60\x00\x02\x2c",4))return 0;
next=(1)?0x4ecfeu:next;
slot=2898;break;}
case 0x4ead4: { next=0x4eada;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eadau);
next=target;
slot=2899;break;}
case 0x4eada: { next=0x4eade;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=2900;break;}
case 0x4eade: { next=0x4eae4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eae4u);
next=target;
slot=2901;break;}
case 0x4eae4: { next=0x4eaec;
if(memcmp(g_rom+pc,"\x21\x7c\xff\xfd\x60\x00\x00\x0c",8))return 0;
uint32_t value=0xfffd6000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=2902;break;}
case 0x4eaec: { next=0x4eaee;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2903;break;}
case 0x4eaee: { next=0x4eaf4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eaf4u);
next=target;
slot=2904;break;}
case 0x4eaf4: { next=0x4eafa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eafau);
next=target;
slot=2905;break;}
case 0x4eafa: { next=0x4eafc;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2906;break;}
case 0x4eafc: { next=0x4eb02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb02u);
next=target;
slot=2907;break;}
case 0x4eb02: { next=0x4eb08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb08u);
next=target;
slot=2908;break;}
case 0x4eb08: { next=0x4eb0a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2909;break;}
case 0x4eb0a: { next=0x4eb10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb10u);
next=target;
slot=2910;break;}
case 0x4eb10: { next=0x4eb16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb16u);
next=target;
slot=2911;break;}
case 0x4eb16: { next=0x4eb18;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2912;break;}
case 0x4eb18: { next=0x4eb1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb1eu);
next=target;
slot=2913;break;}
case 0x4eb1e: { next=0x4eb24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb24u);
next=target;
slot=2914;break;}
case 0x4eb24: { next=0x4eb2a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb2au);
next=target;
slot=2915;break;}
case 0x4eb2a: { next=0x4eb30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb30u);
next=target;
slot=2916;break;}
case 0x4eb30: { next=0x4eb32;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=2917;break;}
case 0x4eb32: { next=0x4eb38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb38u);
next=target;
slot=2918;break;}
case 0x4eb38: { next=0x4eb3a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2919;break;}
case 0x4eb3a: { next=0x4eb40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb40u);
next=target;
slot=2920;break;}
case 0x4eb40: { next=0x4eb42;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=2921;break;}
case 0x4eb42: { next=0x4eb48;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb48u);
next=target;
slot=2922;break;}
case 0x4eb48: { next=0x4eb4c;
if(memcmp(g_rom+pc,"\x61\x00\xf3\x5e",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb4cu);
next=target;
slot=2923;break;}
case 0x4eb4c: { next=0x4eb52;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=2924;break;}
case 0x4ece2: { next=0x4ece8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x91\x48",6))return 0;
uint32_t value=0x29148u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=2925;break;}
case 0x4ece8: { next=0x4ecee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x98\xd4",6))return 0;
next=0x298d4u;
slot=2926;break;}
case 0x55dea: { next=0x55df0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x13",6))return 0;
uint32_t value=0x113u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2927;break;}
case 0x55df0: { next=0x55df4;
if(memcmp(g_rom+pc,"\x61\x00\x09\x50",4))return 0;
uint32_t target=0x56742u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55df4u);
next=target;
slot=2928;break;}
case 0x55df4: { next=0x55df6;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=2929;break;}
case 0x55df6: { next=0x55dfc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55dfcu);
next=target;
slot=2930;break;}
case 0x55dfc: { next=0x55dfe;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2931;break;}
case 0x55dfe: { next=0x55e02;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x55e0eu;
slot=2932;break;}
case 0x55e02: { next=0x55e04;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2933;break;}
case 0x55e04: { next=0x55e08;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2934;break;}
case 0x55e08: { next=0x55e0e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2935;break;}
case 0x55e0e: { next=0x55e10;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2936;break;}
case 0x55e10: { next=0x55e16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e16u);
next=target;
slot=2937;break;}
case 0x55e16: { next=0x55e18;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=2938;break;}
case 0x55e18: { next=0x55e1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e1eu);
next=target;
slot=2939;break;}
case 0x55e1e: { next=0x55e20;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2940;break;}
case 0x55e20: { next=0x55e26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e26u);
next=target;
slot=2941;break;}
case 0x55e26: { next=0x55e28;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2942;break;}
case 0x55e28: { next=0x55e2c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x55e38u;
slot=2943;break;}
case 0x55e2c: { next=0x55e2e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2944;break;}
case 0x55e2e: { next=0x55e32;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2945;break;}
case 0x55e32: { next=0x55e38;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2946;break;}
case 0x55e38: { next=0x55e3c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x30",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
g_cpu.A[7]=base;
slot=2947;break;}
case 0x55e3c: { next=0x55e42;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e42u);
next=target;
slot=2948;break;}
case 0x55e42: { next=0x55e44;
if(memcmp(g_rom+pc,"\x65\x20",2))return 0;
next=((g_cpu.SR&1)!=0)?0x55e64u:next;
slot=2949;break;}
case 0x55e44: { next=0x55e4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e4au);
next=target;
slot=2950;break;}
case 0x55e4a: { next=0x55e4c;
if(memcmp(g_rom+pc,"\x65\x18",2))return 0;
next=((g_cpu.SR&1)!=0)?0x55e64u:next;
slot=2951;break;}
case 0x55e4c: { next=0x55e4e;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=2952;break;}
case 0x55e4e: { next=0x55e54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x42",6))return 0;
uint32_t target=0x28f42u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e54u);
next=target;
slot=2953;break;}
case 0x55e54: { next=0x55e5e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x62\xb2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x262b2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2954;break;}
case 0x55e5e: { next=0x55e64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e64u);
next=target;
slot=2955;break;}
case 0x55e64: { next=0x55e6a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x09\x00\x0e",6))return 0;
uint32_t value=0x9000eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=2956;break;}
case 0x55e6a: { next=0x55e70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e70u);
next=target;
slot=2957;break;}
case 0x55e70: { next=0x55e72;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=2958;break;}
case 0x55e72: { next=0x55e76;
if(memcmp(g_rom+pc,"\x61\x00\x08\xb4",4))return 0;
uint32_t target=0x56728u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e76u);
next=target;
slot=2959;break;}
case 0x55e76: { next=0x55e7a;
if(memcmp(g_rom+pc,"\x4c\xdf\x0c\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=2960;break;}
case 0x55e7a: { next=0x55e80;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x04\x00\x3e",6))return 0;
uint32_t value=0x604u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=2961;break;}
case 0x55e80: { next=0x55e82;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=2962;break;}
case 0x55e82: { next=0x55e86;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x55e92u;
slot=2963;break;}
case 0x55e86: { next=0x55e88;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2964;break;}
case 0x55e88: { next=0x55e8c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2965;break;}
case 0x55e8c: { next=0x55e92;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=2966;break;}
case 0x55e92: { next=0x55e98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55e98u);
next=target;
slot=2967;break;}
case 0x55e98: { next=0x55e9e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xa9\xee",6))return 0;
next=0x1a9eeu;
slot=2968;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions90_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions90_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions90_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
