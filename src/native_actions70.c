/* AUTO-GENERATED static C. See generate_actions70.py and ACTION70_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions70_instructions;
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

static const unsigned pcs[]={0x1c378,0x1c37c,0x1c37e,0x1c380,0x1c384,0x23800,0x23802,0x23804,0x2380a,0x23810,0x23816,0x2381c,0x23822,0x23828,0x2382e,0x23832,0x23834,0x23838,0x2383e,0x23844,0x23848,0x2384e,0x23854,0x23856,0x23858,0x2385c,0x2385e,0x23862,0x23bc0,0x23bc2,0x23bc4,0x23bca,0x23bd0,0x23bd6,0x23bda,0x23bdc,0x23be0,0x23c8a,0x23c90,0x23c96,0x23c9a,0x23ca0,0x23ca2,0x23ca4,0x23ca8,0x23cae,0x23cb4,0x23cb6,0x23cbc,0x23d38,0x23d3a,0x23d3c,0x23d42,0x23d48,0x23d4e,0x23d54,0x23d5a,0x23d60,0x23d66,0x23d6c,0x23d72,0x23d78,0x23d7e,0x23d80,0x23d86,0x23d8c,0x23d92,0x23d94,0x23d9a,0x23d9c,0x23d9e,0x23da2,0x23da4,0x23daa,0x23db0,0x23db6,0x23dbc,0x23dbe,0x23dc0,0x23dc4,0x23dc8,0x23dcc,0x23dd0,0x23dd2,0x23dd6,0x23dda,0x23ddc,0x23dde,0x23de0,0x23de6,0x23dec,0x23df2,0x23df6,0x23dfc,0x23e00,0x23e04,0x23e08,0x23e0c,0x23e10,0x23e16,0x23e1c,0x23e22,0x23e28,0x23e2e,0x23e34,0x23e3c,0x23e42,0x23e46,0x23e4e,0x23e56,0x23e58,0x23e5e,0x23e60,0x23e66,0x23e6a,0x23e6c,0x23e6e,0x23e70,0x23e72,0x23e76,0x23e78,0x23e7a,0x23e7e,0x23e80,0x23e82,0x23e86,0x23e8c,0x23e92,0x23e98,0x23e9c,0x23e9e,0x23ea2,0x23ea4,0x23ea8,0x23eac,0x23eb2,0x23eb8,0x23ebe,0x23ec2,0x23ec4,0x23ec8,0x23eca,0x23ece,0x23ed2,0x23ed6,0x23ed8,0x23eda,0x23edc,0x23ee2,0x23ee8,0x23eee,0x23ef2,0x23ef4,0x23ef8,0x23efc,0x23f02,0x23f06,0x23f0c,0x23f10,0x23f14,0x23f18,0x23f1e,0x23f20,0x23f22,0x23f28,0x23f2e,0x23f30,0x23f32,0x23f38,0x23f3e,0x23f44,0x23f4a,0x23f50,0x23f56,0x23f5c,0x23f62,0x23f64,0x23f66,0x23f6c,0x23f70,0x23f72,0x23f76,0x23f80,0x23f86,0x23f8a,0x23f90,0x23f96,0x23f98,0x23f9e,0x23fa4,0x23faa,0x23fb0,0x23fb6,0x23fba,0x23fc0,0x23fc4,0x23fc6,0x23fc8,0x23fce,0x23fd4,0x23fda,0x23fe0,0x23fe2,0x23fe8,0x23fee,0x23ff0,0x23ff2,0x23ff6,0x23ffa,0x24000,0x24006,0x2400c,0x2400e,0x24014,0x2401a,0x24020,0x24026,0x24028,0x2402e,0x24032,0x24038,0x2403a,0x24040,0x24046,0x24048,0x2404e,0x24054,0x24056,0x2405c,0x240b8,0x240be,0x240c4,0x240c6,0x240cc,0x240ce,0x240d4,0x240d6,0x240dc,0x240e2,0x240e4,0x240ea,0x240f0,0x240f6,0x240fa,0x240fc,0x240fe,0x24104,0x2410a,0x24110,0x24116,0x2411c,0x24122,0x24124,0x2412a,0x2412e,0x24132,0x24138,0x2413c,0x2413e,0x24140,0x24142,0x24146,0x24148,0x2414c,0x241f8,0x241fa,0x24200,0x24202,0x24208,0x2420e,0x24214,0x24216,0x2421c,0x2421e,0x24224,0x2422a,0x24230,0x24236,0x2423c,0x2423e,0x24244,0x2424a,0x24252,0x24256,0x24274,0x2427c,0x24282,0x24288,0x2428a,0x2428c,0x24292,0x24296,0x24298,0x2429e,0x242a0,0x242a6,0x242a8,0x242ae,0x242b2,0x242b6,0x242ba,0x242be,0x242c2,0x242c4,0x242c6,0x242cc,0x242d0,0x242d6,0x242d8,0x242de,0x242e0,0x242e6,0x242ec,0x242f2,0x242f8,0x242fe,0x24304,0x24308,0x2430a,0x2430e,0x2437e,0x24380,0x24382,0x24388,0x2438c,0x2438e,0x24394,0x2439a,0x243a0,0x243a6,0x243ac,0x243b2,0x243b4,0x243b6,0x243bc,0x243c0,0x243c2,0x243c6,0x24422,0x24424,0x24428,0x2442a,0x24430,0x24434,0x2443a,0x2443e,0x24440,0x24446,0x2444c,0x24452,0x24454,0x24458,0x2445a,0x2445e,0x244f0,0x244f6,0x244fc,0x24502,0x24506,0x24508,0x2450a,0x24510,0x24512,0x24516,0x2451e,0x24520,0x24524,0x24526,0x2452c,0x24530,0x24536,0x24538,0x2453e,0x24544,0x2454a,0x24550,0x24554,0x2455a,0x24560,0x24562,0x24568,0x2456e,0x24574,0x24576,0x2457a,0x2457c,0x2457e,0x24584,0x24588,0x2458a,0x2458e,0x2460a,0x2460c,0x24612,0x24618,0x2461a,0x2461c,0x24622,0x24624,0x24636,0x2463e,0x24640,0x24642,0x24648,0x2464c,0x24652,0x24658,0x2465c,0x24662,0x24664,0x24668,0x2466e,0x24674,0x2467a,0x2467e,0x24682,0x24686,0x2468a,0x2468e,0x24690,0x24692,0x24694,0x24696,0x2469a,0x2469c,0x2469e,0x246a4,0x246aa,0x246ac,0x246ae,0x246b4,0x246b8,0x246be,0x246c0,0x246c6,0x246ca,0x246ce,0x246d4,0x246d6,0x246dc,0x246e2,0x246e4,0x246ea,0x246f0,0x246f2,0x246f6,0x246f8,0x246fc,0x246fe,0x24700,0x24702,0x24706,0x2470a,0x2470c,0x2470e,0x24710,0x24714,0x2471a,0x24720,0x24726,0x24728,0x2472a,0x2472e,0x24734,0x24736,0x2473a,0x2473c,0x24742,0x24748,0x2474a,0x2474c,0x24750,0x24754,0x2475a,0x24760,0x247ba,0x247bc,0x247c2,0x247c4,0x247ca,0x247d0,0x247d2,0x247d4,0x247de,0x247e2,0x247e4,0x247ea,0x247f0,0x247f6,0x247fc,0x247fe,0x24804,0x24808,0x2480a,0x2480e,0x24818,0x2481a,0x2481c,0x24822,0x24826,0x24828,0x2482e,0x24834,0x2483a,0x24840,0x24846,0x2484c,0x2484e,0x24854,0x24858,0x2485a,0x2485e,0x24968,0x2496a,0x24970,0x2497a,0x2497e,0x24984,0x24988,0x2498e,0x24994,0x2499a,0x249a0,0x249a6,0x249a8,0x249ae,0x249b2,0x249b4,0x249b8,0x249d2,0x249d4,0x249da,0x249e4,0x249e8,0x249ee,0x249f2,0x249f8,0x249fe,0x24a04,0x24a0a,0x24a10,0x24a12,0x24a18,0x24a1c,0x24a1e,0x24a22,0x24aa6,0x24aa8,0x24aae,0x24ab4,0x24aba,0x24ac0,0x24ac6,0x24acc,0x24ace,0x24ad0,0x24ad6,0x24ada,0x24ae0,0x24ae6,0x24aec,0x24af2,0x24af4,0x24afa,0x24afe,0x24b00,0x24b04,0x24b0e,0x24b10,0x24b12,0x24b18,0x24b1c,0x24b1e,0x24b24,0x24b2a,0x24b30,0x24b36,0x24b3c,0x24b42,0x24b48,0x24b4e,0x24b50,0x24b56,0x24b5a,0x24b5c,0x24b60,0x24b6a,0x24b70,0x24b72,0x24b74,0x24b7e,0x24b82,0x24b84,0x24b8a,0x24b90,0x24b96,0x24b9c,0x24b9e,0x24ba4,0x24ba6,0x24bac,0x24bb2,0x24bb8,0x24bbe,0x24bc0,0x24bc6,0x24bca,0x24bcc,0x24bd0,0x24bda,0x24bde,0x24be2,0x24be6,0x24bea,0x24bf0,0x24bf4,0x24bfa,0x24bfc,0x24bfe,0x24c08,0x24c0a,0x24c0e,0x24c12,0x24c18,0x24c1e,0x24c20,0x24c26,0x24c2c,0x24c32,0x24c38,0x24c3a,0x24c40,0x252c4,0x252c6,0x252cc,0x252d0,0x252d6,0x252dc,0x252de,0x252e2,0x252e8,0x252ee,0x252f4,0x252fa,0x252fc,0x25302,0x25308,0x2530a,0x25310,0x25312,0x25314,0x25318,0x2531a,0x2531e,0x25328,0x2532c,0x25332,0x25338,0x2533a,0x2533e,0x25344,0x2534a,0x2534c,0x25350,0x25356,0x2535c,0x2535e,0x25362,0x25368,0x2536e,0x25370,0x25374,0x2537a,0x25380,0x25382,0x25386,0x2538c,0x25392,0x25394,0x2539a,0x253a0,0x253a6,0x253ac,0x253b2,0x253b4,0x253ba,0x253c0,0x253c2,0x253c8,0x253ca,0x253cc,0x253d0,0x253d2,0x253d6,0x253e0,0x253e4,0x253ea,0x253f0,0x253f2,0x253f6,0x253fc,0x25402,0x25404,0x25408,0x2540e,0x25414,0x25416,0x2541a,0x25420,0x25426,0x25428,0x2542e,0x25434,0x25436,0x2543c,0x25442,0x25448,0x2544e,0x25450,0x25456,0x2545a,0x2545c,0x25460,0x2546a,0x2546e,0x25474,0x2547a,0x2547c,0x25480,0x25486,0x2548c,0x25492,0x25494,0x2549a,0x2549c,0x254a2,0x254a8,0x254ae,0x254b4,0x254b6,0x254bc,0x254c0,0x254c2,0x254c6,0x254d0,0x254d2,0x254d8,0x254da,0x254e0,0x254e2,0x254e8,0x254ea,0x254ec,0x254f2,0x254f6,0x254fc,0x254fe,0x25504,0x25506,0x2550c,0x25512,0x25514,0x2551a,0x25520,0x25526,0x2552c,0x25532,0x25538,0x2553a,0x25540,0x25544,0x25546,0x2554a,0x25554,0x25556,0x2555c,0x25562,0x25568,0x25596,0x25598,0x2559e,0x255a4,0x255a8,0x255aa,0x255b0,0x255b2,0x255b8,0x255be,0x255c4,0x255c6,0x255cc,0x255ce,0x255d4,0x255da,0x255e0,0x255e6,0x255ea,0x255ec,0x255f0,0x25614,0x25616,0x25618,0x2561e,0x25622,0x25624,0x2562a,0x2562c,0x25632,0x25634,0x2563a,0x25640,0x25646,0x2564c,0x25652,0x25658,0x2565e,0x25660,0x25666,0x2566a,0x2566c,0x25670,0x256a4,0x256a6,0x256ac,0x256ae,0x256b4,0x256b6,0x256b8,0x256be,0x256c2,0x256c4,0x256ca,0x256d0,0x256d6,0x256dc,0x256e2,0x256e8,0x256ee,0x256f0,0x256f6,0x256fa,0x256fc,0x25700,0x257e4,0x257e8,0x257ee,0x257f4,0x257f6,0x257fc,0x25802,0x25806,0x2580c,0x25812,0x25818,0x2581e,0x25822,0x25824,0x25828,0x25832,0x2583a,0x2583c,0x2583e,0x25844,0x25848,0x2584e,0x25850,0x25856,0x2585c,0x25930,0x25936,0x2593c,0x2593e,0x25944,0x25b0a,0x25b0c,0x25b0e,0x25b14,0x25b1a,0x25b20,0x25b26,0x25b28,0x25b2e,0x25b34,0x25b3a,0x25b40,0x25b46,0x25b48,0x25b4e,0x25b52,0x25b54,0x25b58,0x25b62,0x25b64,0x25b66,0x25b6c,0x25b70,0x25b76,0x25b7c,0x25b7e,0x25b84,0x25b8a,0x25b90,0x25b96,0x25b9c,0x25b9e,0x25ba4,0x25ba8,0x25baa,0x25bae,0x25bb8,0x25bba,0x25bbc,0x25bc2,0x25bc6,0x25bcc,0x25bd2,0x25bd4,0x25bda,0x25be0,0x25be6,0x25bec,0x25bf2,0x25bf4,0x25bfa,0x25bfe,0x25c00,0x25c04,0x25c0e,0x25c10,0x25c16,0x25c18,0x25c1e,0x25c24,0x25c2a,0x25c30,0x25c32,0x25c3c,0x25c3e,0x25c42,0x25c48,0x25c4e,0x25c54,0x25c56,0x25c5c,0x25c60,0x25c62,0x25c66,0x25c70,0x25c76,0x25c7a,0x25c7c,0x25c82,0x25c88,0x25c8a,0x25c90,0x25c96,0x25c9c,0x25ca2,0x25ca4,0x25cae,0x25cb0,0x25cb4,0x25cba,0x25cc0,0x25cc6,0x25ccc,0x25cd2,0x25cd8,0x25cde,0x25ce4,0x25ce6,0x25cea,0x25cf0,0x25cf4,0x25cf6,0x25cfa,0x25d7c,0x25d7e,0x25d84,0x25d8a,0x25d90,0x25d96,0x25d98,0x25d9a,0x25da0,0x25da4,0x25daa,0x25db0,0x25db6,0x25db8,0x25dbe,0x25dc2,0x25dc4,0x25dc8,0x25dd2,0x25dd4,0x25dda,0x25ddc,0x25de2,0x25de4,0x25dea,0x25df0,0x25df2,0x25df8,0x25dfc,0x25e02,0x25e08,0x25e0e,0x25e14,0x25e16,0x25e1c,0x25e22,0x260e0,0x260e8,0x260ea,0x260f0,0x260f2,0x260f8,0x260fe,0x26104,0x2610a,0x26110,0x26114,0x26118,0x2611e,0x26122,0x26128,0x2612c,0x26130,0x26136,0x26138,0x2613c,0x26142,0x26144,0x2614a,0x26150,0x26154,0x26156,0x26158,0x2615a,0x2615e,0x26160,0x26162,0x26166,0x26168,0x2616c,0x2616e,0x26170,0x26176,0x26178,0x2617c,0x26180,0x26184,0x26188,0x2618a,0x2618e,0x26192,0x26198,0x2619c,0x261a0,0x261a4,0x261aa,0x261ae,0x261b4,0x261ba,0x261be,0x261c4,0x261ca,0x261d0,0x261d4,0x261d6,0x261da,0x26216,0x26218,0x2621e,0x26222,0x26224,0x2622a,0x2622c,0x2622e,0x26234,0x26236,0x26238,0x2623e,0x26244,0x2627a,0x26280,0x26286,0x2628c,0x2628e,0x26294,0x26296,0x2629c,0x262a2,0x262a8,0x262ae,0x26330,0x26336,0x2633c,0x26342,0x26344,0x2634a,0x2634e,0x26350,0x26354,0x2635e,0x26364,0x26366,0x2636c,0x26372,0x26378,0x2637a,0x26380,0x26386,0x2638c,0x26392,0x26398,0x2639e,0x263a2,0x263a4,0x263a8,0x263b2,0x263b4,0x263ba,0x263c0,0x263c6,0x263cc,0x263ce,0x263d4,0x263da,0x263e0,0x264fa,0x264fc,0x26502,0x26504,0x2650a,0x26510,0x26512,0x26516,0x2651c,0x26522,0x26528,0x2652e,0x26530,0x26536,0x2653c,0x26544,0x26546,0x2654c,0x26550,0x26552,0x26556,0x26558,0x26560,0x26562,0x26568,0x2656e,0x26570,0x26572,0x26576,0x2657a,0x26e40,0x280b2,0x280b4,0x28b90,0x28b94,0x28b98,0x28b9c,0x2e63c,0x2e644,0x2e64c,0x2e652,0x4dea8,0x4deaa};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions70_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1c37e:return 2;case 0x1c384:return 3;case 0x2380a:return 2;case 0x23816:return 2;case 0x2381c:return 2;case 0x2383e:return 2;case 0x23848:return 2;case 0x23bca:return 2;case 0x23bd0:return 2;case 0x23c8a:return 2;case 0x23cae:return 2;case 0x23cb6:return 2;case 0x23cbc:return 3;case 0x23d42:return 2;case 0x23d48:return 2;case 0x23d4e:return 2;case 0x23d5a:return 2;case 0x23d66:return 2;case 0x23d6c:return 2;case 0x23d78:return 2;case 0x23d80:return 2;case 0x23d94:return 2;case 0x23da4:return 2;case 0x23daa:return 2;case 0x23db6:return 2;case 0x23dda:return 3;case 0x23de6:return 2;case 0x23dec:return 2;case 0x23df6:return 2;case 0x23e16:return 2;case 0x23e1c:return 2;case 0x23e2e:return 2;case 0x23e3c:return 2;case 0x23e58:return 2;case 0x23e60:return 2;case 0x23e8c:return 2;case 0x23e92:return 2;case 0x23eb2:return 2;case 0x23eb8:return 2;case 0x23edc:return 2;case 0x23ee8:return 2;case 0x23f38:return 2;case 0x23f3e:return 2;case 0x23f44:return 2;case 0x23f4a:return 2;case 0x23f8a:return 2;case 0x23f9e:return 2;case 0x23fa4:return 2;case 0x23fb0:return 2;case 0x23fba:return 2;case 0x23fce:return 2;case 0x23fd4:return 2;case 0x23fe2:return 2;case 0x23fe8:return 2;case 0x23ffa:return 2;case 0x24000:return 2;case 0x24014:return 2;case 0x24020:return 2;case 0x24028:return 2;case 0x2403a:return 2;case 0x2404e:return 2;case 0x24056:return 2;case 0x240be:return 2;case 0x240c6:return 2;case 0x240ce:return 2;case 0x240d6:return 2;case 0x240ea:return 2;case 0x24104:return 2;case 0x24110:return 2;case 0x2411c:return 2;case 0x24124:return 2;case 0x241fa:return 2;case 0x24208:return 2;case 0x2420e:return 2;case 0x24216:return 2;case 0x2421e:return 2;case 0x2422a:return 2;case 0x24236:return 2;case 0x2423e:return 2;case 0x24292:return 2;case 0x24298:return 2;case 0x242a0:return 2;case 0x242a8:return 2;case 0x242cc:return 2;case 0x242d8:return 2;case 0x242e0:return 2;case 0x242ec:return 2;case 0x242f8:return 2;case 0x24388:return 2;case 0x2438e:return 2;case 0x2439a:return 2;case 0x24424:return 2;case 0x24430:return 2;case 0x24440:return 2;case 0x2444c:return 2;case 0x244f6:return 2;case 0x244fc:return 2;case 0x24520:return 2;case 0x2452c:return 2;case 0x24530:return 2;case 0x24538:return 2;case 0x2453e:return 2;case 0x24544:return 2;case 0x2455a:return 2;case 0x24562:return 2;case 0x2457e:return 2;case 0x2460c:return 2;case 0x24612:return 2;case 0x24648:return 2;case 0x2464c:return 2;case 0x2465c:return 2;case 0x24668:return 2;case 0x24674:return 2;case 0x2469e:return 2;case 0x246a4:return 2;case 0x246ae:return 2;case 0x246b8:return 2;case 0x246d6:return 2;case 0x246dc:return 2;case 0x246e4:return 2;case 0x24714:return 2;case 0x2471a:return 2;case 0x2472e:return 2;case 0x24742:return 2;case 0x24754:return 2;case 0x2475a:return 2;case 0x247bc:return 2;case 0x247c4:return 2;case 0x247ca:return 2;case 0x247de:return 2;case 0x247e4:return 2;case 0x24822:return 2;case 0x24828:return 2;case 0x2482e:return 2;case 0x24834:return 2;case 0x2497a:return 2;case 0x2497e:return 2;case 0x24984:return 2;case 0x2498e:return 2;case 0x2499a:return 2;case 0x249e4:return 2;case 0x249e8:return 2;case 0x249ee:return 2;case 0x249f8:return 2;case 0x24a04:return 2;case 0x24aa8:return 2;case 0x24aae:return 2;case 0x24aba:return 2;case 0x24ac6:return 2;case 0x24ad6:return 2;case 0x24b18:return 2;case 0x24b1e:return 2;case 0x24b2a:return 2;case 0x24b30:return 2;case 0x24b36:return 2;case 0x24b6a:return 2;case 0x24b7e:return 2;case 0x24b84:return 2;case 0x24b90:return 2;case 0x24b96:return 2;case 0x24b9e:return 2;case 0x24ba6:return 2;case 0x24bea:return 2;case 0x24bf4:return 2;case 0x24c18:return 2;case 0x24c20:return 2;case 0x24c2c:return 2;case 0x24c32:return 2;case 0x24c3a:return 2;case 0x252c6:return 2;case 0x252cc:return 2;case 0x252de:return 2;case 0x252e2:return 2;case 0x252e8:return 2;case 0x252f4:return 2;case 0x25302:return 2;case 0x2530a:return 2;case 0x25328:return 2;case 0x2533a:return 2;case 0x2533e:return 2;case 0x25344:return 2;case 0x2534c:return 2;case 0x2535e:return 2;case 0x25362:return 2;case 0x25368:return 2;case 0x25370:return 2;case 0x25382:return 2;case 0x25386:return 2;case 0x2538c:return 2;case 0x25394:return 2;case 0x253a0:return 2;case 0x253ac:return 2;case 0x253ba:return 2;case 0x253c2:return 2;case 0x253e0:return 2;case 0x253f2:return 2;case 0x253f6:return 2;case 0x253fc:return 2;case 0x25404:return 2;case 0x25416:return 2;case 0x2541a:return 2;case 0x25420:return 2;case 0x25428:return 2;case 0x2542e:return 2;case 0x25436:return 2;case 0x2546a:return 2;case 0x2547c:return 2;case 0x25480:return 2;case 0x25486:return 2;case 0x2548c:return 2;case 0x25494:return 2;case 0x2549c:return 2;case 0x254d2:return 2;case 0x254da:return 2;case 0x254e2:return 2;case 0x254f2:return 2;case 0x254f6:return 2;case 0x254fe:return 2;case 0x25506:return 2;case 0x2550c:return 2;case 0x25514:return 2;case 0x25520:return 2;case 0x25556:return 2;case 0x25562:return 2;case 0x25568:return 3;case 0x255a4:return 2;case 0x255aa:return 2;case 0x255b2:return 2;case 0x255be:return 2;case 0x255c6:return 2;case 0x255ce:return 2;case 0x255da:return 2;case 0x2561e:return 2;case 0x25624:return 2;case 0x2562c:return 2;case 0x25634:return 2;case 0x2563a:return 2;case 0x25646:return 2;case 0x256a6:return 2;case 0x256ae:return 2;case 0x256be:return 2;case 0x256c4:return 2;case 0x256ca:return 2;case 0x256d6:return 2;case 0x257e4:return 2;case 0x257ee:return 2;case 0x25802:return 2;case 0x25806:return 2;case 0x25812:return 2;case 0x25844:return 2;case 0x25848:return 2;case 0x25850:return 2;case 0x25856:return 2;case 0x25930:return 2;case 0x25944:return 2;case 0x25b14:return 2;case 0x25b20:return 2;case 0x25b28:return 2;case 0x25b2e:return 2;case 0x25b6c:return 2;case 0x25b76:return 2;case 0x25b7e:return 2;case 0x25b84:return 2;case 0x25bc2:return 2;case 0x25bcc:return 2;case 0x25bd4:return 2;case 0x25bda:return 2;case 0x25c10:return 2;case 0x25c18:return 2;case 0x25c1e:return 2;case 0x25c2a:return 2;case 0x25c3e:return 2;case 0x25c7c:return 2;case 0x25c82:return 2;case 0x25c8a:return 2;case 0x25c90:return 2;case 0x25c9c:return 2;case 0x25cb0:return 2;case 0x25cba:return 2;case 0x25cc0:return 2;case 0x25cc6:return 2;case 0x25ccc:return 2;case 0x25d7e:return 2;case 0x25d84:return 2;case 0x25d90:return 2;case 0x25da0:return 2;case 0x25dd4:return 2;case 0x25ddc:return 2;case 0x25de4:return 2;case 0x25df8:return 2;case 0x25e02:return 2;case 0x25e0e:return 2;case 0x25e16:return 2;case 0x260ea:return 2;case 0x260f8:return 2;case 0x260fe:return 2;case 0x26104:return 2;case 0x26122:return 2;case 0x26130:return 2;case 0x26144:return 2;case 0x2614a:return 2;case 0x26192:return 2;case 0x261a4:return 2;case 0x261ae:return 2;case 0x261b4:return 2;case 0x261c4:return 2;case 0x26218:return 2;case 0x26224:return 2;case 0x2622e:return 2;case 0x26238:return 2;case 0x2623e:return 2;case 0x26280:return 2;case 0x2628e:return 2;case 0x262a2:return 2;case 0x2635e:return 2;case 0x26366:return 2;case 0x26372:return 2;case 0x26386:return 2;case 0x26392:return 2;case 0x263b4:return 2;case 0x263c0:return 2;case 0x263d4:return 2;case 0x264fc:return 2;case 0x2650a:return 2;case 0x26512:return 2;case 0x2651c:return 2;case 0x26528:return 2;case 0x26530:return 2;case 0x26546:return 2;case 0x26562:return 2;case 0x26568:return 2;case 0x280b4:return 2;case 0x28b9c:return 3;case 0x2e652:return 3;default:return 0;}}
int umk3_native_actions70_step(unsigned pc){if(pc<0x1c378||pc>0x4deaa)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1c378: { next=0x1c37c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=0;break;}
case 0x1c37c: { next=0x1c37e;
if(memcmp(g_rom+pc,"\x20\x41",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=1;break;}
case 0x1c37e: { next=0x1c380;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1c380u);
next=target;
slot=2;break;}
case 0x1c380: { next=0x1c384;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=3;break;}
case 0x1c384: { next=0x1c386;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=4;break;}
case 0x23800: { next=0x23802;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=5;break;}
case 0x23802: { next=0x23804;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=6;break;}
case 0x23804: { next=0x2380a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=7;break;}
case 0x2380a: { next=0x23810;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23810u);
next=target;
slot=8;break;}
case 0x23810: { next=0x23816;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x2b\x00\x6c",6))return 0;
uint32_t value=0x2bu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=9;break;}
case 0x23816: { next=0x2381c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2381cu);
next=target;
slot=10;break;}
case 0x2381c: { next=0x23822;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23822u);
next=target;
slot=11;break;}
case 0x23822: { next=0x23828;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\xf6\x28",6))return 0;
g_cpu.A[1]=0xfff628u;
slot=12;break;}
case 0x23828: { next=0x2382e;
if(memcmp(g_rom+pc,"\xb1\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=13;break;}
case 0x2382e: { next=0x23832;
if(memcmp(g_rom+pc,"\x67\x00\x00\x04",4))return 0;
next=((g_cpu.SR&4)!=0)?0x23834u:next;
slot=14;break;}
case 0x23832: { next=0x23834;
if(memcmp(g_rom+pc,"\x52\x49",2))return 0;
g_cpu.A[1]+=1;
slot=15;break;}
case 0x23834: { next=0x23838;
if(memcmp(g_rom+pc,"\x12\xbc\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=16;break;}
case 0x23838: { next=0x2383e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=17;break;}
case 0x2383e: { next=0x23844;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23844u);
next=target;
slot=18;break;}
case 0x23844: { next=0x23848;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=19;break;}
case 0x23848: { next=0x2384e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2384eu);
next=target;
slot=20;break;}
case 0x2384e: { next=0x23854;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x03",6))return 0;
uint32_t value=0x30003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=21;break;}
case 0x23854: { next=0x23856;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=22;break;}
case 0x23856: { next=0x23858;
if(memcmp(g_rom+pc,"\x74\x01",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[2],4);
slot=23;break;}
case 0x23858: { next=0x2385c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23868u;
slot=24;break;}
case 0x2385c: { next=0x2385e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=25;break;}
case 0x2385e: { next=0x23862;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=26;break;}
case 0x23862: { next=0x23868;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=27;break;}
case 0x23bc0: { next=0x23bc2;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=28;break;}
case 0x23bc2: { next=0x23bc4;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=29;break;}
case 0x23bc4: { next=0x23bca;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=30;break;}
case 0x23bca: { next=0x23bd0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23bd0u);
next=target;
slot=31;break;}
case 0x23bd0: { next=0x23bd6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23bd6u);
next=target;
slot=32;break;}
case 0x23bd6: { next=0x23bda;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23be6u;
slot=33;break;}
case 0x23bda: { next=0x23bdc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=34;break;}
case 0x23bdc: { next=0x23be0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=35;break;}
case 0x23be0: { next=0x23be6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\x8a",6))return 0;
next=0x23c8au;
slot=36;break;}
case 0x23c8a: { next=0x23c90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3c\xa8",6))return 0;
uint32_t target=0x23ca8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23c90u);
next=target;
slot=37;break;}
case 0x23c90: { next=0x23c96;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=38;break;}
case 0x23c96: { next=0x23c9a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=39;break;}
case 0x23c9a: { next=0x23ca0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x03",6))return 0;
uint32_t value=0x30003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=40;break;}
case 0x23ca0: { next=0x23ca2;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=41;break;}
case 0x23ca2: { next=0x23ca4;
if(memcmp(g_rom+pc,"\x74\x04",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[2],4);
slot=42;break;}
case 0x23ca4: { next=0x23ca8;
if(memcmp(g_rom+pc,"\x60\x00\x5a\xfa",4))return 0;
next=(1)?0x297a0u:next;
slot=43;break;}
case 0x23ca8: { next=0x23cae;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=44;break;}
case 0x23cae: { next=0x23cb4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23cb4u);
next=target;
slot=45;break;}
case 0x23cb4: { next=0x23cb6;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=46;break;}
case 0x23cb6: { next=0x23cbc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23cbcu);
next=target;
slot=47;break;}
case 0x23cbc: { next=0x23cbe;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=48;break;}
case 0x23d38: { next=0x23d3a;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=49;break;}
case 0x23d3a: { next=0x23d3c;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=50;break;}
case 0x23d3c: { next=0x23d42;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=51;break;}
case 0x23d42: { next=0x23d48;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d48u);
next=target;
slot=52;break;}
case 0x23d48: { next=0x23d4e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3d\xc8",6))return 0;
uint32_t target=0x23dc8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d4eu);
next=target;
slot=53;break;}
case 0x23d4e: { next=0x23d54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d54u);
next=target;
slot=54;break;}
case 0x23d54: { next=0x23d5a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x05\x00\x0a",6))return 0;
uint32_t value=0x5000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=55;break;}
case 0x23d5a: { next=0x23d60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d60u);
next=target;
slot=56;break;}
case 0x23d60: { next=0x23d66;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=57;break;}
case 0x23d66: { next=0x23d6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d6cu);
next=target;
slot=58;break;}
case 0x23d6c: { next=0x23d72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d72u);
next=target;
slot=59;break;}
case 0x23d72: { next=0x23d78;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=60;break;}
case 0x23d78: { next=0x23d7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d7eu);
next=target;
slot=61;break;}
case 0x23d7e: { next=0x23d80;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=62;break;}
case 0x23d80: { next=0x23d86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d86u);
next=target;
slot=63;break;}
case 0x23d86: { next=0x23d8c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[3]=value;
slot=64;break;}
case 0x23d8c: { next=0x23d92;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[2]=value;
slot=65;break;}
case 0x23d92: { next=0x23d94;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=66;break;}
case 0x23d94: { next=0x23d9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23d9au);
next=target;
slot=67;break;}
case 0x23d9a: { next=0x23d9c;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=68;break;}
case 0x23d9c: { next=0x23d9e;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=69;break;}
case 0x23d9e: { next=0x23da2;
if(memcmp(g_rom+pc,"\x66\x00\x00\x16",4))return 0;
next=((g_cpu.SR&4)==0)?0x23db6u:next;
slot=70;break;}
case 0x23da2: { next=0x23da4;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=71;break;}
case 0x23da4: { next=0x23daa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23daau);
next=target;
slot=72;break;}
case 0x23daa: { next=0x23db0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23db0u);
next=target;
slot=73;break;}
case 0x23db0: { next=0x23db6;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[2]=value;
slot=74;break;}
case 0x23db6: { next=0x23dbc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23dbcu);
next=target;
slot=75;break;}
case 0x23dbc: { next=0x23dbe;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=76;break;}
case 0x23dbe: { next=0x23dc0;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=77;break;}
case 0x23dc0: { next=0x23dc4;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd0",4))return 0;
next=((g_cpu.SR&4)==0)?0x23d92u:next;
slot=78;break;}
case 0x23dc4: { next=0x23dc8;
if(memcmp(g_rom+pc,"\x60\x00\x30\x66",4))return 0;
next=(1)?0x26e2cu:next;
slot=79;break;}
case 0x23dc8: { next=0x23dcc;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=80;break;}
case 0x23dcc: { next=0x23dd0;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=81;break;}
case 0x23dd0: { next=0x23dd2;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=82;break;}
case 0x23dd2: { next=0x23dd6;
if(memcmp(g_rom+pc,"\x6e\x00\x00\x06",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x23ddau:next;
slot=83;break;}
case 0x23dd6: { next=0x23dda;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=84;break;}
case 0x23dda: { next=0x23ddc;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=85;break;}
case 0x23ddc: { next=0x23dde;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=86;break;}
case 0x23dde: { next=0x23de0;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=87;break;}
case 0x23de0: { next=0x23de6;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=88;break;}
case 0x23de6: { next=0x23dec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23decu);
next=target;
slot=89;break;}
case 0x23dec: { next=0x23df2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23df2u);
next=target;
slot=90;break;}
case 0x23df2: { next=0x23df6;
if(memcmp(g_rom+pc,"\x65\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x23e10u:next;
slot=91;break;}
case 0x23df6: { next=0x23dfc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3f\x06",6))return 0;
uint32_t target=0x23f06u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23dfcu);
next=target;
slot=92;break;}
case 0x23dfc: { next=0x23e00;
if(memcmp(g_rom+pc,"\x67\x00\x8c\x0a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1ca08u:next;
slot=93;break;}
case 0x23e00: { next=0x23e04;
if(memcmp(g_rom+pc,"\x22\x36\x08\x14",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=94;break;}
case 0x23e04: { next=0x23e08;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=95;break;}
case 0x23e08: { next=0x23e0c;
if(memcmp(g_rom+pc,"\x62\x00\x00\x06",4))return 0;
next=((g_cpu.SR&5)==0)?0x23e10u:next;
slot=96;break;}
case 0x23e0c: { next=0x23e10;
if(memcmp(g_rom+pc,"\x60\x00\x8b\xfa",4))return 0;
next=(1)?0x1ca08u:next;
slot=97;break;}
case 0x23e10: { next=0x23e16;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x26\x00\x6c",6))return 0;
uint32_t value=0x26u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=98;break;}
case 0x23e16: { next=0x23e1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e1cu);
next=target;
slot=99;break;}
case 0x23e1c: { next=0x23e22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e22u);
next=target;
slot=100;break;}
case 0x23e22: { next=0x23e28;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x28\x00\x3e",6))return 0;
uint32_t value=0x628u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=101;break;}
case 0x23e28: { next=0x23e2e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=102;break;}
case 0x23e2e: { next=0x23e34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e34u);
next=target;
slot=103;break;}
case 0x23e34: { next=0x23e3c;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x50\x00\xff\xc4\xa4",8))return 0;
uint32_t value=0x50u & 0xffffu;
m68k_write16(0xffc4a4u,(uint16_t)(value));
render_nz(value,2);
slot=104;break;}
case 0x23e3c: { next=0x23e42;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e42u);
next=target;
slot=105;break;}
case 0x23e42: { next=0x23e46;
if(memcmp(g_rom+pc,"\x65\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x23e4eu:next;
slot=106;break;}
case 0x23e46: { next=0x23e4e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x38\x00\xff\xc4\xa4",8))return 0;
uint32_t value=0x38u & 0xffffu;
m68k_write16(0xffc4a4u,(uint16_t)(value));
render_nz(value,2);
slot=107;break;}
case 0x23e4e: { next=0x23e56;
if(memcmp(g_rom+pc,"\x3b\x79\x00\xff\xc4\xa4\x00\x62",8))return 0;
uint32_t value=m68k_read16(0xffc4a4u);
m68k_write16((uint32_t)(g_cpu.A[5] + (98)),(uint16_t)(value));
render_nz(value,2);
slot=108;break;}
case 0x23e56: { next=0x23e58;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=109;break;}
case 0x23e58: { next=0x23e5e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e5eu);
next=target;
slot=110;break;}
case 0x23e5e: { next=0x23e60;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=111;break;}
case 0x23e60: { next=0x23e66;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e66u);
next=target;
slot=112;break;}
case 0x23e66: { next=0x23e6a;
if(memcmp(g_rom+pc,"\x34\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=113;break;}
case 0x23e6a: { next=0x23e6c;
if(memcmp(g_rom+pc,"\x36\x02",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=114;break;}
case 0x23e6c: { next=0x23e6e;
if(memcmp(g_rom+pc,"\x94\x4a",2))return 0;
uint32_t b=g_cpu.A[2] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=115;break;}
case 0x23e6e: { next=0x23e70;
if(memcmp(g_rom+pc,"\x96\x4b",2))return 0;
uint32_t b=g_cpu.A[3] & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=116;break;}
case 0x23e70: { next=0x23e72;
if(memcmp(g_rom+pc,"\x4a\x42",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
render_nz(value,2);
slot=117;break;}
case 0x23e72: { next=0x23e76;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x23e78u:next;
slot=118;break;}
case 0x23e76: { next=0x23e78;
if(memcmp(g_rom+pc,"\x44\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=119;break;}
case 0x23e78: { next=0x23e7a;
if(memcmp(g_rom+pc,"\x4a\x43",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
render_nz(value,2);
slot=120;break;}
case 0x23e7a: { next=0x23e7e;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x23e80u:next;
slot=121;break;}
case 0x23e7e: { next=0x23e80;
if(memcmp(g_rom+pc,"\x44\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=122;break;}
case 0x23e80: { next=0x23e82;
if(memcmp(g_rom+pc,"\xb6\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=123;break;}
case 0x23e82: { next=0x23e86;
if(memcmp(g_rom+pc,"\x65\x00\x00\x28",4))return 0;
next=((g_cpu.SR&1)!=0)?0x23eacu:next;
slot=124;break;}
case 0x23e86: { next=0x23e8c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=125;break;}
case 0x23e8c: { next=0x23e92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e92u);
next=target;
slot=126;break;}
case 0x23e92: { next=0x23e98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3e\xd6",6))return 0;
uint32_t target=0x23ed6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23e98u);
next=target;
slot=127;break;}
case 0x23e98: { next=0x23e9c;
if(memcmp(g_rom+pc,"\x34\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=128;break;}
case 0x23e9c: { next=0x23e9e;
if(memcmp(g_rom+pc,"\x94\x4b",2))return 0;
uint32_t b=g_cpu.A[3] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=129;break;}
case 0x23e9e: { next=0x23ea2;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x23ea4u:next;
slot=130;break;}
case 0x23ea2: { next=0x23ea4;
if(memcmp(g_rom+pc,"\x44\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=131;break;}
case 0x23ea4: { next=0x23ea8;
if(memcmp(g_rom+pc,"\x0c\x42\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=132;break;}
case 0x23ea8: { next=0x23eac;
if(memcmp(g_rom+pc,"\x62\x00\xff\xe8",4))return 0;
next=((g_cpu.SR&5)==0)?0x23e92u:next;
slot=133;break;}
case 0x23eac: { next=0x23eb2;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xff\x00\x00",6))return 0;
uint32_t value=0xffff0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=134;break;}
case 0x23eb2: { next=0x23eb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23eb8u);
next=target;
slot=135;break;}
case 0x23eb8: { next=0x23ebe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3e\xd6",6))return 0;
uint32_t target=0x23ed6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23ebeu);
next=target;
slot=136;break;}
case 0x23ebe: { next=0x23ec2;
if(memcmp(g_rom+pc,"\x34\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=137;break;}
case 0x23ec2: { next=0x23ec4;
if(memcmp(g_rom+pc,"\x94\x4a",2))return 0;
uint32_t b=g_cpu.A[2] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=138;break;}
case 0x23ec4: { next=0x23ec8;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x23ecau:next;
slot=139;break;}
case 0x23ec8: { next=0x23eca;
if(memcmp(g_rom+pc,"\x44\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=140;break;}
case 0x23eca: { next=0x23ece;
if(memcmp(g_rom+pc,"\x0c\x42\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=141;break;}
case 0x23ece: { next=0x23ed2;
if(memcmp(g_rom+pc,"\x62\x00\xff\xe8",4))return 0;
next=((g_cpu.SR&5)==0)?0x23eb8u:next;
slot=142;break;}
case 0x23ed2: { next=0x23ed6;
if(memcmp(g_rom+pc,"\x60\x00\xff\xb2",4))return 0;
next=(1)?0x23e86u:next;
slot=143;break;}
case 0x23ed6: { next=0x23ed8;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=144;break;}
case 0x23ed8: { next=0x23eda;
if(memcmp(g_rom+pc,"\x29\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=145;break;}
case 0x23eda: { next=0x23edc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=146;break;}
case 0x23edc: { next=0x23ee2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23ee2u);
next=target;
slot=147;break;}
case 0x23ee2: { next=0x23ee8;
if(memcmp(g_rom+pc,"\x23\xdc\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=148;break;}
case 0x23ee8: { next=0x23eee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23eeeu);
next=target;
slot=149;break;}
case 0x23eee: { next=0x23ef2;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x62",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (98)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=150;break;}
case 0x23ef2: { next=0x23ef4;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=151;break;}
case 0x23ef4: { next=0x23ef8;
if(memcmp(g_rom+pc,"\x67\x00\x2f\x36",4))return 0;
next=((g_cpu.SR&4)!=0)?0x26e2cu:next;
slot=152;break;}
case 0x23ef8: { next=0x23efc;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x62",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (98)),(uint16_t)(value));
render_nz(value,2);
slot=153;break;}
case 0x23efc: { next=0x23f02;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=154;break;}
case 0x23f02: { next=0x23f06;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=155;break;}
case 0x23f06: { next=0x23f0c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x08\x07",6))return 0;
uint32_t value=0x807u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=156;break;}
case 0x23f0c: { next=0x23f10;
if(memcmp(g_rom+pc,"\x32\x28\x00\x2c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (44)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=157;break;}
case 0x23f10: { next=0x23f14;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=158;break;}
case 0x23f14: { next=0x23f18;
if(memcmp(g_rom+pc,"\x67\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)!=0)?0x23f1eu:next;
slot=159;break;}
case 0x23f18: { next=0x23f1e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x07\x07",6))return 0;
uint32_t value=0x707u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=160;break;}
case 0x23f1e: { next=0x23f20;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=161;break;}
case 0x23f20: { next=0x23f22;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=162;break;}
case 0x23f22: { next=0x23f28;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x45\x6a",6))return 0;
next=0x1456au;
slot=163;break;}
case 0x23f28: { next=0x23f2e;
if(memcmp(g_rom+pc,"\x3b\x7c\x02\x19\x00\x6c",6))return 0;
uint32_t value=0x219u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=164;break;}
case 0x23f2e: { next=0x23f30;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=165;break;}
case 0x23f30: { next=0x23f32;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=166;break;}
case 0x23f32: { next=0x23f38;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=167;break;}
case 0x23f38: { next=0x23f3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23f3eu);
next=target;
slot=168;break;}
case 0x23f3e: { next=0x23f44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x6e\x32",6))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23f44u);
next=target;
slot=169;break;}
case 0x23f44: { next=0x23f4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23f4au);
next=target;
slot=170;break;}
case 0x23f4a: { next=0x23f50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23f50u);
next=target;
slot=171;break;}
case 0x23f50: { next=0x23f56;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfc\x80\x00",6))return 0;
uint32_t value=0xfffc8000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=172;break;}
case 0x23f56: { next=0x23f5c;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=173;break;}
case 0x23f5c: { next=0x23f62;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=174;break;}
case 0x23f62: { next=0x23f64;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=175;break;}
case 0x23f64: { next=0x23f66;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=176;break;}
case 0x23f66: { next=0x23f6c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x46",6))return 0;
uint32_t value=0x46u & 0xffffffffu;
g_cpu.A[1]=value;
slot=177;break;}
case 0x23f6c: { next=0x23f70;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23f7cu;
slot=178;break;}
case 0x23f70: { next=0x23f72;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=179;break;}
case 0x23f72: { next=0x23f76;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=180;break;}
case 0x23f76: { next=0x23f7c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=181;break;}
case 0x23f80: { next=0x23f86;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x18",6))return 0;
uint32_t value=0x218u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=182;break;}
case 0x23f86: { next=0x23f8a;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=183;break;}
case 0x23f8a: { next=0x23f90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23f90u);
next=target;
slot=184;break;}
case 0x23f90: { next=0x23f96;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=185;break;}
case 0x23f96: { next=0x23f98;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=186;break;}
case 0x23f98: { next=0x23f9e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=187;break;}
case 0x23f9e: { next=0x23fa4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23fa4u);
next=target;
slot=188;break;}
case 0x23fa4: { next=0x23faa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x6e\x32",6))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23faau);
next=target;
slot=189;break;}
case 0x23faa: { next=0x23fb0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[3]=value;
slot=190;break;}
case 0x23fb0: { next=0x23fb6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23fb6u);
next=target;
slot=191;break;}
case 0x23fb6: { next=0x23fba;
if(memcmp(g_rom+pc,"\x60\x00\x25\xc2",4))return 0;
next=(1)?0x2657au:next;
slot=192;break;}
case 0x23fba: { next=0x23fc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23fc0u);
next=target;
slot=193;break;}
case 0x23fc0: { next=0x23fc4;
if(memcmp(g_rom+pc,"\x65\x00\x2e\x6a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x26e2cu:next;
slot=194;break;}
case 0x23fc4: { next=0x23fc6;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=195;break;}
case 0x23fc6: { next=0x23fc8;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=196;break;}
case 0x23fc8: { next=0x23fce;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=197;break;}
case 0x23fce: { next=0x23fd4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23fd4u);
next=target;
slot=198;break;}
case 0x23fd4: { next=0x23fda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x48\x96",6))return 0;
uint32_t target=0x14896u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23fdau);
next=target;
slot=199;break;}
case 0x23fda: { next=0x23fe0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[2]=value;
slot=200;break;}
case 0x23fe0: { next=0x23fe2;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=201;break;}
case 0x23fe2: { next=0x23fe8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23fe8u);
next=target;
slot=202;break;}
case 0x23fe8: { next=0x23fee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23feeu);
next=target;
slot=203;break;}
case 0x23fee: { next=0x23ff0;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=204;break;}
case 0x23ff0: { next=0x23ff2;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=205;break;}
case 0x23ff2: { next=0x23ff6;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x23fe0u:next;
slot=206;break;}
case 0x23ff6: { next=0x23ffa;
if(memcmp(g_rom+pc,"\x60\x00\x2e\x34",4))return 0;
next=(1)?0x26e2cu:next;
slot=207;break;}
case 0x23ffa: { next=0x24000;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24000u);
next=target;
slot=208;break;}
case 0x24000: { next=0x24006;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24006u);
next=target;
slot=209;break;}
case 0x24006: { next=0x2400c;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=210;break;}
case 0x2400c: { next=0x2400e;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=211;break;}
case 0x2400e: { next=0x24014;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=212;break;}
case 0x24014: { next=0x2401a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2401au);
next=target;
slot=213;break;}
case 0x2401a: { next=0x24020;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x03",6))return 0;
uint32_t value=0x30003u & 0xffffffffu;
g_cpu.A[3]=value;
slot=214;break;}
case 0x24020: { next=0x24026;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24026u);
next=target;
slot=215;break;}
case 0x24026: { next=0x24028;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=216;break;}
case 0x24028: { next=0x2402e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2402eu);
next=target;
slot=217;break;}
case 0x2402e: { next=0x24032;
if(memcmp(g_rom+pc,"\x60\x00\x25\x4a",4))return 0;
next=(1)?0x2657au:next;
slot=218;break;}
case 0x24032: { next=0x24038;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x26\x00\x6c",6))return 0;
uint32_t value=0x626u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=219;break;}
case 0x24038: { next=0x2403a;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=220;break;}
case 0x2403a: { next=0x24040;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24040u);
next=target;
slot=221;break;}
case 0x24040: { next=0x24046;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=222;break;}
case 0x24046: { next=0x24048;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=223;break;}
case 0x24048: { next=0x2404e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=224;break;}
case 0x2404e: { next=0x24054;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24054u);
next=target;
slot=225;break;}
case 0x24054: { next=0x24056;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=226;break;}
case 0x24056: { next=0x2405c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2405cu);
next=target;
slot=227;break;}
case 0x2405c: { next=0x24060;
if(memcmp(g_rom+pc,"\x60\x00\x25\x1c",4))return 0;
next=(1)?0x2657au:next;
slot=228;break;}
case 0x240b8: { next=0x240be;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x06",6))return 0;
uint32_t value=0x40006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=229;break;}
case 0x240be: { next=0x240c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x240c4u);
next=target;
slot=230;break;}
case 0x240c4: { next=0x240c6;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=231;break;}
case 0x240c6: { next=0x240cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x240ccu);
next=target;
slot=232;break;}
case 0x240cc: { next=0x240ce;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=233;break;}
case 0x240ce: { next=0x240d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x240d4u);
next=target;
slot=234;break;}
case 0x240d4: { next=0x240d6;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=235;break;}
case 0x240d6: { next=0x240dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x240dcu);
next=target;
slot=236;break;}
case 0x240dc: { next=0x240e2;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xb2",6))return 0;
uint32_t value=0x260b2u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=237;break;}
case 0x240e2: { next=0x240e4;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=238;break;}
case 0x240e4: { next=0x240ea;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=239;break;}
case 0x240ea: { next=0x240f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x240f0u);
next=target;
slot=240;break;}
case 0x240f0: { next=0x240f6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=241;break;}
case 0x240f6: { next=0x240fa;
if(memcmp(g_rom+pc,"\x60\x00\x24\x88",4))return 0;
next=(1)?0x26580u:next;
slot=242;break;}
case 0x240fa: { next=0x240fc;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=243;break;}
case 0x240fc: { next=0x240fe;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=244;break;}
case 0x240fe: { next=0x24104;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=245;break;}
case 0x24104: { next=0x2410a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2410au);
next=target;
slot=246;break;}
case 0x2410a: { next=0x24110;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=247;break;}
case 0x24110: { next=0x24116;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x1c",6))return 0;
uint32_t target=0x1bd1cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24116u);
next=target;
slot=248;break;}
case 0x24116: { next=0x2411c;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x24\x00\x3e",6))return 0;
uint32_t value=0x624u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=249;break;}
case 0x2411c: { next=0x24122;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24122u);
next=target;
slot=250;break;}
case 0x24122: { next=0x24124;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=251;break;}
case 0x24124: { next=0x2412a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2412au);
next=target;
slot=252;break;}
case 0x2412a: { next=0x2412e;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xa8",4))return 0;
uint32_t b=0xa8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=253;break;}
case 0x2412e: { next=0x24132;
if(memcmp(g_rom+pc,"\x62\x00\x00\x08",4))return 0;
next=((g_cpu.SR&5)==0)?0x24138u:next;
slot=254;break;}
case 0x24132: { next=0x24138;
if(memcmp(g_rom+pc,"\x2c\x3c\xff\xff\x00\x00",6))return 0;
uint32_t value=0xffff0000u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=255;break;}
case 0x24138: { next=0x2413c;
if(memcmp(g_rom+pc,"\x21\x46\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[6] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=256;break;}
case 0x2413c: { next=0x2413e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=257;break;}
case 0x2413e: { next=0x24140;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=258;break;}
case 0x24140: { next=0x24142;
if(memcmp(g_rom+pc,"\x74\x08",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[2],4);
slot=259;break;}
case 0x24142: { next=0x24146;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24152u;
slot=260;break;}
case 0x24146: { next=0x24148;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=261;break;}
case 0x24148: { next=0x2414c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=262;break;}
case 0x2414c: { next=0x24152;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=263;break;}
case 0x241f8: { next=0x241fa;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=264;break;}
case 0x241fa: { next=0x24200;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x46\x28",6))return 0;
uint32_t target=0x24628u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24200u);
next=target;
slot=265;break;}
case 0x24200: { next=0x24202;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=266;break;}
case 0x24202: { next=0x24208;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=267;break;}
case 0x24208: { next=0x2420e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2420eu);
next=target;
slot=268;break;}
case 0x2420e: { next=0x24214;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24214u);
next=target;
slot=269;break;}
case 0x24214: { next=0x24216;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=270;break;}
case 0x24216: { next=0x2421c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2421cu);
next=target;
slot=271;break;}
case 0x2421c: { next=0x2421e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=272;break;}
case 0x2421e: { next=0x24224;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24224u);
next=target;
slot=273;break;}
case 0x24224: { next=0x2422a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=274;break;}
case 0x2422a: { next=0x24230;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24230u);
next=target;
slot=275;break;}
case 0x24230: { next=0x24236;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=276;break;}
case 0x24236: { next=0x2423c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2423cu);
next=target;
slot=277;break;}
case 0x2423c: { next=0x2423e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=278;break;}
case 0x2423e: { next=0x24244;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24244u);
next=target;
slot=279;break;}
case 0x24244: { next=0x2424a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x24",6))return 0;
uint32_t value=0x24u & 0xffffffffu;
g_cpu.A[2]=value;
slot=280;break;}
case 0x2424a: { next=0x24252;
if(memcmp(g_rom+pc,"\x2b\x7c\x00\x00\x00\x07\x00\x62",8))return 0;
uint32_t value=0x7u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (98)),(uint32_t)(value));
render_nz(value,4);
slot=281;break;}
case 0x24252: { next=0x24256;
if(memcmp(g_rom+pc,"\x60\x00\x22\xf8",4))return 0;
next=(1)?0x2654cu:next;
slot=282;break;}
case 0x24256: { next=0x2425c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=283;break;}
case 0x24274: { next=0x2427c;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=284;break;}
case 0x2427c: { next=0x24282;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x1d\x00\x6c",6))return 0;
uint32_t value=0x1du & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (108)),(uint16_t)(value));
render_nz(value,2);
slot=285;break;}
case 0x24282: { next=0x24288;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x23\x00\x3e",6))return 0;
uint32_t value=0x623u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=286;break;}
case 0x24288: { next=0x2428a;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=287;break;}
case 0x2428a: { next=0x2428c;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=288;break;}
case 0x2428c: { next=0x24292;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=289;break;}
case 0x24292: { next=0x24296;
if(memcmp(g_rom+pc,"\x61\x00\x1c\xd4",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24296u);
next=target;
slot=290;break;}
case 0x24296: { next=0x24298;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=291;break;}
case 0x24298: { next=0x2429e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2429eu);
next=target;
slot=292;break;}
case 0x2429e: { next=0x242a0;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=293;break;}
case 0x242a0: { next=0x242a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242a6u);
next=target;
slot=294;break;}
case 0x242a6: { next=0x242a8;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=295;break;}
case 0x242a8: { next=0x242ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242aeu);
next=target;
slot=296;break;}
case 0x242ae: { next=0x242b2;
if(memcmp(g_rom+pc,"\x26\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[3]=value;
slot=297;break;}
case 0x242b2: { next=0x242b6;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=298;break;}
case 0x242b6: { next=0x242ba;
if(memcmp(g_rom+pc,"\x0c\x40\x01\x1a",4))return 0;
uint32_t b=0x11au & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=299;break;}
case 0x242ba: { next=0x242be;
if(memcmp(g_rom+pc,"\x67\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)!=0)?0x242a6u:next;
slot=300;break;}
case 0x242be: { next=0x242c2;
if(memcmp(g_rom+pc,"\x60\x00\x2b\x6c",4))return 0;
next=(1)?0x26e2cu:next;
slot=301;break;}
case 0x242c2: { next=0x242c4;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=302;break;}
case 0x242c4: { next=0x242c6;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=303;break;}
case 0x242c6: { next=0x242cc;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=304;break;}
case 0x242cc: { next=0x242d0;
if(memcmp(g_rom+pc,"\x61\x00\x1c\x9a",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242d0u);
next=target;
slot=305;break;}
case 0x242d0: { next=0x242d6;
if(memcmp(g_rom+pc,"\x02\x68\xff\xef\x00\x26",6))return 0;
uint32_t b=0xffefu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
uint32_t value=a&b;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=306;break;}
case 0x242d6: { next=0x242d8;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=307;break;}
case 0x242d8: { next=0x242de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242deu);
next=target;
slot=308;break;}
case 0x242de: { next=0x242e0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=309;break;}
case 0x242e0: { next=0x242e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242e6u);
next=target;
slot=310;break;}
case 0x242e6: { next=0x242ec;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=311;break;}
case 0x242ec: { next=0x242f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242f2u);
next=target;
slot=312;break;}
case 0x242f2: { next=0x242f8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x0c",6))return 0;
uint32_t value=0x3000cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=313;break;}
case 0x242f8: { next=0x242fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x242feu);
next=target;
slot=314;break;}
case 0x242fe: { next=0x24304;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x0d",6))return 0;
uint32_t value=0x4000du & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=315;break;}
case 0x24304: { next=0x24308;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24314u;
slot=316;break;}
case 0x24308: { next=0x2430a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=317;break;}
case 0x2430a: { next=0x2430e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=318;break;}
case 0x2430e: { next=0x24314;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=319;break;}
case 0x2437e: { next=0x24380;
if(memcmp(g_rom+pc,"\x7c\x07",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[6],4);
slot=320;break;}
case 0x24380: { next=0x24382;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=321;break;}
case 0x24382: { next=0x24388;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=322;break;}
case 0x24388: { next=0x2438c;
if(memcmp(g_rom+pc,"\x61\x00\x1b\xde",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2438cu);
next=target;
slot=323;break;}
case 0x2438c: { next=0x2438e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=324;break;}
case 0x2438e: { next=0x24394;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24394u);
next=target;
slot=325;break;}
case 0x24394: { next=0x2439a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=326;break;}
case 0x2439a: { next=0x243a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x243a0u);
next=target;
slot=327;break;}
case 0x243a0: { next=0x243a6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x80\x00",6))return 0;
uint32_t value=0x38000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=328;break;}
case 0x243a6: { next=0x243ac;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=329;break;}
case 0x243ac: { next=0x243b2;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=330;break;}
case 0x243b2: { next=0x243b4;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=331;break;}
case 0x243b4: { next=0x243b6;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=332;break;}
case 0x243b6: { next=0x243bc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=333;break;}
case 0x243bc: { next=0x243c0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x243ccu;
slot=334;break;}
case 0x243c0: { next=0x243c2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=335;break;}
case 0x243c2: { next=0x243c6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=336;break;}
case 0x243c6: { next=0x243cc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=337;break;}
case 0x24422: { next=0x24424;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=338;break;}
case 0x24424: { next=0x24428;
if(memcmp(g_rom+pc,"\x61\x00\x02\x02",4))return 0;
uint32_t target=0x24628u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24428u);
next=target;
slot=339;break;}
case 0x24428: { next=0x2442a;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=340;break;}
case 0x2442a: { next=0x24430;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=341;break;}
case 0x24430: { next=0x24434;
if(memcmp(g_rom+pc,"\x61\x00\x1b\x36",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24434u);
next=target;
slot=342;break;}
case 0x24434: { next=0x2443a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x03\x0b",6))return 0;
uint32_t value=0x30bu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=343;break;}
case 0x2443a: { next=0x2443e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=344;break;}
case 0x2443e: { next=0x24440;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=345;break;}
case 0x24440: { next=0x24446;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24446u);
next=target;
slot=346;break;}
case 0x24446: { next=0x2444c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=347;break;}
case 0x2444c: { next=0x24452;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24452u);
next=target;
slot=348;break;}
case 0x24452: { next=0x24454;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=349;break;}
case 0x24454: { next=0x24458;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24464u;
slot=350;break;}
case 0x24458: { next=0x2445a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=351;break;}
case 0x2445a: { next=0x2445e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=352;break;}
case 0x2445e: { next=0x24464;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=353;break;}
case 0x244f0: { next=0x244f6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=354;break;}
case 0x244f6: { next=0x244fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x244fcu);
next=target;
slot=355;break;}
case 0x244fc: { next=0x24502;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24502u);
next=target;
slot=356;break;}
case 0x24502: { next=0x24506;
if(memcmp(g_rom+pc,"\x64\x00\x20\x76",4))return 0;
next=((g_cpu.SR&1)==0)?0x2657au:next;
slot=357;break;}
case 0x24506: { next=0x24508;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=358;break;}
case 0x24508: { next=0x2450a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=359;break;}
case 0x2450a: { next=0x24510;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=360;break;}
case 0x24510: { next=0x24512;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=361;break;}
case 0x24512: { next=0x24516;
if(memcmp(g_rom+pc,"\x60\x00\x26\xa0",4))return 0;
next=(1)?0x26bb4u:next;
slot=362;break;}
case 0x24516: { next=0x2451e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=363;break;}
case 0x2451e: { next=0x24520;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=364;break;}
case 0x24520: { next=0x24524;
if(memcmp(g_rom+pc,"\x61\x00\x01\x06",4))return 0;
uint32_t target=0x24628u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24524u);
next=target;
slot=365;break;}
case 0x24524: { next=0x24526;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=366;break;}
case 0x24526: { next=0x2452c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=367;break;}
case 0x2452c: { next=0x24530;
if(memcmp(g_rom+pc,"\x61\x00\x1a\x3a",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24530u);
next=target;
slot=368;break;}
case 0x24530: { next=0x24536;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc2",6))return 0;
uint32_t target=0x293c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24536u);
next=target;
slot=369;break;}
case 0x24536: { next=0x24538;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=370;break;}
case 0x24538: { next=0x2453e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2453eu);
next=target;
slot=371;break;}
case 0x2453e: { next=0x24544;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x90",6))return 0;
uint32_t target=0x28b90u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24544u);
next=target;
slot=372;break;}
case 0x24544: { next=0x2454a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2454au);
next=target;
slot=373;break;}
case 0x2454a: { next=0x24550;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x07",6))return 0;
uint32_t value=0x607u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=374;break;}
case 0x24550: { next=0x24554;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=375;break;}
case 0x24554: { next=0x2455a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=376;break;}
case 0x2455a: { next=0x24560;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24560u);
next=target;
slot=377;break;}
case 0x24560: { next=0x24562;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=378;break;}
case 0x24562: { next=0x24568;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24568u);
next=target;
slot=379;break;}
case 0x24568: { next=0x2456e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=380;break;}
case 0x2456e: { next=0x24574;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x20\x00",6))return 0;
uint32_t value=0x2000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=381;break;}
case 0x24574: { next=0x24576;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=382;break;}
case 0x24576: { next=0x2457a;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=383;break;}
case 0x2457a: { next=0x2457c;
if(memcmp(g_rom+pc,"\x97\xca",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[3]-=value;
slot=384;break;}
case 0x2457c: { next=0x2457e;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=385;break;}
case 0x2457e: { next=0x24584;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24584u);
next=target;
slot=386;break;}
case 0x24584: { next=0x24588;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24594u;
slot=387;break;}
case 0x24588: { next=0x2458a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=388;break;}
case 0x2458a: { next=0x2458e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=389;break;}
case 0x2458e: { next=0x24594;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x46\x0a",6))return 0;
next=0x2460au;
slot=390;break;}
case 0x2460a: { next=0x2460c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=391;break;}
case 0x2460c: { next=0x24612;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24612u);
next=target;
slot=392;break;}
case 0x24612: { next=0x24618;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24618u);
next=target;
slot=393;break;}
case 0x24618: { next=0x2461a;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=394;break;}
case 0x2461a: { next=0x2461c;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=395;break;}
case 0x2461c: { next=0x24622;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=396;break;}
case 0x24622: { next=0x24624;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=397;break;}
case 0x24624: { next=0x24628;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=398;break;}
case 0x24636: { next=0x2463e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=399;break;}
case 0x2463e: { next=0x24640;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=400;break;}
case 0x24640: { next=0x24642;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=401;break;}
case 0x24642: { next=0x24648;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=402;break;}
case 0x24648: { next=0x2464c;
if(memcmp(g_rom+pc,"\x61\x00\x19\x1e",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2464cu);
next=target;
slot=403;break;}
case 0x2464c: { next=0x24652;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24652u);
next=target;
slot=404;break;}
case 0x24652: { next=0x24658;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x15",6))return 0;
uint32_t value=0x615u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=405;break;}
case 0x24658: { next=0x2465c;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=406;break;}
case 0x2465c: { next=0x24662;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc2",6))return 0;
uint32_t target=0x293c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24662u);
next=target;
slot=407;break;}
case 0x24662: { next=0x24664;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=408;break;}
case 0x24664: { next=0x24668;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=409;break;}
case 0x24668: { next=0x2466e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2466eu);
next=target;
slot=410;break;}
case 0x2466e: { next=0x24674;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=411;break;}
case 0x24674: { next=0x2467a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2467au);
next=target;
slot=412;break;}
case 0x2467a: { next=0x2467e;
if(memcmp(g_rom+pc,"\x3c\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=413;break;}
case 0x2467e: { next=0x24682;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=414;break;}
case 0x24682: { next=0x24686;
if(memcmp(g_rom+pc,"\x3e\x36\x58\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (16)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=415;break;}
case 0x24686: { next=0x2468a;
if(memcmp(g_rom+pc,"\x38\x36\x58\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (30)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=416;break;}
case 0x2468a: { next=0x2468e;
if(memcmp(g_rom+pc,"\x08\x04\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=417;break;}
case 0x2468e: { next=0x24690;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x24692u:next;
slot=418;break;}
case 0x24690: { next=0x24692;
if(memcmp(g_rom+pc,"\xcd\x47",2))return 0;
uint32_t value=g_cpu.D[6];
g_cpu.D[6]=g_cpu.D[7];
g_cpu.D[7]=value;
slot=419;break;}
case 0x24692: { next=0x24694;
if(memcmp(g_rom+pc,"\xbc\x47",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffu;
uint32_t a=g_cpu.D[6] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=420;break;}
case 0x24694: { next=0x24696;
if(memcmp(g_rom+pc,"\x6e\x22",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x246b8u:next;
slot=421;break;}
case 0x24696: { next=0x2469a;
if(memcmp(g_rom+pc,"\x34\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=422;break;}
case 0x2469a: { next=0x2469c;
if(memcmp(g_rom+pc,"\x22\x05",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=423;break;}
case 0x2469c: { next=0x2469e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=424;break;}
case 0x2469e: { next=0x246a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x78",6))return 0;
uint32_t target=0x1c378u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246a4u);
next=target;
slot=425;break;}
case 0x246a4: { next=0x246aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246aau);
next=target;
slot=426;break;}
case 0x246aa: { next=0x246ac;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=427;break;}
case 0x246ac: { next=0x246ae;
if(memcmp(g_rom+pc,"\x70\xe0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe0;
render_nz(g_cpu.D[0],4);
slot=428;break;}
case 0x246ae: { next=0x246b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246b4u);
next=target;
slot=429;break;}
case 0x246b4: { next=0x246b8;
if(memcmp(g_rom+pc,"\x31\x4a\x00\x14",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=430;break;}
case 0x246b8: { next=0x246be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246beu);
next=target;
slot=431;break;}
case 0x246be: { next=0x246c0;
if(memcmp(g_rom+pc,"\x64\x0a",2))return 0;
next=((g_cpu.SR&1)==0)?0x246cau:next;
slot=432;break;}
case 0x246c0: { next=0x246c6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=433;break;}
case 0x246c6: { next=0x246ca;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=434;break;}
case 0x246ca: { next=0x246ce;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=435;break;}
case 0x246ce: { next=0x246d4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x2a",6))return 0;
uint32_t value=0x2au & 0xffffffffu;
g_cpu.A[2]=value;
slot=436;break;}
case 0x246d4: { next=0x246d6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=437;break;}
case 0x246d6: { next=0x246dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246dcu);
next=target;
slot=438;break;}
case 0x246dc: { next=0x246e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246e2u);
next=target;
slot=439;break;}
case 0x246e2: { next=0x246e4;
if(memcmp(g_rom+pc,"\x65\x70",2))return 0;
next=((g_cpu.SR&1)!=0)?0x24754u:next;
slot=440;break;}
case 0x246e4: { next=0x246ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x246eau);
next=target;
slot=441;break;}
case 0x246ea: { next=0x246f0;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x15",6))return 0;
uint32_t b=0x615u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=442;break;}
case 0x246f0: { next=0x246f2;
if(memcmp(g_rom+pc,"\x67\x62",2))return 0;
next=((g_cpu.SR&4)!=0)?0x24754u:next;
slot=443;break;}
case 0x246f2: { next=0x246f6;
if(memcmp(g_rom+pc,"\x30\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=444;break;}
case 0x246f6: { next=0x246f8;
if(memcmp(g_rom+pc,"\xd0\x4b",2))return 0;
uint32_t b=g_cpu.A[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=445;break;}
case 0x246f8: { next=0x246fc;
if(memcmp(g_rom+pc,"\x31\x40\x00\x10",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=446;break;}
case 0x246fc: { next=0x246fe;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=447;break;}
case 0x246fe: { next=0x24700;
if(memcmp(g_rom+pc,"\x44\x87",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[7]=value;
slot=448;break;}
case 0x24700: { next=0x24702;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=449;break;}
case 0x24702: { next=0x24706;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=450;break;}
case 0x24706: { next=0x2470a;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=451;break;}
case 0x2470a: { next=0x2470c;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=452;break;}
case 0x2470c: { next=0x2470e;
if(memcmp(g_rom+pc,"\x6d\x3a",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x24748u:next;
slot=453;break;}
case 0x2470e: { next=0x24710;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=454;break;}
case 0x24710: { next=0x24714;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=455;break;}
case 0x24714: { next=0x2471a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2471au);
next=target;
slot=456;break;}
case 0x2471a: { next=0x24720;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24720u);
next=target;
slot=457;break;}
case 0x24720: { next=0x24726;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x50",6))return 0;
uint32_t b=0x50u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=458;break;}
case 0x24726: { next=0x24728;
if(memcmp(g_rom+pc,"\x62\x0e",2))return 0;
next=((g_cpu.SR&5)==0)?0x24736u:next;
slot=459;break;}
case 0x24728: { next=0x2472a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=460;break;}
case 0x2472a: { next=0x2472e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=461;break;}
case 0x2472e: { next=0x24734;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24734u);
next=target;
slot=462;break;}
case 0x24734: { next=0x24736;
if(memcmp(g_rom+pc,"\x60\x12",2))return 0;
next=(1)?0x24748u:next;
slot=463;break;}
case 0x24736: { next=0x2473a;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=464;break;}
case 0x2473a: { next=0x2473c;
if(memcmp(g_rom+pc,"\x66\x0c",2))return 0;
next=((g_cpu.SR&4)==0)?0x24748u:next;
slot=465;break;}
case 0x2473c: { next=0x24742;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=466;break;}
case 0x24742: { next=0x24748;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24748u);
next=target;
slot=467;break;}
case 0x24748: { next=0x2474a;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=468;break;}
case 0x2474a: { next=0x2474c;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=469;break;}
case 0x2474c: { next=0x24750;
if(memcmp(g_rom+pc,"\x66\x00\xff\x86",4))return 0;
next=((g_cpu.SR&4)==0)?0x246d4u:next;
slot=470;break;}
case 0x24750: { next=0x24754;
if(memcmp(g_rom+pc,"\x60\x00\x26\xda",4))return 0;
next=(1)?0x26e2cu:next;
slot=471;break;}
case 0x24754: { next=0x2475a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2475au);
next=target;
slot=472;break;}
case 0x2475a: { next=0x24760;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24760u);
next=target;
slot=473;break;}
case 0x24760: { next=0x24764;
if(memcmp(g_rom+pc,"\x60\x00\x26\xca",4))return 0;
next=(1)?0x26e2cu:next;
slot=474;break;}
case 0x247ba: { next=0x247bc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=475;break;}
case 0x247bc: { next=0x247c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x247c2u);
next=target;
slot=476;break;}
case 0x247c2: { next=0x247c4;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=477;break;}
case 0x247c4: { next=0x247ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x247cau);
next=target;
slot=478;break;}
case 0x247ca: { next=0x247d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x247d0u);
next=target;
slot=479;break;}
case 0x247d0: { next=0x247d2;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=480;break;}
case 0x247d2: { next=0x247d4;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=481;break;}
case 0x247d4: { next=0x247de;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=482;break;}
case 0x247de: { next=0x247e2;
if(memcmp(g_rom+pc,"\x61\x00\x17\x88",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x247e2u);
next=target;
slot=483;break;}
case 0x247e2: { next=0x247e4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=484;break;}
case 0x247e4: { next=0x247ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x247eau);
next=target;
slot=485;break;}
case 0x247ea: { next=0x247f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=486;break;}
case 0x247f0: { next=0x247f6;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=487;break;}
case 0x247f6: { next=0x247fc;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=488;break;}
case 0x247fc: { next=0x247fe;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=489;break;}
case 0x247fe: { next=0x24804;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=490;break;}
case 0x24804: { next=0x24808;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24814u;
slot=491;break;}
case 0x24808: { next=0x2480a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=492;break;}
case 0x2480a: { next=0x2480e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=493;break;}
case 0x2480e: { next=0x24814;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=494;break;}
case 0x24818: { next=0x2481a;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=495;break;}
case 0x2481a: { next=0x2481c;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=496;break;}
case 0x2481c: { next=0x24822;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=497;break;}
case 0x24822: { next=0x24826;
if(memcmp(g_rom+pc,"\x61\x00\x17\x44",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24826u);
next=target;
slot=498;break;}
case 0x24826: { next=0x24828;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=499;break;}
case 0x24828: { next=0x2482e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2482eu);
next=target;
slot=500;break;}
case 0x2482e: { next=0x24834;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24834u);
next=target;
slot=501;break;}
case 0x24834: { next=0x2483a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2483au);
next=target;
slot=502;break;}
case 0x2483a: { next=0x24840;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=503;break;}
case 0x24840: { next=0x24846;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf7\x00\x00",6))return 0;
uint32_t value=0xfff70000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=504;break;}
case 0x24846: { next=0x2484c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=505;break;}
case 0x2484c: { next=0x2484e;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=506;break;}
case 0x2484e: { next=0x24854;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=507;break;}
case 0x24854: { next=0x24858;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24864u;
slot=508;break;}
case 0x24858: { next=0x2485a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=509;break;}
case 0x2485a: { next=0x2485e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=510;break;}
case 0x2485e: { next=0x24864;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=511;break;}
case 0x24968: { next=0x2496a;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=512;break;}
case 0x2496a: { next=0x24970;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=513;break;}
case 0x24970: { next=0x2497a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=514;break;}
case 0x2497a: { next=0x2497e;
if(memcmp(g_rom+pc,"\x61\x00\x15\xec",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2497eu);
next=target;
slot=515;break;}
case 0x2497e: { next=0x24984;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x9c",6))return 0;
uint32_t target=0x2809cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24984u);
next=target;
slot=516;break;}
case 0x24984: { next=0x24988;
if(memcmp(g_rom+pc,"\x61\x00\x24\xac",4))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24988u);
next=target;
slot=517;break;}
case 0x24988: { next=0x2498e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=518;break;}
case 0x2498e: { next=0x24994;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24994u);
next=target;
slot=519;break;}
case 0x24994: { next=0x2499a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x1d",6))return 0;
uint32_t value=0x3001du & 0xffffffffu;
g_cpu.A[1]=value;
slot=520;break;}
case 0x2499a: { next=0x249a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x94",6))return 0;
uint32_t target=0x28a94u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249a0u);
next=target;
slot=521;break;}
case 0x249a0: { next=0x249a6;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=522;break;}
case 0x249a6: { next=0x249a8;
if(memcmp(g_rom+pc,"\x62\x06",2))return 0;
next=((g_cpu.SR&5)==0)?0x249aeu:next;
slot=523;break;}
case 0x249a8: { next=0x249ae;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x07",6))return 0;
uint32_t value=0x30007u & 0xffffffffu;
g_cpu.A[1]=value;
slot=524;break;}
case 0x249ae: { next=0x249b2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x249beu;
slot=525;break;}
case 0x249b2: { next=0x249b4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=526;break;}
case 0x249b4: { next=0x249b8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=527;break;}
case 0x249b8: { next=0x249be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=528;break;}
case 0x249d2: { next=0x249d4;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=529;break;}
case 0x249d4: { next=0x249da;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=530;break;}
case 0x249da: { next=0x249e4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=531;break;}
case 0x249e4: { next=0x249e8;
if(memcmp(g_rom+pc,"\x61\x00\x15\x82",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249e8u);
next=target;
slot=532;break;}
case 0x249e8: { next=0x249ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x9c",6))return 0;
uint32_t target=0x2809cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249eeu);
next=target;
slot=533;break;}
case 0x249ee: { next=0x249f2;
if(memcmp(g_rom+pc,"\x61\x00\x24\x42",4))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249f2u);
next=target;
slot=534;break;}
case 0x249f2: { next=0x249f8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x80\x00",6))return 0;
uint32_t value=0x48000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=535;break;}
case 0x249f8: { next=0x249fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249feu);
next=target;
slot=536;break;}
case 0x249fe: { next=0x24a04;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x1d",6))return 0;
uint32_t value=0x3001du & 0xffffffffu;
g_cpu.A[1]=value;
slot=537;break;}
case 0x24a04: { next=0x24a0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x94",6))return 0;
uint32_t target=0x28a94u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a0au);
next=target;
slot=538;break;}
case 0x24a0a: { next=0x24a10;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=539;break;}
case 0x24a10: { next=0x24a12;
if(memcmp(g_rom+pc,"\x62\x06",2))return 0;
next=((g_cpu.SR&5)==0)?0x24a18u:next;
slot=540;break;}
case 0x24a12: { next=0x24a18;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x07",6))return 0;
uint32_t value=0x30007u & 0xffffffffu;
g_cpu.A[1]=value;
slot=541;break;}
case 0x24a18: { next=0x24a1c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24a28u;
slot=542;break;}
case 0x24a1c: { next=0x24a1e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=543;break;}
case 0x24a1e: { next=0x24a22;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=544;break;}
case 0x24a22: { next=0x24a28;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=545;break;}
case 0x24aa6: { next=0x24aa8;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=546;break;}
case 0x24aa8: { next=0x24aae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24aaeu);
next=target;
slot=547;break;}
case 0x24aae: { next=0x24ab4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24ab4u);
next=target;
slot=548;break;}
case 0x24ab4: { next=0x24aba;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=549;break;}
case 0x24aba: { next=0x24ac0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24ac0u);
next=target;
slot=550;break;}
case 0x24ac0: { next=0x24ac6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xad\x92",6))return 0;
uint32_t value=0x1ad92u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=551;break;}
case 0x24ac6: { next=0x24acc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24accu);
next=target;
slot=552;break;}
case 0x24acc: { next=0x24ace;
if(memcmp(g_rom+pc,"\x7c\x04",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[6],4);
slot=553;break;}
case 0x24ace: { next=0x24ad0;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=554;break;}
case 0x24ad0: { next=0x24ad6;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=555;break;}
case 0x24ad6: { next=0x24ada;
if(memcmp(g_rom+pc,"\x61\x00\x14\x90",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24adau);
next=target;
slot=556;break;}
case 0x24ada: { next=0x24ae0;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x22\x00\x3e",6))return 0;
uint32_t value=0x622u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=557;break;}
case 0x24ae0: { next=0x24ae6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=558;break;}
case 0x24ae6: { next=0x24aec;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf5\x00\x00",6))return 0;
uint32_t value=0xfff50000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=559;break;}
case 0x24aec: { next=0x24af2;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=560;break;}
case 0x24af2: { next=0x24af4;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=561;break;}
case 0x24af4: { next=0x24afa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=562;break;}
case 0x24afa: { next=0x24afe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24b0au;
slot=563;break;}
case 0x24afe: { next=0x24b00;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=564;break;}
case 0x24b00: { next=0x24b04;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=565;break;}
case 0x24b04: { next=0x24b0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=566;break;}
case 0x24b0e: { next=0x24b10;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=567;break;}
case 0x24b10: { next=0x24b12;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=568;break;}
case 0x24b12: { next=0x24b18;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=569;break;}
case 0x24b18: { next=0x24b1c;
if(memcmp(g_rom+pc,"\x61\x00\x14\x4e",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b1cu);
next=target;
slot=570;break;}
case 0x24b1c: { next=0x24b1e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=571;break;}
case 0x24b1e: { next=0x24b24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b24u);
next=target;
slot=572;break;}
case 0x24b24: { next=0x24b2a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=573;break;}
case 0x24b2a: { next=0x24b30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b30u);
next=target;
slot=574;break;}
case 0x24b30: { next=0x24b36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b36u);
next=target;
slot=575;break;}
case 0x24b36: { next=0x24b3c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b3cu);
next=target;
slot=576;break;}
case 0x24b3c: { next=0x24b42;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=577;break;}
case 0x24b42: { next=0x24b48;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf4\x00\x00",6))return 0;
uint32_t value=0xfff40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=578;break;}
case 0x24b48: { next=0x24b4e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=579;break;}
case 0x24b4e: { next=0x24b50;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=580;break;}
case 0x24b50: { next=0x24b56;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=581;break;}
case 0x24b56: { next=0x24b5a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24b66u;
slot=582;break;}
case 0x24b5a: { next=0x24b5c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=583;break;}
case 0x24b5c: { next=0x24b60;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=584;break;}
case 0x24b60: { next=0x24b66;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=585;break;}
case 0x24b6a: { next=0x24b70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b70u);
next=target;
slot=586;break;}
case 0x24b70: { next=0x24b72;
if(memcmp(g_rom+pc,"\x7c\x04",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[6],4);
slot=587;break;}
case 0x24b72: { next=0x24b74;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=588;break;}
case 0x24b74: { next=0x24b7e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=589;break;}
case 0x24b7e: { next=0x24b82;
if(memcmp(g_rom+pc,"\x61\x00\x13\xe8",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b82u);
next=target;
slot=590;break;}
case 0x24b82: { next=0x24b84;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=591;break;}
case 0x24b84: { next=0x24b8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b8au);
next=target;
slot=592;break;}
case 0x24b8a: { next=0x24b90;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=593;break;}
case 0x24b90: { next=0x24b96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b96u);
next=target;
slot=594;break;}
case 0x24b96: { next=0x24b9c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24b9cu);
next=target;
slot=595;break;}
case 0x24b9c: { next=0x24b9e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=596;break;}
case 0x24b9e: { next=0x24ba4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24ba4u);
next=target;
slot=597;break;}
case 0x24ba4: { next=0x24ba6;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=598;break;}
case 0x24ba6: { next=0x24bac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24bacu);
next=target;
slot=599;break;}
case 0x24bac: { next=0x24bb2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=600;break;}
case 0x24bb2: { next=0x24bb8;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf4\x00\x00",6))return 0;
uint32_t value=0xfff40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=601;break;}
case 0x24bb8: { next=0x24bbe;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=602;break;}
case 0x24bbe: { next=0x24bc0;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=603;break;}
case 0x24bc0: { next=0x24bc6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=604;break;}
case 0x24bc6: { next=0x24bca;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24bd6u;
slot=605;break;}
case 0x24bca: { next=0x24bcc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=606;break;}
case 0x24bcc: { next=0x24bd0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=607;break;}
case 0x24bd0: { next=0x24bd6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=608;break;}
case 0x24bda: { next=0x24bde;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=609;break;}
case 0x24bde: { next=0x24be2;
if(memcmp(g_rom+pc,"\x30\x36\x08\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=610;break;}
case 0x24be2: { next=0x24be6;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0d",4))return 0;
uint32_t b=0xdu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=611;break;}
case 0x24be6: { next=0x24bea;
if(memcmp(g_rom+pc,"\x66\x00\x00\x0c",4))return 0;
next=((g_cpu.SR&4)==0)?0x24bf4u:next;
slot=612;break;}
case 0x24bea: { next=0x24bf0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x0c",6))return 0;
uint32_t target=0x28b0cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24bf0u);
next=target;
slot=613;break;}
case 0x24bf0: { next=0x24bf4;
if(memcmp(g_rom+pc,"\x60\x00\x00\x08",4))return 0;
next=(1)?0x24bfau:next;
slot=614;break;}
case 0x24bf4: { next=0x24bfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24bfau);
next=target;
slot=615;break;}
case 0x24bfa: { next=0x24bfc;
if(memcmp(g_rom+pc,"\x7c\x04",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[6],4);
slot=616;break;}
case 0x24bfc: { next=0x24bfe;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=617;break;}
case 0x24bfe: { next=0x24c08;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=618;break;}
case 0x24c08: { next=0x24c0a;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=619;break;}
case 0x24c0a: { next=0x24c0e;
if(memcmp(g_rom+pc,"\x0c\x47\xdb\x00",4))return 0;
uint32_t b=0xdb00u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=620;break;}
case 0x24c0e: { next=0x24c12;
if(memcmp(g_rom+pc,"\x66\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)==0)?0x24c18u:next;
slot=621;break;}
case 0x24c12: { next=0x24c18;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=622;break;}
case 0x24c18: { next=0x24c1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24c1eu);
next=target;
slot=623;break;}
case 0x24c1e: { next=0x24c20;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=624;break;}
case 0x24c20: { next=0x24c26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24c26u);
next=target;
slot=625;break;}
case 0x24c26: { next=0x24c2c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=626;break;}
case 0x24c2c: { next=0x24c32;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24c32u);
next=target;
slot=627;break;}
case 0x24c32: { next=0x24c38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24c38u);
next=target;
slot=628;break;}
case 0x24c38: { next=0x24c3a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=629;break;}
case 0x24c3a: { next=0x24c40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24c40u);
next=target;
slot=630;break;}
case 0x24c40: { next=0x24c44;
if(memcmp(g_rom+pc,"\x60\x00\x00\x9c",4))return 0;
next=(1)?0x24cdeu:next;
slot=631;break;}
case 0x252c4: { next=0x252c6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=632;break;}
case 0x252c6: { next=0x252cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x252ccu);
next=target;
slot=633;break;}
case 0x252cc: { next=0x252d0;
if(memcmp(g_rom+pc,"\x61\x00\x02\x86",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x252d0u);
next=target;
slot=634;break;}
case 0x252d0: { next=0x252d6;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=635;break;}
case 0x252d6: { next=0x252dc;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=636;break;}
case 0x252dc: { next=0x252de;
if(memcmp(g_rom+pc,"\x7c\x05",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[6],4);
slot=637;break;}
case 0x252de: { next=0x252e2;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x88",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x252e2u);
next=target;
slot=638;break;}
case 0x252e2: { next=0x252e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x252e8u);
next=target;
slot=639;break;}
case 0x252e8: { next=0x252ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x252eeu);
next=target;
slot=640;break;}
case 0x252ee: { next=0x252f4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1c",6))return 0;
uint32_t value=0x1cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=641;break;}
case 0x252f4: { next=0x252fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x252fau);
next=target;
slot=642;break;}
case 0x252fa: { next=0x252fc;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=643;break;}
case 0x252fc: { next=0x25302;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]+=value;
slot=644;break;}
case 0x25302: { next=0x25308;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25308u);
next=target;
slot=645;break;}
case 0x25308: { next=0x2530a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=646;break;}
case 0x2530a: { next=0x25310;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25310u);
next=target;
slot=647;break;}
case 0x25310: { next=0x25312;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=648;break;}
case 0x25312: { next=0x25314;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=649;break;}
case 0x25314: { next=0x25318;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25324u;
slot=650;break;}
case 0x25318: { next=0x2531a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=651;break;}
case 0x2531a: { next=0x2531e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=652;break;}
case 0x2531e: { next=0x25324;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=653;break;}
case 0x25328: { next=0x2532c;
if(memcmp(g_rom+pc,"\x61\x00\x02\x2a",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2532cu);
next=target;
slot=654;break;}
case 0x2532c: { next=0x25332;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=655;break;}
case 0x25332: { next=0x25338;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=656;break;}
case 0x25338: { next=0x2533a;
if(memcmp(g_rom+pc,"\x7c\x05",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[6],4);
slot=657;break;}
case 0x2533a: { next=0x2533e;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x2c",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2533eu);
next=target;
slot=658;break;}
case 0x2533e: { next=0x25344;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25344u);
next=target;
slot=659;break;}
case 0x25344: { next=0x2534a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2534au);
next=target;
slot=660;break;}
case 0x2534a: { next=0x2534c;
if(memcmp(g_rom+pc,"\x60\x46",2))return 0;
next=(1)?0x25392u:next;
slot=661;break;}
case 0x2534c: { next=0x25350;
if(memcmp(g_rom+pc,"\x61\x00\x02\x06",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25350u);
next=target;
slot=662;break;}
case 0x25350: { next=0x25356;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=663;break;}
case 0x25356: { next=0x2535c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=664;break;}
case 0x2535c: { next=0x2535e;
if(memcmp(g_rom+pc,"\x7c\x05",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[6],4);
slot=665;break;}
case 0x2535e: { next=0x25362;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x08",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25362u);
next=target;
slot=666;break;}
case 0x25362: { next=0x25368;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25368u);
next=target;
slot=667;break;}
case 0x25368: { next=0x2536e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xb2",6))return 0;
uint32_t target=0x280b2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2536eu);
next=target;
slot=668;break;}
case 0x2536e: { next=0x25370;
if(memcmp(g_rom+pc,"\x60\x22",2))return 0;
next=(1)?0x25392u:next;
slot=669;break;}
case 0x25370: { next=0x25374;
if(memcmp(g_rom+pc,"\x61\x00\x01\xe2",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25374u);
next=target;
slot=670;break;}
case 0x25374: { next=0x2537a;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=671;break;}
case 0x2537a: { next=0x25380;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=672;break;}
case 0x25380: { next=0x25382;
if(memcmp(g_rom+pc,"\x7c\x05",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[6],4);
slot=673;break;}
case 0x25382: { next=0x25386;
if(memcmp(g_rom+pc,"\x61\x00\x0b\xe4",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25386u);
next=target;
slot=674;break;}
case 0x25386: { next=0x2538c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2538cu);
next=target;
slot=675;break;}
case 0x2538c: { next=0x25392;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25392u);
next=target;
slot=676;break;}
case 0x25392: { next=0x25394;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=677;break;}
case 0x25394: { next=0x2539a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2539au);
next=target;
slot=678;break;}
case 0x2539a: { next=0x253a0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=679;break;}
case 0x253a0: { next=0x253a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253a6u);
next=target;
slot=680;break;}
case 0x253a6: { next=0x253ac;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1c",6))return 0;
uint32_t value=0x1cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=681;break;}
case 0x253ac: { next=0x253b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253b2u);
next=target;
slot=682;break;}
case 0x253b2: { next=0x253b4;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=683;break;}
case 0x253b4: { next=0x253ba;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]+=value;
slot=684;break;}
case 0x253ba: { next=0x253c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253c0u);
next=target;
slot=685;break;}
case 0x253c0: { next=0x253c2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=686;break;}
case 0x253c2: { next=0x253c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253c8u);
next=target;
slot=687;break;}
case 0x253c8: { next=0x253ca;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=688;break;}
case 0x253ca: { next=0x253cc;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=689;break;}
case 0x253cc: { next=0x253d0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x253dcu;
slot=690;break;}
case 0x253d0: { next=0x253d2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=691;break;}
case 0x253d2: { next=0x253d6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=692;break;}
case 0x253d6: { next=0x253dc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=693;break;}
case 0x253e0: { next=0x253e4;
if(memcmp(g_rom+pc,"\x61\x00\x01\x72",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253e4u);
next=target;
slot=694;break;}
case 0x253e4: { next=0x253ea;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=695;break;}
case 0x253ea: { next=0x253f0;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=696;break;}
case 0x253f0: { next=0x253f2;
if(memcmp(g_rom+pc,"\x7c\x09",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[6],4);
slot=697;break;}
case 0x253f2: { next=0x253f6;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x74",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253f6u);
next=target;
slot=698;break;}
case 0x253f6: { next=0x253fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x253fcu);
next=target;
slot=699;break;}
case 0x253fc: { next=0x25402;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25402u);
next=target;
slot=700;break;}
case 0x25402: { next=0x25404;
if(memcmp(g_rom+pc,"\x60\x22",2))return 0;
next=(1)?0x25426u:next;
slot=701;break;}
case 0x25404: { next=0x25408;
if(memcmp(g_rom+pc,"\x61\x00\x01\x4e",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25408u);
next=target;
slot=702;break;}
case 0x25408: { next=0x2540e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=703;break;}
case 0x2540e: { next=0x25414;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=704;break;}
case 0x25414: { next=0x25416;
if(memcmp(g_rom+pc,"\x7c\x09",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[6],4);
slot=705;break;}
case 0x25416: { next=0x2541a;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x50",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2541au);
next=target;
slot=706;break;}
case 0x2541a: { next=0x25420;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25420u);
next=target;
slot=707;break;}
case 0x25420: { next=0x25426;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25426u);
next=target;
slot=708;break;}
case 0x25426: { next=0x25428;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=709;break;}
case 0x25428: { next=0x2542e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2542eu);
next=target;
slot=710;break;}
case 0x2542e: { next=0x25434;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25434u);
next=target;
slot=711;break;}
case 0x25434: { next=0x25436;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=712;break;}
case 0x25436: { next=0x2543c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2543cu);
next=target;
slot=713;break;}
case 0x2543c: { next=0x25442;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=714;break;}
case 0x25442: { next=0x25448;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=715;break;}
case 0x25448: { next=0x2544e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=716;break;}
case 0x2544e: { next=0x25450;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=717;break;}
case 0x25450: { next=0x25456;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=718;break;}
case 0x25456: { next=0x2545a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25466u;
slot=719;break;}
case 0x2545a: { next=0x2545c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=720;break;}
case 0x2545c: { next=0x25460;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=721;break;}
case 0x25460: { next=0x25466;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=722;break;}
case 0x2546a: { next=0x2546e;
if(memcmp(g_rom+pc,"\x61\x00\x00\xe8",4))return 0;
uint32_t target=0x25554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2546eu);
next=target;
slot=723;break;}
case 0x2546e: { next=0x25474;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\x58",6))return 0;
uint32_t value=0x26058u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=724;break;}
case 0x25474: { next=0x2547a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=725;break;}
case 0x2547a: { next=0x2547c;
if(memcmp(g_rom+pc,"\x7c\x09",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[6],4);
slot=726;break;}
case 0x2547c: { next=0x25480;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xea",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25480u);
next=target;
slot=727;break;}
case 0x25480: { next=0x25486;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25486u);
next=target;
slot=728;break;}
case 0x25486: { next=0x2548c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2548cu);
next=target;
slot=729;break;}
case 0x2548c: { next=0x25492;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25492u);
next=target;
slot=730;break;}
case 0x25492: { next=0x25494;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=731;break;}
case 0x25494: { next=0x2549a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2549au);
next=target;
slot=732;break;}
case 0x2549a: { next=0x2549c;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=733;break;}
case 0x2549c: { next=0x254a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x254a2u);
next=target;
slot=734;break;}
case 0x254a2: { next=0x254a8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=735;break;}
case 0x254a8: { next=0x254ae;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=736;break;}
case 0x254ae: { next=0x254b4;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=737;break;}
case 0x254b4: { next=0x254b6;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=738;break;}
case 0x254b6: { next=0x254bc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=739;break;}
case 0x254bc: { next=0x254c0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x254ccu;
slot=740;break;}
case 0x254c0: { next=0x254c2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=741;break;}
case 0x254c2: { next=0x254c6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=742;break;}
case 0x254c6: { next=0x254cc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=743;break;}
case 0x254d0: { next=0x254d2;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=744;break;}
case 0x254d2: { next=0x254d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x254d8u);
next=target;
slot=745;break;}
case 0x254d8: { next=0x254da;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=746;break;}
case 0x254da: { next=0x254e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x254e0u);
next=target;
slot=747;break;}
case 0x254e0: { next=0x254e2;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x254e8u:next;
slot=748;break;}
case 0x254e2: { next=0x254e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x254e8u);
next=target;
slot=749;break;}
case 0x254e8: { next=0x254ea;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=750;break;}
case 0x254ea: { next=0x254ec;
if(memcmp(g_rom+pc,"\x7c\x09",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[6],4);
slot=751;break;}
case 0x254ec: { next=0x254f2;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=752;break;}
case 0x254f2: { next=0x254f6;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x74",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x254f6u);
next=target;
slot=753;break;}
case 0x254f6: { next=0x254fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x254fcu);
next=target;
slot=754;break;}
case 0x254fc: { next=0x254fe;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=755;break;}
case 0x254fe: { next=0x25504;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25504u);
next=target;
slot=756;break;}
case 0x25504: { next=0x25506;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=757;break;}
case 0x25506: { next=0x2550c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2550cu);
next=target;
slot=758;break;}
case 0x2550c: { next=0x25512;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25512u);
next=target;
slot=759;break;}
case 0x25512: { next=0x25514;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=760;break;}
case 0x25514: { next=0x2551a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2551au);
next=target;
slot=761;break;}
case 0x2551a: { next=0x25520;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=762;break;}
case 0x25520: { next=0x25526;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25526u);
next=target;
slot=763;break;}
case 0x25526: { next=0x2552c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=764;break;}
case 0x2552c: { next=0x25532;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=765;break;}
case 0x25532: { next=0x25538;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=766;break;}
case 0x25538: { next=0x2553a;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=767;break;}
case 0x2553a: { next=0x25540;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=768;break;}
case 0x25540: { next=0x25544;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25550u;
slot=769;break;}
case 0x25544: { next=0x25546;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=770;break;}
case 0x25546: { next=0x2554a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=771;break;}
case 0x2554a: { next=0x25550;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=772;break;}
case 0x25554: { next=0x25556;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=773;break;}
case 0x25556: { next=0x2555c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2555cu);
next=target;
slot=774;break;}
case 0x2555c: { next=0x25562;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=775;break;}
case 0x25562: { next=0x25568;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25568u);
next=target;
slot=776;break;}
case 0x25568: { next=0x2556a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=777;break;}
case 0x25596: { next=0x25598;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=778;break;}
case 0x25598: { next=0x2559e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x56\xa4",6))return 0;
uint32_t value=0x256a4u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=779;break;}
case 0x2559e: { next=0x255a4;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=780;break;}
case 0x255a4: { next=0x255a8;
if(memcmp(g_rom+pc,"\x61\x00\x09\xc2",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255a8u);
next=target;
slot=781;break;}
case 0x255a8: { next=0x255aa;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=782;break;}
case 0x255aa: { next=0x255b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255b0u);
next=target;
slot=783;break;}
case 0x255b0: { next=0x255b2;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=784;break;}
case 0x255b2: { next=0x255b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255b8u);
next=target;
slot=785;break;}
case 0x255b8: { next=0x255be;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=786;break;}
case 0x255be: { next=0x255c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255c4u);
next=target;
slot=787;break;}
case 0x255c4: { next=0x255c6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=788;break;}
case 0x255c6: { next=0x255cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255ccu);
next=target;
slot=789;break;}
case 0x255cc: { next=0x255ce;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=790;break;}
case 0x255ce: { next=0x255d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255d4u);
next=target;
slot=791;break;}
case 0x255d4: { next=0x255da;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=792;break;}
case 0x255da: { next=0x255e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255e0u);
next=target;
slot=793;break;}
case 0x255e0: { next=0x255e6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=794;break;}
case 0x255e6: { next=0x255ea;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x255f6u;
slot=795;break;}
case 0x255ea: { next=0x255ec;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=796;break;}
case 0x255ec: { next=0x255f0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=797;break;}
case 0x255f0: { next=0x255f6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=798;break;}
case 0x25614: { next=0x25616;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=799;break;}
case 0x25616: { next=0x25618;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=800;break;}
case 0x25618: { next=0x2561e;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=801;break;}
case 0x2561e: { next=0x25622;
if(memcmp(g_rom+pc,"\x61\x00\x09\x48",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25622u);
next=target;
slot=802;break;}
case 0x25622: { next=0x25624;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=803;break;}
case 0x25624: { next=0x2562a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2562au);
next=target;
slot=804;break;}
case 0x2562a: { next=0x2562c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=805;break;}
case 0x2562c: { next=0x25632;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25632u);
next=target;
slot=806;break;}
case 0x25632: { next=0x25634;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=807;break;}
case 0x25634: { next=0x2563a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2563au);
next=target;
slot=808;break;}
case 0x2563a: { next=0x25640;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25640u);
next=target;
slot=809;break;}
case 0x25640: { next=0x25646;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=810;break;}
case 0x25646: { next=0x2564c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2564cu);
next=target;
slot=811;break;}
case 0x2564c: { next=0x25652;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=812;break;}
case 0x25652: { next=0x25658;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=813;break;}
case 0x25658: { next=0x2565e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=814;break;}
case 0x2565e: { next=0x25660;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=815;break;}
case 0x25660: { next=0x25666;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=816;break;}
case 0x25666: { next=0x2566a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25676u;
slot=817;break;}
case 0x2566a: { next=0x2566c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=818;break;}
case 0x2566c: { next=0x25670;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=819;break;}
case 0x25670: { next=0x25676;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=820;break;}
case 0x256a4: { next=0x256a6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=821;break;}
case 0x256a6: { next=0x256ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256acu);
next=target;
slot=822;break;}
case 0x256ac: { next=0x256ae;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=823;break;}
case 0x256ae: { next=0x256b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256b4u);
next=target;
slot=824;break;}
case 0x256b4: { next=0x256b6;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=825;break;}
case 0x256b6: { next=0x256b8;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=826;break;}
case 0x256b8: { next=0x256be;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=827;break;}
case 0x256be: { next=0x256c2;
if(memcmp(g_rom+pc,"\x61\x00\x08\xa8",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256c2u);
next=target;
slot=828;break;}
case 0x256c2: { next=0x256c4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=829;break;}
case 0x256c4: { next=0x256ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256cau);
next=target;
slot=830;break;}
case 0x256ca: { next=0x256d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256d0u);
next=target;
slot=831;break;}
case 0x256d0: { next=0x256d6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=832;break;}
case 0x256d6: { next=0x256dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x256dcu);
next=target;
slot=833;break;}
case 0x256dc: { next=0x256e2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=834;break;}
case 0x256e2: { next=0x256e8;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=835;break;}
case 0x256e8: { next=0x256ee;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=836;break;}
case 0x256ee: { next=0x256f0;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=837;break;}
case 0x256f0: { next=0x256f6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=838;break;}
case 0x256f6: { next=0x256fa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25706u;
slot=839;break;}
case 0x256fa: { next=0x256fc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=840;break;}
case 0x256fc: { next=0x25700;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=841;break;}
case 0x25700: { next=0x25706;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=842;break;}
case 0x257e4: { next=0x257e8;
if(memcmp(g_rom+pc,"\x61\x00\x16\x4c",4))return 0;
uint32_t target=0x26e32u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x257e8u);
next=target;
slot=843;break;}
case 0x257e8: { next=0x257ee;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[3]=value;
slot=844;break;}
case 0x257ee: { next=0x257f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x257f4u);
next=target;
slot=845;break;}
case 0x257f4: { next=0x257f6;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=846;break;}
case 0x257f6: { next=0x257fc;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=847;break;}
case 0x257fc: { next=0x25802;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=848;break;}
case 0x25802: { next=0x25806;
if(memcmp(g_rom+pc,"\x61\x00\x07\x64",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25806u);
next=target;
slot=849;break;}
case 0x25806: { next=0x2580c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2580cu);
next=target;
slot=850;break;}
case 0x2580c: { next=0x25812;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=851;break;}
case 0x25812: { next=0x25818;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25818u);
next=target;
slot=852;break;}
case 0x25818: { next=0x2581e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x1c",6))return 0;
uint32_t value=0x4001cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=853;break;}
case 0x2581e: { next=0x25822;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2582eu;
slot=854;break;}
case 0x25822: { next=0x25824;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=855;break;}
case 0x25824: { next=0x25828;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=856;break;}
case 0x25828: { next=0x2582e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=857;break;}
case 0x25832: { next=0x2583a;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=858;break;}
case 0x2583a: { next=0x2583c;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=859;break;}
case 0x2583c: { next=0x2583e;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=860;break;}
case 0x2583e: { next=0x25844;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=861;break;}
case 0x25844: { next=0x25848;
if(memcmp(g_rom+pc,"\x61\x00\x07\x22",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25848u);
next=target;
slot=862;break;}
case 0x25848: { next=0x2584e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xe4",6))return 0;
uint32_t target=0x280e4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2584eu);
next=target;
slot=863;break;}
case 0x2584e: { next=0x25850;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=864;break;}
case 0x25850: { next=0x25856;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25856u);
next=target;
slot=865;break;}
case 0x25856: { next=0x2585c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2585cu);
next=target;
slot=866;break;}
case 0x2585c: { next=0x2585e;
if(memcmp(g_rom+pc,"\x60\x20",2))return 0;
next=(1)?0x2587eu:next;
slot=867;break;}
case 0x25930: { next=0x25936;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xa6",6))return 0;
uint32_t target=0x280a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25936u);
next=target;
slot=868;break;}
case 0x25936: { next=0x2593c;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=869;break;}
case 0x2593c: { next=0x2593e;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=870;break;}
case 0x2593e: { next=0x25944;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=871;break;}
case 0x25944: { next=0x25948;
if(memcmp(g_rom+pc,"\x61\x00\x06\x22",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25948u);
next=target;
slot=872;break;}
case 0x25b0a: { next=0x25b0c;
if(memcmp(g_rom+pc,"\x7c\x03",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[6],4);
slot=873;break;}
case 0x25b0c: { next=0x25b0e;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=874;break;}
case 0x25b0e: { next=0x25b14;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=875;break;}
case 0x25b14: { next=0x25b1a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b1au);
next=target;
slot=876;break;}
case 0x25b1a: { next=0x25b20;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=877;break;}
case 0x25b20: { next=0x25b26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b26u);
next=target;
slot=878;break;}
case 0x25b26: { next=0x25b28;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=879;break;}
case 0x25b28: { next=0x25b2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b2eu);
next=target;
slot=880;break;}
case 0x25b2e: { next=0x25b34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b34u);
next=target;
slot=881;break;}
case 0x25b34: { next=0x25b3a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=882;break;}
case 0x25b3a: { next=0x25b40;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfc\x00\x00",6))return 0;
uint32_t value=0xfffc0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=883;break;}
case 0x25b40: { next=0x25b46;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=884;break;}
case 0x25b46: { next=0x25b48;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=885;break;}
case 0x25b48: { next=0x25b4e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=886;break;}
case 0x25b4e: { next=0x25b52;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25b5eu;
slot=887;break;}
case 0x25b52: { next=0x25b54;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=888;break;}
case 0x25b54: { next=0x25b58;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=889;break;}
case 0x25b58: { next=0x25b5e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=890;break;}
case 0x25b62: { next=0x25b64;
if(memcmp(g_rom+pc,"\x7c\x03",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[6],4);
slot=891;break;}
case 0x25b64: { next=0x25b66;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=892;break;}
case 0x25b66: { next=0x25b6c;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=893;break;}
case 0x25b6c: { next=0x25b70;
if(memcmp(g_rom+pc,"\x61\x00\x03\xfa",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b70u);
next=target;
slot=894;break;}
case 0x25b70: { next=0x25b76;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=895;break;}
case 0x25b76: { next=0x25b7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b7cu);
next=target;
slot=896;break;}
case 0x25b7c: { next=0x25b7e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=897;break;}
case 0x25b7e: { next=0x25b84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b84u);
next=target;
slot=898;break;}
case 0x25b84: { next=0x25b8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25b8au);
next=target;
slot=899;break;}
case 0x25b8a: { next=0x25b90;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=900;break;}
case 0x25b90: { next=0x25b96;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=901;break;}
case 0x25b96: { next=0x25b9c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=902;break;}
case 0x25b9c: { next=0x25b9e;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=903;break;}
case 0x25b9e: { next=0x25ba4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=904;break;}
case 0x25ba4: { next=0x25ba8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25bb4u;
slot=905;break;}
case 0x25ba8: { next=0x25baa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=906;break;}
case 0x25baa: { next=0x25bae;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=907;break;}
case 0x25bae: { next=0x25bb4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=908;break;}
case 0x25bb8: { next=0x25bba;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=909;break;}
case 0x25bba: { next=0x25bbc;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=910;break;}
case 0x25bbc: { next=0x25bc2;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=911;break;}
case 0x25bc2: { next=0x25bc6;
if(memcmp(g_rom+pc,"\x61\x00\x03\xa4",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25bc6u);
next=target;
slot=912;break;}
case 0x25bc6: { next=0x25bcc;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=913;break;}
case 0x25bcc: { next=0x25bd2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25bd2u);
next=target;
slot=914;break;}
case 0x25bd2: { next=0x25bd4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=915;break;}
case 0x25bd4: { next=0x25bda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25bdau);
next=target;
slot=916;break;}
case 0x25bda: { next=0x25be0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25be0u);
next=target;
slot=917;break;}
case 0x25be0: { next=0x25be6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=918;break;}
case 0x25be6: { next=0x25bec;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfc\x00\x00",6))return 0;
uint32_t value=0xfffc0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=919;break;}
case 0x25bec: { next=0x25bf2;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=920;break;}
case 0x25bf2: { next=0x25bf4;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=921;break;}
case 0x25bf4: { next=0x25bfa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=922;break;}
case 0x25bfa: { next=0x25bfe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25c0au;
slot=923;break;}
case 0x25bfe: { next=0x25c00;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=924;break;}
case 0x25c00: { next=0x25c04;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=925;break;}
case 0x25c04: { next=0x25c0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=926;break;}
case 0x25c0e: { next=0x25c10;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=927;break;}
case 0x25c10: { next=0x25c16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c16u);
next=target;
slot=928;break;}
case 0x25c16: { next=0x25c18;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=929;break;}
case 0x25c18: { next=0x25c1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c1eu);
next=target;
slot=930;break;}
case 0x25c1e: { next=0x25c24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c24u);
next=target;
slot=931;break;}
case 0x25c24: { next=0x25c2a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=932;break;}
case 0x25c2a: { next=0x25c30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c30u);
next=target;
slot=933;break;}
case 0x25c30: { next=0x25c32;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=934;break;}
case 0x25c32: { next=0x25c3c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=935;break;}
case 0x25c3c: { next=0x25c3e;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=936;break;}
case 0x25c3e: { next=0x25c42;
if(memcmp(g_rom+pc,"\x61\x00\x03\x28",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c42u);
next=target;
slot=937;break;}
case 0x25c42: { next=0x25c48;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=938;break;}
case 0x25c48: { next=0x25c4e;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=939;break;}
case 0x25c4e: { next=0x25c54;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=940;break;}
case 0x25c54: { next=0x25c56;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=941;break;}
case 0x25c56: { next=0x25c5c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=942;break;}
case 0x25c5c: { next=0x25c60;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25c6cu;
slot=943;break;}
case 0x25c60: { next=0x25c62;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=944;break;}
case 0x25c62: { next=0x25c66;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=945;break;}
case 0x25c66: { next=0x25c6c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=946;break;}
case 0x25c70: { next=0x25c76;
if(memcmp(g_rom+pc,"\x0c\x6d\x02\x15\x00\x3e",6))return 0;
uint32_t b=0x215u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[5] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=947;break;}
case 0x25c76: { next=0x25c7a;
if(memcmp(g_rom+pc,"\x67\x00\xff\x96",4))return 0;
next=((g_cpu.SR&4)!=0)?0x25c0eu:next;
slot=948;break;}
case 0x25c7a: { next=0x25c7c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=949;break;}
case 0x25c7c: { next=0x25c82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c82u);
next=target;
slot=950;break;}
case 0x25c82: { next=0x25c88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c88u);
next=target;
slot=951;break;}
case 0x25c88: { next=0x25c8a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=952;break;}
case 0x25c8a: { next=0x25c90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c90u);
next=target;
slot=953;break;}
case 0x25c90: { next=0x25c96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25c96u);
next=target;
slot=954;break;}
case 0x25c96: { next=0x25c9c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=955;break;}
case 0x25c9c: { next=0x25ca2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25ca2u);
next=target;
slot=956;break;}
case 0x25ca2: { next=0x25ca4;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=957;break;}
case 0x25ca4: { next=0x25cae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=958;break;}
case 0x25cae: { next=0x25cb0;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=959;break;}
case 0x25cb0: { next=0x25cb4;
if(memcmp(g_rom+pc,"\x61\x00\x02\xb6",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25cb4u);
next=target;
slot=960;break;}
case 0x25cb4: { next=0x25cba;
if(memcmp(g_rom+pc,"\x3b\x7c\x02\x15\x00\x3e",6))return 0;
uint32_t value=0x215u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=961;break;}
case 0x25cba: { next=0x25cc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xe6\x3c",6))return 0;
uint32_t target=0x2e63cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25cc0u);
next=target;
slot=962;break;}
case 0x25cc0: { next=0x25cc6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25cc6u);
next=target;
slot=963;break;}
case 0x25cc6: { next=0x25ccc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x24",6))return 0;
uint32_t target=0x28b24u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25cccu);
next=target;
slot=964;break;}
case 0x25ccc: { next=0x25cd2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\x00",6))return 0;
uint32_t target=0x28c00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25cd2u);
next=target;
slot=965;break;}
case 0x25cd2: { next=0x25cd8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=966;break;}
case 0x25cd8: { next=0x25cde;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf5\x00\x00",6))return 0;
uint32_t value=0xfff50000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=967;break;}
case 0x25cde: { next=0x25ce4;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x89\x00",6))return 0;
uint32_t value=0x8900u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=968;break;}
case 0x25ce4: { next=0x25ce6;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=969;break;}
case 0x25ce6: { next=0x25cea;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=970;break;}
case 0x25cea: { next=0x25cf0;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\x5d\x06",6))return 0;
uint32_t value=0x25d06u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=971;break;}
case 0x25cf0: { next=0x25cf4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25d00u;
slot=972;break;}
case 0x25cf4: { next=0x25cf6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=973;break;}
case 0x25cf6: { next=0x25cfa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=974;break;}
case 0x25cfa: { next=0x25d00;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=975;break;}
case 0x25d7c: { next=0x25d7e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=976;break;}
case 0x25d7e: { next=0x25d84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d84u);
next=target;
slot=977;break;}
case 0x25d84: { next=0x25d8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d8au);
next=target;
slot=978;break;}
case 0x25d8a: { next=0x25d90;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x08",6))return 0;
uint32_t value=0x80008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=979;break;}
case 0x25d90: { next=0x25d96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d96u);
next=target;
slot=980;break;}
case 0x25d96: { next=0x25d98;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=981;break;}
case 0x25d98: { next=0x25d9a;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=982;break;}
case 0x25d9a: { next=0x25da0;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=983;break;}
case 0x25da0: { next=0x25da4;
if(memcmp(g_rom+pc,"\x61\x00\x01\xc6",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25da4u);
next=target;
slot=984;break;}
case 0x25da4: { next=0x25daa;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=985;break;}
case 0x25daa: { next=0x25db0;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfb\x00\x00",6))return 0;
uint32_t value=0xfffb0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=986;break;}
case 0x25db0: { next=0x25db6;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=987;break;}
case 0x25db6: { next=0x25db8;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=988;break;}
case 0x25db8: { next=0x25dbe;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=989;break;}
case 0x25dbe: { next=0x25dc2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25dceu;
slot=990;break;}
case 0x25dc2: { next=0x25dc4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=991;break;}
case 0x25dc4: { next=0x25dc8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=992;break;}
case 0x25dc8: { next=0x25dce;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=993;break;}
case 0x25dd2: { next=0x25dd4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=994;break;}
case 0x25dd4: { next=0x25dda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25ddau);
next=target;
slot=995;break;}
case 0x25dda: { next=0x25ddc;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=996;break;}
case 0x25ddc: { next=0x25de2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25de2u);
next=target;
slot=997;break;}
case 0x25de2: { next=0x25de4;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=998;break;}
case 0x25de4: { next=0x25dea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25deau);
next=target;
slot=999;break;}
case 0x25dea: { next=0x25df0;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xb2",6))return 0;
uint32_t value=0x260b2u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1000;break;}
case 0x25df0: { next=0x25df2;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=1001;break;}
case 0x25df2: { next=0x25df8;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1002;break;}
case 0x25df8: { next=0x25dfc;
if(memcmp(g_rom+pc,"\x61\x00\x01\x6e",4))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25dfcu);
next=target;
slot=1003;break;}
case 0x25dfc: { next=0x25e02;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1004;break;}
case 0x25e02: { next=0x25e08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25e08u);
next=target;
slot=1005;break;}
case 0x25e08: { next=0x25e0e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1006;break;}
case 0x25e0e: { next=0x25e14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25e14u);
next=target;
slot=1007;break;}
case 0x25e14: { next=0x25e16;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=1008;break;}
case 0x25e16: { next=0x25e1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25e1cu);
next=target;
slot=1009;break;}
case 0x25e1c: { next=0x25e22;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1010;break;}
case 0x25e22: { next=0x25e26;
if(memcmp(g_rom+pc,"\x60\x00\x07\x5c",4))return 0;
next=(1)?0x26580u:next;
slot=1011;break;}
case 0x260e0: { next=0x260e8;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf6\x42",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff642u,(uint16_t)(value));
render_nz(value,2);
slot=1012;break;}
case 0x260e8: { next=0x260ea;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=1013;break;}
case 0x260ea: { next=0x260f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x46\x28",6))return 0;
uint32_t target=0x24628u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x260f0u);
next=target;
slot=1014;break;}
case 0x260f0: { next=0x260f2;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=1015;break;}
case 0x260f2: { next=0x260f8;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1016;break;}
case 0x260f8: { next=0x260fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x260feu);
next=target;
slot=1017;break;}
case 0x260fe: { next=0x26104;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26104u);
next=target;
slot=1018;break;}
case 0x26104: { next=0x2610a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2610au);
next=target;
slot=1019;break;}
case 0x2610a: { next=0x26110;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x17\x00\x3e",6))return 0;
uint32_t value=0x617u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1020;break;}
case 0x26110: { next=0x26114;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1021;break;}
case 0x26114: { next=0x26118;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1022;break;}
case 0x26118: { next=0x2611e;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x06\x00\x3e",6))return 0;
uint32_t value=0x6u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1023;break;}
case 0x2611e: { next=0x26122;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=1024;break;}
case 0x26122: { next=0x26128;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26128u);
next=target;
slot=1025;break;}
case 0x26128: { next=0x2612c;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1026;break;}
case 0x2612c: { next=0x26130;
if(memcmp(g_rom+pc,"\x31\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=1027;break;}
case 0x26130: { next=0x26136;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26136u);
next=target;
slot=1028;break;}
case 0x26136: { next=0x26138;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1029;break;}
case 0x26138: { next=0x2613c;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1030;break;}
case 0x2613c: { next=0x26142;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1031;break;}
case 0x26142: { next=0x26144;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1032;break;}
case 0x26144: { next=0x2614a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2614au);
next=target;
slot=1033;break;}
case 0x2614a: { next=0x26150;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26150u);
next=target;
slot=1034;break;}
case 0x26150: { next=0x26154;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1035;break;}
case 0x26154: { next=0x26156;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=1036;break;}
case 0x26156: { next=0x26158;
if(memcmp(g_rom+pc,"\x66\x02",2))return 0;
next=((g_cpu.SR&4)==0)?0x2615au:next;
slot=1037;break;}
case 0x26158: { next=0x2615a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=1038;break;}
case 0x2615a: { next=0x2615e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=1039;break;}
case 0x2615e: { next=0x26160;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=1040;break;}
case 0x26160: { next=0x26162;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1041;break;}
case 0x26162: { next=0x26166;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x26142u:next;
slot=1042;break;}
case 0x26166: { next=0x26168;
if(memcmp(g_rom+pc,"\x7e\x00",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[7],4);
slot=1043;break;}
case 0x26168: { next=0x2616c;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1044;break;}
case 0x2616c: { next=0x2616e;
if(memcmp(g_rom+pc,"\xe5\x47",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>15)&1u;uint32_t old=value;value=(value<<1)&0xffffu;overflow|=((old^value)&0x8000u)!=0;}
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=1045;break;}
case 0x2616e: { next=0x26170;
if(memcmp(g_rom+pc,"\x22\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[1]=value;
slot=1046;break;}
case 0x26170: { next=0x26176;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x04\xf0\x5e",6))return 0;
uint32_t value=0x4f05eu & 0xffffffffu;
g_cpu.A[1]+=value;
slot=1047;break;}
case 0x26176: { next=0x26178;
if(memcmp(g_rom+pc,"\x22\x51",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]=value;
slot=1048;break;}
case 0x26178: { next=0x2617c;
if(memcmp(g_rom+pc,"\x21\x51\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=1049;break;}
case 0x2617c: { next=0x26180;
if(memcmp(g_rom+pc,"\x10\x2d\x00\x72",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[5] + (114)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=1050;break;}
case 0x26180: { next=0x26184;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x6e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (110)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1051;break;}
case 0x26184: { next=0x26188;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=1052;break;}
case 0x26188: { next=0x2618a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=1053;break;}
case 0x2618a: { next=0x2618e;
if(memcmp(g_rom+pc,"\x1b\x40\x00\x72",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[5] + (114)),(uint8_t)(value));
render_nz(value,1);
slot=1054;break;}
case 0x2618e: { next=0x26192;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (110)),(uint16_t)(value));
render_nz(value,2);
slot=1055;break;}
case 0x26192: { next=0x26198;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xde",6))return 0;
uint32_t target=0x292deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26198u);
next=target;
slot=1056;break;}
case 0x26198: { next=0x2619c;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=1057;break;}
case 0x2619c: { next=0x261a0;
if(memcmp(g_rom+pc,"\x1b\x40\x00\x72",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[5] + (114)),(uint8_t)(value));
render_nz(value,1);
slot=1058;break;}
case 0x261a0: { next=0x261a4;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x6e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (110)),(uint16_t)(value));
render_nz(value,2);
slot=1059;break;}
case 0x261a4: { next=0x261aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x261aau);
next=target;
slot=1060;break;}
case 0x261aa: { next=0x261ae;
if(memcmp(g_rom+pc,"\x65\x00\x0a\x08",4))return 0;
next=((g_cpu.SR&1)!=0)?0x26bb4u:next;
slot=1061;break;}
case 0x261ae: { next=0x261b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x261b4u);
next=target;
slot=1062;break;}
case 0x261b4: { next=0x261ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0a",6))return 0;
uint32_t target=0x1620au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x261bau);
next=target;
slot=1063;break;}
case 0x261ba: { next=0x261be;
if(memcmp(g_rom+pc,"\x65\x00\x0c\x70",4))return 0;
next=((g_cpu.SR&1)!=0)?0x26e2cu:next;
slot=1064;break;}
case 0x261be: { next=0x261c4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x25",6))return 0;
uint32_t value=0x25u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1065;break;}
case 0x261c4: { next=0x261ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x261cau);
next=target;
slot=1066;break;}
case 0x261ca: { next=0x261d0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x0c",6))return 0;
uint32_t value=0x5000cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1067;break;}
case 0x261d0: { next=0x261d4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x261e0u;
slot=1068;break;}
case 0x261d4: { next=0x261d6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1069;break;}
case 0x261d6: { next=0x261da;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1070;break;}
case 0x261da: { next=0x261e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=1071;break;}
case 0x26216: { next=0x26218;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1072;break;}
case 0x26218: { next=0x2621e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2621eu);
next=target;
slot=1073;break;}
case 0x2621e: { next=0x26220;
if(memcmp(g_rom+pc,"\x60\x30",2))return 0;
next=(1)?0x26250u:next;
slot=1074;break;}
case 0x26222: { next=0x26224;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1075;break;}
case 0x26224: { next=0x2622a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2622au);
next=target;
slot=1076;break;}
case 0x2622a: { next=0x2622c;
if(memcmp(g_rom+pc,"\x60\x24",2))return 0;
next=(1)?0x26250u:next;
slot=1077;break;}
case 0x2622c: { next=0x2622e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1078;break;}
case 0x2622e: { next=0x26234;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26234u);
next=target;
slot=1079;break;}
case 0x26234: { next=0x26236;
if(memcmp(g_rom+pc,"\x60\x1a",2))return 0;
next=(1)?0x26250u:next;
slot=1080;break;}
case 0x26236: { next=0x26238;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1081;break;}
case 0x26238: { next=0x2623e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2623eu);
next=target;
slot=1082;break;}
case 0x2623e: { next=0x26244;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x18",6))return 0;
uint32_t target=0x28b18u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26244u);
next=target;
slot=1083;break;}
case 0x26244: { next=0x26248;
if(memcmp(g_rom+pc,"\x60\x00\x00\x0a",4))return 0;
next=(1)?0x26250u:next;
slot=1084;break;}
case 0x2627a: { next=0x26280;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1085;break;}
case 0x26280: { next=0x26286;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26286u);
next=target;
slot=1086;break;}
case 0x26286: { next=0x2628c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x62\x50",6))return 0;
next=0x26250u;
slot=1087;break;}
case 0x2628c: { next=0x2628e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1088;break;}
case 0x2628e: { next=0x26294;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26294u);
next=target;
slot=1089;break;}
case 0x26294: { next=0x26296;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=1090;break;}
case 0x26296: { next=0x2629c;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1091;break;}
case 0x2629c: { next=0x262a2;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1092;break;}
case 0x262a2: { next=0x262a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x262a8u);
next=target;
slot=1093;break;}
case 0x262a8: { next=0x262ae;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1094;break;}
case 0x262ae: { next=0x262b2;
if(memcmp(g_rom+pc,"\x60\x00\x02\xd0",4))return 0;
next=(1)?0x26580u:next;
slot=1095;break;}
case 0x26330: { next=0x26336;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1096;break;}
case 0x26336: { next=0x2633c;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1097;break;}
case 0x2633c: { next=0x26342;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=1098;break;}
case 0x26342: { next=0x26344;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=1099;break;}
case 0x26344: { next=0x2634a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1100;break;}
case 0x2634a: { next=0x2634e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2635au;
slot=1101;break;}
case 0x2634e: { next=0x26350;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1102;break;}
case 0x26350: { next=0x26354;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1103;break;}
case 0x26354: { next=0x2635a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=1104;break;}
case 0x2635e: { next=0x26364;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26364u);
next=target;
slot=1105;break;}
case 0x26364: { next=0x26366;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1106;break;}
case 0x26366: { next=0x2636c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2636cu);
next=target;
slot=1107;break;}
case 0x2636c: { next=0x26372;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1108;break;}
case 0x26372: { next=0x26378;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26378u);
next=target;
slot=1109;break;}
case 0x26378: { next=0x2637a;
if(memcmp(g_rom+pc,"\x7c\x06",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[6],4);
slot=1110;break;}
case 0x2637a: { next=0x26380;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1111;break;}
case 0x26380: { next=0x26386;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xb2",6))return 0;
uint32_t value=0x260b2u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1112;break;}
case 0x26386: { next=0x2638c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2638cu);
next=target;
slot=1113;break;}
case 0x2638c: { next=0x26392;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1114;break;}
case 0x26392: { next=0x26398;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26398u);
next=target;
slot=1115;break;}
case 0x26398: { next=0x2639e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x20",6))return 0;
uint32_t value=0x30020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1116;break;}
case 0x2639e: { next=0x263a2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x263aeu;
slot=1117;break;}
case 0x263a2: { next=0x263a4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1118;break;}
case 0x263a4: { next=0x263a8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=1119;break;}
case 0x263a8: { next=0x263ae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=1120;break;}
case 0x263b2: { next=0x263b4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1121;break;}
case 0x263b4: { next=0x263ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x263bau);
next=target;
slot=1122;break;}
case 0x263ba: { next=0x263c0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1123;break;}
case 0x263c0: { next=0x263c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x263c6u);
next=target;
slot=1124;break;}
case 0x263c6: { next=0x263cc;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xb2",6))return 0;
uint32_t value=0x260b2u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=1125;break;}
case 0x263cc: { next=0x263ce;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=1126;break;}
case 0x263ce: { next=0x263d4;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1127;break;}
case 0x263d4: { next=0x263da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x263dau);
next=target;
slot=1128;break;}
case 0x263da: { next=0x263e0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1129;break;}
case 0x263e0: { next=0x263e4;
if(memcmp(g_rom+pc,"\x60\x00\x01\x9e",4))return 0;
next=(1)?0x26580u:next;
slot=1130;break;}
case 0x264fa: { next=0x264fc;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=1131;break;}
case 0x264fc: { next=0x26502;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x46\x28",6))return 0;
uint32_t target=0x24628u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26502u);
next=target;
slot=1132;break;}
case 0x26502: { next=0x26504;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=1133;break;}
case 0x26504: { next=0x2650a;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=1134;break;}
case 0x2650a: { next=0x26510;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\x68",6))return 0;
uint32_t target=0x25f68u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26510u);
next=target;
slot=1135;break;}
case 0x26510: { next=0x26512;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1136;break;}
case 0x26512: { next=0x26516;
if(memcmp(g_rom+pc,"\x61\x00\x09\x2c",4))return 0;
uint32_t target=0x26e40u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26516u);
next=target;
slot=1137;break;}
case 0x26516: { next=0x2651c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[1]=value;
slot=1138;break;}
case 0x2651c: { next=0x26522;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26522u);
next=target;
slot=1139;break;}
case 0x26522: { next=0x26528;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1140;break;}
case 0x26528: { next=0x2652e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2652eu);
next=target;
slot=1141;break;}
case 0x2652e: { next=0x26530;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=1142;break;}
case 0x26530: { next=0x26536;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26536u);
next=target;
slot=1143;break;}
case 0x26536: { next=0x2653c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x24",6))return 0;
uint32_t value=0x24u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1144;break;}
case 0x2653c: { next=0x26544;
if(memcmp(g_rom+pc,"\x2b\x7c\x00\x00\x00\x07\x00\x62",8))return 0;
uint32_t value=0x7u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (98)),(uint32_t)(value));
render_nz(value,4);
slot=1145;break;}
case 0x26544: { next=0x26546;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=1146;break;}
case 0x26546: { next=0x2654c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2654cu);
next=target;
slot=1147;break;}
case 0x2654c: { next=0x26550;
if(memcmp(g_rom+pc,"\x4a\xad\x00\x62",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (98)));
render_nz(value,4);
slot=1148;break;}
case 0x26550: { next=0x26552;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x26558u:next;
slot=1149;break;}
case 0x26552: { next=0x26556;
if(memcmp(g_rom+pc,"\x53\xad\x00\x62",4))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[5] + (98)));
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
m68k_write32((uint32_t)(g_cpu.A[5] + (98)),(uint32_t)(value));
slot=1150;break;}
case 0x26556: { next=0x26558;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x26568u:next;
slot=1151;break;}
case 0x26558: { next=0x26560;
if(memcmp(g_rom+pc,"\x2b\x7c\x00\x00\x00\x07\x00\x62",8))return 0;
uint32_t value=0x7u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (98)),(uint32_t)(value));
render_nz(value,4);
slot=1152;break;}
case 0x26560: { next=0x26562;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=1153;break;}
case 0x26562: { next=0x26568;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26568u);
next=target;
slot=1154;break;}
case 0x26568: { next=0x2656e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2656eu);
next=target;
slot=1155;break;}
case 0x2656e: { next=0x26570;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=1156;break;}
case 0x26570: { next=0x26572;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1157;break;}
case 0x26572: { next=0x26576;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd0",4))return 0;
next=((g_cpu.SR&4)==0)?0x26544u:next;
slot=1158;break;}
case 0x26576: { next=0x2657a;
if(memcmp(g_rom+pc,"\x60\x00\x08\xb4",4))return 0;
next=(1)?0x26e2cu:next;
slot=1159;break;}
case 0x2657a: { next=0x26580;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1160;break;}
case 0x26e40: { next=0x26e46;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x7e\x74",6))return 0;
next=0x27e74u;
slot=1161;break;}
case 0x280b2: { next=0x280b4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=1162;break;}
case 0x280b4: { next=0x280b8;
if(memcmp(g_rom+pc,"\x4e\xba\x00\x56",4))return 0;
uint32_t target=0x2810cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x280b8u);
next=target;
slot=1163;break;}
case 0x28b90: { next=0x28b94;
if(memcmp(g_rom+pc,"\x38\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1164;break;}
case 0x28b94: { next=0x28b98;
if(memcmp(g_rom+pc,"\x02\x44\xff\xf7",4))return 0;
uint32_t b=0xfff7u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1165;break;}
case 0x28b98: { next=0x28b9c;
if(memcmp(g_rom+pc,"\x31\x44\x00\x26",4))return 0;
uint32_t value=g_cpu.D[4] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(value));
render_nz(value,2);
slot=1166;break;}
case 0x28b9c: { next=0x28b9e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1167;break;}
case 0x2e63c: { next=0x2e644;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x04\x00\xff\xa0\x2d",8))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8(0xffa02du,(uint8_t)(value));
render_nz(value,1);
slot=1168;break;}
case 0x2e644: { next=0x2e64c;
if(memcmp(g_rom+pc,"\x23\xed\x00\x28\x00\xff\x9f\x28",8))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
m68k_write32(0xff9f28u,(uint32_t)(value));
render_nz(value,4);
slot=1169;break;}
case 0x2e64c: { next=0x2e652;
if(memcmp(g_rom+pc,"\x23\xcd\x00\xff\x9f\x2c",6))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
m68k_write32(0xff9f2cu,(uint32_t)(value));
render_nz(value,4);
slot=1170;break;}
case 0x2e652: { next=0x2e654;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=1171;break;}
case 0x4dea8: { next=0x4deaa;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=1172;break;}
case 0x4deaa: { next=0x4deb0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x7e\x74",6))return 0;
next=0x27e74u;
slot=1173;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions70_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions70_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions70_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
