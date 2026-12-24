/* AUTO-GENERATED static C. See generate_actions72.py and ACTION72_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions72_instructions;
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

static const unsigned pcs[]={0x274f8,0x274fa,0x27500,0x27506,0x2750c,0x27512,0x27518,0x2751e,0x27524,0x27528,0x2752c,0x27532,0x27534,0x27536,0x27538,0x2753e,0x27544,0x27548,0x2754e,0x27554,0x2755a,0x27560,0x27566,0x2756c,0x27572,0x27574,0x27578,0x2757a,0x2757e,0x27584,0x27588,0x2758e,0x27594,0x27a8e,0x27a90,0x27a92,0x27a94,0x27a96,0x280c6,0x280c8,0x300fa,0x300fe,0x322f8,0x322fa,0x32300,0x32306,0x3230a,0x3230c,0x32310,0x32316,0x32318,0x3231e,0x32322,0x32324,0x32328,0x3232e,0x32330,0x32336,0x3233a,0x3233c,0x32340,0x32346,0x32510,0x32516,0x32518,0x3251a,0x32524,0x3252a,0x3252c,0x32530,0x32532,0x32538,0x330c8,0x330ca,0x330cc,0x330ce,0x330d0,0x330d4,0x330d6,0x330d8,0x330dc,0x330de,0x330e0,0x330e6,0x330ec,0x330ee,0x330f2,0x330f8,0x330fa,0x330fe,0x33102,0x33104,0x3310e,0x33110,0x33112,0x33114,0x33118,0x3311e,0x33124,0x33126,0x33128,0x3312e,0x33130,0x33134,0x3313a,0x3313e,0x33140,0x33144,0x33146,0x3314c,0x3314e,0x33150,0x33156,0x33158,0x3315e,0x33160,0x33162,0x33166,0x3316a,0x3316c,0x33170,0x33172,0x33174,0x33176,0x3317c,0x3317e,0x33180,0x33184,0x33188,0x3318c,0x33192,0x33198,0x331a2,0x331a8,0x331ae,0x331b2,0x331b6,0x331ba,0x331be,0x331c2,0x331ca,0x331d2,0x331d6,0x331da,0x331de,0x331e2,0x331e4,0x331e8,0x331ec,0x331f4,0x331fa,0x33200,0x33202,0x33208,0x3320c,0x33210,0x33212,0x33218,0x3321c,0x3321e,0x33222,0x33228,0x3322a,0x3322e,0x33230,0x33236,0x3323a,0x33242,0x33244,0x3324a,0x33250,0x33254,0x33256,0x3325a,0x3325e,0x33264,0x33268,0x3326a,0x3326c,0x33272,0x33274,0x333c4,0x333ca,0x333d0,0x333d6,0x333dc,0x333de,0x333e0,0x333e2,0x333e8,0x333ea,0x333ee,0x333f0,0x333f4,0x333fa,0x33400,0x33406,0x3340c,0x33412,0x33418,0x3341e,0x33420,0x33424,0x33426,0x3342c,0x3342e,0x33430,0x33436,0x3343e,0x33442,0x33446,0x33448,0x3344a,0x3344e,0x33452,0x33454,0x33458,0x3345e,0x33460,0x33462,0x33468,0x3346a,0x33888,0x33890,0x33896,0x3389c,0x3389e,0x338a4,0x338aa,0x338b2,0x338b4,0x338b6,0x338bc,0x338be,0x339ae,0x339b4,0x339ba,0x339c4,0x339ca,0x339d0,0x339d6,0x339e0,0x339e6,0x339ec,0x339ee,0x339f4,0x339fa,0x33a02,0x33a08,0x33a0e,0x33a12,0x33a16,0x33a1a,0x33a1e,0x33a20,0x33a24,0x33a26,0x33a28,0x33a2a,0x33a2c,0x33a2e,0x33a30,0x33a32,0x33a34,0x33a36,0x33a3a,0x33a3e,0x33a40,0x33a44,0x33a4a,0x33a4c,0x33a50,0x33a52,0x33a56,0x33a5c,0x33a5e,0x33a64,0x33fbe,0x33fc0,0x33fc6,0x33fc8,0x33fce,0x33fd4,0x33fda,0x33fdc,0x33fe2,0x33fec,0x33ff2,0x33ff4,0x33ffa,0x34004,0x3400a,0x3400c,0x3400e,0x34012,0x34018,0x3401a,0x34020,0x34024,0x34026,0x3402a,0x34030,0x34032,0x34038,0x3403c,0x3403e,0x34042,0x34048,0x340f2,0x340f4,0x340f8,0x340fa,0x34100,0x34104,0x34108,0x3410a,0x3410c,0x3410e,0x34110,0x34112,0x34116,0x34118,0x3411c,0x3411e,0x34122,0x34124,0x34128,0x3412a,0x3412e,0x34132,0x34136,0x34138,0x3413a,0x3413c,0x34140,0x34148,0x3414c,0x3414e,0x34154,0x34156,0x3415a,0x3415e,0x358e6,0x358e8,0x358ec,0x358f0,0x358f4,0x358fa,0x358fc,0x35900,0x35902,0x35904,0x3590a,0x3590c,0x3e208,0x3e20a,0x3e210,0x3e212,0x49d10,0x49d16,0x49d1c,0x49d22,0x49d28,0x49d2a,0x49d30,0x49d32,0x49d38,0x49d3c,0x49d40,0x49d44,0x49d46,0x49d4a,0x49d50,0x49d56,0x49d5a,0x49d5c,0x49d60,0x49d66,0x49d6c,0x49d72,0x49d78,0x49d7c,0x49d7e,0x49d82,0x49d88,0x49d8e,0x4a1ea,0x4a1ee,0x4a1f0,0x4a1f4,0x4a1fa,0x4a200,0x4a206,0x4a20c,0x4a20e,0x4a212,0x4a214,0x4a218,0x4a21e,0x4a224,0x4a22e,0x4a234,0x4a23a,0x4a240,0x4a246,0x4a24c,0x4a252,0x4a254,0x4a256,0x4a25a,0x4a25c,0x4a260,0x4a266,0x4a268,0x4a26e,0x4a270,0x4a272,0x4a276,0x4a278,0x4a27c,0x4a282,0x4a284,0x4a286,0x4a28a,0x4a28c,0x4a290,0x4a296,0x4a298,0x4a29e,0x4a2a0,0x4a2a2,0x4a2a6,0x4a2a8,0x4a2ac,0x4a382,0x4a386,0x4a38a,0x4a390,0x4a394,0x4a39a,0x4a39e,0x4a3a0,0x4a3a4,0x4a3a6,0x4a3a8,0x4a3ae,0x4a3b0,0x4a3b4,0x4a3ba,0x4a3c0,0x4a3c6,0x4a3c8,0x4a3ce,0x4a3d0,0x4a3d6,0x4a3d8,0x4a3da,0x4a3de,0x4a6ba,0x4a6be,0x4a6c0,0x4a6c4,0x4a6ca,0x4a6d0,0x4a6d6,0x4a6dc,0x4a6de,0x4a6e4,0x4a6ea,0x4a6ee,0x4a6f0,0x4a6f4,0x4a6fa,0x4a704,0x4a70a,0x4a710,0x4a712,0x4a718,0x4a71e,0x4cbcc,0x4cbd0,0x4cbd2,0x4cbd6,0x4cbdc,0x4cbde,0x4cbe4,0x4cbe8,0x4cbec,0x4cbee,0x4cbf0,0x4cbf4,0x4cbf6,0x4cbfa,0x4cbfc,0x4cc00,0x4cc04,0x4cc08,0x4cc0e,0x4cc12,0x4cc16,0x4cc1e,0x4cc20,0x4cc24,0x4cc26,0x4cc2a,0x4cc30,0x4cc32,0x4cc34,0x4cc36,0x4cc38,0x4cc3a,0x4cc3c,0x4cc3e,0x4cc40,0x4cc42,0x4cc44,0x4cc46,0x4cc4a,0x4cc50,0x4cc56,0x4cc5c,0x4cc62,0x4cc68,0x4cc6a,0x4cc6e,0x4cc74,0x4cc76,0x4cc7a,0x4cc7c,0x4cc82,0x4cc88,0x4cc96,0x4cc9a,0x4cc9c,0x4cc9e,0x4cca2,0x4cca4,0x4cca8,0x4ccae,0x4ccb0,0x4e7f4,0x4e7f8,0x4e7fa,0x4e7fe,0x4e804,0x4e806,0x4e80c,0x4e810,0x4e816,0x4e818,0x4e81c,0x4e81e,0x4e822,0x4e828,0x4e82a,0x4e830,0x4e83a,0x4e840,0x4e842,0x4e846,0x4e848,0x4e84e,0x4e852,0x4e854,0x4e856,0x4e858,0x4e85c,0x4e85e,0x4e862,0x4e868,0x4e86a,0x4e86c,0x4e86e,0x4e872,0x4e876,0x4e87a,0x4e880,0x4e882,0x4e888,0x4e88c,0x4e890,0x4e892,0x4e896,0x4e898,0x4e89c,0x4e8a2,0x4e8a8,0x4e8ae,0x4e8b4,0x4e8b8,0x4e8d4,0x4e8d6,0x4e8dc,0x4e8e2,0x4e8e6,0x4e8ea,0x4e8ec,0x4e8f2,0x4e8f6,0x4e8fc,0x4e902,0x4e908,0x4e90e,0x4e914,0x4e916,0x4e918,0x4e91a,0x4e91c,0x4e91e,0x4e924,0x4e926,0x4e92a,0x4e92c,0x4e930,0x4e936,0x4e93c,0x4e942,0x4e944,0x4e946,0x4e94a,0x4e94c,0x4e950,0x4e956,0x4e958,0x4e95e,0x4e960,0x4e964,0x4e96a,0x4e96c,0x4e96e,0x4e972,0x4e974,0x4e978,0x4e97e,0x4e980,0x4e986,0x4e988,0x4e98c,0x4e992,0x4e994,0x4e996,0x4e99a,0x4e99c,0x4e9a0,0x4ebde,0x4ebe4,0x4ebea,0x4ebf0,0x4ebf2,0x4ebf8,0x4ebfc,0x4ec02,0x4ec04,0x4ec06,0x4ec0a,0x4ec10,0x4ec18,0x4ec1a,0x4ec1c,0x4ec1e,0x4ec24,0x4ec26,0x4ec2c,0x4ec2e,0x4ec34,0x4ec36,0x4ec38,0x4ec3e,0x4ec40,0x4ed04,0x4ed10,0x66830,0x66836,0x6683c,0x66844,0x66846,0x6684c,0x66852,0x66854,0x6685a,0x66878,0x6687e,0x66882,0x66888,0x6688a,0x66890,0x66892,0x668fa,0x66900,0x66904,0x66908,0x6690e,0x66950,0x66954,0x66958,0x6695a,0x66960,0x66966,0x66968,0x6696e,0x66974,0x6697a,0x6697c,0x66982,0x66986,0x6698c,0x6698e,0x66994,0x6699a,0x669a0,0x669a2,0x669a4,0x669a8,0x669c0,0x669c4,0x669da,0x669de,0x669ea,0x67718,0x6771e,0x67722,0x67724,0x67728,0x6772a,0x67742,0x67748,0x6774e,0x67754,0x6775c,0x67766,0x677a0,0x677a4,0x677aa,0x677ac,0x677b0,0x677b2,0x677ba,0x677cc,0x677d0,0x677d6,0x677dc,0x677e0,0x677e6,0x677ec,0x677ee,0x677f4,0x677fa,0x67800,0x67806,0x6780c,0x67810,0x67814,0x67818,0x6781e,0x67824,0x6782a,0x67830,0x67836};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions72_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x27524:return 2;case 0x27528:return 2;case 0x27536:return 2;case 0x2753e:return 2;case 0x2754e:return 2;case 0x2755a:return 2;case 0x27560:return 2;case 0x27566:return 2;case 0x27a8e:return 2;case 0x27a96:return 3;case 0x280c8:return 2;case 0x300fe:return 2;case 0x322fa:return 2;case 0x32306:return 2;case 0x32310:return 2;case 0x32330:return 2;case 0x32524:return 2;case 0x32532:return 2;case 0x330f8:return 2;case 0x3310e:return 2;case 0x33134:return 2;case 0x33150:return 2;case 0x33176:return 2;case 0x331a2:return 2;case 0x331fa:return 2;case 0x33200:return 3;case 0x33212:return 2;case 0x33244:return 2;case 0x3324a:return 2;case 0x3325e:return 2;case 0x333c4:return 2;case 0x333d6:return 2;case 0x333fa:return 2;case 0x33400:return 2;case 0x33426:return 2;case 0x33890:return 2;case 0x33896:return 2;case 0x3389e:return 2;case 0x338a4:return 2;case 0x339c4:return 2;case 0x339e0:return 2;case 0x339f4:return 2;case 0x33a44:return 2;case 0x33a5e:return 2;case 0x33fc0:return 2;case 0x33fc8:return 2;case 0x33fd4:return 2;case 0x33fec:return 2;case 0x34004:return 2;case 0x34012:return 2;case 0x34032:return 2;case 0x3414e:return 2;case 0x35904:return 2;case 0x3590c:return 3;case 0x49d16:return 2;case 0x49d1c:return 2;case 0x49d22:return 2;case 0x49d2a:return 2;case 0x49d32:return 2;case 0x49d38:return 2;case 0x49d66:return 2;case 0x49d88:return 2;case 0x4a1fa:return 2;case 0x4a206:return 2;case 0x4a21e:return 2;case 0x4a22e:return 2;case 0x4a23a:return 2;case 0x4a240:return 2;case 0x4a246:return 2;case 0x4a268:return 2;case 0x4a298:return 2;case 0x4a38a:return 2;case 0x4a394:return 2;case 0x4a3b4:return 2;case 0x4a3ba:return 2;case 0x4a3c8:return 2;case 0x4a3d0:return 2;case 0x4a6d0:return 2;case 0x4a6d6:return 2;case 0x4a6de:return 2;case 0x4a704:return 2;case 0x4a70a:return 2;case 0x4a712:return 2;case 0x4a718:return 2;case 0x4cbde:return 2;case 0x4cbe8:return 2;case 0x4cbf0:return 2;case 0x4cbf6:return 2;case 0x4cbfc:return 2;case 0x4cc04:return 2;case 0x4cc08:return 2;case 0x4cc34:return 2;case 0x4cc38:return 2;case 0x4cc3c:return 2;case 0x4cc40:return 2;case 0x4cc44:return 2;case 0x4cc46:return 2;case 0x4cc4a:return 2;case 0x4cc50:return 2;case 0x4cc56:return 2;case 0x4cc62:return 2;case 0x4cc6e:return 2;case 0x4cc7c:return 2;case 0x4cc88:return 2;case 0x4e806:return 2;case 0x4e810:return 2;case 0x4e82a:return 2;case 0x4e83a:return 2;case 0x4e848:return 2;case 0x4e87a:return 2;case 0x4e882:return 2;case 0x4e88c:return 2;case 0x4e8a2:return 2;case 0x4e8ae:return 2;case 0x4e8b4:return 2;case 0x4e8d6:return 2;case 0x4e8dc:return 2;case 0x4e8f6:return 2;case 0x4e8fc:return 2;case 0x4e902:return 2;case 0x4e90e:return 2;case 0x4e91e:return 2;case 0x4e936:return 2;case 0x4e958:return 2;case 0x4e980:return 2;case 0x4ebf0:return 3;case 0x4ebf2:return 2;case 0x4ebfc:return 2;case 0x4ec1c:return 2;case 0x4ec1e:return 2;case 0x4ec26:return 2;case 0x4ec2e:return 2;case 0x66844:return 3;case 0x66892:return 3;case 0x66958:return 3;case 0x6697a:return 2;case 0x669a0:return 2;case 0x669a2:return 3;case 0x669ea:return 3;case 0x67766:return 3;case 0x677cc:return 2;case 0x677d0:return 2;case 0x677d6:return 2;case 0x677dc:return 2;case 0x677e0:return 2;case 0x677ee:return 2;case 0x677f4:return 2;case 0x677fa:return 2;case 0x67800:return 2;case 0x67806:return 2;case 0x6780c:return 2;case 0x67810:return 2;case 0x67814:return 2;case 0x67818:return 2;case 0x6781e:return 2;default:return 0;}}
int umk3_native_actions72_step(unsigned pc){if(pc<0x274f8||pc>0x67836)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x274f8: { next=0x274fa;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=0;break;}
case 0x274fa: { next=0x27500;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=1;break;}
case 0x27500: { next=0x27506;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=2;break;}
case 0x27506: { next=0x2750c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=3;break;}
case 0x2750c: { next=0x27512;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=4;break;}
case 0x27512: { next=0x27518;
if(memcmp(g_rom+pc,"\x28\x3c\xff\xcd\x00\x01",6))return 0;
uint32_t value=0xffcd0001u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=5;break;}
case 0x27518: { next=0x2751e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=6;break;}
case 0x2751e: { next=0x27524;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x01",6))return 0;
uint32_t value=0x1u & 0xffffffffu;
g_cpu.A[2]=value;
slot=7;break;}
case 0x27524: { next=0x27528;
if(memcmp(g_rom+pc,"\x61\x00\x05\x68",4))return 0;
uint32_t target=0x27a8eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27528u);
next=target;
slot=8;break;}
case 0x27528: { next=0x2752c;
if(memcmp(g_rom+pc,"\x61\x00\x06\xb6",4))return 0;
uint32_t target=0x27be0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2752cu);
next=target;
slot=9;break;}
case 0x2752c: { next=0x27532;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x09\x00\x48",6))return 0;
uint32_t value=0x9u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=10;break;}
case 0x27532: { next=0x27534;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=11;break;}
case 0x27534: { next=0x27536;
if(memcmp(g_rom+pc,"\x72\xd8",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xd8;
render_nz(g_cpu.D[1],4);
slot=12;break;}
case 0x27536: { next=0x27538;
if(memcmp(g_rom+pc,"\x61\x50",2))return 0;
uint32_t target=0x27588u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27538u);
next=target;
slot=13;break;}
case 0x27538: { next=0x2753e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=14;break;}
case 0x2753e: { next=0x27544;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x98",6))return 0;
uint32_t target=0x28998u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27544u);
next=target;
slot=15;break;}
case 0x27544: { next=0x27548;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=16;break;}
case 0x27548: { next=0x2754e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=17;break;}
case 0x2754e: { next=0x27554;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27554u);
next=target;
slot=18;break;}
case 0x27554: { next=0x2755a;
if(memcmp(g_rom+pc,"\x06\x80\x00\x01\x00\x00",6))return 0;
uint32_t b=0x10000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=19;break;}
case 0x2755a: { next=0x27560;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27560u);
next=target;
slot=20;break;}
case 0x27560: { next=0x27566;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x00",6))return 0;
uint32_t target=0x1c300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27566u);
next=target;
slot=21;break;}
case 0x27566: { next=0x2756c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2756cu);
next=target;
slot=22;break;}
case 0x2756c: { next=0x27572;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x7c\xc8",6))return 0;
uint32_t value=0x27cc8u & 0xffffffffu;
g_cpu.A[1]=value;
slot=23;break;}
case 0x27572: { next=0x27574;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=24;break;}
case 0x27574: { next=0x27578;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x27584u;
slot=25;break;}
case 0x27578: { next=0x2757a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=26;break;}
case 0x2757a: { next=0x2757e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=27;break;}
case 0x2757e: { next=0x27584;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=28;break;}
case 0x27584: { next=0x27588;
if(memcmp(g_rom+pc,"\x60\x00\x06\xfc",4))return 0;
next=(1)?0x27c82u:next;
slot=29;break;}
case 0x27588: { next=0x2758e;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=30;break;}
case 0x2758e: { next=0x27594;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x14\x00\x14",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (20)));
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=31;break;}
case 0x27594: { next=0x2759a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc3\x5e",6))return 0;
next=0x1c35eu;
slot=32;break;}
case 0x27a8e: { next=0x27a90;
if(memcmp(g_rom+pc,"\x61\x2a",2))return 0;
uint32_t target=0x27abau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27a90u);
next=target;
slot=33;break;}
case 0x27a90: { next=0x27a92;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=34;break;}
case 0x27a92: { next=0x27a94;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=35;break;}
case 0x27a94: { next=0x27a96;
if(memcmp(g_rom+pc,"\x66\x02",2))return 0;
next=((g_cpu.SR&4)==0)?0x27a98u:next;
slot=36;break;}
case 0x27a96: { next=0x27a98;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=37;break;}
case 0x280c6: { next=0x280c8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=38;break;}
case 0x280c8: { next=0x280cc;
if(memcmp(g_rom+pc,"\x4e\xba\x00\x42",4))return 0;
uint32_t target=0x2810cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x280ccu);
next=target;
slot=39;break;}
case 0x300fa: { next=0x300fe;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x300fe: { next=0x30104;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x66\xe8",6))return 0;
uint32_t target=0x566e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30104u);
next=target;
slot=41;break;}
case 0x322f8: { next=0x322fa;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x322fa: { next=0x32300;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32300u);
next=target;
slot=43;break;}
case 0x32300: { next=0x32306;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0c\x00\x12",6))return 0;
uint32_t value=0xc0012u & 0xffffffffu;
g_cpu.A[3]=value;
slot=44;break;}
case 0x32306: { next=0x3230a;
if(memcmp(g_rom+pc,"\x61\x00\x16\x80",4))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3230au);
next=target;
slot=45;break;}
case 0x3230a: { next=0x3230c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=46;break;}
case 0x3230c: { next=0x32310;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=47;break;}
case 0x32310: { next=0x32316;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32316u);
next=target;
slot=48;break;}
case 0x32316: { next=0x32318;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=49;break;}
case 0x32318: { next=0x3231e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x23\x4a",6))return 0;
uint32_t value=0x3234au & 0xffffffffu;
g_cpu.A[3]=value;
slot=50;break;}
case 0x3231e: { next=0x32322;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3232eu;
slot=51;break;}
case 0x32322: { next=0x32324;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=52;break;}
case 0x32324: { next=0x32328;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=53;break;}
case 0x32328: { next=0x3232e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=54;break;}
case 0x3232e: { next=0x32330;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=55;break;}
case 0x32330: { next=0x32336;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32336u);
next=target;
slot=56;break;}
case 0x32336: { next=0x3233a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32346u;
slot=57;break;}
case 0x3233a: { next=0x3233c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=58;break;}
case 0x3233c: { next=0x32340;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=59;break;}
case 0x32340: { next=0x32346;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x88",6))return 0;
next=0x33888u;
slot=60;break;}
case 0x32346: { next=0x3234a;
if(memcmp(g_rom+pc,"\x60\x00\x16\x60",4))return 0;
next=(1)?0x339a8u:next;
slot=61;break;}
case 0x32510: { next=0x32516;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x25\x00\x04",6))return 0;
uint32_t value=0x25u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=62;break;}
case 0x32516: { next=0x32518;
if(memcmp(g_rom+pc,"\x7a\x02",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[5],4);
slot=63;break;}
case 0x32518: { next=0x3251a;
if(memcmp(g_rom+pc,"\x72\x26",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x26;
render_nz(g_cpu.D[1],4);
slot=64;break;}
case 0x3251a: { next=0x32524;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x25\x3e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x3253eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=65;break;}
case 0x32524: { next=0x3252a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3252au);
next=target;
slot=66;break;}
case 0x3252a: { next=0x3252c;
if(memcmp(g_rom+pc,"\x53\x45",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=67;break;}
case 0x3252c: { next=0x32530;
if(memcmp(g_rom+pc,"\x66\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)==0)?0x32518u:next;
slot=68;break;}
case 0x32530: { next=0x32532;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=69;break;}
case 0x32532: { next=0x32538;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32538u);
next=target;
slot=70;break;}
case 0x32538: { next=0x3253e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x25\x10",6))return 0;
next=0x32510u;
slot=71;break;}
case 0x330c8: { next=0x330ca;
if(memcmp(g_rom+pc,"\x34\x5b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=72;break;}
case 0x330ca: { next=0x330cc;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=73;break;}
case 0x330cc: { next=0x330ce;
if(memcmp(g_rom+pc,"\x67\x56",2))return 0;
next=((g_cpu.SR&4)!=0)?0x33124u:next;
slot=74;break;}
case 0x330ce: { next=0x330d0;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=75;break;}
case 0x330d0: { next=0x330d4;
if(memcmp(g_rom+pc,"\x34\x29\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (16)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=76;break;}
case 0x330d4: { next=0x330d6;
if(memcmp(g_rom+pc,"\xd4\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=77;break;}
case 0x330d6: { next=0x330d8;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=78;break;}
case 0x330d8: { next=0x330dc;
if(memcmp(g_rom+pc,"\x36\x29\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (20)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=79;break;}
case 0x330dc: { next=0x330de;
if(memcmp(g_rom+pc,"\xd6\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=80;break;}
case 0x330de: { next=0x330e0;
if(memcmp(g_rom+pc,"\x3e\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=81;break;}
case 0x330e0: { next=0x330e6;
if(memcmp(g_rom+pc,"\x02\x87\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[7]=value;
render_nz(value,4);
slot=82;break;}
case 0x330e6: { next=0x330ec;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=83;break;}
case 0x330ec: { next=0x330ee;
if(memcmp(g_rom+pc,"\x2a\x13",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=84;break;}
case 0x330ee: { next=0x330f2;
if(memcmp(g_rom+pc,"\x2c\x2b\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (4)));
g_cpu.D[6]=value;
render_nz(value,4);
slot=85;break;}
case 0x330f2: { next=0x330f8;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa8",6))return 0;
m68k_write32(0xffc4a8u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=86;break;}
case 0x330f8: { next=0x330fa;
if(memcmp(g_rom+pc,"\x61\x3a",2))return 0;
uint32_t target=0x33134u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x330fau);
next=target;
slot=87;break;}
case 0x330fa: { next=0x330fe;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x08",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (8)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=88;break;}
case 0x330fe: { next=0x33102;
if(memcmp(g_rom+pc,"\x08\x00\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=89;break;}
case 0x33102: { next=0x33104;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x33110u:next;
slot=90;break;}
case 0x33104: { next=0x3310e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x01\x00\xff\xc4\xa8",10))return 0;
uint32_t value=0x1u & 0xffffffffu;
m68k_write32(0xffc4a8u,(uint32_t)(value));
render_nz(value,4);
slot=91;break;}
case 0x3310e: { next=0x33110;
if(memcmp(g_rom+pc,"\x61\x24",2))return 0;
uint32_t target=0x33134u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33110u);
next=target;
slot=92;break;}
case 0x33110: { next=0x33112;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=93;break;}
case 0x33112: { next=0x33114;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=94;break;}
case 0x33114: { next=0x33118;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd6",4))return 0;
next=((g_cpu.SR&4)==0)?0x330ecu:next;
slot=95;break;}
case 0x33118: { next=0x3311e;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x00\x00\x18",6))return 0;
uint32_t value=0x18u & 0xffffffffu;
g_cpu.A[3]+=value;
slot=96;break;}
case 0x3311e: { next=0x33124;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=97;break;}
case 0x33124: { next=0x33126;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=98;break;}
case 0x33126: { next=0x33128;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=99;break;}
case 0x33128: { next=0x3312e;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=100;break;}
case 0x3312e: { next=0x33130;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=101;break;}
case 0x33130: { next=0x33134;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=102;break;}
case 0x33134: { next=0x3313a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3313au);
next=target;
slot=103;break;}
case 0x3313a: { next=0x3313e;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x08",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (8)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=104;break;}
case 0x3313e: { next=0x33140;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=105;break;}
case 0x33140: { next=0x33144;
if(memcmp(g_rom+pc,"\x32\x2b\x00\x0a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (10)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=106;break;}
case 0x33144: { next=0x33146;
if(memcmp(g_rom+pc,"\x48\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[1]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[1],4);
slot=107;break;}
case 0x33146: { next=0x3314c;
if(memcmp(g_rom+pc,"\x02\x80\xff\xff\xff\xfe",6))return 0;
uint32_t b=0xfffffffeu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=108;break;}
case 0x3314c: { next=0x3314e;
if(memcmp(g_rom+pc,"\xef\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<7;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=109;break;}
case 0x3314e: { next=0x33150;
if(memcmp(g_rom+pc,"\xef\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<7;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=110;break;}
case 0x33150: { next=0x33156;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33156u);
next=target;
slot=111;break;}
case 0x33156: { next=0x33158;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=112;break;}
case 0x33158: { next=0x3315e;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xa8",6))return 0;
uint32_t value=m68k_read32(0xffc4a8u);
render_nz(value,4);
slot=113;break;}
case 0x3315e: { next=0x33160;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x33162u:next;
slot=114;break;}
case 0x33160: { next=0x33162;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=115;break;}
case 0x33162: { next=0x33166;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=116;break;}
case 0x33166: { next=0x3316a;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x0c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (12)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=117;break;}
case 0x3316a: { next=0x3316c;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=118;break;}
case 0x3316c: { next=0x33170;
if(memcmp(g_rom+pc,"\x32\x2b\x00\x0e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (14)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=119;break;}
case 0x33170: { next=0x33172;
if(memcmp(g_rom+pc,"\x48\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[1]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[1],4);
slot=120;break;}
case 0x33172: { next=0x33174;
if(memcmp(g_rom+pc,"\xef\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<7;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=121;break;}
case 0x33174: { next=0x33176;
if(memcmp(g_rom+pc,"\xef\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<7;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=122;break;}
case 0x33176: { next=0x3317c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3317cu);
next=target;
slot=123;break;}
case 0x3317c: { next=0x3317e;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=124;break;}
case 0x3317e: { next=0x33180;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=125;break;}
case 0x33180: { next=0x33184;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=126;break;}
case 0x33184: { next=0x33188;
if(memcmp(g_rom+pc,"\x31\x42\x00\x10",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=127;break;}
case 0x33188: { next=0x3318c;
if(memcmp(g_rom+pc,"\x31\x43\x00\x14",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=128;break;}
case 0x3318c: { next=0x33192;
if(memcmp(g_rom+pc,"\x2f\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=129;break;}
case 0x33192: { next=0x33198;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x14",6))return 0;
uint32_t value=0x114u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=130;break;}
case 0x33198: { next=0x331a2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x32\x02\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x33202u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=131;break;}
case 0x331a2: { next=0x331a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x331a8u);
next=target;
slot=132;break;}
case 0x331a8: { next=0x331ae;
if(memcmp(g_rom+pc,"\x23\xdf\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=133;break;}
case 0x331ae: { next=0x331b2;
if(memcmp(g_rom+pc,"\x32\x2b\x00\x12",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (18)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=134;break;}
case 0x331b2: { next=0x331b6;
if(memcmp(g_rom+pc,"\x3d\x81\x08\x46",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=135;break;}
case 0x331b6: { next=0x331ba;
if(memcmp(g_rom+pc,"\x2d\x86\x08\x0c",4))return 0;
uint32_t value=g_cpu.D[6] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=136;break;}
case 0x331ba: { next=0x331be;
if(memcmp(g_rom+pc,"\x32\x2b\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=137;break;}
case 0x331be: { next=0x331c2;
if(memcmp(g_rom+pc,"\x3d\x81\x08\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=138;break;}
case 0x331c2: { next=0x331ca;
if(memcmp(g_rom+pc,"\x2d\xb9\x00\xff\xc4\xa0\x08\x14",8))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=139;break;}
case 0x331ca: { next=0x331d2;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=140;break;}
case 0x331d2: { next=0x331d6;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=141;break;}
case 0x331d6: { next=0x331da;
if(memcmp(g_rom+pc,"\x11\x40\x00\x48",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=142;break;}
case 0x331da: { next=0x331de;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x16",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (22)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=143;break;}
case 0x331de: { next=0x331e2;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xff",4))return 0;
uint32_t b=0xffu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=144;break;}
case 0x331e2: { next=0x331e4;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x331e8u:next;
slot=145;break;}
case 0x331e4: { next=0x331e8;
if(memcmp(g_rom+pc,"\x30\x29\x00\x22",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (34)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=146;break;}
case 0x331e8: { next=0x331ec;
if(memcmp(g_rom+pc,"\x31\x40\x00\x22",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=147;break;}
case 0x331ec: { next=0x331f4;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\x00\x52\x00\x18",8))return 0;
uint32_t value=0x52u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=148;break;}
case 0x331f4: { next=0x331fa;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x11\x00\x2c",6))return 0;
uint32_t value=0x111u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=149;break;}
case 0x331fa: { next=0x33200;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33200u);
next=target;
slot=150;break;}
case 0x33200: { next=0x33202;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=151;break;}
case 0x33202: { next=0x33208;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=152;break;}
case 0x33208: { next=0x3320c;
if(memcmp(g_rom+pc,"\x04\x40\x00\x4b",4))return 0;
uint32_t b=0x4bu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=153;break;}
case 0x3320c: { next=0x33210;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x40",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=154;break;}
case 0x33210: { next=0x33212;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=155;break;}
case 0x33212: { next=0x33218;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33218u);
next=target;
slot=156;break;}
case 0x33218: { next=0x3321c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33228u;
slot=157;break;}
case 0x3321c: { next=0x3321e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=158;break;}
case 0x3321e: { next=0x33222;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=159;break;}
case 0x33222: { next=0x33228;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x32\x42",6))return 0;
next=0x33242u;
slot=160;break;}
case 0x33228: { next=0x3322a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=161;break;}
case 0x3322a: { next=0x3322e;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=162;break;}
case 0x3322e: { next=0x33230;
if(memcmp(g_rom+pc,"\xe5\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=163;break;}
case 0x33230: { next=0x33236;
if(memcmp(g_rom+pc,"\x06\x80\x00\x03\x32\xba",6))return 0;
uint32_t b=0x332bau & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=164;break;}
case 0x33236: { next=0x3323a;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=165;break;}
case 0x3323a: { next=0x3323e;
if(memcmp(g_rom+pc,"\x4e\xf6\x08\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0));
slot=166;break;}
case 0x33242: { next=0x33244;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=167;break;}
case 0x33244: { next=0x3324a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3324au);
next=target;
slot=168;break;}
case 0x3324a: { next=0x33250;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33250u);
next=target;
slot=169;break;}
case 0x33250: { next=0x33254;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=170;break;}
case 0x33254: { next=0x33256;
if(memcmp(g_rom+pc,"\xd0\x8b",2))return 0;
uint32_t b=g_cpu.A[3] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=171;break;}
case 0x33256: { next=0x3325a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=172;break;}
case 0x3325a: { next=0x3325e;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&8)!=0)?0x33242u:next;
slot=173;break;}
case 0x3325e: { next=0x33264;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x12",6))return 0;
uint32_t target=0x29212u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33264u);
next=target;
slot=174;break;}
case 0x33264: { next=0x33268;
if(memcmp(g_rom+pc,"\x64\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&1)==0)?0x33242u:next;
slot=175;break;}
case 0x33268: { next=0x3326a;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=176;break;}
case 0x3326a: { next=0x3326c;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=177;break;}
case 0x3326c: { next=0x33272;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=178;break;}
case 0x33272: { next=0x33274;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=179;break;}
case 0x33274: { next=0x33278;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=180;break;}
case 0x333c4: { next=0x333ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xc6",6))return 0;
uint32_t target=0x280c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x333cau);
next=target;
slot=181;break;}
case 0x333ca: { next=0x333d0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=182;break;}
case 0x333d0: { next=0x333d6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=183;break;}
case 0x333d6: { next=0x333dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x333dcu);
next=target;
slot=184;break;}
case 0x333dc: { next=0x333de;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=185;break;}
case 0x333de: { next=0x333e0;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=186;break;}
case 0x333e0: { next=0x333e2;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=187;break;}
case 0x333e2: { next=0x333e8;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x90\x00",6))return 0;
uint32_t value=0x9000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=188;break;}
case 0x333e8: { next=0x333ea;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=189;break;}
case 0x333ea: { next=0x333ee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x333fau;
slot=190;break;}
case 0x333ee: { next=0x333f0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=191;break;}
case 0x333f0: { next=0x333f4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=192;break;}
case 0x333f4: { next=0x333fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x34\x0c",6))return 0;
next=0x3340cu;
slot=193;break;}
case 0x333fa: { next=0x33400;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33400u);
next=target;
slot=194;break;}
case 0x33400: { next=0x33406;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xc6",6))return 0;
uint32_t target=0x280c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33406u);
next=target;
slot=195;break;}
case 0x33406: { next=0x3340c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=196;break;}
case 0x3340c: { next=0x33412;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x0d",6))return 0;
uint32_t b=0xdu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=197;break;}
case 0x33412: { next=0x33414;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x33418u:next;
slot=198;break;}
case 0x33418: { next=0x3341e;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x0d",6))return 0;
uint32_t b=0xdu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=199;break;}
case 0x3341e: { next=0x33420;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x33424u:next;
slot=200;break;}
case 0x33420: { next=0x33424;
if(memcmp(g_rom+pc,"\x21\x41\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=201;break;}
case 0x33424: { next=0x33426;
if(memcmp(g_rom+pc,"\x20\x03",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=202;break;}
case 0x33426: { next=0x3342c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3342cu);
next=target;
slot=203;break;}
case 0x3342c: { next=0x3342e;
if(memcmp(g_rom+pc,"\x26\x42",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffffffu;
g_cpu.A[3]=value;
slot=204;break;}
case 0x3342e: { next=0x33430;
if(memcmp(g_rom+pc,"\x2e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=205;break;}
case 0x33430: { next=0x33436;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x01\x00\xff",6))return 0;
uint32_t b=0x100ffu & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=206;break;}
case 0x33436: { next=0x33438;
if(memcmp(g_rom+pc,"\x62\x06",2))return 0;
next=((g_cpu.SR&5)==0)?0x3343eu:next;
slot=207;break;}
case 0x3343e: { next=0x33442;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=208;break;}
case 0x33442: { next=0x33446;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=209;break;}
case 0x33446: { next=0x33448;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=210;break;}
case 0x33448: { next=0x3344a;
if(memcmp(g_rom+pc,"\x6d\x04",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x3344eu:next;
slot=211;break;}
case 0x3344a: { next=0x3344e;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=212;break;}
case 0x3344e: { next=0x33452;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3345eu;
slot=213;break;}
case 0x33452: { next=0x33454;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=214;break;}
case 0x33454: { next=0x33458;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=215;break;}
case 0x33458: { next=0x3345e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x32\x42",6))return 0;
next=0x33242u;
slot=216;break;}
case 0x3345e: { next=0x33460;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=217;break;}
case 0x33460: { next=0x33462;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=218;break;}
case 0x33462: { next=0x33468;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=219;break;}
case 0x33468: { next=0x3346a;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=220;break;}
case 0x3346a: { next=0x3346e;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=221;break;}
case 0x33888: { next=0x33890;
if(memcmp(g_rom+pc,"\x33\xfc\x8c\x81\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8c81u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=222;break;}
case 0x33890: { next=0x33896;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x38\xc2",6))return 0;
uint32_t target=0x338c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33896u);
next=target;
slot=223;break;}
case 0x33896: { next=0x3389c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x64",6))return 0;
uint32_t target=0x33964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3389cu);
next=target;
slot=224;break;}
case 0x3389c: { next=0x3389e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=225;break;}
case 0x3389e: { next=0x338a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x338a4u);
next=target;
slot=226;break;}
case 0x338a4: { next=0x338aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x38\xe0",6))return 0;
uint32_t target=0x338e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x338aau);
next=target;
slot=227;break;}
case 0x338aa: { next=0x338b2;
if(memcmp(g_rom+pc,"\x33\xfc\x8c\x89\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8c89u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=228;break;}
case 0x338b2: { next=0x338b4;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=229;break;}
case 0x338b4: { next=0x338b6;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=230;break;}
case 0x338b6: { next=0x338bc;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=231;break;}
case 0x338bc: { next=0x338be;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=232;break;}
case 0x338be: { next=0x338c2;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=233;break;}
case 0x339ae: { next=0x339b4;
if(memcmp(g_rom+pc,"\x24\x7c\xff\xd0\x00\x00",6))return 0;
uint32_t value=0xffd00000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=234;break;}
case 0x339b4: { next=0x339ba;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=235;break;}
case 0x339ba: { next=0x339c4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=236;break;}
case 0x339c4: { next=0x339ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x339cau);
next=target;
slot=237;break;}
case 0x339ca: { next=0x339d0;
if(memcmp(g_rom+pc,"\xd5\xfc\x00\x30\x00\x00",6))return 0;
uint32_t value=0x300000u & 0xffffffffu;
g_cpu.A[2]+=value;
slot=238;break;}
case 0x339d0: { next=0x339d6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=239;break;}
case 0x339d6: { next=0x339e0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=240;break;}
case 0x339e0: { next=0x339e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x339e6u);
next=target;
slot=241;break;}
case 0x339e6: { next=0x339ec;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=242;break;}
case 0x339ec: { next=0x339ee;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=243;break;}
case 0x339ee: { next=0x339f4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x3a\x68",6))return 0;
uint32_t value=0x33a68u & 0xffffffffu;
g_cpu.A[1]=value;
slot=244;break;}
case 0x339f4: { next=0x339fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x339fau);
next=target;
slot=245;break;}
case 0x339fa: { next=0x33a02;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=246;break;}
case 0x33a02: { next=0x33a08;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x25\x00\x48",6))return 0;
uint32_t value=0x25u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=247;break;}
case 0x33a08: { next=0x33a0e;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=248;break;}
case 0x33a0e: { next=0x33a12;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=249;break;}
case 0x33a12: { next=0x33a16;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x08",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<8))?0:4);
g_cpu.D[0]|=(1u<<8);
slot=250;break;}
case 0x33a16: { next=0x33a1a;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=251;break;}
case 0x33a1a: { next=0x33a1e;
if(memcmp(g_rom+pc,"\x34\x2b\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (16)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=252;break;}
case 0x33a1e: { next=0x33a20;
if(memcmp(g_rom+pc,"\x48\xc2",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
g_cpu.D[2]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[2],4);
slot=253;break;}
case 0x33a20: { next=0x33a24;
if(memcmp(g_rom+pc,"\x36\x2b\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (20)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=254;break;}
case 0x33a24: { next=0x33a26;
if(memcmp(g_rom+pc,"\x48\xc3",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
g_cpu.D[3]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[3],4);
slot=255;break;}
case 0x33a26: { next=0x33a28;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=256;break;}
case 0x33a28: { next=0x33a2a;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=257;break;}
case 0x33a2a: { next=0x33a2c;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=258;break;}
case 0x33a2c: { next=0x33a2e;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=259;break;}
case 0x33a2e: { next=0x33a30;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=260;break;}
case 0x33a30: { next=0x33a32;
if(memcmp(g_rom+pc,"\x48\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[1]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[1],4);
slot=261;break;}
case 0x33a32: { next=0x33a34;
if(memcmp(g_rom+pc,"\xd4\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[2]=value;
slot=262;break;}
case 0x33a34: { next=0x33a36;
if(memcmp(g_rom+pc,"\xd6\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[3]=value;
slot=263;break;}
case 0x33a36: { next=0x33a3a;
if(memcmp(g_rom+pc,"\x31\x42\x00\x10",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=264;break;}
case 0x33a3a: { next=0x33a3e;
if(memcmp(g_rom+pc,"\x31\x43\x00\x14",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=265;break;}
case 0x33a3e: { next=0x33a40;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=266;break;}
case 0x33a40: { next=0x33a44;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=267;break;}
case 0x33a44: { next=0x33a4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33a4au);
next=target;
slot=268;break;}
case 0x33a4a: { next=0x33a4c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=269;break;}
case 0x33a4c: { next=0x33a50;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33a5cu;
slot=270;break;}
case 0x33a50: { next=0x33a52;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=271;break;}
case 0x33a52: { next=0x33a56;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=272;break;}
case 0x33a56: { next=0x33a5c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=273;break;}
case 0x33a5c: { next=0x33a5e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=274;break;}
case 0x33a5e: { next=0x33a64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33a64u);
next=target;
slot=275;break;}
case 0x33a64: { next=0x33a68;
if(memcmp(g_rom+pc,"\x60\x00\xff\x42",4))return 0;
next=(1)?0x339a8u:next;
slot=276;break;}
case 0x33fbe: { next=0x33fc0;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=277;break;}
case 0x33fc0: { next=0x33fc6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33fc6u);
next=target;
slot=278;break;}
case 0x33fc6: { next=0x33fc8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=279;break;}
case 0x33fc8: { next=0x33fce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33fceu);
next=target;
slot=280;break;}
case 0x33fce: { next=0x33fd4;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0c\x00\x12",6))return 0;
uint32_t value=0xc0012u & 0xffffffffu;
g_cpu.A[3]=value;
slot=281;break;}
case 0x33fd4: { next=0x33fda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33fdau);
next=target;
slot=282;break;}
case 0x33fda: { next=0x33fdc;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=283;break;}
case 0x33fdc: { next=0x33fe2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=284;break;}
case 0x33fe2: { next=0x33fec;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xae\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339aeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=285;break;}
case 0x33fec: { next=0x33ff2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33ff2u);
next=target;
slot=286;break;}
case 0x33ff2: { next=0x33ff4;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=287;break;}
case 0x33ff4: { next=0x33ffa;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=288;break;}
case 0x33ffa: { next=0x34004;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xae\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339aeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=289;break;}
case 0x34004: { next=0x3400a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3400au);
next=target;
slot=290;break;}
case 0x3400a: { next=0x3400c;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=291;break;}
case 0x3400c: { next=0x3400e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=292;break;}
case 0x3400e: { next=0x34012;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=293;break;}
case 0x34012: { next=0x34018;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34018u);
next=target;
slot=294;break;}
case 0x34018: { next=0x3401a;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=295;break;}
case 0x3401a: { next=0x34020;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x23\x4a",6))return 0;
uint32_t value=0x3234au & 0xffffffffu;
g_cpu.A[3]=value;
slot=296;break;}
case 0x34020: { next=0x34024;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x34030u;
slot=297;break;}
case 0x34024: { next=0x34026;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=298;break;}
case 0x34026: { next=0x3402a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=299;break;}
case 0x3402a: { next=0x34030;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=300;break;}
case 0x34030: { next=0x34032;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=301;break;}
case 0x34032: { next=0x34038;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34038u);
next=target;
slot=302;break;}
case 0x34038: { next=0x3403c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x34048u;
slot=303;break;}
case 0x3403c: { next=0x3403e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=304;break;}
case 0x3403e: { next=0x34042;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=305;break;}
case 0x34042: { next=0x34048;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x88",6))return 0;
next=0x33888u;
slot=306;break;}
case 0x34048: { next=0x3404c;
if(memcmp(g_rom+pc,"\x60\x00\xf9\x5e",4))return 0;
next=(1)?0x339a8u:next;
slot=307;break;}
case 0x340f2: { next=0x340f4;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=308;break;}
case 0x340f4: { next=0x340f8;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=309;break;}
case 0x340f8: { next=0x340fa;
if(memcmp(g_rom+pc,"\x52\x4b",2))return 0;
g_cpu.A[3]+=1;
slot=310;break;}
case 0x340fa: { next=0x34100;
if(memcmp(g_rom+pc,"\x4d\xf9\x00\xff\x00\xa6",6))return 0;
g_cpu.A[6]=0xff00a6u;
slot=311;break;}
case 0x34100: { next=0x34104;
if(memcmp(g_rom+pc,"\x30\x28\x00\x22",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=312;break;}
case 0x34104: { next=0x34108;
if(memcmp(g_rom+pc,"\x02\x40\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=313;break;}
case 0x34108: { next=0x3410a;
if(memcmp(g_rom+pc,"\xdc\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[6]+=(uint32_t)(int32_t)(int16_t)value;
slot=314;break;}
case 0x3410a: { next=0x3410c;
if(memcmp(g_rom+pc,"\x54\x4e",2))return 0;
g_cpu.A[6]+=2;
slot=315;break;}
case 0x3410c: { next=0x3410e;
if(memcmp(g_rom+pc,"\x7e\x0e",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[7],4);
slot=316;break;}
case 0x3410e: { next=0x34110;
if(memcmp(g_rom+pc,"\x30\x16",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=317;break;}
case 0x34110: { next=0x34112;
if(memcmp(g_rom+pc,"\x32\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=318;break;}
case 0x34112: { next=0x34116;
if(memcmp(g_rom+pc,"\x02\x41\x0f\x00",4))return 0;
uint32_t b=0xf00u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=319;break;}
case 0x34116: { next=0x34118;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x3411cu:next;
slot=320;break;}
case 0x34118: { next=0x3411c;
if(memcmp(g_rom+pc,"\x04\x41\x02\x00",4))return 0;
uint32_t b=0x200u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=321;break;}
case 0x3411c: { next=0x3411e;
if(memcmp(g_rom+pc,"\x34\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=322;break;}
case 0x3411e: { next=0x34122;
if(memcmp(g_rom+pc,"\x02\x42\x00\xf0",4))return 0;
uint32_t b=0xf0u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=323;break;}
case 0x34122: { next=0x34124;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x34128u:next;
slot=324;break;}
case 0x34124: { next=0x34128;
if(memcmp(g_rom+pc,"\x04\x42\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=325;break;}
case 0x34128: { next=0x3412a;
if(memcmp(g_rom+pc,"\x36\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=326;break;}
case 0x3412a: { next=0x3412e;
if(memcmp(g_rom+pc,"\x02\x43\x00\x0f",4))return 0;
uint32_t b=0xfu & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=327;break;}
case 0x3412e: { next=0x34132;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x0e",4))return 0;
uint32_t b=0xeu & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=328;break;}
case 0x34132: { next=0x34134;
if(memcmp(g_rom+pc,"\x63\x02",2))return 0;
next=((g_cpu.SR&5)!=0)?0x34136u:next;
slot=329;break;}
case 0x34136: { next=0x34138;
if(memcmp(g_rom+pc,"\x82\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=330;break;}
case 0x34138: { next=0x3413a;
if(memcmp(g_rom+pc,"\x82\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=331;break;}
case 0x3413a: { next=0x3413c;
if(memcmp(g_rom+pc,"\x3c\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + (0)),(uint16_t)(value));
g_cpu.A[6]+=2;
render_nz(value,2);
slot=332;break;}
case 0x3413c: { next=0x34140;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xd0",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x3410eu;
slot=333;break;}
case 0x34140: { next=0x34148;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\x02\x11",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xff0211u,(uint8_t)(value));
render_nz(value,1);
slot=334;break;}
case 0x34148: { next=0x3414c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=335;break;}
case 0x3414c: { next=0x3414e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=336;break;}
case 0x3414e: { next=0x34154;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x34154u);
next=target;
slot=337;break;}
case 0x34154: { next=0x34156;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=338;break;}
case 0x34156: { next=0x3415a;
if(memcmp(g_rom+pc,"\x0c\x47\x00\x07",4))return 0;
uint32_t b=0x7u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=339;break;}
case 0x3415a: { next=0x3415e;
if(memcmp(g_rom+pc,"\x63\x00\xff\x9c",4))return 0;
next=((g_cpu.SR&5)!=0)?0x340f8u:next;
slot=340;break;}
case 0x3415e: { next=0x34164;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=341;break;}
case 0x358e6: { next=0x358e8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=342;break;}
case 0x358e8: { next=0x358ec;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=343;break;}
case 0x358ec: { next=0x358f0;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=344;break;}
case 0x358f0: { next=0x358f2;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x358f4u:next;
slot=345;break;}
case 0x358f4: { next=0x358fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=346;break;}
case 0x358fa: { next=0x358fc;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=347;break;}
case 0x358fc: { next=0x35900;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=348;break;}
case 0x35900: { next=0x35902;
if(memcmp(g_rom+pc,"\x70\x34",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x34;
render_nz(g_cpu.D[0],4);
slot=349;break;}
case 0x35902: { next=0x35904;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=350;break;}
case 0x35904: { next=0x3590a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3590au);
next=target;
slot=351;break;}
case 0x3590a: { next=0x3590c;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=352;break;}
case 0x3590c: { next=0x3590e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=353;break;}
case 0x3e208: { next=0x3e20a;
if(memcmp(g_rom+pc,"\x70\x1c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1c;
render_nz(g_cpu.D[0],4);
slot=354;break;}
case 0x3e20a: { next=0x3e210;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x81\xa4",6))return 0;
next=0x281a4u;
slot=355;break;}
case 0x3e210: { next=0x3e212;
if(memcmp(g_rom+pc,"\x70\x1a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[0],4);
slot=356;break;}
case 0x3e212: { next=0x3e218;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x81\xa4",6))return 0;
next=0x281a4u;
slot=357;break;}
case 0x49d10: { next=0x49d16;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x08",6))return 0;
uint32_t value=0x60008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=358;break;}
case 0x49d16: { next=0x49d1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d1cu);
next=target;
slot=359;break;}
case 0x49d1c: { next=0x49d22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d22u);
next=target;
slot=360;break;}
case 0x49d22: { next=0x49d28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d28u);
next=target;
slot=361;break;}
case 0x49d28: { next=0x49d2a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=362;break;}
case 0x49d2a: { next=0x49d30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d30u);
next=target;
slot=363;break;}
case 0x49d30: { next=0x49d32;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=364;break;}
case 0x49d32: { next=0x49d38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d38u);
next=target;
slot=365;break;}
case 0x49d38: { next=0x49d3c;
if(memcmp(g_rom+pc,"\x61\x00\x00\xd4",4))return 0;
uint32_t target=0x49e0eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d3cu);
next=target;
slot=366;break;}
case 0x49d3c: { next=0x49d40;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x4a",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.A[0]=value;
slot=367;break;}
case 0x49d40: { next=0x49d44;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=368;break;}
case 0x49d44: { next=0x49d46;
if(memcmp(g_rom+pc,"\xe2\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=369;break;}
case 0x49d46: { next=0x49d4a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=370;break;}
case 0x49d4a: { next=0x49d50;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=371;break;}
case 0x49d50: { next=0x49d56;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=372;break;}
case 0x49d56: { next=0x49d5a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x49d66u;
slot=373;break;}
case 0x49d5a: { next=0x49d5c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=374;break;}
case 0x49d5c: { next=0x49d60;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=375;break;}
case 0x49d60: { next=0x49d66;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc7\xc4",6))return 0;
next=0x4c7c4u;
slot=376;break;}
case 0x49d66: { next=0x49d6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d6cu);
next=target;
slot=377;break;}
case 0x49d6c: { next=0x49d72;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfe\x00\x00",6))return 0;
uint32_t value=0xfffe0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=378;break;}
case 0x49d72: { next=0x49d78;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=379;break;}
case 0x49d78: { next=0x49d7c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x49d88u;
slot=380;break;}
case 0x49d7c: { next=0x49d7e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=381;break;}
case 0x49d7e: { next=0x49d82;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=382;break;}
case 0x49d82: { next=0x49d88;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc7\xc4",6))return 0;
next=0x4c7c4u;
slot=383;break;}
case 0x49d88: { next=0x49d8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x49d8eu);
next=target;
slot=384;break;}
case 0x49d8e: { next=0x49d94;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=385;break;}
case 0x4a1ea: { next=0x4a1ee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a1fau;
slot=386;break;}
case 0x4a1ee: { next=0x4a1f0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=387;break;}
case 0x4a1f0: { next=0x4a1f4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=388;break;}
case 0x4a1f4: { next=0x4a1fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=389;break;}
case 0x4a1fa: { next=0x4a200;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xeb\xde",6))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a200u);
next=target;
slot=390;break;}
case 0x4a200: { next=0x4a206;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[1]=value;
slot=391;break;}
case 0x4a206: { next=0x4a20c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xed\x10",6))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a20cu);
next=target;
slot=392;break;}
case 0x4a20c: { next=0x4a20e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=393;break;}
case 0x4a20e: { next=0x4a212;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a21eu;
slot=394;break;}
case 0x4a212: { next=0x4a214;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=395;break;}
case 0x4a214: { next=0x4a218;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=396;break;}
case 0x4a218: { next=0x4a21e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=397;break;}
case 0x4a21e: { next=0x4a224;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\xfc",6))return 0;
uint32_t target=0x28afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a224u);
next=target;
slot=398;break;}
case 0x4a224: { next=0x4a22e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xa3\xb4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4a3b4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=399;break;}
case 0x4a22e: { next=0x4a234;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a234u);
next=target;
slot=400;break;}
case 0x4a234: { next=0x4a23a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x47",6))return 0;
uint32_t value=0x47u & 0xffffffffu;
g_cpu.A[3]=value;
slot=401;break;}
case 0x4a23a: { next=0x4a240;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x10",6))return 0;
uint32_t target=0x29910u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a240u);
next=target;
slot=402;break;}
case 0x4a240: { next=0x4a246;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x5c",6))return 0;
uint32_t target=0x2975cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a246u);
next=target;
slot=403;break;}
case 0x4a246: { next=0x4a24c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a24cu);
next=target;
slot=404;break;}
case 0x4a24c: { next=0x4a252;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=405;break;}
case 0x4a252: { next=0x4a254;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=406;break;}
case 0x4a254: { next=0x4a256;
if(memcmp(g_rom+pc,"\x74\x05",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[2],4);
slot=407;break;}
case 0x4a256: { next=0x4a25a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a266u;
slot=408;break;}
case 0x4a25a: { next=0x4a25c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=409;break;}
case 0x4a25c: { next=0x4a260;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=410;break;}
case 0x4a260: { next=0x4a266;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x92",6))return 0;
next=0x29792u;
slot=411;break;}
case 0x4a266: { next=0x4a268;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=412;break;}
case 0x4a268: { next=0x4a26e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\xc0",6))return 0;
uint32_t target=0x27ec0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a26eu);
next=target;
slot=413;break;}
case 0x4a26e: { next=0x4a270;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=414;break;}
case 0x4a270: { next=0x4a272;
if(memcmp(g_rom+pc,"\x72\x04",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[1],4);
slot=415;break;}
case 0x4a272: { next=0x4a276;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a282u;
slot=416;break;}
case 0x4a276: { next=0x4a278;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=417;break;}
case 0x4a278: { next=0x4a27c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=418;break;}
case 0x4a27c: { next=0x4a282;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xa3\x82",6))return 0;
next=0x4a382u;
slot=419;break;}
case 0x4a282: { next=0x4a284;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=420;break;}
case 0x4a284: { next=0x4a286;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=421;break;}
case 0x4a286: { next=0x4a28a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a296u;
slot=422;break;}
case 0x4a28a: { next=0x4a28c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=423;break;}
case 0x4a28c: { next=0x4a290;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=424;break;}
case 0x4a290: { next=0x4a296;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xa3\x82",6))return 0;
next=0x4a382u;
slot=425;break;}
case 0x4a296: { next=0x4a298;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=426;break;}
case 0x4a298: { next=0x4a29e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\xc0",6))return 0;
uint32_t target=0x27ec0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a29eu);
next=target;
slot=427;break;}
case 0x4a29e: { next=0x4a2a0;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=428;break;}
case 0x4a2a0: { next=0x4a2a2;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=429;break;}
case 0x4a2a2: { next=0x4a2a6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a2b2u;
slot=430;break;}
case 0x4a2a6: { next=0x4a2a8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=431;break;}
case 0x4a2a8: { next=0x4a2ac;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=432;break;}
case 0x4a2ac: { next=0x4a2b2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xa3\x82",6))return 0;
next=0x4a382u;
slot=433;break;}
case 0x4a382: { next=0x4a386;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3a",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (58)),(uint16_t)(value));
render_nz(value,2);
slot=434;break;}
case 0x4a386: { next=0x4a38a;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (60)),(uint16_t)(value));
render_nz(value,2);
slot=435;break;}
case 0x4a38a: { next=0x4a390;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a390u);
next=target;
slot=436;break;}
case 0x4a390: { next=0x4a394;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (58)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=437;break;}
case 0x4a394: { next=0x4a39a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a39au);
next=target;
slot=438;break;}
case 0x4a39a: { next=0x4a39e;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (60)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=439;break;}
case 0x4a39e: { next=0x4a3a0;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=440;break;}
case 0x4a3a0: { next=0x4a3a4;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe4",4))return 0;
next=((g_cpu.SR&4)==0)?0x4a386u:next;
slot=441;break;}
case 0x4a3a4: { next=0x4a3a6;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=442;break;}
case 0x4a3a6: { next=0x4a3a8;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=443;break;}
case 0x4a3a8: { next=0x4a3ae;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=444;break;}
case 0x4a3ae: { next=0x4a3b0;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=445;break;}
case 0x4a3b0: { next=0x4a3b4;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=446;break;}
case 0x4a3b4: { next=0x4a3ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a3bau);
next=target;
slot=447;break;}
case 0x4a3ba: { next=0x4a3c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a3c0u);
next=target;
slot=448;break;}
case 0x4a3c0: { next=0x4a3c6;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x06",6))return 0;
uint32_t value=0x6u & 0xffffffffu;
g_cpu.A[2]=value;
slot=449;break;}
case 0x4a3c6: { next=0x4a3c8;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=450;break;}
case 0x4a3c8: { next=0x4a3ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a3ceu);
next=target;
slot=451;break;}
case 0x4a3ce: { next=0x4a3d0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=452;break;}
case 0x4a3d0: { next=0x4a3d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a3d6u);
next=target;
slot=453;break;}
case 0x4a3d6: { next=0x4a3d8;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=454;break;}
case 0x4a3d8: { next=0x4a3da;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=455;break;}
case 0x4a3da: { next=0x4a3de;
if(memcmp(g_rom+pc,"\x66\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)==0)?0x4a3c6u:next;
slot=456;break;}
case 0x4a3de: { next=0x4a3e2;
if(memcmp(g_rom+pc,"\x60\x00\x49\x24",4))return 0;
next=(1)?0x4ed04u:next;
slot=457;break;}
case 0x4a6ba: { next=0x4a6be;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a6cau;
slot=458;break;}
case 0x4a6be: { next=0x4a6c0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=459;break;}
case 0x4a6c0: { next=0x4a6c4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=460;break;}
case 0x4a6c4: { next=0x4a6ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=461;break;}
case 0x4a6ca: { next=0x4a6d0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x05",6))return 0;
uint32_t value=0x5u & 0xffffffffu;
g_cpu.A[1]=value;
slot=462;break;}
case 0x4a6d0: { next=0x4a6d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a6d6u);
next=target;
slot=463;break;}
case 0x4a6d6: { next=0x4a6dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xeb\xde",6))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a6dcu);
next=target;
slot=464;break;}
case 0x4a6dc: { next=0x4a6de;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=465;break;}
case 0x4a6de: { next=0x4a6e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a6e4u);
next=target;
slot=466;break;}
case 0x4a6e4: { next=0x4a6ea;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x02",6))return 0;
uint32_t value=0x50002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=467;break;}
case 0x4a6ea: { next=0x4a6ee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a6fau;
slot=468;break;}
case 0x4a6ee: { next=0x4a6f0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=469;break;}
case 0x4a6f0: { next=0x4a6f4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=470;break;}
case 0x4a6f4: { next=0x4a6fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=471;break;}
case 0x4a6fa: { next=0x4a704;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\x9d\x10\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x49d10u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=472;break;}
case 0x4a704: { next=0x4a70a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a70au);
next=target;
slot=473;break;}
case 0x4a70a: { next=0x4a710;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a710u);
next=target;
slot=474;break;}
case 0x4a710: { next=0x4a712;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=475;break;}
case 0x4a712: { next=0x4a718;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a718u);
next=target;
slot=476;break;}
case 0x4a718: { next=0x4a71e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a71eu);
next=target;
slot=477;break;}
case 0x4a71e: { next=0x4a722;
if(memcmp(g_rom+pc,"\x60\x00\x45\xde",4))return 0;
next=(1)?0x4ecfeu:next;
slot=478;break;}
case 0x4cbcc: { next=0x4cbd0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4cbdcu;
slot=479;break;}
case 0x4cbd0: { next=0x4cbd2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=480;break;}
case 0x4cbd2: { next=0x4cbd6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=481;break;}
case 0x4cbd6: { next=0x4cbdc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=482;break;}
case 0x4cbdc: { next=0x4cbde;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=483;break;}
case 0x4cbde: { next=0x4cbe4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbe4u);
next=target;
slot=484;break;}
case 0x4cbe4: { next=0x4cbe8;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=485;break;}
case 0x4cbe8: { next=0x4cbec;
if(memcmp(g_rom+pc,"\x61\x00\x21\x26",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbecu);
next=target;
slot=486;break;}
case 0x4cbec: { next=0x4cbee;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=487;break;}
case 0x4cbee: { next=0x4cbf0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=488;break;}
case 0x4cbf0: { next=0x4cbf4;
if(memcmp(g_rom+pc,"\x61\x00\x00\xa4",4))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbf4u);
next=target;
slot=489;break;}
case 0x4cbf4: { next=0x4cbf6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=490;break;}
case 0x4cbf6: { next=0x4cbfa;
if(memcmp(g_rom+pc,"\x61\x00\x00\x9e",4))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbfau);
next=target;
slot=491;break;}
case 0x4cbfa: { next=0x4cbfc;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=492;break;}
case 0x4cbfc: { next=0x4cc00;
if(memcmp(g_rom+pc,"\x61\x00\x00\x98",4))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc00u);
next=target;
slot=493;break;}
case 0x4cc00: { next=0x4cc04;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=494;break;}
case 0x4cc04: { next=0x4cc08;
if(memcmp(g_rom+pc,"\x61\x00\x21\x0a",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc08u);
next=target;
slot=495;break;}
case 0x4cc08: { next=0x4cc0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc0eu);
next=target;
slot=496;break;}
case 0x4cc0e: { next=0x4cc12;
if(memcmp(g_rom+pc,"\x38\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=497;break;}
case 0x4cc12: { next=0x4cc16;
if(memcmp(g_rom+pc,"\x08\x04\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=498;break;}
case 0x4cc16: { next=0x4cc18;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4cc1eu:next;
slot=499;break;}
case 0x4cc1e: { next=0x4cc20;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=500;break;}
case 0x4cc20: { next=0x4cc24;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4cc30u;
slot=501;break;}
case 0x4cc24: { next=0x4cc26;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=502;break;}
case 0x4cc26: { next=0x4cc2a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=503;break;}
case 0x4cc2a: { next=0x4cc30;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=504;break;}
case 0x4cc30: { next=0x4cc32;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=505;break;}
case 0x4cc32: { next=0x4cc34;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=506;break;}
case 0x4cc34: { next=0x4cc36;
if(memcmp(g_rom+pc,"\x61\x60",2))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc36u);
next=target;
slot=507;break;}
case 0x4cc36: { next=0x4cc38;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=508;break;}
case 0x4cc38: { next=0x4cc3a;
if(memcmp(g_rom+pc,"\x61\x5c",2))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc3au);
next=target;
slot=509;break;}
case 0x4cc3a: { next=0x4cc3c;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=510;break;}
case 0x4cc3c: { next=0x4cc3e;
if(memcmp(g_rom+pc,"\x61\x58",2))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc3eu);
next=target;
slot=511;break;}
case 0x4cc3e: { next=0x4cc40;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=512;break;}
case 0x4cc40: { next=0x4cc42;
if(memcmp(g_rom+pc,"\x61\x54",2))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc42u);
next=target;
slot=513;break;}
case 0x4cc42: { next=0x4cc44;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=514;break;}
case 0x4cc44: { next=0x4cc46;
if(memcmp(g_rom+pc,"\x61\x50",2))return 0;
uint32_t target=0x4cc96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc46u);
next=target;
slot=515;break;}
case 0x4cc46: { next=0x4cc4a;
if(memcmp(g_rom+pc,"\x61\x00\x20\xa6",4))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc4au);
next=target;
slot=516;break;}
case 0x4cc4a: { next=0x4cc50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc50u);
next=target;
slot=517;break;}
case 0x4cc50: { next=0x4cc56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc56u);
next=target;
slot=518;break;}
case 0x4cc56: { next=0x4cc5c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc5cu);
next=target;
slot=519;break;}
case 0x4cc5c: { next=0x4cc62;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x8b\xaa",6))return 0;
uint32_t value=0x28baau & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=520;break;}
case 0x4cc62: { next=0x4cc68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc68u);
next=target;
slot=521;break;}
case 0x4cc68: { next=0x4cc6a;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=522;break;}
case 0x4cc6a: { next=0x4cc6e;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=523;break;}
case 0x4cc6e: { next=0x4cc74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc74u);
next=target;
slot=524;break;}
case 0x4cc74: { next=0x4cc76;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=525;break;}
case 0x4cc76: { next=0x4cc7a;
if(memcmp(g_rom+pc,"\x22\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[1]=value;
slot=526;break;}
case 0x4cc7a: { next=0x4cc7c;
if(memcmp(g_rom+pc,"\x70\x22",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x22;
render_nz(g_cpu.D[0],4);
slot=527;break;}
case 0x4cc7c: { next=0x4cc82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc82u);
next=target;
slot=528;break;}
case 0x4cc82: { next=0x4cc88;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=529;break;}
case 0x4cc88: { next=0x4cc8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc8eu);
next=target;
slot=530;break;}
case 0x4cc96: { next=0x4cc9a;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x02",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=531;break;}
case 0x4cc9a: { next=0x4cc9c;
if(memcmp(g_rom+pc,"\x29\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=532;break;}
case 0x4cc9c: { next=0x4cc9e;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=533;break;}
case 0x4cc9e: { next=0x4cca2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ccaeu;
slot=534;break;}
case 0x4cca2: { next=0x4cca4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=535;break;}
case 0x4cca4: { next=0x4cca8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=536;break;}
case 0x4cca8: { next=0x4ccae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=537;break;}
case 0x4ccae: { next=0x4ccb0;
if(memcmp(g_rom+pc,"\x22\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[1]=value;
render_nz(value,4);
slot=538;break;}
case 0x4ccb0: { next=0x4ccb4;
if(memcmp(g_rom+pc,"\x4e\xf6\x18\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (0));
slot=539;break;}
case 0x4e7f4: { next=0x4e7f8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e804u;
slot=540;break;}
case 0x4e7f8: { next=0x4e7fa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=541;break;}
case 0x4e7fa: { next=0x4e7fe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=542;break;}
case 0x4e7fe: { next=0x4e804;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=543;break;}
case 0x4e804: { next=0x4e806;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=544;break;}
case 0x4e806: { next=0x4e80c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e80cu);
next=target;
slot=545;break;}
case 0x4e80c: { next=0x4e810;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=546;break;}
case 0x4e810: { next=0x4e816;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e816u);
next=target;
slot=547;break;}
case 0x4e816: { next=0x4e818;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=548;break;}
case 0x4e818: { next=0x4e81c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e828u;
slot=549;break;}
case 0x4e81c: { next=0x4e81e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=550;break;}
case 0x4e81e: { next=0x4e822;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=551;break;}
case 0x4e822: { next=0x4e828;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=552;break;}
case 0x4e828: { next=0x4e82a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=553;break;}
case 0x4e82a: { next=0x4e830;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e830u);
next=target;
slot=554;break;}
case 0x4e830: { next=0x4e83a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe8\xd4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e8d4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=555;break;}
case 0x4e83a: { next=0x4e840;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e840u);
next=target;
slot=556;break;}
case 0x4e840: { next=0x4e842;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=557;break;}
case 0x4e842: { next=0x4e846;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=558;break;}
case 0x4e846: { next=0x4e848;
if(memcmp(g_rom+pc,"\x70\x2f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2f;
render_nz(g_cpu.D[0],4);
slot=559;break;}
case 0x4e848: { next=0x4e84e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e84eu);
next=target;
slot=560;break;}
case 0x4e84e: { next=0x4e852;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=561;break;}
case 0x4e852: { next=0x4e854;
if(memcmp(g_rom+pc,"\x29\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=562;break;}
case 0x4e854: { next=0x4e856;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=563;break;}
case 0x4e856: { next=0x4e858;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=564;break;}
case 0x4e858: { next=0x4e85c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e868u;
slot=565;break;}
case 0x4e85c: { next=0x4e85e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=566;break;}
case 0x4e85e: { next=0x4e862;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=567;break;}
case 0x4e862: { next=0x4e868;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=568;break;}
case 0x4e868: { next=0x4e86a;
if(memcmp(g_rom+pc,"\x24\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[2]=value;
slot=569;break;}
case 0x4e86a: { next=0x4e86c;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=570;break;}
case 0x4e86c: { next=0x4e86e;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=571;break;}
case 0x4e86e: { next=0x4e872;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&4)==0)?0x4e852u:next;
slot=572;break;}
case 0x4e872: { next=0x4e876;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=573;break;}
case 0x4e876: { next=0x4e87a;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=574;break;}
case 0x4e87a: { next=0x4e880;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e880u);
next=target;
slot=575;break;}
case 0x4e880: { next=0x4e882;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=576;break;}
case 0x4e882: { next=0x4e888;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e888u);
next=target;
slot=577;break;}
case 0x4e888: { next=0x4e88c;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=578;break;}
case 0x4e88c: { next=0x4e890;
if(memcmp(g_rom+pc,"\x61\x00\x04\x60",4))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e890u);
next=target;
slot=579;break;}
case 0x4e890: { next=0x4e892;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=580;break;}
case 0x4e892: { next=0x4e896;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e8a2u;
slot=581;break;}
case 0x4e896: { next=0x4e898;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=582;break;}
case 0x4e898: { next=0x4e89c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=583;break;}
case 0x4e89c: { next=0x4e8a2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=584;break;}
case 0x4e8a2: { next=0x4e8a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e8a8u);
next=target;
slot=585;break;}
case 0x4e8a8: { next=0x4e8ae;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\x00",6))return 0;
uint32_t value=0x100u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=586;break;}
case 0x4e8ae: { next=0x4e8b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x1a",6))return 0;
uint32_t target=0x2961au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e8b4u);
next=target;
slot=587;break;}
case 0x4e8b4: { next=0x4e8b8;
if(memcmp(g_rom+pc,"\x61\x00\x03\xf4",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e8b8u);
next=target;
slot=588;break;}
case 0x4e8b8: { next=0x4e8bc;
if(memcmp(g_rom+pc,"\x60\x00\x04\x44",4))return 0;
next=(1)?0x4ecfeu:next;
slot=589;break;}
case 0x4e8d4: { next=0x4e8d6;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=590;break;}
case 0x4e8d6: { next=0x4e8dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e8dcu);
next=target;
slot=591;break;}
case 0x4e8dc: { next=0x4e8e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x24",6))return 0;
uint32_t target=0x28b24u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e8e2u);
next=target;
slot=592;break;}
case 0x4e8e2: { next=0x4e8e6;
if(memcmp(g_rom+pc,"\x30\x28\x00\x22",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=593;break;}
case 0x4e8e6: { next=0x4e8ea;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=594;break;}
case 0x4e8ea: { next=0x4e8ec;
if(memcmp(g_rom+pc,"\x7a\x06",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[5],4);
slot=595;break;}
case 0x4e8ec: { next=0x4e8f2;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\xe8\xbc",6))return 0;
uint32_t value=0x4e8bcu & 0xffffffffu;
g_cpu.A[3]=value;
slot=596;break;}
case 0x4e8f2: { next=0x4e8f6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x4b",4))return 0;
uint32_t value=0x4bu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=597;break;}
case 0x4e8f6: { next=0x4e8fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e8fcu);
next=target;
slot=598;break;}
case 0x4e8fc: { next=0x4e902;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e902u);
next=target;
slot=599;break;}
case 0x4e902: { next=0x4e908;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e908u);
next=target;
slot=600;break;}
case 0x4e908: { next=0x4e90e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xe9\xac",6))return 0;
uint32_t value=0x4e9acu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=601;break;}
case 0x4e90e: { next=0x4e914;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e914u);
next=target;
slot=602;break;}
case 0x4e914: { next=0x4e916;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=603;break;}
case 0x4e916: { next=0x4e918;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=604;break;}
case 0x4e918: { next=0x4e91a;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=605;break;}
case 0x4e91a: { next=0x4e91c;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=606;break;}
case 0x4e91c: { next=0x4e91e;
if(memcmp(g_rom+pc,"\x48\xc1",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.D[1]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[1],4);
slot=607;break;}
case 0x4e91e: { next=0x4e924;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e924u);
next=target;
slot=608;break;}
case 0x4e924: { next=0x4e926;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=609;break;}
case 0x4e926: { next=0x4e92a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e936u;
slot=610;break;}
case 0x4e92a: { next=0x4e92c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=611;break;}
case 0x4e92c: { next=0x4e930;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=612;break;}
case 0x4e930: { next=0x4e936;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=613;break;}
case 0x4e936: { next=0x4e93c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e93cu);
next=target;
slot=614;break;}
case 0x4e93c: { next=0x4e942;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=615;break;}
case 0x4e942: { next=0x4e944;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=616;break;}
case 0x4e944: { next=0x4e946;
if(memcmp(g_rom+pc,"\x74\x05",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[2],4);
slot=617;break;}
case 0x4e946: { next=0x4e94a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e956u;
slot=618;break;}
case 0x4e94a: { next=0x4e94c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=619;break;}
case 0x4e94c: { next=0x4e950;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=620;break;}
case 0x4e950: { next=0x4e956;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=621;break;}
case 0x4e956: { next=0x4e958;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=622;break;}
case 0x4e958: { next=0x4e95e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e95eu);
next=target;
slot=623;break;}
case 0x4e95e: { next=0x4e960;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=624;break;}
case 0x4e960: { next=0x4e964;
if(memcmp(g_rom+pc,"\x2d\x81\x08\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)),(uint32_t)(value));
render_nz(value,4);
slot=625;break;}
case 0x4e964: { next=0x4e96a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=626;break;}
case 0x4e96a: { next=0x4e96c;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=627;break;}
case 0x4e96c: { next=0x4e96e;
if(memcmp(g_rom+pc,"\x74\x0a",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[2],4);
slot=628;break;}
case 0x4e96e: { next=0x4e972;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e97eu;
slot=629;break;}
case 0x4e972: { next=0x4e974;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=630;break;}
case 0x4e974: { next=0x4e978;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=631;break;}
case 0x4e978: { next=0x4e97e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=632;break;}
case 0x4e97e: { next=0x4e980;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=633;break;}
case 0x4e980: { next=0x4e986;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e986u);
next=target;
slot=634;break;}
case 0x4e986: { next=0x4e988;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=635;break;}
case 0x4e988: { next=0x4e98c;
if(memcmp(g_rom+pc,"\x2d\x81\x08\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)),(uint32_t)(value));
render_nz(value,4);
slot=636;break;}
case 0x4e98c: { next=0x4e992;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=637;break;}
case 0x4e992: { next=0x4e994;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=638;break;}
case 0x4e994: { next=0x4e996;
if(memcmp(g_rom+pc,"\x74\x28",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[2],4);
slot=639;break;}
case 0x4e996: { next=0x4e99a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e9a6u;
slot=640;break;}
case 0x4e99a: { next=0x4e99c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=641;break;}
case 0x4e99c: { next=0x4e9a0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=642;break;}
case 0x4e9a0: { next=0x4e9a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=643;break;}
case 0x4ebde: { next=0x4ebe4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x05\x00",6))return 0;
uint32_t value=0x500u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=644;break;}
case 0x4ebe4: { next=0x4ebea;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\xf5\x00",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=645;break;}
case 0x4ebea: { next=0x4ebf0;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\x9f\xc0",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff9fc0u,(uint16_t)(value));
render_nz(value,2);
slot=646;break;}
case 0x4ebf0: { next=0x4ebf2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=647;break;}
case 0x4ebf2: { next=0x4ebf8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\xb0",6))return 0;
uint32_t target=0x10bb0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ebf8u);
next=target;
slot=648;break;}
case 0x4ebf8: { next=0x4ebfc;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x48",4))return 0;
uint32_t value=0x48u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=649;break;}
case 0x4ebfc: { next=0x4ec02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ec02u);
next=target;
slot=650;break;}
case 0x4ec02: { next=0x4ec04;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=651;break;}
case 0x4ec04: { next=0x4ec06;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=652;break;}
case 0x4ec06: { next=0x4ec0a;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=653;break;}
case 0x4ec0a: { next=0x4ec10;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x0e\x00\x3e",6))return 0;
uint32_t b=0xeu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=654;break;}
case 0x4ec10: { next=0x4ec12;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x4ec18u:next;
slot=655;break;}
case 0x4ec18: { next=0x4ec1a;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=656;break;}
case 0x4ec1a: { next=0x4ec1c;
if(memcmp(g_rom+pc,"\x72\x01",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[1],4);
slot=657;break;}
case 0x4ec1c: { next=0x4ec1e;
if(memcmp(g_rom+pc,"\x61\x42",2))return 0;
uint32_t target=0x4ec60u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ec1eu);
next=target;
slot=658;break;}
case 0x4ec1e: { next=0x4ec24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ec24u);
next=target;
slot=659;break;}
case 0x4ec24: { next=0x4ec26;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=660;break;}
case 0x4ec26: { next=0x4ec2c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ec2cu);
next=target;
slot=661;break;}
case 0x4ec2c: { next=0x4ec2e;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=662;break;}
case 0x4ec2e: { next=0x4ec34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ec34u);
next=target;
slot=663;break;}
case 0x4ec34: { next=0x4ec36;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=664;break;}
case 0x4ec36: { next=0x4ec38;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=665;break;}
case 0x4ec38: { next=0x4ec3e;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=666;break;}
case 0x4ec3e: { next=0x4ec40;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=667;break;}
case 0x4ec40: { next=0x4ec44;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=668;break;}
case 0x4ed04: { next=0x4ed0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=669;break;}
case 0x4ed10: { next=0x4ed16;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x47\x7e",6))return 0;
next=0x1477eu;
slot=670;break;}
case 0x66830: { next=0x66836;
if(memcmp(g_rom+pc,"\x57\x79\x00\xff\x9f\x6c",6))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=m68k_read16(0xff9f6cu);
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16(0xff9f6cu,(uint16_t)(value));
slot=671;break;}
case 0x66836: { next=0x6683c;
if(memcmp(g_rom+pc,"\x59\x79\x00\xff\x9f\x6e",6))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=m68k_read16(0xff9f6eu);
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16(0xff9f6eu,(uint16_t)(value));
slot=672;break;}
case 0x6683c: { next=0x66844;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x19",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa019u,(uint8_t)(value));
render_nz(value,1);
slot=673;break;}
case 0x66844: { next=0x66846;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=674;break;}
case 0x66846: { next=0x6684c;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=675;break;}
case 0x6684c: { next=0x66852;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x01\x00\x0e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (14)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=676;break;}
case 0x66852: { next=0x66854;
if(memcmp(g_rom+pc,"\x67\x24",2))return 0;
next=((g_cpu.SR&4)!=0)?0x66878u:next;
slot=677;break;}
case 0x66854: { next=0x6685a;
if(memcmp(g_rom+pc,"\x0c\x29\x00\x01\x00\x0d",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[1] + (13)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=678;break;}
case 0x6685a: { next=0x6685c;
if(memcmp(g_rom+pc,"\x66\x1c",2))return 0;
next=((g_cpu.SR&4)==0)?0x66878u:next;
slot=679;break;}
case 0x66878: { next=0x6687e;
if(memcmp(g_rom+pc,"\x45\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[2]=0xff97a8u;
slot=680;break;}
case 0x6687e: { next=0x66882;
if(memcmp(g_rom+pc,"\xd4\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=681;break;}
case 0x66882: { next=0x66888;
if(memcmp(g_rom+pc,"\x0c\x6a\x00\x01\x00\x0e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (14)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=682;break;}
case 0x66888: { next=0x6688a;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x66892u:next;
slot=683;break;}
case 0x6688a: { next=0x66890;
if(memcmp(g_rom+pc,"\x0c\x2a\x00\x01\x00\x0d",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[2] + (13)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=684;break;}
case 0x66890: { next=0x66892;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x66894u:next;
slot=685;break;}
case 0x66892: { next=0x66894;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=686;break;}
case 0x668fa: { next=0x66900;
if(memcmp(g_rom+pc,"\x45\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[2]=0xff97a8u;
slot=687;break;}
case 0x66900: { next=0x66904;
if(memcmp(g_rom+pc,"\xd4\xfc\x00\x40",4))return 0;
uint32_t value=0x40u & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=688;break;}
case 0x66904: { next=0x66908;
if(memcmp(g_rom+pc,"\x38\x3c\x00\x07",4))return 0;
uint32_t value=0x7u & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=689;break;}
case 0x66908: { next=0x6690e;
if(memcmp(g_rom+pc,"\x0c\x6a\x00\x01\x00\x06",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[2] + (6)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=690;break;}
case 0x6690e: { next=0x66910;
if(memcmp(g_rom+pc,"\x66\x40",2))return 0;
next=((g_cpu.SR&4)==0)?0x66950u:next;
slot=691;break;}
case 0x66950: { next=0x66954;
if(memcmp(g_rom+pc,"\xd4\xfc\x00\x14",4))return 0;
uint32_t value=0x14u & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=692;break;}
case 0x66954: { next=0x66958;
if(memcmp(g_rom+pc,"\x51\xcc\xff\xb2",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[4]-1);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x66908u;
slot=693;break;}
case 0x66958: { next=0x6695a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=694;break;}
case 0x6695a: { next=0x66960;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=695;break;}
case 0x66960: { next=0x66966;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x01\x00\x0e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (14)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=696;break;}
case 0x66966: { next=0x66968;
if(memcmp(g_rom+pc,"\x67\x14",2))return 0;
next=((g_cpu.SR&4)!=0)?0x6697cu:next;
slot=697;break;}
case 0x66968: { next=0x6696e;
if(memcmp(g_rom+pc,"\x45\xf9\x00\xff\xd6\x1a",6))return 0;
g_cpu.A[2]=0xffd61au;
slot=698;break;}
case 0x6696e: { next=0x66974;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\x01\xfa",6))return 0;
uint32_t value=m68k_read32(0xff01fau);
g_cpu.D[0]=value;
render_nz(value,4);
slot=699;break;}
case 0x66974: { next=0x6697a;
if(memcmp(g_rom+pc,"\x26\x39\x00\xff\x01\xfe",6))return 0;
uint32_t value=m68k_read32(0xff01feu);
g_cpu.D[3]=value;
render_nz(value,4);
slot=700;break;}
case 0x6697a: { next=0x6697c;
if(memcmp(g_rom+pc,"\x61\x28",2))return 0;
uint32_t target=0x669a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6697cu);
next=target;
slot=701;break;}
case 0x6697c: { next=0x66982;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=702;break;}
case 0x66982: { next=0x66986;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=703;break;}
case 0x66986: { next=0x6698c;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x01\x00\x0e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (14)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=704;break;}
case 0x6698c: { next=0x6698e;
if(memcmp(g_rom+pc,"\x67\x5c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x669eau:next;
slot=705;break;}
case 0x6698e: { next=0x66994;
if(memcmp(g_rom+pc,"\x45\xf9\x00\xff\xd6\x1e",6))return 0;
g_cpu.A[2]=0xffd61eu;
slot=706;break;}
case 0x66994: { next=0x6699a;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\x02\x02",6))return 0;
uint32_t value=m68k_read32(0xff0202u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=707;break;}
case 0x6699a: { next=0x669a0;
if(memcmp(g_rom+pc,"\x26\x39\x00\xff\x02\x06",6))return 0;
uint32_t value=m68k_read32(0xff0206u);
g_cpu.D[3]=value;
render_nz(value,4);
slot=708;break;}
case 0x669a0: { next=0x669a2;
if(memcmp(g_rom+pc,"\x61\x02",2))return 0;
uint32_t target=0x669a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x669a2u);
next=target;
slot=709;break;}
case 0x669a2: { next=0x669a4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=710;break;}
case 0x669a4: { next=0x669a8;
if(memcmp(g_rom+pc,"\x08\x00\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=711;break;}
case 0x669a8: { next=0x669aa;
if(memcmp(g_rom+pc,"\x67\x16",2))return 0;
next=((g_cpu.SR&4)!=0)?0x669c0u:next;
slot=712;break;}
case 0x669c0: { next=0x669c4;
if(memcmp(g_rom+pc,"\x08\x00\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=713;break;}
case 0x669c4: { next=0x669c6;
if(memcmp(g_rom+pc,"\x67\x14",2))return 0;
next=((g_cpu.SR&4)!=0)?0x669dau:next;
slot=714;break;}
case 0x669da: { next=0x669de;
if(memcmp(g_rom+pc,"\x08\x03\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[3] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=715;break;}
case 0x669de: { next=0x669e0;
if(memcmp(g_rom+pc,"\x67\x0a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x669eau:next;
slot=716;break;}
case 0x669ea: { next=0x669ec;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=717;break;}
case 0x67718: { next=0x6771e;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x22",6))return 0;
uint32_t value=m68k_read16(0xffd622u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=718;break;}
case 0x6771e: { next=0x67722;
if(memcmp(g_rom+pc,"\x0c\x40\xff\xce",4))return 0;
uint32_t b=0xffceu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=719;break;}
case 0x67722: { next=0x67724;
if(memcmp(g_rom+pc,"\x6f\x14",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x67738u:next;
slot=720;break;}
case 0x67724: { next=0x67728;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x46",4))return 0;
uint32_t b=0x46u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=721;break;}
case 0x67728: { next=0x6772a;
if(memcmp(g_rom+pc,"\x6c\x02",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x6772cu:next;
slot=722;break;}
case 0x6772a: { next=0x6772c;
if(memcmp(g_rom+pc,"\x60\x16",2))return 0;
next=(1)?0x67742u:next;
slot=723;break;}
case 0x67742: { next=0x67748;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xd6\x22",6))return 0;
uint32_t value=m68k_read32(0xffd622u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=724;break;}
case 0x67748: { next=0x6774e;
if(memcmp(g_rom+pc,"\xd0\xb9\x00\xff\xd6\x26",6))return 0;
uint32_t b=m68k_read32(0xffd626u);
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=725;break;}
case 0x6774e: { next=0x67754;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\xd6\x22",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xffd622u,(uint32_t)(value));
render_nz(value,4);
slot=726;break;}
case 0x67754: { next=0x6775c;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x05\x00\xff\xd6\x22",8))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=m68k_read16(0xffd622u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=727;break;}
case 0x6775c: { next=0x6775e;
if(memcmp(g_rom+pc,"\x6d\x08",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x67766u:next;
slot=728;break;}
case 0x67766: { next=0x67768;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=729;break;}
case 0x677a0: { next=0x677a4;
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
slot=730;break;}
case 0x677a4: { next=0x677aa;
if(memcmp(g_rom+pc,"\x2c\x7c\x00\xc0\x00\x04",6))return 0;
uint32_t value=0xc00004u & 0xffffffffu;
g_cpu.A[6]=value;
slot=731;break;}
case 0x677aa: { next=0x677ac;
if(memcmp(g_rom+pc,"\x30\x16",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=732;break;}
case 0x677ac: { next=0x677b0;
if(memcmp(g_rom+pc,"\x02\x00\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=733;break;}
case 0x677b0: { next=0x677b2;
if(memcmp(g_rom+pc,"\x66\xf8",2))return 0;
next=((g_cpu.SR&4)==0)?0x677aau:next;
slot=734;break;}
case 0x677b2: { next=0x677ba;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\xd6\x46",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffd646u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=735;break;}
case 0x677ba: { next=0x677bc;
if(memcmp(g_rom+pc,"\x66\x10",2))return 0;
next=((g_cpu.SR&4)==0)?0x677ccu:next;
slot=736;break;}
case 0x677cc: { next=0x677d0;
if(memcmp(g_rom+pc,"\x61\x00\xff\x4a",4))return 0;
uint32_t target=0x67718u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677d0u);
next=target;
slot=737;break;}
case 0x677d0: { next=0x677d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x75\xd6",6))return 0;
uint32_t target=0x3d75d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677d6u);
next=target;
slot=738;break;}
case 0x677d6: { next=0x677dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xfd\x38",6))return 0;
uint32_t target=0xfd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677dcu);
next=target;
slot=739;break;}
case 0x677dc: { next=0x677e0;
if(memcmp(g_rom+pc,"\x61\x00\xf0\x52",4))return 0;
uint32_t target=0x66830u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677e0u);
next=target;
slot=740;break;}
case 0x677e0: { next=0x677e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xfd\xb8",6))return 0;
uint32_t target=0xfdb8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677e6u);
next=target;
slot=741;break;}
case 0x677e6: { next=0x677ec;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xa0\x18",6))return 0;
uint32_t value=m68k_read8(0xffa018u);
render_nz(value,1);
slot=742;break;}
case 0x677ec: { next=0x677ee;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x677f4u:next;
slot=743;break;}
case 0x677ee: { next=0x677f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xfe\xd0",6))return 0;
uint32_t target=0xfed0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677f4u);
next=target;
slot=744;break;}
case 0x677f4: { next=0x677fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x76\x14",6))return 0;
uint32_t target=0x3d7614u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677fau);
next=target;
slot=745;break;}
case 0x677fa: { next=0x67800;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x76\x32",6))return 0;
uint32_t target=0x3d7632u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67800u);
next=target;
slot=746;break;}
case 0x67800: { next=0x67806;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe6\xf8",6))return 0;
uint32_t target=0xe6f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67806u);
next=target;
slot=747;break;}
case 0x67806: { next=0x6780c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x3d\x76\x46",6))return 0;
uint32_t target=0x3d7646u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6780cu);
next=target;
slot=748;break;}
case 0x6780c: { next=0x67810;
if(memcmp(g_rom+pc,"\x61\x00\xf1\x4c",4))return 0;
uint32_t target=0x6695au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67810u);
next=target;
slot=749;break;}
case 0x67810: { next=0x67814;
if(memcmp(g_rom+pc,"\x61\x00\xf0\x34",4))return 0;
uint32_t target=0x66846u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67814u);
next=target;
slot=750;break;}
case 0x67814: { next=0x67818;
if(memcmp(g_rom+pc,"\x61\x00\xf0\xe4",4))return 0;
uint32_t target=0x668fau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67818u);
next=target;
slot=751;break;}
case 0x67818: { next=0x6781e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x1e\x0e",6))return 0;
uint32_t target=0x11e0eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6781eu);
next=target;
slot=752;break;}
case 0x6781e: { next=0x67824;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe4\x0a",6))return 0;
uint32_t target=0xe40au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67824u);
next=target;
slot=753;break;}
case 0x67824: { next=0x6782a;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\x9f\x70",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff9f70u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff9f70u,(uint16_t)(value));
slot=754;break;}
case 0x6782a: { next=0x67830;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\xa0\x46",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffa046u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xffa046u,(uint16_t)(value));
slot=755;break;}
case 0x67830: { next=0x67836;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\x00\x14",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0014u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff0014u,(uint16_t)(value));
slot=756;break;}
case 0x67836: { next=0x6783a;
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
slot=757;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions72_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions72_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions72_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
