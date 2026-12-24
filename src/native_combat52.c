/* AUTO-GENERATED static C. See generate_combat52.py and COMBAT52_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_combat52_instructions;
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

static const unsigned pcs[]={0xb35a,0xb362,0xb366,0xb36c,0xb370,0xb374,0x13e5e,0x13e60,0x13e66,0x13e8e,0x13e90,0x13e96,0x13e9a,0x13e9c,0x13ea2,0x13eb0,0x13eb2,0x13eb8,0x13eba,0x13ebc,0x13ec2,0x13ec4,0x13ec6,0x13ecc,0x13ece,0x13ed0,0x13ed6,0x13ed8,0x13eda,0x13ee0,0x13ee2,0x13ee4,0x13eea,0x13eec,0x13eee,0x13ef4,0x13ef6,0x13ef8,0x13efe,0x13f0a,0x13f0c,0x13f12,0x13f14,0x13f16,0x13f1c,0x13fba,0x13fbc,0x13fc2,0x13fd8,0x13fda,0x13fe0,0x13fe2,0x13fe4,0x13fea,0x13fec,0x13fee,0x13ff4,0x13ff6,0x13ff8,0x13ffe,0x14000,0x14002,0x14008,0x1400a,0x1400c,0x14012,0x14014,0x14016,0x1401c,0x1402e,0x14030,0x14032,0x14038,0x14df2,0x14dfa,0x14e00,0x14e06,0x14e0c,0x14e24,0x1aa44,0x1aa48,0x1aa4c,0x1aa4e,0x1aa52,0x1aa58,0x1aa5c,0x1aa60,0x1aa64,0x1ab56,0x1ab5a,0x1ab5c,0x1ab60,0x1ab66,0x1ab6c,0x1ab70,0x1ab7a,0x1ab80,0x1ab8c,0x1ab92,0x1ab98,0x1ab9a,0x1ab9e,0x1aba0,0x1aba4,0x1abaa,0x1abae,0x1abb0,0x1abb4,0x1abb8,0x1abbc,0x1b222,0x1b226,0x1b22a,0x1b22e,0x1b232,0x1b238,0x1b23e,0x1b242,0x1b246,0x1b24c,0x1b24e,0x1b254,0x1b25a,0x1b25c,0x1b262,0x1b266,0x1b268,0x1b26c,0x1b272,0x1b278,0x1b27c,0x1b27e,0x1b282,0x1b284,0x1b288,0x1b28c,0x1b290,0x1b292,0x1b296,0x1b29c,0x1b342,0x1b348,0x1b5a0,0x1b5a4,0x1b5a8,0x1b5aa,0x1b5ae,0x1b5b4,0x1b5b8,0x1b5be,0x1b5c2,0x1b5c6,0x1b5cc,0x1b7ea,0x1bc9c,0x1bca2,0x1c350,0x1c354,0x1c356,0x1c358,0x1c35c,0x1cf00,0x1cf06,0x1cf0c,0x1cf10,0x1cf44,0x1cf4e,0x1cfb4,0x1cfbe,0x1cfc2,0x1cfcc,0x1d048,0x1d04c,0x1d056,0x1d252,0x1d25c,0x1d260,0x1d26a,0x1d2c2,0x1d2cc,0x1d2d0,0x1d2da,0x1d340,0x1d34a,0x1d34e,0x1d358,0x1d36a,0x1d374,0x1d3a2,0x1d3ac,0x1d400,0x1d40a,0x1d41c,0x1d426,0x1d42a,0x1d434,0x1d438,0x1d43c,0x1d440,0x1d44a,0x1d4e0,0x1d4ea,0x1d50a,0x1d514,0x1d518,0x1d522,0x1d546,0x1d550,0x1d554,0x1d55e,0x1d562,0x1d56c,0x1d57e,0x1d588,0x1d632,0x1d63c,0x1d640,0x1d64a,0x1d65c,0x1d666,0x1d77c,0x1d786,0x1d7a6,0x1d7a8,0x1d7ae,0x1d7b2,0x1d81a,0x1d824,0x1d836,0x1d840,0x1d852,0x1d85c,0x1d860,0x1d866,0x1d86c,0x1d870,0x1d974,0x1d97e,0x1ddaa,0x1ddb4,0x1debe,0x1dec0,0x1deca,0x1ded4,0x1df56,0x1df60,0x1df64,0x1df66,0x1df70,0x1df7a,0x1dfce,0x1dfd8,0x1e006,0x1e008,0x1e00e,0x1e012,0x1e07c,0x1e080,0x1e08a,0x1e0a0,0x1e0aa,0x1e0ae,0x1e0b8,0x1e140,0x1e142,0x1e1e6,0x1e1f0,0x1e21e,0x1e228,0x1e22c,0x1e236,0x1e256,0x1e260,0x1e4c2,0x1e4cc,0x1e4d0,0x1e4da,0x1e4de,0x1e4e0,0x1e4e6,0x1e4ea,0x1e51a,0x1e51c,0x1e522,0x1e526,0x1e5ea,0x1e5ec,0x1e5f2,0x1e5f4,0x1e602,0x1e604,0x1e622,0x1e624,0x1e650,0x1e652,0x1e694,0x1e696,0x1e6a0,0x1e6a2,0x1e6ea,0x1e6f6,0x1e6f8,0x1e738,0x1e73a,0x1e756,0x1e758,0x1e762,0x1e764,0x1e7d0,0x1e7d2,0x1e7e8,0x1e7ea,0x1e7f0,0x1e956,0x1e95c,0x1e962,0x1e964,0x1e96a,0x1e970,0x1e972,0x1e976,0x1e978,0x1e97a,0x1e97e,0x1e984,0x1e986,0x1e98a,0x1e98c,0x1e990,0x1e996,0x1e9d6,0x2000e,0x20014,0x2001a,0x2001e,0x20022,0x20084,0x2008a,0x20090,0x20094,0x20098,0x2009c,0x200a0,0x200a4,0x200a8,0x200ae,0x200b2,0x200b6,0x200bc,0x200d0,0x200d8,0x200dc,0x200e2,0x20b82,0x20b86,0x20b8a,0x20b8e,0x20b94,0x20b9a,0x20b9c,0x20b9e,0x20ba4,0x20ba8,0x20bae,0x20bb4,0x20bb6,0x20bb8,0x20bbe,0x20bc2,0x21a6c,0x21a70,0x21a74,0x21a76,0x21a78,0x21e18,0x21e1e,0x21e24,0x21e28,0x21e2c,0x21e9a,0x21ea0,0x21ea6,0x21eac,0x235f4,0x235f6,0x235f8,0x235fa,0x23600,0x23602,0x238a8,0x238ae,0x238b0,0x238b2,0x238b8,0x238be,0x238c4,0x238ca,0x238d0,0x238d4,0x238d6,0x238dc,0x238de,0x238e4,0x238e6,0x238ec,0x238f2,0x238f4,0x238f6,0x238fa,0x238fe,0x23900,0x23904,0x2390a,0x23910,0x23916,0x2391c,0x23920,0x23926,0x2392c,0x23930,0x23934,0x2393a,0x2393c,0x23940,0x23944,0x23952,0x23958,0x2395e,0x23964,0x2396a,0x23970,0x23972,0x23974,0x2397a,0x23980,0x239b2,0x239b8,0x239be,0x239c4,0x239ca,0x239d0,0x239d4,0x239d6,0x239da,0x239e0,0x24318,0x24320,0x24322,0x24324,0x2432a,0x2432e,0x24332,0x24338,0x2433e,0x24344,0x24346,0x2434a,0x2434c,0x24350,0x24356,0x2435c,0x24360,0x24364,0x2436e,0x24374,0x24376,0x2437a,0x2449a,0x2449c,0x2449e,0x244a4,0x244a8,0x244ae,0x244b0,0x244b6,0x244bc,0x244c2,0x244c8,0x244ce,0x244d4,0x244d6,0x244dc,0x244e0,0x244e2,0x244e6,0x244ec,0x24764,0x24766,0x2476c,0x2476e,0x24772,0x24774,0x2477a,0x24780,0x24786,0x2478c,0x24792,0x24798,0x2479e,0x247a0,0x247a6,0x247aa,0x247ac,0x247b0,0x247b6,0x24868,0x2486a,0x24870,0x24872,0x24878,0x2487e,0x24880,0x24886,0x2488c,0x24890,0x24896,0x2489c,0x248a2,0x248a8,0x248ae,0x248b0,0x248b6,0x248bc,0x248be,0x248c4,0x248ca,0x248cc,0x248d2,0x248d6,0x248d8,0x248da,0x248dc,0x248de,0x248e0,0x248e6,0x248e8,0x248ea,0x248ee,0x248f4,0x248fa,0x24900,0x24902,0x24904,0x24908,0x2490a,0x2490e,0x24914,0x24a3c,0x24a3e,0x24a44,0x24a4e,0x24a52,0x24a58,0x24a5c,0x24a62,0x24a68,0x24a6e,0x24a74,0x24a7a,0x24a82,0x24a86,0x24a88,0x24a8c,0x24a92,0x24a98,0x24a9e,0x24aa2,0x259f6,0x259fa,0x259fc,0x25a02,0x25a0c,0x25a10,0x25a14,0x25a1a,0x25a20,0x25a22,0x25a28,0x25a2e,0x25a32,0x25a34,0x25a38,0x25a3e,0x25e26,0x25e28,0x25e2a,0x261e4,0x261ea,0x261f0,0x261f6,0x261f8,0x261fe,0x26204,0x26206,0x2620c,0x26212,0x26220,0x26248,0x2624a,0x26250,0x26252,0x26258,0x2625e,0x26264,0x2626a,0x26270,0x26276,0x26302,0x26308,0x2630e,0x26314,0x26316,0x2631c,0x26320,0x26322,0x26326,0x2632c,0x263f8,0x26400,0x26406,0x2640a,0x26410,0x26414,0x26418,0x2641c,0x26422,0x26428,0x2642e,0x26434,0x2643a,0x26440,0x26444,0x26448,0x2644c,0x26452,0x26456,0x2645a,0x26472,0x26474,0x26476,0x26478,0x2647c,0x2647e,0x26482,0x26488,0x2648a,0x2648c,0x2648e,0x26492,0x26494,0x26498,0x2649e,0x264a4,0x26b74,0x26b78,0x26b7a,0x26b7e,0x26b88,0x26b8e,0x26b90,0x26b92,0x26b98,0x26b9e,0x26ba0,0x2795a,0x2795c,0x27962,0x27964,0x27966,0x2796c,0x27972,0x27978,0x2797e,0x27984,0x27988,0x2798c,0x2798e,0x27990,0x27996,0x2799c,0x2799e,0x279a2,0x279a4,0x279aa,0x279ae,0x279b0,0x279b6,0x279b8,0x279ba,0x279c0,0x279c6,0x279ca,0x279d0,0x279d6,0x279dc,0x279e2,0x279e8,0x279ea,0x279ee,0x279f0,0x279f4,0x279fa,0x27ec0,0x27ec4,0x27ec8,0x27ece,0x27ed2,0x2809c,0x2809e,0x28172,0x2817c,0x28188,0x2818e,0x28190,0x28192,0x28194,0x2819a,0x281a0,0x281c2,0x281c4,0x281c8,0x281cc,0x281d0,0x281d6,0x28bbe,0x28bc8,0x28bca,0x28bd4,0x28bd8,0x28bdc,0x28be2,0x28be6,0x28bea,0x28c9e,0x28ca0,0x28ca2,0x28ca6,0x28f42,0x28f46,0x28f48,0x28f4c,0x28f52,0x28f54,0x28f58,0x291a4,0x291aa,0x291ac,0x291b0,0x291b6,0x291b8,0x291be,0x291c4,0x291c6,0x291ca,0x291cc,0x291d2,0x291d4,0x291da,0x291dc,0x291e2,0x291e6,0x291e8,0x291ec,0x291f0,0x291f2,0x291f6,0x291fc,0x29202,0x29204,0x29206,0x2920c,0x2920e,0x29212,0x29216,0x2921a,0x2921c,0x2921e,0x29222,0x29224,0x29228,0x2977c,0x29780,0x29784,0x29786,0x2978c,0x29790,0x297a0,0x297a4,0x297a6,0x29910,0x29914,0x29916,0x29918,0x2991a,0x2991e,0x29922,0x2994c,0x29950,0x29954,0x29958,0x2995e,0x2a516,0x2a518,0x2a51a,0x2a520,0x2a522,0x2a528,0x2a52e,0x2a532,0x2a534,0x2a538,0x2a53e,0x2a540,0x2a542,0x2a544,0x2a546,0x2a54a,0x2a550,0x2a556,0x2b4b4,0x2b4b6,0x2b4b8,0x2b4be,0x2b4c0,0x2b4c6,0x2b4cc,0x2b4d0,0x2b4d2,0x2b4d6,0x2b4dc,0x2b4de,0x2b4e0,0x2b4e4,0x2b4ea,0x2b4f4,0x2b4fa,0x2b4fc,0x2b500,0x2b502,0x2b506,0x2b50c,0x2b50e,0x2b512,0x2b514,0x2b518,0x2b51e,0x2b524,0x2b52a,0x2b52e,0x2b538,0x2b53e,0x2b540,0x2b546,0x2b54c,0x2b552,0x2b556,0x2b55c,0x2b562,0x2b566,0x2b56c,0x2b56e,0x2b572,0x2b576,0x2b57a,0x2b57c,0x2b580,0x2b586,0x2b5bc,0x2b5c2,0x2b5c8,0x2b5ce,0x2b5d0,0x2b5d4,0x2b5da,0x2b5dc,0x2b5e4,0x2b5ea,0x2b5ee,0x2b5f2,0x2b5fc,0x2b602,0x2b604,0x2b60a,0x2b610,0x2b612,0x2b618,0x2b61e,0x2b622,0x2b626,0x2b630,0x2b636,0x2b638,0x2b63c,0x2b63e,0x2b642,0x2b656,0x2b65a,0x2b65e,0x2b660,0x2b664,0x2b66a,0x2b66e,0x2b672,0x2b674,0x2b67a,0x2b67e,0x2b680,0x2b686,0x2b688,0x2b68c,0x2b692,0x2b698,0x2b69a,0x2b69c,0x2b6a2,0x2b6a6,0x2b6a8,0x2b6ae,0x2b6b2,0x2b6b6,0x2b6f2,0x2b6f4,0x2b6f6,0x2b6fa,0x2b6fc,0x2b700,0x2b706,0x2b70a,0x2b70c,0x2b710,0x2b716,0x2b71a,0x2b720,0x2b722,0x2b724,0x2b72a,0x2b730,0x2b736,0x2b73a,0x2b740,0x2b746,0x2b748,0x2b74e,0x2b754,0x2b756,0x2b75c,0x2b762,0x2b764,0x2b76a,0x2b770,0x2b780,0x2b782,0x2b788,0x2b78c,0x2b796,0x2b79c,0x2b7a2,0x2b7a4,0x2b7aa,0x2b7b4,0x2b7ba,0x2b7bc,0x2b7c2,0x2b7c6,0x2b7ca,0x2b7cc,0x2b7d0,0x2b7d6,0x2b7da,0x2b7de,0x2b7e0,0x2b7e4,0x2b7e6,0x2b7e8,0x2b7ee,0x2b7f0,0x2b7f6,0x2b7fc,0x2b806,0x2b80a,0x2b836,0x2b83c,0x2b842,0x2b846,0x2b84c,0x2b854,0x2b85a,0x2b860,0x2b866,0x2b868,0x2b86a,0x2b870,0x2b876,0x2b87e,0x2b882,0x2b88c,0x2b892,0x2b894,0x2b898,0x2b89a,0x2b89e,0x2b8a4,0x2b9b0,0x2b9b4,0x2b9b8,0x2b9ba,0x2b9bc,0x2b9be,0x2b9c0,0x2b9c6,0x2b9c8,0x2b9cc,0x2b9d0,0x2b9d2,0x2b9d4,0x2b9d6,0x2b9d8,0x2b9da,0x2b9dc,0x2bd5e,0x2bd62,0x2bd64,0x2bd74,0x2bd76,0x2bd7c,0x2bd7e,0x2bd82,0x2bd84,0x2bd88,0x2bd8e,0x2bd90,0x2bd92,0x2bdde,0x2bde2,0x2bde4,0x2bdea,0x2bdee,0x2bdf4,0x2bdf6,0x2bdfc,0x2bdfe,0x2be04,0x2be06,0x2be0c,0x2be0e,0x2be14,0x2be16,0x2be18,0x2be1e,0x2be20,0x2be24,0x2be26,0x2be2a,0x2be2e,0x2be34,0x2be36,0x2be38,0x2be3c,0x2be3e,0x2be42,0x2be48,0x2be52,0x2be56,0x2be5c,0x2be62,0x2be64,0x2be66,0x2be6c,0x2be6e,0x2be72,0x2be76,0x2be7c,0x2be7e,0x2be82,0x2be86,0x2be8a,0x2be8e,0x2be90,0x2be96,0x2be9a,0x2be9c,0x2bea2,0x2bea8,0x2beaa,0x2beae,0x2beb0,0x2beb6,0x2beb8,0x2bebc,0x2bec0,0x2bec4,0x2bec6,0x2beca,0x2bed0,0x2bed6,0x2bede,0x2bee4,0x2beea,0x2bef0,0x2c132,0x2c138,0x2c1ce,0x2c1d0,0x2c1d2,0x2c1d8,0x2c1de,0x2c1e2,0x2c1e4,0x2c1e8,0x2c1ee,0x2c1f0,0x2c1f4,0x2c1f8,0x2c1fc,0x2c200,0x2c202,0x2c204,0x2c206,0x2c20c,0x2c216,0x2c21a,0x2c21c,0x2c220,0x2c224,0x2c226,0x2c22a,0x2c22c,0x2c230,0x2c236,0x2c23c,0x2c23e,0x2c244,0x2c248,0x2c24e,0x2c254,0x2c256,0x2c25a,0x2c25e,0x2c262,0x2c264,0x2c268,0x2c26e,0x2c272,0x2c276,0x2c27a,0x2c27c,0x2c282,0x2d4ca,0x2d4cc,0x2d4ce,0x2d4d4,0x2d4d6,0x2d4da,0x2d4de,0x2d4e4,0x2d4e6,0x2d4ea,0x2d4ec,0x2d4f0,0x2d4f6,0x2d500,0x2d504,0x2d506,0x2d50a,0x2d50c,0x2d510,0x2d518,0x2d51c,0x2d522,0x2d528,0x2d52e,0x2d530,0x2d532,0x2d536,0x2d53a,0x2d53e,0x2d540,0x2d544,0x2d54a,0x2d550,0x2d552,0x2d554,0x2d55a,0x2d55c,0x2d562,0x2d568,0x2d56e,0x2d572,0x2d578,0x2d57a,0x2d57e,0x2d582,0x2d588,0x2d58a,0x2d58e,0x2d590,0x2d594,0x2d59a,0x2d68e,0x2d690,0x2d694,0x2d69a,0x2d69c,0x2d6a0,0x2d6a4,0x2d6aa,0x2d6b0,0x2d6b4,0x2d6b6,0x2d6ba,0x2d6c0,0x2d6c6,0x2d6ca,0x2d6ce,0x2d6d0,0x2d6d2,0x2d6d4,0x2d6d8,0x2d6da,0x2d6e0,0x2d6e2,0x2d6e8,0x2d74e,0x2d8e6,0x2d8ec,0x2d8ee,0x2d8f4,0x2d8f6,0x2d8f8,0x2d8fe,0x2d900,0x2d93a,0x2d940,0x2d9e4,0x2d9ea,0x2d9ee,0x2da14,0x2da18,0x2da1a,0x2da1e,0x2da24,0x2da26,0x2da28,0x2da2e,0x2da30,0x2da36,0x2da3a,0x2da5a,0x2da60,0x2da64,0x2da66,0x2da6c,0x2da70,0x2da74,0x2da7a,0x2da7e,0x2da82,0x2e7f8,0x2e7fe,0x2e804,0x2e808,0x2e80c,0x2e812,0x2e814,0x2e81a,0x2e820,0x2e826,0x2e82c,0x2e830,0x2e836,0x2e83a,0x2e840,0x2e842,0x2e846,0x2e848,0x2e84e,0x2e854,0x2e858,0x2e85e,0x2e860,0x2e862,0x2e868,0x2e86a,0x2e86e,0x2e872,0x2e874,0x2e888,0x2e88e,0x2e892,0x2e898,0x2e89c,0x2e8a4,0x2e8a6,0x2e8ac,0x2e8b2,0x2e8b4,0x2e8ba,0x2e8c0,0x2e8c4,0x2e8ca,0x2e8ce,0x2e8d0,0x2e8d6,0x2e8da,0x2e8de,0x2e8e4,0x2e8ea,0x2e8f0,0x2e8f6,0x2e8fc,0x2e8fe,0x2e900,0x2e902,0x2e904,0x2e90a,0x2e910,0x2e916,0x2e91c,0x2e920,0x2e926,0x2e928,0x2e92c,0x2e930,0x2e934,0x2e93a,0x2e93c,0x2e942,0x2e948,0x2e94a,0x2e94e,0x2e950,0x2e954,0x2e95a,0x2e964,0x2e96a,0x2e96e,0x2e974,0x2e976,0x2e97c,0x2e97e,0x2e982,0x2e984,0x2e988,0x2e98e,0x2ea82,0x2ea86,0x2ea88,0x2ea8a,0x2ea8c,0x2ea92,0x2ea94,0x2ea98,0x2ea9c,0x2ea9e,0x2eab2,0x2eeb2,0x2eeb8,0x2eebe,0x2eec0,0x2eec6,0x2eec8,0x2eece,0x2eed4,0x2eeda,0x2eee0,0x2eee6,0x2eeea,0x2eeec,0x2eeee,0x2eef4,0x2eef8,0x2eefa,0x2ef00,0x2ef02,0x2ef08,0x2ef0a,0x2ef10,0x2ef18,0x2ef1a,0x2ef1e,0x2ef22,0x2ef26,0x2ef28,0x2ef2e,0x2ef32,0x2ef34,0x2ef3a,0x2ef3c,0x2ef3e,0x2ef40,0x2ef44,0x2ef46,0x2ef4c,0x2ef4e,0x2ef54,0x2ef56,0x2ef58,0x2ef9e,0x2efa4,0x2efa8,0x2efae,0x2efb0,0x2efb4,0x2efb6,0x2efba,0x2efc0,0x2eff8,0x2effc,0x2f002,0x2f006,0x2f00c,0x2f00e,0x2f014,0x2f016,0x2f018,0x2f01e,0x2f024,0x2f026,0x2f02a,0x2f02c,0x2f030,0x2f036,0x2f03a,0x2f040,0x2f042,0x302f4,0x302fa,0x302fe,0x30300,0x30306,0x3030a,0x3030e,0x30310,0x30316,0x3031a,0x3031c,0x30320,0x30326,0x3032c,0x3032e,0x30334,0x3033a,0x3033e,0x30340,0x30346,0x30348,0x3034e,0x30350,0x30352,0x30354,0x303aa,0x303ae,0x303b4,0x303b6,0x303ba,0x303bc,0x303be,0x303c4,0x303c6,0x303cc,0x303d2,0x303d4,0x303da,0x303dc,0x303e2,0x303e6,0x303ec,0x303ee,0x303f2,0x303f4,0x303f8,0x303fe,0x30754,0x3075a,0x30766,0x3076c,0x3076e,0x30770,0x30776,0x30778,0x3077c,0x3077e,0x30782,0x31eb0,0x31eb6,0x31ebc,0x31ebe,0x31ec4,0x31ec8,0x31ecc,0x31ed0,0x31ed4,0x31ed8,0x31edc,0x31ee2,0x31ee6,0x31eea,0x31ef0,0x31ef2,0x31ef4,0x31ef8,0x31efa,0x31f00,0x31f02,0x31f04,0x31f0a,0x31f0c,0x31f12,0x31f1a,0x31f20,0x31f26,0x31f2a,0x31f30,0x31f32,0x31f38,0x31f3a,0x31f40,0x31f46,0x31f4c,0x31f50,0x31f54,0x31f5a,0x31f5e,0x31f64,0x31f68,0x31f6c,0x31f70,0x31f72,0x31f78,0x31f7a,0x31f80,0x31f82,0x31f84,0x31f86,0x31f88,0x31f8e,0x31f92,0x31f96,0x31f98,0x31f9a,0x31f9c,0x31f9e,0x31fa0,0x31fa2,0x31fa4,0x31fa6,0x31fa8,0x31fac,0x31fae,0x31fb6,0x324d6,0x324da,0x324e0,0x324e2,0x324e4,0x324ee,0x324f4,0x324f6,0x324fa,0x324fc,0x32502,0x32504,0x32506,0x3250a,0x3253e,0x32540,0x32544,0x3254a,0x32550,0x32552,0x32558,0x3255e,0x32562,0x32564,0x32566,0x3256c,0x32572,0x32574,0x32576,0x3257c,0x3257e,0x32584,0x3258a,0x32590,0x32596,0x3259c,0x3259e,0x325a2,0x325a8,0x325ae,0x325b2,0x32d78,0x32d7c,0x32d82,0x32d88,0x32d8e,0x32d92,0x32d9a,0x32da0,0x32da6,0x32dac,0x32db0,0x32db2,0x32db8,0x32dba,0x32dbc,0x32dbe,0x32dc0,0x32dc2,0x32dc8,0x32dce,0x32dd0,0x32dd4,0x32dd6,0x32dda,0x32de0,0x335e2,0x335e4,0x335ea,0x335f4,0x335fa,0x335fc,0x33600,0x33602,0x33608,0x33612,0x33618,0x3361a,0x3361e,0x33624,0x33626,0x3362a,0x3362c,0x33630,0x33636,0x3363c,0x33642,0x33644,0x33646,0x33648,0x3364e,0x33654,0x3365a,0x33660,0x33664,0x3366a,0x33670,0x33676,0x3367c,0x3367e,0x33680,0x33682,0x3368a,0x3368c,0x3368e,0x33692,0x33696,0x33698,0x3369c,0x3369e,0x336a2,0x336a4,0x336a8,0x336ae,0x336b4,0x336ba,0x336bc,0x336c0,0x336c2,0x336c6,0x336cc,0x336ce,0x336d4,0x336da,0x336de,0x336e0,0x336e6,0x336e8,0x336ee,0x336f4,0x336f6,0x336fa,0x33702,0x33708,0x3370e,0x33710,0x33712,0x33718,0x3371e,0x33724,0x3372a,0x3372e,0x33730,0x33736,0x3373c,0x33740,0x33746,0x33748,0x3374e,0x33754,0x33758,0x3375c,0x3375e,0x33764,0x33766,0x33768,0x3376a,0x3376c,0x33772,0x33780,0x33784,0x3378e,0x33794,0x369ae,0x369b0,0x369b4,0x369ba,0x369bc,0x369be,0x369c0,0x369c4,0x369c8,0x369cc,0x3a258,0x3a25a,0x3a25e,0x3a262,0x3a266,0x48458,0x4845e,0x48464,0x48468,0x4846e,0x48472,0x48476,0x4847a,0x4847e,0x48482,0x48486,0x48488,0x4848a,0x4848c,0x4848e,0x48494,0x48496,0x48498,0x4849a,0x484a0,0x484a2,0x484a4,0x551b8,0x551be,0x551c4,0x551c6,0x551ca,0x551ce,0x551d0,0x551d2,0x551d8,0x551de,0x551e4,0x551ea,0x551f0,0x551f6,0x551fa,0x551fc,0x55200,0x55206,0x5520a,0x5520c,0x55216,0x5521c,0x55220,0x55226,0x55228,0x5522e,0x55234,0x55236,0x55238,0x5523e,0x55242,0x55248,0x5524a,0x55250,0x55256,0x5525a,0x5525e,0x55262,0x55264,0x55268,0x55270,0x55276,0x5527c,0x55282,0x55288,0x5528a,0x5528c,0x55292,0x55298,0x5529a,0x5529e,0x552a0,0x552a4,0x552aa,0x552b0,0x552b4,0x552b6,0x552bc,0x552be,0x552c4,0x552ca,0x552d0,0x552d2,0x552d8,0x5591a,0x5591c,0x55922,0x55928,0x5592c,0x5592e,0x55934,0x55938,0x5593c,0x55940,0x55944,0x55948,0x5594a,0x5594e,0x55954,0x55956,0x55990,0x55992,0x55998,0x5599e,0x559a2,0x559a4,0x559aa,0x559ae,0x559b2,0x559b6,0x559ba,0x56270,0x56276,0x5627a,0x5627c,0x56280,0x56286,0x5628a,0x5628c,0x56290,0x56296,0x5629a,0x562a0,0x562a2,0x562a4,0x562aa,0x562ac,0x562ae,0x562b4,0x562b6,0x562b8,0x562bc,0x562be,0x562c4,0x562c8,0x562ce,0x562d0,0x562d6,0x562dc,0x562e0,0x562ea,0x562f0,0x562f6,0x562fc,0x56300,0x56306,0x56308,0x5630e,0x56310,0x56314,0x56316,0x5631a,0x56320,0x56322,0x56326,0x5632a,0x5632c,0x56330,0x56332,0x56336,0x5633c,0x56340,0x56342,0x56348,0x5634c,0x5634e,0x56352,0x56358,0x5635a,0x56360,0x56366,0x56368,0x5636e,0x56374,0x56376,0x5637a,0x5637c,0x56382,0x56386,0x5638c,0x5638e,0x56392,0x56394,0x56398,0x5639e,0x563a2,0x563aa,0x563ac,0x563b2,0x563b8,0x563be,0x566e8,0x566ec,0x566f0,0x566fa,0x56736,0x56908,0x5690a,0x56910};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_combat52_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0xb374:return 3;case 0x14032:return 2;case 0x14e00:return 2;case 0x1aa44:return 2;case 0x1aa58:return 2;case 0x1ab7a:return 2;case 0x1ab92:return 2;case 0x1abb4:return 2;case 0x1b222:return 2;case 0x1b226:return 2;case 0x1b22a:return 2;case 0x1b22e:return 2;case 0x1b238:return 2;case 0x1b23e:return 2;case 0x1b24e:return 2;case 0x1b254:return 2;case 0x1b284:return 2;case 0x1b348:return 2;case 0x1b5a0:return 2;case 0x1b5b8:return 2;case 0x1b5c2:return 2;case 0x1bc9c:return 2;case 0x1c356:return 2;case 0x1c35c:return 3;case 0x1cf0c:return 2;case 0x1d048:return 2;case 0x1d438:return 2;case 0x1d7ae:return 2;case 0x1d86c:return 2;case 0x1deca:return 2;case 0x1df70:return 2;case 0x1e00e:return 2;case 0x1e07c:return 2;case 0x1e140:return 2;case 0x1e4e6:return 2;case 0x1e522:return 2;case 0x1e95c:return 2;case 0x1e964:return 2;case 0x1e96a:return 2;case 0x20014:return 2;case 0x2008a:return 2;case 0x200a8:return 2;case 0x20b82:return 2;case 0x20b94:return 2;case 0x20b9e:return 2;case 0x20bae:return 2;case 0x20bb8:return 2;case 0x21a78:return 3;case 0x21e1e:return 2;case 0x21ea0:return 2;case 0x238b8:return 2;case 0x238be:return 2;case 0x238c4:return 2;case 0x238ca:return 2;case 0x238d6:return 2;case 0x238de:return 2;case 0x2390a:return 2;case 0x2391c:return 2;case 0x23920:return 2;case 0x23926:return 2;case 0x23934:return 2;case 0x23952:return 2;case 0x2395e:return 2;case 0x23974:return 2;case 0x2397a:return 2;case 0x239b8:return 2;case 0x239c4:return 2;case 0x2432a:return 2;case 0x2436e:return 2;case 0x244a4:return 2;case 0x244a8:return 2;case 0x244b0:return 2;case 0x244bc:return 2;case 0x2476e:return 2;case 0x24774:return 2;case 0x2477a:return 2;case 0x24786:return 2;case 0x2486a:return 2;case 0x24872:return 2;case 0x24878:return 2;case 0x2488c:return 2;case 0x24896:return 2;case 0x248a2:return 2;case 0x248a8:return 2;case 0x248b0:return 2;case 0x248b6:return 2;case 0x248be:return 2;case 0x248cc:return 2;case 0x248e0:return 2;case 0x248ee:return 2;case 0x248fa:return 2;case 0x24a4e:return 2;case 0x24a52:return 2;case 0x24a58:return 2;case 0x24a62:return 2;case 0x24a6e:return 2;case 0x24a92:return 2;case 0x24a98:return 2;case 0x259f6:return 2;case 0x25a0c:return 2;case 0x25a10:return 2;case 0x25a14:return 2;case 0x25a1a:return 2;case 0x25a22:return 2;case 0x261ea:return 2;case 0x261fe:return 2;case 0x26206:return 2;case 0x2624a:return 2;case 0x2625e:return 2;case 0x2626a:return 2;case 0x26406:return 2;case 0x2640a:return 2;case 0x2641c:return 2;case 0x26422:return 2;case 0x26428:return 2;case 0x2642e:return 2;case 0x2644c:return 2;case 0x264a4:return 2;case 0x26b88:return 2;case 0x26b92:return 2;case 0x26b98:return 2;case 0x27984:return 2;case 0x27988:return 2;case 0x27990:return 2;case 0x27996:return 2;case 0x279ba:return 2;case 0x279d0:return 2;case 0x279dc:return 2;case 0x27ec8:return 2;case 0x27ed2:return 3;case 0x2809e:return 2;case 0x281d6:return 2;case 0x28be2:return 2;case 0x28bea:return 3;case 0x28c9e:return 2;case 0x28ca6:return 3;case 0x28f52:return 2;case 0x28f58:return 3;case 0x291b8:return 2;case 0x291cc:return 2;case 0x291dc:return 2;case 0x291f0:return 2;case 0x291fc:return 2;case 0x29222:return 3;case 0x29228:return 3;case 0x29786:return 2;case 0x29790:return 3;case 0x29916:return 2;case 0x29922:return 3;case 0x29958:return 2;case 0x2a51a:return 2;case 0x2a522:return 2;case 0x2a550:return 2;case 0x2b4b8:return 2;case 0x2b4c0:return 2;case 0x2b4e4:return 2;case 0x2b4f4:return 2;case 0x2b538:return 2;case 0x2b540:return 2;case 0x2b552:return 2;case 0x2b562:return 2;case 0x2b56e:return 2;case 0x2b5c2:return 2;case 0x2b5c8:return 2;case 0x2b5d4:return 2;case 0x2b5fc:return 2;case 0x2b604:return 2;case 0x2b60a:return 2;case 0x2b612:return 2;case 0x2b618:return 2;case 0x2b630:return 2;case 0x2b664:return 2;case 0x2b674:return 2;case 0x2b680:return 2;case 0x2b69c:return 2;case 0x2b6a8:return 2;case 0x2b6f6:return 2;case 0x2b6fc:return 2;case 0x2b724:return 2;case 0x2b736:return 2;case 0x2b746:return 2;case 0x2b754:return 2;case 0x2b762:return 2;case 0x2b770:return 2;case 0x2b782:return 2;case 0x2b796:return 2;case 0x2b7b4:return 2;case 0x2b7d0:return 2;case 0x2b7e0:return 2;case 0x2b7e8:return 2;case 0x2b7f6:return 2;case 0x2b806:return 2;case 0x2b83c:return 2;case 0x2b842:return 2;case 0x2b846:return 2;case 0x2b85a:return 2;case 0x2b860:return 2;case 0x2b86a:return 2;case 0x2b88c:return 2;case 0x2bd76:return 2;case 0x2bdde:return 2;case 0x2bde4:return 2;case 0x2bdee:return 2;case 0x2bdf6:return 2;case 0x2bdfe:return 2;case 0x2be06:return 2;case 0x2be0e:return 2;case 0x2be26:return 2;case 0x2be2e:return 2;case 0x2be52:return 2;case 0x2be5c:return 2;case 0x2be76:return 2;case 0x2be7e:return 2;case 0x2be90:return 2;case 0x2beaa:return 2;case 0x2beb8:return 2;case 0x2bede:return 2;case 0x2beea:return 2;case 0x2c132:return 2;case 0x2c1d2:return 2;case 0x2c1f0:return 2;case 0x2c206:return 2;case 0x2c216:return 2;case 0x2c21c:return 2;case 0x2c220:return 2;case 0x2c236:return 2;case 0x2c248:return 2;case 0x2c256:return 2;case 0x2c27c:return 2;case 0x2d4ce:return 2;case 0x2d4d6:return 2;case 0x2d4de:return 2;case 0x2d500:return 2;case 0x2d50c:return 2;case 0x2d51c:return 2;case 0x2d532:return 2;case 0x2d54a:return 2;case 0x2d554:return 2;case 0x2d55c:return 2;case 0x2d568:return 2;case 0x2d56e:return 2;case 0x2d57a:return 2;case 0x2d582:return 2;case 0x2d694:return 2;case 0x2d6c0:return 2;case 0x2d6da:return 2;case 0x2d6e2:return 2;case 0x2d6e8:return 3;case 0x2d8ee:return 2;case 0x2d940:return 3;case 0x2d9e4:return 2;case 0x2d9ee:return 3;case 0x2da1e:return 2;case 0x2da28:return 2;case 0x2da30:return 2;case 0x2da3a:return 3;case 0x2da64:return 3;case 0x2da66:return 2;case 0x2da74:return 2;case 0x2e7fe:return 2;case 0x2e808:return 2;case 0x2e80c:return 2;case 0x2e814:return 2;case 0x2e820:return 2;case 0x2e83a:return 2;case 0x2e848:return 2;case 0x2e84e:return 2;case 0x2e854:return 2;case 0x2e858:return 2;case 0x2e862:return 2;case 0x2e892:return 2;case 0x2e8a6:return 2;case 0x2e8ac:return 2;case 0x2e8b4:return 2;case 0x2e8ba:return 2;case 0x2e8c0:return 2;case 0x2e8c4:return 2;case 0x2e8d0:return 2;case 0x2e8de:return 2;case 0x2e8ea:return 2;case 0x2e8f6:return 2;case 0x2e904:return 2;case 0x2e90a:return 2;case 0x2e910:return 2;case 0x2e916:return 2;case 0x2e920:return 2;case 0x2e930:return 2;case 0x2e934:return 2;case 0x2e93c:return 2;case 0x2e942:return 2;case 0x2e964:return 2;case 0x2e96e:return 2;case 0x2e976:return 2;case 0x2ea8c:return 2;case 0x2ea92:return 3;case 0x2eab2:return 3;case 0x2eeb8:return 2;case 0x2eec0:return 2;case 0x2eec8:return 2;case 0x2eed4:return 2;case 0x2eeda:return 2;case 0x2ef22:return 2;case 0x2ef28:return 2;case 0x2ef34:return 2;case 0x2ef46:return 2;case 0x2ef4e:return 2;case 0x2f006:return 2;case 0x2f00e:return 2;case 0x2f03a:return 2;case 0x302fa:return 2;case 0x30300:return 2;case 0x3030a:return 2;case 0x3032e:return 2;case 0x30334:return 2;case 0x30340:return 2;case 0x30348:return 2;case 0x303aa:return 2;case 0x303cc:return 2;case 0x303dc:return 2;case 0x303e6:return 2;case 0x30782:return 3;case 0x31eb6:return 2;case 0x31ebe:return 2;case 0x31ed8:return 2;case 0x31edc:return 2;case 0x31ee6:return 2;case 0x31eea:return 2;case 0x31efa:return 2;case 0x31f04:return 2;case 0x31f20:return 2;case 0x31f3a:return 2;case 0x31f46:return 2;case 0x31f54:return 2;case 0x31f5e:return 2;case 0x31f7a:return 2;case 0x31fb6:return 3;case 0x324ee:return 2;case 0x324fc:return 2;case 0x32540:return 2;case 0x32566:return 2;case 0x32576:return 2;case 0x32584:return 2;case 0x32596:return 2;case 0x325a8:return 2;case 0x32d88:return 2;case 0x32da6:return 2;case 0x32db2:return 2;case 0x32dc2:return 2;case 0x32dc8:return 2;case 0x335f4:return 2;case 0x33612:return 2;case 0x33624:return 2;case 0x33636:return 2;case 0x33664:return 2;case 0x33670:return 2;case 0x336ae:return 2;case 0x336b4:return 2;case 0x336ce:return 2;case 0x336e0:return 2;case 0x336e8:return 2;case 0x33712:return 2;case 0x33730:return 2;case 0x33736:return 2;case 0x33740:return 2;case 0x33748:return 2;case 0x3375e:return 2;case 0x3376a:return 3;case 0x3378e:return 2;case 0x33794:return 3;case 0x369bc:return 3;case 0x48468:return 2;case 0x551be:return 2;case 0x551d2:return 2;case 0x551de:return 2;case 0x551ea:return 2;case 0x55216:return 2;case 0x55228:return 2;case 0x55238:return 2;case 0x55242:return 2;case 0x5524a:return 2;case 0x5528c:return 2;case 0x55292:return 2;case 0x552aa:return 2;case 0x552b6:return 2;case 0x552be:return 2;case 0x552ca:return 2;case 0x552d2:return 2;case 0x5591c:return 2;case 0x55922:return 2;case 0x55928:return 2;case 0x55992:return 2;case 0x55998:return 2;case 0x5599e:return 2;case 0x56276:return 2;case 0x5629a:return 2;case 0x562a4:return 2;case 0x562ae:return 2;case 0x562be:return 2;case 0x562c8:return 2;case 0x562ea:return 2;case 0x562f0:return 2;case 0x562f6:return 2;case 0x56300:return 2;case 0x56308:return 2;case 0x56342:return 2;case 0x56352:return 2;case 0x5635a:return 2;case 0x56360:return 2;case 0x56368:return 2;case 0x5636e:return 2;case 0x56376:return 2;case 0x5637c:return 2;case 0x56386:return 2;case 0x563ac:return 2;case 0x563b2:return 2;default:return 0;}}
int umk3_native_combat52_step(unsigned pc){if(pc<0xb35a||pc>0x56910)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0xb35a: { next=0xb362;
if(memcmp(g_rom+pc,"\x25\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=0;break;}
case 0xb362: { next=0xb366;
if(memcmp(g_rom+pc,"\x15\x40\x00\x48",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1;break;}
case 0xb366: { next=0xb36c;
if(memcmp(g_rom+pc,"\x35\x68\x00\x1e\x00\x1e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=2;break;}
case 0xb36c: { next=0xb370;
if(memcmp(g_rom+pc,"\x42\x6a\x00\x2e",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[2] + (46)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=3;break;}
case 0xb370: { next=0xb374;
if(memcmp(g_rom+pc,"\x42\x6a\x00\x30",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[2] + (48)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=4;break;}
case 0xb374: { next=0xb376;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=5;break;}
case 0x13e5e: { next=0x13e60;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x13e60: { next=0x13e66;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x36",6))return 0;
uint32_t value=0xfff236u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=7;break;}
case 0x13e66: { next=0x13e6a;
if(memcmp(g_rom+pc,"\x60\x00\x00\xb6",4))return 0;
next=(1)?0x13f1eu:next;
slot=8;break;}
case 0x13e8e: { next=0x13e90;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=9;break;}
case 0x13e90: { next=0x13e96;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x8a",6))return 0;
uint32_t value=0xfff28au & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=10;break;}
case 0x13e96: { next=0x13e9a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x86",4))return 0;
next=(1)?0x13f1eu:next;
slot=11;break;}
case 0x13e9a: { next=0x13e9c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=12;break;}
case 0x13e9c: { next=0x13ea2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x8a",6))return 0;
uint32_t value=0xfff28au & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=13;break;}
case 0x13ea2: { next=0x13ea6;
if(memcmp(g_rom+pc,"\x60\x00\x00\x7a",4))return 0;
next=(1)?0x13f1eu:next;
slot=14;break;}
case 0x13eb0: { next=0x13eb2;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=15;break;}
case 0x13eb2: { next=0x13eb8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xa8",6))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=16;break;}
case 0x13eb8: { next=0x13eba;
if(memcmp(g_rom+pc,"\x60\x76",2))return 0;
next=(1)?0x13f30u:next;
slot=17;break;}
case 0x13eba: { next=0x13ebc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=18;break;}
case 0x13ebc: { next=0x13ec2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xa8",6))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=19;break;}
case 0x13ec2: { next=0x13ec4;
if(memcmp(g_rom+pc,"\x60\x6c",2))return 0;
next=(1)?0x13f30u:next;
slot=20;break;}
case 0x13ec4: { next=0x13ec6;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=21;break;}
case 0x13ec6: { next=0x13ecc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xa8",6))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=22;break;}
case 0x13ecc: { next=0x13ece;
if(memcmp(g_rom+pc,"\x60\x62",2))return 0;
next=(1)?0x13f30u:next;
slot=23;break;}
case 0x13ece: { next=0x13ed0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=24;break;}
case 0x13ed0: { next=0x13ed6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xa8",6))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=25;break;}
case 0x13ed6: { next=0x13ed8;
if(memcmp(g_rom+pc,"\x60\x58",2))return 0;
next=(1)?0x13f30u:next;
slot=26;break;}
case 0x13ed8: { next=0x13eda;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=27;break;}
case 0x13eda: { next=0x13ee0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xa8",6))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=28;break;}
case 0x13ee0: { next=0x13ee2;
if(memcmp(g_rom+pc,"\x60\x4e",2))return 0;
next=(1)?0x13f30u:next;
slot=29;break;}
case 0x13ee2: { next=0x13ee4;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=30;break;}
case 0x13ee4: { next=0x13eea;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xfc",6))return 0;
uint32_t value=0xfff3fcu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=31;break;}
case 0x13eea: { next=0x13eec;
if(memcmp(g_rom+pc,"\x60\x44",2))return 0;
next=(1)?0x13f30u:next;
slot=32;break;}
case 0x13eec: { next=0x13eee;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=33;break;}
case 0x13eee: { next=0x13ef4;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xfc",6))return 0;
uint32_t value=0xfff3fcu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=34;break;}
case 0x13ef4: { next=0x13ef6;
if(memcmp(g_rom+pc,"\x60\x3a",2))return 0;
next=(1)?0x13f30u:next;
slot=35;break;}
case 0x13ef6: { next=0x13ef8;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=36;break;}
case 0x13ef8: { next=0x13efe;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xfc",6))return 0;
uint32_t value=0xfff3fcu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=37;break;}
case 0x13efe: { next=0x13f00;
if(memcmp(g_rom+pc,"\x60\x30",2))return 0;
next=(1)?0x13f30u:next;
slot=38;break;}
case 0x13f0a: { next=0x13f0c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=39;break;}
case 0x13f0c: { next=0x13f12;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x36",6))return 0;
uint32_t value=0xfff236u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=40;break;}
case 0x13f12: { next=0x13f14;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x13f1eu:next;
slot=41;break;}
case 0x13f14: { next=0x13f16;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x13f16: { next=0x13f1c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf3\xa8",6))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=43;break;}
case 0x13f1c: { next=0x13f1e;
if(memcmp(g_rom+pc,"\x60\x12",2))return 0;
next=(1)?0x13f30u:next;
slot=44;break;}
case 0x13fba: { next=0x13fbc;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=45;break;}
case 0x13fbc: { next=0x13fc2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\xde",6))return 0;
uint32_t value=0xfff2deu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=46;break;}
case 0x13fc2: { next=0x13fc4;
if(memcmp(g_rom+pc,"\x60\x5a",2))return 0;
next=(1)?0x1401eu:next;
slot=47;break;}
case 0x13fd8: { next=0x13fda;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=48;break;}
case 0x13fda: { next=0x13fe0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\xde",6))return 0;
uint32_t value=0xfff2deu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=49;break;}
case 0x13fe0: { next=0x13fe2;
if(memcmp(g_rom+pc,"\x60\x3c",2))return 0;
next=(1)?0x1401eu:next;
slot=50;break;}
case 0x13fe2: { next=0x13fe4;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=51;break;}
case 0x13fe4: { next=0x13fea;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf4\x50",6))return 0;
uint32_t value=0xfff450u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=52;break;}
case 0x13fea: { next=0x13fec;
if(memcmp(g_rom+pc,"\x60\x42",2))return 0;
next=(1)?0x1402eu:next;
slot=53;break;}
case 0x13fec: { next=0x13fee;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=54;break;}
case 0x13fee: { next=0x13ff4;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf4\x50",6))return 0;
uint32_t value=0xfff450u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=55;break;}
case 0x13ff4: { next=0x13ff6;
if(memcmp(g_rom+pc,"\x60\x38",2))return 0;
next=(1)?0x1402eu:next;
slot=56;break;}
case 0x13ff6: { next=0x13ff8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=57;break;}
case 0x13ff8: { next=0x13ffe;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf4\x50",6))return 0;
uint32_t value=0xfff450u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=58;break;}
case 0x13ffe: { next=0x14000;
if(memcmp(g_rom+pc,"\x60\x2e",2))return 0;
next=(1)?0x1402eu:next;
slot=59;break;}
case 0x14000: { next=0x14002;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=60;break;}
case 0x14002: { next=0x14008;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf4\x50",6))return 0;
uint32_t value=0xfff450u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=61;break;}
case 0x14008: { next=0x1400a;
if(memcmp(g_rom+pc,"\x60\x24",2))return 0;
next=(1)?0x1402eu:next;
slot=62;break;}
case 0x1400a: { next=0x1400c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=63;break;}
case 0x1400c: { next=0x14012;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf4\x50",6))return 0;
uint32_t value=0xfff450u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=64;break;}
case 0x14012: { next=0x14014;
if(memcmp(g_rom+pc,"\x60\x1a",2))return 0;
next=(1)?0x1402eu:next;
slot=65;break;}
case 0x14014: { next=0x14016;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=66;break;}
case 0x14016: { next=0x1401c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf4\x50",6))return 0;
uint32_t value=0xfff450u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=67;break;}
case 0x1401c: { next=0x1401e;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x1402eu:next;
slot=68;break;}
case 0x1402e: { next=0x14030;
if(memcmp(g_rom+pc,"\x74\x01",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[2],4);
slot=69;break;}
case 0x14030: { next=0x14032;
if(memcmp(g_rom+pc,"\x76\x00",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[3],4);
slot=70;break;}
case 0x14032: { next=0x14038;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x3f\x42",6))return 0;
uint32_t target=0x13f42u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x14038u);
next=target;
slot=71;break;}
case 0x14038: { next=0x1403c;
if(memcmp(g_rom+pc,"\x65\x00\x01\x32",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1416cu:next;
slot=72;break;}
case 0x14df2: { next=0x14dfa;
if(memcmp(g_rom+pc,"\x02\xa8\x7f\xff\xff\xff\x00\x3a",8))return 0;
uint32_t b=0x7fffffffu & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (58)));
uint32_t value=a&b;
m68k_write32((uint32_t)(g_cpu.A[0] + (58)),(uint32_t)(value));
render_nz(value,4);
slot=73;break;}
case 0x14dfa: { next=0x14e00;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x4e\x2a",6))return 0;
uint32_t value=0x14e2au & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=74;break;}
case 0x14e00: { next=0x14e06;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x14e06u);
next=target;
slot=75;break;}
case 0x14e06: { next=0x14e0c;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x01\x00\x3e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=76;break;}
case 0x14e0c: { next=0x14e0e;
if(memcmp(g_rom+pc,"\x66\x16",2))return 0;
next=((g_cpu.SR&4)==0)?0x14e24u:next;
slot=77;break;}
case 0x14e24: { next=0x14e2a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=78;break;}
case 0x1aa44: { next=0x1aa48;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x6a",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1aa48u);
next=target;
slot=79;break;}
case 0x1aa48: { next=0x1aa4c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1aa58u;
slot=80;break;}
case 0x1aa4c: { next=0x1aa4e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=81;break;}
case 0x1aa4e: { next=0x1aa52;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=82;break;}
case 0x1aa52: { next=0x1aa58;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xf2",6))return 0;
next=0x1e5f2u;
slot=83;break;}
case 0x1aa58: { next=0x1aa5c;
if(memcmp(g_rom+pc,"\x61\x00\x06\x3a",4))return 0;
uint32_t target=0x1b094u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1aa5cu);
next=target;
slot=84;break;}
case 0x1aa5c: { next=0x1aa60;
if(memcmp(g_rom+pc,"\x08\x00\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=85;break;}
case 0x1aa60: { next=0x1aa64;
if(memcmp(g_rom+pc,"\x66\x00\xff\x0c",4))return 0;
next=((g_cpu.SR&4)==0)?0x1a96eu:next;
slot=86;break;}
case 0x1aa64: { next=0x1aa68;
if(memcmp(g_rom+pc,"\x60\x00\xff\x5e",4))return 0;
next=(1)?0x1a9c4u:next;
slot=87;break;}
case 0x1ab56: { next=0x1ab5a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1ab66u;
slot=88;break;}
case 0x1ab5a: { next=0x1ab5c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=89;break;}
case 0x1ab5c: { next=0x1ab60;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=90;break;}
case 0x1ab60: { next=0x1ab66;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xea",6))return 0;
next=0x1e5eau;
slot=91;break;}
case 0x1ab66: { next=0x1ab6c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x0b",6))return 0;
uint32_t value=0x60bu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=92;break;}
case 0x1ab6c: { next=0x1ab70;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=93;break;}
case 0x1ab70: { next=0x1ab7a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x06\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x6u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=94;break;}
case 0x1ab7a: { next=0x1ab80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xfc",6))return 0;
uint32_t target=0x28dfcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ab80u);
next=target;
slot=95;break;}
case 0x1ab80: { next=0x1ab82;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1ab8cu:next;
slot=96;break;}
case 0x1ab8c: { next=0x1ab92;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=97;break;}
case 0x1ab92: { next=0x1ab98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ab98u);
next=target;
slot=98;break;}
case 0x1ab98: { next=0x1ab9a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=99;break;}
case 0x1ab9a: { next=0x1ab9e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1abaau;
slot=100;break;}
case 0x1ab9e: { next=0x1aba0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=101;break;}
case 0x1aba0: { next=0x1aba4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=102;break;}
case 0x1aba4: { next=0x1abaa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x67\x00",6))return 0;
next=0x56700u;
slot=103;break;}
case 0x1abaa: { next=0x1abae;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x44",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (68)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=104;break;}
case 0x1abae: { next=0x1abb0;
if(memcmp(g_rom+pc,"\x50\x40",2))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=105;break;}
case 0x1abb0: { next=0x1abb4;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x44",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (68)),(uint16_t)(value));
render_nz(value,2);
slot=106;break;}
case 0x1abb4: { next=0x1abb8;
if(memcmp(g_rom+pc,"\x61\x00\x04\xde",4))return 0;
uint32_t target=0x1b094u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1abb8u);
next=target;
slot=107;break;}
case 0x1abb8: { next=0x1abbc;
if(memcmp(g_rom+pc,"\x08\x00\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=108;break;}
case 0x1abbc: { next=0x1abc0;
if(memcmp(g_rom+pc,"\x66\x00\xfd\xb0",4))return 0;
next=((g_cpu.SR&4)==0)?0x1a96eu:next;
slot=109;break;}
case 0x1b222: { next=0x1b226;
if(memcmp(g_rom+pc,"\x61\x00\x06\x8c",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b226u);
next=target;
slot=110;break;}
case 0x1b226: { next=0x1b22a;
if(memcmp(g_rom+pc,"\x61\x00\x06\xe6",4))return 0;
uint32_t target=0x1b90eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b22au);
next=target;
slot=111;break;}
case 0x1b22a: { next=0x1b22e;
if(memcmp(g_rom+pc,"\x61\x00\x03\x8c",4))return 0;
uint32_t target=0x1b5b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b22eu);
next=target;
slot=112;break;}
case 0x1b22e: { next=0x1b232;
if(memcmp(g_rom+pc,"\x61\x00\xfd\xa0",4))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b232u);
next=target;
slot=113;break;}
case 0x1b232: { next=0x1b238;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=114;break;}
case 0x1b238: { next=0x1b23e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b23eu);
next=target;
slot=115;break;}
case 0x1b23e: { next=0x1b242;
if(memcmp(g_rom+pc,"\x61\x00\x05\x7e",4))return 0;
uint32_t target=0x1b7beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b242u);
next=target;
slot=116;break;}
case 0x1b242: { next=0x1b246;
if(memcmp(g_rom+pc,"\x2b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (78)),(uint32_t)(value));
render_nz(value,4);
slot=117;break;}
case 0x1b246: { next=0x1b24c;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x02\x00\x6a",6))return 0;
uint32_t value=0x2u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=118;break;}
case 0x1b24c: { next=0x1b24e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=119;break;}
case 0x1b24e: { next=0x1b254;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b254u);
next=target;
slot=120;break;}
case 0x1b254: { next=0x1b25a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b25au);
next=target;
slot=121;break;}
case 0x1b25a: { next=0x1b25c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=122;break;}
case 0x1b25c: { next=0x1b262;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x01",6))return 0;
uint32_t value=0x101u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=123;break;}
case 0x1b262: { next=0x1b266;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b272u;
slot=124;break;}
case 0x1b266: { next=0x1b268;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=125;break;}
case 0x1b268: { next=0x1b26c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=126;break;}
case 0x1b26c: { next=0x1b272;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xf8",6))return 0;
next=0x1bff8u;
slot=127;break;}
case 0x1b272: { next=0x1b278;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x16",6))return 0;
uint32_t value=m68k_read16(0xfff516u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=128;break;}
case 0x1b278: { next=0x1b27c;
if(memcmp(g_rom+pc,"\x66\x00\x00\xc8",4))return 0;
next=((g_cpu.SR&4)==0)?0x1b342u:next;
slot=129;break;}
case 0x1b27c: { next=0x1b27e;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=130;break;}
case 0x1b27e: { next=0x1b282;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=131;break;}
case 0x1b282: { next=0x1b284;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=132;break;}
case 0x1b284: { next=0x1b288;
if(memcmp(g_rom+pc,"\x61\x00\x01\x3e",4))return 0;
uint32_t target=0x1b3c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b288u);
next=target;
slot=133;break;}
case 0x1b288: { next=0x1b28c;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=134;break;}
case 0x1b28c: { next=0x1b290;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b29cu;
slot=135;break;}
case 0x1b290: { next=0x1b292;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=136;break;}
case 0x1b292: { next=0x1b296;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=137;break;}
case 0x1b296: { next=0x1b29c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb7\x7e",6))return 0;
next=0x1b77eu;
slot=138;break;}
case 0x1b29c: { next=0x1b2a0;
if(memcmp(g_rom+pc,"\x64\x00\x00\xa4",4))return 0;
next=((g_cpu.SR&1)==0)?0x1b342u:next;
slot=139;break;}
case 0x1b342: { next=0x1b348;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=140;break;}
case 0x1b348: { next=0x1b34e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b34eu);
next=target;
slot=141;break;}
case 0x1b5a0: { next=0x1b5a4;
if(memcmp(g_rom+pc,"\x61\x00\x03\x0e",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b5a4u);
next=target;
slot=142;break;}
case 0x1b5a4: { next=0x1b5a8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b5b4u;
slot=143;break;}
case 0x1b5a8: { next=0x1b5aa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=144;break;}
case 0x1b5aa: { next=0x1b5ae;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=145;break;}
case 0x1b5ae: { next=0x1b5b4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe9\x56",6))return 0;
next=0x1e956u;
slot=146;break;}
case 0x1b5b4: { next=0x1b5b8;
if(memcmp(g_rom+pc,"\x60\x00\x00\xec",4))return 0;
next=(1)?0x1b6a2u:next;
slot=147;break;}
case 0x1b5b8: { next=0x1b5be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b5beu);
next=target;
slot=148;break;}
case 0x1b5be: { next=0x1b5c2;
if(memcmp(g_rom+pc,"\x65\x00\x00\xe0",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1b6a0u:next;
slot=149;break;}
case 0x1b5c2: { next=0x1b5c6;
if(memcmp(g_rom+pc,"\x61\x00\x01\x90",4))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b5c6u);
next=target;
slot=150;break;}
case 0x1b5c6: { next=0x1b5cc;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x4a",6))return 0;
uint32_t b=0x4au & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=151;break;}
case 0x1b5cc: { next=0x1b5d0;
if(memcmp(g_rom+pc,"\x62\x00\x00\xd2",4))return 0;
next=((g_cpu.SR&5)==0)?0x1b6a0u:next;
slot=152;break;}
case 0x1b7ea: { next=0x1b7ee;
if(memcmp(g_rom+pc,"\x60\x00\xfe\xb6",4))return 0;
next=(1)?0x1b6a2u:next;
slot=153;break;}
case 0x1bc9c: { next=0x1bca2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1bca2u);
next=target;
slot=154;break;}
case 0x1bca2: { next=0x1bca4;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x1bcaau:next;
slot=155;break;}
case 0x1c350: { next=0x1c354;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=156;break;}
case 0x1c354: { next=0x1c356;
if(memcmp(g_rom+pc,"\x20\x45",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
g_cpu.A[0]=value;
slot=157;break;}
case 0x1c356: { next=0x1c358;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1c358u);
next=target;
slot=158;break;}
case 0x1c358: { next=0x1c35c;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=159;break;}
case 0x1c35c: { next=0x1c35e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=160;break;}
case 0x1cf00: { next=0x1cf06;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x50\x70",6))return 0;
uint32_t value=0x5070u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=161;break;}
case 0x1cf06: { next=0x1cf0c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf5\x30",6))return 0;
uint32_t value=0x1f530u & 0xffffffffu;
g_cpu.A[3]=value;
slot=162;break;}
case 0x1cf0c: { next=0x1cf10;
if(memcmp(g_rom+pc,"\x61\x00\x1f\xf0",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1cf10u);
next=target;
slot=163;break;}
case 0x1cf10: { next=0x1cf14;
if(memcmp(g_rom+pc,"\x64\x00\x1f\xc2",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=164;break;}
case 0x1cf44: { next=0x1cf4e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xda\x5a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1da5au & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=165;break;}
case 0x1cf4e: { next=0x1cf52;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x54",4))return 0;
next=(1)?0x219a4u:next;
slot=166;break;}
case 0x1cfb4: { next=0x1cfbe;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf7\xa4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f7a4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=167;break;}
case 0x1cfbe: { next=0x1cfc2;
if(memcmp(g_rom+pc,"\x60\x00\x49\xe4",4))return 0;
next=(1)?0x219a4u:next;
slot=168;break;}
case 0x1cfc2: { next=0x1cfcc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf7\xd0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f7d0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=169;break;}
case 0x1cfcc: { next=0x1cfd0;
if(memcmp(g_rom+pc,"\x60\x00\x49\xd6",4))return 0;
next=(1)?0x219a4u:next;
slot=170;break;}
case 0x1d048: { next=0x1d04c;
if(memcmp(g_rom+pc,"\x61\x00\x11\x12",4))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d04cu);
next=target;
slot=171;break;}
case 0x1d04c: { next=0x1d056;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfa\x18\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fa18u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=172;break;}
case 0x1d056: { next=0x1d05a;
if(memcmp(g_rom+pc,"\x60\x00\x49\x4c",4))return 0;
next=(1)?0x219a4u:next;
slot=173;break;}
case 0x1d252: { next=0x1d25c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xff\x28\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1ff28u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=174;break;}
case 0x1d25c: { next=0x1d260;
if(memcmp(g_rom+pc,"\x60\x00\x47\x46",4))return 0;
next=(1)?0x219a4u:next;
slot=175;break;}
case 0x1d260: { next=0x1d26a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfb\x14\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fb14u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=176;break;}
case 0x1d26a: { next=0x1d26e;
if(memcmp(g_rom+pc,"\x60\x00\x47\x38",4))return 0;
next=(1)?0x219a4u:next;
slot=177;break;}
case 0x1d2c2: { next=0x1d2cc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfc\xb8\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fcb8u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=178;break;}
case 0x1d2cc: { next=0x1d2d0;
if(memcmp(g_rom+pc,"\x60\x00\x46\xd6",4))return 0;
next=(1)?0x219a4u:next;
slot=179;break;}
case 0x1d2d0: { next=0x1d2da;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfd\x0c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fd0cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=180;break;}
case 0x1d2da: { next=0x1d2de;
if(memcmp(g_rom+pc,"\x60\x00\x46\xc8",4))return 0;
next=(1)?0x219a4u:next;
slot=181;break;}
case 0x1d340: { next=0x1d34a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x14\xb8\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x214b8u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=182;break;}
case 0x1d34a: { next=0x1d34e;
if(memcmp(g_rom+pc,"\x60\x00\x46\x58",4))return 0;
next=(1)?0x219a4u:next;
slot=183;break;}
case 0x1d34e: { next=0x1d358;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x14\xe4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x214e4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=184;break;}
case 0x1d358: { next=0x1d35c;
if(memcmp(g_rom+pc,"\x60\x00\x46\x4a",4))return 0;
next=(1)?0x219a4u:next;
slot=185;break;}
case 0x1d36a: { next=0x1d374;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x15\x3c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2153cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=186;break;}
case 0x1d374: { next=0x1d378;
if(memcmp(g_rom+pc,"\x60\x00\x46\x2e",4))return 0;
next=(1)?0x219a4u:next;
slot=187;break;}
case 0x1d3a2: { next=0x1d3ac;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x16\x10\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21610u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=188;break;}
case 0x1d3ac: { next=0x1d3b0;
if(memcmp(g_rom+pc,"\x60\x00\x45\xf6",4))return 0;
next=(1)?0x219a4u:next;
slot=189;break;}
case 0x1d400: { next=0x1d40a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc6\x80\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c680u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=190;break;}
case 0x1d40a: { next=0x1d40e;
if(memcmp(g_rom+pc,"\x60\x00\x45\x98",4))return 0;
next=(1)?0x219a4u:next;
slot=191;break;}
case 0x1d41c: { next=0x1d426;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x16\xae\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x216aeu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=192;break;}
case 0x1d426: { next=0x1d42a;
if(memcmp(g_rom+pc,"\x60\x00\x45\x7c",4))return 0;
next=(1)?0x219a4u:next;
slot=193;break;}
case 0x1d42a: { next=0x1d434;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc7\xf0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c7f0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=194;break;}
case 0x1d434: { next=0x1d438;
if(memcmp(g_rom+pc,"\x60\x00\x45\x6e",4))return 0;
next=(1)?0x219a4u:next;
slot=195;break;}
case 0x1d438: { next=0x1d43c;
if(memcmp(g_rom+pc,"\x61\x00\x02\xb4",4))return 0;
uint32_t target=0x1d6eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d43cu);
next=target;
slot=196;break;}
case 0x1d43c: { next=0x1d440;
if(memcmp(g_rom+pc,"\x65\x00\x00\x94",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d4d2u:next;
slot=197;break;}
case 0x1d440: { next=0x1d44a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc6\x2c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c62cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=198;break;}
case 0x1d44a: { next=0x1d44e;
if(memcmp(g_rom+pc,"\x60\x00\x45\x58",4))return 0;
next=(1)?0x219a4u:next;
slot=199;break;}
case 0x1d4e0: { next=0x1d4ea;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x17\x52\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21752u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=200;break;}
case 0x1d4ea: { next=0x1d4ee;
if(memcmp(g_rom+pc,"\x60\x00\x44\xb8",4))return 0;
next=(1)?0x219a4u:next;
slot=201;break;}
case 0x1d50a: { next=0x1d514;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x18\x52\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21852u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=202;break;}
case 0x1d514: { next=0x1d518;
if(memcmp(g_rom+pc,"\x60\x00\x44\x8e",4))return 0;
next=(1)?0x219a4u:next;
slot=203;break;}
case 0x1d518: { next=0x1d522;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x17\xd2\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x217d2u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=204;break;}
case 0x1d522: { next=0x1d526;
if(memcmp(g_rom+pc,"\x60\x00\x44\x80",4))return 0;
next=(1)?0x219a4u:next;
slot=205;break;}
case 0x1d546: { next=0x1d550;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xff\x7c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1ff7cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=206;break;}
case 0x1d550: { next=0x1d554;
if(memcmp(g_rom+pc,"\x60\x00\x44\x52",4))return 0;
next=(1)?0x219a4u:next;
slot=207;break;}
case 0x1d554: { next=0x1d55e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x01\x22\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20122u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=208;break;}
case 0x1d55e: { next=0x1d562;
if(memcmp(g_rom+pc,"\x60\x00\x44\x44",4))return 0;
next=(1)?0x219a4u:next;
slot=209;break;}
case 0x1d562: { next=0x1d56c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x01\x4e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2014eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=210;break;}
case 0x1d56c: { next=0x1d570;
if(memcmp(g_rom+pc,"\x60\x00\x44\x36",4))return 0;
next=(1)?0x219a4u:next;
slot=211;break;}
case 0x1d57e: { next=0x1d588;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x04\x28\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20428u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=212;break;}
case 0x1d588: { next=0x1d58c;
if(memcmp(g_rom+pc,"\x60\x00\x44\x1a",4))return 0;
next=(1)?0x219a4u:next;
slot=213;break;}
case 0x1d632: { next=0x1d63c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0e\x16\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20e16u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=214;break;}
case 0x1d63c: { next=0x1d640;
if(memcmp(g_rom+pc,"\x60\x00\x43\x66",4))return 0;
next=(1)?0x219a4u:next;
slot=215;break;}
case 0x1d640: { next=0x1d64a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0e\x42\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20e42u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=216;break;}
case 0x1d64a: { next=0x1d64e;
if(memcmp(g_rom+pc,"\x60\x00\x43\x58",4))return 0;
next=(1)?0x219a4u:next;
slot=217;break;}
case 0x1d65c: { next=0x1d666;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0e\xc2\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20ec2u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=218;break;}
case 0x1d666: { next=0x1d66a;
if(memcmp(g_rom+pc,"\x60\x00\x43\x3c",4))return 0;
next=(1)?0x219a4u:next;
slot=219;break;}
case 0x1d77c: { next=0x1d786;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x07\x80\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20780u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=220;break;}
case 0x1d786: { next=0x1d78a;
if(memcmp(g_rom+pc,"\x60\x00\x42\x1c",4))return 0;
next=(1)?0x219a4u:next;
slot=221;break;}
case 0x1d7a6: { next=0x1d7a8;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=222;break;}
case 0x1d7a8: { next=0x1d7ae;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x12",6))return 0;
uint32_t value=0x1f412u & 0xffffffffu;
g_cpu.A[3]=value;
slot=223;break;}
case 0x1d7ae: { next=0x1d7b2;
if(memcmp(g_rom+pc,"\x61\x00\x17\x4e",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d7b2u);
next=target;
slot=224;break;}
case 0x1d7b2: { next=0x1d7b6;
if(memcmp(g_rom+pc,"\x64\x00\x17\x20",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=225;break;}
case 0x1d81a: { next=0x1d824;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x13\x8c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2138cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=226;break;}
case 0x1d824: { next=0x1d828;
if(memcmp(g_rom+pc,"\x60\x00\x41\x7e",4))return 0;
next=(1)?0x219a4u:next;
slot=227;break;}
case 0x1d836: { next=0x1d840;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x14\x60\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21460u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=228;break;}
case 0x1d840: { next=0x1d844;
if(memcmp(g_rom+pc,"\x60\x00\x41\x62",4))return 0;
next=(1)?0x219a4u:next;
slot=229;break;}
case 0x1d852: { next=0x1d85c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x14\x8c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2148cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=230;break;}
case 0x1d85c: { next=0x1d860;
if(memcmp(g_rom+pc,"\x60\x00\x41\x46",4))return 0;
next=(1)?0x219a4u:next;
slot=231;break;}
case 0x1d860: { next=0x1d866;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x50\x70",6))return 0;
uint32_t value=0x5070u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=232;break;}
case 0x1d866: { next=0x1d86c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf5\x30",6))return 0;
uint32_t value=0x1f530u & 0xffffffffu;
g_cpu.A[3]=value;
slot=233;break;}
case 0x1d86c: { next=0x1d870;
if(memcmp(g_rom+pc,"\x61\x00\x16\x90",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d870u);
next=target;
slot=234;break;}
case 0x1d870: { next=0x1d874;
if(memcmp(g_rom+pc,"\x64\x00\x16\x62",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=235;break;}
case 0x1d974: { next=0x1d97e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xda\xde\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1dadeu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=236;break;}
case 0x1d97e: { next=0x1d982;
if(memcmp(g_rom+pc,"\x60\x00\x40\x24",4))return 0;
next=(1)?0x219a4u:next;
slot=237;break;}
case 0x1ddaa: { next=0x1ddb4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0f\x42\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20f42u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=238;break;}
case 0x1ddb4: { next=0x1ddb8;
if(memcmp(g_rom+pc,"\x60\x00\x3b\xee",4))return 0;
next=(1)?0x219a4u:next;
slot=239;break;}
case 0x1debe: { next=0x1dec0;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=240;break;}
case 0x1dec0: { next=0x1deca;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x1a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e61au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=241;break;}
case 0x1deca: { next=0x1dece;
if(memcmp(g_rom+pc,"\x4e\xba\x06\x96",4))return 0;
uint32_t target=0x1e562u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1deceu);
next=target;
slot=242;break;}
case 0x1ded4: { next=0x1ded8;
if(memcmp(g_rom+pc,"\x60\x00\x0f\xfe",4))return 0;
next=(1)?0x1eed4u:next;
slot=243;break;}
case 0x1df56: { next=0x1df60;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x04\xd4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x204d4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=244;break;}
case 0x1df60: { next=0x1df64;
if(memcmp(g_rom+pc,"\x60\x00\x3a\x42",4))return 0;
next=(1)?0x219a4u:next;
slot=245;break;}
case 0x1df64: { next=0x1df66;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=246;break;}
case 0x1df66: { next=0x1df70;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x3e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e63eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=247;break;}
case 0x1df70: { next=0x1df74;
if(memcmp(g_rom+pc,"\x4e\xba\x05\xf0",4))return 0;
uint32_t target=0x1e562u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1df74u);
next=target;
slot=248;break;}
case 0x1df7a: { next=0x1df7e;
if(memcmp(g_rom+pc,"\x60\x00\x0f\x58",4))return 0;
next=(1)?0x1eed4u:next;
slot=249;break;}
case 0x1dfce: { next=0x1dfd8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0c\xc2\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20cc2u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=250;break;}
case 0x1dfd8: { next=0x1dfdc;
if(memcmp(g_rom+pc,"\x60\x00\x39\xca",4))return 0;
next=(1)?0x219a4u:next;
slot=251;break;}
case 0x1e006: { next=0x1e008;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=252;break;}
case 0x1e008: { next=0x1e00e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x94",6))return 0;
uint32_t value=0x1f494u & 0xffffffffu;
g_cpu.A[3]=value;
slot=253;break;}
case 0x1e00e: { next=0x1e012;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xee",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e012u);
next=target;
slot=254;break;}
case 0x1e012: { next=0x1e016;
if(memcmp(g_rom+pc,"\x64\x00\x0e\xc0",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=255;break;}
case 0x1e07c: { next=0x1e080;
if(memcmp(g_rom+pc,"\x61\x00\x00\xde",4))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e080u);
next=target;
slot=256;break;}
case 0x1e080: { next=0x1e08a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x09\x92\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20992u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=257;break;}
case 0x1e08a: { next=0x1e08e;
if(memcmp(g_rom+pc,"\x60\x00\x39\x18",4))return 0;
next=(1)?0x219a4u:next;
slot=258;break;}
case 0x1e0a0: { next=0x1e0aa;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0a\x12\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20a12u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=259;break;}
case 0x1e0aa: { next=0x1e0ae;
if(memcmp(g_rom+pc,"\x60\x00\x38\xf8",4))return 0;
next=(1)?0x219a4u:next;
slot=260;break;}
case 0x1e0ae: { next=0x1e0b8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0a\x66\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20a66u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=261;break;}
case 0x1e0b8: { next=0x1e0bc;
if(memcmp(g_rom+pc,"\x60\x00\x38\xea",4))return 0;
next=(1)?0x219a4u:next;
slot=262;break;}
case 0x1e140: { next=0x1e142;
if(memcmp(g_rom+pc,"\x61\x1a",2))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e142u);
next=target;
slot=263;break;}
case 0x1e142: { next=0x1e146;
if(memcmp(g_rom+pc,"\x60\x00\x0d\x90",4))return 0;
next=(1)?0x1eed4u:next;
slot=264;break;}
case 0x1e1e6: { next=0x1e1f0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x10\x6a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2106au & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=265;break;}
case 0x1e1f0: { next=0x1e1f4;
if(memcmp(g_rom+pc,"\x60\x00\x37\xb2",4))return 0;
next=(1)?0x219a4u:next;
slot=266;break;}
case 0x1e21e: { next=0x1e228;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x05\x80\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20580u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=267;break;}
case 0x1e228: { next=0x1e22c;
if(memcmp(g_rom+pc,"\x60\x00\x37\x7a",4))return 0;
next=(1)?0x219a4u:next;
slot=268;break;}
case 0x1e22c: { next=0x1e236;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x07\x00\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20700u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=269;break;}
case 0x1e236: { next=0x1e23a;
if(memcmp(g_rom+pc,"\x60\x00\x37\x6c",4))return 0;
next=(1)?0x219a4u:next;
slot=270;break;}
case 0x1e256: { next=0x1e260;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x07\x2c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2072cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=271;break;}
case 0x1e260: { next=0x1e264;
if(memcmp(g_rom+pc,"\x60\x00\x37\x42",4))return 0;
next=(1)?0x219a4u:next;
slot=272;break;}
case 0x1e4c2: { next=0x1e4cc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x05\xac\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x205acu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=273;break;}
case 0x1e4cc: { next=0x1e4d0;
if(memcmp(g_rom+pc,"\x60\x00\x34\xd6",4))return 0;
next=(1)?0x219a4u:next;
slot=274;break;}
case 0x1e4d0: { next=0x1e4da;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x06\x00\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20600u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=275;break;}
case 0x1e4da: { next=0x1e4de;
if(memcmp(g_rom+pc,"\x60\x00\x34\xc8",4))return 0;
next=(1)?0x219a4u:next;
slot=276;break;}
case 0x1e4de: { next=0x1e4e0;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=277;break;}
case 0x1e4e0: { next=0x1e4e6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\xaa",6))return 0;
uint32_t value=0x1f3aau & 0xffffffffu;
g_cpu.A[3]=value;
slot=278;break;}
case 0x1e4e6: { next=0x1e4ea;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x16",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e4eau);
next=target;
slot=279;break;}
case 0x1e4ea: { next=0x1e4ee;
if(memcmp(g_rom+pc,"\x64\x00\x09\xe8",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=280;break;}
case 0x1e51a: { next=0x1e51c;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=281;break;}
case 0x1e51c: { next=0x1e522;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x76",6))return 0;
uint32_t value=0x1f376u & 0xffffffffu;
g_cpu.A[3]=value;
slot=282;break;}
case 0x1e522: { next=0x1e526;
if(memcmp(g_rom+pc,"\x61\x00\x09\xda",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e526u);
next=target;
slot=283;break;}
case 0x1e526: { next=0x1e52a;
if(memcmp(g_rom+pc,"\x64\x00\x09\xac",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=284;break;}
case 0x1e5ea: { next=0x1e5ec;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=285;break;}
case 0x1e5ec: { next=0x1e5ee;
if(memcmp(g_rom+pc,"\x60\x4a",2))return 0;
next=(1)?0x1e638u:next;
slot=286;break;}
case 0x1e5f2: { next=0x1e5f4;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=287;break;}
case 0x1e5f4: { next=0x1e5f6;
if(memcmp(g_rom+pc,"\x60\x42",2))return 0;
next=(1)?0x1e638u:next;
slot=288;break;}
case 0x1e602: { next=0x1e604;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=289;break;}
case 0x1e604: { next=0x1e608;
if(memcmp(g_rom+pc,"\x60\x00\x00\x32",4))return 0;
next=(1)?0x1e638u:next;
slot=290;break;}
case 0x1e622: { next=0x1e624;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=291;break;}
case 0x1e624: { next=0x1e626;
if(memcmp(g_rom+pc,"\x60\x12",2))return 0;
next=(1)?0x1e638u:next;
slot=292;break;}
case 0x1e650: { next=0x1e652;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=293;break;}
case 0x1e652: { next=0x1e656;
if(memcmp(g_rom+pc,"\x60\x00\x00\x96",4))return 0;
next=(1)?0x1e6eau:next;
slot=294;break;}
case 0x1e694: { next=0x1e696;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=295;break;}
case 0x1e696: { next=0x1e698;
if(memcmp(g_rom+pc,"\x60\x52",2))return 0;
next=(1)?0x1e6eau:next;
slot=296;break;}
case 0x1e6a0: { next=0x1e6a2;
if(memcmp(g_rom+pc,"\x70\x11",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x11;
render_nz(g_cpu.D[0],4);
slot=297;break;}
case 0x1e6a2: { next=0x1e6a4;
if(memcmp(g_rom+pc,"\x60\x46",2))return 0;
next=(1)?0x1e6eau:next;
slot=298;break;}
case 0x1e6ea: { next=0x1e6f0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xda\xea",6))return 0;
next=0x2daeau;
slot=299;break;}
case 0x1e6f6: { next=0x1e6f8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=300;break;}
case 0x1e6f8: { next=0x1e6fc;
if(memcmp(g_rom+pc,"\x60\x00\x00\xf6",4))return 0;
next=(1)?0x1e7f0u:next;
slot=301;break;}
case 0x1e738: { next=0x1e73a;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=302;break;}
case 0x1e73a: { next=0x1e73e;
if(memcmp(g_rom+pc,"\x60\x00\x00\xb4",4))return 0;
next=(1)?0x1e7f0u:next;
slot=303;break;}
case 0x1e756: { next=0x1e758;
if(memcmp(g_rom+pc,"\x70\x11",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x11;
render_nz(g_cpu.D[0],4);
slot=304;break;}
case 0x1e758: { next=0x1e75c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x96",4))return 0;
next=(1)?0x1e7f0u:next;
slot=305;break;}
case 0x1e762: { next=0x1e764;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=306;break;}
case 0x1e764: { next=0x1e768;
if(memcmp(g_rom+pc,"\x60\x00\x00\x8a",4))return 0;
next=(1)?0x1e7f0u:next;
slot=307;break;}
case 0x1e7d0: { next=0x1e7d2;
if(memcmp(g_rom+pc,"\x70\x2a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2a;
render_nz(g_cpu.D[0],4);
slot=308;break;}
case 0x1e7d2: { next=0x1e7d6;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x1e7f0u:next;
slot=309;break;}
case 0x1e7e8: { next=0x1e7ea;
if(memcmp(g_rom+pc,"\x70\x2e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2e;
render_nz(g_cpu.D[0],4);
slot=310;break;}
case 0x1e7ea: { next=0x1e7ee;
if(memcmp(g_rom+pc,"\x60\x00\x00\x04",4))return 0;
next=(1)?0x1e7f0u:next;
slot=311;break;}
case 0x1e7f0: { next=0x1e7f6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x9b\x10",6))return 0;
next=0x29b10u;
slot=312;break;}
case 0x1e956: { next=0x1e95c;
if(memcmp(g_rom+pc,"\x3b\x7c\x01\x0b\x00\x3e",6))return 0;
uint32_t value=0x10bu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=313;break;}
case 0x1e95c: { next=0x1e962;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e962u);
next=target;
slot=314;break;}
case 0x1e962: { next=0x1e964;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=315;break;}
case 0x1e964: { next=0x1e96a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e96au);
next=target;
slot=316;break;}
case 0x1e96a: { next=0x1e970;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e970u);
next=target;
slot=317;break;}
case 0x1e970: { next=0x1e972;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=318;break;}
case 0x1e972: { next=0x1e976;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=319;break;}
case 0x1e976: { next=0x1e978;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=320;break;}
case 0x1e978: { next=0x1e97a;
if(memcmp(g_rom+pc,"\x74\x03",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[2],4);
slot=321;break;}
case 0x1e97a: { next=0x1e97e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x17",4))return 0;
uint32_t value=0x17u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=322;break;}
case 0x1e97e: { next=0x1e984;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=323;break;}
case 0x1e984: { next=0x1e986;
if(memcmp(g_rom+pc,"\x78\x04",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[4],4);
slot=324;break;}
case 0x1e986: { next=0x1e98a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1e996u;
slot=325;break;}
case 0x1e98a: { next=0x1e98c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=326;break;}
case 0x1e98c: { next=0x1e990;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=327;break;}
case 0x1e990: { next=0x1e996;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xec\x3a",6))return 0;
next=0x1ec3au;
slot=328;break;}
case 0x1e996: { next=0x1e998;
if(memcmp(g_rom+pc,"\x64\x3e",2))return 0;
next=((g_cpu.SR&1)==0)?0x1e9d6u:next;
slot=329;break;}
case 0x1e9d6: { next=0x1e9dc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=330;break;}
case 0x2000e: { next=0x20014;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x10",6))return 0;
uint32_t value=0xfff610u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=331;break;}
case 0x20014: { next=0x2001a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2001au);
next=target;
slot=332;break;}
case 0x2001a: { next=0x2001e;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=333;break;}
case 0x2001e: { next=0x20022;
if(memcmp(g_rom+pc,"\x65\x00\x1e\x94",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=334;break;}
case 0x20022: { next=0x20026;
if(memcmp(g_rom+pc,"\x60\x00\x1e\x8a",4))return 0;
next=(1)?0x21eaeu:next;
slot=335;break;}
case 0x20084: { next=0x2008a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x08",6))return 0;
uint32_t value=0xfff608u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=336;break;}
case 0x2008a: { next=0x20090;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20090u);
next=target;
slot=337;break;}
case 0x20090: { next=0x20094;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=338;break;}
case 0x20094: { next=0x20098;
if(memcmp(g_rom+pc,"\x65\x00\x1e\x1e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=339;break;}
case 0x20098: { next=0x2009c;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=340;break;}
case 0x2009c: { next=0x200a0;
if(memcmp(g_rom+pc,"\x30\x36\x08\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=341;break;}
case 0x200a0: { next=0x200a4;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x1b",4))return 0;
uint32_t b=0x1bu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=342;break;}
case 0x200a4: { next=0x200a8;
if(memcmp(g_rom+pc,"\x67\x00\x1e\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=343;break;}
case 0x200a8: { next=0x200ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x200aeu);
next=target;
slot=344;break;}
case 0x200ae: { next=0x200b2;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x04",4))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=345;break;}
case 0x200b2: { next=0x200b6;
if(memcmp(g_rom+pc,"\x6a\x00\x1e\x00",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=346;break;}
case 0x200b6: { next=0x200bc;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=347;break;}
case 0x200bc: { next=0x200c0;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x200d0u:next;
slot=348;break;}
case 0x200d0: { next=0x200d8;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=349;break;}
case 0x200d8: { next=0x200dc;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x200e6u:next;
slot=350;break;}
case 0x200dc: { next=0x200e2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x40",6))return 0;
uint32_t value=0x4040u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=351;break;}
case 0x200e2: { next=0x200e6;
if(memcmp(g_rom+pc,"\x60\x00\xe4\xb8",4))return 0;
next=(1)?0x1e59cu:next;
slot=352;break;}
case 0x20b82: { next=0x20b86;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xe8",4))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b86u);
next=target;
slot=353;break;}
case 0x20b86: { next=0x20b8a;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=354;break;}
case 0x20b8a: { next=0x20b8e;
if(memcmp(g_rom+pc,"\x6a\x00\x13\x28",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=355;break;}
case 0x20b8e: { next=0x20b94;
if(memcmp(g_rom+pc,"\x20\x3c\x02\x04\x02\x05",6))return 0;
uint32_t value=0x2040205u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=356;break;}
case 0x20b94: { next=0x20b9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b9au);
next=target;
slot=357;break;}
case 0x20b9a: { next=0x20b9c;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=358;break;}
case 0x20b9c: { next=0x20b9e;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=359;break;}
case 0x20b9e: { next=0x20ba4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20ba4u);
next=target;
slot=360;break;}
case 0x20ba4: { next=0x20ba8;
if(memcmp(g_rom+pc,"\x66\x00\x13\x0e",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=361;break;}
case 0x20ba8: { next=0x20bae;
if(memcmp(g_rom+pc,"\x20\x3c\x07\x07\x08\x07",6))return 0;
uint32_t value=0x7070807u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=362;break;}
case 0x20bae: { next=0x20bb4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20bb4u);
next=target;
slot=363;break;}
case 0x20bb4: { next=0x20bb6;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=364;break;}
case 0x20bb6: { next=0x20bb8;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=365;break;}
case 0x20bb8: { next=0x20bbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20bbeu);
next=target;
slot=366;break;}
case 0x20bbe: { next=0x20bc2;
if(memcmp(g_rom+pc,"\x66\x00\x12\xf4",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=367;break;}
case 0x20bc2: { next=0x20bc6;
if(memcmp(g_rom+pc,"\x60\x00\x12\xea",4))return 0;
next=(1)?0x21eaeu:next;
slot=368;break;}
case 0x21a6c: { next=0x21a70;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=369;break;}
case 0x21a70: { next=0x21a74;
if(memcmp(g_rom+pc,"\x10\x36\x08\x72",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (114)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=370;break;}
case 0x21a74: { next=0x21a76;
if(memcmp(g_rom+pc,"\x48\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)((uint32_t)(int32_t)(int8_t)value);
render_nz(g_cpu.D[0],2);
slot=371;break;}
case 0x21a76: { next=0x21a78;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=372;break;}
case 0x21a78: { next=0x21a7a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=373;break;}
case 0x21e18: { next=0x21e1e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x10",6))return 0;
uint32_t value=0xfff610u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=374;break;}
case 0x21e1e: { next=0x21e24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21e24u);
next=target;
slot=375;break;}
case 0x21e24: { next=0x21e28;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x38",4))return 0;
uint32_t b=0x38u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=376;break;}
case 0x21e28: { next=0x21e2c;
if(memcmp(g_rom+pc,"\x65\x00\x00\x8a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=377;break;}
case 0x21e2c: { next=0x21e30;
if(memcmp(g_rom+pc,"\x60\x00\x00\x80",4))return 0;
next=(1)?0x21eaeu:next;
slot=378;break;}
case 0x21e9a: { next=0x21ea0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x5c",6))return 0;
uint32_t value=0xfff55cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=379;break;}
case 0x21ea0: { next=0x21ea6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21ea6u);
next=target;
slot=380;break;}
case 0x21ea6: { next=0x21eac;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=381;break;}
case 0x21eac: { next=0x21eae;
if(memcmp(g_rom+pc,"\x65\x06",2))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=382;break;}
case 0x235f4: { next=0x235f6;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=383;break;}
case 0x235f6: { next=0x235f8;
if(memcmp(g_rom+pc,"\xe5\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=384;break;}
case 0x235f8: { next=0x235fa;
if(memcmp(g_rom+pc,"\x24\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[2]=value;
slot=385;break;}
case 0x235fa: { next=0x23600;
if(memcmp(g_rom+pc,"\xd5\xfc\x00\x02\x36\x04",6))return 0;
uint32_t value=0x23604u & 0xffffffffu;
g_cpu.A[2]+=value;
slot=386;break;}
case 0x23600: { next=0x23602;
if(memcmp(g_rom+pc,"\x24\x52",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]=value;
slot=387;break;}
case 0x23602: { next=0x23604;
if(memcmp(g_rom+pc,"\x4e\xd2",2))return 0;
next=(uint32_t)(g_cpu.A[2] + (0));
slot=388;break;}
case 0x238a8: { next=0x238ae;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x25\x00\x6c",6))return 0;
uint32_t value=0x625u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=389;break;}
case 0x238ae: { next=0x238b0;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=390;break;}
case 0x238b0: { next=0x238b2;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=391;break;}
case 0x238b2: { next=0x238b8;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=392;break;}
case 0x238b8: { next=0x238be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x238beu);
next=target;
slot=393;break;}
case 0x238be: { next=0x238c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x6e\x32",6))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x238c4u);
next=target;
slot=394;break;}
case 0x238c4: { next=0x238ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x238cau);
next=target;
slot=395;break;}
case 0x238ca: { next=0x238d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x238d0u);
next=target;
slot=396;break;}
case 0x238d0: { next=0x238d4;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=397;break;}
case 0x238d4: { next=0x238d6;
if(memcmp(g_rom+pc,"\x70\x38",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x38;
render_nz(g_cpu.D[0],4);
slot=398;break;}
case 0x238d6: { next=0x238dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x238dcu);
next=target;
slot=399;break;}
case 0x238dc: { next=0x238de;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=400;break;}
case 0x238de: { next=0x238e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x238e4u);
next=target;
slot=401;break;}
case 0x238e4: { next=0x238e6;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=402;break;}
case 0x238e6: { next=0x238ec;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf3\xc0\x00",6))return 0;
uint32_t value=0xfff3c000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=403;break;}
case 0x238ec: { next=0x238f2;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x50\x00",6))return 0;
uint32_t value=0x5000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=404;break;}
case 0x238f2: { next=0x238f4;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=405;break;}
case 0x238f4: { next=0x238f6;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=406;break;}
case 0x238f6: { next=0x238fa;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x46",4))return 0;
uint32_t value=0x46u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=407;break;}
case 0x238fa: { next=0x238fe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2390au;
slot=408;break;}
case 0x238fe: { next=0x23900;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=409;break;}
case 0x23900: { next=0x23904;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=410;break;}
case 0x23904: { next=0x2390a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=411;break;}
case 0x2390a: { next=0x23910;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23910u);
next=target;
slot=412;break;}
case 0x23910: { next=0x23916;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=413;break;}
case 0x23916: { next=0x2391c;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x28\x00\x6c",6))return 0;
uint32_t value=0x28u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=414;break;}
case 0x2391c: { next=0x23920;
if(memcmp(g_rom+pc,"\x61\x00\x2c\x8a",4))return 0;
uint32_t target=0x265a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23920u);
next=target;
slot=415;break;}
case 0x23920: { next=0x23926;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc2",6))return 0;
uint32_t target=0x293c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23926u);
next=target;
slot=416;break;}
case 0x23926: { next=0x2392c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2392cu);
next=target;
slot=417;break;}
case 0x2392c: { next=0x23930;
if(memcmp(g_rom+pc,"\x65\x00\x00\xb6",4))return 0;
next=((g_cpu.SR&1)!=0)?0x239e4u:next;
slot=418;break;}
case 0x23930: { next=0x23934;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=419;break;}
case 0x23934: { next=0x2393a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x3a",6))return 0;
uint32_t target=0x2923au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2393au);
next=target;
slot=420;break;}
case 0x2393a: { next=0x2393c;
if(memcmp(g_rom+pc,"\x4a\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
render_nz(value,2);
slot=421;break;}
case 0x2393c: { next=0x23940;
if(memcmp(g_rom+pc,"\x67\x00\x00\x3c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2397au:next;
slot=422;break;}
case 0x23940: { next=0x23944;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=423;break;}
case 0x23944: { next=0x23948;
if(memcmp(g_rom+pc,"\x6e\x00\x00\x0c",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x23952u:next;
slot=424;break;}
case 0x23952: { next=0x23958;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23958u);
next=target;
slot=425;break;}
case 0x23958: { next=0x2395e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\x9f\x3c",6))return 0;
uint32_t value=0xff9f3cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=426;break;}
case 0x2395e: { next=0x23964;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23964u);
next=target;
slot=427;break;}
case 0x23964: { next=0x2396a;
if(memcmp(g_rom+pc,"\x3d\xbc\x00\x01\x08\x00",6))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=428;break;}
case 0x2396a: { next=0x23970;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x30\x00\x3e",6))return 0;
uint32_t value=0x630u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=429;break;}
case 0x23970: { next=0x23972;
if(memcmp(g_rom+pc,"\x24\x4d",2))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
g_cpu.A[2]=value;
slot=430;break;}
case 0x23972: { next=0x23974;
if(memcmp(g_rom+pc,"\x70\x37",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x37;
render_nz(g_cpu.D[0],4);
slot=431;break;}
case 0x23974: { next=0x2397a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2397au);
next=target;
slot=432;break;}
case 0x2397a: { next=0x23980;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23980u);
next=target;
slot=433;break;}
case 0x23980: { next=0x23984;
if(memcmp(g_rom+pc,"\x64\x00\x00\x30",4))return 0;
next=((g_cpu.SR&1)==0)?0x239b2u:next;
slot=434;break;}
case 0x239b2: { next=0x239b8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[3]=value;
slot=435;break;}
case 0x239b8: { next=0x239be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x239beu);
next=target;
slot=436;break;}
case 0x239be: { next=0x239c4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=437;break;}
case 0x239c4: { next=0x239ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x239cau);
next=target;
slot=438;break;}
case 0x239ca: { next=0x239d0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=439;break;}
case 0x239d0: { next=0x239d4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x239e0u;
slot=440;break;}
case 0x239d4: { next=0x239d6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=441;break;}
case 0x239d6: { next=0x239da;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=442;break;}
case 0x239da: { next=0x239e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=443;break;}
case 0x239e0: { next=0x239e4;
if(memcmp(g_rom+pc,"\x60\x00\x34\x4a",4))return 0;
next=(1)?0x26e2cu:next;
slot=444;break;}
case 0x24318: { next=0x24320;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=445;break;}
case 0x24320: { next=0x24322;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=446;break;}
case 0x24322: { next=0x24324;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=447;break;}
case 0x24324: { next=0x2432a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=448;break;}
case 0x2432a: { next=0x2432e;
if(memcmp(g_rom+pc,"\x61\x00\x1c\x3c",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2432eu);
next=target;
slot=449;break;}
case 0x2432e: { next=0x24332;
if(memcmp(g_rom+pc,"\x60\x00\x28\x44",4))return 0;
next=(1)?0x26b74u:next;
slot=450;break;}
case 0x24332: { next=0x24338;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=451;break;}
case 0x24338: { next=0x2433e;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=452;break;}
case 0x2433e: { next=0x24344;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=453;break;}
case 0x24344: { next=0x24346;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=454;break;}
case 0x24346: { next=0x2434a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24356u;
slot=455;break;}
case 0x2434a: { next=0x2434c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=456;break;}
case 0x2434c: { next=0x24350;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=457;break;}
case 0x24350: { next=0x24356;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=458;break;}
case 0x24356: { next=0x2435c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[2]=value;
slot=459;break;}
case 0x2435c: { next=0x24360;
if(memcmp(g_rom+pc,"\x10\x2d\x00\x72",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[5] + (114)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=460;break;}
case 0x24360: { next=0x24364;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=461;break;}
case 0x24364: { next=0x24368;
if(memcmp(g_rom+pc,"\x63\x00\x00\x08",4))return 0;
next=((g_cpu.SR&5)!=0)?0x2436eu:next;
slot=462;break;}
case 0x2436e: { next=0x24374;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24374u);
next=target;
slot=463;break;}
case 0x24374: { next=0x24376;
if(memcmp(g_rom+pc,"\x32\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=464;break;}
case 0x24376: { next=0x2437a;
if(memcmp(g_rom+pc,"\xd3\x6d\x00\x6e",4))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[5] + (110)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[5] + (110)),(uint16_t)(value));
slot=465;break;}
case 0x2437a: { next=0x2437e;
if(memcmp(g_rom+pc,"\x60\x00\x28\x8c",4))return 0;
next=(1)?0x26c08u:next;
slot=466;break;}
case 0x2449a: { next=0x2449c;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=467;break;}
case 0x2449c: { next=0x2449e;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=468;break;}
case 0x2449e: { next=0x244a4;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=469;break;}
case 0x244a4: { next=0x244a8;
if(memcmp(g_rom+pc,"\x61\x00\x1a\xc2",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x244a8u);
next=target;
slot=470;break;}
case 0x244a8: { next=0x244ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x244aeu);
next=target;
slot=471;break;}
case 0x244ae: { next=0x244b0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=472;break;}
case 0x244b0: { next=0x244b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x244b6u);
next=target;
slot=473;break;}
case 0x244b6: { next=0x244bc;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x05\x00\x05",6))return 0;
uint32_t value=0x50005u & 0xffffffffu;
g_cpu.A[3]=value;
slot=474;break;}
case 0x244bc: { next=0x244c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x244c2u);
next=target;
slot=475;break;}
case 0x244c2: { next=0x244c8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=476;break;}
case 0x244c8: { next=0x244ce;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=477;break;}
case 0x244ce: { next=0x244d4;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=478;break;}
case 0x244d4: { next=0x244d6;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=479;break;}
case 0x244d6: { next=0x244dc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=480;break;}
case 0x244dc: { next=0x244e0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x244ecu;
slot=481;break;}
case 0x244e0: { next=0x244e2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=482;break;}
case 0x244e2: { next=0x244e6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=483;break;}
case 0x244e6: { next=0x244ec;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=484;break;}
case 0x244ec: { next=0x244f0;
if(memcmp(g_rom+pc,"\x60\x00\x27\x1a",4))return 0;
next=(1)?0x26c08u:next;
slot=485;break;}
case 0x24764: { next=0x24766;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=486;break;}
case 0x24766: { next=0x2476c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=487;break;}
case 0x2476c: { next=0x2476e;
if(memcmp(g_rom+pc,"\x7c\x02",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[6],4);
slot=488;break;}
case 0x2476e: { next=0x24772;
if(memcmp(g_rom+pc,"\x61\x00\x17\xf8",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24772u);
next=target;
slot=489;break;}
case 0x24772: { next=0x24774;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=490;break;}
case 0x24774: { next=0x2477a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2477au);
next=target;
slot=491;break;}
case 0x2477a: { next=0x24780;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24780u);
next=target;
slot=492;break;}
case 0x24780: { next=0x24786;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=493;break;}
case 0x24786: { next=0x2478c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2478cu);
next=target;
slot=494;break;}
case 0x2478c: { next=0x24792;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=495;break;}
case 0x24792: { next=0x24798;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=496;break;}
case 0x24798: { next=0x2479e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=497;break;}
case 0x2479e: { next=0x247a0;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=498;break;}
case 0x247a0: { next=0x247a6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=499;break;}
case 0x247a6: { next=0x247aa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x247b6u;
slot=500;break;}
case 0x247aa: { next=0x247ac;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=501;break;}
case 0x247ac: { next=0x247b0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=502;break;}
case 0x247b0: { next=0x247b6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=503;break;}
case 0x247b6: { next=0x247ba;
if(memcmp(g_rom+pc,"\x60\x00\x24\x24",4))return 0;
next=(1)?0x26bdcu:next;
slot=504;break;}
case 0x24868: { next=0x2486a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=505;break;}
case 0x2486a: { next=0x24870;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24870u);
next=target;
slot=506;break;}
case 0x24870: { next=0x24872;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=507;break;}
case 0x24872: { next=0x24878;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24878u);
next=target;
slot=508;break;}
case 0x24878: { next=0x2487e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2487eu);
next=target;
slot=509;break;}
case 0x2487e: { next=0x24880;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=510;break;}
case 0x24880: { next=0x24886;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=511;break;}
case 0x24886: { next=0x2488c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=512;break;}
case 0x2488c: { next=0x24890;
if(memcmp(g_rom+pc,"\x61\x00\x16\xda",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24890u);
next=target;
slot=513;break;}
case 0x24890: { next=0x24896;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x80\x00",6))return 0;
uint32_t value=0x48000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=514;break;}
case 0x24896: { next=0x2489c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2489cu);
next=target;
slot=515;break;}
case 0x2489c: { next=0x248a2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1c",6))return 0;
uint32_t value=0x1cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=516;break;}
case 0x248a2: { next=0x248a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248a8u);
next=target;
slot=517;break;}
case 0x248a8: { next=0x248ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248aeu);
next=target;
slot=518;break;}
case 0x248ae: { next=0x248b0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=519;break;}
case 0x248b0: { next=0x248b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248b6u);
next=target;
slot=520;break;}
case 0x248b6: { next=0x248bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248bcu);
next=target;
slot=521;break;}
case 0x248bc: { next=0x248be;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=522;break;}
case 0x248be: { next=0x248c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248c4u);
next=target;
slot=523;break;}
case 0x248c4: { next=0x248ca;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[2]=value;
slot=524;break;}
case 0x248ca: { next=0x248cc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=525;break;}
case 0x248cc: { next=0x248d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248d2u);
next=target;
slot=526;break;}
case 0x248d2: { next=0x248d6;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=527;break;}
case 0x248d6: { next=0x248d8;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x248dau:next;
slot=528;break;}
case 0x248d8: { next=0x248da;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=529;break;}
case 0x248da: { next=0x248dc;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=530;break;}
case 0x248dc: { next=0x248de;
if(memcmp(g_rom+pc,"\xec\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<6;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=531;break;}
case 0x248de: { next=0x248e0;
if(memcmp(g_rom+pc,"\x90\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=532;break;}
case 0x248e0: { next=0x248e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248e6u);
next=target;
slot=533;break;}
case 0x248e6: { next=0x248e8;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=534;break;}
case 0x248e8: { next=0x248ea;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=535;break;}
case 0x248ea: { next=0x248ee;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x248cau:next;
slot=536;break;}
case 0x248ee: { next=0x248f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x248f4u);
next=target;
slot=537;break;}
case 0x248f4: { next=0x248fa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1c",6))return 0;
uint32_t value=0x1cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=538;break;}
case 0x248fa: { next=0x24900;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24900u);
next=target;
slot=539;break;}
case 0x24900: { next=0x24902;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=540;break;}
case 0x24902: { next=0x24904;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=541;break;}
case 0x24904: { next=0x24908;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24914u;
slot=542;break;}
case 0x24908: { next=0x2490a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=543;break;}
case 0x2490a: { next=0x2490e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=544;break;}
case 0x2490e: { next=0x24914;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=545;break;}
case 0x24914: { next=0x24918;
if(memcmp(g_rom+pc,"\x60\x00\x25\x16",4))return 0;
next=(1)?0x26e2cu:next;
slot=546;break;}
case 0x24a3c: { next=0x24a3e;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=547;break;}
case 0x24a3e: { next=0x24a44;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=548;break;}
case 0x24a44: { next=0x24a4e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=549;break;}
case 0x24a4e: { next=0x24a52;
if(memcmp(g_rom+pc,"\x61\x00\x15\x18",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a52u);
next=target;
slot=550;break;}
case 0x24a52: { next=0x24a58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x9c",6))return 0;
uint32_t target=0x2809cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a58u);
next=target;
slot=551;break;}
case 0x24a58: { next=0x24a5c;
if(memcmp(g_rom+pc,"\x61\x00\x23\xd8",4))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a5cu);
next=target;
slot=552;break;}
case 0x24a5c: { next=0x24a62;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=553;break;}
case 0x24a62: { next=0x24a68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a68u);
next=target;
slot=554;break;}
case 0x24a68: { next=0x24a6e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x1d",6))return 0;
uint32_t value=0x3001du & 0xffffffffu;
g_cpu.A[1]=value;
slot=555;break;}
case 0x24a6e: { next=0x24a74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x94",6))return 0;
uint32_t target=0x28a94u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a74u);
next=target;
slot=556;break;}
case 0x24a74: { next=0x24a7a;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=557;break;}
case 0x24a7a: { next=0x24a7c;
if(memcmp(g_rom+pc,"\x62\x06",2))return 0;
next=((g_cpu.SR&5)==0)?0x24a82u:next;
slot=558;break;}
case 0x24a82: { next=0x24a86;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24a92u;
slot=559;break;}
case 0x24a86: { next=0x24a88;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=560;break;}
case 0x24a88: { next=0x24a8c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=561;break;}
case 0x24a8c: { next=0x24a92;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=562;break;}
case 0x24a92: { next=0x24a98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a98u);
next=target;
slot=563;break;}
case 0x24a98: { next=0x24a9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a9eu);
next=target;
slot=564;break;}
case 0x24a9e: { next=0x24aa2;
if(memcmp(g_rom+pc,"\x64\x00\x23\xa6",4))return 0;
next=((g_cpu.SR&1)==0)?0x26e46u:next;
slot=565;break;}
case 0x24aa2: { next=0x24aa6;
if(memcmp(g_rom+pc,"\x60\x00\x23\x88",4))return 0;
next=(1)?0x26e2cu:next;
slot=566;break;}
case 0x259f6: { next=0x259fa;
if(memcmp(g_rom+pc,"\x61\x00\x06\x5a",4))return 0;
uint32_t target=0x26052u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x259fau);
next=target;
slot=567;break;}
case 0x259fa: { next=0x259fc;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=568;break;}
case 0x259fc: { next=0x25a02;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x5a\x94",6))return 0;
uint32_t value=0x25a94u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=569;break;}
case 0x25a02: { next=0x25a0c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\x26\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25e26u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=570;break;}
case 0x25a0c: { next=0x25a10;
if(memcmp(g_rom+pc,"\x61\x00\x05\x5a",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a10u);
next=target;
slot=571;break;}
case 0x25a10: { next=0x25a14;
if(memcmp(g_rom+pc,"\x61\x00\x14\x20",4))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a14u);
next=target;
slot=572;break;}
case 0x25a14: { next=0x25a1a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x9c",6))return 0;
uint32_t target=0x2809cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a1au);
next=target;
slot=573;break;}
case 0x25a1a: { next=0x25a20;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc2",6))return 0;
uint32_t target=0x293c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a20u);
next=target;
slot=574;break;}
case 0x25a20: { next=0x25a22;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=575;break;}
case 0x25a22: { next=0x25a28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25a28u);
next=target;
slot=576;break;}
case 0x25a28: { next=0x25a2e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x1c",6))return 0;
uint32_t value=0x3001cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=577;break;}
case 0x25a2e: { next=0x25a32;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25a3eu;
slot=578;break;}
case 0x25a32: { next=0x25a34;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=579;break;}
case 0x25a34: { next=0x25a38;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=580;break;}
case 0x25a38: { next=0x25a3e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=581;break;}
case 0x25a3e: { next=0x25a42;
if(memcmp(g_rom+pc,"\x60\x00\x13\xec",4))return 0;
next=(1)?0x26e2cu:next;
slot=582;break;}
case 0x25e26: { next=0x25e28;
if(memcmp(g_rom+pc,"\x7a\x06",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[5],4);
slot=583;break;}
case 0x25e28: { next=0x25e2a;
if(memcmp(g_rom+pc,"\x7c\x04",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[6],4);
slot=584;break;}
case 0x25e2a: { next=0x25e2c;
if(memcmp(g_rom+pc,"\x60\x04",2))return 0;
next=(1)?0x25e30u:next;
slot=585;break;}
case 0x261e4: { next=0x261ea;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=586;break;}
case 0x261ea: { next=0x261f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x261f0u);
next=target;
slot=587;break;}
case 0x261f0: { next=0x261f6;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=588;break;}
case 0x261f6: { next=0x261f8;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=589;break;}
case 0x261f8: { next=0x261fe;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=590;break;}
case 0x261fe: { next=0x26204;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26204u);
next=target;
slot=591;break;}
case 0x26204: { next=0x26206;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=592;break;}
case 0x26206: { next=0x2620c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2620cu);
next=target;
slot=593;break;}
case 0x2620c: { next=0x26212;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=594;break;}
case 0x26212: { next=0x26216;
if(memcmp(g_rom+pc,"\x60\x00\x03\x6c",4))return 0;
next=(1)?0x26580u:next;
slot=595;break;}
case 0x26220: { next=0x26222;
if(memcmp(g_rom+pc,"\x60\x2e",2))return 0;
next=(1)?0x26250u:next;
slot=596;break;}
case 0x26248: { next=0x2624a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=597;break;}
case 0x2624a: { next=0x26250;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26250u);
next=target;
slot=598;break;}
case 0x26250: { next=0x26252;
if(memcmp(g_rom+pc,"\x7c\x06",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[6],4);
slot=599;break;}
case 0x26252: { next=0x26258;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=600;break;}
case 0x26258: { next=0x2625e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=601;break;}
case 0x2625e: { next=0x26264;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26264u);
next=target;
slot=602;break;}
case 0x26264: { next=0x2626a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=603;break;}
case 0x2626a: { next=0x26270;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26270u);
next=target;
slot=604;break;}
case 0x26270: { next=0x26276;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=605;break;}
case 0x26276: { next=0x2627a;
if(memcmp(g_rom+pc,"\x60\x00\x03\x08",4))return 0;
next=(1)?0x26580u:next;
slot=606;break;}
case 0x26302: { next=0x26308;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=607;break;}
case 0x26308: { next=0x2630e;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfc\x00\x00",6))return 0;
uint32_t value=0xfffc0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=608;break;}
case 0x2630e: { next=0x26314;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=609;break;}
case 0x26314: { next=0x26316;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=610;break;}
case 0x26316: { next=0x2631c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=611;break;}
case 0x2631c: { next=0x26320;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2632cu;
slot=612;break;}
case 0x26320: { next=0x26322;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=613;break;}
case 0x26322: { next=0x26326;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=614;break;}
case 0x26326: { next=0x2632c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=615;break;}
case 0x2632c: { next=0x26330;
if(memcmp(g_rom+pc,"\x60\x00\x08\xae",4))return 0;
next=(1)?0x26bdcu:next;
slot=616;break;}
case 0x263f8: { next=0x26400;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=617;break;}
case 0x26400: { next=0x26406;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x06\x00\x6c",6))return 0;
uint32_t value=0x6u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=618;break;}
case 0x26406: { next=0x2640a;
if(memcmp(g_rom+pc,"\x61\x00\x01\xa0",4))return 0;
uint32_t target=0x265a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2640au);
next=target;
slot=619;break;}
case 0x2640a: { next=0x26410;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc2",6))return 0;
uint32_t target=0x293c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26410u);
next=target;
slot=620;break;}
case 0x26410: { next=0x26414;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=621;break;}
case 0x26414: { next=0x26418;
if(memcmp(g_rom+pc,"\x0c\x40\x06\x10",4))return 0;
uint32_t b=0x610u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=622;break;}
case 0x26418: { next=0x2641c;
if(memcmp(g_rom+pc,"\x67\x00\x00\xca",4))return 0;
next=((g_cpu.SR&4)!=0)?0x264e4u:next;
slot=623;break;}
case 0x2641c: { next=0x26422;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26422u);
next=target;
slot=624;break;}
case 0x26422: { next=0x26428;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26428u);
next=target;
slot=625;break;}
case 0x26428: { next=0x2642e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x20",6))return 0;
uint32_t target=0x1b920u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2642eu);
next=target;
slot=626;break;}
case 0x2642e: { next=0x26434;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x3a",6))return 0;
uint32_t target=0x2923au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26434u);
next=target;
slot=627;break;}
case 0x26434: { next=0x2643a;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x08",6))return 0;
uint32_t b=0x8u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=628;break;}
case 0x2643a: { next=0x26440;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x10\x00\x3e",6))return 0;
uint32_t value=0x610u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=629;break;}
case 0x26440: { next=0x26444;
if(memcmp(g_rom+pc,"\x38\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=630;break;}
case 0x26444: { next=0x26448;
if(memcmp(g_rom+pc,"\x02\x44\xff\xf7",4))return 0;
uint32_t b=0xfff7u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=631;break;}
case 0x26448: { next=0x2644c;
if(memcmp(g_rom+pc,"\x31\x44\x00\x26",4))return 0;
uint32_t value=g_cpu.D[4] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=632;break;}
case 0x2644c: { next=0x26452;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4d\xf2",6))return 0;
uint32_t target=0x14df2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26452u);
next=target;
slot=633;break;}
case 0x26452: { next=0x26456;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=634;break;}
case 0x26456: { next=0x2645a;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0a",4))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=635;break;}
case 0x2645a: { next=0x2645c;
if(memcmp(g_rom+pc,"\x66\x16",2))return 0;
next=((g_cpu.SR&4)==0)?0x26472u:next;
slot=636;break;}
case 0x26472: { next=0x26474;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=637;break;}
case 0x26474: { next=0x26476;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=638;break;}
case 0x26476: { next=0x26478;
if(memcmp(g_rom+pc,"\x74\x02",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[2],4);
slot=639;break;}
case 0x26478: { next=0x2647c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x26488u;
slot=640;break;}
case 0x2647c: { next=0x2647e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=641;break;}
case 0x2647e: { next=0x26482;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=642;break;}
case 0x26482: { next=0x26488;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=643;break;}
case 0x26488: { next=0x2648a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=644;break;}
case 0x2648a: { next=0x2648c;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=645;break;}
case 0x2648c: { next=0x2648e;
if(memcmp(g_rom+pc,"\x74\x08",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[2],4);
slot=646;break;}
case 0x2648e: { next=0x26492;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2649eu;
slot=647;break;}
case 0x26492: { next=0x26494;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=648;break;}
case 0x26494: { next=0x26498;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=649;break;}
case 0x26498: { next=0x2649e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=650;break;}
case 0x2649e: { next=0x264a4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=651;break;}
case 0x264a4: { next=0x264aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x264aau);
next=target;
slot=652;break;}
case 0x26b74: { next=0x26b78;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x26b84u;
slot=653;break;}
case 0x26b78: { next=0x26b7a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=654;break;}
case 0x26b7a: { next=0x26b7e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=655;break;}
case 0x26b7e: { next=0x26b84;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6b\x88",6))return 0;
next=0x26b88u;
slot=656;break;}
case 0x26b88: { next=0x26b8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26b8eu);
next=target;
slot=657;break;}
case 0x26b8e: { next=0x26b90;
if(memcmp(g_rom+pc,"\x26\x41",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=658;break;}
case 0x26b90: { next=0x26b92;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=659;break;}
case 0x26b92: { next=0x26b98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26b98u);
next=target;
slot=660;break;}
case 0x26b98: { next=0x26b9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26b9eu);
next=target;
slot=661;break;}
case 0x26b9e: { next=0x26ba0;
if(memcmp(g_rom+pc,"\xb7\xc1",2))return 0;
uint32_t raw=g_cpu.D[1] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[3];
render_arith(a,b,a-b,4,0,1);
slot=662;break;}
case 0x26ba0: { next=0x26ba4;
if(memcmp(g_rom+pc,"\x67\x00\xff\xee",4))return 0;
next=((g_cpu.SR&4)!=0)?0x26b90u:next;
slot=663;break;}
case 0x2795a: { next=0x2795c;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=664;break;}
case 0x2795c: { next=0x27962;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\x02\xfa",6))return 0;
uint32_t value=m68k_read32(0xff02fau);
g_cpu.D[0]=value;
render_nz(value,4);
slot=665;break;}
case 0x27962: { next=0x27964;
if(memcmp(g_rom+pc,"\x6b\x24",2))return 0;
next=((g_cpu.SR&8)!=0)?0x27988u:next;
slot=666;break;}
case 0x27964: { next=0x27966;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=667;break;}
case 0x27966: { next=0x2796c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=668;break;}
case 0x2796c: { next=0x27972;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=669;break;}
case 0x27972: { next=0x27978;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=670;break;}
case 0x27978: { next=0x2797e;
if(memcmp(g_rom+pc,"\x28\x3c\xff\xbc\xff\xf0",6))return 0;
uint32_t value=0xffbcfff0u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=671;break;}
case 0x2797e: { next=0x27984;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x04\x00\x02",6))return 0;
uint32_t value=0x40002u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=672;break;}
case 0x27984: { next=0x27988;
if(memcmp(g_rom+pc,"\x61\x00\x01\x20",4))return 0;
uint32_t target=0x27aa6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27988u);
next=target;
slot=673;break;}
case 0x27988: { next=0x2798c;
if(memcmp(g_rom+pc,"\x61\x00\x02\x4a",4))return 0;
uint32_t target=0x27bd4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2798cu);
next=target;
slot=674;break;}
case 0x2798c: { next=0x2798e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=675;break;}
case 0x2798e: { next=0x27990;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=676;break;}
case 0x27990: { next=0x27996;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27996u);
next=target;
slot=677;break;}
case 0x27996: { next=0x2799c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x00",6))return 0;
uint32_t target=0x1c300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2799cu);
next=target;
slot=678;break;}
case 0x2799c: { next=0x2799e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=679;break;}
case 0x2799e: { next=0x279a2;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=680;break;}
case 0x279a2: { next=0x279a4;
if(memcmp(g_rom+pc,"\xe5\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=681;break;}
case 0x279a4: { next=0x279aa;
if(memcmp(g_rom+pc,"\x06\x80\x00\x02\x79\xfe",6))return 0;
uint32_t b=0x279feu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=682;break;}
case 0x279aa: { next=0x279ae;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=683;break;}
case 0x279ae: { next=0x279b0;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=684;break;}
case 0x279b0: { next=0x279b6;
if(memcmp(g_rom+pc,"\x02\x80\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=685;break;}
case 0x279b6: { next=0x279b8;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=686;break;}
case 0x279b8: { next=0x279ba;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=687;break;}
case 0x279ba: { next=0x279c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x279c0u);
next=target;
slot=688;break;}
case 0x279c0: { next=0x279c6;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xff\x80\x00",6))return 0;
uint32_t value=0xffff8000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=689;break;}
case 0x279c6: { next=0x279ca;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=690;break;}
case 0x279ca: { next=0x279d0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=691;break;}
case 0x279d0: { next=0x279d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x279d6u);
next=target;
slot=692;break;}
case 0x279d6: { next=0x279dc;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x0d\x00\x48",6))return 0;
uint32_t value=0xdu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=693;break;}
case 0x279dc: { next=0x279e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x279e2u);
next=target;
slot=694;break;}
case 0x279e2: { next=0x279e8;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x7a\x6e",6))return 0;
uint32_t value=0x27a6eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=695;break;}
case 0x279e8: { next=0x279ea;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=696;break;}
case 0x279ea: { next=0x279ee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x279fau;
slot=697;break;}
case 0x279ee: { next=0x279f0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=698;break;}
case 0x279f0: { next=0x279f4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=699;break;}
case 0x279f4: { next=0x279fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=700;break;}
case 0x279fa: { next=0x279fe;
if(memcmp(g_rom+pc,"\x60\x00\x02\x86",4))return 0;
next=(1)?0x27c82u:next;
slot=701;break;}
case 0x27ec0: { next=0x27ec4;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=702;break;}
case 0x27ec4: { next=0x27ec8;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=703;break;}
case 0x27ec8: { next=0x27ece;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27eceu);
next=target;
slot=704;break;}
case 0x27ece: { next=0x27ed2;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=705;break;}
case 0x27ed2: { next=0x27ed4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=706;break;}
case 0x2809c: { next=0x2809e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=707;break;}
case 0x2809e: { next=0x280a2;
if(memcmp(g_rom+pc,"\x4e\xba\x00\x6c",4))return 0;
uint32_t target=0x2810cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x280a2u);
next=target;
slot=708;break;}
case 0x28172: { next=0x2817c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x81\xa4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x281a4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=709;break;}
case 0x2817c: { next=0x2817e;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x28188u:next;
slot=710;break;}
case 0x28188: { next=0x2818e;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=711;break;}
case 0x2818e: { next=0x28190;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x28194u:next;
slot=712;break;}
case 0x28190: { next=0x28192;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=713;break;}
case 0x28192: { next=0x28194;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=714;break;}
case 0x28194: { next=0x2819a;
if(memcmp(g_rom+pc,"\x02\x80\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=715;break;}
case 0x2819a: { next=0x281a0;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=716;break;}
case 0x281a0: { next=0x281a4;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=717;break;}
case 0x281c2: { next=0x281c4;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=718;break;}
case 0x281c4: { next=0x281c8;
if(memcmp(g_rom+pc,"\x32\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=719;break;}
case 0x281c8: { next=0x281cc;
if(memcmp(g_rom+pc,"\x48\xe7\x40\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=720;break;}
case 0x281cc: { next=0x281d0;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=721;break;}
case 0x281d0: { next=0x281d6;
if(memcmp(g_rom+pc,"\x31\x76\x18\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=722;break;}
case 0x281d6: { next=0x281dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x281dcu);
next=target;
slot=723;break;}
case 0x28bbe: { next=0x28bc8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x8b\xb4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x28bb4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=724;break;}
case 0x28bc8: { next=0x28bca;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x28bd4u:next;
slot=725;break;}
case 0x28bca: { next=0x28bd4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x8b\xaa\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x28baau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=726;break;}
case 0x28bd4: { next=0x28bd8;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=727;break;}
case 0x28bd8: { next=0x28bdc;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=728;break;}
case 0x28bdc: { next=0x28be2;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=729;break;}
case 0x28be2: { next=0x28be6;
if(memcmp(g_rom+pc,"\x4e\xb6\x78\x00",4))return 0;
uint32_t target=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28be6u);
next=target;
slot=730;break;}
case 0x28be6: { next=0x28bea;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=731;break;}
case 0x28bea: { next=0x28bec;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=732;break;}
case 0x28c9e: { next=0x28ca0;
if(memcmp(g_rom+pc,"\x61\x3e",2))return 0;
uint32_t target=0x28cdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28ca0u);
next=target;
slot=733;break;}
case 0x28ca0: { next=0x28ca2;
if(memcmp(g_rom+pc,"\xba\x46",2))return 0;
uint32_t b=g_cpu.D[6] & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=734;break;}
case 0x28ca2: { next=0x28ca4;
if(memcmp(g_rom+pc,"\x6d\x02",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x28ca6u:next;
slot=735;break;}
case 0x28ca6: { next=0x28ca8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=736;break;}
case 0x28f42: { next=0x28f46;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xa0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=737;break;}
case 0x28f46: { next=0x28f48;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=738;break;}
case 0x28f48: { next=0x28f4c;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=739;break;}
case 0x28f4c: { next=0x28f52;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa8",6))return 0;
m68k_write32(0xffc4a8u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=740;break;}
case 0x28f52: { next=0x28f54;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28f54u);
next=target;
slot=741;break;}
case 0x28f54: { next=0x28f58;
if(memcmp(g_rom+pc,"\x4c\xdf\x05\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=742;break;}
case 0x28f58: { next=0x28f5a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=743;break;}
case 0x291a4: { next=0x291aa;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x16",6))return 0;
uint32_t b=0x16u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=744;break;}
case 0x291aa: { next=0x291ac;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x291b0u:next;
slot=745;break;}
case 0x291ac: { next=0x291b0;
if(memcmp(g_rom+pc,"\x21\x41\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=746;break;}
case 0x291b0: { next=0x291b6;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x16",6))return 0;
uint32_t b=0x16u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=747;break;}
case 0x291b6: { next=0x291b8;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x291beu:next;
slot=748;break;}
case 0x291b8: { next=0x291be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x291beu);
next=target;
slot=749;break;}
case 0x291be: { next=0x291c4;
if(memcmp(g_rom+pc,"\x0c\x86\x00\x00\x00\x16",6))return 0;
uint32_t b=0x16u & 0xffffffffu;
uint32_t a=g_cpu.D[6] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=750;break;}
case 0x291c4: { next=0x291c6;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x291cau:next;
slot=751;break;}
case 0x291c6: { next=0x291ca;
if(memcmp(g_rom+pc,"\x2b\x46\x00\x52",4))return 0;
uint32_t value=g_cpu.D[6] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=752;break;}
case 0x291ca: { next=0x291cc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=753;break;}
case 0x291cc: { next=0x291d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x291d2u);
next=target;
slot=754;break;}
case 0x291d2: { next=0x291d4;
if(memcmp(g_rom+pc,"\x2e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=755;break;}
case 0x291d4: { next=0x291da;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x00\x00\x16",6))return 0;
uint32_t b=0x16u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=756;break;}
case 0x291da: { next=0x291dc;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x291e2u:next;
slot=757;break;}
case 0x291dc: { next=0x291e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x291e2u);
next=target;
slot=758;break;}
case 0x291e2: { next=0x291e6;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=759;break;}
case 0x291e6: { next=0x291e8;
if(memcmp(g_rom+pc,"\xd0\x8a",2))return 0;
uint32_t b=g_cpu.A[2] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=760;break;}
case 0x291e8: { next=0x291ec;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=761;break;}
case 0x291ec: { next=0x291f0;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&8)!=0)?0x291cau:next;
slot=762;break;}
case 0x291f0: { next=0x291f2;
if(memcmp(g_rom+pc,"\x61\x20",2))return 0;
uint32_t target=0x29212u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x291f2u);
next=target;
slot=763;break;}
case 0x291f2: { next=0x291f6;
if(memcmp(g_rom+pc,"\x64\x00\xff\xd6",4))return 0;
next=((g_cpu.SR&1)==0)?0x291cau:next;
slot=764;break;}
case 0x291f6: { next=0x291fc;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x40\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=765;break;}
case 0x291fc: { next=0x29202;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29202u);
next=target;
slot=766;break;}
case 0x29202: { next=0x29204;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=767;break;}
case 0x29204: { next=0x29206;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=768;break;}
case 0x29206: { next=0x2920c;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=769;break;}
case 0x2920c: { next=0x2920e;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=770;break;}
case 0x2920e: { next=0x29212;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=771;break;}
case 0x29212: { next=0x29216;
if(memcmp(g_rom+pc,"\x34\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=772;break;}
case 0x29216: { next=0x2921a;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=773;break;}
case 0x2921a: { next=0x2921c;
if(memcmp(g_rom+pc,"\xb4\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=774;break;}
case 0x2921c: { next=0x2921e;
if(memcmp(g_rom+pc,"\x6d\x06",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x29224u:next;
slot=775;break;}
case 0x2921e: { next=0x29222;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=776;break;}
case 0x29222: { next=0x29224;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=777;break;}
case 0x29224: { next=0x29228;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=778;break;}
case 0x29228: { next=0x2922a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=779;break;}
case 0x2977c: { next=0x29780;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=780;break;}
case 0x29780: { next=0x29784;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=781;break;}
case 0x29784: { next=0x29786;
if(memcmp(g_rom+pc,"\xc1\x88",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=g_cpu.A[0];
g_cpu.A[0]=value;
slot=782;break;}
case 0x29786: { next=0x2978c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2978cu);
next=target;
slot=783;break;}
case 0x2978c: { next=0x29790;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=784;break;}
case 0x29790: { next=0x29792;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=785;break;}
case 0x297a0: { next=0x297a4;
if(memcmp(g_rom+pc,"\x48\xe4\x00\x70",4))return 0;
uint32_t base=g_cpu.A[4];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[4]=base;
slot=786;break;}
case 0x297a4: { next=0x297a6;
if(memcmp(g_rom+pc,"\x29\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=787;break;}
case 0x297a6: { next=0x297aa;
if(memcmp(g_rom+pc,"\x2b\x48\x00\x46",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (70)),(uint32_t)(value));
render_nz(value,4);
slot=788;break;}
case 0x29910: { next=0x29914;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x40",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[7]=base;
slot=789;break;}
case 0x29914: { next=0x29916;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=790;break;}
case 0x29916: { next=0x29918;
if(memcmp(g_rom+pc,"\x61\x0c",2))return 0;
uint32_t target=0x29924u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29918u);
next=target;
slot=791;break;}
case 0x29918: { next=0x2991a;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=792;break;}
case 0x2991a: { next=0x2991e;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=793;break;}
case 0x2991e: { next=0x29922;
if(memcmp(g_rom+pc,"\x4c\xdf\x02\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=794;break;}
case 0x29922: { next=0x29924;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=795;break;}
case 0x2994c: { next=0x29950;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=796;break;}
case 0x29950: { next=0x29954;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=797;break;}
case 0x29954: { next=0x29958;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=798;break;}
case 0x29958: { next=0x2995e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2995eu);
next=target;
slot=799;break;}
case 0x2995e: { next=0x29960;
if(memcmp(g_rom+pc,"\x60\x12",2))return 0;
next=(1)?0x29972u:next;
slot=800;break;}
case 0x2a516: { next=0x2a518;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=801;break;}
case 0x2a518: { next=0x2a51a;
if(memcmp(g_rom+pc,"\x72\x1a",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[1],4);
slot=802;break;}
case 0x2a51a: { next=0x2a520;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a520u);
next=target;
slot=803;break;}
case 0x2a520: { next=0x2a522;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=804;break;}
case 0x2a522: { next=0x2a528;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x88",6))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a528u);
next=target;
slot=805;break;}
case 0x2a528: { next=0x2a52e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x11",6))return 0;
uint32_t value=0x40011u & 0xffffffffu;
g_cpu.A[1]=value;
slot=806;break;}
case 0x2a52e: { next=0x2a532;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a53eu;
slot=807;break;}
case 0x2a532: { next=0x2a534;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=808;break;}
case 0x2a534: { next=0x2a538;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=809;break;}
case 0x2a538: { next=0x2a53e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=810;break;}
case 0x2a53e: { next=0x2a540;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=811;break;}
case 0x2a540: { next=0x2a542;
if(memcmp(g_rom+pc,"\x72\x38",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x38;
render_nz(g_cpu.D[1],4);
slot=812;break;}
case 0x2a542: { next=0x2a544;
if(memcmp(g_rom+pc,"\x70\x66",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x66;
render_nz(g_cpu.D[0],4);
slot=813;break;}
case 0x2a544: { next=0x2a546;
if(memcmp(g_rom+pc,"\x72\xee",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xee;
render_nz(g_cpu.D[1],4);
slot=814;break;}
case 0x2a546: { next=0x2a54a;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=815;break;}
case 0x2a54a: { next=0x2a550;
if(memcmp(g_rom+pc,"\x00\x76\x02\x00\x58\x1e",6))return 0;
uint32_t b=0x200u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=816;break;}
case 0x2a550: { next=0x2a556;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a556u);
next=target;
slot=817;break;}
case 0x2a556: { next=0x2a55a;
if(memcmp(g_rom+pc,"\x60\x00\x11\xd2",4))return 0;
next=(1)?0x2b72au:next;
slot=818;break;}
case 0x2b4b4: { next=0x2b4b6;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=819;break;}
case 0x2b4b6: { next=0x2b4b8;
if(memcmp(g_rom+pc,"\x72\x28",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[1],4);
slot=820;break;}
case 0x2b4b8: { next=0x2b4be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b4beu);
next=target;
slot=821;break;}
case 0x2b4be: { next=0x2b4c0;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=822;break;}
case 0x2b4c0: { next=0x2b4c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x88",6))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b4c6u);
next=target;
slot=823;break;}
case 0x2b4c6: { next=0x2b4cc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x14",6))return 0;
uint32_t value=0x40014u & 0xffffffffu;
g_cpu.A[1]=value;
slot=824;break;}
case 0x2b4cc: { next=0x2b4d0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b4dcu;
slot=825;break;}
case 0x2b4d0: { next=0x2b4d2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=826;break;}
case 0x2b4d2: { next=0x2b4d6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=827;break;}
case 0x2b4d6: { next=0x2b4dc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=828;break;}
case 0x2b4dc: { next=0x2b4de;
if(memcmp(g_rom+pc,"\x70\x58",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x58;
render_nz(g_cpu.D[0],4);
slot=829;break;}
case 0x2b4de: { next=0x2b4e0;
if(memcmp(g_rom+pc,"\x72\xe8",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe8;
render_nz(g_cpu.D[1],4);
slot=830;break;}
case 0x2b4e0: { next=0x2b4e4;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=831;break;}
case 0x2b4e4: { next=0x2b4ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b4eau);
next=target;
slot=832;break;}
case 0x2b4ea: { next=0x2b4f4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xb5\x24\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2b524u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=833;break;}
case 0x2b4f4: { next=0x2b4fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b4fau);
next=target;
slot=834;break;}
case 0x2b4fa: { next=0x2b4fc;
if(memcmp(g_rom+pc,"\x72\x23",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x23;
render_nz(g_cpu.D[1],4);
slot=835;break;}
case 0x2b4fc: { next=0x2b500;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b50cu;
slot=836;break;}
case 0x2b500: { next=0x2b502;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=837;break;}
case 0x2b502: { next=0x2b506;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=838;break;}
case 0x2b506: { next=0x2b50c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd8\xe6",6))return 0;
next=0x2d8e6u;
slot=839;break;}
case 0x2b50c: { next=0x2b50e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=840;break;}
case 0x2b50e: { next=0x2b512;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b51eu;
slot=841;break;}
case 0x2b512: { next=0x2b514;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=842;break;}
case 0x2b514: { next=0x2b518;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=843;break;}
case 0x2b518: { next=0x2b51e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=844;break;}
case 0x2b51e: { next=0x2b524;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=845;break;}
case 0x2b524: { next=0x2b52a;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x04\x00\x2c",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (4)));
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=846;break;}
case 0x2b52a: { next=0x2b52e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x14",4))return 0;
uint32_t value=0x14u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=847;break;}
case 0x2b52e: { next=0x2b538;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=848;break;}
case 0x2b538: { next=0x2b53e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b53eu);
next=target;
slot=849;break;}
case 0x2b53e: { next=0x2b540;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=850;break;}
case 0x2b540: { next=0x2b546;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\xf0",6))return 0;
uint32_t target=0x2d9f0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b546u);
next=target;
slot=851;break;}
case 0x2b546: { next=0x2b54c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x3c\x00\x20",6))return 0;
uint32_t value=0x3c0020u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=852;break;}
case 0x2b54c: { next=0x2b552;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x1b\x00\x3a",6))return 0;
uint32_t value=0x1b003au & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=853;break;}
case 0x2b552: { next=0x2b556;
if(memcmp(g_rom+pc,"\x61\x00\x01\x02",4))return 0;
uint32_t target=0x2b656u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b556u);
next=target;
slot=854;break;}
case 0x2b556: { next=0x2b55c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x3c\x00\x18",6))return 0;
uint32_t value=0x3c0018u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=855;break;}
case 0x2b55c: { next=0x2b562;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x1b\x00\x4a",6))return 0;
uint32_t value=0x1b004au & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=856;break;}
case 0x2b562: { next=0x2b566;
if(memcmp(g_rom+pc,"\x61\x00\x00\xf2",4))return 0;
uint32_t target=0x2b656u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b566u);
next=target;
slot=857;break;}
case 0x2b566: { next=0x2b56c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=858;break;}
case 0x2b56c: { next=0x2b56e;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=859;break;}
case 0x2b56e: { next=0x2b572;
if(memcmp(g_rom+pc,"\x61\x00\x23\x56",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b572u);
next=target;
slot=860;break;}
case 0x2b572: { next=0x2b576;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x1b",4))return 0;
uint32_t value=0x1bu & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=861;break;}
case 0x2b576: { next=0x2b57a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b586u;
slot=862;break;}
case 0x2b57a: { next=0x2b57c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=863;break;}
case 0x2b57c: { next=0x2b580;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=864;break;}
case 0x2b580: { next=0x2b586;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=865;break;}
case 0x2b586: { next=0x2b58a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x34",4))return 0;
next=(1)?0x2b5bcu:next;
slot=866;break;}
case 0x2b5bc: { next=0x2b5c2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x16\x00\x17",6))return 0;
uint32_t value=0x160017u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=867;break;}
case 0x2b5c2: { next=0x2b5c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x72",6))return 0;
uint32_t target=0x28172u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b5c8u);
next=target;
slot=868;break;}
case 0x2b5c8: { next=0x2b5ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b5ceu);
next=target;
slot=869;break;}
case 0x2b5ce: { next=0x2b5d0;
if(memcmp(g_rom+pc,"\x2f\x0d",2))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=870;break;}
case 0x2b5d0: { next=0x2b5d4;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=871;break;}
case 0x2b5d4: { next=0x2b5da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xe8",6))return 0;
uint32_t target=0x293e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b5dau);
next=target;
slot=872;break;}
case 0x2b5da: { next=0x2b5dc;
if(memcmp(g_rom+pc,"\x2a\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[5]=value;
slot=873;break;}
case 0x2b5dc: { next=0x2b5e4;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\x00\x51\x00\x18",8))return 0;
uint32_t value=0x51u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=874;break;}
case 0x2b5e4: { next=0x2b5ea;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=875;break;}
case 0x2b5ea: { next=0x2b5ee;
if(memcmp(g_rom+pc,"\x66\x00\x00\x36",4))return 0;
next=((g_cpu.SR&4)==0)?0x2b622u:next;
slot=876;break;}
case 0x2b5ee: { next=0x2b5f2;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x14",4))return 0;
uint32_t value=0x14u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=877;break;}
case 0x2b5f2: { next=0x2b5fc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x04\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=878;break;}
case 0x2b5fc: { next=0x2b602;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b602u);
next=target;
slot=879;break;}
case 0x2b602: { next=0x2b604;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=880;break;}
case 0x2b604: { next=0x2b60a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b60au);
next=target;
slot=881;break;}
case 0x2b60a: { next=0x2b610;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b610u);
next=target;
slot=882;break;}
case 0x2b610: { next=0x2b612;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=883;break;}
case 0x2b612: { next=0x2b618;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b618u);
next=target;
slot=884;break;}
case 0x2b618: { next=0x2b61e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xb6\x88",6))return 0;
uint32_t target=0x2b688u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b61eu);
next=target;
slot=885;break;}
case 0x2b61e: { next=0x2b622;
if(memcmp(g_rom+pc,"\x65\x00\xff\xea",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2b60au:next;
slot=886;break;}
case 0x2b622: { next=0x2b626;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x14",4))return 0;
uint32_t value=0x14u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=887;break;}
case 0x2b626: { next=0x2b630;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x05\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x5u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=888;break;}
case 0x2b630: { next=0x2b636;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b636u);
next=target;
slot=889;break;}
case 0x2b636: { next=0x2b638;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=890;break;}
case 0x2b638: { next=0x2b63c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b648u;
slot=891;break;}
case 0x2b63c: { next=0x2b63e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=892;break;}
case 0x2b63e: { next=0x2b642;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=893;break;}
case 0x2b642: { next=0x2b648;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=894;break;}
case 0x2b656: { next=0x2b65a;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=895;break;}
case 0x2b65a: { next=0x2b65e;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=896;break;}
case 0x2b65e: { next=0x2b660;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=897;break;}
case 0x2b660: { next=0x2b664;
if(memcmp(g_rom+pc,"\x48\xe7\x60\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=898;break;}
case 0x2b664: { next=0x2b66a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b66au);
next=target;
slot=899;break;}
case 0x2b66a: { next=0x2b66e;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x06",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=900;break;}
case 0x2b66e: { next=0x2b672;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=901;break;}
case 0x2b672: { next=0x2b674;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=902;break;}
case 0x2b674: { next=0x2b67a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x66",6))return 0;
uint32_t target=0x2da66u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b67au);
next=target;
slot=903;break;}
case 0x2b67a: { next=0x2b67e;
if(memcmp(g_rom+pc,"\x65\x00\xff\x40",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2b5bcu:next;
slot=904;break;}
case 0x2b67e: { next=0x2b680;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=905;break;}
case 0x2b680: { next=0x2b686;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b686u);
next=target;
slot=906;break;}
case 0x2b686: { next=0x2b688;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=907;break;}
case 0x2b688: { next=0x2b68c;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=908;break;}
case 0x2b68c: { next=0x2b692;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=909;break;}
case 0x2b692: { next=0x2b698;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=910;break;}
case 0x2b698: { next=0x2b69a;
if(memcmp(g_rom+pc,"\x70\xd4",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd4;
render_nz(g_cpu.D[0],4);
slot=911;break;}
case 0x2b69a: { next=0x2b69c;
if(memcmp(g_rom+pc,"\x72\xe4",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe4;
render_nz(g_cpu.D[1],4);
slot=912;break;}
case 0x2b69c: { next=0x2b6a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b6a2u);
next=target;
slot=913;break;}
case 0x2b6a2: { next=0x2b6a6;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=914;break;}
case 0x2b6a6: { next=0x2b6a8;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=915;break;}
case 0x2b6a8: { next=0x2b6ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b6aeu);
next=target;
slot=916;break;}
case 0x2b6ae: { next=0x2b6b2;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=917;break;}
case 0x2b6b2: { next=0x2b6b6;
if(memcmp(g_rom+pc,"\x65\x00\x23\x98",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2da4cu:next;
slot=918;break;}
case 0x2b6b6: { next=0x2b6ba;
if(memcmp(g_rom+pc,"\x60\x00\x23\x9a",4))return 0;
next=(1)?0x2da52u:next;
slot=919;break;}
case 0x2b6f2: { next=0x2b6f4;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=920;break;}
case 0x2b6f4: { next=0x2b6f6;
if(memcmp(g_rom+pc,"\x72\x1a",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[1],4);
slot=921;break;}
case 0x2b6f6: { next=0x2b6fa;
if(memcmp(g_rom+pc,"\x61\x00\x04\x1e",4))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b6fau);
next=target;
slot=922;break;}
case 0x2b6fa: { next=0x2b6fc;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=923;break;}
case 0x2b6fc: { next=0x2b700;
if(memcmp(g_rom+pc,"\x61\x00\x23\x8a",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b700u);
next=target;
slot=924;break;}
case 0x2b700: { next=0x2b706;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x24",6))return 0;
uint32_t value=0x30024u & 0xffffffffu;
g_cpu.A[1]=value;
slot=925;break;}
case 0x2b706: { next=0x2b70a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b716u;
slot=926;break;}
case 0x2b70a: { next=0x2b70c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=927;break;}
case 0x2b70c: { next=0x2b710;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=928;break;}
case 0x2b710: { next=0x2b716;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=929;break;}
case 0x2b716: { next=0x2b71a;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=930;break;}
case 0x2b71a: { next=0x2b720;
if(memcmp(g_rom+pc,"\x00\x76\x02\x00\x58\x1e",6))return 0;
uint32_t b=0x200u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=931;break;}
case 0x2b720: { next=0x2b722;
if(memcmp(g_rom+pc,"\x70\x66",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x66;
render_nz(g_cpu.D[0],4);
slot=932;break;}
case 0x2b722: { next=0x2b724;
if(memcmp(g_rom+pc,"\x72\xee",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xee;
render_nz(g_cpu.D[1],4);
slot=933;break;}
case 0x2b724: { next=0x2b72a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b72au);
next=target;
slot=934;break;}
case 0x2b72a: { next=0x2b730;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x2d\x00\x60",6))return 0;
uint32_t value=0x2d0060u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=935;break;}
case 0x2b730: { next=0x2b736;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x10\x00\x28",6))return 0;
uint32_t value=0x100028u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=936;break;}
case 0x2b736: { next=0x2b73a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x8a",4))return 0;
uint32_t target=0x2b7c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b73au);
next=target;
slot=937;break;}
case 0x2b73a: { next=0x2b740;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x2d\x00\x60",6))return 0;
uint32_t value=0x2d0060u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=938;break;}
case 0x2b740: { next=0x2b746;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x10\x00\x28",6))return 0;
uint32_t value=0x100028u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=939;break;}
case 0x2b746: { next=0x2b748;
if(memcmp(g_rom+pc,"\x61\x7a",2))return 0;
uint32_t target=0x2b7c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b748u);
next=target;
slot=940;break;}
case 0x2b748: { next=0x2b74e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x2d\x00\x88",6))return 0;
uint32_t value=0x2d0088u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=941;break;}
case 0x2b74e: { next=0x2b754;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x10\x00\x50",6))return 0;
uint32_t value=0x100050u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=942;break;}
case 0x2b754: { next=0x2b756;
if(memcmp(g_rom+pc,"\x61\x6c",2))return 0;
uint32_t target=0x2b7c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b756u);
next=target;
slot=943;break;}
case 0x2b756: { next=0x2b75c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x2d\x00\xa4",6))return 0;
uint32_t value=0x2d00a4u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=944;break;}
case 0x2b75c: { next=0x2b762;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x10\x00\x6c",6))return 0;
uint32_t value=0x10006cu & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=945;break;}
case 0x2b762: { next=0x2b764;
if(memcmp(g_rom+pc,"\x61\x5e",2))return 0;
uint32_t target=0x2b7c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b764u);
next=target;
slot=946;break;}
case 0x2b764: { next=0x2b76a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x2d\x00\xb5",6))return 0;
uint32_t value=0x2d00b5u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=947;break;}
case 0x2b76a: { next=0x2b770;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x10\x00\x66",6))return 0;
uint32_t value=0x100066u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=948;break;}
case 0x2b770: { next=0x2b772;
if(memcmp(g_rom+pc,"\x61\x50",2))return 0;
uint32_t target=0x2b7c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b772u);
next=target;
slot=949;break;}
case 0x2b780: { next=0x2b782;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=950;break;}
case 0x2b782: { next=0x2b788;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b788u);
next=target;
slot=951;break;}
case 0x2b788: { next=0x2b78c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=952;break;}
case 0x2b78c: { next=0x2b796;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x04\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=953;break;}
case 0x2b796: { next=0x2b79c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xc2",6))return 0;
uint32_t target=0x1bcc2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b79cu);
next=target;
slot=954;break;}
case 0x2b79c: { next=0x2b7a2;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x04\x00\x3e",6))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=955;break;}
case 0x2b7a2: { next=0x2b7a4;
if(memcmp(g_rom+pc,"\x67\x16",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2b7bau:next;
slot=956;break;}
case 0x2b7a4: { next=0x2b7aa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x11",6))return 0;
uint32_t value=0x11u & 0xffffffffu;
g_cpu.A[1]=value;
slot=957;break;}
case 0x2b7aa: { next=0x2b7b4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=958;break;}
case 0x2b7b4: { next=0x2b7ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b7bau);
next=target;
slot=959;break;}
case 0x2b7ba: { next=0x2b7bc;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=960;break;}
case 0x2b7bc: { next=0x2b7c2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=961;break;}
case 0x2b7c2: { next=0x2b7c6;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=962;break;}
case 0x2b7c6: { next=0x2b7ca;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=963;break;}
case 0x2b7ca: { next=0x2b7cc;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=964;break;}
case 0x2b7cc: { next=0x2b7d0;
if(memcmp(g_rom+pc,"\x48\xe7\x60\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=965;break;}
case 0x2b7d0: { next=0x2b7d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b7d6u);
next=target;
slot=966;break;}
case 0x2b7d6: { next=0x2b7da;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x06",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=967;break;}
case 0x2b7da: { next=0x2b7de;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=968;break;}
case 0x2b7de: { next=0x2b7e0;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=969;break;}
case 0x2b7e0: { next=0x2b7e4;
if(memcmp(g_rom+pc,"\x61\x00\x22\x84",4))return 0;
uint32_t target=0x2da66u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b7e4u);
next=target;
slot=970;break;}
case 0x2b7e4: { next=0x2b7e6;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2b7f0u:next;
slot=971;break;}
case 0x2b7e6: { next=0x2b7e8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=972;break;}
case 0x2b7e8: { next=0x2b7ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b7eeu);
next=target;
slot=973;break;}
case 0x2b7ee: { next=0x2b7f0;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=974;break;}
case 0x2b7f0: { next=0x2b7f6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x03",6))return 0;
uint32_t value=0x40003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=975;break;}
case 0x2b7f6: { next=0x2b7fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x72",6))return 0;
uint32_t target=0x28172u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b7fcu);
next=target;
slot=976;break;}
case 0x2b7fc: { next=0x2b806;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xb8\x36\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2b836u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=977;break;}
case 0x2b806: { next=0x2b80a;
if(memcmp(g_rom+pc,"\x61\x00\x20\xfc",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b80au);
next=target;
slot=978;break;}
case 0x2b80a: { next=0x2b810;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xb7\x80",6))return 0;
next=0x2b780u;
slot=979;break;}
case 0x2b836: { next=0x2b83c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x03",6))return 0;
uint32_t value=0x40003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=980;break;}
case 0x2b83c: { next=0x2b842;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x72",6))return 0;
uint32_t target=0x28172u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b842u);
next=target;
slot=981;break;}
case 0x2b842: { next=0x2b846;
if(memcmp(g_rom+pc,"\x61\x00\x20\xf6",4))return 0;
uint32_t target=0x2d93au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b846u);
next=target;
slot=982;break;}
case 0x2b846: { next=0x2b84c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b84cu);
next=target;
slot=983;break;}
case 0x2b84c: { next=0x2b854;
if(memcmp(g_rom+pc,"\x33\xe8\x00\x14\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16(0xffc4a0u,(uint16_t)(value));
render_nz(value,2);
slot=984;break;}
case 0x2b854: { next=0x2b85a;
if(memcmp(g_rom+pc,"\x2f\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=985;break;}
case 0x2b85a: { next=0x2b860;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b860u);
next=target;
slot=986;break;}
case 0x2b860: { next=0x2b866;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b866u);
next=target;
slot=987;break;}
case 0x2b866: { next=0x2b868;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=988;break;}
case 0x2b868: { next=0x2b86a;
if(memcmp(g_rom+pc,"\x70\xa0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa0;
render_nz(g_cpu.D[0],4);
slot=989;break;}
case 0x2b86a: { next=0x2b870;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b870u);
next=target;
slot=990;break;}
case 0x2b870: { next=0x2b876;
if(memcmp(g_rom+pc,"\x23\xdf\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=991;break;}
case 0x2b876: { next=0x2b87e;
if(memcmp(g_rom+pc,"\x31\x79\x00\xff\xc4\xa0\x00\x14",8))return 0;
uint32_t value=m68k_read16(0xffc4a0u);
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=992;break;}
case 0x2b87e: { next=0x2b882;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=993;break;}
case 0x2b882: { next=0x2b88c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=994;break;}
case 0x2b88c: { next=0x2b892;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xc2",6))return 0;
uint32_t target=0x1bcc2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b892u);
next=target;
slot=995;break;}
case 0x2b892: { next=0x2b894;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=996;break;}
case 0x2b894: { next=0x2b898;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b8a4u;
slot=997;break;}
case 0x2b898: { next=0x2b89a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=998;break;}
case 0x2b89a: { next=0x2b89e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=999;break;}
case 0x2b89e: { next=0x2b8a4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1000;break;}
case 0x2b8a4: { next=0x2b8a8;
if(memcmp(g_rom+pc,"\x60\x00\x1f\xca",4))return 0;
next=(1)?0x2d870u:next;
slot=1001;break;}
case 0x2b9b0: { next=0x2b9b4;
if(memcmp(g_rom+pc,"\x38\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1002;break;}
case 0x2b9b4: { next=0x2b9b8;
if(memcmp(g_rom+pc,"\x08\x04\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=1003;break;}
case 0x2b9b8: { next=0x2b9ba;
if(memcmp(g_rom+pc,"\x67\x0e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2b9c8u:next;
slot=1004;break;}
case 0x2b9ba: { next=0x2b9bc;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1005;break;}
case 0x2b9bc: { next=0x2b9be;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=1006;break;}
case 0x2b9be: { next=0x2b9c0;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=1007;break;}
case 0x2b9c0: { next=0x2b9c6;
if(memcmp(g_rom+pc,"\x02\x80\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1008;break;}
case 0x2b9c6: { next=0x2b9c8;
if(memcmp(g_rom+pc,"\x36\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1009;break;}
case 0x2b9c8: { next=0x2b9cc;
if(memcmp(g_rom+pc,"\x34\x68\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1010;break;}
case 0x2b9cc: { next=0x2b9d0;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1011;break;}
case 0x2b9d0: { next=0x2b9d2;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=1012;break;}
case 0x2b9d2: { next=0x2b9d4;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1013;break;}
case 0x2b9d4: { next=0x2b9d6;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1014;break;}
case 0x2b9d6: { next=0x2b9d8;
if(memcmp(g_rom+pc,"\x8e\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a|b;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1015;break;}
case 0x2b9d8: { next=0x2b9da;
if(memcmp(g_rom+pc,"\x24\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1016;break;}
case 0x2b9da: { next=0x2b9dc;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=1017;break;}
case 0x2b9dc: { next=0x2b9e2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1c\x3e",6))return 0;
next=0x31c3eu;
slot=1018;break;}
case 0x2bd5e: { next=0x2bd62;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1019;break;}
case 0x2bd62: { next=0x2bd64;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=1020;break;}
case 0x2bd64: { next=0x2bd66;
if(memcmp(g_rom+pc,"\x60\x0e",2))return 0;
next=(1)?0x2bd74u:next;
slot=1021;break;}
case 0x2bd74: { next=0x2bd76;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1022;break;}
case 0x2bd76: { next=0x2bd7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bd7cu);
next=target;
slot=1023;break;}
case 0x2bd7c: { next=0x2bd7e;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1024;break;}
case 0x2bd7e: { next=0x2bd82;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2bd8eu;
slot=1025;break;}
case 0x2bd82: { next=0x2bd84;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1026;break;}
case 0x2bd84: { next=0x2bd88;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1027;break;}
case 0x2bd88: { next=0x2bd8e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xbe\x24",6))return 0;
next=0x2be24u;
slot=1028;break;}
case 0x2bd8e: { next=0x2bd90;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1029;break;}
case 0x2bd90: { next=0x2bd92;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1030;break;}
case 0x2bd92: { next=0x2bd94;
if(memcmp(g_rom+pc,"\x67\x4a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2bddeu:next;
slot=1031;break;}
case 0x2bdde: { next=0x2bde2;
if(memcmp(g_rom+pc,"\x61\x00\x1c\x7a",4))return 0;
uint32_t target=0x2da5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bde2u);
next=target;
slot=1032;break;}
case 0x2bde2: { next=0x2bde4;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1033;break;}
case 0x2bde4: { next=0x2bdea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bdeau);
next=target;
slot=1034;break;}
case 0x2bdea: { next=0x2bdee;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1035;break;}
case 0x2bdee: { next=0x2bdf4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bdf4u);
next=target;
slot=1036;break;}
case 0x2bdf4: { next=0x2bdf6;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=1037;break;}
case 0x2bdf6: { next=0x2bdfc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bdfcu);
next=target;
slot=1038;break;}
case 0x2bdfc: { next=0x2bdfe;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1039;break;}
case 0x2bdfe: { next=0x2be04;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be04u);
next=target;
slot=1040;break;}
case 0x2be04: { next=0x2be06;
if(memcmp(g_rom+pc,"\x51\x89",2))return 0;
g_cpu.A[1]-=8;
slot=1041;break;}
case 0x2be06: { next=0x2be0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be0cu);
next=target;
slot=1042;break;}
case 0x2be0c: { next=0x2be0e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1043;break;}
case 0x2be0e: { next=0x2be14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be14u);
next=target;
slot=1044;break;}
case 0x2be14: { next=0x2be16;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1045;break;}
case 0x2be16: { next=0x2be18;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1046;break;}
case 0x2be18: { next=0x2be1e;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1047;break;}
case 0x2be1e: { next=0x2be20;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1048;break;}
case 0x2be20: { next=0x2be24;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1049;break;}
case 0x2be24: { next=0x2be26;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1050;break;}
case 0x2be26: { next=0x2be2a;
if(memcmp(g_rom+pc,"\x61\x00\x1c\x60",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be2au);
next=target;
slot=1051;break;}
case 0x2be2a: { next=0x2be2e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1052;break;}
case 0x2be2e: { next=0x2be34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be34u);
next=target;
slot=1053;break;}
case 0x2be34: { next=0x2be36;
if(memcmp(g_rom+pc,"\xd3\xca",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]+=value;
slot=1054;break;}
case 0x2be36: { next=0x2be38;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1055;break;}
case 0x2be38: { next=0x2be3c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2be48u;
slot=1056;break;}
case 0x2be3c: { next=0x2be3e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1057;break;}
case 0x2be3e: { next=0x2be42;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1058;break;}
case 0x2be42: { next=0x2be48;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1059;break;}
case 0x2be48: { next=0x2be52;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xbe\x72\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2be72u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1060;break;}
case 0x2be52: { next=0x2be56;
if(memcmp(g_rom+pc,"\x61\x00\x1a\xb0",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be56u);
next=target;
slot=1061;break;}
case 0x2be56: { next=0x2be5c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x10",6))return 0;
uint32_t value=0xfff610u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1062;break;}
case 0x2be5c: { next=0x2be62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be62u);
next=target;
slot=1063;break;}
case 0x2be62: { next=0x2be64;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1064;break;}
case 0x2be64: { next=0x2be66;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1065;break;}
case 0x2be66: { next=0x2be6c;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1066;break;}
case 0x2be6c: { next=0x2be6e;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1067;break;}
case 0x2be6e: { next=0x2be72;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1068;break;}
case 0x2be72: { next=0x2be76;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1069;break;}
case 0x2be76: { next=0x2be7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be7cu);
next=target;
slot=1070;break;}
case 0x2be7c: { next=0x2be7e;
if(memcmp(g_rom+pc,"\x70\x11",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x11;
render_nz(g_cpu.D[0],4);
slot=1071;break;}
case 0x2be7e: { next=0x2be82;
if(memcmp(g_rom+pc,"\x61\x00\x1b\x70",4))return 0;
uint32_t target=0x2d9f0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be82u);
next=target;
slot=1072;break;}
case 0x2be82: { next=0x2be86;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=1073;break;}
case 0x2be86: { next=0x2be8a;
if(memcmp(g_rom+pc,"\x32\x36\x18\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1074;break;}
case 0x2be8a: { next=0x2be8e;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x1a",4))return 0;
uint32_t b=0x1au & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1075;break;}
case 0x2be8e: { next=0x2be90;
if(memcmp(g_rom+pc,"\x67\x20",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2beb0u:next;
slot=1076;break;}
case 0x2be90: { next=0x2be96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2be96u);
next=target;
slot=1077;break;}
case 0x2be96: { next=0x2be9a;
if(memcmp(g_rom+pc,"\x0c\x41\x04\x02",4))return 0;
uint32_t b=0x402u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1078;break;}
case 0x2be9a: { next=0x2be9c;
if(memcmp(g_rom+pc,"\x67\x14",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2beb0u:next;
slot=1079;break;}
case 0x2be9c: { next=0x2bea2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x15\x00\x57",6))return 0;
uint32_t value=0x150057u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1080;break;}
case 0x2bea2: { next=0x2bea8;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x16\x00\x52",6))return 0;
uint32_t value=0x160052u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=1081;break;}
case 0x2bea8: { next=0x2beaa;
if(memcmp(g_rom+pc,"\x70\x11",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x11;
render_nz(g_cpu.D[0],4);
slot=1082;break;}
case 0x2beaa: { next=0x2beae;
if(memcmp(g_rom+pc,"\x61\x00\x1b\xba",4))return 0;
uint32_t target=0x2da66u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2beaeu);
next=target;
slot=1083;break;}
case 0x2beae: { next=0x2beb0;
if(memcmp(g_rom+pc,"\x65\x28",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2bed8u:next;
slot=1084;break;}
case 0x2beb0: { next=0x2beb6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1085;break;}
case 0x2beb6: { next=0x2beb8;
if(memcmp(g_rom+pc,"\x72\x04",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[1],4);
slot=1086;break;}
case 0x2beb8: { next=0x2bebc;
if(memcmp(g_rom+pc,"\x61\x00\x1a\x0c",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bebcu);
next=target;
slot=1087;break;}
case 0x2bebc: { next=0x2bec0;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x11",4))return 0;
uint32_t value=0x11u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1088;break;}
case 0x2bec0: { next=0x2bec4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2bed0u;
slot=1089;break;}
case 0x2bec4: { next=0x2bec6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1090;break;}
case 0x2bec6: { next=0x2beca;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1091;break;}
case 0x2beca: { next=0x2bed0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=1092;break;}
case 0x2bed0: { next=0x2bed6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x92",6))return 0;
uint32_t value=0x30092u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1093;break;}
case 0x2bed6: { next=0x2bed8;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x2bedeu:next;
slot=1094;break;}
case 0x2bede: { next=0x2bee4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xb9\xb0",6))return 0;
uint32_t target=0x2b9b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bee4u);
next=target;
slot=1095;break;}
case 0x2bee4: { next=0x2beea;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x06",6))return 0;
uint32_t value=0x20006u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1096;break;}
case 0x2beea: { next=0x2bef0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x72",6))return 0;
uint32_t target=0x28172u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bef0u);
next=target;
slot=1097;break;}
case 0x2bef0: { next=0x2bef4;
if(memcmp(g_rom+pc,"\x60\x00\x19\x7e",4))return 0;
next=(1)?0x2d870u:next;
slot=1098;break;}
case 0x2c132: { next=0x2c138;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c138u);
next=target;
slot=1099;break;}
case 0x2c138: { next=0x2c13c;
if(memcmp(g_rom+pc,"\x64\x00\x00\x94",4))return 0;
next=((g_cpu.SR&1)==0)?0x2c1ceu:next;
slot=1100;break;}
case 0x2c1ce: { next=0x2c1d0;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1101;break;}
case 0x2c1d0: { next=0x2c1d2;
if(memcmp(g_rom+pc,"\x72\x0e",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[1],4);
slot=1102;break;}
case 0x2c1d2: { next=0x2c1d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c1d8u);
next=target;
slot=1103;break;}
case 0x2c1d8: { next=0x2c1de;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x24",6))return 0;
uint32_t value=0x30024u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1104;break;}
case 0x2c1de: { next=0x2c1e2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2c1eeu;
slot=1105;break;}
case 0x2c1e2: { next=0x2c1e4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1106;break;}
case 0x2c1e4: { next=0x2c1e8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1107;break;}
case 0x2c1e8: { next=0x2c1ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=1108;break;}
case 0x2c1ee: { next=0x2c1f0;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=1109;break;}
case 0x2c1f0: { next=0x2c1f4;
if(memcmp(g_rom+pc,"\x61\x00\x18\x22",4))return 0;
uint32_t target=0x2da14u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c1f4u);
next=target;
slot=1110;break;}
case 0x2c1f4: { next=0x2c1f8;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1111;break;}
case 0x2c1f8: { next=0x2c1fc;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x09",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<9))?0:4);
g_cpu.D[0]|=(1u<<9);
slot=1112;break;}
case 0x2c1fc: { next=0x2c200;
if(memcmp(g_rom+pc,"\x35\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=1113;break;}
case 0x2c200: { next=0x2c202;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1114;break;}
case 0x2c202: { next=0x2c204;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=1115;break;}
case 0x2c204: { next=0x2c206;
if(memcmp(g_rom+pc,"\x72\xe7",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe7;
render_nz(g_cpu.D[1],4);
slot=1116;break;}
case 0x2c206: { next=0x2c20c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c20cu);
next=target;
slot=1117;break;}
case 0x2c20c: { next=0x2c216;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xc2\x44\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2c244u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1118;break;}
case 0x2c216: { next=0x2c21a;
if(memcmp(g_rom+pc,"\x61\x00\x16\xec",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c21au);
next=target;
slot=1119;break;}
case 0x2c21a: { next=0x2c21c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1120;break;}
case 0x2c21c: { next=0x2c220;
if(memcmp(g_rom+pc,"\x61\x00\x18\x6a",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c220u);
next=target;
slot=1121;break;}
case 0x2c220: { next=0x2c224;
if(memcmp(g_rom+pc,"\x61\x00\x18\x38",4))return 0;
uint32_t target=0x2da5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c224u);
next=target;
slot=1122;break;}
case 0x2c224: { next=0x2c226;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1123;break;}
case 0x2c226: { next=0x2c22a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2c236u;
slot=1124;break;}
case 0x2c22a: { next=0x2c22c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1125;break;}
case 0x2c22c: { next=0x2c230;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1126;break;}
case 0x2c230: { next=0x2c236;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1127;break;}
case 0x2c236: { next=0x2c23c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c23cu);
next=target;
slot=1128;break;}
case 0x2c23c: { next=0x2c23e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1129;break;}
case 0x2c23e: { next=0x2c244;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1130;break;}
case 0x2c244: { next=0x2c248;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1131;break;}
case 0x2c248: { next=0x2c24e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c24eu);
next=target;
slot=1132;break;}
case 0x2c24e: { next=0x2c254;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1133;break;}
case 0x2c254: { next=0x2c256;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1134;break;}
case 0x2c256: { next=0x2c25a;
if(memcmp(g_rom+pc,"\x61\x00\x16\x6e",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c25au);
next=target;
slot=1135;break;}
case 0x2c25a: { next=0x2c25e;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x11",4))return 0;
uint32_t value=0x11u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1136;break;}
case 0x2c25e: { next=0x2c262;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2c26eu;
slot=1137;break;}
case 0x2c262: { next=0x2c264;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1138;break;}
case 0x2c264: { next=0x2c268;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1139;break;}
case 0x2c268: { next=0x2c26e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=1140;break;}
case 0x2c26e: { next=0x2c272;
if(memcmp(g_rom+pc,"\x34\x68\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1141;break;}
case 0x2c272: { next=0x2c276;
if(memcmp(g_rom+pc,"\x36\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1142;break;}
case 0x2c276: { next=0x2c27a;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=1143;break;}
case 0x2c27a: { next=0x2c27c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1144;break;}
case 0x2c27c: { next=0x2c282;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c282u);
next=target;
slot=1145;break;}
case 0x2c282: { next=0x2c286;
if(memcmp(g_rom+pc,"\x60\x00\x15\xec",4))return 0;
next=(1)?0x2d870u:next;
slot=1146;break;}
case 0x2d4ca: { next=0x2d4cc;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1147;break;}
case 0x2d4cc: { next=0x2d4ce;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=1148;break;}
case 0x2d4ce: { next=0x2d4d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d4d4u);
next=target;
slot=1149;break;}
case 0x2d4d4: { next=0x2d4d6;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1150;break;}
case 0x2d4d6: { next=0x2d4da;
if(memcmp(g_rom+pc,"\x61\x00\x05\xb0",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d4dau);
next=target;
slot=1151;break;}
case 0x2d4da: { next=0x2d4de;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1152;break;}
case 0x2d4de: { next=0x2d4e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d4e4u);
next=target;
slot=1153;break;}
case 0x2d4e4: { next=0x2d4e6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1154;break;}
case 0x2d4e6: { next=0x2d4ea;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2d4f6u;
slot=1155;break;}
case 0x2d4ea: { next=0x2d4ec;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1156;break;}
case 0x2d4ec: { next=0x2d4f0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1157;break;}
case 0x2d4f0: { next=0x2d4f6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1158;break;}
case 0x2d4f6: { next=0x2d500;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xd5\x0a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2d50au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1159;break;}
case 0x2d500: { next=0x2d504;
if(memcmp(g_rom+pc,"\x61\x00\x04\x02",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d504u);
next=target;
slot=1160;break;}
case 0x2d504: { next=0x2d506;
if(memcmp(g_rom+pc,"\x72\x23",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x23;
render_nz(g_cpu.D[1],4);
slot=1161;break;}
case 0x2d506: { next=0x2d50a;
if(memcmp(g_rom+pc,"\x60\x00\x03\xde",4))return 0;
next=(1)?0x2d8e6u:next;
slot=1162;break;}
case 0x2d50a: { next=0x2d50c;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=1163;break;}
case 0x2d50c: { next=0x2d510;
if(memcmp(g_rom+pc,"\x61\x00\x04\xae",4))return 0;
uint32_t target=0x2d9bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d510u);
next=target;
slot=1164;break;}
case 0x2d510: { next=0x2d512;
if(memcmp(g_rom+pc,"\x64\x06",2))return 0;
next=((g_cpu.SR&1)==0)?0x2d518u:next;
slot=1165;break;}
case 0x2d518: { next=0x2d51c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1166;break;}
case 0x2d51c: { next=0x2d522;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d522u);
next=target;
slot=1167;break;}
case 0x2d522: { next=0x2d528;
if(memcmp(g_rom+pc,"\x31\x7c\x02\x00\x00\x20",6))return 0;
uint32_t value=0x200u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (32)),(uint16_t)(value));
render_nz(value,2);
slot=1168;break;}
case 0x2d528: { next=0x2d52e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1169;break;}
case 0x2d52e: { next=0x2d530;
if(memcmp(g_rom+pc,"\x74\x03",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[2],4);
slot=1170;break;}
case 0x2d530: { next=0x2d532;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=1171;break;}
case 0x2d532: { next=0x2d536;
if(memcmp(g_rom+pc,"\x61\x00\x03\x92",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d536u);
next=target;
slot=1172;break;}
case 0x2d536: { next=0x2d53a;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x12",4))return 0;
uint32_t value=0x12u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1173;break;}
case 0x2d53a: { next=0x2d53e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2d54au;
slot=1174;break;}
case 0x2d53e: { next=0x2d540;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1175;break;}
case 0x2d540: { next=0x2d544;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1176;break;}
case 0x2d544: { next=0x2d54a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=1177;break;}
case 0x2d54a: { next=0x2d550;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d550u);
next=target;
slot=1178;break;}
case 0x2d550: { next=0x2d552;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=1179;break;}
case 0x2d552: { next=0x2d554;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1180;break;}
case 0x2d554: { next=0x2d55a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d55au);
next=target;
slot=1181;break;}
case 0x2d55a: { next=0x2d55c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1182;break;}
case 0x2d55c: { next=0x2d562;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d562u);
next=target;
slot=1183;break;}
case 0x2d562: { next=0x2d568;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x02",6))return 0;
uint32_t value=0x10002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1184;break;}
case 0x2d568: { next=0x2d56e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x72",6))return 0;
uint32_t target=0x28172u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d56eu);
next=target;
slot=1185;break;}
case 0x2d56e: { next=0x2d572;
if(memcmp(g_rom+pc,"\x61\x00\x03\xca",4))return 0;
uint32_t target=0x2d93au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d572u);
next=target;
slot=1186;break;}
case 0x2d572: { next=0x2d578;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1187;break;}
case 0x2d578: { next=0x2d57a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1188;break;}
case 0x2d57a: { next=0x2d57e;
if(memcmp(g_rom+pc,"\x61\x00\x03\x4a",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d57eu);
next=target;
slot=1189;break;}
case 0x2d57e: { next=0x2d582;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1190;break;}
case 0x2d582: { next=0x2d588;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d588u);
next=target;
slot=1191;break;}
case 0x2d588: { next=0x2d58a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1192;break;}
case 0x2d58a: { next=0x2d58e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2d59au;
slot=1193;break;}
case 0x2d58e: { next=0x2d590;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1194;break;}
case 0x2d590: { next=0x2d594;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1195;break;}
case 0x2d594: { next=0x2d59a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1196;break;}
case 0x2d59a: { next=0x2d59e;
if(memcmp(g_rom+pc,"\x60\x00\x02\xd4",4))return 0;
next=(1)?0x2d870u:next;
slot=1197;break;}
case 0x2d68e: { next=0x2d690;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1198;break;}
case 0x2d690: { next=0x2d694;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=1199;break;}
case 0x2d694: { next=0x2d69a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d69au);
next=target;
slot=1200;break;}
case 0x2d69a: { next=0x2d69c;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1201;break;}
case 0x2d69c: { next=0x2d6a0;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1202;break;}
case 0x2d6a0: { next=0x2d6a4;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1203;break;}
case 0x2d6a4: { next=0x2d6aa;
if(memcmp(g_rom+pc,"\x35\x68\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
m68k_write16((uint32_t)(g_cpu.A[2] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1204;break;}
case 0x2d6aa: { next=0x2d6b0;
if(memcmp(g_rom+pc,"\x35\x68\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1205;break;}
case 0x2d6b0: { next=0x2d6b4;
if(memcmp(g_rom+pc,"\x2b\x4a\x00\x32",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=1206;break;}
case 0x2d6b4: { next=0x2d6b6;
if(memcmp(g_rom+pc,"\x70\x51",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x51;
render_nz(g_cpu.D[0],4);
slot=1207;break;}
case 0x2d6b6: { next=0x2d6ba;
if(memcmp(g_rom+pc,"\x25\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=1208;break;}
case 0x2d6ba: { next=0x2d6c0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\xd6\xea",6))return 0;
uint32_t value=0x2d6eau & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1209;break;}
case 0x2d6c0: { next=0x2d6c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d6c6u);
next=target;
slot=1210;break;}
case 0x2d6c6: { next=0x2d6ca;
if(memcmp(g_rom+pc,"\x32\x28\x00\x2c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (44)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1211;break;}
case 0x2d6ca: { next=0x2d6ce;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1212;break;}
case 0x2d6ce: { next=0x2d6d0;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2d6d4u:next;
slot=1213;break;}
case 0x2d6d0: { next=0x2d6d2;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1214;break;}
case 0x2d6d2: { next=0x2d6d4;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=1215;break;}
case 0x2d6d4: { next=0x2d6d8;
if(memcmp(g_rom+pc,"\x35\x40\x00\x2c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=1216;break;}
case 0x2d6d8: { next=0x2d6da;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1217;break;}
case 0x2d6da: { next=0x2d6e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d6e0u);
next=target;
slot=1218;break;}
case 0x2d6e0: { next=0x2d6e2;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1219;break;}
case 0x2d6e2: { next=0x2d6e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xb3\x5a",6))return 0;
uint32_t target=0xb35au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d6e8u);
next=target;
slot=1220;break;}
case 0x2d6e8: { next=0x2d6ea;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1221;break;}
case 0x2d74e: { next=0x2d750;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=1222;break;}
case 0x2d8e6: { next=0x2d8ec;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x04\x00\x3e",6))return 0;
uint32_t value=0x604u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1223;break;}
case 0x2d8ec: { next=0x2d8ee;
if(memcmp(g_rom+pc,"\x20\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1224;break;}
case 0x2d8ee: { next=0x2d8f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d8f4u);
next=target;
slot=1225;break;}
case 0x2d8f4: { next=0x2d8f6;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1226;break;}
case 0x2d8f6: { next=0x2d8f8;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1227;break;}
case 0x2d8f8: { next=0x2d8fe;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1228;break;}
case 0x2d8fe: { next=0x2d900;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1229;break;}
case 0x2d900: { next=0x2d904;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1230;break;}
case 0x2d93a: { next=0x2d940;
if(memcmp(g_rom+pc,"\x3b\x7c\x05\x00\x00\x3e",6))return 0;
uint32_t value=0x500u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1231;break;}
case 0x2d940: { next=0x2d942;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1232;break;}
case 0x2d9e4: { next=0x2d9ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d9eau);
next=target;
slot=1233;break;}
case 0x2d9ea: { next=0x2d9ee;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=1234;break;}
case 0x2d9ee: { next=0x2d9f0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1235;break;}
case 0x2da14: { next=0x2da18;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x40",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[7]=base;
slot=1236;break;}
case 0x2da18: { next=0x2da1a;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1237;break;}
case 0x2da1a: { next=0x2da1e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1238;break;}
case 0x2da1e: { next=0x2da24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2da24u);
next=target;
slot=1239;break;}
case 0x2da24: { next=0x2da26;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1240;break;}
case 0x2da26: { next=0x2da28;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1241;break;}
case 0x2da28: { next=0x2da2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd6\x8e",6))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2da2eu);
next=target;
slot=1242;break;}
case 0x2da2e: { next=0x2da30;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1243;break;}
case 0x2da30: { next=0x2da36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2da36u);
next=target;
slot=1244;break;}
case 0x2da36: { next=0x2da3a;
if(memcmp(g_rom+pc,"\x4c\xdf\x02\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1245;break;}
case 0x2da3a: { next=0x2da3c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1246;break;}
case 0x2da5a: { next=0x2da60;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x04",6))return 0;
uint32_t value=0x604u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1247;break;}
case 0x2da60: { next=0x2da64;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1248;break;}
case 0x2da64: { next=0x2da66;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1249;break;}
case 0x2da66: { next=0x2da6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x04",6))return 0;
uint32_t target=0x2da04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2da6cu);
next=target;
slot=1250;break;}
case 0x2da6c: { next=0x2da70;
if(memcmp(g_rom+pc,"\x65\x00\xff\x70",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2d9deu:next;
slot=1251;break;}
case 0x2da70: { next=0x2da74;
if(memcmp(g_rom+pc,"\x48\xe7\xe0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1252;break;}
case 0x2da74: { next=0x2da7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\x36",6))return 0;
uint32_t target=0x2d836u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2da7au);
next=target;
slot=1253;break;}
case 0x2da7a: { next=0x2da7e;
if(memcmp(g_rom+pc,"\x65\x00\xff\x58",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2d9d4u:next;
slot=1254;break;}
case 0x2da7e: { next=0x2da82;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x07",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1255;break;}
case 0x2da82: { next=0x2da88;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\x84\x58",6))return 0;
next=0x48458u;
slot=1256;break;}
case 0x2e7f8: { next=0x2e7fe;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x11",6))return 0;
uint32_t value=0x211u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1257;break;}
case 0x2e7fe: { next=0x2e804;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e804u);
next=target;
slot=1258;break;}
case 0x2e804: { next=0x2e808;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1259;break;}
case 0x2e808: { next=0x2e80c;
if(memcmp(g_rom+pc,"\x61\x00\x1f\x4a",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e80cu);
next=target;
slot=1260;break;}
case 0x2e80c: { next=0x2e812;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e812u);
next=target;
slot=1261;break;}
case 0x2e812: { next=0x2e814;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1262;break;}
case 0x2e814: { next=0x2e81a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e81au);
next=target;
slot=1263;break;}
case 0x2e81a: { next=0x2e820;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0c\x00\x00",6))return 0;
uint32_t value=0xc0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1264;break;}
case 0x2e820: { next=0x2e826;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e826u);
next=target;
slot=1265;break;}
case 0x2e826: { next=0x2e82c;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1266;break;}
case 0x2e82c: { next=0x2e830;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1267;break;}
case 0x2e830: { next=0x2e836;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x24\x00",6))return 0;
uint32_t value=0x2400u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1268;break;}
case 0x2e836: { next=0x2e83a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1269;break;}
case 0x2e83a: { next=0x2e840;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e840u);
next=target;
slot=1270;break;}
case 0x2e840: { next=0x2e842;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1271;break;}
case 0x2e842: { next=0x2e846;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1272;break;}
case 0x2e846: { next=0x2e848;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1273;break;}
case 0x2e848: { next=0x2e84e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e84eu);
next=target;
slot=1274;break;}
case 0x2e84e: { next=0x2e854;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e854u);
next=target;
slot=1275;break;}
case 0x2e854: { next=0x2e858;
if(memcmp(g_rom+pc,"\x61\x00\x02\x2c",4))return 0;
uint32_t target=0x2ea82u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e858u);
next=target;
slot=1276;break;}
case 0x2e858: { next=0x2e85e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e85eu);
next=target;
slot=1277;break;}
case 0x2e85e: { next=0x2e860;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2e86au:next;
slot=1278;break;}
case 0x2e860: { next=0x2e862;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=1279;break;}
case 0x2e862: { next=0x2e868;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e868u);
next=target;
slot=1280;break;}
case 0x2e868: { next=0x2e86a;
if(memcmp(g_rom+pc,"\x65\x1e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2e888u:next;
slot=1281;break;}
case 0x2e86a: { next=0x2e86e;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1282;break;}
case 0x2e86e: { next=0x2e872;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1283;break;}
case 0x2e872: { next=0x2e874;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1284;break;}
case 0x2e874: { next=0x2e878;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xd0",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2e846u:next;
slot=1285;break;}
case 0x2e888: { next=0x2e88e;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=1286;break;}
case 0x2e88e: { next=0x2e892;
if(memcmp(g_rom+pc,"\x66\x00\x01\x1a",4))return 0;
next=((g_cpu.SR&4)==0)?0x2e9aau:next;
slot=1287;break;}
case 0x2e892: { next=0x2e898;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x61\xc4",6))return 0;
uint32_t target=0x161c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e898u);
next=target;
slot=1288;break;}
case 0x2e898: { next=0x2e89c;
if(memcmp(g_rom+pc,"\x0c\x45\x00\xe0",4))return 0;
uint32_t b=0xe0u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1289;break;}
case 0x2e89c: { next=0x2e89e;
if(memcmp(g_rom+pc,"\x62\x06",2))return 0;
next=((g_cpu.SR&5)==0)?0x2e8a4u:next;
slot=1290;break;}
case 0x2e8a4: { next=0x2e8a6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1291;break;}
case 0x2e8a6: { next=0x2e8ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8acu);
next=target;
slot=1292;break;}
case 0x2e8ac: { next=0x2e8b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x76",6))return 0;
uint32_t target=0x29876u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8b2u);
next=target;
slot=1293;break;}
case 0x2e8b2: { next=0x2e8b4;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1294;break;}
case 0x2e8b4: { next=0x2e8ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8bau);
next=target;
slot=1295;break;}
case 0x2e8ba: { next=0x2e8c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8c0u);
next=target;
slot=1296;break;}
case 0x2e8c0: { next=0x2e8c4;
if(memcmp(g_rom+pc,"\x61\x00\x01\xd2",4))return 0;
uint32_t target=0x2ea94u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8c4u);
next=target;
slot=1297;break;}
case 0x2e8c4: { next=0x2e8ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x9e",6))return 0;
uint32_t target=0x28c9eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8cau);
next=target;
slot=1298;break;}
case 0x2e8ca: { next=0x2e8ce;
if(memcmp(g_rom+pc,"\x0c\x45\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1299;break;}
case 0x2e8ce: { next=0x2e8d0;
if(memcmp(g_rom+pc,"\x65\x0e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2e8deu:next;
slot=1300;break;}
case 0x2e8d0: { next=0x2e8d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8d6u);
next=target;
slot=1301;break;}
case 0x2e8d6: { next=0x2e8da;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1302;break;}
case 0x2e8da: { next=0x2e8de;
if(memcmp(g_rom+pc,"\x65\x00\xff\xd6",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2e8b2u:next;
slot=1303;break;}
case 0x2e8de: { next=0x2e8e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x5c",6))return 0;
uint32_t target=0x2975cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8e4u);
next=target;
slot=1304;break;}
case 0x2e8e4: { next=0x2e8ea;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x01\x00\x1e",6))return 0;
uint32_t value=0x1001eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1305;break;}
case 0x2e8ea: { next=0x2e8f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\xb6",6))return 0;
uint32_t target=0x1bfb6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8f0u);
next=target;
slot=1306;break;}
case 0x2e8f0: { next=0x2e8f6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\xea\x12",6))return 0;
uint32_t value=0x2ea12u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1307;break;}
case 0x2e8f6: { next=0x2e8fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x4c",6))return 0;
uint32_t target=0x2994cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8fcu);
next=target;
slot=1308;break;}
case 0x2e8fc: { next=0x2e8fe;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1309;break;}
case 0x2e8fe: { next=0x2e900;
if(memcmp(g_rom+pc,"\x48\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)((uint32_t)(int32_t)(int8_t)value);
render_nz(g_cpu.D[0],2);
slot=1310;break;}
case 0x2e900: { next=0x2e902;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1311;break;}
case 0x2e902: { next=0x2e904;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=1312;break;}
case 0x2e904: { next=0x2e90a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x98",6))return 0;
uint32_t target=0x29898u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e90au);
next=target;
slot=1313;break;}
case 0x2e90a: { next=0x2e910;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e910u);
next=target;
slot=1314;break;}
case 0x2e910: { next=0x2e916;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e916u);
next=target;
slot=1315;break;}
case 0x2e916: { next=0x2e91c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x76",6))return 0;
uint32_t target=0x29876u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e91cu);
next=target;
slot=1316;break;}
case 0x2e91c: { next=0x2e920;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x45",4))return 0;
uint32_t value=0x45u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1317;break;}
case 0x2e920: { next=0x2e926;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x24",6))return 0;
uint32_t target=0x29924u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e926u);
next=target;
slot=1318;break;}
case 0x2e926: { next=0x2e928;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1319;break;}
case 0x2e928: { next=0x2e92c;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=1320;break;}
case 0x2e92c: { next=0x2e930;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1321;break;}
case 0x2e930: { next=0x2e934;
if(memcmp(g_rom+pc,"\x61\x00\x1e\x22",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e934u);
next=target;
slot=1322;break;}
case 0x2e934: { next=0x2e93a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e93au);
next=target;
slot=1323;break;}
case 0x2e93a: { next=0x2e93c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1324;break;}
case 0x2e93c: { next=0x2e942;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e942u);
next=target;
slot=1325;break;}
case 0x2e942: { next=0x2e948;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xfe",6))return 0;
uint32_t target=0x280feu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e948u);
next=target;
slot=1326;break;}
case 0x2e948: { next=0x2e94a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1327;break;}
case 0x2e94a: { next=0x2e94e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e95au;
slot=1328;break;}
case 0x2e94e: { next=0x2e950;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1329;break;}
case 0x2e950: { next=0x2e954;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1330;break;}
case 0x2e954: { next=0x2e95a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=1331;break;}
case 0x2e95a: { next=0x2e964;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x43\x32\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x24332u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1332;break;}
case 0x2e964: { next=0x2e96a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x6e",6))return 0;
uint32_t target=0x2986eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e96au);
next=target;
slot=1333;break;}
case 0x2e96a: { next=0x2e96e;
if(memcmp(g_rom+pc,"\x2d\x8b\x08\x0c",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1334;break;}
case 0x2e96e: { next=0x2e974;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e974u);
next=target;
slot=1335;break;}
case 0x2e974: { next=0x2e976;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1336;break;}
case 0x2e976: { next=0x2e97c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e97cu);
next=target;
slot=1337;break;}
case 0x2e97c: { next=0x2e97e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1338;break;}
case 0x2e97e: { next=0x2e982;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e98eu;
slot=1339;break;}
case 0x2e982: { next=0x2e984;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1340;break;}
case 0x2e984: { next=0x2e988;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1341;break;}
case 0x2e988: { next=0x2e98e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1342;break;}
case 0x2e98e: { next=0x2e992;
if(memcmp(g_rom+pc,"\x60\x00\x1d\xdc",4))return 0;
next=(1)?0x3076cu:next;
slot=1343;break;}
case 0x2ea82: { next=0x2ea86;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1344;break;}
case 0x2ea86: { next=0x2ea88;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1345;break;}
case 0x2ea88: { next=0x2ea8a;
if(memcmp(g_rom+pc,"\xec\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<6;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=1346;break;}
case 0x2ea8a: { next=0x2ea8c;
if(memcmp(g_rom+pc,"\x90\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=1347;break;}
case 0x2ea8c: { next=0x2ea92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ea92u);
next=target;
slot=1348;break;}
case 0x2ea92: { next=0x2ea94;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1349;break;}
case 0x2ea94: { next=0x2ea98;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1350;break;}
case 0x2ea98: { next=0x2ea9c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1351;break;}
case 0x2ea9c: { next=0x2ea9e;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1352;break;}
case 0x2ea9e: { next=0x2eaa0;
if(memcmp(g_rom+pc,"\x6d\x12",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2eab2u:next;
slot=1353;break;}
case 0x2eab2: { next=0x2eab4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1354;break;}
case 0x2eeb2: { next=0x2eeb8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x0e",6))return 0;
uint32_t value=0x20eu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1355;break;}
case 0x2eeb8: { next=0x2eebe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eebeu);
next=target;
slot=1356;break;}
case 0x2eebe: { next=0x2eec0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1357;break;}
case 0x2eec0: { next=0x2eec6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eec6u);
next=target;
slot=1358;break;}
case 0x2eec6: { next=0x2eec8;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1359;break;}
case 0x2eec8: { next=0x2eece;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eeceu);
next=target;
slot=1360;break;}
case 0x2eece: { next=0x2eed4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1361;break;}
case 0x2eed4: { next=0x2eeda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eedau);
next=target;
slot=1362;break;}
case 0x2eeda: { next=0x2eee0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eee0u);
next=target;
slot=1363;break;}
case 0x2eee0: { next=0x2eee6;
if(memcmp(g_rom+pc,"\x04\x83\x00\x00\x00\x0a",6))return 0;
uint32_t b=0xau & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[3]=value;
slot=1364;break;}
case 0x2eee6: { next=0x2eee8;
if(memcmp(g_rom+pc,"\x6e\x02",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x2eeeau:next;
slot=1365;break;}
case 0x2eeea: { next=0x2eeec;
if(memcmp(g_rom+pc,"\x72\x0a",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[1],4);
slot=1366;break;}
case 0x2eeec: { next=0x2eeee;
if(memcmp(g_rom+pc,"\x87\xc1",2))return 0;
uint32_t divisor=g_cpu.D[1] & 0xffffu;
if(!divisor)return 0;
int64_t dividend=(int32_t)g_cpu.D[3];
int64_t denominator=(int16_t)divisor;
int64_t quotient=dividend/denominator;
if(quotient < -32768 || quotient > 32767){g_cpu.SR=(g_cpu.SR&~15u)|10u;}else{
 int64_t remainder=dividend%denominator;
 g_cpu.D[3]=((uint32_t)quotient&65535u)|(((uint32_t)remainder&65535u)<<16);
 g_cpu.SR=(g_cpu.SR&~15u)|(quotient<0?8u:0u)|(quotient==0?4u:0u);
}
slot=1367;break;}
case 0x2eeee: { next=0x2eef4;
if(memcmp(g_rom+pc,"\x02\x83\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[3]=value;
render_nz(value,4);
slot=1368;break;}
case 0x2eef4: { next=0x2eef6;
if(memcmp(g_rom+pc,"\x6e\x02",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x2eef8u:next;
slot=1369;break;}
case 0x2eef8: { next=0x2eefa;
if(memcmp(g_rom+pc,"\x26\x43",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
g_cpu.A[3]=value;
slot=1370;break;}
case 0x2eefa: { next=0x2ef00;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x20\x00",6))return 0;
uint32_t value=0x2000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1371;break;}
case 0x2ef00: { next=0x2ef02;
if(memcmp(g_rom+pc,"\x83\xc3",2))return 0;
uint32_t divisor=g_cpu.D[3] & 0xffffu;
if(!divisor)return 0;
int64_t dividend=(int32_t)g_cpu.D[1];
int64_t denominator=(int16_t)divisor;
int64_t quotient=dividend/denominator;
if(quotient < -32768 || quotient > 32767){g_cpu.SR=(g_cpu.SR&~15u)|10u;}else{
 int64_t remainder=dividend%denominator;
 g_cpu.D[1]=((uint32_t)quotient&65535u)|(((uint32_t)remainder&65535u)<<16);
 g_cpu.SR=(g_cpu.SR&~15u)|(quotient<0?8u:0u)|(quotient==0?4u:0u);
}
slot=1372;break;}
case 0x2ef02: { next=0x2ef08;
if(memcmp(g_rom+pc,"\x02\x81\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1373;break;}
case 0x2ef08: { next=0x2ef0a;
if(memcmp(g_rom+pc,"\xe1\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<8;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=1374;break;}
case 0x2ef0a: { next=0x2ef10;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x04\x00\x00",6))return 0;
uint32_t b=0x40000u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1375;break;}
case 0x2ef10: { next=0x2ef12;
if(memcmp(g_rom+pc,"\x63\x06",2))return 0;
next=((g_cpu.SR&5)!=0)?0x2ef18u:next;
slot=1376;break;}
case 0x2ef18: { next=0x2ef1a;
if(memcmp(g_rom+pc,"\x44\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[1]=value;
slot=1377;break;}
case 0x2ef1a: { next=0x2ef1e;
if(memcmp(g_rom+pc,"\x21\x41\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1378;break;}
case 0x2ef1e: { next=0x2ef22;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1379;break;}
case 0x2ef22: { next=0x2ef26;
if(memcmp(g_rom+pc,"\x61\x00\x18\x30",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ef26u);
next=target;
slot=1380;break;}
case 0x2ef26: { next=0x2ef28;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1381;break;}
case 0x2ef28: { next=0x2ef2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ef2eu);
next=target;
slot=1382;break;}
case 0x2ef2e: { next=0x2ef32;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1383;break;}
case 0x2ef32: { next=0x2ef34;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1384;break;}
case 0x2ef34: { next=0x2ef3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ef3au);
next=target;
slot=1385;break;}
case 0x2ef3a: { next=0x2ef3c;
if(memcmp(g_rom+pc,"\x53\x8a",2))return 0;
g_cpu.A[2]-=1;
slot=1386;break;}
case 0x2ef3c: { next=0x2ef3e;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1387;break;}
case 0x2ef3e: { next=0x2ef40;
if(memcmp(g_rom+pc,"\x66\x0e",2))return 0;
next=((g_cpu.SR&4)==0)?0x2ef4eu:next;
slot=1388;break;}
case 0x2ef40: { next=0x2ef44;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1389;break;}
case 0x2ef44: { next=0x2ef46;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=1390;break;}
case 0x2ef46: { next=0x2ef4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ef4cu);
next=target;
slot=1391;break;}
case 0x2ef4c: { next=0x2ef4e;
if(memcmp(g_rom+pc,"\x65\x50",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2ef9eu:next;
slot=1392;break;}
case 0x2ef4e: { next=0x2ef54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ef54u);
next=target;
slot=1393;break;}
case 0x2ef54: { next=0x2ef56;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1394;break;}
case 0x2ef56: { next=0x2ef58;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1395;break;}
case 0x2ef58: { next=0x2ef5c;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd8",4))return 0;
next=((g_cpu.SR&4)==0)?0x2ef32u:next;
slot=1396;break;}
case 0x2ef9e: { next=0x2efa4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x03\x06",6))return 0;
uint32_t value=0x306u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1397;break;}
case 0x2efa4: { next=0x2efa8;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1398;break;}
case 0x2efa8: { next=0x2efae;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=1399;break;}
case 0x2efae: { next=0x2efb0;
if(memcmp(g_rom+pc,"\x66\x12",2))return 0;
next=((g_cpu.SR&4)==0)?0x2efc2u:next;
slot=1400;break;}
case 0x2efb0: { next=0x2efb4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2efc0u;
slot=1401;break;}
case 0x2efb4: { next=0x2efb6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1402;break;}
case 0x2efb6: { next=0x2efba;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1403;break;}
case 0x2efba: { next=0x2efc0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xef\xfc",6))return 0;
next=0x2effcu;
slot=1404;break;}
case 0x2efc0: { next=0x2efc2;
if(memcmp(g_rom+pc,"\x60\x36",2))return 0;
next=(1)?0x2eff8u:next;
slot=1405;break;}
case 0x2eff8: { next=0x2effc;
if(memcmp(g_rom+pc,"\x60\x00\x17\x60",4))return 0;
next=(1)?0x3075au:next;
slot=1406;break;}
case 0x2effc: { next=0x2f002;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x06\x12",6))return 0;
uint32_t value=0x612u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1407;break;}
case 0x2f002: { next=0x2f006;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1408;break;}
case 0x2f006: { next=0x2f00c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f00cu);
next=target;
slot=1409;break;}
case 0x2f00c: { next=0x2f00e;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=1410;break;}
case 0x2f00e: { next=0x2f014;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f014u);
next=target;
slot=1411;break;}
case 0x2f014: { next=0x2f016;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1412;break;}
case 0x2f016: { next=0x2f018;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1413;break;}
case 0x2f018: { next=0x2f01e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=1414;break;}
case 0x2f01e: { next=0x2f024;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=1415;break;}
case 0x2f024: { next=0x2f026;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=1416;break;}
case 0x2f026: { next=0x2f02a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2f036u;
slot=1417;break;}
case 0x2f02a: { next=0x2f02c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1418;break;}
case 0x2f02c: { next=0x2f030;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1419;break;}
case 0x2f030: { next=0x2f036;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=1420;break;}
case 0x2f036: { next=0x2f03a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1421;break;}
case 0x2f03a: { next=0x2f040;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f040u);
next=target;
slot=1422;break;}
case 0x2f040: { next=0x2f042;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1423;break;}
case 0x2f042: { next=0x2f048;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1424;break;}
case 0x302f4: { next=0x302fa;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x05",6))return 0;
uint32_t value=0x205u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1425;break;}
case 0x302fa: { next=0x302fe;
if(memcmp(g_rom+pc,"\x61\x00\x04\x6a",4))return 0;
uint32_t target=0x30766u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x302feu);
next=target;
slot=1426;break;}
case 0x302fe: { next=0x30300;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1427;break;}
case 0x30300: { next=0x30306;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30306u);
next=target;
slot=1428;break;}
case 0x30306: { next=0x3030a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1429;break;}
case 0x3030a: { next=0x3030e;
if(memcmp(g_rom+pc,"\x61\x00\x04\x48",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3030eu);
next=target;
slot=1430;break;}
case 0x3030e: { next=0x30310;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1431;break;}
case 0x30310: { next=0x30316;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x02",6))return 0;
uint32_t value=0x30002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1432;break;}
case 0x30316: { next=0x3031a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30326u;
slot=1433;break;}
case 0x3031a: { next=0x3031c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1434;break;}
case 0x3031c: { next=0x30320;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1435;break;}
case 0x30320: { next=0x30326;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=1436;break;}
case 0x30326: { next=0x3032c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1437;break;}
case 0x3032c: { next=0x3032e;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1438;break;}
case 0x3032e: { next=0x30334;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30334u);
next=target;
slot=1439;break;}
case 0x30334: { next=0x3033a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3033au);
next=target;
slot=1440;break;}
case 0x3033a: { next=0x3033e;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1441;break;}
case 0x3033e: { next=0x30340;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1442;break;}
case 0x30340: { next=0x30346;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30346u);
next=target;
slot=1443;break;}
case 0x30346: { next=0x30348;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=1444;break;}
case 0x30348: { next=0x3034e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3034eu);
next=target;
slot=1445;break;}
case 0x3034e: { next=0x30350;
if(memcmp(g_rom+pc,"\x65\x5a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x303aau:next;
slot=1446;break;}
case 0x30350: { next=0x30352;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=1447;break;}
case 0x30352: { next=0x30354;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1448;break;}
case 0x30354: { next=0x30358;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe8",4))return 0;
next=((g_cpu.SR&4)==0)?0x3033eu:next;
slot=1449;break;}
case 0x303aa: { next=0x303ae;
if(memcmp(g_rom+pc,"\x61\x00\x03\xd0",4))return 0;
uint32_t target=0x3077cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x303aeu);
next=target;
slot=1450;break;}
case 0x303ae: { next=0x303b4;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=1451;break;}
case 0x303b4: { next=0x303b6;
if(memcmp(g_rom+pc,"\x66\x4c",2))return 0;
next=((g_cpu.SR&4)==0)?0x30402u:next;
slot=1452;break;}
case 0x303b6: { next=0x303ba;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1453;break;}
case 0x303ba: { next=0x303bc;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x303beu:next;
slot=1454;break;}
case 0x303bc: { next=0x303be;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=1455;break;}
case 0x303be: { next=0x303c4;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x04\x00\x00",6))return 0;
uint32_t b=0x40000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1456;break;}
case 0x303c4: { next=0x303c6;
if(memcmp(g_rom+pc,"\x65\x0c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x303d2u:next;
slot=1457;break;}
case 0x303c6: { next=0x303cc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1458;break;}
case 0x303cc: { next=0x303d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x303d2u);
next=target;
slot=1459;break;}
case 0x303d2: { next=0x303d4;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=1460;break;}
case 0x303d4: { next=0x303da;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\xf5\x00",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=1461;break;}
case 0x303da: { next=0x303dc;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1462;break;}
case 0x303dc: { next=0x303e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x303e2u);
next=target;
slot=1463;break;}
case 0x303e2: { next=0x303e6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1464;break;}
case 0x303e6: { next=0x303ec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x303ecu);
next=target;
slot=1465;break;}
case 0x303ec: { next=0x303ee;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1466;break;}
case 0x303ee: { next=0x303f2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x303feu;
slot=1467;break;}
case 0x303f2: { next=0x303f4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1468;break;}
case 0x303f4: { next=0x303f8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1469;break;}
case 0x303f8: { next=0x303fe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1470;break;}
case 0x303fe: { next=0x30402;
if(memcmp(g_rom+pc,"\x60\x00\x03\x6c",4))return 0;
next=(1)?0x3076cu:next;
slot=1471;break;}
case 0x30754: { next=0x3075a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x47\x7e",6))return 0;
next=0x1477eu;
slot=1472;break;}
case 0x3075a: { next=0x30760;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=1473;break;}
case 0x30766: { next=0x3076c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf1\x94",6))return 0;
next=0x1f194u;
slot=1474;break;}
case 0x3076c: { next=0x3076e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=1475;break;}
case 0x3076e: { next=0x30770;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=1476;break;}
case 0x30770: { next=0x30776;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1477;break;}
case 0x30776: { next=0x30778;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=1478;break;}
case 0x30778: { next=0x3077c;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=1479;break;}
case 0x3077c: { next=0x3077e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=1480;break;}
case 0x3077e: { next=0x30782;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1481;break;}
case 0x30782: { next=0x30784;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1482;break;}
case 0x31eb0: { next=0x31eb6;
if(memcmp(g_rom+pc,"\x20\x3c\x07\x08\x08\x08",6))return 0;
uint32_t value=0x7080808u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1483;break;}
case 0x31eb6: { next=0x31ebc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\xe4",6))return 0;
uint32_t target=0x2d9e4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31ebcu);
next=target;
slot=1484;break;}
case 0x31ebc: { next=0x31ebe;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1485;break;}
case 0x31ebe: { next=0x31ec4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31ec4u);
next=target;
slot=1486;break;}
case 0x31ec4: { next=0x31ec8;
if(memcmp(g_rom+pc,"\x38\x2a\x00\x42",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (66)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1487;break;}
case 0x31ec8: { next=0x31ecc;
if(memcmp(g_rom+pc,"\x08\x04\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=1488;break;}
case 0x31ecc: { next=0x31ed0;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&4)==0)?0x31eb0u:next;
slot=1489;break;}
case 0x31ed0: { next=0x31ed4;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1490;break;}
case 0x31ed4: { next=0x31ed8;
if(memcmp(g_rom+pc,"\x32\x3c\x0e\xee",4))return 0;
uint32_t value=0xeeeu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1491;break;}
case 0x31ed8: { next=0x31edc;
if(memcmp(g_rom+pc,"\x61\x00\x00\x98",4))return 0;
uint32_t target=0x31f72u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31edcu);
next=target;
slot=1492;break;}
case 0x31edc: { next=0x31ee2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1f\x30",6))return 0;
uint32_t target=0x31f30u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31ee2u);
next=target;
slot=1493;break;}
case 0x31ee2: { next=0x31ee6;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1494;break;}
case 0x31ee6: { next=0x31eea;
if(memcmp(g_rom+pc,"\x61\x00\x00\x8a",4))return 0;
uint32_t target=0x31f72u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31eeau);
next=target;
slot=1495;break;}
case 0x31eea: { next=0x31ef0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1f\x30",6))return 0;
uint32_t target=0x31f30u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31ef0u);
next=target;
slot=1496;break;}
case 0x31ef0: { next=0x31ef2;
if(memcmp(g_rom+pc,"\x53\x49",2))return 0;
g_cpu.A[1]-=1;
slot=1497;break;}
case 0x31ef2: { next=0x31ef4;
if(memcmp(g_rom+pc,"\x3e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1498;break;}
case 0x31ef4: { next=0x31ef8;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x31ed4u:next;
slot=1499;break;}
case 0x31ef8: { next=0x31efa;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1500;break;}
case 0x31efa: { next=0x31f00;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f00u);
next=target;
slot=1501;break;}
case 0x31f00: { next=0x31f02;
if(memcmp(g_rom+pc,"\x2f\x0d",2))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1502;break;}
case 0x31f02: { next=0x31f04;
if(memcmp(g_rom+pc,"\x2a\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[5]=value;
slot=1503;break;}
case 0x31f04: { next=0x31f0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xde",6))return 0;
uint32_t target=0x292deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f0au);
next=target;
slot=1504;break;}
case 0x31f0a: { next=0x31f0c;
if(memcmp(g_rom+pc,"\x2a\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[5]=value;
slot=1505;break;}
case 0x31f0c: { next=0x31f12;
if(memcmp(g_rom+pc,"\x11\x7c\x00\xff\x00\x47",6))return 0;
uint32_t value=0xffu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (71)),(uint8_t)(value));
render_nz(value,1);
slot=1506;break;}
case 0x31f12: { next=0x31f1a;
if(memcmp(g_rom+pc,"\x0a\xa8\x80\x00\x00\x00\x00\x3a",8))return 0;
uint32_t b=0x80000000u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (58)));
uint32_t value=a^b;
m68k_write32((uint32_t)(g_cpu.A[0] + (58)),(uint32_t)(value));
render_nz(value,4);
slot=1507;break;}
case 0x31f1a: { next=0x31f20;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\x9f\x3c",6))return 0;
uint32_t value=0xff9f3cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1508;break;}
case 0x31f20: { next=0x31f26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f26u);
next=target;
slot=1509;break;}
case 0x31f26: { next=0x31f2a;
if(memcmp(g_rom+pc,"\x42\x76\x08\x00",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1510;break;}
case 0x31f2a: { next=0x31f30;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1511;break;}
case 0x31f30: { next=0x31f32;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=1512;break;}
case 0x31f32: { next=0x31f38;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x05\x00\x56",6))return 0;
uint32_t value=0x5u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (86)),(uint16_t)(value));
render_nz(value,2);
slot=1513;break;}
case 0x31f38: { next=0x31f3a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1514;break;}
case 0x31f3a: { next=0x31f40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f40u);
next=target;
slot=1515;break;}
case 0x31f40: { next=0x31f46;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\x9f\x3c",6))return 0;
uint32_t value=0xff9f3cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1516;break;}
case 0x31f46: { next=0x31f4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f4cu);
next=target;
slot=1517;break;}
case 0x31f4c: { next=0x31f50;
if(memcmp(g_rom+pc,"\x4a\x76\x08\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
render_nz(value,2);
slot=1518;break;}
case 0x31f50: { next=0x31f54;
if(memcmp(g_rom+pc,"\x67\x00\xff\xa6",4))return 0;
next=((g_cpu.SR&4)!=0)?0x31ef8u:next;
slot=1519;break;}
case 0x31f54: { next=0x31f5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x3a",6))return 0;
uint32_t target=0x2923au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f5au);
next=target;
slot=1520;break;}
case 0x31f5a: { next=0x31f5e;
if(memcmp(g_rom+pc,"\x67\x00\xff\x9c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x31ef8u:next;
slot=1521;break;}
case 0x31f5e: { next=0x31f64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x2a",6))return 0;
uint32_t target=0x2922au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f64u);
next=target;
slot=1522;break;}
case 0x31f64: { next=0x31f68;
if(memcmp(g_rom+pc,"\x67\x00\xff\x92",4))return 0;
next=((g_cpu.SR&4)!=0)?0x31ef8u:next;
slot=1523;break;}
case 0x31f68: { next=0x31f6c;
if(memcmp(g_rom+pc,"\x53\x6d\x00\x56",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[5] + (86)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[5] + (86)),(uint16_t)(value));
slot=1524;break;}
case 0x31f6c: { next=0x31f70;
if(memcmp(g_rom+pc,"\x66\x00\xff\xca",4))return 0;
next=((g_cpu.SR&4)==0)?0x31f38u:next;
slot=1525;break;}
case 0x31f70: { next=0x31f72;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=1526;break;}
case 0x31f72: { next=0x31f78;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x1f\xb8",6))return 0;
uint32_t value=0x31fb8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1527;break;}
case 0x31f78: { next=0x31f7a;
if(memcmp(g_rom+pc,"\x3f\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1528;break;}
case 0x31f7a: { next=0x31f80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x28",6))return 0;
uint32_t target=0x29128u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31f80u);
next=target;
slot=1529;break;}
case 0x31f80: { next=0x31f82;
if(memcmp(g_rom+pc,"\x32\x1f",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1530;break;}
case 0x31f82: { next=0x31f84;
if(memcmp(g_rom+pc,"\x14\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1531;break;}
case 0x31f84: { next=0x31f86;
if(memcmp(g_rom+pc,"\x36\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1532;break;}
case 0x31f86: { next=0x31f88;
if(memcmp(g_rom+pc,"\xe0\x4b",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t carry=(a>>7)&1;
uint32_t value=(a>>8)&0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=1533;break;}
case 0x31f88: { next=0x31f8e;
if(memcmp(g_rom+pc,"\x47\xf9\x00\xff\x00\x28",6))return 0;
g_cpu.A[3]=0xff0028u;
slot=1534;break;}
case 0x31f8e: { next=0x31f92;
if(memcmp(g_rom+pc,"\x30\x28\x00\x22",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1535;break;}
case 0x31f92: { next=0x31f96;
if(memcmp(g_rom+pc,"\x02\x40\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1536;break;}
case 0x31f96: { next=0x31f98;
if(memcmp(g_rom+pc,"\xd6\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=1537;break;}
case 0x31f98: { next=0x31f9a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1538;break;}
case 0x31f9a: { next=0x31f9c;
if(memcmp(g_rom+pc,"\xb4\x00",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffu;
uint32_t a=g_cpu.D[2] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=1539;break;}
case 0x31f9c: { next=0x31f9e;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x31fa4u:next;
slot=1540;break;}
case 0x31f9e: { next=0x31fa0;
if(memcmp(g_rom+pc,"\xb6\x00",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffu;
uint32_t a=g_cpu.D[3] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=1541;break;}
case 0x31fa0: { next=0x31fa2;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x31fa4u:next;
slot=1542;break;}
case 0x31fa2: { next=0x31fa4;
if(memcmp(g_rom+pc,"\x36\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[3] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=1543;break;}
case 0x31fa4: { next=0x31fa6;
if(memcmp(g_rom+pc,"\x54\x4b",2))return 0;
g_cpu.A[3]+=2;
slot=1544;break;}
case 0x31fa6: { next=0x31fa8;
if(memcmp(g_rom+pc,"\x52\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1545;break;}
case 0x31fa8: { next=0x31fac;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0f",4))return 0;
uint32_t b=0xfu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1546;break;}
case 0x31fac: { next=0x31fae;
if(memcmp(g_rom+pc,"\x63\xec",2))return 0;
next=((g_cpu.SR&5)!=0)?0x31f9au:next;
slot=1547;break;}
case 0x31fae: { next=0x31fb6;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x0e",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff020eu,(uint8_t)(value));
render_nz(value,1);
slot=1548;break;}
case 0x31fb6: { next=0x31fb8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1549;break;}
case 0x324d6: { next=0x324da;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1550;break;}
case 0x324da: { next=0x324e0;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x25\x00\x04",6))return 0;
uint32_t value=0x25u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=1551;break;}
case 0x324e0: { next=0x324e2;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1552;break;}
case 0x324e2: { next=0x324e4;
if(memcmp(g_rom+pc,"\x72\x26",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x26;
render_nz(g_cpu.D[1],4);
slot=1553;break;}
case 0x324e4: { next=0x324ee;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x25\x3e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x3253eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1554;break;}
case 0x324ee: { next=0x324f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x324f4u);
next=target;
slot=1555;break;}
case 0x324f4: { next=0x324f6;
if(memcmp(g_rom+pc,"\x53\x45",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=1556;break;}
case 0x324f6: { next=0x324fa;
if(memcmp(g_rom+pc,"\x66\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)==0)?0x324e2u:next;
slot=1557;break;}
case 0x324fa: { next=0x324fc;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1558;break;}
case 0x324fc: { next=0x32502;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32502u);
next=target;
slot=1559;break;}
case 0x32502: { next=0x32504;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1560;break;}
case 0x32504: { next=0x32506;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1561;break;}
case 0x32506: { next=0x3250a;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd2",4))return 0;
next=((g_cpu.SR&4)==0)?0x324dau:next;
slot=1562;break;}
case 0x3250a: { next=0x32510;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1563;break;}
case 0x3253e: { next=0x32540;
if(memcmp(g_rom+pc,"\x7c\x51",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x51;
render_nz(g_cpu.D[6],4);
slot=1564;break;}
case 0x32540: { next=0x32544;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x7e",4))return 0;
uint32_t target=0x32fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32544u);
next=target;
slot=1565;break;}
case 0x32544: { next=0x3254a;
if(memcmp(g_rom+pc,"\x2c\x79\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.A[6]=value;
slot=1566;break;}
case 0x3254a: { next=0x32550;
if(memcmp(g_rom+pc,"\xb5\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[2];
render_arith(a,b,a-b,4,0,1);
slot=1567;break;}
case 0x32550: { next=0x32552;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x32558u:next;
slot=1568;break;}
case 0x32552: { next=0x32558;
if(memcmp(g_rom+pc,"\x2c\x79\x00\xff\xf3\x8a",6))return 0;
uint32_t value=m68k_read32(0xfff38au);
g_cpu.A[6]=value;
slot=1569;break;}
case 0x32558: { next=0x3255e;
if(memcmp(g_rom+pc,"\x31\x6e\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1570;break;}
case 0x3255e: { next=0x32562;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1571;break;}
case 0x32562: { next=0x32564;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=1572;break;}
case 0x32564: { next=0x32566;
if(memcmp(g_rom+pc,"\x70\xd8",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd8;
render_nz(g_cpu.D[0],4);
slot=1573;break;}
case 0x32566: { next=0x3256c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x98",6))return 0;
uint32_t target=0x28998u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3256cu);
next=target;
slot=1574;break;}
case 0x3256c: { next=0x32572;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\xc4\xa4",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=1575;break;}
case 0x32572: { next=0x32574;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=1576;break;}
case 0x32574: { next=0x32576;
if(memcmp(g_rom+pc,"\x72\xd8",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xd8;
render_nz(g_cpu.D[1],4);
slot=1577;break;}
case 0x32576: { next=0x3257c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3257cu);
next=target;
slot=1578;break;}
case 0x3257c: { next=0x3257e;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1579;break;}
case 0x3257e: { next=0x32584;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=1580;break;}
case 0x32584: { next=0x3258a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3258au);
next=target;
slot=1581;break;}
case 0x3258a: { next=0x32590;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1582;break;}
case 0x32590: { next=0x32596;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1583;break;}
case 0x32596: { next=0x3259c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3259cu);
next=target;
slot=1584;break;}
case 0x3259c: { next=0x3259e;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=1585;break;}
case 0x3259e: { next=0x325a2;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=1586;break;}
case 0x325a2: { next=0x325a8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1587;break;}
case 0x325a8: { next=0x325ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x98",6))return 0;
uint32_t target=0x28998u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x325aeu);
next=target;
slot=1588;break;}
case 0x325ae: { next=0x325b2;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=1589;break;}
case 0x325b2: { next=0x325b8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x2f\x4e",6))return 0;
next=0x32f4eu;
slot=1590;break;}
case 0x32d78: { next=0x32d7c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x30",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
g_cpu.A[7]=base;
slot=1591;break;}
case 0x32d7c: { next=0x32d82;
if(memcmp(g_rom+pc,"\x3b\x7c\x01\x00\x00\x04",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=1592;break;}
case 0x32d82: { next=0x32d88;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x2e\x42",6))return 0;
uint32_t value=0x32e42u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1593;break;}
case 0x32d88: { next=0x32d8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32d8eu);
next=target;
slot=1594;break;}
case 0x32d8e: { next=0x32d92;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=1595;break;}
case 0x32d92: { next=0x32d9a;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1596;break;}
case 0x32d9a: { next=0x32da0;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x42\x00\x48",6))return 0;
uint32_t value=0x42u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1597;break;}
case 0x32da0: { next=0x32da6;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1598;break;}
case 0x32da6: { next=0x32dac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32dacu);
next=target;
slot=1599;break;}
case 0x32dac: { next=0x32db0;
if(memcmp(g_rom+pc,"\x4c\xdf\x0c\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1600;break;}
case 0x32db0: { next=0x32db2;
if(memcmp(g_rom+pc,"\x28\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=1601;break;}
case 0x32db2: { next=0x32db8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x26",6))return 0;
uint32_t target=0x28f26u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32db8u);
next=target;
slot=1602;break;}
case 0x32db8: { next=0x32dba;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1603;break;}
case 0x32dba: { next=0x32dbc;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=1604;break;}
case 0x32dbc: { next=0x32dbe;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1605;break;}
case 0x32dbe: { next=0x32dc0;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1606;break;}
case 0x32dc0: { next=0x32dc2;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=1607;break;}
case 0x32dc2: { next=0x32dc8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32dc8u);
next=target;
slot=1608;break;}
case 0x32dc8: { next=0x32dce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32dceu);
next=target;
slot=1609;break;}
case 0x32dce: { next=0x32dd0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1610;break;}
case 0x32dd0: { next=0x32dd4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32de0u;
slot=1611;break;}
case 0x32dd4: { next=0x32dd6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1612;break;}
case 0x32dd6: { next=0x32dda;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1613;break;}
case 0x32dda: { next=0x32de0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1614;break;}
case 0x32de0: { next=0x32de6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd8\x70",6))return 0;
next=0x2d870u;
slot=1615;break;}
case 0x335e2: { next=0x335e4;
if(memcmp(g_rom+pc,"\x7a\x02",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[5],4);
slot=1616;break;}
case 0x335e4: { next=0x335ea;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1617;break;}
case 0x335ea: { next=0x335f4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x36\x64\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x33664u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1618;break;}
case 0x335f4: { next=0x335fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x335fau);
next=target;
slot=1619;break;}
case 0x335fa: { next=0x335fc;
if(memcmp(g_rom+pc,"\x53\x45",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=1620;break;}
case 0x335fc: { next=0x33600;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&4)==0)?0x335e4u:next;
slot=1621;break;}
case 0x33600: { next=0x33602;
if(memcmp(g_rom+pc,"\x7a\x05",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[5],4);
slot=1622;break;}
case 0x33602: { next=0x33608;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1623;break;}
case 0x33608: { next=0x33612;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x36\x24\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x33624u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1624;break;}
case 0x33612: { next=0x33618;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33618u);
next=target;
slot=1625;break;}
case 0x33618: { next=0x3361a;
if(memcmp(g_rom+pc,"\x53\x45",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=1626;break;}
case 0x3361a: { next=0x3361e;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&4)==0)?0x33602u:next;
slot=1627;break;}
case 0x3361e: { next=0x33624;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1628;break;}
case 0x33624: { next=0x33626;
if(memcmp(g_rom+pc,"\x61\x22",2))return 0;
uint32_t target=0x33648u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33626u);
next=target;
slot=1629;break;}
case 0x33626: { next=0x3362a;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1630;break;}
case 0x3362a: { next=0x3362c;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=1631;break;}
case 0x3362c: { next=0x33630;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=1632;break;}
case 0x33630: { next=0x33636;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x30\x00",6))return 0;
uint32_t value=0x3000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1633;break;}
case 0x33636: { next=0x3363c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3363cu);
next=target;
slot=1634;break;}
case 0x3363c: { next=0x33642;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x60\x00",6))return 0;
uint32_t b=0x6000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1635;break;}
case 0x33642: { next=0x33644;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1636;break;}
case 0x33644: { next=0x33646;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1637;break;}
case 0x33646: { next=0x33648;
if(memcmp(g_rom+pc,"\x60\x38",2))return 0;
next=(1)?0x33680u:next;
slot=1638;break;}
case 0x33648: { next=0x3364e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1639;break;}
case 0x3364e: { next=0x33654;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1640;break;}
case 0x33654: { next=0x3365a;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=1641;break;}
case 0x3365a: { next=0x33660;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=1642;break;}
case 0x33660: { next=0x33664;
if(memcmp(g_rom+pc,"\x60\x00\x00\x78",4))return 0;
next=(1)?0x336dau:next;
slot=1643;break;}
case 0x33664: { next=0x3366a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x36\x48",6))return 0;
uint32_t target=0x33648u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3366au);
next=target;
slot=1644;break;}
case 0x3366a: { next=0x33670;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x30\x00",6))return 0;
uint32_t value=0x3000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1645;break;}
case 0x33670: { next=0x33676;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33676u);
next=target;
slot=1646;break;}
case 0x33676: { next=0x3367c;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x60\x00",6))return 0;
uint32_t b=0x6000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1647;break;}
case 0x3367c: { next=0x3367e;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1648;break;}
case 0x3367e: { next=0x33680;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1649;break;}
case 0x33680: { next=0x33682;
if(memcmp(g_rom+pc,"\x78\x08",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[4],4);
slot=1650;break;}
case 0x33682: { next=0x3368a;
if(memcmp(g_rom+pc,"\x23\xe8\x00\x08\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1651;break;}
case 0x3368a: { next=0x3368c;
if(memcmp(g_rom+pc,"\x6e\x02",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x3368eu:next;
slot=1652;break;}
case 0x3368c: { next=0x3368e;
if(memcmp(g_rom+pc,"\x78\x00",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[4],4);
slot=1653;break;}
case 0x3368e: { next=0x33692;
if(memcmp(g_rom+pc,"\x3a\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1654;break;}
case 0x33692: { next=0x33696;
if(memcmp(g_rom+pc,"\x02\x45\xff\xf7",4))return 0;
uint32_t b=0xfff7u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1655;break;}
case 0x33696: { next=0x33698;
if(memcmp(g_rom+pc,"\x8a\x44",2))return 0;
uint32_t b=g_cpu.D[4] & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1656;break;}
case 0x33698: { next=0x3369c;
if(memcmp(g_rom+pc,"\x31\x45\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[5] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=1657;break;}
case 0x3369c: { next=0x3369e;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=1658;break;}
case 0x3369e: { next=0x336a2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x336aeu;
slot=1659;break;}
case 0x336a2: { next=0x336a4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1660;break;}
case 0x336a4: { next=0x336a8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1661;break;}
case 0x336a8: { next=0x336ae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x91\xa4",6))return 0;
next=0x291a4u;
slot=1662;break;}
case 0x336ae: { next=0x336b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x37\x6c",6))return 0;
uint32_t target=0x3376cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x336b4u);
next=target;
slot=1663;break;}
case 0x336b4: { next=0x336ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x336bau);
next=target;
slot=1664;break;}
case 0x336ba: { next=0x336bc;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1665;break;}
case 0x336bc: { next=0x336c0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x336ccu;
slot=1666;break;}
case 0x336c0: { next=0x336c2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1667;break;}
case 0x336c2: { next=0x336c6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1668;break;}
case 0x336c6: { next=0x336cc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=1669;break;}
case 0x336cc: { next=0x336ce;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1670;break;}
case 0x336ce: { next=0x336d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x336d4u);
next=target;
slot=1671;break;}
case 0x336d4: { next=0x336da;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1672;break;}
case 0x336da: { next=0x336de;
if(memcmp(g_rom+pc,"\x48\xe7\xf0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1673;break;}
case 0x336de: { next=0x336e0;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1674;break;}
case 0x336e0: { next=0x336e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x37\x6c",6))return 0;
uint32_t target=0x3376cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x336e6u);
next=target;
slot=1675;break;}
case 0x336e6: { next=0x336e8;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=1676;break;}
case 0x336e8: { next=0x336ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x336eeu);
next=target;
slot=1677;break;}
case 0x336ee: { next=0x336f4;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1678;break;}
case 0x336f4: { next=0x336f6;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=1679;break;}
case 0x336f6: { next=0x336fa;
if(memcmp(g_rom+pc,"\x42\x68\x00\x1e",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1680;break;}
case 0x336fa: { next=0x33702;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1681;break;}
case 0x33702: { next=0x33708;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x06\x00\x48",6))return 0;
uint32_t value=0x6u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1682;break;}
case 0x33708: { next=0x3370e;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1683;break;}
case 0x3370e: { next=0x33710;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1684;break;}
case 0x33710: { next=0x33712;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1685;break;}
case 0x33712: { next=0x33718;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33718u);
next=target;
slot=1686;break;}
case 0x33718: { next=0x3371e;
if(memcmp(g_rom+pc,"\x04\x68\x00\x28\x00\x14",6))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
slot=1687;break;}
case 0x3371e: { next=0x33724;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1688;break;}
case 0x33724: { next=0x3372a;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x01\x00\x3e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1689;break;}
case 0x3372a: { next=0x3372c;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x3372eu:next;
slot=1690;break;}
case 0x3372e: { next=0x33730;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=1691;break;}
case 0x33730: { next=0x33736;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33736u);
next=target;
slot=1692;break;}
case 0x33736: { next=0x3373c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3373cu);
next=target;
slot=1693;break;}
case 0x3373c: { next=0x33740;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x0f",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1694;break;}
case 0x33740: { next=0x33746;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33746u);
next=target;
slot=1695;break;}
case 0x33746: { next=0x33748;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1696;break;}
case 0x33748: { next=0x3374e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3374eu);
next=target;
slot=1697;break;}
case 0x3374e: { next=0x33754;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1698;break;}
case 0x33754: { next=0x33758;
if(memcmp(g_rom+pc,"\x04\x40\x00\x55",4))return 0;
uint32_t b=0x55u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1699;break;}
case 0x33758: { next=0x3375c;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x40",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=1700;break;}
case 0x3375c: { next=0x3375e;
if(memcmp(g_rom+pc,"\x20\x02",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1701;break;}
case 0x3375e: { next=0x33764;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33764u);
next=target;
slot=1702;break;}
case 0x33764: { next=0x33766;
if(memcmp(g_rom+pc,"\xd0\x83",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1703;break;}
case 0x33766: { next=0x33768;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=1704;break;}
case 0x33768: { next=0x3376a;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1705;break;}
case 0x3376a: { next=0x3376c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1706;break;}
case 0x3376c: { next=0x33772;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x01\x00\x3e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1707;break;}
case 0x33772: { next=0x33774;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x33780u:next;
slot=1708;break;}
case 0x33780: { next=0x33784;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1709;break;}
case 0x33784: { next=0x3378e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=1710;break;}
case 0x3378e: { next=0x33794;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xc2",6))return 0;
uint32_t target=0x1bcc2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33794u);
next=target;
slot=1711;break;}
case 0x33794: { next=0x33796;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1712;break;}
case 0x369ae: { next=0x369b0;
if(memcmp(g_rom+pc,"\x2f\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1713;break;}
case 0x369b0: { next=0x369b4;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[2]=value;
slot=1714;break;}
case 0x369b4: { next=0x369ba;
if(memcmp(g_rom+pc,"\x04\x6a\x00\x20\x00\x14",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
slot=1715;break;}
case 0x369ba: { next=0x369bc;
if(memcmp(g_rom+pc,"\x24\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[2]=value;
slot=1716;break;}
case 0x369bc: { next=0x369be;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1717;break;}
case 0x369be: { next=0x369c0;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1718;break;}
case 0x369c0: { next=0x369c4;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1719;break;}
case 0x369c4: { next=0x369c8;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=1720;break;}
case 0x369c8: { next=0x369ca;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x369ccu:next;
slot=1721;break;}
case 0x369cc: { next=0x369d2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=1722;break;}
case 0x3a258: { next=0x3a25a;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1723;break;}
case 0x3a25a: { next=0x3a25e;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1724;break;}
case 0x3a25e: { next=0x3a262;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=1725;break;}
case 0x3a262: { next=0x3a264;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x3a266u:next;
slot=1726;break;}
case 0x3a266: { next=0x3a26c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=1727;break;}
case 0x48458: { next=0x4845e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xac",6))return 0;
m68k_write32(0xffc4acu,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1728;break;}
case 0x4845e: { next=0x48464;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xb0",6))return 0;
m68k_write32(0xffc4b0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1729;break;}
case 0x48464: { next=0x48468;
if(memcmp(g_rom+pc,"\x48\xe7\x40\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=1730;break;}
case 0x48468: { next=0x4846e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x69\xc6",6))return 0;
uint32_t target=0x469c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4846eu);
next=target;
slot=1731;break;}
case 0x4846e: { next=0x48472;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x02",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1732;break;}
case 0x48472: { next=0x48476;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x30",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1733;break;}
case 0x48476: { next=0x4847a;
if(memcmp(g_rom+pc,"\x2e\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=1734;break;}
case 0x4847a: { next=0x4847e;
if(memcmp(g_rom+pc,"\x3e\x36\x78\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (38)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1735;break;}
case 0x4847e: { next=0x48482;
if(memcmp(g_rom+pc,"\x08\x07\x00\x08",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<8))?0:4);
slot=1736;break;}
case 0x48482: { next=0x48486;
if(memcmp(g_rom+pc,"\x66\x00\x01\xc0",4))return 0;
next=((g_cpu.SR&4)==0)?0x48644u:next;
slot=1737;break;}
case 0x48486: { next=0x48488;
if(memcmp(g_rom+pc,"\x26\x02",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=1738;break;}
case 0x48488: { next=0x4848a;
if(memcmp(g_rom+pc,"\x24\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=1739;break;}
case 0x4848a: { next=0x4848c;
if(memcmp(g_rom+pc,"\x42\x42",2))return 0;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1740;break;}
case 0x4848c: { next=0x4848e;
if(memcmp(g_rom+pc,"\x48\x42",2))return 0;
uint32_t value=g_cpu.D[2];
g_cpu.D[2]=(value>>16)|(value<<16);
render_nz(g_cpu.D[2],4);
slot=1741;break;}
case 0x4848e: { next=0x48494;
if(memcmp(g_rom+pc,"\x02\x81\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1742;break;}
case 0x48494: { next=0x48496;
if(memcmp(g_rom+pc,"\x28\x03",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=1743;break;}
case 0x48496: { next=0x48498;
if(memcmp(g_rom+pc,"\x42\x44",2))return 0;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1744;break;}
case 0x48498: { next=0x4849a;
if(memcmp(g_rom+pc,"\x48\x44",2))return 0;
uint32_t value=g_cpu.D[4];
g_cpu.D[4]=(value>>16)|(value<<16);
render_nz(g_cpu.D[4],4);
slot=1745;break;}
case 0x4849a: { next=0x484a0;
if(memcmp(g_rom+pc,"\x02\x84\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[4]=value;
render_nz(value,4);
slot=1746;break;}
case 0x484a0: { next=0x484a2;
if(memcmp(g_rom+pc,"\x50\x80",2))return 0;
uint32_t b=0x8u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=1747;break;}
case 0x484a2: { next=0x484a4;
if(memcmp(g_rom+pc,"\x2c\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[6]=value;
slot=1748;break;}
case 0x484a4: { next=0x484a6;
if(memcmp(g_rom+pc,"\x60\x44",2))return 0;
next=(1)?0x484eau:next;
slot=1749;break;}
case 0x551b8: { next=0x551be;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x1e",6))return 0;
uint32_t value=0x11eu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1750;break;}
case 0x551be: { next=0x551c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x67\x42",6))return 0;
uint32_t target=0x56742u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x551c4u);
next=target;
slot=1751;break;}
case 0x551c4: { next=0x551c6;
if(memcmp(g_rom+pc,"\x70\x2a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2a;
render_nz(g_cpu.D[0],4);
slot=1752;break;}
case 0x551c6: { next=0x551ca;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1753;break;}
case 0x551ca: { next=0x551ce;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=1754;break;}
case 0x551ce: { next=0x551d0;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x551d2u:next;
slot=1755;break;}
case 0x551d0: { next=0x551d2;
if(memcmp(g_rom+pc,"\x70\x2b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2b;
render_nz(g_cpu.D[0],4);
slot=1756;break;}
case 0x551d2: { next=0x551d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4a\xec",6))return 0;
uint32_t target=0x14aecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x551d8u);
next=target;
slot=1757;break;}
case 0x551d8: { next=0x551de;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x10",6))return 0;
uint32_t value=0xfff610u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1758;break;}
case 0x551de: { next=0x551e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x551e4u);
next=target;
slot=1759;break;}
case 0x551e4: { next=0x551ea;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x02\x00\x10",6))return 0;
uint32_t value=0x20010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1760;break;}
case 0x551ea: { next=0x551f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x551f0u);
next=target;
slot=1761;break;}
case 0x551f0: { next=0x551f6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x00\x0c",6))return 0;
uint32_t value=0x2000cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1762;break;}
case 0x551f6: { next=0x551fa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x55206u;
slot=1763;break;}
case 0x551fa: { next=0x551fc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1764;break;}
case 0x551fc: { next=0x55200;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1765;break;}
case 0x55200: { next=0x55206;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=1766;break;}
case 0x55206: { next=0x5520a;
if(memcmp(g_rom+pc,"\x26\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[3]=value;
slot=1767;break;}
case 0x5520a: { next=0x5520c;
if(memcmp(g_rom+pc,"\x72\x24",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[1],4);
slot=1768;break;}
case 0x5520c: { next=0x55216;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x52\x34\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x55234u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1769;break;}
case 0x55216: { next=0x5521c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5521cu);
next=target;
slot=1770;break;}
case 0x5521c: { next=0x55220;
if(memcmp(g_rom+pc,"\x2d\x8b\x08\x28",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (40)),(uint32_t)(value));
render_nz(value,4);
slot=1771;break;}
case 0x55220: { next=0x55226;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x2e\x08\x2e",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (46)),(uint32_t)(value));
render_nz(value,4);
slot=1772;break;}
case 0x55226: { next=0x55228;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1773;break;}
case 0x55228: { next=0x5522e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5522eu);
next=target;
slot=1774;break;}
case 0x5522e: { next=0x55234;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x69\x08",6))return 0;
next=0x56908u;
slot=1775;break;}
case 0x55234: { next=0x55236;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1776;break;}
case 0x55236: { next=0x55238;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=1777;break;}
case 0x55238: { next=0x5523e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x67\x28",6))return 0;
uint32_t target=0x56728u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5523eu);
next=target;
slot=1778;break;}
case 0x5523e: { next=0x55242;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x18",4))return 0;
uint32_t value=0x18u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1779;break;}
case 0x55242: { next=0x55248;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55248u);
next=target;
slot=1780;break;}
case 0x55248: { next=0x5524a;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=1781;break;}
case 0x5524a: { next=0x55250;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55250u);
next=target;
slot=1782;break;}
case 0x55250: { next=0x55256;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1783;break;}
case 0x55256: { next=0x5525a;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1784;break;}
case 0x5525a: { next=0x5525e;
if(memcmp(g_rom+pc,"\x32\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1785;break;}
case 0x5525e: { next=0x55262;
if(memcmp(g_rom+pc,"\x02\x41\x00\x08",4))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1786;break;}
case 0x55262: { next=0x55264;
if(memcmp(g_rom+pc,"\x80\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1787;break;}
case 0x55264: { next=0x55268;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=1788;break;}
case 0x55268: { next=0x55270;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=1789;break;}
case 0x55270: { next=0x55276;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x6d\x00\x48",6))return 0;
uint32_t value=0x6du & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=1790;break;}
case 0x55276: { next=0x5527c;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=1791;break;}
case 0x5527c: { next=0x55282;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=1792;break;}
case 0x55282: { next=0x55288;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=1793;break;}
case 0x55288: { next=0x5528a;
if(memcmp(g_rom+pc,"\x70\xf0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf0;
render_nz(g_cpu.D[0],4);
slot=1794;break;}
case 0x5528a: { next=0x5528c;
if(memcmp(g_rom+pc,"\x72\xb4",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xb4;
render_nz(g_cpu.D[1],4);
slot=1795;break;}
case 0x5528c: { next=0x55292;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55292u);
next=target;
slot=1796;break;}
case 0x55292: { next=0x55298;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55298u);
next=target;
slot=1797;break;}
case 0x55298: { next=0x5529a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1798;break;}
case 0x5529a: { next=0x5529e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x552aau;
slot=1799;break;}
case 0x5529e: { next=0x552a0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1800;break;}
case 0x552a0: { next=0x552a4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1801;break;}
case 0x552a4: { next=0x552aa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=1802;break;}
case 0x552aa: { next=0x552b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x552b0u);
next=target;
slot=1803;break;}
case 0x552b0: { next=0x552b4;
if(memcmp(g_rom+pc,"\x65\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x552bcu:next;
slot=1804;break;}
case 0x552b4: { next=0x552b6;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=1805;break;}
case 0x552b6: { next=0x552bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x552bcu);
next=target;
slot=1806;break;}
case 0x552bc: { next=0x552be;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=1807;break;}
case 0x552be: { next=0x552c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x67\x28",6))return 0;
uint32_t target=0x56728u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x552c4u);
next=target;
slot=1808;break;}
case 0x552c4: { next=0x552ca;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0c\x00\x06",6))return 0;
uint32_t value=0xc0006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1809;break;}
case 0x552ca: { next=0x552d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x552d0u);
next=target;
slot=1810;break;}
case 0x552d0: { next=0x552d2;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1811;break;}
case 0x552d2: { next=0x552d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\xac",6))return 0;
uint32_t target=0x345acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x552d8u);
next=target;
slot=1812;break;}
case 0x552d8: { next=0x552de;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=1813;break;}
case 0x5591a: { next=0x5591c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1814;break;}
case 0x5591c: { next=0x55922;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55922u);
next=target;
slot=1815;break;}
case 0x55922: { next=0x55928;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55928u);
next=target;
slot=1816;break;}
case 0x55928: { next=0x5592c;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x12",4))return 0;
uint32_t target=0x5673cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5592cu);
next=target;
slot=1817;break;}
case 0x5592c: { next=0x5592e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1818;break;}
case 0x5592e: { next=0x55934;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x08",6))return 0;
uint32_t value=0x108u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1819;break;}
case 0x55934: { next=0x55938;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1820;break;}
case 0x55938: { next=0x5593c;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1821;break;}
case 0x5593c: { next=0x55940;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1822;break;}
case 0x55940: { next=0x55944;
if(memcmp(g_rom+pc,"\x3b\x4b\x00\x6a",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=1823;break;}
case 0x55944: { next=0x55948;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x55954u;
slot=1824;break;}
case 0x55948: { next=0x5594a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1825;break;}
case 0x5594a: { next=0x5594e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1826;break;}
case 0x5594e: { next=0x55954;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\x83\xfa",6))return 0;
next=0x483fau;
slot=1827;break;}
case 0x55954: { next=0x55956;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1828;break;}
case 0x55956: { next=0x5595a;
if(memcmp(g_rom+pc,"\x60\x00\x0d\xa8",4))return 0;
next=(1)?0x56700u:next;
slot=1829;break;}
case 0x55990: { next=0x55992;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1830;break;}
case 0x55992: { next=0x55998;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55998u);
next=target;
slot=1831;break;}
case 0x55998: { next=0x5599e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5599eu);
next=target;
slot=1832;break;}
case 0x5599e: { next=0x559a2;
if(memcmp(g_rom+pc,"\x61\x00\x0d\x9c",4))return 0;
uint32_t target=0x5673cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x559a2u);
next=target;
slot=1833;break;}
case 0x559a2: { next=0x559a4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1834;break;}
case 0x559a4: { next=0x559aa;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x07",6))return 0;
uint32_t value=0x107u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1835;break;}
case 0x559aa: { next=0x559ae;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0a",4))return 0;
uint32_t value=0xau & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1836;break;}
case 0x559ae: { next=0x559b2;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=1837;break;}
case 0x559b2: { next=0x559b6;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x07",4))return 0;
uint32_t value=0x7u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1838;break;}
case 0x559b6: { next=0x559ba;
if(memcmp(g_rom+pc,"\x3b\x4b\x00\x6a",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=1839;break;}
case 0x559ba: { next=0x559c0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\x83\xfa",6))return 0;
next=0x483fau;
slot=1840;break;}
case 0x56270: { next=0x56276;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x11",6))return 0;
uint32_t value=0x111u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1841;break;}
case 0x56276: { next=0x5627a;
if(memcmp(g_rom+pc,"\x61\x00\x04\xca",4))return 0;
uint32_t target=0x56742u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5627au);
next=target;
slot=1842;break;}
case 0x5627a: { next=0x5627c;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=1843;break;}
case 0x5627c: { next=0x56280;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=1844;break;}
case 0x56280: { next=0x56286;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x02",6))return 0;
uint32_t value=0x30002u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1845;break;}
case 0x56286: { next=0x5628a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56296u;
slot=1846;break;}
case 0x5628a: { next=0x5628c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1847;break;}
case 0x5628c: { next=0x56290;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1848;break;}
case 0x56290: { next=0x56296;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=1849;break;}
case 0x56296: { next=0x5629a;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1850;break;}
case 0x5629a: { next=0x562a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562a0u);
next=target;
slot=1851;break;}
case 0x562a0: { next=0x562a2;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x562acu:next;
slot=1852;break;}
case 0x562a2: { next=0x562a4;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=1853;break;}
case 0x562a4: { next=0x562aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562aau);
next=target;
slot=1854;break;}
case 0x562aa: { next=0x562ac;
if(memcmp(g_rom+pc,"\x65\x2a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x562d6u:next;
slot=1855;break;}
case 0x562ac: { next=0x562ae;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1856;break;}
case 0x562ae: { next=0x562b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562b4u);
next=target;
slot=1857;break;}
case 0x562b4: { next=0x562b6;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=1858;break;}
case 0x562b6: { next=0x562b8;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1859;break;}
case 0x562b8: { next=0x562bc;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe0",4))return 0;
next=((g_cpu.SR&4)==0)?0x5629au:next;
slot=1860;break;}
case 0x562bc: { next=0x562be;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=1861;break;}
case 0x562be: { next=0x562c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562c4u);
next=target;
slot=1862;break;}
case 0x562c4: { next=0x562c8;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1863;break;}
case 0x562c8: { next=0x562ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562ceu);
next=target;
slot=1864;break;}
case 0x562ce: { next=0x562d0;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1865;break;}
case 0x562d0: { next=0x562d6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x3a",6))return 0;
next=0x1c03au;
slot=1866;break;}
case 0x562d6: { next=0x562dc;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=1867;break;}
case 0x562dc: { next=0x562e0;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x562bcu:next;
slot=1868;break;}
case 0x562e0: { next=0x562ea;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x63\xa2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x563a2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1869;break;}
case 0x562ea: { next=0x562f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562f0u);
next=target;
slot=1870;break;}
case 0x562f0: { next=0x562f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x5c",6))return 0;
uint32_t target=0x2975cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562f6u);
next=target;
slot=1871;break;}
case 0x562f6: { next=0x562fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x0e",6))return 0;
uint32_t target=0x1b90eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x562fcu);
next=target;
slot=1872;break;}
case 0x562fc: { next=0x56300;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x43",4))return 0;
uint32_t value=0x43u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=1873;break;}
case 0x56300: { next=0x56306;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x10",6))return 0;
uint32_t target=0x29910u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56306u);
next=target;
slot=1874;break;}
case 0x56306: { next=0x56308;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1875;break;}
case 0x56308: { next=0x5630e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\xc0",6))return 0;
uint32_t target=0x27ec0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5630eu);
next=target;
slot=1876;break;}
case 0x5630e: { next=0x56310;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1877;break;}
case 0x56310: { next=0x56314;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56320u;
slot=1878;break;}
case 0x56314: { next=0x56316;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1879;break;}
case 0x56316: { next=0x5631a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1880;break;}
case 0x5631a: { next=0x56320;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=1881;break;}
case 0x56320: { next=0x56322;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1882;break;}
case 0x56322: { next=0x56326;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (60)),(uint16_t)(value));
render_nz(value,2);
slot=1883;break;}
case 0x56326: { next=0x5632a;
if(memcmp(g_rom+pc,"\x48\xe4\x00\x50",4))return 0;
uint32_t base=g_cpu.A[4];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[4]=base;
slot=1884;break;}
case 0x5632a: { next=0x5632c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1885;break;}
case 0x5632c: { next=0x56330;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x5633cu;
slot=1886;break;}
case 0x56330: { next=0x56332;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1887;break;}
case 0x56332: { next=0x56336;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1888;break;}
case 0x56336: { next=0x5633c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=1889;break;}
case 0x5633c: { next=0x56340;
if(memcmp(g_rom+pc,"\x4c\xdc\x0a\x00",4))return 0;
uint32_t base=g_cpu.A[4];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[4]=base;
slot=1890;break;}
case 0x56340: { next=0x56342;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1891;break;}
case 0x56342: { next=0x56348;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x42",6))return 0;
uint32_t target=0x28f42u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56348u);
next=target;
slot=1892;break;}
case 0x56348: { next=0x5634c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (60)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1893;break;}
case 0x5634c: { next=0x5634e;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1894;break;}
case 0x5634e: { next=0x56352;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd2",4))return 0;
next=((g_cpu.SR&4)==0)?0x56322u:next;
slot=1895;break;}
case 0x56352: { next=0x56358;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56358u);
next=target;
slot=1896;break;}
case 0x56358: { next=0x5635a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1897;break;}
case 0x5635a: { next=0x56360;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56360u);
next=target;
slot=1898;break;}
case 0x56360: { next=0x56366;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56366u);
next=target;
slot=1899;break;}
case 0x56366: { next=0x56368;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=1900;break;}
case 0x56368: { next=0x5636e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5636eu);
next=target;
slot=1901;break;}
case 0x5636e: { next=0x56374;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56374u);
next=target;
slot=1902;break;}
case 0x56374: { next=0x56376;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=1903;break;}
case 0x56376: { next=0x5637a;
if(memcmp(g_rom+pc,"\x61\x00\x03\x70",4))return 0;
uint32_t target=0x566e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5637au);
next=target;
slot=1904;break;}
case 0x5637a: { next=0x5637c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1905;break;}
case 0x5637c: { next=0x56382;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56382u);
next=target;
slot=1906;break;}
case 0x56382: { next=0x56386;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1907;break;}
case 0x56386: { next=0x5638c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5638cu);
next=target;
slot=1908;break;}
case 0x5638c: { next=0x5638e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1909;break;}
case 0x5638e: { next=0x56392;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x5639eu;
slot=1910;break;}
case 0x56392: { next=0x56394;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1911;break;}
case 0x56394: { next=0x56398;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1912;break;}
case 0x56398: { next=0x5639e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x3a",6))return 0;
next=0x1c03au;
slot=1913;break;}
case 0x5639e: { next=0x563a2;
if(memcmp(g_rom+pc,"\x60\x00\x03\x96",4))return 0;
next=(1)?0x56736u:next;
slot=1914;break;}
case 0x563a2: { next=0x563aa;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x04\x00\xff\xf5\x00",8))return 0;
uint32_t value=0x4u & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=1915;break;}
case 0x563aa: { next=0x563ac;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1916;break;}
case 0x563ac: { next=0x563b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x563b2u);
next=target;
slot=1917;break;}
case 0x563b2: { next=0x563b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x563b8u);
next=target;
slot=1918;break;}
case 0x563b8: { next=0x563be;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x01\x11",6))return 0;
uint32_t b=0x111u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1919;break;}
case 0x563be: { next=0x563c2;
if(memcmp(g_rom+pc,"\x67\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&4)!=0)?0x563a2u:next;
slot=1920;break;}
case 0x566e8: { next=0x566ec;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1921;break;}
case 0x566ec: { next=0x566f0;
if(memcmp(g_rom+pc,"\x2d\x8a\x08\x10",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)),(uint32_t)(value));
render_nz(value,4);
slot=1922;break;}
case 0x566f0: { next=0x566fa;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x35\xf4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x235f4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=1923;break;}
case 0x566fa: { next=0x56700;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x98\x1c",6))return 0;
next=0x2981cu;
slot=1924;break;}
case 0x56736: { next=0x5673c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=1925;break;}
case 0x56908: { next=0x5690a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1926;break;}
case 0x5690a: { next=0x56910;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1927;break;}
case 0x56910: { next=0x56916;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x3a",6))return 0;
next=0x1c03au;
slot=1928;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_combat52_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_combat52_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("combat52_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
