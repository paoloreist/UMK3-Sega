/* AUTO-GENERATED static C. See generate_actions67.py and ACTION67_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions67_instructions;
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

static const unsigned pcs[]={0x571ba,0x571c0,0x571c6,0x571ca,0x571d0,0x571d6,0x571da,0x571de,0x571e4,0x571e8,0x571ec,0x571f6,0x571fa,0x571fe,0x57204,0x5720a,0x57210,0x57216,0x5721e,0x57226,0x5722c,0x5722e,0x57234,0x5723a,0x57240,0x57246,0x5724c,0x57252,0x5725a,0x57260,0x5726a,0x57272,0x5727a,0x5727e,0x57284,0x57286,0x5728e,0x57294,0x5729a,0x572a0,0x572a4,0x572aa,0x572b0,0x572b6,0x572bc,0x572c2,0x572c4,0x572ce,0x572d4,0x572d6,0x572e0,0x572e6,0x572ee,0x572f6,0x572fc,0x57302,0x57308,0x5730e,0x57314,0x5731a,0x57324,0x5732c,0x57330,0x57334,0x5733c,0x5733e,0x57346,0x5734c,0x57350,0x57354,0x5735a,0x57360,0x57368,0x57370,0x57376,0x5739e,0x573a6,0x573aa,0x573b2,0x573b6,0x573ba,0x573c0,0x573c2,0x573c6,0x573ca,0x573ce,0x573d4,0x573d8,0x573da,0x573e0,0x573e2,0x573e4,0x573ea,0x573ee,0x573f4,0x573fa,0x573fc,0x57402,0x57406,0x5740c,0x57412,0x57414,0x5741c,0x57420,0x57424,0x5742a,0x57430,0x57438,0x5743c,0x57442,0x5744a,0x5744e,0x57452,0x57458,0x57460,0x57464,0x5746a,0x57472,0x57476,0x5747a,0x5747c,0x57480,0x57486,0x5748e,0x57492,0x57496,0x5749a,0x5749e,0x574a2,0x574a6,0x574aa,0x574ae,0x574b2,0x574b6,0x574ba,0x574be,0x574c2,0x574c6,0x574c8,0x574d0,0x574d4,0x574de,0x574e4,0x574e8,0x574ec,0x574f2,0x574f4,0x574fc,0x574fe,0x57506,0x5750a,0x57514,0x5751a,0x5751e,0x57522,0x57528,0x5752a,0x57532,0x57534,0x5753a,0x5753e,0x57546,0x5754c,0x57550,0x57552,0x57558,0x5755c,0x57564,0x5756c,0x57570,0x57572,0x5757a,0x57582,0x57588,0x57590,0x57592,0x5759a,0x5759c,0x5759e,0x575a4,0x575a6,0x575ac,0x575ae,0x575b0,0x575b8,0x575c0,0x575c6,0x575ca,0x575d0,0x575d2,0x575d4,0x575dc,0x575e0,0x575e8,0x575ec,0x575ee,0x575f0,0x575f6,0x575f8,0x575fe,0x57602,0x57606,0x57608,0x5760a,0x5765a,0x57664,0x5766a,0x5766e,0x57672,0x57676,0x5767c,0x57682,0x57684,0x5768a,0x5768c,0x5768e,0x57690,0x57698,0x5769c,0x576a2,0x576a8,0x576aa,0x576ac,0x576ae,0x576b2,0x576b6,0x576b8,0x576bc,0x576c0,0x576c2,0x576c4,0x576c8,0x576cc,0x576ce,0x576d2,0x576d6,0x576d8,0x576dc,0x576de,0x576e2,0x576e8,0x576ee,0x576f4,0x576f8,0x576fc,0x57702,0x57704,0x57708,0x57710,0x57714,0x5771a,0x57758,0x5775a,0x5775e,0x57764,0x5776a,0x5776e,0x577f8,0x577fa,0x577fc,0x57802,0x57808,0x5780e,0x57814,0x57822,0x57824,0x5782a,0x57830,0x57836,0x5783c,0x57844,0x5784c,0x57852,0x57856,0x5785c,0x5785e,0x57864,0x5786c,0x5793a,0x57940,0x57946,0x5794a,0x57950,0x57956,0x5795a,0x5795e,0x57964,0x57968,0x5796c,0x57976,0x5797c,0x57982,0x57984,0x5798c,0x57992,0x57996,0x5799a,0x579a0,0x579a6,0x579ac,0x579b2,0x579ba,0x579c2,0x579c8,0x579d2,0x579d8,0x579de,0x579e4,0x579ea,0x579f0,0x579f6,0x579fe,0x57a04,0x57a0e,0x57a16,0x57a1e,0x57a22,0x57a28,0x57a2a,0x57a32,0x57a38,0x57a3e,0x57a44,0x57a48,0x57a4e,0x57a54,0x57a5a,0x57a60,0x57a66,0x57a68,0x57a72,0x57a78,0x57a7a,0x57a84,0x57a8a,0x57a92,0x57a9a,0x57aa0,0x57aa6,0x57ab0,0x57ab6,0x57aba,0x57ac0,0x57ac4,0x57ac8,0x57acc,0x57ad0,0x57ad2,0x57ad4,0x57ad8,0x57ada,0x57ade,0x57ae4,0x57aee,0x57af6,0x57afa,0x57afe,0x57b02,0x57b0a,0x57b0c,0x57b14,0x57b1a,0x57b1e,0x57b22,0x57b28,0x57b2c,0x57b34,0x57b3a,0x57b40,0x57b48,0x57b50,0x57b56,0x57b58,0x57b60,0x57b64,0x57b6c,0x57b70,0x57b74,0x57b7a,0x57b7c,0x57b80,0x57b84,0x57b88,0x57b8e,0x57b92,0x57b94,0x57b9a,0x57b9c,0x57b9e,0x57ba4,0x57ba8,0x57bae,0x57bb4,0x57bb6,0x57bbc,0x57bc0,0x57bc6,0x57bcc,0x57bce,0x57bd4,0x57bdc,0x57be0,0x57be6,0x57bee,0x57bf2,0x57bf6,0x57bf8,0x57bfc,0x57c02,0x57c06,0x57c0a,0x57c0e,0x57c12,0x57c16,0x57c1a,0x57c1e,0x57c22,0x57c26,0x57c2a,0x57c2c,0x57c34,0x57c38,0x57c42,0x57c48,0x57c4c,0x57c50,0x57c56,0x57c58,0x57c5a,0x57c62,0x57c66,0x57c70,0x57c76,0x57c7a,0x57c7e,0x57c84,0x57c86,0x57c88,0x57c8e,0x57c92,0x57c94,0x57c9c,0x57ca0,0x57ca2,0x57caa,0x57cae,0x57cb6,0x57cba,0x57cbc,0x57cbe,0x57cc4,0x57cca,0x57cd0,0x57cd6,0x57cde,0x57ce6,0x57cec,0x57cf0,0x57cf6,0x57cf8,0x57cfe,0x57d00,0x57d06,0x57d08,0x57d0e,0x57d12,0x57d16,0x57d18,0x57d1a,0x57d54,0x57d56,0x57d58,0x57d5e,0x57d64,0x57d6a,0x57d6e,0x57db0,0x57db4,0x57db8,0x57dbc,0x57dc0,0x57dc6,0x57dcc,0x57dd2,0x57dd4,0x57dda,0x57de0,0x57de6,0x57de8,0x57df0,0x57df4,0x57dfc,0x57ff0,0x57ff2,0x57ff4,0x57ffa,0x58000,0x58006,0x5800a,0x5800c,0x58016,0x5801c,0x58020,0x58024,0x58028,0x5802e,0x58034,0x5803a,0x5803c,0x5803e,0x58040,0x58048,0x5804c,0x58052,0x58058,0x5805a,0x5805c,0x58060,0x58062,0x58064,0x58066,0x58068,0x5806a,0x5806c,0x5806e,0x58074,0x5807c,0x58080,0x58086,0x58088,0x5808e,0x58094,0x58098,0x5809a,0x5809e,0x580a4,0x580ac,0x580b2,0x580ba,0x580be,0x580c4,0x580c6,0x580cc,0x580d0,0x580d6,0x580d8,0x580e0,0x581ae,0x581b4,0x581ba,0x581be,0x581c4,0x581ca,0x581ce,0x581d2,0x581d8,0x581dc,0x581e0,0x581e4,0x581e8,0x581ee,0x581f4,0x581fa,0x58200,0x58208,0x58210,0x58216,0x58218,0x5821e,0x58224,0x5822a,0x58230,0x58236,0x5823c,0x58244,0x5824a,0x58254,0x5825c,0x58264,0x58268,0x5826e,0x58270,0x58278,0x5827e,0x58284,0x5828a,0x5828c,0x58292,0x58298,0x5829e,0x582a4,0x582aa,0x582ac,0x582b6,0x582bc,0x582be,0x582c8,0x582ce,0x582d0,0x582da,0x582e0,0x582e8,0x582f0,0x582f6,0x582fc,0x58306,0x5830e,0x58312,0x58316,0x5831a,0x58322,0x5832a,0x5832e,0x58334,0x58338,0x58340,0x58346,0x5834c,0x58354,0x5835c,0x58362,0x58364,0x5836c,0x58370,0x58378,0x5837c,0x58380,0x58386,0x58388,0x5838c,0x58390,0x58394,0x5839a,0x5839e,0x583a0,0x583a6,0x583a8,0x583b2,0x583b8,0x583bc,0x583c0,0x583c4,0x583ca,0x583d0,0x583d6,0x583d8,0x583da,0x583dc,0x583e4,0x583e8,0x583ee,0x583f4,0x583f6,0x583f8,0x583fc,0x583fe,0x58400,0x58402,0x58404,0x58406,0x58408,0x5840a,0x58410,0x58416,0x5841e,0x58422,0x58428,0x584d6,0x584d8,0x584de,0x584e2,0x584e8,0x584ee,0x584f0,0x584f6,0x584fa,0x58500,0x58506,0x58508,0x5850e,0x58516,0x5851a,0x58520,0x58528,0x5852c,0x58530,0x58532,0x58536,0x5853c,0x58540,0x58544,0x58548,0x5854c,0x58550,0x58554,0x58558,0x5855c,0x58560,0x58564,0x58568,0x5856c,0x58570,0x58574,0x58578,0x5857c,0x5857e,0x58586,0x5858a,0x58594,0x5859a,0x5859e,0x585a2,0x585a8,0x585aa,0x585ac,0x585b4,0x585b8,0x585c2,0x585c8,0x585cc,0x585d0,0x585d6,0x585d8,0x585da,0x585e0,0x585e4,0x585e6,0x585ee,0x585f2,0x585f4,0x585fc,0x585fe,0x58606,0x58608,0x5860e,0x58610,0x58618,0x5861c,0x58624,0x58628,0x5862a,0x5862c,0x58632,0x58634,0x5863a,0x5863e,0x58642,0x58644,0x58646,0x58680,0x58686,0x58688,0x5868e,0x58694,0x5869a,0x5869e,0x586a0,0x586a4,0x586aa,0x586b0,0x586b6,0x586bc,0x586c4,0x586cc,0x586d2,0x586da,0x586dc,0x58710,0x58712,0x58714,0x5871a,0x58720,0x58726,0x5872c,0x5875a,0x5875c,0x5875e,0x58764,0x5876a,0x58770,0x58776,0x58778,0x58780,0x5d870,0x5d876,0x5d87c,0x5d880,0x5d886,0x5d888,0x5d88c,0x5d892,0x5d898,0x5d89c,0x5d8a0,0x5d8a6,0x5d8aa,0x5d8ae,0x5d8b2,0x5d8b6,0x5d8bc,0x5d8c2,0x5d8ca,0x5d8d0,0x5d8d6,0x5d8de,0x5d8e6,0x5d8ee,0x5d8f0,0x5d8f6,0x5d8fc,0x5d902,0x5d908,0x5d90e,0x5d916,0x5d91c,0x5d926,0x5d92e,0x5d936,0x5d93e,0x5d944,0x5d94a,0x5d950,0x5d954,0x5d95a,0x5d962,0x5d968,0x5d96e,0x5d974,0x5d97a,0x5d97c,0x5d986,0x5d98c,0x5d98e,0x5d998,0x5d99e,0x5d9a4,0x5d9aa,0x5d9b0,0x5d9b6,0x5d9c0,0x5d9c8,0x5d9cc,0x5d9d0,0x5d9d4,0x5d9dc,0x5d9de,0x5d9e6,0x5d9ea,0x5d9f0,0x5d9f4,0x5d9fa,0x5d9fe,0x5da06,0x5da0c,0x5da12,0x5da1a,0x5da22,0x5da28,0x5da2a,0x5da32,0x5da36,0x5da3e,0x5da42,0x5da46,0x5da4c,0x5da4e,0x5da52,0x5da56,0x5da5a,0x5da60,0x5da64,0x5da66,0x5da6c,0x5da6e,0x5da70,0x5da76,0x5da7a,0x5da80,0x5da86,0x5da88,0x5da8e,0x5da94,0x5da98,0x5da9e,0x5daa0,0x5daa6,0x5daae,0x5dab2,0x5dab8,0x5dac0,0x5dac4,0x5dac8,0x5daca,0x5dace,0x5dad4,0x5dad8,0x5dadc,0x5dae0,0x5dae4,0x5dae8,0x5daec,0x5daf0,0x5daf4,0x5daf8,0x5dafc,0x5db00,0x5db04,0x5db08,0x5db0c,0x5db10,0x5db14,0x5db16,0x5db1e,0x5db22,0x5db2c,0x5db32,0x5db36,0x5db3a,0x5db40,0x5db42,0x5db44,0x5db4c,0x5db50,0x5db5a,0x5db60,0x5db64,0x5db68,0x5db6e,0x5db70,0x5db72,0x5db78,0x5db7c,0x5db7e,0x5db86,0x5db8a,0x5db8c,0x5db8e,0x5db96,0x5db9a,0x5dba2,0x5dba6,0x5dba8,0x5dbaa,0x5dbb0,0x5dbb2,0x5dbb8,0x5dbbc,0x5dbc0,0x5dbc2,0x5dbc4,0x5dbc6,0x5dbd0,0x5dbd8,0x5dbdc,0x5dbe6,0x5dbee,0x5dbf2,0x5dbfa,0x5dbfe,0x5dc02,0x5dc0a,0x5dc0e,0x5dc12,0x5dc16,0x5dc1c,0x5dc22,0x5dc28,0x5dc2e,0x5dc36,0x5dc3e,0x5dc44,0x5dc46,0x5dc4e,0x5dc54,0x5dc56,0x5dc5c,0x5dc64,0x5dc74,0x5dc78,0x5dc7c,0x5dc80,0x5dc84,0x5dc8a,0x5dc90,0x5dc96,0x5dc9c,0x5dc9e,0x5dca0,0x5dca2,0x5dcaa,0x5dcae,0x5dcb4,0x5dcba,0x5dcc0,0x5dcc4,0x5dcc8,0x5dcce,0x5dcd0,0x5dcd6,0x5dcda,0x5dce0,0x5dce6,0x5dcec,0x5dcf0,0x5dcf6,0x5dcf8,0x5dcfe,0x5dd02,0x5dd08,0x5dd0e,0x5dd14,0x5dd18,0x5dd28,0x5dd2c,0x5dd30,0x5dd34,0x5dd38,0x5dd3e,0x5dd44,0x5dd4a,0x5dd50,0x5dd52,0x5dd54,0x5dd56,0x5dd5e,0x5dd62,0x5dd68,0x5dd6e,0x5dd74,0x5dd78,0x5dd7c,0x5dd82,0x5dd84,0x5dd8a,0x5dd8e,0x5dd94,0x5dd9a,0x5dda0,0x5dda4,0x5ddaa,0x5ddac,0x5ddb2,0x5ddb6,0x5ddbc,0x5ddc2,0x5ddc8,0x5ddcc,0x5de2a,0x5de30,0x5de36,0x5de38,0x5de3a,0x5de3c,0x5de3e,0x5de44,0x5de48,0x5de4e,0x5de50,0x5de54,0x5de56,0x5de5a,0x5de60,0x5de64,0x5de6a,0x5de72,0x5de76,0x5de7c,0x5de7e,0x5de82,0x5de8a,0x5de90,0x5de96,0x5df80,0x5df82,0x5df86,0x5df8c,0x5df92,0x5df96,0x5df9e,0x5dfa2,0x5dfa6,0x5dfac,0x5dfb0,0x5dfb2,0x5dfb8,0x5dfbe,0x5dfc4,0x5dfcc,0x5dfd4,0x5dfd6,0x5dffc,0x5e002,0x5e008,0x5e00c,0x5e00e,0x5e010,0x5e014,0x5e016,0x5e01a,0x5e01e,0x5e020,0x5e026,0x5e02c,0x5e032,0x5e038,0x5e03e,0x5e046,0x5e04c,0x5e056,0x5e05e,0x5e066,0x5e06e,0x5e074,0x5e07a,0x5e080,0x5e084,0x5e08a,0x5e090,0x5e098,0x5e09e,0x5e0a4,0x5e0aa,0x5e0b0,0x5e0b6,0x5e0ba,0x5e0c4,0x5e0ca,0x5e0d0,0x5e0da,0x5e0e0,0x5e0e6,0x5e0ec,0x5e0f2,0x5e0f6,0x5e0fc,0x5e102,0x5e106,0x5e10c,0x5e112,0x5e118,0x5e11c,0x5e124,0x5e12c,0x5e134,0x5e13a,0x5e140,0x5e142,0x5e14c,0x5e152,0x5e154,0x5e15e,0x5e164,0x5e166,0x5e170,0x5e176,0x5e178,0x5e182,0x5e188,0x5e18e,0x5e194,0x5e19c,0x5e1a4,0x5e1aa,0x5e1ac,0x5e1b4,0x5e1b8,0x5e1c0,0x5e1c8,0x5e1cc,0x5e1d0,0x5e1d6,0x5e1d8,0x5e1e0,0x5e1e8,0x5e1ea,0x5e1ee,0x5e1f4,0x5e1f6,0x5e1fa,0x5e200,0x5e206,0x5e20a,0x5e210,0x5e214,0x5e21a,0x5e222,0x5e22a,0x5e232,0x5e234,0x5e23a,0x5e23c,0x5e23e,0x5e244,0x5e248,0x5e24e,0x5e254,0x5e256,0x5e25c,0x5e260,0x5e266,0x5e26c,0x5f5f6,0x5f5fa,0x5f5fc,0x5f602,0x5f604,0x5f606,0x5f60c,0x5f610,0x5f616,0x5f61c,0x5f61e,0x5f622,0x5f626,0x5f62c,0x5f632,0x5f636,0x5f638,0x5f63c,0x5f63e,0x5f640,0x5f646,0x5f64c,0x5f652,0x5f658,0x5f65e,0x5f664,0x5f668,0x5f66a,0x5f66e,0x5f670,0x5f672,0x5f678,0x5f67e,0x5f684,0x5f68a,0x5f690,0x5f696,0x5f69a,0x5f7ec,0x5f7f0,0x5f7f4,0x5f7fa,0x5f800,0x5f802,0x5f806,0x5f808,0x5f80e,0x5f810,0x5f814,0x5f828,0x5f82c,0x5f832,0x5f834,0x5f83a,0x5f83c,0x5f83e,0x5f840,0x5f844,0x5f846,0x5f848,0x5f84a,0x5f84e,0x5f852,0x5f858,0x5f85a,0x5f85c,0x5f85e,0x5f860,0x5f864,0x5f866,0x5f86e,0x5f874,0x5f878,0x5f87c,0x5f882,0x5f884,0x5f886,0x5f88a,0x5f88e,0x5f890,0x5f894,0x5f896,0x5f89e,0x5f8a2,0x5f8a8,0x5f8aa,0x5f8ac,0x5f8b0,0x5f8b2,0x5f8ba,0x5f8be,0x5f8c4,0x5f8c6,0x5f8c8,0x5f8cc,0x5f8d0,0x5f8d6,0x5f8da,0x5fa4e,0x5fa52,0x5fa54,0x5fa5c,0x5fa62,0x5fa64,0x5fa6a,0x5fa70,0x5fa76,0x5fa78,0x5fa7a,0x5fa7c,0x5fa82,0x5fa84,0x5fa8a,0x5fa8c,0x5fa8e,0x5fa90,0x5fa96,0x5fa98,0x5fa9e,0x5faa0,0x5faa2,0x5faa4,0x5faa6,0x5faa8,0x5faaa,0x5fab0,0x5fab6,0x5faba,0x5fabc,0x5fac2,0x5fac4,0x5fac6,0x5fac8,0x5faca,0x5facc,0x5face,0x5fad0,0x5fad4,0x5fad6,0x5fadc,0x5fae2,0x5fae4,0x5fae6,0x5fae8,0x5faec,0x5faee,0x5faf2,0x5fafa,0x5fafc,0x5fb00,0x5fca2,0x5fca6,0x5fcae,0x5fcb6,0x5fcba,0x5fcc0,0x5fcc4,0x5fcc6,0x5fccc,0x5fcd0,0x5fcd6,0x5fcd8,0x5fcde,0x5fce4,0x5fce8,0x5fcec,0x5fcee,0x5fcf0,0x5fcf6,0x5fcfa,0x5fcfe,0x5fd02,0x5fd04,0x5fd06,0x5fd0c,0x5fd0e,0x5fd14,0x5fd16,0x5fd1c,0x5fd20,0x5fd22,0x5fd26,0x5fd2a,0x5fd2c,0x5fd30,0x5fd32,0x5fd38,0x5fd3a,0x5fd3e,0x5fd42,0x5fd46,0x5fd4a,0x5fd4e,0x5fd54,0x5fd56,0x5fd5a,0x5fd5c,0x5fd62,0x5fd64,0x5fd6a,0x5fd6c,0x5fd72,0x5fd76,0x5fd7a,0x5fd7c,0x5fd80,0x5fd82,0x5fd86,0x5fd88,0x5fd8e,0x5fd90,0x5fd94,0x5fd98,0x5fd9c,0x5fda0,0x5fda4,0x5fdaa,0x5fdae,0x5fdb2,0x5fdb8,0x5fdbc,0x5fdbe,0x5fdc4,0x5fdc8,0x5fdcc,0x5fdd2,0x5fdd6,0x5fdd8,0x5fdde,0x5fde2,0x5fde8,0x5fdee,0x5fdf2,0x5fdf4,0x5fdf8,0x5fdfc,0x5fe00,0x5fe02,0x5fe08,0x5fe0c,0x5fe14,0x5fe18};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions67_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x571c6:return 2;case 0x571ca:return 2;case 0x571d0:return 2;case 0x571d6:return 2;case 0x571da:return 2;case 0x57204:return 2;case 0x5722c:return 3;case 0x5722e:return 2;case 0x57234:return 2;case 0x5723a:return 2;case 0x57240:return 2;case 0x57246:return 2;case 0x5724c:return 2;case 0x5727e:return 2;case 0x5729a:return 2;case 0x572a4:return 2;case 0x572aa:return 2;case 0x572b0:return 2;case 0x572b6:return 2;case 0x572ce:return 2;case 0x572e0:return 2;case 0x572fc:return 2;case 0x57308:return 2;case 0x57314:return 2;case 0x5732c:return 2;case 0x57330:return 2;case 0x57350:return 2;case 0x57376:return 3;case 0x573ba:return 2;case 0x573c6:return 2;case 0x573ce:return 2;case 0x573e0:return 3;case 0x573f4:return 2;case 0x5740c:return 2;case 0x57412:return 3;case 0x57424:return 2;case 0x574c6:return 3;case 0x574e4:return 2;case 0x574ec:return 2;case 0x574fc:return 3;case 0x5751a:return 2;case 0x57522:return 2;case 0x57532:return 3;case 0x5754c:return 2;case 0x57550:return 3;case 0x5756c:return 2;case 0x57570:return 3;case 0x57582:return 2;case 0x575a6:return 2;case 0x575ae:return 3;case 0x575c0:return 2;case 0x575ca:return 2;case 0x575d2:return 3;case 0x575ec:return 3;case 0x57608:return 2;case 0x5760a:return 3;case 0x5767c:return 2;case 0x576e8:return 2;case 0x576fc:return 2;case 0x57714:return 2;case 0x5771a:return 3;case 0x5776a:return 2;case 0x5776e:return 3;case 0x5780e:return 2;case 0x57814:return 3;case 0x5782a:return 2;case 0x57856:return 2;case 0x5786c:return 3;case 0x57946:return 2;case 0x5794a:return 2;case 0x57950:return 2;case 0x57956:return 2;case 0x5795a:return 2;case 0x579a0:return 2;case 0x579c8:return 3;case 0x579d2:return 2;case 0x579d8:return 2;case 0x579de:return 2;case 0x579e4:return 2;case 0x579ea:return 2;case 0x579f0:return 2;case 0x57a22:return 2;case 0x57a3e:return 2;case 0x57a48:return 2;case 0x57a4e:return 2;case 0x57a54:return 2;case 0x57a5a:return 2;case 0x57a72:return 2;case 0x57a84:return 2;case 0x57aa0:return 2;case 0x57af6:return 2;case 0x57afa:return 2;case 0x57afe:return 2;case 0x57b1e:return 2;case 0x57b56:return 3;case 0x57b74:return 2;case 0x57b80:return 2;case 0x57b88:return 2;case 0x57b9a:return 3;case 0x57bae:return 2;case 0x57bc6:return 2;case 0x57bcc:return 3;case 0x57c2a:return 3;case 0x57c48:return 2;case 0x57c50:return 2;case 0x57c58:return 3;case 0x57c76:return 2;case 0x57c7e:return 2;case 0x57c86:return 3;case 0x57c8e:return 2;case 0x57c92:return 3;case 0x57c9c:return 2;case 0x57ca0:return 3;case 0x57cba:return 3;case 0x57cc4:return 2;case 0x57cf0:return 2;case 0x57d18:return 2;case 0x57d1a:return 3;case 0x57d6a:return 2;case 0x57d6e:return 3;case 0x57dc6:return 2;case 0x57df0:return 2;case 0x57dfc:return 3;case 0x58006:return 2;case 0x5800a:return 3;case 0x5802e:return 2;case 0x580ac:return 2;case 0x580be:return 2;case 0x580c4:return 3;case 0x580c6:return 2;case 0x580d0:return 2;case 0x580e0:return 3;case 0x581ba:return 2;case 0x581be:return 2;case 0x581c4:return 2;case 0x581ca:return 2;case 0x581ce:return 2;case 0x581ee:return 2;case 0x58216:return 3;case 0x58218:return 2;case 0x5821e:return 2;case 0x58224:return 2;case 0x5822a:return 2;case 0x58230:return 2;case 0x58236:return 2;case 0x58268:return 2;case 0x58284:return 2;case 0x5828c:return 2;case 0x58292:return 2;case 0x58298:return 2;case 0x5829e:return 2;case 0x582b6:return 2;case 0x582c8:return 2;case 0x582da:return 2;case 0x582f6:return 2;case 0x5830e:return 2;case 0x58312:return 2;case 0x58316:return 2;case 0x5832a:return 2;case 0x58362:return 3;case 0x58380:return 2;case 0x5838c:return 2;case 0x58394:return 2;case 0x583a6:return 3;case 0x583ca:return 2;case 0x58410:return 2;case 0x58422:return 2;case 0x58428:return 3;case 0x584e8:return 2;case 0x58500:return 2;case 0x58506:return 3;case 0x5857c:return 3;case 0x5859a:return 2;case 0x585a2:return 2;case 0x585aa:return 3;case 0x585c8:return 2;case 0x585d0:return 2;case 0x585d8:return 3;case 0x585e0:return 2;case 0x585e4:return 3;case 0x585ee:return 2;case 0x585f2:return 3;case 0x585fc:return 3;case 0x58606:return 3;case 0x5860e:return 3;case 0x58628:return 3;case 0x58644:return 2;case 0x58646:return 3;case 0x5869a:return 2;case 0x5869e:return 3;case 0x586aa:return 2;case 0x586cc:return 2;case 0x58726:return 2;case 0x5872c:return 3;case 0x58770:return 2;case 0x58776:return 3;case 0x58780:return 3;case 0x5d876:return 2;case 0x5d880:return 2;case 0x5d888:return 2;case 0x5d88c:return 2;case 0x5d892:return 2;case 0x5d898:return 2;case 0x5d89c:return 2;case 0x5d8bc:return 2;case 0x5d8ee:return 3;case 0x5d8f0:return 2;case 0x5d8f6:return 2;case 0x5d8fc:return 2;case 0x5d902:return 2;case 0x5d908:return 2;case 0x5d94a:return 2;case 0x5d954:return 2;case 0x5d962:return 2;case 0x5d968:return 2;case 0x5d96e:return 2;case 0x5d986:return 2;case 0x5d998:return 2;case 0x5d9a4:return 2;case 0x5d9b0:return 2;case 0x5d9c8:return 2;case 0x5d9cc:return 2;case 0x5d9d0:return 2;case 0x5d9f0:return 2;case 0x5da28:return 3;case 0x5da46:return 2;case 0x5da52:return 2;case 0x5da5a:return 2;case 0x5da6c:return 3;case 0x5da80:return 2;case 0x5da98:return 2;case 0x5da9e:return 3;case 0x5db14:return 3;case 0x5db32:return 2;case 0x5db3a:return 2;case 0x5db42:return 3;case 0x5db60:return 2;case 0x5db68:return 2;case 0x5db70:return 3;case 0x5db78:return 2;case 0x5db7c:return 3;case 0x5db86:return 2;case 0x5db8a:return 3;case 0x5db8c:return 3;case 0x5dba6:return 3;case 0x5dbc2:return 2;case 0x5dbc4:return 3;case 0x5dc1c:return 2;case 0x5dc3e:return 2;case 0x5dc54:return 3;case 0x5dc56:return 2;case 0x5dc64:return 3;case 0x5dc8a:return 2;case 0x5dce6:return 2;case 0x5dd0e:return 2;case 0x5dd18:return 3;case 0x5dd3e:return 2;case 0x5dd9a:return 2;case 0x5ddc2:return 2;case 0x5ddcc:return 3;case 0x5de90:return 2;case 0x5de96:return 3;case 0x5df82:return 2;case 0x5df86:return 2;case 0x5df8c:return 2;case 0x5df92:return 2;case 0x5dfac:return 2;case 0x5dfd6:return 3;case 0x5e01e:return 3;case 0x5e020:return 2;case 0x5e026:return 2;case 0x5e02c:return 2;case 0x5e032:return 2;case 0x5e038:return 2;case 0x5e07a:return 2;case 0x5e084:return 2;case 0x5e08a:return 2;case 0x5e09e:return 2;case 0x5e0aa:return 2;case 0x5e0b6:return 2;case 0x5e0ca:return 2;case 0x5e0e0:return 2;case 0x5e134:return 2;case 0x5e13a:return 2;case 0x5e14c:return 2;case 0x5e15e:return 2;case 0x5e170:return 2;case 0x5e182:return 2;case 0x5e1aa:return 3;case 0x5e1c8:return 2;case 0x5e1d0:return 2;case 0x5e1ee:return 2;case 0x5e1f6:return 2;case 0x5e20a:return 2;case 0x5e214:return 2;case 0x5e23a:return 3;case 0x5e24e:return 2;case 0x5e266:return 2;case 0x5e26c:return 3;case 0x5f636:return 3;case 0x5f65e:return 2;case 0x5f668:return 3;case 0x5f690:return 2;case 0x5f69a:return 3;case 0x5f7f4:return 2;case 0x5f808:return 2;case 0x5f814:return 3;case 0x5f852:return 2;case 0x5f86e:return 2;case 0x5f87c:return 2;case 0x5f8a2:return 2;case 0x5f8be:return 2;case 0x5f8d0:return 2;case 0x5f8da:return 3;case 0x5fb00:return 3;case 0x5fcc6:return 2;case 0x5fcd8:return 2;case 0x5fd0e:return 2;case 0x5fd64:return 2;case 0x5fdb2:return 2;case 0x5fdd8:return 2;case 0x5fe08:return 2;case 0x5fe18:return 3;default:return 0;}}
int umk3_native_actions67_step(unsigned pc){if(pc<0x571ba||pc>0x5fe18)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x571ba: { next=0x571c0;
if(memcmp(g_rom+pc,"\x1f\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.A[7]-=2;
m68k_write8((uint32_t)(g_cpu.A[7] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=0;break;}
case 0x571c0: { next=0x571c6;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x02\x1e",6))return 0;
m68k_write8(0xff021eu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1;break;}
case 0x571c6: { next=0x571ca;
if(memcmp(g_rom+pc,"\x61\x00\x00\x66",4))return 0;
uint32_t target=0x5722eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x571cau);
next=target;
slot=2;break;}
case 0x571ca: { next=0x571d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf9\xba",6))return 0;
uint32_t target=0x5f9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x571d0u);
next=target;
slot=3;break;}
case 0x571d0: { next=0x571d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xa8",6))return 0;
uint32_t target=0x143a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x571d6u);
next=target;
slot=4;break;}
case 0x571d6: { next=0x571da;
if(memcmp(g_rom+pc,"\x61\x00\x02\x3c",4))return 0;
uint32_t target=0x57414u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x571dau);
next=target;
slot=5;break;}
case 0x571da: { next=0x571de;
if(memcmp(g_rom+pc,"\x61\x00\x01\xc2",4))return 0;
uint32_t target=0x5739eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x571deu);
next=target;
slot=6;break;}
case 0x571de: { next=0x571e4;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x55",6))return 0;
uint32_t value=m68k_read8(0xffd655u);
render_nz(value,1);
slot=7;break;}
case 0x571e4: { next=0x571e8;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x571ecu:next;
slot=8;break;}
case 0x571e8: { next=0x571ec;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe0",4))return 0;
next=(1)?0x571cau:next;
slot=9;break;}
case 0x571ec: { next=0x571f6;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x22\x00\xff\x02\x23",10))return 0;
uint32_t value=m68k_read8(0xff0222u);
m68k_write8(0xff0223u,(uint8_t)(value));
render_nz(value,1);
slot=10;break;}
case 0x571f6: { next=0x571fa;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=11;break;}
case 0x571fa: { next=0x571fe;
if(memcmp(g_rom+pc,"\x32\x3c\xff\xff",4))return 0;
uint32_t value=0xffffu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=12;break;}
case 0x571fe: { next=0x57204;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x78\x6e",6))return 0;
uint32_t value=0x5786eu & 0xffffffffu;
g_cpu.A[2]=value;
slot=13;break;}
case 0x57204: { next=0x5720a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5720au);
next=target;
slot=14;break;}
case 0x5720a: { next=0x57210;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=15;break;}
case 0x57210: { next=0x57216;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=16;break;}
case 0x57216: { next=0x5721e;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=17;break;}
case 0x5721e: { next=0x57226;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=18;break;}
case 0x57226: { next=0x5722c;
if(memcmp(g_rom+pc,"\x13\xdf\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=19;break;}
case 0x5722c: { next=0x5722e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=20;break;}
case 0x5722e: { next=0x57234;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0a\x10",6))return 0;
uint32_t target=0x10a10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57234u);
next=target;
slot=21;break;}
case 0x57234: { next=0x5723a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5723au);
next=target;
slot=22;break;}
case 0x5723a: { next=0x57240;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x9c",6))return 0;
uint32_t target=0x5f69cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57240u);
next=target;
slot=23;break;}
case 0x57240: { next=0x57246;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\x96",6))return 0;
uint32_t target=0x5eb96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57246u);
next=target;
slot=24;break;}
case 0x57246: { next=0x5724c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xae",6))return 0;
uint32_t target=0x5f6aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5724cu);
next=target;
slot=25;break;}
case 0x5724c: { next=0x57252;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xc4",6))return 0;
uint32_t target=0x5f6c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57252u);
next=target;
slot=26;break;}
case 0x57252: { next=0x5725a;
if(memcmp(g_rom+pc,"\x33\xfc\x87\x00\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8700u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=27;break;}
case 0x5725a: { next=0x57260;
if(memcmp(g_rom+pc,"\x2c\x7c\x00\x00\x00\x00",6))return 0;
uint32_t value=0x0u & 0xffffffffu;
g_cpu.A[6]=value;
slot=28;break;}
case 0x57260: { next=0x5726a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf8\xdc\x00\xff\x01\xe2",10))return 0;
uint32_t value=0x5f8dcu & 0xffffffffu;
m68k_write32(0xff01e2u,(uint32_t)(value));
render_nz(value,4);
slot=29;break;}
case 0x5726a: { next=0x57272;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=30;break;}
case 0x57272: { next=0x5727a;
if(memcmp(g_rom+pc,"\x33\xfc\x8b\x02\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8b02u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=31;break;}
case 0x5727a: { next=0x5727e;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x3c",4))return 0;
uint32_t value=0x3cu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=32;break;}
case 0x5727e: { next=0x57284;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57284u);
next=target;
slot=33;break;}
case 0x57284: { next=0x57286;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=34;break;}
case 0x57286: { next=0x5728e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\x01\xea",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=35;break;}
case 0x5728e: { next=0x57294;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x14\x94",6))return 0;
g_cpu.A[1]=0xff1494u;
slot=36;break;}
case 0x57294: { next=0x5729a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x3f\xac\xb6",6))return 0;
g_cpu.A[0]=0x3facb6u;
slot=37;break;}
case 0x5729a: { next=0x572a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfc\xa2",6))return 0;
uint32_t target=0x5fca2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572a0u);
next=target;
slot=38;break;}
case 0x572a0: { next=0x572a4;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=39;break;}
case 0x572a4: { next=0x572aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xf6",6))return 0;
uint32_t target=0x5f5f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572aau);
next=target;
slot=40;break;}
case 0x572aa: { next=0x572b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xce",6))return 0;
uint32_t target=0xe7ceu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572b0u);
next=target;
slot=41;break;}
case 0x572b0: { next=0x572b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\x76",6))return 0;
uint32_t target=0x34476u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572b6u);
next=target;
slot=42;break;}
case 0x572b6: { next=0x572bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\x5e",6))return 0;
uint32_t target=0x1445eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572bcu);
next=target;
slot=43;break;}
case 0x572bc: { next=0x572c2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\xff\xd6\x5a",6))return 0;
uint32_t value=0xffd65au & 0xffffffffu;
g_cpu.A[1]=value;
slot=44;break;}
case 0x572c2: { next=0x572c4;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=45;break;}
case 0x572c4: { next=0x572ce;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f708u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=46;break;}
case 0x572ce: { next=0x572d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572d4u);
next=target;
slot=47;break;}
case 0x572d4: { next=0x572d6;
if(memcmp(g_rom+pc,"\x72\x0a",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[1],4);
slot=48;break;}
case 0x572d6: { next=0x572e0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x73\x78\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x57378u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=49;break;}
case 0x572e0: { next=0x572e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x572e6u);
next=target;
slot=50;break;}
case 0x572e6: { next=0x572ee;
if(memcmp(g_rom+pc,"\x33\xfc\x0f\x1f\x00\xff\xe7\xba",8))return 0;
uint32_t value=0xf1fu & 0xffffu;
m68k_write16(0xffe7bau,(uint16_t)(value));
render_nz(value,2);
slot=51;break;}
case 0x572ee: { next=0x572f6;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x20\x00\xff\xe7\xb8",8))return 0;
uint32_t value=0x20u & 0xffffu;
m68k_write16(0xffe7b8u,(uint16_t)(value));
render_nz(value,2);
slot=52;break;}
case 0x572f6: { next=0x572fc;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x78\x9e",6))return 0;
g_cpu.A[0]=0x5789eu;
slot=53;break;}
case 0x572fc: { next=0x57302;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57302u);
next=target;
slot=54;break;}
case 0x57302: { next=0x57308;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x78\xde",6))return 0;
g_cpu.A[0]=0x578deu;
slot=55;break;}
case 0x57308: { next=0x5730e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5730eu);
next=target;
slot=56;break;}
case 0x5730e: { next=0x57314;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x78\xee",6))return 0;
g_cpu.A[0]=0x578eeu;
slot=57;break;}
case 0x57314: { next=0x5731a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5731au);
next=target;
slot=58;break;}
case 0x5731a: { next=0x57324;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\xea\x00\xff\xd6\x42",10))return 0;
uint32_t value=m68k_read16(0xff01eau);
m68k_write16(0xffd642u,(uint16_t)(value));
render_nz(value,2);
slot=59;break;}
case 0x57324: { next=0x5732c;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<3;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=60;break;}
case 0x5732c: { next=0x57330;
if(memcmp(g_rom+pc,"\x61\x00\x04\x2a",4))return 0;
uint32_t target=0x57758u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57330u);
next=target;
slot=61;break;}
case 0x57330: { next=0x57334;
if(memcmp(g_rom+pc,"\x61\x00\x04\xc6",4))return 0;
uint32_t target=0x577f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57334u);
next=target;
slot=62;break;}
case 0x57334: { next=0x5733c;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<3;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=63;break;}
case 0x5733c: { next=0x5733e;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=64;break;}
case 0x5733e: { next=0x57346;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x02\x00\xff\xd6\x54",8))return 0;
uint32_t value=0x2u & 0xffu;
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=65;break;}
case 0x57346: { next=0x5734c;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=66;break;}
case 0x5734c: { next=0x57350;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=67;break;}
case 0x57350: { next=0x57354;
if(memcmp(g_rom+pc,"\x61\x00\x00\x90",4))return 0;
uint32_t target=0x573e2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57354u);
next=target;
slot=68;break;}
case 0x57354: { next=0x5735a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=69;break;}
case 0x5735a: { next=0x57360;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=70;break;}
case 0x57360: { next=0x57368;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=71;break;}
case 0x57368: { next=0x57370;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=72;break;}
case 0x57370: { next=0x57376;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=73;break;}
case 0x57376: { next=0x57378;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=74;break;}
case 0x5739e: { next=0x573a6;
if(memcmp(g_rom+pc,"\x0c\x79\x07\x08\x00\xff\x9f\x70",8))return 0;
uint32_t b=0x708u & 0xffffu;
uint32_t a=m68k_read16(0xff9f70u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=75;break;}
case 0x573a6: { next=0x573aa;
if(memcmp(g_rom+pc,"\x6f\x00\x00\x38",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x573e0u:next;
slot=76;break;}
case 0x573aa: { next=0x573b2;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=77;break;}
case 0x573b2: { next=0x573b6;
if(memcmp(g_rom+pc,"\x67\x00\x00\x24",4))return 0;
next=((g_cpu.SR&4)!=0)?0x573d8u:next;
slot=78;break;}
case 0x573b6: { next=0x573ba;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xd7",4))return 0;
uint32_t value=0xd7u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=79;break;}
case 0x573ba: { next=0x573c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x573c0u);
next=target;
slot=80;break;}
case 0x573c0: { next=0x573c2;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=81;break;}
case 0x573c2: { next=0x573c6;
if(memcmp(g_rom+pc,"\x08\xc7\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[7]&(1u<<1))?0:4);
g_cpu.D[7]|=(1u<<1);
slot=82;break;}
case 0x573c6: { next=0x573ca;
if(memcmp(g_rom+pc,"\x61\x00\x00\xbe",4))return 0;
uint32_t target=0x57486u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x573cau);
next=target;
slot=83;break;}
case 0x573ca: { next=0x573ce;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=84;break;}
case 0x573ce: { next=0x573d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x573d4u);
next=target;
slot=85;break;}
case 0x573d4: { next=0x573d8;
if(memcmp(g_rom+pc,"\x60\x00\xff\xd4",4))return 0;
next=(1)?0x573aau:next;
slot=86;break;}
case 0x573d8: { next=0x573da;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=87;break;}
case 0x573da: { next=0x573e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x71\xec",6))return 0;
next=0x571ecu;
slot=88;break;}
case 0x573e0: { next=0x573e2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=89;break;}
case 0x573e2: { next=0x573e4;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=90;break;}
case 0x573e4: { next=0x573ea;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x54",6))return 0;
uint32_t value=m68k_read8(0xffd654u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=91;break;}
case 0x573ea: { next=0x573ee;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=92;break;}
case 0x573ee: { next=0x573f4;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x79\x1a",6))return 0;
g_cpu.A[0]=0x5791au;
slot=93;break;}
case 0x573f4: { next=0x573fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x6a",6))return 0;
uint32_t target=0x5f66au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x573fau);
next=target;
slot=94;break;}
case 0x573fa: { next=0x573fc;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=95;break;}
case 0x573fc: { next=0x57402;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=96;break;}
case 0x57402: { next=0x57406;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=97;break;}
case 0x57406: { next=0x5740c;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x79\x1a",6))return 0;
g_cpu.A[0]=0x5791au;
slot=98;break;}
case 0x5740c: { next=0x57412;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x38",6))return 0;
uint32_t target=0x5f638u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57412u);
next=target;
slot=99;break;}
case 0x57412: { next=0x57414;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=100;break;}
case 0x57414: { next=0x5741c;
if(memcmp(g_rom+pc,"\x08\x39\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=101;break;}
case 0x5741c: { next=0x57420;
if(memcmp(g_rom+pc,"\x67\x00\x00\x34",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57452u:next;
slot=102;break;}
case 0x57420: { next=0x57424;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=103;break;}
case 0x57424: { next=0x5742a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5742au);
next=target;
slot=104;break;}
case 0x5742a: { next=0x57430;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x01\xfa",6))return 0;
uint32_t value=m68k_read32(0xff01fau);
g_cpu.D[7]=value;
render_nz(value,4);
slot=105;break;}
case 0x57430: { next=0x57438;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=106;break;}
case 0x57438: { next=0x5743c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x40",4))return 0;
next=((g_cpu.SR&4)==0)?0x5747au:next;
slot=107;break;}
case 0x5743c: { next=0x57442;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x02\x02",6))return 0;
uint32_t value=m68k_read32(0xff0202u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=108;break;}
case 0x57442: { next=0x5744a;
if(memcmp(g_rom+pc,"\x08\x39\x00\x01\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=109;break;}
case 0x5744a: { next=0x5744e;
if(memcmp(g_rom+pc,"\x66\x00\x00\x2e",4))return 0;
next=((g_cpu.SR&4)==0)?0x5747au:next;
slot=110;break;}
case 0x5744e: { next=0x57452;
if(memcmp(g_rom+pc,"\x60\x00\x00\x76",4))return 0;
next=(1)?0x574c6u:next;
slot=111;break;}
case 0x57452: { next=0x57458;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x01\xfe",6))return 0;
uint32_t value=m68k_read32(0xff01feu);
g_cpu.D[7]=value;
render_nz(value,4);
slot=112;break;}
case 0x57458: { next=0x57460;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=113;break;}
case 0x57460: { next=0x57464;
if(memcmp(g_rom+pc,"\x66\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)==0)?0x5747au:next;
slot=114;break;}
case 0x57464: { next=0x5746a;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x02\x06",6))return 0;
uint32_t value=m68k_read32(0xff0206u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=115;break;}
case 0x5746a: { next=0x57472;
if(memcmp(g_rom+pc,"\x08\x39\x00\x01\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=116;break;}
case 0x57472: { next=0x57476;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5747au:next;
slot=117;break;}
case 0x57476: { next=0x5747a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x4e",4))return 0;
next=(1)?0x574c6u:next;
slot=118;break;}
case 0x5747a: { next=0x5747c;
if(memcmp(g_rom+pc,"\x4a\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
render_nz(value,4);
slot=119;break;}
case 0x5747c: { next=0x57480;
if(memcmp(g_rom+pc,"\x67\x00\x00\x48",4))return 0;
next=((g_cpu.SR&4)!=0)?0x574c6u:next;
slot=120;break;}
case 0x57480: { next=0x57486;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=121;break;}
case 0x57486: { next=0x5748e;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=122;break;}
case 0x5748e: { next=0x57492;
if(memcmp(g_rom+pc,"\x08\x07\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=123;break;}
case 0x57492: { next=0x57496;
if(memcmp(g_rom+pc,"\x66\x00\x00\x34",4))return 0;
next=((g_cpu.SR&4)==0)?0x574c8u:next;
slot=124;break;}
case 0x57496: { next=0x5749a;
if(memcmp(g_rom+pc,"\x08\x07\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=125;break;}
case 0x5749a: { next=0x5749e;
if(memcmp(g_rom+pc,"\x66\x00\x00\x62",4))return 0;
next=((g_cpu.SR&4)==0)?0x574feu:next;
slot=126;break;}
case 0x5749e: { next=0x574a2;
if(memcmp(g_rom+pc,"\x08\x07\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=127;break;}
case 0x574a2: { next=0x574a6;
if(memcmp(g_rom+pc,"\x66\x00\x00\xae",4))return 0;
next=((g_cpu.SR&4)==0)?0x57552u:next;
slot=128;break;}
case 0x574a6: { next=0x574aa;
if(memcmp(g_rom+pc,"\x08\x07\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=129;break;}
case 0x574aa: { next=0x574ae;
if(memcmp(g_rom+pc,"\x66\x00\x00\x88",4))return 0;
next=((g_cpu.SR&4)==0)?0x57534u:next;
slot=130;break;}
case 0x574ae: { next=0x574b2;
if(memcmp(g_rom+pc,"\x08\x07\x00\x07",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<7))?0:4);
slot=131;break;}
case 0x574b2: { next=0x574b6;
if(memcmp(g_rom+pc,"\x66\x00\x01\x20",4))return 0;
next=((g_cpu.SR&4)==0)?0x575d4u:next;
slot=132;break;}
case 0x574b6: { next=0x574ba;
if(memcmp(g_rom+pc,"\x08\x07\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=133;break;}
case 0x574ba: { next=0x574be;
if(memcmp(g_rom+pc,"\x66\x00\x00\xb6",4))return 0;
next=((g_cpu.SR&4)==0)?0x57572u:next;
slot=134;break;}
case 0x574be: { next=0x574c2;
if(memcmp(g_rom+pc,"\x08\x07\x00\x04",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<4))?0:4);
slot=135;break;}
case 0x574c2: { next=0x574c6;
if(memcmp(g_rom+pc,"\x66\x00\x00\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x575b0u:next;
slot=136;break;}
case 0x574c6: { next=0x574c8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=137;break;}
case 0x574c8: { next=0x574d0;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x00\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x0u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=138;break;}
case 0x574d0: { next=0x574d4;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x574f4u:next;
slot=139;break;}
case 0x574d4: { next=0x574de;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=140;break;}
case 0x574de: { next=0x574e4;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=141;break;}
case 0x574e4: { next=0x574e8;
if(memcmp(g_rom+pc,"\x61\x00\xfe\xfc",4))return 0;
uint32_t target=0x573e2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x574e8u);
next=target;
slot=142;break;}
case 0x574e8: { next=0x574ec;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=143;break;}
case 0x574ec: { next=0x574f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x574f2u);
next=target;
slot=144;break;}
case 0x574f2: { next=0x574f4;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=145;break;}
case 0x574f4: { next=0x574fc;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=146;break;}
case 0x574fc: { next=0x574fe;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=147;break;}
case 0x574fe: { next=0x57506;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=148;break;}
case 0x57506: { next=0x5750a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5752au:next;
slot=149;break;}
case 0x5750a: { next=0x57514;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=150;break;}
case 0x57514: { next=0x5751a;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=151;break;}
case 0x5751a: { next=0x5751e;
if(memcmp(g_rom+pc,"\x61\x00\xfe\xc6",4))return 0;
uint32_t target=0x573e2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5751eu);
next=target;
slot=152;break;}
case 0x5751e: { next=0x57522;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=153;break;}
case 0x57522: { next=0x57528;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57528u);
next=target;
slot=154;break;}
case 0x57528: { next=0x5752a;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=155;break;}
case 0x5752a: { next=0x57532;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=156;break;}
case 0x57532: { next=0x57534;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=157;break;}
case 0x57534: { next=0x5753a;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
render_nz(value,1);
slot=158;break;}
case 0x5753a: { next=0x5753e;
if(memcmp(g_rom+pc,"\x66\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&4)==0)?0x57546u:next;
slot=159;break;}
case 0x5753e: { next=0x57546;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=160;break;}
case 0x57546: { next=0x5754c;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xd6\x59",6))return 0;
m68k_write8(0xffd659u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=161;break;}
case 0x5754c: { next=0x57550;
if(memcmp(g_rom+pc,"\x61\x00\x00\xa0",4))return 0;
uint32_t target=0x575eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57550u);
next=target;
slot=162;break;}
case 0x57550: { next=0x57552;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=163;break;}
case 0x57552: { next=0x57558;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
render_nz(value,1);
slot=164;break;}
case 0x57558: { next=0x5755c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&4)==0)?0x57564u:next;
slot=165;break;}
case 0x5755c: { next=0x57564;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=166;break;}
case 0x57564: { next=0x5756c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x59",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd659u,(uint8_t)(value));
render_nz(value,1);
slot=167;break;}
case 0x5756c: { next=0x57570;
if(memcmp(g_rom+pc,"\x61\x00\x00\x80",4))return 0;
uint32_t target=0x575eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57570u);
next=target;
slot=168;break;}
case 0x57570: { next=0x57572;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=169;break;}
case 0x57572: { next=0x5757a;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x04\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<4;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=170;break;}
case 0x5757a: { next=0x57582;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=171;break;}
case 0x57582: { next=0x57588;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57588u);
next=target;
slot=172;break;}
case 0x57588: { next=0x57590;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x6e\x00\xff\xd6\x56",8))return 0;
uint32_t b=0x6eu & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=173;break;}
case 0x57590: { next=0x57592;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x5759cu:next;
slot=174;break;}
case 0x57592: { next=0x5759a;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x7d\x00\xff\xd6\x56",8))return 0;
uint32_t b=0x7du & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=175;break;}
case 0x5759a: { next=0x5759c;
if(memcmp(g_rom+pc,"\x63\x12",2))return 0;
next=((g_cpu.SR&5)!=0)?0x575aeu:next;
slot=176;break;}
case 0x5759c: { next=0x5759e;
if(memcmp(g_rom+pc,"\x42\x80",2))return 0;
g_cpu.D[0]=0;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=177;break;}
case 0x5759e: { next=0x575a4;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=178;break;}
case 0x575a4: { next=0x575a6;
if(memcmp(g_rom+pc,"\x3f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=179;break;}
case 0x575a6: { next=0x575ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x575acu);
next=target;
slot=180;break;}
case 0x575ac: { next=0x575ae;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=181;break;}
case 0x575ae: { next=0x575b0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=182;break;}
case 0x575b0: { next=0x575b8;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x04\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<4;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=183;break;}
case 0x575b8: { next=0x575c0;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=184;break;}
case 0x575c0: { next=0x575c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x575c6u);
next=target;
slot=185;break;}
case 0x575c6: { next=0x575ca;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x3c",4))return 0;
uint32_t value=0x3cu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=186;break;}
case 0x575ca: { next=0x575d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x575d0u);
next=target;
slot=187;break;}
case 0x575d0: { next=0x575d2;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=188;break;}
case 0x575d2: { next=0x575d4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=189;break;}
case 0x575d4: { next=0x575dc;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x02\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x2u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=190;break;}
case 0x575dc: { next=0x575e0;
if(memcmp(g_rom+pc,"\x67\x00\x02\x44",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57822u:next;
slot=191;break;}
case 0x575e0: { next=0x575e8;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=192;break;}
case 0x575e8: { next=0x575ec;
if(memcmp(g_rom+pc,"\x67\x00\x02\x7a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57864u:next;
slot=193;break;}
case 0x575ec: { next=0x575ee;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=194;break;}
case 0x575ee: { next=0x575f0;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=195;break;}
case 0x575f0: { next=0x575f6;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=196;break;}
case 0x575f6: { next=0x575f8;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=197;break;}
case 0x575f8: { next=0x575fe;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x78\x76",6))return 0;
g_cpu.A[0]=0x57876u;
slot=198;break;}
case 0x575fe: { next=0x57602;
if(memcmp(g_rom+pc,"\x20\x30\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=199;break;}
case 0x57602: { next=0x57606;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5760au:next;
slot=200;break;}
case 0x57606: { next=0x57608;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=201;break;}
case 0x57608: { next=0x5760a;
if(memcmp(g_rom+pc,"\x4e\x90",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[0] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5760au);
next=target;
slot=202;break;}
case 0x5760a: { next=0x5760c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=203;break;}
case 0x5765a: { next=0x57664;
if(memcmp(g_rom+pc,"\x23\xf9\x00\xff\xd6\x42\x00\xff\x01\xea",10))return 0;
uint32_t value=m68k_read32(0xffd642u);
m68k_write32(0xff01eau,(uint32_t)(value));
render_nz(value,4);
slot=204;break;}
case 0x57664: { next=0x5766a;
if(memcmp(g_rom+pc,"\xd1\x79\x00\xff\x01\xea",6))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=m68k_read16(0xff01eau);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff01eau,(uint16_t)(value));
slot=205;break;}
case 0x5766a: { next=0x5766e;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x15",4))return 0;
uint32_t value=0x15u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=206;break;}
case 0x5766e: { next=0x57672;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=207;break;}
case 0x57672: { next=0x57676;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=208;break;}
case 0x57676: { next=0x5767c;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=209;break;}
case 0x5767c: { next=0x57682;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57682u);
next=target;
slot=210;break;}
case 0x57682: { next=0x57684;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=211;break;}
case 0x57684: { next=0x5768a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=212;break;}
case 0x5768a: { next=0x5768c;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=213;break;}
case 0x5768c: { next=0x5768e;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=214;break;}
case 0x5768e: { next=0x57690;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=215;break;}
case 0x57690: { next=0x57698;
if(memcmp(g_rom+pc,"\x08\x39\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=216;break;}
case 0x57698: { next=0x5769c;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x576a8u:next;
slot=217;break;}
case 0x5769c: { next=0x576a2;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[1]=0xff38a4u;
slot=218;break;}
case 0x576a2: { next=0x576a8;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (8)),(uint16_t)(value));
render_nz(value,2);
slot=219;break;}
case 0x576a8: { next=0x576aa;
if(memcmp(g_rom+pc,"\x42\x84",2))return 0;
g_cpu.D[4]=0;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=220;break;}
case 0x576aa: { next=0x576ac;
if(memcmp(g_rom+pc,"\x18\x13",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[4]=(g_cpu.D[4]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=221;break;}
case 0x576ac: { next=0x576ae;
if(memcmp(g_rom+pc,"\x10\x04",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=222;break;}
case 0x576ae: { next=0x576b2;
if(memcmp(g_rom+pc,"\x80\xfc\x00\x64",4))return 0;
uint32_t divisor=0x64u & 0xffffu;
if(!divisor)return 0;
uint32_t dividend=g_cpu.D[0];
uint32_t quotient=dividend/divisor;
if(quotient>65535u){g_cpu.SR=(g_cpu.SR&~15u)|10u;}else{
uint32_t remainder=dividend%divisor;
g_cpu.D[0]=(remainder<<16)|quotient;
g_cpu.SR=(g_cpu.SR&~15u)|((quotient&32768u)?8u:0u)|(!quotient?4u:0u);
}
slot=223;break;}
case 0x576b2: { next=0x576b6;
if(memcmp(g_rom+pc,"\x06\x00\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=224;break;}
case 0x576b6: { next=0x576b8;
if(memcmp(g_rom+pc,"\x10\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (0)),(uint8_t)(value));
g_cpu.A[0]+=1;
render_nz(value,1);
slot=225;break;}
case 0x576b8: { next=0x576bc;
if(memcmp(g_rom+pc,"\x04\x00\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=226;break;}
case 0x576bc: { next=0x576c0;
if(memcmp(g_rom+pc,"\xc0\xfc\x00\x64",4))return 0;
uint32_t value=0x64u & 0xffffu;
g_cpu.D[0]=(uint32_t)(uint16_t)g_cpu.D[0]*value;
render_nz(g_cpu.D[0],4);
slot=227;break;}
case 0x576c0: { next=0x576c2;
if(memcmp(g_rom+pc,"\x98\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=228;break;}
case 0x576c2: { next=0x576c4;
if(memcmp(g_rom+pc,"\x10\x04",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=229;break;}
case 0x576c4: { next=0x576c8;
if(memcmp(g_rom+pc,"\x80\xfc\x00\x0a",4))return 0;
uint32_t divisor=0xau & 0xffffu;
if(!divisor)return 0;
uint32_t dividend=g_cpu.D[0];
uint32_t quotient=dividend/divisor;
if(quotient>65535u){g_cpu.SR=(g_cpu.SR&~15u)|10u;}else{
uint32_t remainder=dividend%divisor;
g_cpu.D[0]=(remainder<<16)|quotient;
g_cpu.SR=(g_cpu.SR&~15u)|((quotient&32768u)?8u:0u)|(!quotient?4u:0u);
}
slot=230;break;}
case 0x576c8: { next=0x576cc;
if(memcmp(g_rom+pc,"\x06\x00\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=231;break;}
case 0x576cc: { next=0x576ce;
if(memcmp(g_rom+pc,"\x10\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (0)),(uint8_t)(value));
g_cpu.A[0]+=1;
render_nz(value,1);
slot=232;break;}
case 0x576ce: { next=0x576d2;
if(memcmp(g_rom+pc,"\x04\x00\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=233;break;}
case 0x576d2: { next=0x576d6;
if(memcmp(g_rom+pc,"\xc0\xfc\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(uint32_t)(uint16_t)g_cpu.D[0]*value;
render_nz(g_cpu.D[0],4);
slot=234;break;}
case 0x576d6: { next=0x576d8;
if(memcmp(g_rom+pc,"\x98\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=235;break;}
case 0x576d8: { next=0x576dc;
if(memcmp(g_rom+pc,"\x06\x44\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=236;break;}
case 0x576dc: { next=0x576de;
if(memcmp(g_rom+pc,"\x10\xc4",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (0)),(uint8_t)(value));
g_cpu.A[0]+=1;
render_nz(value,1);
slot=237;break;}
case 0x576de: { next=0x576e2;
if(memcmp(g_rom+pc,"\x10\xbc\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=238;break;}
case 0x576e2: { next=0x576e8;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=239;break;}
case 0x576e8: { next=0x576ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x576eeu);
next=target;
slot=240;break;}
case 0x576ee: { next=0x576f4;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
render_nz(value,1);
slot=241;break;}
case 0x576f4: { next=0x576f8;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x57708u:next;
slot=242;break;}
case 0x576f8: { next=0x576fc;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xaf",4))return 0;
uint32_t value=0xafu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=243;break;}
case 0x576fc: { next=0x57702;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57702u);
next=target;
slot=244;break;}
case 0x57702: { next=0x57704;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=245;break;}
case 0x57704: { next=0x57708;
if(memcmp(g_rom+pc,"\x60\x00\x00\x14",4))return 0;
next=(1)?0x5771au:next;
slot=246;break;}
case 0x57708: { next=0x57710;
if(memcmp(g_rom+pc,"\x08\x39\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=247;break;}
case 0x57710: { next=0x57714;
if(memcmp(g_rom+pc,"\x66\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)==0)?0x5771au:next;
slot=248;break;}
case 0x57714: { next=0x5771a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5771au);
next=target;
slot=249;break;}
case 0x5771a: { next=0x5771c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=250;break;}
case 0x57758: { next=0x5775a;
if(memcmp(g_rom+pc,"\x70\x28",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[0],4);
slot=251;break;}
case 0x5775a: { next=0x5775e;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=252;break;}
case 0x5775e: { next=0x57764;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x78\x92",6))return 0;
uint32_t value=0x57892u & 0xffffffffu;
g_cpu.A[2]=value;
slot=253;break;}
case 0x57764: { next=0x5776a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\x02\x22",6))return 0;
uint32_t value=0xff0222u & 0xffffffffu;
g_cpu.A[3]=value;
slot=254;break;}
case 0x5776a: { next=0x5776e;
if(memcmp(g_rom+pc,"\x61\x00\xfe\xee",4))return 0;
uint32_t target=0x5765au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5776eu);
next=target;
slot=255;break;}
case 0x5776e: { next=0x57770;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=256;break;}
case 0x577f8: { next=0x577fa;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=257;break;}
case 0x577fa: { next=0x577fc;
if(memcmp(g_rom+pc,"\x72\x0e",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[1],4);
slot=258;break;}
case 0x577fc: { next=0x57802;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x78\x16",6))return 0;
uint32_t value=0x57816u & 0xffffffffu;
g_cpu.A[1]=value;
slot=259;break;}
case 0x57802: { next=0x57808;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x24\x66",6))return 0;
uint32_t value=0x52466u & 0xffffffffu;
g_cpu.A[2]=value;
slot=260;break;}
case 0x57808: { next=0x5780e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\x02\x25",6))return 0;
uint32_t value=0xff0225u & 0xffffffffu;
g_cpu.A[3]=value;
slot=261;break;}
case 0x5780e: { next=0x57814;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x80\x0c",6))return 0;
uint32_t target=0x5800cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57814u);
next=target;
slot=262;break;}
case 0x57814: { next=0x57816;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=263;break;}
case 0x57822: { next=0x57824;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=264;break;}
case 0x57824: { next=0x5782a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x78\x6e",6))return 0;
uint32_t value=0x5786eu & 0xffffffffu;
g_cpu.A[2]=value;
slot=265;break;}
case 0x5782a: { next=0x57830;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57830u);
next=target;
slot=266;break;}
case 0x57830: { next=0x57836;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=267;break;}
case 0x57836: { next=0x5783c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=268;break;}
case 0x5783c: { next=0x57844;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=269;break;}
case 0x57844: { next=0x5784c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x04\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=270;break;}
case 0x5784c: { next=0x57852;
if(memcmp(g_rom+pc,"\x20\x3c\xfe\xdc\xba\x98",6))return 0;
uint32_t value=0xfedcba98u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=271;break;}
case 0x57852: { next=0x57856;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=272;break;}
case 0x57856: { next=0x5785c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x88\xba",6))return 0;
uint32_t target=0x588bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5785cu);
next=target;
slot=273;break;}
case 0x5785c: { next=0x5785e;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=274;break;}
case 0x5785e: { next=0x57864;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x71\xc6",6))return 0;
next=0x571c6u;
slot=275;break;}
case 0x57864: { next=0x5786c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x55",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd655u,(uint8_t)(value));
render_nz(value,1);
slot=276;break;}
case 0x5786c: { next=0x5786e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=277;break;}
case 0x5793a: { next=0x57940;
if(memcmp(g_rom+pc,"\x1f\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.A[7]-=2;
m68k_write8((uint32_t)(g_cpu.A[7] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=278;break;}
case 0x57940: { next=0x57946;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x02\x1e",6))return 0;
m68k_write8(0xff021eu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=279;break;}
case 0x57946: { next=0x5794a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x8a",4))return 0;
uint32_t target=0x579d2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5794au);
next=target;
slot=280;break;}
case 0x5794a: { next=0x57950;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf9\xba",6))return 0;
uint32_t target=0x5f9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57950u);
next=target;
slot=281;break;}
case 0x57950: { next=0x57956;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xa8",6))return 0;
uint32_t target=0x143a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57956u);
next=target;
slot=282;break;}
case 0x57956: { next=0x5795a;
if(memcmp(g_rom+pc,"\x61\x00\x02\x76",4))return 0;
uint32_t target=0x57bceu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5795au);
next=target;
slot=283;break;}
case 0x5795a: { next=0x5795e;
if(memcmp(g_rom+pc,"\x61\x00\x01\xfc",4))return 0;
uint32_t target=0x57b58u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5795eu);
next=target;
slot=284;break;}
case 0x5795e: { next=0x57964;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x55",6))return 0;
uint32_t value=m68k_read8(0xffd655u);
render_nz(value,1);
slot=285;break;}
case 0x57964: { next=0x57968;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5796cu:next;
slot=286;break;}
case 0x57968: { next=0x5796c;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe0",4))return 0;
next=(1)?0x5794au:next;
slot=287;break;}
case 0x5796c: { next=0x57976;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\xd6\x44\x00\xff\x01\x4c",10))return 0;
uint32_t value=m68k_read16(0xffd644u);
m68k_write16(0xff014cu,(uint16_t)(value));
render_nz(value,2);
slot=288;break;}
case 0x57976: { next=0x5797c;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=289;break;}
case 0x5797c: { next=0x57982;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x79\xca",6))return 0;
g_cpu.A[0]=0x579cau;
slot=290;break;}
case 0x57982: { next=0x57984;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=291;break;}
case 0x57984: { next=0x5798c;
if(memcmp(g_rom+pc,"\x33\xf0\x00\x00\x00\xff\x00\x16",8))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
m68k_write16(0xff0016u,(uint16_t)(value));
render_nz(value,2);
slot=292;break;}
case 0x5798c: { next=0x57992;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x00\x16",6))return 0;
uint32_t value=m68k_read16(0xff0016u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=293;break;}
case 0x57992: { next=0x57996;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=294;break;}
case 0x57996: { next=0x5799a;
if(memcmp(g_rom+pc,"\x32\x3c\xff\xff",4))return 0;
uint32_t value=0xffffu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=295;break;}
case 0x5799a: { next=0x579a0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x80\xe2",6))return 0;
uint32_t value=0x580e2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=296;break;}
case 0x579a0: { next=0x579a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579a6u);
next=target;
slot=297;break;}
case 0x579a6: { next=0x579ac;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=298;break;}
case 0x579ac: { next=0x579b2;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=299;break;}
case 0x579b2: { next=0x579ba;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=300;break;}
case 0x579ba: { next=0x579c2;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=301;break;}
case 0x579c2: { next=0x579c8;
if(memcmp(g_rom+pc,"\x13\xdf\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=302;break;}
case 0x579c8: { next=0x579ca;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=303;break;}
case 0x579d2: { next=0x579d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0a\x10",6))return 0;
uint32_t target=0x10a10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579d8u);
next=target;
slot=304;break;}
case 0x579d8: { next=0x579de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579deu);
next=target;
slot=305;break;}
case 0x579de: { next=0x579e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x9c",6))return 0;
uint32_t target=0x5f69cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579e4u);
next=target;
slot=306;break;}
case 0x579e4: { next=0x579ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\x96",6))return 0;
uint32_t target=0x5eb96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579eau);
next=target;
slot=307;break;}
case 0x579ea: { next=0x579f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xae",6))return 0;
uint32_t target=0x5f6aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579f0u);
next=target;
slot=308;break;}
case 0x579f0: { next=0x579f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xc4",6))return 0;
uint32_t target=0x5f6c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x579f6u);
next=target;
slot=309;break;}
case 0x579f6: { next=0x579fe;
if(memcmp(g_rom+pc,"\x33\xfc\x87\x00\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8700u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=310;break;}
case 0x579fe: { next=0x57a04;
if(memcmp(g_rom+pc,"\x2c\x7c\x00\x00\x00\x00",6))return 0;
uint32_t value=0x0u & 0xffffffffu;
g_cpu.A[6]=value;
slot=311;break;}
case 0x57a04: { next=0x57a0e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf8\xdc\x00\xff\x01\xe2",10))return 0;
uint32_t value=0x5f8dcu & 0xffffffffu;
m68k_write32(0xff01e2u,(uint32_t)(value));
render_nz(value,4);
slot=312;break;}
case 0x57a0e: { next=0x57a16;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=313;break;}
case 0x57a16: { next=0x57a1e;
if(memcmp(g_rom+pc,"\x33\xfc\x8b\x02\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8b02u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=314;break;}
case 0x57a1e: { next=0x57a22;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x3c",4))return 0;
uint32_t value=0x3cu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=315;break;}
case 0x57a22: { next=0x57a28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a28u);
next=target;
slot=316;break;}
case 0x57a28: { next=0x57a2a;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=317;break;}
case 0x57a2a: { next=0x57a32;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\x01\xea",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=318;break;}
case 0x57a32: { next=0x57a38;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x14\x94",6))return 0;
g_cpu.A[1]=0xff1494u;
slot=319;break;}
case 0x57a38: { next=0x57a3e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x3f\xac\xb6",6))return 0;
g_cpu.A[0]=0x3facb6u;
slot=320;break;}
case 0x57a3e: { next=0x57a44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfc\xa2",6))return 0;
uint32_t target=0x5fca2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a44u);
next=target;
slot=321;break;}
case 0x57a44: { next=0x57a48;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=322;break;}
case 0x57a48: { next=0x57a4e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xf6",6))return 0;
uint32_t target=0x5f5f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a4eu);
next=target;
slot=323;break;}
case 0x57a4e: { next=0x57a54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xce",6))return 0;
uint32_t target=0xe7ceu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a54u);
next=target;
slot=324;break;}
case 0x57a54: { next=0x57a5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\x76",6))return 0;
uint32_t target=0x34476u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a5au);
next=target;
slot=325;break;}
case 0x57a5a: { next=0x57a60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\x5e",6))return 0;
uint32_t target=0x1445eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a60u);
next=target;
slot=326;break;}
case 0x57a60: { next=0x57a66;
if(memcmp(g_rom+pc,"\x22\x7c\x00\xff\xd6\x5a",6))return 0;
uint32_t value=0xffd65au & 0xffffffffu;
g_cpu.A[1]=value;
slot=327;break;}
case 0x57a66: { next=0x57a68;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=328;break;}
case 0x57a68: { next=0x57a72;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f708u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=329;break;}
case 0x57a72: { next=0x57a78;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a78u);
next=target;
slot=330;break;}
case 0x57a78: { next=0x57a7a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=331;break;}
case 0x57a7a: { next=0x57a84;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\xd0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f7d0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=332;break;}
case 0x57a84: { next=0x57a8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57a8au);
next=target;
slot=333;break;}
case 0x57a8a: { next=0x57a92;
if(memcmp(g_rom+pc,"\x33\xfc\x0f\x1f\x00\xff\xe7\xba",8))return 0;
uint32_t value=0xf1fu & 0xffffu;
m68k_write16(0xffe7bau,(uint16_t)(value));
render_nz(value,2);
slot=334;break;}
case 0x57a92: { next=0x57a9a;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x20\x00\xff\xe7\xb8",8))return 0;
uint32_t value=0x20u & 0xffffu;
m68k_write16(0xffe7b8u,(uint16_t)(value));
render_nz(value,2);
slot=335;break;}
case 0x57a9a: { next=0x57aa0;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x81\x50",6))return 0;
g_cpu.A[0]=0x58150u;
slot=336;break;}
case 0x57aa0: { next=0x57aa6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57aa6u);
next=target;
slot=337;break;}
case 0x57aa6: { next=0x57ab0;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\xea\x00\xff\xd6\x42",10))return 0;
uint32_t value=m68k_read16(0xff01eau);
m68k_write16(0xffd642u,(uint16_t)(value));
render_nz(value,2);
slot=338;break;}
case 0x57ab0: { next=0x57ab6;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x00\x16",6))return 0;
uint32_t value=m68k_read16(0xff0016u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=339;break;}
case 0x57ab6: { next=0x57aba;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=340;break;}
case 0x57aba: { next=0x57ac0;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x79\xca",6))return 0;
g_cpu.A[0]=0x579cau;
slot=341;break;}
case 0x57ac0: { next=0x57ac4;
if(memcmp(g_rom+pc,"\x0c\x42\x00\x04",4))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=342;break;}
case 0x57ac4: { next=0x57ac8;
if(memcmp(g_rom+pc,"\x6d\x00\x00\x0a",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x57ad0u:next;
slot=343;break;}
case 0x57ac8: { next=0x57acc;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=344;break;}
case 0x57acc: { next=0x57ad0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x10",4))return 0;
next=(1)?0x57adeu:next;
slot=345;break;}
case 0x57ad0: { next=0x57ad2;
if(memcmp(g_rom+pc,"\x32\x18",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=346;break;}
case 0x57ad2: { next=0x57ad4;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=347;break;}
case 0x57ad4: { next=0x57ad8;
if(memcmp(g_rom+pc,"\x67\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57adeu:next;
slot=348;break;}
case 0x57ad8: { next=0x57ada;
if(memcmp(g_rom+pc,"\x52\x42",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=349;break;}
case 0x57ada: { next=0x57ade;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe4",4))return 0;
next=(1)?0x57ac0u:next;
slot=350;break;}
case 0x57ade: { next=0x57ae4;
if(memcmp(g_rom+pc,"\x13\xc2\x00\xff\xd6\x56",6))return 0;
uint32_t value=g_cpu.D[2] & 0xffu;
m68k_write8(0xffd656u,(uint8_t)(value));
render_nz(value,1);
slot=351;break;}
case 0x57ae4: { next=0x57aee;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\x4c\x00\xff\xd6\x44",10))return 0;
uint32_t value=m68k_read16(0xff014cu);
m68k_write16(0xffd644u,(uint16_t)(value));
render_nz(value,2);
slot=352;break;}
case 0x57aee: { next=0x57af6;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<3;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=353;break;}
case 0x57af6: { next=0x57afa;
if(memcmp(g_rom+pc,"\x61\x00\x02\x5c",4))return 0;
uint32_t target=0x57d54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57afau);
next=target;
slot=354;break;}
case 0x57afa: { next=0x57afe;
if(memcmp(g_rom+pc,"\x61\x00\x02\xb4",4))return 0;
uint32_t target=0x57db0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57afeu);
next=target;
slot=355;break;}
case 0x57afe: { next=0x57b02;
if(memcmp(g_rom+pc,"\x61\x00\x04\xf0",4))return 0;
uint32_t target=0x57ff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57b02u);
next=target;
slot=356;break;}
case 0x57b02: { next=0x57b0a;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<3;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=357;break;}
case 0x57b0a: { next=0x57b0c;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=358;break;}
case 0x57b0c: { next=0x57b14;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\xd6\x54",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=359;break;}
case 0x57b14: { next=0x57b1a;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=360;break;}
case 0x57b1a: { next=0x57b1e;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=361;break;}
case 0x57b1e: { next=0x57b22;
if(memcmp(g_rom+pc,"\x61\x00\x00\x7c",4))return 0;
uint32_t target=0x57b9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57b22u);
next=target;
slot=362;break;}
case 0x57b22: { next=0x57b28;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x5f\x94",6))return 0;
g_cpu.A[0]=0xff5f94u;
slot=363;break;}
case 0x57b28: { next=0x57b2c;
if(memcmp(g_rom+pc,"\x30\xbc\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=364;break;}
case 0x57b2c: { next=0x57b34;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=365;break;}
case 0x57b34: { next=0x57b3a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=366;break;}
case 0x57b3a: { next=0x57b40;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=367;break;}
case 0x57b40: { next=0x57b48;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=368;break;}
case 0x57b48: { next=0x57b50;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=369;break;}
case 0x57b50: { next=0x57b56;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=370;break;}
case 0x57b56: { next=0x57b58;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=371;break;}
case 0x57b58: { next=0x57b60;
if(memcmp(g_rom+pc,"\x0c\x79\x07\x08\x00\xff\x9f\x70",8))return 0;
uint32_t b=0x708u & 0xffffu;
uint32_t a=m68k_read16(0xff9f70u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=372;break;}
case 0x57b60: { next=0x57b64;
if(memcmp(g_rom+pc,"\x6f\x00\x00\x38",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x57b9au:next;
slot=373;break;}
case 0x57b64: { next=0x57b6c;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=374;break;}
case 0x57b6c: { next=0x57b70;
if(memcmp(g_rom+pc,"\x67\x00\x00\x24",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57b92u:next;
slot=375;break;}
case 0x57b70: { next=0x57b74;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xd7",4))return 0;
uint32_t value=0xd7u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=376;break;}
case 0x57b74: { next=0x57b7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57b7au);
next=target;
slot=377;break;}
case 0x57b7a: { next=0x57b7c;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=378;break;}
case 0x57b7c: { next=0x57b80;
if(memcmp(g_rom+pc,"\x08\xc7\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[7]&(1u<<1))?0:4);
g_cpu.D[7]|=(1u<<1);
slot=379;break;}
case 0x57b80: { next=0x57b84;
if(memcmp(g_rom+pc,"\x61\x00\x00\x80",4))return 0;
uint32_t target=0x57c02u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57b84u);
next=target;
slot=380;break;}
case 0x57b84: { next=0x57b88;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=381;break;}
case 0x57b88: { next=0x57b8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57b8eu);
next=target;
slot=382;break;}
case 0x57b8e: { next=0x57b92;
if(memcmp(g_rom+pc,"\x60\x00\xff\xd4",4))return 0;
next=(1)?0x57b64u:next;
slot=383;break;}
case 0x57b92: { next=0x57b94;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=384;break;}
case 0x57b94: { next=0x57b9a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x79\x6c",6))return 0;
next=0x5796cu;
slot=385;break;}
case 0x57b9a: { next=0x57b9c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=386;break;}
case 0x57b9c: { next=0x57b9e;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=387;break;}
case 0x57b9e: { next=0x57ba4;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x54",6))return 0;
uint32_t value=m68k_read8(0xffd654u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=388;break;}
case 0x57ba4: { next=0x57ba8;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=389;break;}
case 0x57ba8: { next=0x57bae;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x81\x8e",6))return 0;
g_cpu.A[0]=0x5818eu;
slot=390;break;}
case 0x57bae: { next=0x57bb4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x6a",6))return 0;
uint32_t target=0x5f66au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57bb4u);
next=target;
slot=391;break;}
case 0x57bb4: { next=0x57bb6;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=392;break;}
case 0x57bb6: { next=0x57bbc;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=393;break;}
case 0x57bbc: { next=0x57bc0;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=394;break;}
case 0x57bc0: { next=0x57bc6;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x81\x8e",6))return 0;
g_cpu.A[0]=0x5818eu;
slot=395;break;}
case 0x57bc6: { next=0x57bcc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x38",6))return 0;
uint32_t target=0x5f638u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57bccu);
next=target;
slot=396;break;}
case 0x57bcc: { next=0x57bce;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=397;break;}
case 0x57bce: { next=0x57bd4;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x01\xfe",6))return 0;
uint32_t value=m68k_read32(0xff01feu);
g_cpu.D[7]=value;
render_nz(value,4);
slot=398;break;}
case 0x57bd4: { next=0x57bdc;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=399;break;}
case 0x57bdc: { next=0x57be0;
if(memcmp(g_rom+pc,"\x66\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)==0)?0x57bf6u:next;
slot=400;break;}
case 0x57be0: { next=0x57be6;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x02\x06",6))return 0;
uint32_t value=m68k_read32(0xff0206u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=401;break;}
case 0x57be6: { next=0x57bee;
if(memcmp(g_rom+pc,"\x08\x39\x00\x01\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=402;break;}
case 0x57bee: { next=0x57bf2;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x57bf6u:next;
slot=403;break;}
case 0x57bf2: { next=0x57bf6;
if(memcmp(g_rom+pc,"\x60\x00\x00\x36",4))return 0;
next=(1)?0x57c2au:next;
slot=404;break;}
case 0x57bf6: { next=0x57bf8;
if(memcmp(g_rom+pc,"\x4a\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
render_nz(value,4);
slot=405;break;}
case 0x57bf8: { next=0x57bfc;
if(memcmp(g_rom+pc,"\x67\x00\x00\x30",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57c2au:next;
slot=406;break;}
case 0x57bfc: { next=0x57c02;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=407;break;}
case 0x57c02: { next=0x57c06;
if(memcmp(g_rom+pc,"\x08\x07\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=408;break;}
case 0x57c06: { next=0x57c0a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x24",4))return 0;
next=((g_cpu.SR&4)==0)?0x57c2cu:next;
slot=409;break;}
case 0x57c0a: { next=0x57c0e;
if(memcmp(g_rom+pc,"\x08\x07\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=410;break;}
case 0x57c0e: { next=0x57c12;
if(memcmp(g_rom+pc,"\x66\x00\x00\x4a",4))return 0;
next=((g_cpu.SR&4)==0)?0x57c5au:next;
slot=411;break;}
case 0x57c12: { next=0x57c16;
if(memcmp(g_rom+pc,"\x08\x07\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=412;break;}
case 0x57c16: { next=0x57c1a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x7c",4))return 0;
next=((g_cpu.SR&4)==0)?0x57c94u:next;
slot=413;break;}
case 0x57c1a: { next=0x57c1e;
if(memcmp(g_rom+pc,"\x08\x07\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=414;break;}
case 0x57c1e: { next=0x57c22;
if(memcmp(g_rom+pc,"\x66\x00\x00\x68",4))return 0;
next=((g_cpu.SR&4)==0)?0x57c88u:next;
slot=415;break;}
case 0x57c22: { next=0x57c26;
if(memcmp(g_rom+pc,"\x08\x07\x00\x07",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<7))?0:4);
slot=416;break;}
case 0x57c26: { next=0x57c2a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x7a",4))return 0;
next=((g_cpu.SR&4)==0)?0x57ca2u:next;
slot=417;break;}
case 0x57c2a: { next=0x57c2c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=418;break;}
case 0x57c2c: { next=0x57c34;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x00\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x0u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=419;break;}
case 0x57c34: { next=0x57c38;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57c58u:next;
slot=420;break;}
case 0x57c38: { next=0x57c42;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=421;break;}
case 0x57c42: { next=0x57c48;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=422;break;}
case 0x57c48: { next=0x57c4c;
if(memcmp(g_rom+pc,"\x61\x00\xff\x52",4))return 0;
uint32_t target=0x57b9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57c4cu);
next=target;
slot=423;break;}
case 0x57c4c: { next=0x57c50;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=424;break;}
case 0x57c50: { next=0x57c56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57c56u);
next=target;
slot=425;break;}
case 0x57c56: { next=0x57c58;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=426;break;}
case 0x57c58: { next=0x57c5a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=427;break;}
case 0x57c5a: { next=0x57c62;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=428;break;}
case 0x57c62: { next=0x57c66;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57c86u:next;
slot=429;break;}
case 0x57c66: { next=0x57c70;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=430;break;}
case 0x57c70: { next=0x57c76;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=431;break;}
case 0x57c76: { next=0x57c7a;
if(memcmp(g_rom+pc,"\x61\x00\xff\x24",4))return 0;
uint32_t target=0x57b9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57c7au);
next=target;
slot=432;break;}
case 0x57c7a: { next=0x57c7e;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=433;break;}
case 0x57c7e: { next=0x57c84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57c84u);
next=target;
slot=434;break;}
case 0x57c84: { next=0x57c86;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=435;break;}
case 0x57c86: { next=0x57c88;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=436;break;}
case 0x57c88: { next=0x57c8e;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xd6\x59",6))return 0;
m68k_write8(0xffd659u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=437;break;}
case 0x57c8e: { next=0x57c92;
if(memcmp(g_rom+pc,"\x61\x00\x00\x6e",4))return 0;
uint32_t target=0x57cfeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57c92u);
next=target;
slot=438;break;}
case 0x57c92: { next=0x57c94;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=439;break;}
case 0x57c94: { next=0x57c9c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x59",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd659u,(uint8_t)(value));
render_nz(value,1);
slot=440;break;}
case 0x57c9c: { next=0x57ca0;
if(memcmp(g_rom+pc,"\x61\x00\x00\x60",4))return 0;
uint32_t target=0x57cfeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57ca0u);
next=target;
slot=441;break;}
case 0x57ca0: { next=0x57ca2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=442;break;}
case 0x57ca2: { next=0x57caa;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x01\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=443;break;}
case 0x57caa: { next=0x57cae;
if(memcmp(g_rom+pc,"\x67\x00\x00\x10",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57cbcu:next;
slot=444;break;}
case 0x57cae: { next=0x57cb6;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=445;break;}
case 0x57cb6: { next=0x57cba;
if(memcmp(g_rom+pc,"\x67\x00\x04\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x580c6u:next;
slot=446;break;}
case 0x57cba: { next=0x57cbc;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=447;break;}
case 0x57cbc: { next=0x57cbe;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=448;break;}
case 0x57cbe: { next=0x57cc4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x80\xe2",6))return 0;
uint32_t value=0x580e2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=449;break;}
case 0x57cc4: { next=0x57cca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57ccau);
next=target;
slot=450;break;}
case 0x57cca: { next=0x57cd0;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=451;break;}
case 0x57cd0: { next=0x57cd6;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=452;break;}
case 0x57cd6: { next=0x57cde;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=453;break;}
case 0x57cde: { next=0x57ce6;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x04\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=454;break;}
case 0x57ce6: { next=0x57cec;
if(memcmp(g_rom+pc,"\x20\x3c\x89\xab\xcd\xef",6))return 0;
uint32_t value=0x89abcdefu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=455;break;}
case 0x57cec: { next=0x57cf0;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=456;break;}
case 0x57cf0: { next=0x57cf6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x88\xba",6))return 0;
uint32_t target=0x588bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57cf6u);
next=target;
slot=457;break;}
case 0x57cf6: { next=0x57cf8;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=458;break;}
case 0x57cf8: { next=0x57cfe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x79\x46",6))return 0;
next=0x57946u;
slot=459;break;}
case 0x57cfe: { next=0x57d00;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=460;break;}
case 0x57d00: { next=0x57d06;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=461;break;}
case 0x57d06: { next=0x57d08;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=462;break;}
case 0x57d08: { next=0x57d0e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x80\xec",6))return 0;
g_cpu.A[0]=0x580ecu;
slot=463;break;}
case 0x57d0e: { next=0x57d12;
if(memcmp(g_rom+pc,"\x20\x30\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=464;break;}
case 0x57d12: { next=0x57d16;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57d1au:next;
slot=465;break;}
case 0x57d16: { next=0x57d18;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=466;break;}
case 0x57d18: { next=0x57d1a;
if(memcmp(g_rom+pc,"\x4e\x90",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[0] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57d1au);
next=target;
slot=467;break;}
case 0x57d1a: { next=0x57d1c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=468;break;}
case 0x57d54: { next=0x57d56;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=469;break;}
case 0x57d56: { next=0x57d58;
if(memcmp(g_rom+pc,"\x72\x08",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[1],4);
slot=470;break;}
case 0x57d58: { next=0x57d5e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x81\x2c",6))return 0;
uint32_t value=0x5812cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=471;break;}
case 0x57d5e: { next=0x57d64;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x80\xfc",6))return 0;
uint32_t value=0x580fcu & 0xffffffffu;
g_cpu.A[2]=value;
slot=472;break;}
case 0x57d64: { next=0x57d6a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\xd6\x56",6))return 0;
uint32_t value=0xffd656u & 0xffffffffu;
g_cpu.A[3]=value;
slot=473;break;}
case 0x57d6a: { next=0x57d6e;
if(memcmp(g_rom+pc,"\x61\x00\x02\xa0",4))return 0;
uint32_t target=0x5800cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57d6eu);
next=target;
slot=474;break;}
case 0x57d6e: { next=0x57d70;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=475;break;}
case 0x57db0: { next=0x57db4;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=476;break;}
case 0x57db4: { next=0x57db8;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=477;break;}
case 0x57db8: { next=0x57dbc;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=478;break;}
case 0x57dbc: { next=0x57dc0;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=479;break;}
case 0x57dc0: { next=0x57dc6;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=480;break;}
case 0x57dc6: { next=0x57dcc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57dccu);
next=target;
slot=481;break;}
case 0x57dcc: { next=0x57dd2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\xc8",6))return 0;
uint32_t value=0xc8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=482;break;}
case 0x57dd2: { next=0x57dd4;
if(memcmp(g_rom+pc,"\x72\x0b",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[1],4);
slot=483;break;}
case 0x57dd4: { next=0x57dda;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x81\x44",6))return 0;
uint32_t value=0x58144u & 0xffffffffu;
g_cpu.A[1]=value;
slot=484;break;}
case 0x57dda: { next=0x57de0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x7e\x12",6))return 0;
uint32_t value=0x57e12u & 0xffffffffu;
g_cpu.A[2]=value;
slot=485;break;}
case 0x57de0: { next=0x57de6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\xd6\x44",6))return 0;
uint32_t value=0xffd644u & 0xffffffffu;
g_cpu.A[3]=value;
slot=486;break;}
case 0x57de6: { next=0x57de8;
if(memcmp(g_rom+pc,"\x52\x4b",2))return 0;
g_cpu.A[3]+=1;
slot=487;break;}
case 0x57de8: { next=0x57df0;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x07\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<7;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=488;break;}
case 0x57df0: { next=0x57df4;
if(memcmp(g_rom+pc,"\x61\x00\x02\x1a",4))return 0;
uint32_t target=0x5800cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57df4u);
next=target;
slot=489;break;}
case 0x57df4: { next=0x57dfc;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x07\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<7;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=490;break;}
case 0x57dfc: { next=0x57dfe;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=491;break;}
case 0x57ff0: { next=0x57ff2;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=492;break;}
case 0x57ff2: { next=0x57ff4;
if(memcmp(g_rom+pc,"\x72\x0b",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[1],4);
slot=493;break;}
case 0x57ff4: { next=0x57ffa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x81\x38",6))return 0;
uint32_t value=0x58138u & 0xffffffffu;
g_cpu.A[1]=value;
slot=494;break;}
case 0x57ffa: { next=0x58000;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x24\x66",6))return 0;
uint32_t value=0x52466u & 0xffffffffu;
g_cpu.A[2]=value;
slot=495;break;}
case 0x58000: { next=0x58006;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\x02\x24",6))return 0;
uint32_t value=0xff0224u & 0xffffffffu;
g_cpu.A[3]=value;
slot=496;break;}
case 0x58006: { next=0x5800a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x04",4))return 0;
uint32_t target=0x5800cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5800au);
next=target;
slot=497;break;}
case 0x5800a: { next=0x5800c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=498;break;}
case 0x5800c: { next=0x58016;
if(memcmp(g_rom+pc,"\x23\xf9\x00\xff\xd6\x42\x00\xff\x01\xea",10))return 0;
uint32_t value=m68k_read32(0xffd642u);
m68k_write32(0xff01eau,(uint32_t)(value));
render_nz(value,4);
slot=499;break;}
case 0x58016: { next=0x5801c;
if(memcmp(g_rom+pc,"\xd1\x79\x00\xff\x01\xea",6))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=m68k_read16(0xff01eau);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff01eau,(uint16_t)(value));
slot=500;break;}
case 0x5801c: { next=0x58020;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=501;break;}
case 0x58020: { next=0x58024;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x0c",4))return 0;
uint32_t value=0xcu & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=502;break;}
case 0x58024: { next=0x58028;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=503;break;}
case 0x58028: { next=0x5802e;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=504;break;}
case 0x5802e: { next=0x58034;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58034u);
next=target;
slot=505;break;}
case 0x58034: { next=0x5803a;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x38\xa4",6))return 0;
uint32_t value=0xff38a4u & 0xffffffffu;
g_cpu.A[0]=value;
slot=506;break;}
case 0x5803a: { next=0x5803c;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=507;break;}
case 0x5803c: { next=0x5803e;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=508;break;}
case 0x5803e: { next=0x58040;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=509;break;}
case 0x58040: { next=0x58048;
if(memcmp(g_rom+pc,"\x08\x39\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=510;break;}
case 0x58048: { next=0x5804c;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x58058u:next;
slot=511;break;}
case 0x5804c: { next=0x58052;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[1]=0xff38a4u;
slot=512;break;}
case 0x58052: { next=0x58058;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (8)),(uint16_t)(value));
render_nz(value,2);
slot=513;break;}
case 0x58058: { next=0x5805a;
if(memcmp(g_rom+pc,"\x10\x13",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=514;break;}
case 0x5805a: { next=0x5805c;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=515;break;}
case 0x5805c: { next=0x58060;
if(memcmp(g_rom+pc,"\x24\x72\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.A[2]=value;
slot=516;break;}
case 0x58060: { next=0x58062;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=517;break;}
case 0x58062: { next=0x58064;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=518;break;}
case 0x58064: { next=0x58066;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=519;break;}
case 0x58066: { next=0x58068;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=520;break;}
case 0x58068: { next=0x5806a;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=521;break;}
case 0x5806a: { next=0x5806c;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=522;break;}
case 0x5806c: { next=0x5806e;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=523;break;}
case 0x5806e: { next=0x58074;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x38\xa4",6))return 0;
uint32_t value=0xff38a4u & 0xffffffffu;
g_cpu.A[0]=value;
slot=524;break;}
case 0x58074: { next=0x5807c;
if(memcmp(g_rom+pc,"\x08\x39\x00\x07\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<7))?0:4);
slot=525;break;}
case 0x5807c: { next=0x58080;
if(memcmp(g_rom+pc,"\x67\x00\x00\x2e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x580acu:next;
slot=526;break;}
case 0x58080: { next=0x58086;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x38\xa4",6))return 0;
uint32_t value=0xff38a4u & 0xffffffffu;
g_cpu.A[0]=value;
slot=527;break;}
case 0x58086: { next=0x58088;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=528;break;}
case 0x58088: { next=0x5808e;
if(memcmp(g_rom+pc,"\xd1\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[0]+=value;
slot=529;break;}
case 0x5808e: { next=0x58094;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x19",6))return 0;
uint32_t value=0x19u & 0xffffffffu;
g_cpu.A[1]+=value;
slot=530;break;}
case 0x58094: { next=0x58098;
if(memcmp(g_rom+pc,"\x3e\x3c\x00\x0f",4))return 0;
uint32_t value=0xfu & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=531;break;}
case 0x58098: { next=0x5809a;
if(memcmp(g_rom+pc,"\x10\xd9",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=1;
m68k_write8((uint32_t)(g_cpu.A[0] + (0)),(uint8_t)(value));
g_cpu.A[0]+=1;
render_nz(value,1);
slot=532;break;}
case 0x5809a: { next=0x5809e;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x58098u;
slot=533;break;}
case 0x5809e: { next=0x580a4;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x38\xa4",6))return 0;
uint32_t value=0xff38a4u & 0xffffffffu;
g_cpu.A[0]=value;
slot=534;break;}
case 0x580a4: { next=0x580ac;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x07\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<7;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=535;break;}
case 0x580ac: { next=0x580b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x580b2u);
next=target;
slot=536;break;}
case 0x580b2: { next=0x580ba;
if(memcmp(g_rom+pc,"\x08\x39\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=537;break;}
case 0x580ba: { next=0x580be;
if(memcmp(g_rom+pc,"\x66\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)==0)?0x580c4u:next;
slot=538;break;}
case 0x580be: { next=0x580c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x580c4u);
next=target;
slot=539;break;}
case 0x580c4: { next=0x580c6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=540;break;}
case 0x580c6: { next=0x580cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x580ccu);
next=target;
slot=541;break;}
case 0x580cc: { next=0x580d0;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x3d",4))return 0;
uint32_t value=0x3du & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=542;break;}
case 0x580d0: { next=0x580d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x580d6u);
next=target;
slot=543;break;}
case 0x580d6: { next=0x580d8;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=544;break;}
case 0x580d8: { next=0x580e0;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x55",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd655u,(uint8_t)(value));
render_nz(value,1);
slot=545;break;}
case 0x580e0: { next=0x580e2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=546;break;}
case 0x581ae: { next=0x581b4;
if(memcmp(g_rom+pc,"\x1f\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.A[7]-=2;
m68k_write8((uint32_t)(g_cpu.A[7] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=547;break;}
case 0x581b4: { next=0x581ba;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x02\x1e",6))return 0;
m68k_write8(0xff021eu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=548;break;}
case 0x581ba: { next=0x581be;
if(memcmp(g_rom+pc,"\x61\x00\x00\x5c",4))return 0;
uint32_t target=0x58218u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x581beu);
next=target;
slot=549;break;}
case 0x581be: { next=0x581c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf9\xba",6))return 0;
uint32_t target=0x5f9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x581c4u);
next=target;
slot=550;break;}
case 0x581c4: { next=0x581ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xa8",6))return 0;
uint32_t target=0x143a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x581cau);
next=target;
slot=551;break;}
case 0x581ca: { next=0x581ce;
if(memcmp(g_rom+pc,"\x61\x00\x03\x3c",4))return 0;
uint32_t target=0x58508u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x581ceu);
next=target;
slot=552;break;}
case 0x581ce: { next=0x581d2;
if(memcmp(g_rom+pc,"\x61\x00\x01\x94",4))return 0;
uint32_t target=0x58364u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x581d2u);
next=target;
slot=553;break;}
case 0x581d2: { next=0x581d8;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x55",6))return 0;
uint32_t value=m68k_read8(0xffd655u);
render_nz(value,1);
slot=554;break;}
case 0x581d8: { next=0x581dc;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x581e0u:next;
slot=555;break;}
case 0x581dc: { next=0x581e0;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe0",4))return 0;
next=(1)?0x581beu:next;
slot=556;break;}
case 0x581e0: { next=0x581e4;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x09",4))return 0;
uint32_t value=0x9u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=557;break;}
case 0x581e4: { next=0x581e8;
if(memcmp(g_rom+pc,"\x32\x3c\xff\xff",4))return 0;
uint32_t value=0xffffu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=558;break;}
case 0x581e8: { next=0x581ee;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x87\x82",6))return 0;
uint32_t value=0x58782u & 0xffffffffu;
g_cpu.A[2]=value;
slot=559;break;}
case 0x581ee: { next=0x581f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x581f4u);
next=target;
slot=560;break;}
case 0x581f4: { next=0x581fa;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=561;break;}
case 0x581fa: { next=0x58200;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=562;break;}
case 0x58200: { next=0x58208;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=563;break;}
case 0x58208: { next=0x58210;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=564;break;}
case 0x58210: { next=0x58216;
if(memcmp(g_rom+pc,"\x13\xdf\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=565;break;}
case 0x58216: { next=0x58218;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=566;break;}
case 0x58218: { next=0x5821e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0a\x10",6))return 0;
uint32_t target=0x10a10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5821eu);
next=target;
slot=567;break;}
case 0x5821e: { next=0x58224;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58224u);
next=target;
slot=568;break;}
case 0x58224: { next=0x5822a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x9c",6))return 0;
uint32_t target=0x5f69cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5822au);
next=target;
slot=569;break;}
case 0x5822a: { next=0x58230;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\x96",6))return 0;
uint32_t target=0x5eb96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58230u);
next=target;
slot=570;break;}
case 0x58230: { next=0x58236;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xae",6))return 0;
uint32_t target=0x5f6aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58236u);
next=target;
slot=571;break;}
case 0x58236: { next=0x5823c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xc4",6))return 0;
uint32_t target=0x5f6c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5823cu);
next=target;
slot=572;break;}
case 0x5823c: { next=0x58244;
if(memcmp(g_rom+pc,"\x33\xfc\x87\x00\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8700u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=573;break;}
case 0x58244: { next=0x5824a;
if(memcmp(g_rom+pc,"\x2c\x7c\x00\x00\x00\x00",6))return 0;
uint32_t value=0x0u & 0xffffffffu;
g_cpu.A[6]=value;
slot=574;break;}
case 0x5824a: { next=0x58254;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf8\xdc\x00\xff\x01\xe2",10))return 0;
uint32_t value=0x5f8dcu & 0xffffffffu;
m68k_write32(0xff01e2u,(uint32_t)(value));
render_nz(value,4);
slot=575;break;}
case 0x58254: { next=0x5825c;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=576;break;}
case 0x5825c: { next=0x58264;
if(memcmp(g_rom+pc,"\x33\xfc\x8b\x02\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8b02u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=577;break;}
case 0x58264: { next=0x58268;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x3c",4))return 0;
uint32_t value=0x3cu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=578;break;}
case 0x58268: { next=0x5826e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5826eu);
next=target;
slot=579;break;}
case 0x5826e: { next=0x58270;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=580;break;}
case 0x58270: { next=0x58278;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\x01\xea",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=581;break;}
case 0x58278: { next=0x5827e;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x14\x94",6))return 0;
g_cpu.A[1]=0xff1494u;
slot=582;break;}
case 0x5827e: { next=0x58284;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x3f\xac\xb6",6))return 0;
g_cpu.A[0]=0x3facb6u;
slot=583;break;}
case 0x58284: { next=0x5828a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfc\xa2",6))return 0;
uint32_t target=0x5fca2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5828au);
next=target;
slot=584;break;}
case 0x5828a: { next=0x5828c;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=585;break;}
case 0x5828c: { next=0x58292;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xf6",6))return 0;
uint32_t target=0x5f5f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58292u);
next=target;
slot=586;break;}
case 0x58292: { next=0x58298;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xce",6))return 0;
uint32_t target=0xe7ceu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58298u);
next=target;
slot=587;break;}
case 0x58298: { next=0x5829e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\x76",6))return 0;
uint32_t target=0x34476u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5829eu);
next=target;
slot=588;break;}
case 0x5829e: { next=0x582a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\x5e",6))return 0;
uint32_t target=0x1445eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x582a4u);
next=target;
slot=589;break;}
case 0x582a4: { next=0x582aa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\xff\xd6\x5a",6))return 0;
uint32_t value=0xffd65au & 0xffffffffu;
g_cpu.A[1]=value;
slot=590;break;}
case 0x582aa: { next=0x582ac;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=591;break;}
case 0x582ac: { next=0x582b6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f708u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=592;break;}
case 0x582b6: { next=0x582bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x582bcu);
next=target;
slot=593;break;}
case 0x582bc: { next=0x582be;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=594;break;}
case 0x582be: { next=0x582c8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\xd0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f7d0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=595;break;}
case 0x582c8: { next=0x582ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x582ceu);
next=target;
slot=596;break;}
case 0x582ce: { next=0x582d0;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=597;break;}
case 0x582d0: { next=0x582da;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x84\x2a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5842au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=598;break;}
case 0x582da: { next=0x582e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x582e0u);
next=target;
slot=599;break;}
case 0x582e0: { next=0x582e8;
if(memcmp(g_rom+pc,"\x33\xfc\x0f\x1f\x00\xff\xe7\xba",8))return 0;
uint32_t value=0xf1fu & 0xffffu;
m68k_write16(0xffe7bau,(uint16_t)(value));
render_nz(value,2);
slot=600;break;}
case 0x582e8: { next=0x582f0;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x20\x00\xff\xe7\xb8",8))return 0;
uint32_t value=0x20u & 0xffffu;
m68k_write16(0xffe7b8u,(uint16_t)(value));
render_nz(value,2);
slot=601;break;}
case 0x582f0: { next=0x582f6;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x88\x3c",6))return 0;
g_cpu.A[0]=0x5883cu;
slot=602;break;}
case 0x582f6: { next=0x582fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x582fcu);
next=target;
slot=603;break;}
case 0x582fc: { next=0x58306;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\xea\x00\xff\xd6\x42",10))return 0;
uint32_t value=m68k_read16(0xff01eau);
m68k_write16(0xffd642u,(uint16_t)(value));
render_nz(value,2);
slot=604;break;}
case 0x58306: { next=0x5830e;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=605;break;}
case 0x5830e: { next=0x58312;
if(memcmp(g_rom+pc,"\x61\x00\x04\x00",4))return 0;
uint32_t target=0x58710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58312u);
next=target;
slot=606;break;}
case 0x58312: { next=0x58316;
if(memcmp(g_rom+pc,"\x61\x00\x04\x46",4))return 0;
uint32_t target=0x5875au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58316u);
next=target;
slot=607;break;}
case 0x58316: { next=0x5831a;
if(memcmp(g_rom+pc,"\x61\x00\x03\x68",4))return 0;
uint32_t target=0x58680u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5831au);
next=target;
slot=608;break;}
case 0x5831a: { next=0x58322;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=609;break;}
case 0x58322: { next=0x5832a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x04\x00\xff\xd6\x54",8))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=610;break;}
case 0x5832a: { next=0x5832e;
if(memcmp(g_rom+pc,"\x61\x00\x01\xaa",4))return 0;
uint32_t target=0x584d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5832eu);
next=target;
slot=611;break;}
case 0x5832e: { next=0x58334;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x5f\x94",6))return 0;
g_cpu.A[0]=0xff5f94u;
slot=612;break;}
case 0x58334: { next=0x58338;
if(memcmp(g_rom+pc,"\x30\xbc\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=613;break;}
case 0x58338: { next=0x58340;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=614;break;}
case 0x58340: { next=0x58346;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=615;break;}
case 0x58346: { next=0x5834c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=616;break;}
case 0x5834c: { next=0x58354;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=617;break;}
case 0x58354: { next=0x5835c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=618;break;}
case 0x5835c: { next=0x58362;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=619;break;}
case 0x58362: { next=0x58364;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=620;break;}
case 0x58364: { next=0x5836c;
if(memcmp(g_rom+pc,"\x0c\x79\x07\x08\x00\xff\x9f\x70",8))return 0;
uint32_t b=0x708u & 0xffffu;
uint32_t a=m68k_read16(0xff9f70u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=621;break;}
case 0x5836c: { next=0x58370;
if(memcmp(g_rom+pc,"\x6f\x00\x00\x38",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x583a6u:next;
slot=622;break;}
case 0x58370: { next=0x58378;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=623;break;}
case 0x58378: { next=0x5837c;
if(memcmp(g_rom+pc,"\x67\x00\x00\x24",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5839eu:next;
slot=624;break;}
case 0x5837c: { next=0x58380;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xd7",4))return 0;
uint32_t value=0xd7u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=625;break;}
case 0x58380: { next=0x58386;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58386u);
next=target;
slot=626;break;}
case 0x58386: { next=0x58388;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=627;break;}
case 0x58388: { next=0x5838c;
if(memcmp(g_rom+pc,"\x08\xc7\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[7]&(1u<<1))?0:4);
g_cpu.D[7]|=(1u<<1);
slot=628;break;}
case 0x5838c: { next=0x58390;
if(memcmp(g_rom+pc,"\x61\x00\x01\xae",4))return 0;
uint32_t target=0x5853cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58390u);
next=target;
slot=629;break;}
case 0x58390: { next=0x58394;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=630;break;}
case 0x58394: { next=0x5839a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5839au);
next=target;
slot=631;break;}
case 0x5839a: { next=0x5839e;
if(memcmp(g_rom+pc,"\x60\x00\xff\xd4",4))return 0;
next=(1)?0x58370u:next;
slot=632;break;}
case 0x5839e: { next=0x583a0;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=633;break;}
case 0x583a0: { next=0x583a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x81\xe0",6))return 0;
next=0x581e0u;
slot=634;break;}
case 0x583a6: { next=0x583a8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=635;break;}
case 0x583a8: { next=0x583b2;
if(memcmp(g_rom+pc,"\x23\xf9\x00\xff\xd6\x42\x00\xff\x01\xea",10))return 0;
uint32_t value=m68k_read32(0xffd642u);
m68k_write32(0xff01eau,(uint32_t)(value));
render_nz(value,4);
slot=636;break;}
case 0x583b2: { next=0x583b8;
if(memcmp(g_rom+pc,"\xd1\x79\x00\xff\x01\xea",6))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=m68k_read16(0xff01eau);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff01eau,(uint16_t)(value));
slot=637;break;}
case 0x583b8: { next=0x583bc;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=638;break;}
case 0x583bc: { next=0x583c0;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x0c",4))return 0;
uint32_t value=0xcu & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=639;break;}
case 0x583c0: { next=0x583c4;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=640;break;}
case 0x583c4: { next=0x583ca;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=641;break;}
case 0x583ca: { next=0x583d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x583d0u);
next=target;
slot=642;break;}
case 0x583d0: { next=0x583d6;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x38\xa4",6))return 0;
uint32_t value=0xff38a4u & 0xffffffffu;
g_cpu.A[0]=value;
slot=643;break;}
case 0x583d6: { next=0x583d8;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=644;break;}
case 0x583d8: { next=0x583da;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=645;break;}
case 0x583da: { next=0x583dc;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=646;break;}
case 0x583dc: { next=0x583e4;
if(memcmp(g_rom+pc,"\x08\x39\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=647;break;}
case 0x583e4: { next=0x583e8;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x583f4u:next;
slot=648;break;}
case 0x583e8: { next=0x583ee;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[1]=0xff38a4u;
slot=649;break;}
case 0x583ee: { next=0x583f4;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (8)),(uint16_t)(value));
render_nz(value,2);
slot=650;break;}
case 0x583f4: { next=0x583f6;
if(memcmp(g_rom+pc,"\x10\x13",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=651;break;}
case 0x583f6: { next=0x583f8;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=652;break;}
case 0x583f8: { next=0x583fc;
if(memcmp(g_rom+pc,"\x24\x72\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.A[2]=value;
slot=653;break;}
case 0x583fc: { next=0x583fe;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=654;break;}
case 0x583fe: { next=0x58400;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=655;break;}
case 0x58400: { next=0x58402;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=656;break;}
case 0x58402: { next=0x58404;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=657;break;}
case 0x58404: { next=0x58406;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=658;break;}
case 0x58406: { next=0x58408;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=659;break;}
case 0x58408: { next=0x5840a;
if(memcmp(g_rom+pc,"\x20\xda",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=660;break;}
case 0x5840a: { next=0x58410;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x38\xa4",6))return 0;
uint32_t value=0xff38a4u & 0xffffffffu;
g_cpu.A[0]=value;
slot=661;break;}
case 0x58410: { next=0x58416;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58416u);
next=target;
slot=662;break;}
case 0x58416: { next=0x5841e;
if(memcmp(g_rom+pc,"\x08\x39\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=663;break;}
case 0x5841e: { next=0x58422;
if(memcmp(g_rom+pc,"\x66\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)==0)?0x58428u:next;
slot=664;break;}
case 0x58422: { next=0x58428;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58428u);
next=target;
slot=665;break;}
case 0x58428: { next=0x5842a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=666;break;}
case 0x584d6: { next=0x584d8;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=667;break;}
case 0x584d8: { next=0x584de;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x54",6))return 0;
uint32_t value=m68k_read8(0xffd654u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=668;break;}
case 0x584de: { next=0x584e2;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=669;break;}
case 0x584e2: { next=0x584e8;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x88\x90",6))return 0;
g_cpu.A[0]=0x58890u;
slot=670;break;}
case 0x584e8: { next=0x584ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x6a",6))return 0;
uint32_t target=0x5f66au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x584eeu);
next=target;
slot=671;break;}
case 0x584ee: { next=0x584f0;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=672;break;}
case 0x584f0: { next=0x584f6;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=673;break;}
case 0x584f6: { next=0x584fa;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=674;break;}
case 0x584fa: { next=0x58500;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x88\x90",6))return 0;
g_cpu.A[0]=0x58890u;
slot=675;break;}
case 0x58500: { next=0x58506;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x38",6))return 0;
uint32_t target=0x5f638u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58506u);
next=target;
slot=676;break;}
case 0x58506: { next=0x58508;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=677;break;}
case 0x58508: { next=0x5850e;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x01\xfe",6))return 0;
uint32_t value=m68k_read32(0xff01feu);
g_cpu.D[7]=value;
render_nz(value,4);
slot=678;break;}
case 0x5850e: { next=0x58516;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=679;break;}
case 0x58516: { next=0x5851a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)==0)?0x58530u:next;
slot=680;break;}
case 0x5851a: { next=0x58520;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x02\x06",6))return 0;
uint32_t value=m68k_read32(0xff0206u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=681;break;}
case 0x58520: { next=0x58528;
if(memcmp(g_rom+pc,"\x08\x39\x00\x01\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=682;break;}
case 0x58528: { next=0x5852c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x58530u:next;
slot=683;break;}
case 0x5852c: { next=0x58530;
if(memcmp(g_rom+pc,"\x60\x00\x00\x4e",4))return 0;
next=(1)?0x5857cu:next;
slot=684;break;}
case 0x58530: { next=0x58532;
if(memcmp(g_rom+pc,"\x4a\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
render_nz(value,4);
slot=685;break;}
case 0x58532: { next=0x58536;
if(memcmp(g_rom+pc,"\x67\x00\x00\x48",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5857cu:next;
slot=686;break;}
case 0x58536: { next=0x5853c;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=687;break;}
case 0x5853c: { next=0x58540;
if(memcmp(g_rom+pc,"\x08\x07\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=688;break;}
case 0x58540: { next=0x58544;
if(memcmp(g_rom+pc,"\x66\x00\x00\x3c",4))return 0;
next=((g_cpu.SR&4)==0)?0x5857eu:next;
slot=689;break;}
case 0x58544: { next=0x58548;
if(memcmp(g_rom+pc,"\x08\x07\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=690;break;}
case 0x58548: { next=0x5854c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x62",4))return 0;
next=((g_cpu.SR&4)==0)?0x585acu:next;
slot=691;break;}
case 0x5854c: { next=0x58550;
if(memcmp(g_rom+pc,"\x08\x07\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=692;break;}
case 0x58550: { next=0x58554;
if(memcmp(g_rom+pc,"\x66\x00\x00\x94",4))return 0;
next=((g_cpu.SR&4)==0)?0x585e6u:next;
slot=693;break;}
case 0x58554: { next=0x58558;
if(memcmp(g_rom+pc,"\x08\x07\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=694;break;}
case 0x58558: { next=0x5855c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x80",4))return 0;
next=((g_cpu.SR&4)==0)?0x585dau:next;
slot=695;break;}
case 0x5855c: { next=0x58560;
if(memcmp(g_rom+pc,"\x08\x07\x00\x07",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<7))?0:4);
slot=696;break;}
case 0x58560: { next=0x58564;
if(memcmp(g_rom+pc,"\x66\x00\x00\xae",4))return 0;
next=((g_cpu.SR&4)==0)?0x58610u:next;
slot=697;break;}
case 0x58564: { next=0x58568;
if(memcmp(g_rom+pc,"\x08\x07\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=698;break;}
case 0x58568: { next=0x5856c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x8a",4))return 0;
next=((g_cpu.SR&4)==0)?0x585f4u:next;
slot=699;break;}
case 0x5856c: { next=0x58570;
if(memcmp(g_rom+pc,"\x08\x07\x00\x04",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<4))?0:4);
slot=700;break;}
case 0x58570: { next=0x58574;
if(memcmp(g_rom+pc,"\x66\x00\x00\x8c",4))return 0;
next=((g_cpu.SR&4)==0)?0x585feu:next;
slot=701;break;}
case 0x58574: { next=0x58578;
if(memcmp(g_rom+pc,"\x08\x07\x00\x05",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<5))?0:4);
slot=702;break;}
case 0x58578: { next=0x5857c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x8e",4))return 0;
next=((g_cpu.SR&4)==0)?0x58608u:next;
slot=703;break;}
case 0x5857c: { next=0x5857e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=704;break;}
case 0x5857e: { next=0x58586;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x00\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x0u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=705;break;}
case 0x58586: { next=0x5858a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x585aau:next;
slot=706;break;}
case 0x5858a: { next=0x58594;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=707;break;}
case 0x58594: { next=0x5859a;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=708;break;}
case 0x5859a: { next=0x5859e;
if(memcmp(g_rom+pc,"\x61\x00\xff\x3a",4))return 0;
uint32_t target=0x584d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5859eu);
next=target;
slot=709;break;}
case 0x5859e: { next=0x585a2;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=710;break;}
case 0x585a2: { next=0x585a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x585a8u);
next=target;
slot=711;break;}
case 0x585a8: { next=0x585aa;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=712;break;}
case 0x585aa: { next=0x585ac;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=713;break;}
case 0x585ac: { next=0x585b4;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=714;break;}
case 0x585b4: { next=0x585b8;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x585d8u:next;
slot=715;break;}
case 0x585b8: { next=0x585c2;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=716;break;}
case 0x585c2: { next=0x585c8;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=717;break;}
case 0x585c8: { next=0x585cc;
if(memcmp(g_rom+pc,"\x61\x00\xff\x0c",4))return 0;
uint32_t target=0x584d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x585ccu);
next=target;
slot=718;break;}
case 0x585cc: { next=0x585d0;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=719;break;}
case 0x585d0: { next=0x585d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x585d6u);
next=target;
slot=720;break;}
case 0x585d6: { next=0x585d8;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=721;break;}
case 0x585d8: { next=0x585da;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=722;break;}
case 0x585da: { next=0x585e0;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xd6\x56",6))return 0;
m68k_write8(0xffd656u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=723;break;}
case 0x585e0: { next=0x585e4;
if(memcmp(g_rom+pc,"\x61\x00\x00\x48",4))return 0;
uint32_t target=0x5862au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x585e4u);
next=target;
slot=724;break;}
case 0x585e4: { next=0x585e6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=725;break;}
case 0x585e6: { next=0x585ee;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x56",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd656u,(uint8_t)(value));
render_nz(value,1);
slot=726;break;}
case 0x585ee: { next=0x585f2;
if(memcmp(g_rom+pc,"\x61\x00\x00\x3a",4))return 0;
uint32_t target=0x5862au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x585f2u);
next=target;
slot=727;break;}
case 0x585f2: { next=0x585f4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=728;break;}
case 0x585f4: { next=0x585fc;
if(memcmp(g_rom+pc,"\x06\x79\x00\x64\x00\xff\xd6\x44",8))return 0;
uint32_t b=0x64u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xffd644u,(uint16_t)(value));
slot=729;break;}
case 0x585fc: { next=0x585fe;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=730;break;}
case 0x585fe: { next=0x58606;
if(memcmp(g_rom+pc,"\x06\x79\x00\x0a\x00\xff\xd6\x44",8))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xffd644u,(uint16_t)(value));
slot=731;break;}
case 0x58606: { next=0x58608;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=732;break;}
case 0x58608: { next=0x5860e;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\xd6\x44",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xffd644u,(uint16_t)(value));
slot=733;break;}
case 0x5860e: { next=0x58610;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=734;break;}
case 0x58610: { next=0x58618;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=735;break;}
case 0x58618: { next=0x5861c;
if(memcmp(g_rom+pc,"\x67\x00\x01\x5e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x58778u:next;
slot=736;break;}
case 0x5861c: { next=0x58624;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=737;break;}
case 0x58624: { next=0x58628;
if(memcmp(g_rom+pc,"\x67\x00\x00\x7a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x586a0u:next;
slot=738;break;}
case 0x58628: { next=0x5862a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=739;break;}
case 0x5862a: { next=0x5862c;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=740;break;}
case 0x5862c: { next=0x58632;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=741;break;}
case 0x58632: { next=0x58634;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=742;break;}
case 0x58634: { next=0x5863a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\x87\x8e",6))return 0;
g_cpu.A[0]=0x5878eu;
slot=743;break;}
case 0x5863a: { next=0x5863e;
if(memcmp(g_rom+pc,"\x20\x30\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=744;break;}
case 0x5863e: { next=0x58642;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x58646u:next;
slot=745;break;}
case 0x58642: { next=0x58644;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=746;break;}
case 0x58644: { next=0x58646;
if(memcmp(g_rom+pc,"\x4e\x90",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[0] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58646u);
next=target;
slot=747;break;}
case 0x58646: { next=0x58648;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=748;break;}
case 0x58680: { next=0x58686;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\xc8",6))return 0;
uint32_t value=0xc8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=749;break;}
case 0x58686: { next=0x58688;
if(memcmp(g_rom+pc,"\x72\x08",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[1],4);
slot=750;break;}
case 0x58688: { next=0x5868e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x87\xba",6))return 0;
uint32_t value=0x587bau & 0xffffffffu;
g_cpu.A[1]=value;
slot=751;break;}
case 0x5868e: { next=0x58694;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x87\xa2",6))return 0;
uint32_t value=0x587a2u & 0xffffffffu;
g_cpu.A[2]=value;
slot=752;break;}
case 0x58694: { next=0x5869a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\x00\x1d",6))return 0;
uint32_t value=0xff001du & 0xffffffffu;
g_cpu.A[3]=value;
slot=753;break;}
case 0x5869a: { next=0x5869e;
if(memcmp(g_rom+pc,"\x61\x00\xfd\x0c",4))return 0;
uint32_t target=0x583a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5869eu);
next=target;
slot=754;break;}
case 0x5869e: { next=0x586a0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=755;break;}
case 0x586a0: { next=0x586a4;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=756;break;}
case 0x586a4: { next=0x586aa;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x87\x82",6))return 0;
uint32_t value=0x58782u & 0xffffffffu;
g_cpu.A[2]=value;
slot=757;break;}
case 0x586aa: { next=0x586b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x586b0u);
next=target;
slot=758;break;}
case 0x586b0: { next=0x586b6;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=759;break;}
case 0x586b6: { next=0x586bc;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=760;break;}
case 0x586bc: { next=0x586c4;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=761;break;}
case 0x586c4: { next=0x586cc;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x04\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=762;break;}
case 0x586cc: { next=0x586d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x06\x61\xa2",6))return 0;
uint32_t target=0x661a2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x586d2u);
next=target;
slot=763;break;}
case 0x586d2: { next=0x586da;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t value=0x3u & 0xffu;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=764;break;}
case 0x586da: { next=0x586dc;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=765;break;}
case 0x586dc: { next=0x586e2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x81\xba",6))return 0;
next=0x581bau;
slot=766;break;}
case 0x58710: { next=0x58712;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=767;break;}
case 0x58712: { next=0x58714;
if(memcmp(g_rom+pc,"\x72\x0b",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[1],4);
slot=768;break;}
case 0x58714: { next=0x5871a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x88\x0a",6))return 0;
uint32_t value=0x5880au & 0xffffffffu;
g_cpu.A[1]=value;
slot=769;break;}
case 0x5871a: { next=0x58720;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x88\x16",6))return 0;
uint32_t value=0x58816u & 0xffffffffu;
g_cpu.A[2]=value;
slot=770;break;}
case 0x58720: { next=0x58726;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\x00\x1e",6))return 0;
uint32_t value=0xff001eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=771;break;}
case 0x58726: { next=0x5872c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x83\xa8",6))return 0;
uint32_t target=0x583a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5872cu);
next=target;
slot=772;break;}
case 0x5872c: { next=0x5872e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=773;break;}
case 0x5875a: { next=0x5875c;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=774;break;}
case 0x5875c: { next=0x5875e;
if(memcmp(g_rom+pc,"\x72\x0e",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[1],4);
slot=775;break;}
case 0x5875e: { next=0x58764;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x88\x30",6))return 0;
uint32_t value=0x58830u & 0xffffffffu;
g_cpu.A[1]=value;
slot=776;break;}
case 0x58764: { next=0x5876a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x88\x16",6))return 0;
uint32_t value=0x58816u & 0xffffffffu;
g_cpu.A[2]=value;
slot=777;break;}
case 0x5876a: { next=0x58770;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\x00\x1f",6))return 0;
uint32_t value=0xff001fu & 0xffffffffu;
g_cpu.A[3]=value;
slot=778;break;}
case 0x58770: { next=0x58776;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x83\xa8",6))return 0;
uint32_t target=0x583a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58776u);
next=target;
slot=779;break;}
case 0x58776: { next=0x58778;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=780;break;}
case 0x58778: { next=0x58780;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x55",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd655u,(uint8_t)(value));
render_nz(value,1);
slot=781;break;}
case 0x58780: { next=0x58782;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=782;break;}
case 0x5d870: { next=0x5d876;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x02\x1e",6))return 0;
m68k_write8(0xff021eu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=783;break;}
case 0x5d876: { next=0x5d87c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d87cu);
next=target;
slot=784;break;}
case 0x5d87c: { next=0x5d880;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x3c",4))return 0;
uint32_t value=0x3cu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=785;break;}
case 0x5d880: { next=0x5d886;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d886u);
next=target;
slot=786;break;}
case 0x5d886: { next=0x5d888;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=787;break;}
case 0x5d888: { next=0x5d88c;
if(memcmp(g_rom+pc,"\x61\x00\x00\x66",4))return 0;
uint32_t target=0x5d8f0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d88cu);
next=target;
slot=788;break;}
case 0x5d88c: { next=0x5d892;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf9\xba",6))return 0;
uint32_t target=0x5f9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d892u);
next=target;
slot=789;break;}
case 0x5d892: { next=0x5d898;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xa8",6))return 0;
uint32_t target=0x143a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d898u);
next=target;
slot=790;break;}
case 0x5d898: { next=0x5d89c;
if(memcmp(g_rom+pc,"\x61\x00\x02\x06",4))return 0;
uint32_t target=0x5daa0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d89cu);
next=target;
slot=791;break;}
case 0x5d89c: { next=0x5d8a0;
if(memcmp(g_rom+pc,"\x61\x00\x01\x8c",4))return 0;
uint32_t target=0x5da2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d8a0u);
next=target;
slot=792;break;}
case 0x5d8a0: { next=0x5d8a6;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x55",6))return 0;
uint32_t value=m68k_read8(0xffd655u);
render_nz(value,1);
slot=793;break;}
case 0x5d8a6: { next=0x5d8aa;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5d8aeu:next;
slot=794;break;}
case 0x5d8aa: { next=0x5d8ae;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe0",4))return 0;
next=(1)?0x5d88cu:next;
slot=795;break;}
case 0x5d8ae: { next=0x5d8b2;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=796;break;}
case 0x5d8b2: { next=0x5d8b6;
if(memcmp(g_rom+pc,"\x32\x3c\xff\xff",4))return 0;
uint32_t value=0xffffu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=797;break;}
case 0x5d8b6: { next=0x5d8bc;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\xdf\x00",6))return 0;
uint32_t value=0x5df00u & 0xffffffffu;
g_cpu.A[2]=value;
slot=798;break;}
case 0x5d8bc: { next=0x5d8c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d8c2u);
next=target;
slot=799;break;}
case 0x5d8c2: { next=0x5d8ca;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x1e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=800;break;}
case 0x5d8ca: { next=0x5d8d0;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=801;break;}
case 0x5d8d0: { next=0x5d8d6;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=802;break;}
case 0x5d8d6: { next=0x5d8de;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=803;break;}
case 0x5d8de: { next=0x5d8e6;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=804;break;}
case 0x5d8e6: { next=0x5d8ee;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x44\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8144u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=805;break;}
case 0x5d8ee: { next=0x5d8f0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=806;break;}
case 0x5d8f0: { next=0x5d8f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0a\x10",6))return 0;
uint32_t target=0x10a10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d8f6u);
next=target;
slot=807;break;}
case 0x5d8f6: { next=0x5d8fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x9c",6))return 0;
uint32_t target=0x5f69cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d8fcu);
next=target;
slot=808;break;}
case 0x5d8fc: { next=0x5d902;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\x96",6))return 0;
uint32_t target=0x5eb96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d902u);
next=target;
slot=809;break;}
case 0x5d902: { next=0x5d908;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xae",6))return 0;
uint32_t target=0x5f6aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d908u);
next=target;
slot=810;break;}
case 0x5d908: { next=0x5d90e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xc4",6))return 0;
uint32_t target=0x5f6c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d90eu);
next=target;
slot=811;break;}
case 0x5d90e: { next=0x5d916;
if(memcmp(g_rom+pc,"\x33\xfc\x87\x00\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8700u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=812;break;}
case 0x5d916: { next=0x5d91c;
if(memcmp(g_rom+pc,"\x2c\x7c\x00\x00\x00\x00",6))return 0;
uint32_t value=0x0u & 0xffffffffu;
g_cpu.A[6]=value;
slot=813;break;}
case 0x5d91c: { next=0x5d926;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf8\xdc\x00\xff\x01\xe2",10))return 0;
uint32_t value=0x5f8dcu & 0xffffffffu;
m68k_write32(0xff01e2u,(uint32_t)(value));
render_nz(value,4);
slot=814;break;}
case 0x5d926: { next=0x5d92e;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=815;break;}
case 0x5d92e: { next=0x5d936;
if(memcmp(g_rom+pc,"\x33\xfc\x8b\x02\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8b02u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=816;break;}
case 0x5d936: { next=0x5d93e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\x01\xea",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=817;break;}
case 0x5d93e: { next=0x5d944;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x14\x94",6))return 0;
g_cpu.A[1]=0xff1494u;
slot=818;break;}
case 0x5d944: { next=0x5d94a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x3f\xac\xb6",6))return 0;
g_cpu.A[0]=0x3facb6u;
slot=819;break;}
case 0x5d94a: { next=0x5d950;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfc\xa2",6))return 0;
uint32_t target=0x5fca2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d950u);
next=target;
slot=820;break;}
case 0x5d950: { next=0x5d954;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=821;break;}
case 0x5d954: { next=0x5d95a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xf6",6))return 0;
uint32_t target=0x5f5f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d95au);
next=target;
slot=822;break;}
case 0x5d95a: { next=0x5d962;
if(memcmp(g_rom+pc,"\x33\xfc\x0f\x1f\x00\xff\xe7\xba",8))return 0;
uint32_t value=0xf1fu & 0xffffu;
m68k_write16(0xffe7bau,(uint16_t)(value));
render_nz(value,2);
slot=823;break;}
case 0x5d962: { next=0x5d968;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xce",6))return 0;
uint32_t target=0xe7ceu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d968u);
next=target;
slot=824;break;}
case 0x5d968: { next=0x5d96e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\x76",6))return 0;
uint32_t target=0x34476u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d96eu);
next=target;
slot=825;break;}
case 0x5d96e: { next=0x5d974;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\x5e",6))return 0;
uint32_t target=0x1445eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d974u);
next=target;
slot=826;break;}
case 0x5d974: { next=0x5d97a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\xff\xd6\x5a",6))return 0;
uint32_t value=0xffd65au & 0xffffffffu;
g_cpu.A[1]=value;
slot=827;break;}
case 0x5d97a: { next=0x5d97c;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=828;break;}
case 0x5d97c: { next=0x5d986;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f708u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=829;break;}
case 0x5d986: { next=0x5d98c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d98cu);
next=target;
slot=830;break;}
case 0x5d98c: { next=0x5d98e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=831;break;}
case 0x5d98e: { next=0x5d998;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\xd0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f7d0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=832;break;}
case 0x5d998: { next=0x5d99e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d99eu);
next=target;
slot=833;break;}
case 0x5d99e: { next=0x5d9a4;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xdf\x0a",6))return 0;
g_cpu.A[0]=0x5df0au;
slot=834;break;}
case 0x5d9a4: { next=0x5d9aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d9aau);
next=target;
slot=835;break;}
case 0x5d9aa: { next=0x5d9b0;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xdf\x48",6))return 0;
g_cpu.A[0]=0x5df48u;
slot=836;break;}
case 0x5d9b0: { next=0x5d9b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d9b6u);
next=target;
slot=837;break;}
case 0x5d9b6: { next=0x5d9c0;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\xea\x00\xff\xd6\x42",10))return 0;
uint32_t value=m68k_read16(0xff01eau);
m68k_write16(0xffd642u,(uint16_t)(value));
render_nz(value,2);
slot=838;break;}
case 0x5d9c0: { next=0x5d9c8;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<3;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=839;break;}
case 0x5d9c8: { next=0x5d9cc;
if(memcmp(g_rom+pc,"\x61\x00\x02\xaa",4))return 0;
uint32_t target=0x5dc74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d9ccu);
next=target;
slot=840;break;}
case 0x5d9cc: { next=0x5d9d0;
if(memcmp(g_rom+pc,"\x61\x00\x04\x5c",4))return 0;
uint32_t target=0x5de2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d9d0u);
next=target;
slot=841;break;}
case 0x5d9d0: { next=0x5d9d4;
if(memcmp(g_rom+pc,"\x61\x00\x03\x56",4))return 0;
uint32_t target=0x5dd28u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d9d4u);
next=target;
slot=842;break;}
case 0x5d9d4: { next=0x5d9dc;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<3;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=843;break;}
case 0x5d9dc: { next=0x5d9de;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=844;break;}
case 0x5d9de: { next=0x5d9e6;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\xd6\x54",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=845;break;}
case 0x5d9e6: { next=0x5d9ea;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=846;break;}
case 0x5d9ea: { next=0x5d9f0;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=847;break;}
case 0x5d9f0: { next=0x5d9f4;
if(memcmp(g_rom+pc,"\x61\x00\x00\x7c",4))return 0;
uint32_t target=0x5da6eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5d9f4u);
next=target;
slot=848;break;}
case 0x5d9f4: { next=0x5d9fa;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x5f\x94",6))return 0;
g_cpu.A[0]=0xff5f94u;
slot=849;break;}
case 0x5d9fa: { next=0x5d9fe;
if(memcmp(g_rom+pc,"\x30\xbc\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=850;break;}
case 0x5d9fe: { next=0x5da06;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=851;break;}
case 0x5da06: { next=0x5da0c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=852;break;}
case 0x5da0c: { next=0x5da12;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=853;break;}
case 0x5da12: { next=0x5da1a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=854;break;}
case 0x5da1a: { next=0x5da22;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x02\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x2u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=855;break;}
case 0x5da22: { next=0x5da28;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=856;break;}
case 0x5da28: { next=0x5da2a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=857;break;}
case 0x5da2a: { next=0x5da32;
if(memcmp(g_rom+pc,"\x0c\x79\x07\x08\x00\xff\x9f\x70",8))return 0;
uint32_t b=0x708u & 0xffffu;
uint32_t a=m68k_read16(0xff9f70u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=858;break;}
case 0x5da32: { next=0x5da36;
if(memcmp(g_rom+pc,"\x6f\x00\x00\x38",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x5da6cu:next;
slot=859;break;}
case 0x5da36: { next=0x5da3e;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=860;break;}
case 0x5da3e: { next=0x5da42;
if(memcmp(g_rom+pc,"\x67\x00\x00\x24",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5da64u:next;
slot=861;break;}
case 0x5da42: { next=0x5da46;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xd7",4))return 0;
uint32_t value=0xd7u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=862;break;}
case 0x5da46: { next=0x5da4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5da4cu);
next=target;
slot=863;break;}
case 0x5da4c: { next=0x5da4e;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=864;break;}
case 0x5da4e: { next=0x5da52;
if(memcmp(g_rom+pc,"\x08\xc7\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[7]&(1u<<1))?0:4);
g_cpu.D[7]|=(1u<<1);
slot=865;break;}
case 0x5da52: { next=0x5da56;
if(memcmp(g_rom+pc,"\x61\x00\x00\x74",4))return 0;
uint32_t target=0x5dac8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5da56u);
next=target;
slot=866;break;}
case 0x5da56: { next=0x5da5a;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=867;break;}
case 0x5da5a: { next=0x5da60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5da60u);
next=target;
slot=868;break;}
case 0x5da60: { next=0x5da64;
if(memcmp(g_rom+pc,"\x60\x00\xff\xd4",4))return 0;
next=(1)?0x5da36u:next;
slot=869;break;}
case 0x5da64: { next=0x5da66;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=870;break;}
case 0x5da66: { next=0x5da6c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\xd8\xae",6))return 0;
next=0x5d8aeu;
slot=871;break;}
case 0x5da6c: { next=0x5da6e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=872;break;}
case 0x5da6e: { next=0x5da70;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=873;break;}
case 0x5da70: { next=0x5da76;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x54",6))return 0;
uint32_t value=m68k_read8(0xffd654u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=874;break;}
case 0x5da76: { next=0x5da7a;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=875;break;}
case 0x5da7a: { next=0x5da80;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xdf\x58",6))return 0;
g_cpu.A[0]=0x5df58u;
slot=876;break;}
case 0x5da80: { next=0x5da86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x6a",6))return 0;
uint32_t target=0x5f66au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5da86u);
next=target;
slot=877;break;}
case 0x5da86: { next=0x5da88;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=878;break;}
case 0x5da88: { next=0x5da8e;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=879;break;}
case 0x5da8e: { next=0x5da94;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xdf\x58",6))return 0;
g_cpu.A[0]=0x5df58u;
slot=880;break;}
case 0x5da94: { next=0x5da98;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=881;break;}
case 0x5da98: { next=0x5da9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x38",6))return 0;
uint32_t target=0x5f638u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5da9eu);
next=target;
slot=882;break;}
case 0x5da9e: { next=0x5daa0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=883;break;}
case 0x5daa0: { next=0x5daa6;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x01\xfe",6))return 0;
uint32_t value=m68k_read32(0xff01feu);
g_cpu.D[7]=value;
render_nz(value,4);
slot=884;break;}
case 0x5daa6: { next=0x5daae;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=885;break;}
case 0x5daae: { next=0x5dab2;
if(memcmp(g_rom+pc,"\x66\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)==0)?0x5dac8u:next;
slot=886;break;}
case 0x5dab2: { next=0x5dab8;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\x02\x06",6))return 0;
uint32_t value=m68k_read32(0xff0206u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=887;break;}
case 0x5dab8: { next=0x5dac0;
if(memcmp(g_rom+pc,"\x08\x39\x00\x01\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=888;break;}
case 0x5dac0: { next=0x5dac4;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5dac8u:next;
slot=889;break;}
case 0x5dac4: { next=0x5dac8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x4e",4))return 0;
next=(1)?0x5db14u:next;
slot=890;break;}
case 0x5dac8: { next=0x5daca;
if(memcmp(g_rom+pc,"\x4a\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
render_nz(value,4);
slot=891;break;}
case 0x5daca: { next=0x5dace;
if(memcmp(g_rom+pc,"\x67\x00\x00\x48",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5db14u:next;
slot=892;break;}
case 0x5dace: { next=0x5dad4;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=893;break;}
case 0x5dad4: { next=0x5dad8;
if(memcmp(g_rom+pc,"\x08\x07\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=894;break;}
case 0x5dad8: { next=0x5dadc;
if(memcmp(g_rom+pc,"\x66\x00\x00\x3c",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db16u:next;
slot=895;break;}
case 0x5dadc: { next=0x5dae0;
if(memcmp(g_rom+pc,"\x08\x07\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=896;break;}
case 0x5dae0: { next=0x5dae4;
if(memcmp(g_rom+pc,"\x66\x00\x00\x62",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db44u:next;
slot=897;break;}
case 0x5dae4: { next=0x5dae8;
if(memcmp(g_rom+pc,"\x08\x07\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=898;break;}
case 0x5dae8: { next=0x5daec;
if(memcmp(g_rom+pc,"\x66\x00\x00\x94",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db7eu:next;
slot=899;break;}
case 0x5daec: { next=0x5daf0;
if(memcmp(g_rom+pc,"\x08\x07\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=900;break;}
case 0x5daf0: { next=0x5daf4;
if(memcmp(g_rom+pc,"\x66\x00\x00\x80",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db72u:next;
slot=901;break;}
case 0x5daf4: { next=0x5daf8;
if(memcmp(g_rom+pc,"\x08\x07\x00\x07",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<7))?0:4);
slot=902;break;}
case 0x5daf8: { next=0x5dafc;
if(memcmp(g_rom+pc,"\x66\x00\x00\x94",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db8eu:next;
slot=903;break;}
case 0x5dafc: { next=0x5db00;
if(memcmp(g_rom+pc,"\x08\x07\x00\x05",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<5))?0:4);
slot=904;break;}
case 0x5db00: { next=0x5db04;
if(memcmp(g_rom+pc,"\x66\x00\x00\x8a",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db8cu:next;
slot=905;break;}
case 0x5db04: { next=0x5db08;
if(memcmp(g_rom+pc,"\x08\x07\x00\x04",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<4))?0:4);
slot=906;break;}
case 0x5db08: { next=0x5db0c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x82",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db8cu:next;
slot=907;break;}
case 0x5db0c: { next=0x5db10;
if(memcmp(g_rom+pc,"\x08\x07\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=908;break;}
case 0x5db10: { next=0x5db14;
if(memcmp(g_rom+pc,"\x66\x00\x00\x7a",4))return 0;
next=((g_cpu.SR&4)==0)?0x5db8cu:next;
slot=909;break;}
case 0x5db14: { next=0x5db16;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=910;break;}
case 0x5db16: { next=0x5db1e;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x00\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x0u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=911;break;}
case 0x5db1e: { next=0x5db22;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5db42u:next;
slot=912;break;}
case 0x5db22: { next=0x5db2c;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=913;break;}
case 0x5db2c: { next=0x5db32;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=914;break;}
case 0x5db32: { next=0x5db36;
if(memcmp(g_rom+pc,"\x61\x00\xff\x3a",4))return 0;
uint32_t target=0x5da6eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5db36u);
next=target;
slot=915;break;}
case 0x5db36: { next=0x5db3a;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=916;break;}
case 0x5db3a: { next=0x5db40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5db40u);
next=target;
slot=917;break;}
case 0x5db40: { next=0x5db42;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=918;break;}
case 0x5db42: { next=0x5db44;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=919;break;}
case 0x5db44: { next=0x5db4c;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=920;break;}
case 0x5db4c: { next=0x5db50;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5db70u:next;
slot=921;break;}
case 0x5db50: { next=0x5db5a;
if(memcmp(g_rom+pc,"\x13\xf9\x00\xff\x02\x1e\x00\xff\xd6\x54",10))return 0;
uint32_t value=m68k_read8(0xff021eu);
m68k_write8(0xffd654u,(uint8_t)(value));
render_nz(value,1);
slot=922;break;}
case 0x5db5a: { next=0x5db60;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=923;break;}
case 0x5db60: { next=0x5db64;
if(memcmp(g_rom+pc,"\x61\x00\xff\x0c",4))return 0;
uint32_t target=0x5da6eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5db64u);
next=target;
slot=924;break;}
case 0x5db64: { next=0x5db68;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=925;break;}
case 0x5db68: { next=0x5db6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5db6eu);
next=target;
slot=926;break;}
case 0x5db6e: { next=0x5db70;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=927;break;}
case 0x5db70: { next=0x5db72;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=928;break;}
case 0x5db72: { next=0x5db78;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xd6\x56",6))return 0;
m68k_write8(0xffd656u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=929;break;}
case 0x5db78: { next=0x5db7c;
if(memcmp(g_rom+pc,"\x61\x00\x00\x2e",4))return 0;
uint32_t target=0x5dba8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5db7cu);
next=target;
slot=930;break;}
case 0x5db7c: { next=0x5db7e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=931;break;}
case 0x5db7e: { next=0x5db86;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x56",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd656u,(uint8_t)(value));
render_nz(value,1);
slot=932;break;}
case 0x5db86: { next=0x5db8a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x20",4))return 0;
uint32_t target=0x5dba8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5db8au);
next=target;
slot=933;break;}
case 0x5db8a: { next=0x5db8c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=934;break;}
case 0x5db8c: { next=0x5db8e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=935;break;}
case 0x5db8e: { next=0x5db96;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=936;break;}
case 0x5db96: { next=0x5db9a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x2e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dbc6u:next;
slot=937;break;}
case 0x5db9a: { next=0x5dba2;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x02\x1e",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=938;break;}
case 0x5dba2: { next=0x5dba6;
if(memcmp(g_rom+pc,"\x67\x00\x00\xb2",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dc56u:next;
slot=939;break;}
case 0x5dba6: { next=0x5dba8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=940;break;}
case 0x5dba8: { next=0x5dbaa;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=941;break;}
case 0x5dbaa: { next=0x5dbb0;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=942;break;}
case 0x5dbb0: { next=0x5dbb2;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=943;break;}
case 0x5dbb2: { next=0x5dbb8;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xde\xec",6))return 0;
g_cpu.A[0]=0x5deecu;
slot=944;break;}
case 0x5dbb8: { next=0x5dbbc;
if(memcmp(g_rom+pc,"\x20\x30\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=945;break;}
case 0x5dbbc: { next=0x5dbc0;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dbc4u:next;
slot=946;break;}
case 0x5dbc0: { next=0x5dbc2;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=947;break;}
case 0x5dbc2: { next=0x5dbc4;
if(memcmp(g_rom+pc,"\x4e\x90",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[0] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dbc4u);
next=target;
slot=948;break;}
case 0x5dbc4: { next=0x5dbc6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=949;break;}
case 0x5dbc6: { next=0x5dbd0;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\x56\x00\xff\xd6\x44",10))return 0;
uint32_t value=m68k_read16(0xff0156u);
m68k_write16(0xffd644u,(uint16_t)(value));
render_nz(value,2);
slot=950;break;}
case 0x5dbd0: { next=0x5dbd8;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=951;break;}
case 0x5dbd8: { next=0x5dbdc;
if(memcmp(g_rom+pc,"\x66\x00\x00\x0c",4))return 0;
next=((g_cpu.SR&4)==0)?0x5dbe6u:next;
slot=952;break;}
case 0x5dbdc: { next=0x5dbe6;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\x58\x00\xff\xd6\x44",10))return 0;
uint32_t value=m68k_read16(0xff0158u);
m68k_write16(0xffd644u,(uint16_t)(value));
render_nz(value,2);
slot=953;break;}
case 0x5dbe6: { next=0x5dbee;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x01\x00\xff\x02\x26",8))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff0226u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=954;break;}
case 0x5dbee: { next=0x5dbf2;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x5dc02u:next;
slot=955;break;}
case 0x5dbf2: { next=0x5dbfa;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\xd6\x44",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=956;break;}
case 0x5dbfa: { next=0x5dbfe;
if(memcmp(g_rom+pc,"\x67\x00\x00\x16",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dc12u:next;
slot=957;break;}
case 0x5dbfe: { next=0x5dc02;
if(memcmp(g_rom+pc,"\x60\x00\x00\x54",4))return 0;
next=(1)?0x5dc54u:next;
slot=958;break;}
case 0x5dc02: { next=0x5dc0a;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x02\x00\xff\xd6\x44",8))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=959;break;}
case 0x5dc0a: { next=0x5dc0e;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dc12u:next;
slot=960;break;}
case 0x5dc0e: { next=0x5dc12;
if(memcmp(g_rom+pc,"\x60\x00\x00\x44",4))return 0;
next=(1)?0x5dc54u:next;
slot=961;break;}
case 0x5dc12: { next=0x5dc16;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=962;break;}
case 0x5dc16: { next=0x5dc1c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\xdf\x00",6))return 0;
uint32_t value=0x5df00u & 0xffffffffu;
g_cpu.A[2]=value;
slot=963;break;}
case 0x5dc1c: { next=0x5dc22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf8\x28",6))return 0;
uint32_t target=0x5f828u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dc22u);
next=target;
slot=964;break;}
case 0x5dc22: { next=0x5dc28;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=965;break;}
case 0x5dc28: { next=0x5dc2e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=966;break;}
case 0x5dc2e: { next=0x5dc36;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=967;break;}
case 0x5dc36: { next=0x5dc3e;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x04\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=968;break;}
case 0x5dc3e: { next=0x5dc44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xdf\x80",6))return 0;
uint32_t target=0x5df80u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dc44u);
next=target;
slot=969;break;}
case 0x5dc44: { next=0x5dc46;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=970;break;}
case 0x5dc46: { next=0x5dc4e;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x03\x00\xff\x02\x1e",8))return 0;
uint32_t value=0x3u & 0xffu;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=971;break;}
case 0x5dc4e: { next=0x5dc54;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\xd8\x88",6))return 0;
next=0x5d888u;
slot=972;break;}
case 0x5dc54: { next=0x5dc56;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=973;break;}
case 0x5dc56: { next=0x5dc5c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x78\x4e",6))return 0;
uint32_t target=0x3d784eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dc5cu);
next=target;
slot=974;break;}
case 0x5dc5c: { next=0x5dc64;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x55",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd655u,(uint8_t)(value));
render_nz(value,1);
slot=975;break;}
case 0x5dc64: { next=0x5dc66;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=976;break;}
case 0x5dc74: { next=0x5dc78;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x15",4))return 0;
uint32_t value=0x15u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=977;break;}
case 0x5dc78: { next=0x5dc7c;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=978;break;}
case 0x5dc7c: { next=0x5dc80;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=979;break;}
case 0x5dc80: { next=0x5dc84;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=980;break;}
case 0x5dc84: { next=0x5dc8a;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=981;break;}
case 0x5dc8a: { next=0x5dc90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dc90u);
next=target;
slot=982;break;}
case 0x5dc90: { next=0x5dc96;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\xde\xa4",6))return 0;
g_cpu.A[1]=0x5dea4u;
slot=983;break;}
case 0x5dc96: { next=0x5dc9c;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=984;break;}
case 0x5dc9c: { next=0x5dc9e;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=985;break;}
case 0x5dc9e: { next=0x5dca0;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=986;break;}
case 0x5dca0: { next=0x5dca2;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=987;break;}
case 0x5dca2: { next=0x5dcaa;
if(memcmp(g_rom+pc,"\x08\x39\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=988;break;}
case 0x5dcaa: { next=0x5dcae;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dcbau:next;
slot=989;break;}
case 0x5dcae: { next=0x5dcb4;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[1]=0xff38a4u;
slot=990;break;}
case 0x5dcb4: { next=0x5dcba;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (8)),(uint16_t)(value));
render_nz(value,2);
slot=991;break;}
case 0x5dcba: { next=0x5dcc0;
if(memcmp(g_rom+pc,"\x4a\x79\x00\xff\x00\x1a",6))return 0;
uint32_t value=m68k_read16(0xff001au);
render_nz(value,2);
slot=992;break;}
case 0x5dcc0: { next=0x5dcc4;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5dcc8u:next;
slot=993;break;}
case 0x5dcc4: { next=0x5dcc8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2a",4))return 0;
next=(1)?0x5dcf0u:next;
slot=994;break;}
case 0x5dcc8: { next=0x5dcce;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\xde\xb0",6))return 0;
g_cpu.A[1]=0x5deb0u;
slot=995;break;}
case 0x5dcce: { next=0x5dcd0;
if(memcmp(g_rom+pc,"\x20\x91",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=996;break;}
case 0x5dcd0: { next=0x5dcd6;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x42",6))return 0;
uint32_t value=m68k_read16(0xffd642u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=997;break;}
case 0x5dcd6: { next=0x5dcda;
if(memcmp(g_rom+pc,"\x06\x40\x00\x64",4))return 0;
uint32_t b=0x64u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=998;break;}
case 0x5dcda: { next=0x5dce0;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x01\xea",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=999;break;}
case 0x5dce0: { next=0x5dce6;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1000;break;}
case 0x5dce6: { next=0x5dcec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dcecu);
next=target;
slot=1001;break;}
case 0x5dcec: { next=0x5dcf0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2a",4))return 0;
next=(1)?0x5dd18u:next;
slot=1002;break;}
case 0x5dcf0: { next=0x5dcf6;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\xde\xb4",6))return 0;
g_cpu.A[1]=0x5deb4u;
slot=1003;break;}
case 0x5dcf6: { next=0x5dcf8;
if(memcmp(g_rom+pc,"\x20\x91",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1004;break;}
case 0x5dcf8: { next=0x5dcfe;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x42",6))return 0;
uint32_t value=m68k_read16(0xffd642u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1005;break;}
case 0x5dcfe: { next=0x5dd02;
if(memcmp(g_rom+pc,"\x06\x40\x00\x64",4))return 0;
uint32_t b=0x64u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1006;break;}
case 0x5dd02: { next=0x5dd08;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x01\xea",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=1007;break;}
case 0x5dd08: { next=0x5dd0e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1008;break;}
case 0x5dd0e: { next=0x5dd14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dd14u);
next=target;
slot=1009;break;}
case 0x5dd14: { next=0x5dd18;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x5dd18u:next;
slot=1010;break;}
case 0x5dd18: { next=0x5dd1a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1011;break;}
case 0x5dd28: { next=0x5dd2c;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x15",4))return 0;
uint32_t value=0x15u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1012;break;}
case 0x5dd2c: { next=0x5dd30;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x0e",4))return 0;
uint32_t value=0xeu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1013;break;}
case 0x5dd30: { next=0x5dd34;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1014;break;}
case 0x5dd34: { next=0x5dd38;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1015;break;}
case 0x5dd38: { next=0x5dd3e;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=1016;break;}
case 0x5dd3e: { next=0x5dd44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dd44u);
next=target;
slot=1017;break;}
case 0x5dd44: { next=0x5dd4a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\xde\x98",6))return 0;
g_cpu.A[1]=0x5de98u;
slot=1018;break;}
case 0x5dd4a: { next=0x5dd50;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1019;break;}
case 0x5dd50: { next=0x5dd52;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1020;break;}
case 0x5dd52: { next=0x5dd54;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1021;break;}
case 0x5dd54: { next=0x5dd56;
if(memcmp(g_rom+pc,"\x20\xd9",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1022;break;}
case 0x5dd56: { next=0x5dd5e;
if(memcmp(g_rom+pc,"\x08\x39\x00\x03\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=1023;break;}
case 0x5dd5e: { next=0x5dd62;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dd6eu:next;
slot=1024;break;}
case 0x5dd62: { next=0x5dd68;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[1]=0xff38a4u;
slot=1025;break;}
case 0x5dd68: { next=0x5dd6e;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (8)),(uint16_t)(value));
render_nz(value,2);
slot=1026;break;}
case 0x5dd6e: { next=0x5dd74;
if(memcmp(g_rom+pc,"\x4a\x79\x00\xff\x00\x18",6))return 0;
uint32_t value=m68k_read16(0xff0018u);
render_nz(value,2);
slot=1027;break;}
case 0x5dd74: { next=0x5dd78;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5dd7cu:next;
slot=1028;break;}
case 0x5dd78: { next=0x5dd7c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2a",4))return 0;
next=(1)?0x5dda4u:next;
slot=1029;break;}
case 0x5dd7c: { next=0x5dd82;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\xde\xb0",6))return 0;
g_cpu.A[1]=0x5deb0u;
slot=1030;break;}
case 0x5dd82: { next=0x5dd84;
if(memcmp(g_rom+pc,"\x20\x91",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1031;break;}
case 0x5dd84: { next=0x5dd8a;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x42",6))return 0;
uint32_t value=m68k_read16(0xffd642u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1032;break;}
case 0x5dd8a: { next=0x5dd8e;
if(memcmp(g_rom+pc,"\x06\x40\x00\x14",4))return 0;
uint32_t b=0x14u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1033;break;}
case 0x5dd8e: { next=0x5dd94;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x01\xea",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=1034;break;}
case 0x5dd94: { next=0x5dd9a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1035;break;}
case 0x5dd9a: { next=0x5dda0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dda0u);
next=target;
slot=1036;break;}
case 0x5dda0: { next=0x5dda4;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2a",4))return 0;
next=(1)?0x5ddccu:next;
slot=1037;break;}
case 0x5dda4: { next=0x5ddaa;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\xde\xb4",6))return 0;
g_cpu.A[1]=0x5deb4u;
slot=1038;break;}
case 0x5ddaa: { next=0x5ddac;
if(memcmp(g_rom+pc,"\x20\x91",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1039;break;}
case 0x5ddac: { next=0x5ddb2;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x42",6))return 0;
uint32_t value=m68k_read16(0xffd642u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1040;break;}
case 0x5ddb2: { next=0x5ddb6;
if(memcmp(g_rom+pc,"\x06\x40\x00\x14",4))return 0;
uint32_t b=0x14u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1041;break;}
case 0x5ddb6: { next=0x5ddbc;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x01\xea",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=1042;break;}
case 0x5ddbc: { next=0x5ddc2;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1043;break;}
case 0x5ddc2: { next=0x5ddc8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5ddc8u);
next=target;
slot=1044;break;}
case 0x5ddc8: { next=0x5ddcc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x5ddccu:next;
slot=1045;break;}
case 0x5ddcc: { next=0x5ddce;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1046;break;}
case 0x5de2a: { next=0x5de30;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xde\xb8",6))return 0;
g_cpu.A[0]=0x5deb8u;
slot=1047;break;}
case 0x5de30: { next=0x5de36;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[1]=0xff38a4u;
slot=1048;break;}
case 0x5de36: { next=0x5de38;
if(memcmp(g_rom+pc,"\x22\xd8",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
g_cpu.A[1]+=4;
render_nz(value,4);
slot=1049;break;}
case 0x5de38: { next=0x5de3a;
if(memcmp(g_rom+pc,"\x22\xd8",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
g_cpu.A[1]+=4;
render_nz(value,4);
slot=1050;break;}
case 0x5de3a: { next=0x5de3c;
if(memcmp(g_rom+pc,"\x22\xd8",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
g_cpu.A[1]+=4;
render_nz(value,4);
slot=1051;break;}
case 0x5de3c: { next=0x5de3e;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1052;break;}
case 0x5de3e: { next=0x5de44;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x00\x1c",6))return 0;
uint32_t value=m68k_read8(0xff001cu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1053;break;}
case 0x5de44: { next=0x5de48;
if(memcmp(g_rom+pc,"\xc0\xfc\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.D[0]=(uint32_t)(uint16_t)g_cpu.D[0]*value;
render_nz(g_cpu.D[0],4);
slot=1054;break;}
case 0x5de48: { next=0x5de4e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xde\xc4",6))return 0;
g_cpu.A[0]=0x5dec4u;
slot=1055;break;}
case 0x5de4e: { next=0x5de50;
if(memcmp(g_rom+pc,"\xd0\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1056;break;}
case 0x5de50: { next=0x5de54;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1057;break;}
case 0x5de54: { next=0x5de56;
if(memcmp(g_rom+pc,"\x12\xd8",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
m68k_write8((uint32_t)(g_cpu.A[1] + (0)),(uint8_t)(value));
g_cpu.A[1]+=1;
render_nz(value,1);
slot=1058;break;}
case 0x5de56: { next=0x5de5a;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5de54u;
slot=1059;break;}
case 0x5de5a: { next=0x5de60;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x42",6))return 0;
uint32_t value=m68k_read16(0xffd642u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1060;break;}
case 0x5de60: { next=0x5de64;
if(memcmp(g_rom+pc,"\x06\x40\x00\x28",4))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1061;break;}
case 0x5de64: { next=0x5de6a;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x01\xea",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=1062;break;}
case 0x5de6a: { next=0x5de72;
if(memcmp(g_rom+pc,"\x08\x39\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t tested=m68k_read8(0xffd65au);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=1063;break;}
case 0x5de72: { next=0x5de76;
if(memcmp(g_rom+pc,"\x66\x00\x00\x16",4))return 0;
next=((g_cpu.SR&4)==0)?0x5de8au:next;
slot=1064;break;}
case 0x5de76: { next=0x5de7c;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1065;break;}
case 0x5de7c: { next=0x5de7e;
if(memcmp(g_rom+pc,"\x50\x48",2))return 0;
g_cpu.A[0]+=8;
slot=1066;break;}
case 0x5de7e: { next=0x5de82;
if(memcmp(g_rom+pc,"\x30\xbc\x00\x80",4))return 0;
uint32_t value=0x80u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1067;break;}
case 0x5de82: { next=0x5de8a;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=1068;break;}
case 0x5de8a: { next=0x5de90;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x38\xa4",6))return 0;
g_cpu.A[0]=0xff38a4u;
slot=1069;break;}
case 0x5de90: { next=0x5de96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5de96u);
next=target;
slot=1070;break;}
case 0x5de96: { next=0x5de98;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1071;break;}
case 0x5df80: { next=0x5df82;
if(memcmp(g_rom+pc,"\x2f\x0c",2))return 0;
uint32_t value=g_cpu.A[4] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1072;break;}
case 0x5df82: { next=0x5df86;
if(memcmp(g_rom+pc,"\x61\x00\x00\x9c",4))return 0;
uint32_t target=0x5e020u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5df86u);
next=target;
slot=1073;break;}
case 0x5df86: { next=0x5df8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xa8",6))return 0;
uint32_t target=0x143a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5df8cu);
next=target;
slot=1074;break;}
case 0x5df8c: { next=0x5df92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf9\xba",6))return 0;
uint32_t target=0x5f9bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5df92u);
next=target;
slot=1075;break;}
case 0x5df92: { next=0x5df96;
if(memcmp(g_rom+pc,"\x61\x00\x02\x18",4))return 0;
uint32_t target=0x5e1acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5df96u);
next=target;
slot=1076;break;}
case 0x5df96: { next=0x5df9e;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t b=0x2u & 0xffu;
uint32_t a=m68k_read8(0xffd65au);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=1077;break;}
case 0x5df9e: { next=0x5dfa2;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5dfa6u:next;
slot=1078;break;}
case 0x5dfa2: { next=0x5dfa6;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe2",4))return 0;
next=(1)?0x5df86u:next;
slot=1079;break;}
case 0x5dfa6: { next=0x5dfac;
if(memcmp(g_rom+pc,"\x45\xf9\x00\x05\xdf\xf6",6))return 0;
g_cpu.A[2]=0x5dff6u;
slot=1080;break;}
case 0x5dfac: { next=0x5dfb0;
if(memcmp(g_rom+pc,"\x61\x00\x00\x4e",4))return 0;
uint32_t target=0x5dffcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dfb0u);
next=target;
slot=1081;break;}
case 0x5dfb0: { next=0x5dfb2;
if(memcmp(g_rom+pc,"\x42\x80",2))return 0;
g_cpu.D[0]=0;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1082;break;}
case 0x5dfb2: { next=0x5dfb8;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\xdf\xd8",6))return 0;
uint32_t value=0x5dfd8u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1083;break;}
case 0x5dfb8: { next=0x5dfbe;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1084;break;}
case 0x5dfbe: { next=0x5dfc4;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1085;break;}
case 0x5dfc4: { next=0x5dfcc;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1086;break;}
case 0x5dfcc: { next=0x5dfd4;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=1087;break;}
case 0x5dfd4: { next=0x5dfd6;
if(memcmp(g_rom+pc,"\x28\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[4]=value;
slot=1088;break;}
case 0x5dfd6: { next=0x5dfd8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1089;break;}
case 0x5dffc: { next=0x5e002;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x00",6))return 0;
g_cpu.A[0]=0xff0000u;
slot=1090;break;}
case 0x5e002: { next=0x5e008;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x00\x06",6))return 0;
g_cpu.A[1]=0xff0006u;
slot=1091;break;}
case 0x5e008: { next=0x5e00c;
if(memcmp(g_rom+pc,"\x3e\x3c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1092;break;}
case 0x5e00c: { next=0x5e00e;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1093;break;}
case 0x5e00e: { next=0x5e010;
if(memcmp(g_rom+pc,"\x10\x10",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1094;break;}
case 0x5e010: { next=0x5e014;
if(memcmp(g_rom+pc,"\x10\xf2\x00\x00",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[2] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (0)),(uint8_t)(value));
g_cpu.A[0]+=1;
render_nz(value,1);
slot=1095;break;}
case 0x5e014: { next=0x5e016;
if(memcmp(g_rom+pc,"\x10\x11",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1096;break;}
case 0x5e016: { next=0x5e01a;
if(memcmp(g_rom+pc,"\x12\xf2\x00\x00",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[2] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
m68k_write8((uint32_t)(g_cpu.A[1] + (0)),(uint8_t)(value));
g_cpu.A[1]+=1;
render_nz(value,1);
slot=1097;break;}
case 0x5e01a: { next=0x5e01e;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xf0",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5e00cu;
slot=1098;break;}
case 0x5e01e: { next=0x5e020;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1099;break;}
case 0x5e020: { next=0x5e026;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0a\x10",6))return 0;
uint32_t target=0x10a10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e026u);
next=target;
slot=1100;break;}
case 0x5e026: { next=0x5e02c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x9c",6))return 0;
uint32_t target=0x5f69cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e02cu);
next=target;
slot=1101;break;}
case 0x5e02c: { next=0x5e032;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\x96",6))return 0;
uint32_t target=0x5eb96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e032u);
next=target;
slot=1102;break;}
case 0x5e032: { next=0x5e038;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xae",6))return 0;
uint32_t target=0x5f6aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e038u);
next=target;
slot=1103;break;}
case 0x5e038: { next=0x5e03e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xc4",6))return 0;
uint32_t target=0x5f6c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e03eu);
next=target;
slot=1104;break;}
case 0x5e03e: { next=0x5e046;
if(memcmp(g_rom+pc,"\x33\xfc\x87\x00\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8700u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1105;break;}
case 0x5e046: { next=0x5e04c;
if(memcmp(g_rom+pc,"\x2c\x7c\x00\x00\x00\x00",6))return 0;
uint32_t value=0x0u & 0xffffffffu;
g_cpu.A[6]=value;
slot=1106;break;}
case 0x5e04c: { next=0x5e056;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf8\xdc\x00\xff\x01\xe2",10))return 0;
uint32_t value=0x5f8dcu & 0xffffffffu;
m68k_write32(0xff01e2u,(uint32_t)(value));
render_nz(value,4);
slot=1107;break;}
case 0x5e056: { next=0x5e05e;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1108;break;}
case 0x5e05e: { next=0x5e066;
if(memcmp(g_rom+pc,"\x33\xfc\x8b\x02\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8b02u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1109;break;}
case 0x5e066: { next=0x5e06e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\x01\xea",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xff01eau,(uint16_t)(value));
render_nz(value,2);
slot=1110;break;}
case 0x5e06e: { next=0x5e074;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x14\x94",6))return 0;
g_cpu.A[1]=0xff1494u;
slot=1111;break;}
case 0x5e074: { next=0x5e07a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x3f\xac\xb6",6))return 0;
g_cpu.A[0]=0x3facb6u;
slot=1112;break;}
case 0x5e07a: { next=0x5e080;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfc\xa2",6))return 0;
uint32_t target=0x5fca2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e080u);
next=target;
slot=1113;break;}
case 0x5e080: { next=0x5e084;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1114;break;}
case 0x5e084: { next=0x5e08a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xf6",6))return 0;
uint32_t target=0x5f5f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e08au);
next=target;
slot=1115;break;}
case 0x5e08a: { next=0x5e090;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xce",6))return 0;
uint32_t target=0xe7ceu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e090u);
next=target;
slot=1116;break;}
case 0x5e090: { next=0x5e098;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x20\x00\xff\xe7\xb8",8))return 0;
uint32_t value=0x20u & 0xffffu;
m68k_write16(0xffe7b8u,(uint16_t)(value));
render_nz(value,2);
slot=1117;break;}
case 0x5e098: { next=0x5e09e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xe9\xca",6))return 0;
g_cpu.A[0]=0x5e9cau;
slot=1118;break;}
case 0x5e09e: { next=0x5e0a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e0a4u);
next=target;
slot=1119;break;}
case 0x5e0a4: { next=0x5e0aa;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xea\x6e",6))return 0;
g_cpu.A[0]=0x5ea6eu;
slot=1120;break;}
case 0x5e0aa: { next=0x5e0b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e0b0u);
next=target;
slot=1121;break;}
case 0x5e0b0: { next=0x5e0b6;
if(memcmp(g_rom+pc,"\x45\xf9\x00\x05\xdf\xe6",6))return 0;
g_cpu.A[2]=0x5dfe6u;
slot=1122;break;}
case 0x5e0b6: { next=0x5e0ba;
if(memcmp(g_rom+pc,"\x61\x00\xff\x44",4))return 0;
uint32_t target=0x5dffcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e0bau);
next=target;
slot=1123;break;}
case 0x5e0ba: { next=0x5e0c4;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\xea\x00\xff\xd6\x42",10))return 0;
uint32_t value=m68k_read16(0xff01eau);
m68k_write16(0xffd642u,(uint16_t)(value));
render_nz(value,2);
slot=1124;break;}
case 0x5e0c4: { next=0x5e0ca;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xea\x2a",6))return 0;
g_cpu.A[0]=0x5ea2au;
slot=1125;break;}
case 0x5e0ca: { next=0x5e0d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e0d0u);
next=target;
slot=1126;break;}
case 0x5e0d0: { next=0x5e0da;
if(memcmp(g_rom+pc,"\x33\xf9\x00\xff\x01\xea\x00\xff\xd6\x44",10))return 0;
uint32_t value=m68k_read16(0xff01eau);
m68k_write16(0xffd644u,(uint16_t)(value));
render_nz(value,2);
slot=1127;break;}
case 0x5e0da: { next=0x5e0e0;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xea\x4c",6))return 0;
g_cpu.A[0]=0x5ea4cu;
slot=1128;break;}
case 0x5e0e0: { next=0x5e0e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xeb\xa2",6))return 0;
uint32_t target=0x5eba2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e0e6u);
next=target;
slot=1129;break;}
case 0x5e0e6: { next=0x5e0ec;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x00",6))return 0;
g_cpu.A[0]=0xff0000u;
slot=1130;break;}
case 0x5e0ec: { next=0x5e0f2;
if(memcmp(g_rom+pc,"\x20\xfc\x03\x00\x05\x02",6))return 0;
uint32_t value=0x3000502u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1131;break;}
case 0x5e0f2: { next=0x5e0f6;
if(memcmp(g_rom+pc,"\x30\xbc\x01\x04",4))return 0;
uint32_t value=0x104u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1132;break;}
case 0x5e0f6: { next=0x5e0fc;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\x06",6))return 0;
g_cpu.A[0]=0xff0006u;
slot=1133;break;}
case 0x5e0fc: { next=0x5e102;
if(memcmp(g_rom+pc,"\x20\xfc\x03\x00\x05\x02",6))return 0;
uint32_t value=0x3000502u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1134;break;}
case 0x5e102: { next=0x5e106;
if(memcmp(g_rom+pc,"\x30\xbc\x01\x04",4))return 0;
uint32_t value=0x104u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1135;break;}
case 0x5e106: { next=0x5e10c;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x02\x1e",6))return 0;
m68k_write8(0xff021eu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1136;break;}
case 0x5e10c: { next=0x5e112;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xd6\x58",6))return 0;
m68k_write8(0xffd658u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1137;break;}
case 0x5e112: { next=0x5e118;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x5f\x94",6))return 0;
g_cpu.A[0]=0xff5f94u;
slot=1138;break;}
case 0x5e118: { next=0x5e11c;
if(memcmp(g_rom+pc,"\x30\xbc\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1139;break;}
case 0x5e11c: { next=0x5e124;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x08\x00\xff\x9f\x6c",8))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16(0xff9f6cu,(uint16_t)(value));
render_nz(value,2);
slot=1140;break;}
case 0x5e124: { next=0x5e12c;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x08\x00\xff\x9f\x6e",8))return 0;
uint32_t value=0x8u & 0xffffu;
m68k_write16(0xff9f6eu,(uint16_t)(value));
render_nz(value,2);
slot=1141;break;}
case 0x5e12c: { next=0x5e134;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=1142;break;}
case 0x5e134: { next=0x5e13a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\x76",6))return 0;
uint32_t target=0x34476u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e13au);
next=target;
slot=1143;break;}
case 0x5e13a: { next=0x5e140;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\x5e",6))return 0;
uint32_t target=0x1445eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e140u);
next=target;
slot=1144;break;}
case 0x5e140: { next=0x5e142;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1145;break;}
case 0x5e142: { next=0x5e14c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xe2\xa6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5e2a6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1146;break;}
case 0x5e14c: { next=0x5e152;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e152u);
next=target;
slot=1147;break;}
case 0x5e152: { next=0x5e154;
if(memcmp(g_rom+pc,"\x72\x01",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[1],4);
slot=1148;break;}
case 0x5e154: { next=0x5e15e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xe3\x10\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5e310u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1149;break;}
case 0x5e15e: { next=0x5e164;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e164u);
next=target;
slot=1150;break;}
case 0x5e164: { next=0x5e166;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1151;break;}
case 0x5e166: { next=0x5e170;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xe3\x7a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5e37au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1152;break;}
case 0x5e170: { next=0x5e176;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e176u);
next=target;
slot=1153;break;}
case 0x5e176: { next=0x5e178;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1154;break;}
case 0x5e178: { next=0x5e182;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\xf7\xd0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5f7d0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1155;break;}
case 0x5e182: { next=0x5e188;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e188u);
next=target;
slot=1156;break;}
case 0x5e188: { next=0x5e18e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x12",6))return 0;
m68k_write32(0xff0212u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1157;break;}
case 0x5e18e: { next=0x5e194;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\x02\x16",6))return 0;
m68k_write32(0xff0216u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1158;break;}
case 0x5e194: { next=0x5e19c;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x07\x00\xff\x02\x0d",8))return 0;
uint32_t value=0x7u & 0xffu;
m68k_write8(0xff020du,(uint8_t)(value));
render_nz(value,1);
slot=1159;break;}
case 0x5e19c: { next=0x5e1a4;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x02\x00\xff\x02\x0f",8))return 0;
uint32_t value=0x2u & 0xffu;
m68k_write8(0xff020fu,(uint8_t)(value));
render_nz(value,1);
slot=1160;break;}
case 0x5e1a4: { next=0x5e1aa;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\x70",6))return 0;
m68k_write16(0xff9f70u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1161;break;}
case 0x5e1aa: { next=0x5e1ac;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1162;break;}
case 0x5e1ac: { next=0x5e1b4;
if(memcmp(g_rom+pc,"\x0c\x79\x0a\x8c\x00\xff\x9f\x70",8))return 0;
uint32_t b=0xa8cu & 0xffffu;
uint32_t a=m68k_read16(0xff9f70u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1163;break;}
case 0x5e1b4: { next=0x5e1b8;
if(memcmp(g_rom+pc,"\x6f\x00\x00\x84",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x5e23au:next;
slot=1164;break;}
case 0x5e1b8: { next=0x5e1c0;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\x02\x1e",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=1165;break;}
case 0x5e1c0: { next=0x5e1c8;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\xd6\x56",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xffd656u,(uint8_t)(value));
render_nz(value,1);
slot=1166;break;}
case 0x5e1c8: { next=0x5e1cc;
if(memcmp(g_rom+pc,"\x61\x00\x00\x72",4))return 0;
uint32_t target=0x5e23cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e1ccu);
next=target;
slot=1167;break;}
case 0x5e1cc: { next=0x5e1d0;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xd7",4))return 0;
uint32_t value=0xd7u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1168;break;}
case 0x5e1d0: { next=0x5e1d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e1d6u);
next=target;
slot=1169;break;}
case 0x5e1d6: { next=0x5e1d8;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1170;break;}
case 0x5e1d8: { next=0x5e1e0;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x1e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=1171;break;}
case 0x5e1e0: { next=0x5e1e8;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x00\x00\xff\xd6\x56",8))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8(0xffd656u,(uint8_t)(value));
render_nz(value,1);
slot=1172;break;}
case 0x5e1e8: { next=0x5e1ea;
if(memcmp(g_rom+pc,"\x7e\x05",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[7],4);
slot=1173;break;}
case 0x5e1ea: { next=0x5e1ee;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xd7",4))return 0;
uint32_t value=0xd7u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1174;break;}
case 0x5e1ee: { next=0x5e1f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e1f4u);
next=target;
slot=1175;break;}
case 0x5e1f4: { next=0x5e1f6;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1176;break;}
case 0x5e1f6: { next=0x5e1fa;
if(memcmp(g_rom+pc,"\x61\x00\x00\x44",4))return 0;
uint32_t target=0x5e23cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e1fau);
next=target;
slot=1177;break;}
case 0x5e1fa: { next=0x5e200;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x1e",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff021eu);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff021eu,(uint8_t)(value));
slot=1178;break;}
case 0x5e200: { next=0x5e206;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\xd6\x56",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xffd656u,(uint8_t)(value));
slot=1179;break;}
case 0x5e206: { next=0x5e20a;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1180;break;}
case 0x5e20a: { next=0x5e210;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e210u);
next=target;
slot=1181;break;}
case 0x5e210: { next=0x5e214;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xd8",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5e1eau;
slot=1182;break;}
case 0x5e214: { next=0x5e21a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xf4\xa2",6))return 0;
uint32_t target=0xf4a2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e21au);
next=target;
slot=1183;break;}
case 0x5e21a: { next=0x5e222;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t value=0x2u & 0xffu;
m68k_write8(0xffd65au,(uint8_t)(value));
render_nz(value,1);
slot=1184;break;}
case 0x5e222: { next=0x5e22a;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x06\x00\xff\x02\x1e",8))return 0;
uint32_t value=0x6u & 0xffu;
m68k_write8(0xff021eu,(uint8_t)(value));
render_nz(value,1);
slot=1185;break;}
case 0x5e22a: { next=0x5e232;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x06\x00\xff\xd6\x58",8))return 0;
uint32_t value=0x6u & 0xffu;
m68k_write8(0xffd658u,(uint8_t)(value));
render_nz(value,1);
slot=1186;break;}
case 0x5e232: { next=0x5e234;
if(memcmp(g_rom+pc,"\x58\x4f",2))return 0;
g_cpu.A[7]+=4;
slot=1187;break;}
case 0x5e234: { next=0x5e23a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\xdf\xb0",6))return 0;
next=0x5dfb0u;
slot=1188;break;}
case 0x5e23a: { next=0x5e23c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1189;break;}
case 0x5e23c: { next=0x5e23e;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1190;break;}
case 0x5e23e: { next=0x5e244;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1191;break;}
case 0x5e244: { next=0x5e248;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1192;break;}
case 0x5e248: { next=0x5e24e;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xe2\x6e",6))return 0;
g_cpu.A[0]=0x5e26eu;
slot=1193;break;}
case 0x5e24e: { next=0x5e254;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x6a",6))return 0;
uint32_t target=0x5f66au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e254u);
next=target;
slot=1194;break;}
case 0x5e254: { next=0x5e256;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1195;break;}
case 0x5e256: { next=0x5e25c;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1196;break;}
case 0x5e25c: { next=0x5e260;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1197;break;}
case 0x5e260: { next=0x5e266;
if(memcmp(g_rom+pc,"\x41\xf9\x00\x05\xe2\x6e",6))return 0;
g_cpu.A[0]=0x5e26eu;
slot=1198;break;}
case 0x5e266: { next=0x5e26c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\x38",6))return 0;
uint32_t target=0x5f638u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5e26cu);
next=target;
slot=1199;break;}
case 0x5e26c: { next=0x5e26e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1200;break;}
case 0x5f5f6: { next=0x5f5fa;
if(memcmp(g_rom+pc,"\x48\xe7\x80\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1201;break;}
case 0x5f5fa: { next=0x5f5fc;
if(memcmp(g_rom+pc,"\xe9\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>12)&1;
uint32_t value=(a<<4)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1202;break;}
case 0x5f5fc: { next=0x5f602;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[0]=0xff00a6u;
slot=1203;break;}
case 0x5f602: { next=0x5f604;
if(memcmp(g_rom+pc,"\xd0\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1204;break;}
case 0x5f604: { next=0x5f606;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=1205;break;}
case 0x5f606: { next=0x5f60c;
if(memcmp(g_rom+pc,"\xd1\xfc\x00\x00\x00\x16",6))return 0;
uint32_t value=0x16u & 0xffffffffu;
g_cpu.A[0]+=value;
slot=1206;break;}
case 0x5f60c: { next=0x5f610;
if(memcmp(g_rom+pc,"\x30\xfc\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
g_cpu.A[0]+=2;
render_nz(value,2);
slot=1207;break;}
case 0x5f610: { next=0x5f616;
if(memcmp(g_rom+pc,"\x20\xfc\x04\x44\x06\x66",6))return 0;
uint32_t value=0x4440666u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1208;break;}
case 0x5f616: { next=0x5f61c;
if(memcmp(g_rom+pc,"\x20\xbc\x0a\xaa\x0c\xcc",6))return 0;
uint32_t value=0xaaa0cccu & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1209;break;}
case 0x5f61c: { next=0x5f61e;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1210;break;}
case 0x5f61e: { next=0x5f622;
if(memcmp(g_rom+pc,"\xd0\xfc\x00\x36",4))return 0;
uint32_t value=0x36u & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1211;break;}
case 0x5f622: { next=0x5f626;
if(memcmp(g_rom+pc,"\x30\xfc\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
g_cpu.A[0]+=2;
render_nz(value,2);
slot=1212;break;}
case 0x5f626: { next=0x5f62c;
if(memcmp(g_rom+pc,"\x20\xfc\x00\x24\x00\x66",6))return 0;
uint32_t value=0x240066u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1213;break;}
case 0x5f62c: { next=0x5f632;
if(memcmp(g_rom+pc,"\x20\xfc\x02\x88\x04\xaa",6))return 0;
uint32_t value=0x28804aau & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
g_cpu.A[0]+=4;
render_nz(value,4);
slot=1214;break;}
case 0x5f632: { next=0x5f636;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1215;break;}
case 0x5f636: { next=0x5f638;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1216;break;}
case 0x5f638: { next=0x5f63c;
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
slot=1217;break;}
case 0x5f63c: { next=0x5f63e;
if(memcmp(g_rom+pc,"\xe7\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>13)&1;
uint32_t value=(a<<3)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1218;break;}
case 0x5f63e: { next=0x5f640;
if(memcmp(g_rom+pc,"\xd0\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1219;break;}
case 0x5f640: { next=0x5f646;
if(memcmp(g_rom+pc,"\x33\xd8\x00\xff\xd6\x60",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
m68k_write16(0xffd660u,(uint16_t)(value));
render_nz(value,2);
slot=1220;break;}
case 0x5f646: { next=0x5f64c;
if(memcmp(g_rom+pc,"\x33\xd8\x00\xff\xd6\x5e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
m68k_write16(0xffd65eu,(uint16_t)(value));
render_nz(value,2);
slot=1221;break;}
case 0x5f64c: { next=0x5f652;
if(memcmp(g_rom+pc,"\x33\xd8\x00\xff\xd6\x64",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
m68k_write16(0xffd664u,(uint16_t)(value));
render_nz(value,2);
slot=1222;break;}
case 0x5f652: { next=0x5f658;
if(memcmp(g_rom+pc,"\x33\xd0\x00\xff\xd6\x62",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
m68k_write16(0xffd662u,(uint16_t)(value));
render_nz(value,2);
slot=1223;break;}
case 0x5f658: { next=0x5f65e;
if(memcmp(g_rom+pc,"\x33\xc1\x00\xff\xd6\x68",6))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16(0xffd668u,(uint16_t)(value));
render_nz(value,2);
slot=1224;break;}
case 0x5f65e: { next=0x5f664;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfa\x4e",6))return 0;
uint32_t target=0x5fa4eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f664u);
next=target;
slot=1225;break;}
case 0x5f664: { next=0x5f668;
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
slot=1226;break;}
case 0x5f668: { next=0x5f66a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1227;break;}
case 0x5f66a: { next=0x5f66e;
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
slot=1228;break;}
case 0x5f66e: { next=0x5f670;
if(memcmp(g_rom+pc,"\xe7\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>13)&1;
uint32_t value=(a<<3)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1229;break;}
case 0x5f670: { next=0x5f672;
if(memcmp(g_rom+pc,"\xd0\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1230;break;}
case 0x5f672: { next=0x5f678;
if(memcmp(g_rom+pc,"\x33\xd8\x00\xff\xd6\x60",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
m68k_write16(0xffd660u,(uint16_t)(value));
render_nz(value,2);
slot=1231;break;}
case 0x5f678: { next=0x5f67e;
if(memcmp(g_rom+pc,"\x33\xd8\x00\xff\xd6\x5e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
m68k_write16(0xffd65eu,(uint16_t)(value));
render_nz(value,2);
slot=1232;break;}
case 0x5f67e: { next=0x5f684;
if(memcmp(g_rom+pc,"\x33\xd8\x00\xff\xd6\x64",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=2;
m68k_write16(0xffd664u,(uint16_t)(value));
render_nz(value,2);
slot=1233;break;}
case 0x5f684: { next=0x5f68a;
if(memcmp(g_rom+pc,"\x33\xd0\x00\xff\xd6\x62",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
m68k_write16(0xffd662u,(uint16_t)(value));
render_nz(value,2);
slot=1234;break;}
case 0x5f68a: { next=0x5f690;
if(memcmp(g_rom+pc,"\x33\xc1\x00\xff\xd6\x68",6))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16(0xffd668u,(uint16_t)(value));
render_nz(value,2);
slot=1235;break;}
case 0x5f690: { next=0x5f696;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xfa\x4e",6))return 0;
uint32_t target=0x5fa4eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f696u);
next=target;
slot=1236;break;}
case 0x5f696: { next=0x5f69a;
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
slot=1237;break;}
case 0x5f69a: { next=0x5f69c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1238;break;}
case 0x5f7ec: { next=0x5f7f0;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1239;break;}
case 0x5f7f0: { next=0x5f7f4;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1240;break;}
case 0x5f7f4: { next=0x5f7fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xaa",6))return 0;
uint32_t target=0xe7aau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f7fau);
next=target;
slot=1241;break;}
case 0x5f7fa: { next=0x5f800;
if(memcmp(g_rom+pc,"\x20\x7c\x00\x05\xf8\x16",6))return 0;
uint32_t value=0x5f816u & 0xffffffffu;
g_cpu.A[0]=value;
slot=1242;break;}
case 0x5f800: { next=0x5f802;
if(memcmp(g_rom+pc,"\x42\x81",2))return 0;
g_cpu.D[1]=0;
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1243;break;}
case 0x5f802: { next=0x5f806;
if(memcmp(g_rom+pc,"\x12\x30\x00\x00",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1244;break;}
case 0x5f806: { next=0x5f808;
if(memcmp(g_rom+pc,"\x3f\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1245;break;}
case 0x5f808: { next=0x5f80e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f80eu);
next=target;
slot=1246;break;}
case 0x5f80e: { next=0x5f810;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1247;break;}
case 0x5f810: { next=0x5f814;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1248;break;}
case 0x5f814: { next=0x5f816;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1249;break;}
case 0x5f828: { next=0x5f82c;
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
slot=1250;break;}
case 0x5f82c: { next=0x5f832;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x5d\xd4",6))return 0;
g_cpu.A[0]=0xff5dd4u;
slot=1251;break;}
case 0x5f832: { next=0x5f834;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1252;break;}
case 0x5f834: { next=0x5f83a;
if(memcmp(g_rom+pc,"\x12\x39\x00\xff\x02\x1e",6))return 0;
uint32_t value=m68k_read8(0xff021eu);
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1253;break;}
case 0x5f83a: { next=0x5f83c;
if(memcmp(g_rom+pc,"\xd2\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=1254;break;}
case 0x5f83c: { next=0x5f83e;
if(memcmp(g_rom+pc,"\xd4\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=1255;break;}
case 0x5f83e: { next=0x5f840;
if(memcmp(g_rom+pc,"\x32\x1a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1256;break;}
case 0x5f840: { next=0x5f844;
if(memcmp(g_rom+pc,"\xc2\xfc\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.D[1]=(uint32_t)(uint16_t)g_cpu.D[1]*value;
render_nz(g_cpu.D[1],4);
slot=1257;break;}
case 0x5f844: { next=0x5f846;
if(memcmp(g_rom+pc,"\xd0\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1258;break;}
case 0x5f846: { next=0x5f848;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=1259;break;}
case 0x5f848: { next=0x5f84a;
if(memcmp(g_rom+pc,"\x4a\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
render_nz(value,2);
slot=1260;break;}
case 0x5f84a: { next=0x5f84e;
if(memcmp(g_rom+pc,"\x67\x00\x00\x2c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5f878u:next;
slot=1261;break;}
case 0x5f84e: { next=0x5f852;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x5f852u:next;
slot=1262;break;}
case 0x5f852: { next=0x5f858;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f858u);
next=target;
slot=1263;break;}
case 0x5f858: { next=0x5f85a;
if(memcmp(g_rom+pc,"\x3e\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1264;break;}
case 0x5f85a: { next=0x5f85c;
if(memcmp(g_rom+pc,"\x53\x47",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
slot=1265;break;}
case 0x5f85c: { next=0x5f85e;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1266;break;}
case 0x5f85e: { next=0x5f860;
if(memcmp(g_rom+pc,"\x50\x50",2))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
slot=1267;break;}
case 0x5f860: { next=0x5f864;
if(memcmp(g_rom+pc,"\xd0\xfc\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1268;break;}
case 0x5f864: { next=0x5f866;
if(memcmp(g_rom+pc,"\x50\x50",2))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
slot=1269;break;}
case 0x5f866: { next=0x5f86e;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=1270;break;}
case 0x5f86e: { next=0x5f874;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xd6",6))return 0;
uint32_t target=0x5f5d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f874u);
next=target;
slot=1271;break;}
case 0x5f874: { next=0x5f878;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xe6",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5f85cu;
slot=1272;break;}
case 0x5f878: { next=0x5f87c;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1273;break;}
case 0x5f87c: { next=0x5f882;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f882u);
next=target;
slot=1274;break;}
case 0x5f882: { next=0x5f884;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=1275;break;}
case 0x5f884: { next=0x5f886;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1276;break;}
case 0x5f886: { next=0x5f88a;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1277;break;}
case 0x5f88a: { next=0x5f88e;
if(memcmp(g_rom+pc,"\x3e\x3c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1278;break;}
case 0x5f88e: { next=0x5f890;
if(memcmp(g_rom+pc,"\xd3\x50",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
slot=1279;break;}
case 0x5f890: { next=0x5f894;
if(memcmp(g_rom+pc,"\xd0\xfc\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1280;break;}
case 0x5f894: { next=0x5f896;
if(memcmp(g_rom+pc,"\xd3\x50",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
slot=1281;break;}
case 0x5f896: { next=0x5f89e;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=1282;break;}
case 0x5f89e: { next=0x5f8a2;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1283;break;}
case 0x5f8a2: { next=0x5f8a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f8a8u);
next=target;
slot=1284;break;}
case 0x5f8a8: { next=0x5f8aa;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1285;break;}
case 0x5f8aa: { next=0x5f8ac;
if(memcmp(g_rom+pc,"\x93\x50",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
slot=1286;break;}
case 0x5f8ac: { next=0x5f8b0;
if(memcmp(g_rom+pc,"\xd0\xfc\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1287;break;}
case 0x5f8b0: { next=0x5f8b2;
if(memcmp(g_rom+pc,"\x93\x50",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (0)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
slot=1288;break;}
case 0x5f8b2: { next=0x5f8ba;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=1289;break;}
case 0x5f8ba: { next=0x5f8be;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1290;break;}
case 0x5f8be: { next=0x5f8c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f8c4u);
next=target;
slot=1291;break;}
case 0x5f8c4: { next=0x5f8c6;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1292;break;}
case 0x5f8c6: { next=0x5f8c8;
if(memcmp(g_rom+pc,"\x53\x41",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=1293;break;}
case 0x5f8c8: { next=0x5f8cc;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xc4",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5f88eu;
slot=1294;break;}
case 0x5f8cc: { next=0x5f8d0;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1295;break;}
case 0x5f8d0: { next=0x5f8d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf5\xea",6))return 0;
uint32_t target=0x5f5eau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5f8d6u);
next=target;
slot=1296;break;}
case 0x5f8d6: { next=0x5f8da;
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
slot=1297;break;}
case 0x5f8da: { next=0x5f8dc;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1298;break;}
case 0x5fa4e: { next=0x5fa52;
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
slot=1299;break;}
case 0x5fa52: { next=0x5fa54;
if(memcmp(g_rom+pc,"\x2f\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1300;break;}
case 0x5fa54: { next=0x5fa5c;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x44\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8144u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1301;break;}
case 0x5fa5c: { next=0x5fa62;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x68",6))return 0;
uint32_t value=m68k_read16(0xffd668u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1302;break;}
case 0x5fa62: { next=0x5fa64;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1303;break;}
case 0x5fa64: { next=0x5fa6a;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\xd6\x68",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xffd668u,(uint16_t)(value));
render_nz(value,2);
slot=1304;break;}
case 0x5fa6a: { next=0x5fa70;
if(memcmp(g_rom+pc,"\x3e\x39\x00\xff\xd6\x5e",6))return 0;
uint32_t value=m68k_read16(0xffd65eu);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1305;break;}
case 0x5fa70: { next=0x5fa76;
if(memcmp(g_rom+pc,"\x3a\x39\x00\xff\xd6\x62",6))return 0;
uint32_t value=m68k_read16(0xffd662u);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1306;break;}
case 0x5fa76: { next=0x5fa78;
if(memcmp(g_rom+pc,"\x53\x45",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=1307;break;}
case 0x5fa78: { next=0x5fa7a;
if(memcmp(g_rom+pc,"\x30\x07",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1308;break;}
case 0x5fa7a: { next=0x5fa7c;
if(memcmp(g_rom+pc,"\xef\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>9)&1;
uint32_t value=(a<<7)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1309;break;}
case 0x5fa7c: { next=0x5fa82;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x04\x94",6))return 0;
g_cpu.A[0]=0xff0494u;
slot=1310;break;}
case 0x5fa82: { next=0x5fa84;
if(memcmp(g_rom+pc,"\xd0\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1311;break;}
case 0x5fa84: { next=0x5fa8a;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\xd6\x60",6))return 0;
uint32_t value=m68k_read16(0xffd660u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1312;break;}
case 0x5fa8a: { next=0x5fa8c;
if(memcmp(g_rom+pc,"\xd2\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=1313;break;}
case 0x5fa8c: { next=0x5fa8e;
if(memcmp(g_rom+pc,"\xd0\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=1314;break;}
case 0x5fa8e: { next=0x5fa90;
if(memcmp(g_rom+pc,"\xd0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1315;break;}
case 0x5fa90: { next=0x5fa96;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\xc0\x00",6))return 0;
uint32_t b=0xc000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1316;break;}
case 0x5fa96: { next=0x5fa98;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1317;break;}
case 0x5fa98: { next=0x5fa9e;
if(memcmp(g_rom+pc,"\x3c\x39\x00\xff\xd6\x64",6))return 0;
uint32_t value=m68k_read16(0xffd664u);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1318;break;}
case 0x5fa9e: { next=0x5faa0;
if(memcmp(g_rom+pc,"\x53\x46",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[6] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
slot=1319;break;}
case 0x5faa0: { next=0x5faa2;
if(memcmp(g_rom+pc,"\x78\x00",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[4],4);
slot=1320;break;}
case 0x5faa2: { next=0x5faa4;
if(memcmp(g_rom+pc,"\x38\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1321;break;}
case 0x5faa4: { next=0x5faa6;
if(memcmp(g_rom+pc,"\xe5\x8c",2))return 0;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t carry=(a>>30)&1;
uint32_t value=(a<<2)&0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1322;break;}
case 0x5faa6: { next=0x5faa8;
if(memcmp(g_rom+pc,"\xe4\x4c",2))return 0;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t carry=(a>>1)&1;
uint32_t value=(a>>2)&0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1323;break;}
case 0x5faa8: { next=0x5faaa;
if(memcmp(g_rom+pc,"\x48\x44",2))return 0;
uint32_t value=g_cpu.D[4];
g_cpu.D[4]=(value>>16)|(value<<16);
render_nz(g_cpu.D[4],4);
slot=1324;break;}
case 0x5faaa: { next=0x5fab0;
if(memcmp(g_rom+pc,"\x23\xc4\x00\xc0\x00\x04",6))return 0;
uint32_t value=g_cpu.D[4] & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=1325;break;}
case 0x5fab0: { next=0x5fab6;
if(memcmp(g_rom+pc,"\x34\x39\x00\xc0\x00\x00",6))return 0;
uint32_t value=m68k_read16(0xc00000u);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1326;break;}
case 0x5fab6: { next=0x5faba;
if(memcmp(g_rom+pc,"\x02\x42\x9f\xff",4))return 0;
uint32_t b=0x9fffu & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1327;break;}
case 0x5faba: { next=0x5fabc;
if(memcmp(g_rom+pc,"\x42\x43",2))return 0;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1328;break;}
case 0x5fabc: { next=0x5fac2;
if(memcmp(g_rom+pc,"\x36\x39\x00\xff\xd6\x68",6))return 0;
uint32_t value=m68k_read16(0xffd668u);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1329;break;}
case 0x5fac2: { next=0x5fac4;
if(memcmp(g_rom+pc,"\xed\x4b",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t carry=(a>>10)&1;
uint32_t value=(a<<6)&0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1330;break;}
case 0x5fac4: { next=0x5fac6;
if(memcmp(g_rom+pc,"\xed\x4b",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t carry=(a>>10)&1;
uint32_t value=(a<<6)&0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1331;break;}
case 0x5fac6: { next=0x5fac8;
if(memcmp(g_rom+pc,"\xd4\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=1332;break;}
case 0x5fac8: { next=0x5faca;
if(memcmp(g_rom+pc,"\x78\x00",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[4],4);
slot=1333;break;}
case 0x5faca: { next=0x5facc;
if(memcmp(g_rom+pc,"\x38\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1334;break;}
case 0x5facc: { next=0x5face;
if(memcmp(g_rom+pc,"\xe5\x8c",2))return 0;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t carry=(a>>30)&1;
uint32_t value=(a<<2)&0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1335;break;}
case 0x5face: { next=0x5fad0;
if(memcmp(g_rom+pc,"\xe4\x4c",2))return 0;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t carry=(a>>1)&1;
uint32_t value=(a>>2)&0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1336;break;}
case 0x5fad0: { next=0x5fad4;
if(memcmp(g_rom+pc,"\x00\x44\x40\x00",4))return 0;
uint32_t b=0x4000u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1337;break;}
case 0x5fad4: { next=0x5fad6;
if(memcmp(g_rom+pc,"\x48\x44",2))return 0;
uint32_t value=g_cpu.D[4];
g_cpu.D[4]=(value>>16)|(value<<16);
render_nz(g_cpu.D[4],4);
slot=1338;break;}
case 0x5fad6: { next=0x5fadc;
if(memcmp(g_rom+pc,"\x23\xc4\x00\xc0\x00\x04",6))return 0;
uint32_t value=g_cpu.D[4] & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=1339;break;}
case 0x5fadc: { next=0x5fae2;
if(memcmp(g_rom+pc,"\x33\xc2\x00\xc0\x00\x00",6))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=1340;break;}
case 0x5fae2: { next=0x5fae4;
if(memcmp(g_rom+pc,"\x30\xc2",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (0)),(uint16_t)(value));
g_cpu.A[0]+=2;
render_nz(value,2);
slot=1341;break;}
case 0x5fae4: { next=0x5fae6;
if(memcmp(g_rom+pc,"\x54\x80",2))return 0;
uint32_t b=0x2u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1342;break;}
case 0x5fae6: { next=0x5fae8;
if(memcmp(g_rom+pc,"\x54\x81",2))return 0;
uint32_t b=0x2u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[1]=value;
slot=1343;break;}
case 0x5fae8: { next=0x5faec;
if(memcmp(g_rom+pc,"\x51\xce\xff\xb6",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5faa0u;
slot=1344;break;}
case 0x5faec: { next=0x5faee;
if(memcmp(g_rom+pc,"\x52\x47",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
slot=1345;break;}
case 0x5faee: { next=0x5faf2;
if(memcmp(g_rom+pc,"\x51\xcd\xff\x88",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[5]-1);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fa78u;
slot=1346;break;}
case 0x5faf2: { next=0x5fafa;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1347;break;}
case 0x5fafa: { next=0x5fafc;
if(memcmp(g_rom+pc,"\x22\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[1]=value;
slot=1348;break;}
case 0x5fafc: { next=0x5fb00;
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
slot=1349;break;}
case 0x5fb00: { next=0x5fb02;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1350;break;}
case 0x5fca2: { next=0x5fca6;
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
slot=1351;break;}
case 0x5fca6: { next=0x5fcae;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x44\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8144u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1352;break;}
case 0x5fcae: { next=0x5fcb6;
if(memcmp(g_rom+pc,"\x33\xfc\x8f\x02\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8f02u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1353;break;}
case 0x5fcb6: { next=0x5fcba;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (32)));
g_cpu.A[0]=value;
slot=1354;break;}
case 0x5fcba: { next=0x5fcc0;
if(memcmp(g_rom+pc,"\x2f\x3c\x00\xff\x24\x94",6))return 0;
uint32_t value=0xff2494u & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1355;break;}
case 0x5fcc0: { next=0x5fcc4;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1356;break;}
case 0x5fcc4: { next=0x5fcc6;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1357;break;}
case 0x5fcc6: { next=0x5fccc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe3\x3a",6))return 0;
uint32_t target=0xe33au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fcccu);
next=target;
slot=1358;break;}
case 0x5fccc: { next=0x5fcd0;
if(memcmp(g_rom+pc,"\xde\xfc\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[7]+=(uint32_t)(int32_t)(int16_t)value;
slot=1359;break;}
case 0x5fcd0: { next=0x5fcd6;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xea",6))return 0;
uint32_t value=m68k_read16(0xff01eau);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1360;break;}
case 0x5fcd6: { next=0x5fcd8;
if(memcmp(g_rom+pc,"\xeb\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>11)&1;
uint32_t value=(a<<5)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1361;break;}
case 0x5fcd8: { next=0x5fcde;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe4\xe4",6))return 0;
uint32_t target=0xe4e4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fcdeu);
next=target;
slot=1362;break;}
case 0x5fcde: { next=0x5fce4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\xff\x24\x94",6))return 0;
uint32_t value=0xff2494u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1363;break;}
case 0x5fce4: { next=0x5fce8;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (32)));
g_cpu.A[0]=value;
slot=1364;break;}
case 0x5fce8: { next=0x5fcec;
if(memcmp(g_rom+pc,"\x2e\x28\x00\x30",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (48)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=1365;break;}
case 0x5fcec: { next=0x5fcee;
if(memcmp(g_rom+pc,"\xeb\x4f",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t carry=(a>>11)&1;
uint32_t value=(a<<5)&0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1366;break;}
case 0x5fcee: { next=0x5fcf0;
if(memcmp(g_rom+pc,"\x53\x47",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
slot=1367;break;}
case 0x5fcf0: { next=0x5fcf6;
if(memcmp(g_rom+pc,"\x33\xd9\x00\xc0\x00\x00",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=1368;break;}
case 0x5fcf6: { next=0x5fcfa;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xf8",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fcf0u;
slot=1369;break;}
case 0x5fcfa: { next=0x5fcfe;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (32)));
g_cpu.A[0]=value;
slot=1370;break;}
case 0x5fcfe: { next=0x5fd02;
if(memcmp(g_rom+pc,"\x20\x68\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.A[0]=value;
slot=1371;break;}
case 0x5fd02: { next=0x5fd04;
if(memcmp(g_rom+pc,"\x50\x88",2))return 0;
g_cpu.A[0]+=8;
slot=1372;break;}
case 0x5fd04: { next=0x5fd06;
if(memcmp(g_rom+pc,"\x20\x50",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]=value;
slot=1373;break;}
case 0x5fd06: { next=0x5fd0c;
if(memcmp(g_rom+pc,"\x2f\x3c\x00\xff\x24\x94",6))return 0;
uint32_t value=0xff2494u & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1374;break;}
case 0x5fd0c: { next=0x5fd0e;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1375;break;}
case 0x5fd0e: { next=0x5fd14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xc8\xd6",6))return 0;
uint32_t target=0xc8d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fd14u);
next=target;
slot=1376;break;}
case 0x5fd14: { next=0x5fd16;
if(memcmp(g_rom+pc,"\x50\x8f",2))return 0;
g_cpu.A[7]+=8;
slot=1377;break;}
case 0x5fd16: { next=0x5fd1c;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x24\x94",6))return 0;
g_cpu.A[1]=0xff2494u;
slot=1378;break;}
case 0x5fd1c: { next=0x5fd20;
if(memcmp(g_rom+pc,"\x24\x6f\x00\x24",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (36)));
g_cpu.A[2]=value;
slot=1379;break;}
case 0x5fd20: { next=0x5fd22;
if(memcmp(g_rom+pc,"\x26\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1380;break;}
case 0x5fd22: { next=0x5fd26;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x24",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (36)));
g_cpu.A[0]=value;
slot=1381;break;}
case 0x5fd26: { next=0x5fd2a;
if(memcmp(g_rom+pc,"\x3c\x3c\x00\x1f",4))return 0;
uint32_t value=0x1fu & 0xffffu;
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1382;break;}
case 0x5fd2a: { next=0x5fd2c;
if(memcmp(g_rom+pc,"\x24\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1383;break;}
case 0x5fd2c: { next=0x5fd30;
if(memcmp(g_rom+pc,"\x3a\x3c\x00\x1f",4))return 0;
uint32_t value=0x1fu & 0xffffu;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1384;break;}
case 0x5fd30: { next=0x5fd32;
if(memcmp(g_rom+pc,"\x30\x19",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1385;break;}
case 0x5fd32: { next=0x5fd38;
if(memcmp(g_rom+pc,"\xd0\x79\x00\xff\x01\xea",6))return 0;
uint32_t b=m68k_read16(0xff01eau);
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1386;break;}
case 0x5fd38: { next=0x5fd3a;
if(memcmp(g_rom+pc,"\x34\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
g_cpu.A[2]+=2;
render_nz(value,2);
slot=1387;break;}
case 0x5fd3a: { next=0x5fd3e;
if(memcmp(g_rom+pc,"\x51\xcd\xff\xf4",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[5]-1);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fd30u;
slot=1388;break;}
case 0x5fd3e: { next=0x5fd42;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x80",4))return 0;
uint32_t value=0x80u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=1389;break;}
case 0x5fd42: { next=0x5fd46;
if(memcmp(g_rom+pc,"\x51\xce\xff\xe6",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fd2au;
slot=1390;break;}
case 0x5fd46: { next=0x5fd4a;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (32)));
g_cpu.A[0]=value;
slot=1391;break;}
case 0x5fd4a: { next=0x5fd4e;
if(memcmp(g_rom+pc,"\x20\x68\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.A[0]=value;
slot=1392;break;}
case 0x5fd4e: { next=0x5fd54;
if(memcmp(g_rom+pc,"\xd1\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[0]+=value;
slot=1393;break;}
case 0x5fd54: { next=0x5fd56;
if(memcmp(g_rom+pc,"\x20\x10",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1394;break;}
case 0x5fd56: { next=0x5fd5a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x44",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5fd9cu:next;
slot=1395;break;}
case 0x5fd5a: { next=0x5fd5c;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1396;break;}
case 0x5fd5c: { next=0x5fd62;
if(memcmp(g_rom+pc,"\x2f\x3c\x00\xff\x24\x94",6))return 0;
uint32_t value=0xff2494u & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1397;break;}
case 0x5fd62: { next=0x5fd64;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1398;break;}
case 0x5fd64: { next=0x5fd6a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xc8\xd6",6))return 0;
uint32_t target=0xc8d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fd6au);
next=target;
slot=1399;break;}
case 0x5fd6a: { next=0x5fd6c;
if(memcmp(g_rom+pc,"\x50\x8f",2))return 0;
g_cpu.A[7]+=8;
slot=1400;break;}
case 0x5fd6c: { next=0x5fd72;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x24\x94",6))return 0;
g_cpu.A[1]=0xff2494u;
slot=1401;break;}
case 0x5fd72: { next=0x5fd76;
if(memcmp(g_rom+pc,"\x24\x6f\x00\x24",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (36)));
g_cpu.A[2]=value;
slot=1402;break;}
case 0x5fd76: { next=0x5fd7a;
if(memcmp(g_rom+pc,"\xd4\xfc\x00\x40",4))return 0;
uint32_t value=0x40u & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=1403;break;}
case 0x5fd7a: { next=0x5fd7c;
if(memcmp(g_rom+pc,"\x26\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1404;break;}
case 0x5fd7c: { next=0x5fd80;
if(memcmp(g_rom+pc,"\x3c\x3c\x00\x1f",4))return 0;
uint32_t value=0x1fu & 0xffffu;
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1405;break;}
case 0x5fd80: { next=0x5fd82;
if(memcmp(g_rom+pc,"\x24\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1406;break;}
case 0x5fd82: { next=0x5fd86;
if(memcmp(g_rom+pc,"\x3a\x3c\x00\x1f",4))return 0;
uint32_t value=0x1fu & 0xffffu;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1407;break;}
case 0x5fd86: { next=0x5fd88;
if(memcmp(g_rom+pc,"\x30\x19",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1408;break;}
case 0x5fd88: { next=0x5fd8e;
if(memcmp(g_rom+pc,"\xd0\x79\x00\xff\x01\xea",6))return 0;
uint32_t b=m68k_read16(0xff01eau);
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1409;break;}
case 0x5fd8e: { next=0x5fd90;
if(memcmp(g_rom+pc,"\x34\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
g_cpu.A[2]+=2;
render_nz(value,2);
slot=1410;break;}
case 0x5fd90: { next=0x5fd94;
if(memcmp(g_rom+pc,"\x51\xcd\xff\xf4",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[5]-1);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fd86u;
slot=1411;break;}
case 0x5fd94: { next=0x5fd98;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x80",4))return 0;
uint32_t value=0x80u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=1412;break;}
case 0x5fd98: { next=0x5fd9c;
if(memcmp(g_rom+pc,"\x51\xce\xff\xe6",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fd80u;
slot=1413;break;}
case 0x5fd9c: { next=0x5fda0;
if(memcmp(g_rom+pc,"\x30\x3c\xe0\x00",4))return 0;
uint32_t value=0xe000u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1414;break;}
case 0x5fda0: { next=0x5fda4;
if(memcmp(g_rom+pc,"\x22\x6f\x00\x24",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (36)));
g_cpu.A[1]=value;
slot=1415;break;}
case 0x5fda4: { next=0x5fdaa;
if(memcmp(g_rom+pc,"\xb3\xfc\x00\xff\x04\x94",6))return 0;
uint32_t raw=0xff0494u & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[1];
render_arith(a,b,a-b,4,0,1);
slot=1416;break;}
case 0x5fdaa: { next=0x5fdae;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x5fdb2u:next;
slot=1417;break;}
case 0x5fdae: { next=0x5fdb2;
if(memcmp(g_rom+pc,"\x30\x3c\xc0\x00",4))return 0;
uint32_t value=0xc000u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1418;break;}
case 0x5fdb2: { next=0x5fdb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe4\xe4",6))return 0;
uint32_t target=0xe4e4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fdb8u);
next=target;
slot=1419;break;}
case 0x5fdb8: { next=0x5fdbc;
if(memcmp(g_rom+pc,"\x3c\x3c\x07\xff",4))return 0;
uint32_t value=0x7ffu & 0xffffu;
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1420;break;}
case 0x5fdbc: { next=0x5fdbe;
if(memcmp(g_rom+pc,"\x30\x19",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1421;break;}
case 0x5fdbe: { next=0x5fdc4;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xc0\x00\x00",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=1422;break;}
case 0x5fdc4: { next=0x5fdc8;
if(memcmp(g_rom+pc,"\x51\xce\xff\xf6",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fdbcu;
slot=1423;break;}
case 0x5fdc8: { next=0x5fdcc;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (32)));
g_cpu.A[0]=value;
slot=1424;break;}
case 0x5fdcc: { next=0x5fdd2;
if(memcmp(g_rom+pc,"\x2f\x3c\x00\xff\x24\x94",6))return 0;
uint32_t value=0xff2494u & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1425;break;}
case 0x5fdd2: { next=0x5fdd6;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1426;break;}
case 0x5fdd6: { next=0x5fdd8;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1427;break;}
case 0x5fdd8: { next=0x5fdde;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe3\x3a",6))return 0;
uint32_t target=0xe33au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fddeu);
next=target;
slot=1428;break;}
case 0x5fdde: { next=0x5fde2;
if(memcmp(g_rom+pc,"\xde\xfc\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[7]+=(uint32_t)(int32_t)(int16_t)value;
slot=1429;break;}
case 0x5fde2: { next=0x5fde8;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x24\x94",6))return 0;
g_cpu.A[0]=0xff2494u;
slot=1430;break;}
case 0x5fde8: { next=0x5fdee;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[1]=0xff00a6u;
slot=1431;break;}
case 0x5fdee: { next=0x5fdf2;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x1f",4))return 0;
uint32_t value=0x1fu & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1432;break;}
case 0x5fdf2: { next=0x5fdf4;
if(memcmp(g_rom+pc,"\x22\xd8",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
g_cpu.A[1]+=4;
render_nz(value,4);
slot=1433;break;}
case 0x5fdf4: { next=0x5fdf8;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x5fdf2u;
slot=1434;break;}
case 0x5fdf8: { next=0x5fdfc;
if(memcmp(g_rom+pc,"\x20\x6f\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (32)));
g_cpu.A[0]=value;
slot=1435;break;}
case 0x5fdfc: { next=0x5fe00;
if(memcmp(g_rom+pc,"\x20\x28\x00\x30",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (48)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1436;break;}
case 0x5fe00: { next=0x5fe02;
if(memcmp(g_rom+pc,"\x52\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1437;break;}
case 0x5fe02: { next=0x5fe08;
if(memcmp(g_rom+pc,"\xd1\x79\x00\xff\x01\xea",6))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=m68k_read16(0xff01eau);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff01eau,(uint16_t)(value));
slot=1438;break;}
case 0x5fe08: { next=0x5fe0c;
if(memcmp(g_rom+pc,"\x61\x00\xf8\x92",4))return 0;
uint32_t target=0x5f69cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5fe0cu);
next=target;
slot=1439;break;}
case 0x5fe0c: { next=0x5fe14;
if(memcmp(g_rom+pc,"\x33\xfc\x81\x64\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8164u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=1440;break;}
case 0x5fe14: { next=0x5fe18;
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
slot=1441;break;}
case 0x5fe18: { next=0x5fe1a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1442;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions67_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions67_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions67_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
