/* AUTO-GENERATED static C. See generate_actions93.py and ACTION93_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions93_instructions;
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

static const unsigned pcs[]={0x183c6,0x183cc,0x183d0,0x183dc,0x183e0,0x183e2,0x183e6,0x183ec,0x183f2,0x183f6,0x183f8,0x183fc,0x18402,0x18408,0x1840e,0x1ab10,0x1ab14,0x1ab16,0x1ab1a,0x1ab20,0x1ab26,0x1ab2a,0x1ab2c,0x1ab30,0x1ab36,0x1ab38,0x1ab3c,0x1ab3e,0x1ab42,0x1ab48,0x1ab4c,0x1ab50,0x1ab54,0x1b83a,0x1b83c,0x1b840,0x1b842,0x1b846,0x1b84c,0x1b850,0x1b852,0x1b856,0x1b858,0x1b85c,0x1b862,0x1e5ee,0x1e5f0,0x25208,0x2520a,0x267ec,0x267f2,0x267f8,0x267fe,0x26800,0x26802,0x2680c,0x26812,0x26818,0x2681e,0x26822,0x26826,0x2694a,0x26950,0x26952,0x2695c,0x26962,0x26968,0x2696e,0x26974,0x26978,0x2697c,0x26980,0x26986,0x26988,0x26992,0x26998,0x2699e,0x269a4,0x269aa,0x269ae,0x269b2,0x269e8,0x269ee,0x269f0,0x269f2,0x269fc,0x26a02,0x26a08,0x26a0e,0x26a14,0x26a1a,0x26a1e,0x26a20,0x26a22,0x30b1e,0x30b22,0x30b26,0x30b28,0x30b2c,0x30b2e,0x30b32,0x30b38,0x30b3a,0x30b40,0x30b44,0x30b46,0x30b4a,0x30b4c,0x30b50,0x30b56,0x30b60,0x30b64,0x30b66,0x30b6c,0x30b72,0x30b74,0x30b7a,0x30b80,0x30b82,0x30b88,0x30b8a,0x30b8c,0x30b92,0x30b94,0x30b98,0x30b9c,0x30b9e,0x30ba2,0x30ba4,0x30ba8,0x30bae,0x30bb0,0x30bb6,0x30bba,0x30bbc,0x30bc0,0x30bc2,0x30bc6,0x30bcc,0x30bd6,0x30bda,0x30be0,0x30be2,0x30be8,0x30bea,0x30bee,0x30bf0,0x30bf4,0x30bfa,0x30bfc,0x30bfe,0x30c04,0x30c06,0x30c0a,0x30c10,0x30c16,0x30c1c,0x30c1e,0x30c22,0x30c24,0x30c28,0x30c2e,0x30c34,0x30c3a,0x30c3c,0x30c42,0x30e54,0x30e58,0x30e5a,0x30e5e,0x30e60,0x30e64,0x30e6a,0x30e6c,0x30e72,0x30e76,0x30e78,0x30e7c,0x30e7e,0x30e82,0x30e88,0x30e92,0x30e96,0x30e98,0x30e9e,0x30ea0,0x30ea4,0x30ea6,0x30eaa,0x30eb0,0x30eb2,0x30eb4,0x30eba,0x30ebc,0x30fe4,0x30fe8,0x30fee,0x30ff4,0x30ff6,0x30ffa,0x30ffc,0x31000,0x31006,0x31008,0x3100e,0x31012,0x31016,0x31018,0x3101c,0x3101e,0x31022,0x31026,0x3102c,0x3102e,0x31032,0x31034,0x31038,0x3103e,0x31040,0x31044,0x31046,0x3104c,0x3104e,0x31054,0x3105a,0x31060,0x31062,0x31068,0x3106e,0x31074,0x3107a,0x31080,0x31082,0x31086,0x31120,0x3112a,0x3112e,0x31130,0x31136,0x31140,0x31144,0x3114a,0x3114c,0x31150,0x31152,0x31156,0x3115c,0x3115e,0x31160,0x31166,0x31168,0x311a2,0x311a8,0x311ae,0x311b4,0x311ba,0x311c6,0x311c8,0x311cc,0x311ce,0x311d0,0x311d6,0x311d8,0x311dc,0x311e2,0x311e6,0x311ea,0x311ec,0x311ee,0x311f2,0x312a2,0x312a6,0x312a8,0x312ac,0x312ae,0x312b2,0x312b8,0x312ba,0x312c0,0x312c4,0x3144c,0x31450,0x31452,0x31456,0x31458,0x3145c,0x31462,0x31464,0x3146a,0x3146c,0x31472,0x31474,0x3147a,0x31480,0x31486,0x3148c,0x31490,0x31496,0x3149a,0x3149e,0x314a0,0x314a6,0x314ac,0x314b0,0x314b4,0x314b6,0x314ba,0x314bc,0x314c2,0x314c4,0x314c6,0x314cc,0x314d0,0x314d4,0x314d8,0x314da,0x314de,0x314e4,0x314ea,0x314f0,0x314f6,0x314f8,0x314fe,0x31504,0x3150a,0x31514,0x31518,0x3151a,0x31520,0x31526,0x3152c,0x31530,0x31532,0x31536,0x3153c,0x31540,0x31544,0x31548,0x3154e,0x31552,0x31554,0x3155a,0x3155e,0x31686,0x31688,0x3168c,0x31692,0x31696,0x3169c,0x316a2,0x316a4,0x316aa,0x316b0,0x316b6,0x316bc,0x316c2,0x316c8,0x316ce,0x316d4,0x316da,0x316dc,0x316e0,0x316e2,0x316e6,0x316ec,0x33028,0x3302a,0x33030,0x33034,0x33036,0x3303a,0x33040,0x5595a,0x5595c,0x55962,0x55968,0x5596c,0x5596e,0x55974,0x55978,0x5597c,0x55980,0x55984};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions93_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x183c6:return 2;case 0x183d0:return 2;case 0x18402:return 2;case 0x18408:return 2;case 0x1ab30:return 2;case 0x1b83a:return 2;case 0x1b850:return 2;case 0x2520a:return 2;case 0x267ec:return 2;case 0x267f8:return 2;case 0x2680c:return 2;case 0x26818:return 2;case 0x2695c:return 2;case 0x26962:return 2;case 0x2696e:return 2;case 0x26992:return 2;case 0x26998:return 2;case 0x269a4:return 2;case 0x269e8:return 2;case 0x269fc:return 2;case 0x26a08:return 2;case 0x26a20:return 2;case 0x26a22:return 3;case 0x30b22:return 2;case 0x30b3a:return 2;case 0x30b40:return 2;case 0x30b60:return 2;case 0x30b66:return 2;case 0x30b6c:return 2;case 0x30b74:return 2;case 0x30b7a:return 2;case 0x30b82:return 2;case 0x30b98:return 2;case 0x30bb0:return 2;case 0x30bb6:return 2;case 0x30bd6:return 2;case 0x30bda:return 2;case 0x30be2:return 2;case 0x30c34:return 2;case 0x30c3c:return 2;case 0x30e54:return 2;case 0x30e6c:return 2;case 0x30e72:return 2;case 0x30e92:return 2;case 0x30e98:return 2;case 0x30fe4:return 2;case 0x30fee:return 2;case 0x31008:return 2;case 0x3100e:return 2;case 0x31022:return 2;case 0x31026:return 2;case 0x31046:return 2;case 0x3104e:return 2;case 0x3105a:return 2;case 0x31068:return 2;case 0x3106e:return 2;case 0x31074:return 2;case 0x3107a:return 2;case 0x3112a:return 2;case 0x31130:return 2;case 0x31144:return 2;case 0x311a2:return 2;case 0x311ae:return 2;case 0x311f2:return 3;case 0x312a2:return 2;case 0x312ba:return 2;case 0x312c0:return 2;case 0x3144c:return 2;case 0x31464:return 2;case 0x3146c:return 2;case 0x31474:return 2;case 0x31480:return 2;case 0x3149a:return 2;case 0x314a0:return 2;case 0x314a6:return 2;case 0x314ac:return 2;case 0x314c6:return 2;case 0x314de:return 2;case 0x314ea:return 2;case 0x314f0:return 2;case 0x314f8:return 2;case 0x314fe:return 2;case 0x31504:return 2;case 0x31514:return 2;case 0x3151a:return 2;case 0x31520:return 2;case 0x31526:return 2;case 0x31554:return 2;case 0x3155e:return 3;case 0x3168c:return 2;case 0x31696:return 2;case 0x3169c:return 2;case 0x316a4:return 2;case 0x316aa:return 2;case 0x316b6:return 2;case 0x316c2:return 2;case 0x5595c:return 2;case 0x55962:return 2;case 0x55968:return 2;default:return 0;}}
int umk3_native_actions93_step(unsigned pc){if(pc<0x183c6||pc>0x55984)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x183c6: { next=0x183cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x2a",6))return 0;
uint32_t target=0x1632au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x183ccu);
next=target;
slot=0;break;}
case 0x183cc: { next=0x183d0;
if(memcmp(g_rom+pc,"\x64\x00\x03\x66",4))return 0;
next=((g_cpu.SR&1)==0)?0x18734u:next;
slot=1;break;}
case 0x183d0: { next=0x183d4;
if(memcmp(g_rom+pc,"\x4e\xba\x04\x3c",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x183d4u);
next=target;
slot=2;break;}
case 0x183dc: { next=0x183e0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x183ecu;
slot=3;break;}
case 0x183e0: { next=0x183e2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=4;break;}
case 0x183e2: { next=0x183e6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=5;break;}
case 0x183e6: { next=0x183ec;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x60\x22",6))return 0;
next=0x16022u;
slot=6;break;}
case 0x183ec: { next=0x183f2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.A[2]=value;
slot=7;break;}
case 0x183f2: { next=0x183f6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18402u;
slot=8;break;}
case 0x183f6: { next=0x183f8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=9;break;}
case 0x183f8: { next=0x183fc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=10;break;}
case 0x183fc: { next=0x18402;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5d\xe8",6))return 0;
next=0x15de8u;
slot=11;break;}
case 0x18402: { next=0x18408;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x60\x5a",6))return 0;
uint32_t target=0x1605au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18408u);
next=target;
slot=12;break;}
case 0x18408: { next=0x1840e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x60\x50",6))return 0;
uint32_t target=0x16050u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1840eu);
next=target;
slot=13;break;}
case 0x1840e: { next=0x18414;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=14;break;}
case 0x1ab10: { next=0x1ab14;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1ab20u;
slot=15;break;}
case 0x1ab14: { next=0x1ab16;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=16;break;}
case 0x1ab16: { next=0x1ab1a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=17;break;}
case 0x1ab1a: { next=0x1ab20;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xee",6))return 0;
next=0x1e5eeu;
slot=18;break;}
case 0x1ab20: { next=0x1ab26;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x0b",6))return 0;
uint32_t value=0x60bu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=19;break;}
case 0x1ab26: { next=0x1ab2a;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=20;break;}
case 0x1ab2a: { next=0x1ab2c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=21;break;}
case 0x1ab2c: { next=0x1ab2e;
if(memcmp(g_rom+pc,"\x64\x02",2))return 0;
next=((g_cpu.SR&1)==0)?0x1ab30u:next;
slot=22;break;}
case 0x1ab30: { next=0x1ab36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ab36u);
next=target;
slot=23;break;}
case 0x1ab36: { next=0x1ab38;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=24;break;}
case 0x1ab38: { next=0x1ab3c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1ab48u;
slot=25;break;}
case 0x1ab3c: { next=0x1ab3e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=26;break;}
case 0x1ab3e: { next=0x1ab42;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=27;break;}
case 0x1ab42: { next=0x1ab48;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x67\x00",6))return 0;
next=0x56700u;
slot=28;break;}
case 0x1ab48: { next=0x1ab4c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x44",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (68)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=29;break;}
case 0x1ab4c: { next=0x1ab50;
if(memcmp(g_rom+pc,"\x06\x40\x00\x26",4))return 0;
uint32_t b=0x26u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=30;break;}
case 0x1ab50: { next=0x1ab54;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x44",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (68)),(uint16_t)(value));
render_nz(value,2);
slot=31;break;}
case 0x1ab54: { next=0x1ab56;
if(memcmp(g_rom+pc,"\x60\x5e",2))return 0;
next=(1)?0x1abb4u:next;
slot=32;break;}
case 0x1b83a: { next=0x1b83c;
if(memcmp(g_rom+pc,"\x61\x74",2))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b83cu);
next=target;
slot=33;break;}
case 0x1b83c: { next=0x1b840;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b84cu;
slot=34;break;}
case 0x1b840: { next=0x1b842;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=35;break;}
case 0x1b842: { next=0x1b846;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=36;break;}
case 0x1b846: { next=0x1b84c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe9\xdc",6))return 0;
next=0x1e9dcu;
slot=37;break;}
case 0x1b84c: { next=0x1b850;
if(memcmp(g_rom+pc,"\x60\x00\xfe\x54",4))return 0;
next=(1)?0x1b6a2u:next;
slot=38;break;}
case 0x1b850: { next=0x1b852;
if(memcmp(g_rom+pc,"\x61\x5e",2))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b852u);
next=target;
slot=39;break;}
case 0x1b852: { next=0x1b856;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b862u;
slot=40;break;}
case 0x1b856: { next=0x1b858;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=41;break;}
case 0x1b858: { next=0x1b85c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=42;break;}
case 0x1b85c: { next=0x1b862;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xea\x66",6))return 0;
next=0x1ea66u;
slot=43;break;}
case 0x1b862: { next=0x1b866;
if(memcmp(g_rom+pc,"\x60\x00\xfe\x3e",4))return 0;
next=(1)?0x1b6a2u:next;
slot=44;break;}
case 0x1e5ee: { next=0x1e5f0;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=45;break;}
case 0x1e5f0: { next=0x1e5f2;
if(memcmp(g_rom+pc,"\x60\x46",2))return 0;
next=(1)?0x1e638u:next;
slot=46;break;}
case 0x25208: { next=0x2520a;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=47;break;}
case 0x2520a: { next=0x25210;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25210u);
next=target;
slot=48;break;}
case 0x267ec: { next=0x267f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x267f2u);
next=target;
slot=49;break;}
case 0x267f2: { next=0x267f8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[3]=value;
slot=50;break;}
case 0x267f8: { next=0x267fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x267feu);
next=target;
slot=51;break;}
case 0x267fe: { next=0x26800;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=52;break;}
case 0x26800: { next=0x26802;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=53;break;}
case 0x26802: { next=0x2680c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=54;break;}
case 0x2680c: { next=0x26812;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26812u);
next=target;
slot=55;break;}
case 0x26812: { next=0x26818;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=56;break;}
case 0x26818: { next=0x2681e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2681eu);
next=target;
slot=57;break;}
case 0x2681e: { next=0x26822;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=58;break;}
case 0x26822: { next=0x26826;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=59;break;}
case 0x26826: { next=0x2682a;
if(memcmp(g_rom+pc,"\x60\x00\x02\x86",4))return 0;
next=(1)?0x26aaeu:next;
slot=60;break;}
case 0x2694a: { next=0x26950;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=61;break;}
case 0x26950: { next=0x26952;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=62;break;}
case 0x26952: { next=0x2695c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\x9a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25e9au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=63;break;}
case 0x2695c: { next=0x26962;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26962u);
next=target;
slot=64;break;}
case 0x26962: { next=0x26968;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x92",6))return 0;
uint32_t target=0x28092u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26968u);
next=target;
slot=65;break;}
case 0x26968: { next=0x2696e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=66;break;}
case 0x2696e: { next=0x26974;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26974u);
next=target;
slot=67;break;}
case 0x26974: { next=0x26978;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=68;break;}
case 0x26978: { next=0x2697c;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=69;break;}
case 0x2697c: { next=0x26980;
if(memcmp(g_rom+pc,"\x60\x00\x01\x30",4))return 0;
next=(1)?0x26aaeu:next;
slot=70;break;}
case 0x26980: { next=0x26986;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x02\x60\xa8",6))return 0;
uint32_t value=0x260a8u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=71;break;}
case 0x26986: { next=0x26988;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=72;break;}
case 0x26988: { next=0x26992;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\x9a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25e9au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=73;break;}
case 0x26992: { next=0x26998;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26998u);
next=target;
slot=74;break;}
case 0x26998: { next=0x2699e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2699eu);
next=target;
slot=75;break;}
case 0x2699e: { next=0x269a4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=76;break;}
case 0x269a4: { next=0x269aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x269aau);
next=target;
slot=77;break;}
case 0x269aa: { next=0x269ae;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=78;break;}
case 0x269ae: { next=0x269b2;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=79;break;}
case 0x269b2: { next=0x269b6;
if(memcmp(g_rom+pc,"\x60\x00\x00\xfa",4))return 0;
next=(1)?0x26aaeu:next;
slot=80;break;}
case 0x269e8: { next=0x269ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x92",6))return 0;
uint32_t target=0x28092u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x269eeu);
next=target;
slot=81;break;}
case 0x269ee: { next=0x269f0;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=82;break;}
case 0x269f0: { next=0x269f2;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=83;break;}
case 0x269f2: { next=0x269fc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x6a\x1e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x26a1eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=84;break;}
case 0x269fc: { next=0x26a02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26a02u);
next=target;
slot=85;break;}
case 0x26a02: { next=0x26a08;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=86;break;}
case 0x26a08: { next=0x26a0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26a0eu);
next=target;
slot=87;break;}
case 0x26a0e: { next=0x26a14;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x2u & 0xffffffffu;
g_cpu.A[3]=value;
slot=88;break;}
case 0x26a14: { next=0x26a1a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x03",6))return 0;
uint32_t value=0x3u & 0xffffffffu;
g_cpu.A[2]=value;
slot=89;break;}
case 0x26a1a: { next=0x26a1e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x92",4))return 0;
next=(1)?0x26aaeu:next;
slot=90;break;}
case 0x26a1e: { next=0x26a20;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=91;break;}
case 0x26a20: { next=0x26a22;
if(memcmp(g_rom+pc,"\x61\x02",2))return 0;
uint32_t target=0x26a24u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26a22u);
next=target;
slot=92;break;}
case 0x26a22: { next=0x26a24;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=93;break;}
case 0x30b1e: { next=0x30b22;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=94;break;}
case 0x30b22: { next=0x30b26;
if(memcmp(g_rom+pc,"\x61\x00\x0f\xd2",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b26u);
next=target;
slot=95;break;}
case 0x30b26: { next=0x30b28;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=96;break;}
case 0x30b28: { next=0x30b2c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30b38u;
slot=97;break;}
case 0x30b2c: { next=0x30b2e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=98;break;}
case 0x30b2e: { next=0x30b32;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=99;break;}
case 0x30b32: { next=0x30b38;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=100;break;}
case 0x30b38: { next=0x30b3a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=101;break;}
case 0x30b3a: { next=0x30b40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b40u);
next=target;
slot=102;break;}
case 0x30b40: { next=0x30b44;
if(memcmp(g_rom+pc,"\x61\x00\x10\xf4",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b44u);
next=target;
slot=103;break;}
case 0x30b44: { next=0x30b46;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=104;break;}
case 0x30b46: { next=0x30b4a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30b56u;
slot=105;break;}
case 0x30b4a: { next=0x30b4c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=106;break;}
case 0x30b4c: { next=0x30b50;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=107;break;}
case 0x30b50: { next=0x30b56;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=108;break;}
case 0x30b56: { next=0x30b60;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=109;break;}
case 0x30b60: { next=0x30b64;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x46",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b64u);
next=target;
slot=110;break;}
case 0x30b64: { next=0x30b66;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=111;break;}
case 0x30b66: { next=0x30b6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b6cu);
next=target;
slot=112;break;}
case 0x30b6c: { next=0x30b72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b72u);
next=target;
slot=113;break;}
case 0x30b72: { next=0x30b74;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=114;break;}
case 0x30b74: { next=0x30b7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b7au);
next=target;
slot=115;break;}
case 0x30b7a: { next=0x30b80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4c\x88",6))return 0;
uint32_t target=0x14c88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b80u);
next=target;
slot=116;break;}
case 0x30b80: { next=0x30b82;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=117;break;}
case 0x30b82: { next=0x30b88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b88u);
next=target;
slot=118;break;}
case 0x30b88: { next=0x30b8a;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=119;break;}
case 0x30b8a: { next=0x30b8c;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=120;break;}
case 0x30b8c: { next=0x30b92;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=121;break;}
case 0x30b92: { next=0x30b94;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=122;break;}
case 0x30b94: { next=0x30b98;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=123;break;}
case 0x30b98: { next=0x30b9c;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x5c",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30b9cu);
next=target;
slot=124;break;}
case 0x30b9c: { next=0x30b9e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=125;break;}
case 0x30b9e: { next=0x30ba2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30baeu;
slot=126;break;}
case 0x30ba2: { next=0x30ba4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=127;break;}
case 0x30ba4: { next=0x30ba8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=128;break;}
case 0x30ba8: { next=0x30bae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=129;break;}
case 0x30bae: { next=0x30bb0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=130;break;}
case 0x30bb0: { next=0x30bb6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30bb6u);
next=target;
slot=131;break;}
case 0x30bb6: { next=0x30bba;
if(memcmp(g_rom+pc,"\x61\x00\x10\x7e",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30bbau);
next=target;
slot=132;break;}
case 0x30bba: { next=0x30bbc;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=133;break;}
case 0x30bbc: { next=0x30bc0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30bccu;
slot=134;break;}
case 0x30bc0: { next=0x30bc2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=135;break;}
case 0x30bc2: { next=0x30bc6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=136;break;}
case 0x30bc6: { next=0x30bcc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=137;break;}
case 0x30bcc: { next=0x30bd6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x0c\x0a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x30c0au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=138;break;}
case 0x30bd6: { next=0x30bda;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xd0",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30bdau);
next=target;
slot=139;break;}
case 0x30bda: { next=0x30be0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30be0u);
next=target;
slot=140;break;}
case 0x30be0: { next=0x30be2;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=141;break;}
case 0x30be2: { next=0x30be8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30be8u);
next=target;
slot=142;break;}
case 0x30be8: { next=0x30bea;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=143;break;}
case 0x30bea: { next=0x30bee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30bfau;
slot=144;break;}
case 0x30bee: { next=0x30bf0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=145;break;}
case 0x30bf0: { next=0x30bf4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=146;break;}
case 0x30bf4: { next=0x30bfa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=147;break;}
case 0x30bfa: { next=0x30bfc;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=148;break;}
case 0x30bfc: { next=0x30bfe;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=149;break;}
case 0x30bfe: { next=0x30c04;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=150;break;}
case 0x30c04: { next=0x30c06;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=151;break;}
case 0x30c06: { next=0x30c0a;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=152;break;}
case 0x30c0a: { next=0x30c10;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=153;break;}
case 0x30c10: { next=0x30c16;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xff\x00\x00",6))return 0;
uint32_t value=0xffff0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=154;break;}
case 0x30c16: { next=0x30c1c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=155;break;}
case 0x30c1c: { next=0x30c1e;
if(memcmp(g_rom+pc,"\x76\x06",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[3],4);
slot=156;break;}
case 0x30c1e: { next=0x30c22;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30c2eu;
slot=157;break;}
case 0x30c22: { next=0x30c24;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=158;break;}
case 0x30c24: { next=0x30c28;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=159;break;}
case 0x30c28: { next=0x30c2e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=160;break;}
case 0x30c2e: { next=0x30c34;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x08\x6c",6))return 0;
uint32_t value=0x3086cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=161;break;}
case 0x30c34: { next=0x30c3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x60",6))return 0;
uint32_t target=0x29960u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30c3au);
next=target;
slot=162;break;}
case 0x30c3a: { next=0x30c3c;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=163;break;}
case 0x30c3c: { next=0x30c42;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30c42u);
next=target;
slot=164;break;}
case 0x30c42: { next=0x30c48;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=165;break;}
case 0x30e54: { next=0x30e58;
if(memcmp(g_rom+pc,"\x61\x00\x0c\xa0",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30e58u);
next=target;
slot=166;break;}
case 0x30e58: { next=0x30e5a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=167;break;}
case 0x30e5a: { next=0x30e5e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30e6au;
slot=168;break;}
case 0x30e5e: { next=0x30e60;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=169;break;}
case 0x30e60: { next=0x30e64;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=170;break;}
case 0x30e64: { next=0x30e6a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=171;break;}
case 0x30e6a: { next=0x30e6c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=172;break;}
case 0x30e6c: { next=0x30e72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30e72u);
next=target;
slot=173;break;}
case 0x30e72: { next=0x30e76;
if(memcmp(g_rom+pc,"\x61\x00\x0d\xc2",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30e76u);
next=target;
slot=174;break;}
case 0x30e76: { next=0x30e78;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=175;break;}
case 0x30e78: { next=0x30e7c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30e88u;
slot=176;break;}
case 0x30e7c: { next=0x30e7e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=177;break;}
case 0x30e7e: { next=0x30e82;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=178;break;}
case 0x30e82: { next=0x30e88;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=179;break;}
case 0x30e88: { next=0x30e92;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x16\x32\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31632u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=180;break;}
case 0x30e92: { next=0x30e96;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x14",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30e96u);
next=target;
slot=181;break;}
case 0x30e96: { next=0x30e98;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=182;break;}
case 0x30e98: { next=0x30e9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30e9eu);
next=target;
slot=183;break;}
case 0x30e9e: { next=0x30ea0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=184;break;}
case 0x30ea0: { next=0x30ea4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30eb0u;
slot=185;break;}
case 0x30ea4: { next=0x30ea6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=186;break;}
case 0x30ea6: { next=0x30eaa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=187;break;}
case 0x30eaa: { next=0x30eb0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=188;break;}
case 0x30eb0: { next=0x30eb2;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=189;break;}
case 0x30eb2: { next=0x30eb4;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=190;break;}
case 0x30eb4: { next=0x30eba;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=191;break;}
case 0x30eba: { next=0x30ebc;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=192;break;}
case 0x30ebc: { next=0x30ec0;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=193;break;}
case 0x30fe4: { next=0x30fe8;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x10",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30fe8u);
next=target;
slot=194;break;}
case 0x30fe8: { next=0x30fee;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x8c\x00",6))return 0;
uint32_t value=0x28c00u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=195;break;}
case 0x30fee: { next=0x30ff4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30ff4u);
next=target;
slot=196;break;}
case 0x30ff4: { next=0x30ff6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=197;break;}
case 0x30ff6: { next=0x30ffa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31006u;
slot=198;break;}
case 0x30ffa: { next=0x30ffc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=199;break;}
case 0x30ffc: { next=0x31000;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=200;break;}
case 0x31000: { next=0x31006;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=201;break;}
case 0x31006: { next=0x31008;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=202;break;}
case 0x31008: { next=0x3100e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3100eu);
next=target;
slot=203;break;}
case 0x3100e: { next=0x31012;
if(memcmp(g_rom+pc,"\x61\x00\x01\xcc",4))return 0;
uint32_t target=0x311dcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31012u);
next=target;
slot=204;break;}
case 0x31012: { next=0x31016;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=205;break;}
case 0x31016: { next=0x31018;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=206;break;}
case 0x31018: { next=0x3101c;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=207;break;}
case 0x3101c: { next=0x3101e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=208;break;}
case 0x3101e: { next=0x31022;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(value));
render_nz(value,2);
slot=209;break;}
case 0x31022: { next=0x31026;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x12",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31026u);
next=target;
slot=210;break;}
case 0x31026: { next=0x3102c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3102cu);
next=target;
slot=211;break;}
case 0x3102c: { next=0x3102e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=212;break;}
case 0x3102e: { next=0x31032;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3103eu;
slot=213;break;}
case 0x31032: { next=0x31034;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=214;break;}
case 0x31034: { next=0x31038;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=215;break;}
case 0x31038: { next=0x3103e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x11\xa2",6))return 0;
next=0x311a2u;
slot=216;break;}
case 0x3103e: { next=0x31040;
if(memcmp(g_rom+pc,"\x20\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=217;break;}
case 0x31040: { next=0x31044;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe4",4))return 0;
next=((g_cpu.SR&4)==0)?0x31026u:next;
slot=218;break;}
case 0x31044: { next=0x31046;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=219;break;}
case 0x31046: { next=0x3104c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3104cu);
next=target;
slot=220;break;}
case 0x3104c: { next=0x3104e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=221;break;}
case 0x3104e: { next=0x31054;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\xc0",6))return 0;
uint32_t target=0x27ec0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31054u);
next=target;
slot=222;break;}
case 0x31054: { next=0x3105a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x09\x00\x09",6))return 0;
uint32_t value=0x90009u & 0xffffffffu;
g_cpu.A[3]=value;
slot=223;break;}
case 0x3105a: { next=0x31060;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31060u);
next=target;
slot=224;break;}
case 0x31060: { next=0x31062;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=225;break;}
case 0x31062: { next=0x31068;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\xc4\xa4",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=226;break;}
case 0x31068: { next=0x3106e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xaa",6))return 0;
uint32_t target=0x293aau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3106eu);
next=target;
slot=227;break;}
case 0x3106e: { next=0x31074;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x42",6))return 0;
uint32_t target=0x28f42u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31074u);
next=target;
slot=228;break;}
case 0x31074: { next=0x3107a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xda",6))return 0;
uint32_t target=0x293dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3107au);
next=target;
slot=229;break;}
case 0x3107a: { next=0x31080;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31080u);
next=target;
slot=230;break;}
case 0x31080: { next=0x31082;
if(memcmp(g_rom+pc,"\x64\x08",2))return 0;
next=((g_cpu.SR&1)==0)?0x3108au:next;
slot=231;break;}
case 0x31082: { next=0x31086;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=232;break;}
case 0x31086: { next=0x3108a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x98",4))return 0;
next=((g_cpu.SR&4)==0)?0x31120u:next;
slot=233;break;}
case 0x31120: { next=0x3112a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x16\x86\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31686u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=234;break;}
case 0x3112a: { next=0x3112e;
if(memcmp(g_rom+pc,"\x61\x00\x09\x7c",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3112eu);
next=target;
slot=235;break;}
case 0x3112e: { next=0x31130;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=236;break;}
case 0x31130: { next=0x31136;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31136u);
next=target;
slot=237;break;}
case 0x31136: { next=0x31140;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=238;break;}
case 0x31140: { next=0x31144;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x23",4))return 0;
uint32_t value=0x23u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=239;break;}
case 0x31144: { next=0x3114a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xc2",6))return 0;
uint32_t target=0x1bcc2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3114au);
next=target;
slot=240;break;}
case 0x3114a: { next=0x3114c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=241;break;}
case 0x3114c: { next=0x31150;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3115cu;
slot=242;break;}
case 0x31150: { next=0x31152;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=243;break;}
case 0x31152: { next=0x31156;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=244;break;}
case 0x31156: { next=0x3115c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=245;break;}
case 0x3115c: { next=0x3115e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=246;break;}
case 0x3115e: { next=0x31160;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=247;break;}
case 0x31160: { next=0x31166;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=248;break;}
case 0x31166: { next=0x31168;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=249;break;}
case 0x31168: { next=0x3116c;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=250;break;}
case 0x311a2: { next=0x311a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x311a8u);
next=target;
slot=251;break;}
case 0x311a8: { next=0x311ae;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x4c",6))return 0;
uint32_t value=0xfff54cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=252;break;}
case 0x311ae: { next=0x311b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x311b4u);
next=target;
slot=253;break;}
case 0x311b4: { next=0x311ba;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x0c",6))return 0;
uint32_t b=0xcu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=254;break;}
case 0x311ba: { next=0x311bc;
if(memcmp(g_rom+pc,"\x62\x0a",2))return 0;
next=((g_cpu.SR&5)==0)?0x311c6u:next;
slot=255;break;}
case 0x311c6: { next=0x311c8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=256;break;}
case 0x311c8: { next=0x311cc;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=257;break;}
case 0x311cc: { next=0x311ce;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=258;break;}
case 0x311ce: { next=0x311d0;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=259;break;}
case 0x311d0: { next=0x311d6;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=260;break;}
case 0x311d6: { next=0x311d8;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=261;break;}
case 0x311d8: { next=0x311dc;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=262;break;}
case 0x311dc: { next=0x311e2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x50",6))return 0;
uint32_t value=0xfff550u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=263;break;}
case 0x311e2: { next=0x311e6;
if(memcmp(g_rom+pc,"\x32\x28\x00\x2c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (44)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=264;break;}
case 0x311e6: { next=0x311ea;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=265;break;}
case 0x311ea: { next=0x311ec;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x311eeu:next;
slot=266;break;}
case 0x311ec: { next=0x311ee;
if(memcmp(g_rom+pc,"\x54\x80",2))return 0;
uint32_t b=0x2u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=267;break;}
case 0x311ee: { next=0x311f2;
if(memcmp(g_rom+pc,"\x30\x36\x08\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=268;break;}
case 0x311f2: { next=0x311f4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=269;break;}
case 0x312a2: { next=0x312a6;
if(memcmp(g_rom+pc,"\x61\x00\x08\x52",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x312a6u);
next=target;
slot=270;break;}
case 0x312a6: { next=0x312a8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=271;break;}
case 0x312a8: { next=0x312ac;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x312b8u;
slot=272;break;}
case 0x312ac: { next=0x312ae;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=273;break;}
case 0x312ae: { next=0x312b2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=274;break;}
case 0x312b2: { next=0x312b8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=275;break;}
case 0x312b8: { next=0x312ba;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=276;break;}
case 0x312ba: { next=0x312c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x312c0u);
next=target;
slot=277;break;}
case 0x312c0: { next=0x312c4;
if(memcmp(g_rom+pc,"\x61\x00\x09\x74",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x312c4u);
next=target;
slot=278;break;}
case 0x312c4: { next=0x312c6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=279;break;}
case 0x3144c: { next=0x31450;
if(memcmp(g_rom+pc,"\x61\x00\x06\xa8",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31450u);
next=target;
slot=280;break;}
case 0x31450: { next=0x31452;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=281;break;}
case 0x31452: { next=0x31456;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31462u;
slot=282;break;}
case 0x31456: { next=0x31458;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=283;break;}
case 0x31458: { next=0x3145c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=284;break;}
case 0x3145c: { next=0x31462;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=285;break;}
case 0x31462: { next=0x31464;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=286;break;}
case 0x31464: { next=0x3146a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3146au);
next=target;
slot=287;break;}
case 0x3146a: { next=0x3146c;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=288;break;}
case 0x3146c: { next=0x31472;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31472u);
next=target;
slot=289;break;}
case 0x31472: { next=0x31474;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=290;break;}
case 0x31474: { next=0x3147a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3147au);
next=target;
slot=291;break;}
case 0x3147a: { next=0x31480;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=292;break;}
case 0x31480: { next=0x31486;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31486u);
next=target;
slot=293;break;}
case 0x31486: { next=0x3148c;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xe8\x00\x00",6))return 0;
uint32_t value=0xffe80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=294;break;}
case 0x3148c: { next=0x31490;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=295;break;}
case 0x31490: { next=0x31496;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xa0\x00",6))return 0;
uint32_t value=0x1a000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=296;break;}
case 0x31496: { next=0x3149a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=297;break;}
case 0x3149a: { next=0x3149e;
if(memcmp(g_rom+pc,"\x61\x00\x00\xa4",4))return 0;
uint32_t target=0x31540u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3149eu);
next=target;
slot=298;break;}
case 0x3149e: { next=0x314a0;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=299;break;}
case 0x314a0: { next=0x314a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314a6u);
next=target;
slot=300;break;}
case 0x314a6: { next=0x314ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314acu);
next=target;
slot=301;break;}
case 0x314ac: { next=0x314b0;
if(memcmp(g_rom+pc,"\x61\x00\x00\x92",4))return 0;
uint32_t target=0x31540u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314b0u);
next=target;
slot=302;break;}
case 0x314b0: { next=0x314b4;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (60)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=303;break;}
case 0x314b4: { next=0x314b6;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=304;break;}
case 0x314b6: { next=0x314ba;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (60)),(uint16_t)(value));
render_nz(value,2);
slot=305;break;}
case 0x314ba: { next=0x314bc;
if(memcmp(g_rom+pc,"\x66\x10",2))return 0;
next=((g_cpu.SR&4)==0)?0x314ccu:next;
slot=306;break;}
case 0x314bc: { next=0x314c2;
if(memcmp(g_rom+pc,"\x3b\x6d\x00\x3a\x00\x3c",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (58)));
m68k_write16((uint32_t)(g_cpu.A[5] + (60)),(uint16_t)(value));
render_nz(value,2);
slot=307;break;}
case 0x314c2: { next=0x314c4;
if(memcmp(g_rom+pc,"\x20\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=308;break;}
case 0x314c4: { next=0x314c6;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x314ccu:next;
slot=309;break;}
case 0x314c6: { next=0x314cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314ccu);
next=target;
slot=310;break;}
case 0x314cc: { next=0x314d0;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=311;break;}
case 0x314d0: { next=0x314d4;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=312;break;}
case 0x314d4: { next=0x314d8;
if(memcmp(g_rom+pc,"\x06\x40\x00\x10",4))return 0;
uint32_t b=0x10u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=313;break;}
case 0x314d8: { next=0x314da;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=314;break;}
case 0x314da: { next=0x314de;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xc2",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x3149eu:next;
slot=315;break;}
case 0x314de: { next=0x314e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xc8",6))return 0;
uint32_t target=0x292c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314e4u);
next=target;
slot=316;break;}
case 0x314e4: { next=0x314ea;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x08",6))return 0;
uint32_t value=0x80008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=317;break;}
case 0x314ea: { next=0x314f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314f0u);
next=target;
slot=318;break;}
case 0x314f0: { next=0x314f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xee",6))return 0;
uint32_t target=0x280eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314f6u);
next=target;
slot=319;break;}
case 0x314f6: { next=0x314f8;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=320;break;}
case 0x314f8: { next=0x314fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\xc0",6))return 0;
uint32_t target=0x27ec0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x314feu);
next=target;
slot=321;break;}
case 0x314fe: { next=0x31504;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31504u);
next=target;
slot=322;break;}
case 0x31504: { next=0x3150a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x76",6))return 0;
uint32_t target=0x29876u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3150au);
next=target;
slot=323;break;}
case 0x3150a: { next=0x31514;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x16\x8c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x3168cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=324;break;}
case 0x31514: { next=0x31518;
if(memcmp(g_rom+pc,"\x61\x00\x05\x92",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31518u);
next=target;
slot=325;break;}
case 0x31518: { next=0x3151a;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=326;break;}
case 0x3151a: { next=0x31520;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31520u);
next=target;
slot=327;break;}
case 0x31520: { next=0x31526;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31526u);
next=target;
slot=328;break;}
case 0x31526: { next=0x3152c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3152cu);
next=target;
slot=329;break;}
case 0x3152c: { next=0x31530;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3153cu;
slot=330;break;}
case 0x31530: { next=0x31532;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=331;break;}
case 0x31532: { next=0x31536;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=332;break;}
case 0x31536: { next=0x3153c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xa9\xee",6))return 0;
next=0x1a9eeu;
slot=333;break;}
case 0x3153c: { next=0x31540;
if(memcmp(g_rom+pc,"\x60\x00\x06\xee",4))return 0;
next=(1)?0x31c2cu:next;
slot=334;break;}
case 0x31540: { next=0x31544;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=335;break;}
case 0x31544: { next=0x31548;
if(memcmp(g_rom+pc,"\x25\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=336;break;}
case 0x31548: { next=0x3154e;
if(memcmp(g_rom+pc,"\x25\x68\x00\x0c\x00\x0c",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=337;break;}
case 0x3154e: { next=0x31552;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=338;break;}
case 0x31552: { next=0x31554;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=339;break;}
case 0x31554: { next=0x3155a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3155au);
next=target;
slot=340;break;}
case 0x3155a: { next=0x3155e;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=341;break;}
case 0x3155e: { next=0x31560;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=342;break;}
case 0x31686: { next=0x31688;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=343;break;}
case 0x31688: { next=0x3168c;
if(memcmp(g_rom+pc,"\x60\x00\x00\xbe",4))return 0;
next=(1)?0x31748u:next;
slot=344;break;}
case 0x3168c: { next=0x31692;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31692u);
next=target;
slot=345;break;}
case 0x31692: { next=0x31696;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=346;break;}
case 0x31696: { next=0x3169c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3169cu);
next=target;
slot=347;break;}
case 0x3169c: { next=0x316a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x316a2u);
next=target;
slot=348;break;}
case 0x316a2: { next=0x316a4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=349;break;}
case 0x316a4: { next=0x316aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x316aau);
next=target;
slot=350;break;}
case 0x316aa: { next=0x316b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xee",6))return 0;
uint32_t target=0x280eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x316b0u);
next=target;
slot=351;break;}
case 0x316b0: { next=0x316b6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x08",6))return 0;
uint32_t value=0x80008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=352;break;}
case 0x316b6: { next=0x316bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x316bcu);
next=target;
slot=353;break;}
case 0x316bc: { next=0x316c2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[2]=value;
slot=354;break;}
case 0x316c2: { next=0x316c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x316c8u);
next=target;
slot=355;break;}
case 0x316c8: { next=0x316ce;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=356;break;}
case 0x316ce: { next=0x316d4;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf6\x00\x00",6))return 0;
uint32_t value=0xfff60000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=357;break;}
case 0x316d4: { next=0x316da;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=358;break;}
case 0x316da: { next=0x316dc;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=359;break;}
case 0x316dc: { next=0x316e0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x316ecu;
slot=360;break;}
case 0x316e0: { next=0x316e2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=361;break;}
case 0x316e2: { next=0x316e6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=362;break;}
case 0x316e6: { next=0x316ec;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=363;break;}
case 0x316ec: { next=0x316f2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=364;break;}
case 0x33028: { next=0x3302a;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=365;break;}
case 0x3302a: { next=0x33030;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x30\x46",6))return 0;
uint32_t value=0x33046u & 0xffffffffu;
g_cpu.A[3]=value;
slot=366;break;}
case 0x33030: { next=0x33034;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33040u;
slot=367;break;}
case 0x33034: { next=0x33036;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=368;break;}
case 0x33036: { next=0x3303a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=369;break;}
case 0x3303a: { next=0x33040;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=370;break;}
case 0x33040: { next=0x33046;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=371;break;}
case 0x5595a: { next=0x5595c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=372;break;}
case 0x5595c: { next=0x55962;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55962u);
next=target;
slot=373;break;}
case 0x55962: { next=0x55968;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55968u);
next=target;
slot=374;break;}
case 0x55968: { next=0x5596c;
if(memcmp(g_rom+pc,"\x61\x00\x0d\xd2",4))return 0;
uint32_t target=0x5673cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5596cu);
next=target;
slot=375;break;}
case 0x5596c: { next=0x5596e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=376;break;}
case 0x5596e: { next=0x55974;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x06",6))return 0;
uint32_t value=0x106u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=377;break;}
case 0x55974: { next=0x55978;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x09",4))return 0;
uint32_t value=0x9u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=378;break;}
case 0x55978: { next=0x5597c;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=379;break;}
case 0x5597c: { next=0x55980;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=380;break;}
case 0x55980: { next=0x55984;
if(memcmp(g_rom+pc,"\x3b\x4b\x00\x6a",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=381;break;}
case 0x55984: { next=0x5598a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\x83\xfa",6))return 0;
next=0x483fau;
slot=382;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions93_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions93_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions93_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
