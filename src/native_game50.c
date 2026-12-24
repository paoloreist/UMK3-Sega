/* AUTO-GENERATED static C. See generate_game50.py and GAME50_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_game50_instructions;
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

static const unsigned pcs[]={0x13e46,0x13e48,0x13e4e,0x13e52,0x13e54,0x13e5a,0x13e6a,0x13e6c,0x13e72,0x13e82,0x13e84,0x13e8a,0x13fa6,0x13fa8,0x13fae,0x13fb0,0x13fb2,0x13fb8,0x13fc4,0x13fc6,0x13fcc,0x1b34e,0x1b354,0x1b35a,0x1b35c,0x1b360,0x1b362,0x1b366,0x1b36c,0x1b3c4,0x1b3ca,0x1b3d4,0x1b3d6,0x1b3da,0x1b3de,0x1b3e8,0x1b3ec,0x1b3f0,0x1b3f4,0x1b3fa,0x1b400,0x1b404,0x1b408,0x1b40a,0x1b40e,0x1b410,0x1b416,0x1b41c,0x1b41e,0x1b424,0x1b428,0x1b42a,0x1b42e,0x1b434,0x1b43a,0x1b43e,0x1b442,0x1b446,0x1b448,0x1b44e,0x1b458,0x1b45c,0x1b460,0x1b462,0x1b466,0x1b46c,0x1b522,0x1b528,0x1b52e,0x1b5e8,0x1b5ee,0x1b5f2,0x1b5f6,0x1b5fc,0x1b600,0x1b606,0x1b60a,0x1b60c,0x1b610,0x1b614,0x1b616,0x1b61c,0x1b61e,0x1b622,0x1b628,0x1b67e,0x1b682,0x1b77e,0x1b780,0x1b786,0x1b788,0x1b78a,0x1b790,0x1b792,0x1b796,0x1b798,0x1b79a,0x1b79c,0x1b79e,0x1b7a2,0x1b7a6,0x1b7ae,0x1b7b0,0x1b7b2,0x1b7b8,0x1b7ba,0x1b7be,0x1b7c4,0x1b7ca,0x1b7ce,0x1b7d2,0x1b7d4,0x1b7da,0x1b7de,0x1b7e0,0x1b7e4,0x1ba42,0x1ba44,0x1ba4a,0x1ba4e,0x1ba52,0x1ba56,0x1ba5c,0x1ba60,0x1ba62,0x1ba6c,0x1ba72,0x1ba78,0x1ba7a,0x1ba7c,0x1ba82,0x1ba88,0x1ba8e,0x1baa2,0x1baaa,0x1bab4,0x1baba,0x1babc,0x1bac2,0x1bac6,0x1baca,0x1bacc,0x1bace,0x1bad0,0x1bad4,0x1bad6,0x1bad8,0x1badc,0x1cee4,0x1ceee,0x1cef2,0x1cefc,0x1cf36,0x1cf40,0x1cf52,0x1cf5c,0x1cf60,0x1cf6a,0x1cf7c,0x1cf86,0x1cf8a,0x1cf94,0x1cfa6,0x1cfb0,0x1cfd0,0x1cfd6,0x1cfda,0x1cfe2,0x1cfe6,0x1d016,0x1d020,0x1d024,0x1d028,0x1d032,0x1d05a,0x1d064,0x1d228,0x1d232,0x1d236,0x1d240,0x1d244,0x1d24e,0x1d26e,0x1d278,0x1d27c,0x1d286,0x1d28a,0x1d294,0x1d298,0x1d2a2,0x1d2a6,0x1d2b0,0x1d2b4,0x1d2be,0x1d2de,0x1d2e8,0x1d378,0x1d382,0x1d386,0x1d390,0x1d394,0x1d39e,0x1d3b0,0x1d3ba,0x1d3be,0x1d3c4,0x1d3d8,0x1d3e0,0x1d3f2,0x1d3fc,0x1d40e,0x1d418,0x1d462,0x1d468,0x1d46c,0x1d476,0x1d47c,0x1d480,0x1d488,0x1d49c,0x1d4a0,0x1d4a2,0x1d4ac,0x1d4c4,0x1d4ce,0x1d4ee,0x1d4f8,0x1d526,0x1d52a,0x1d534,0x1d538,0x1d542,0x1d570,0x1d57a,0x1d58c,0x1d596,0x1d608,0x1d612,0x1d616,0x1d620,0x1d624,0x1d62e,0x1d64e,0x1d658,0x1d66a,0x1d670,0x1d676,0x1d67a,0x1d69c,0x1d6a6,0x1d6aa,0x1d6ac,0x1d6b2,0x1d6b6,0x1d6c6,0x1d6c8,0x1d702,0x1d708,0x1d70c,0x1d714,0x1d728,0x1d72a,0x1d72e,0x1d798,0x1d7a2,0x1d7e0,0x1d7e6,0x1d7ec,0x1d7f0,0x1d80c,0x1d816,0x1d844,0x1d84e,0x1d882,0x1d884,0x1d88a,0x1d88e,0x1d8aa,0x1d8b0,0x1d8b6,0x1d8ba,0x1de2a,0x1de34,0x1de38,0x1de3e,0x1de44,0x1de48,0x1de6c,0x1de72,0x1de78,0x1de7c,0x1de8e,0x1de98,0x1de9c,0x1dea2,0x1dea8,0x1deac,0x1df48,0x1df52,0x1df7e,0x1df84,0x1df98,0x1dfa0,0x1dfb2,0x1dfbc,0x1dfdc,0x1dfe6,0x1dfea,0x1dff4,0x1dff8,0x1e002,0x1e024,0x1e02e,0x1e04e,0x1e058,0x1e05c,0x1e066,0x1e06a,0x1e06e,0x1e078,0x1e0bc,0x1e0c6,0x1e0ca,0x1e0d0,0x1e0d6,0x1e0da,0x1e0e8,0x1e0ee,0x1e0f4,0x1e0f8,0x1e106,0x1e10c,0x1e112,0x1e116,0x1e14c,0x1e14e,0x1e158,0x1e15c,0x1e162,0x1e166,0x1e16e,0x1e182,0x1e188,0x1e1f4,0x1e1fe,0x1e202,0x1e20c,0x1e210,0x1e21a,0x1e23a,0x1e244,0x1e264,0x1e26e,0x1e272,0x1e276,0x1e27a,0x1e280,0x1e326,0x1e32c,0x1e330,0x1e338,0x1e34c,0x1e352,0x1e356,0x1e35a,0x1e360,0x1e366,0x1e36a,0x1e374,0x1e37a,0x1e380,0x1e384,0x1e386,0x1e390,0x1e396,0x1e39c,0x1e3a0,0x1e418,0x1e41a,0x1e420,0x1e424,0x1e44e,0x1e468,0x1e46e,0x1e474,0x1e478,0x1e59c,0x1e59e,0x1e5a0,0x1e5a2,0x1e5a6,0x1e5a8,0x1e5ac,0x1e5ae,0x1e5b0,0x1e5b2,0x1e5b4,0x1e5b6,0x1e5ba,0x1e5be,0x1e5c4,0x1e5fe,0x1e600,0x1eed4,0x1eefe,0x1ef02,0x1ef08,0x1ef0a,0x1ef0c,0x1ef0e,0x1ef10,0x1ef14,0x1ef18,0x1ef1e,0x1ef22,0x1ef24,0x1ef26,0x1ef2a,0x1ef2c,0x1ef2e,0x1ef30,0x1ef36,0x1ef38,0x1ef40,0x1ef46,0x1ef48,0x1ef4a,0x1ef4c,0x1ef4e,0x1ef50,0x1ef52,0x1ef54,0x1ef56,0x1ef58,0x1ef5a,0x1ef5c,0x1ef60,0x1ef64,0x1ef68,0x1ef72,0x1ef76,0x1ef7a,0x1ef7c,0x1ef82,0x1ef88,0x1ef8a,0x1ef8c,0x1ef96,0x1ef9c,0x1ef9e,0x1efa2,0x1efa4,0x1efae,0x1efb4,0x1efb6,0x1efc4,0x1efce,0x1efd4,0x1efd6,0x1efe2,0x1efe8,0x1efec,0x1eff2,0x200f0,0x200f6,0x20258,0x2025e,0x20264,0x20268,0x2026c,0x20272,0x20278,0x2027c,0x2199a,0x219a4,0x219aa,0x219ac,0x219ae,0x219b4,0x219ba,0x219be,0x219c0,0x219c6,0x219c8,0x219cc,0x219d4,0x219d8,0x219de,0x219e2,0x219e8,0x219f0,0x219f2,0x219f6,0x219fc,0x21a00,0x21a2a,0x21a2e,0x2864a,0x28650,0x28654,0x2865a,0x2865e,0x28660,0x28664,0x2866a,0x2866c,0x28672,0x28674,0x2867a,0x28680,0x28682,0x28688,0x2868a,0x2868e,0x28690,0x28694,0x2869e,0x286a4,0x286aa,0x286ac,0x286ae,0x286b2,0x286b4,0x286b8,0x286be,0x286c2,0x286c8,0x286f4,0x286fa,0x28700,0x28702,0x28706,0x28708,0x2870c,0x28712,0x28714,0x2871a,0x2871c,0x28720,0x28722,0x28726,0x2872c,0x28730,0x28732,0x28738,0x2873a,0x28740,0x28746,0x2874c,0x28752,0x28754,0x28758,0x2875a,0x2875e,0x28764,0x2876a,0x287ca,0x287d0,0x287d6,0x287dc,0x287de,0x287e2,0x287e4,0x287e8,0x287ee,0x287f4,0x287f6,0x287fc,0x28802,0x28808,0x2880a,0x2880e,0x28810,0x28814,0x2881a,0x2881c,0x2881e,0x28822,0x28828,0x2882a,0x2882e,0x28830,0x28834,0x2883a,0x28874,0x28878,0x2887c,0x2887e,0x28882,0x28888,0x2888c,0x2888e,0x28890,0x28896,0x28898,0x28998,0x2899c,0x2899e,0x289a0,0x289a6,0x289a8,0x289ac,0x29afc,0x29afe,0x29b02,0x29b06,0x29b0a,0x323ec,0x323f2,0x323f4,0x323fa,0x323fc,0x32406,0x3240c,0x3240e,0x32414,0x32418,0x3241c,0x3241e,0x32422,0x32426,0x3242a,0x3242e,0x32432,0x32436,0x32438,0x3243c,0x32442,0x32448,0x3244a,0x32450,0x32456,0x32458,0x3245a,0x32460,0x32462,0x32468,0x3246e,0x32474,0x3247a,0x32480,0x32482,0x32486,0x3248c,0x32492,0x32496,0x32f4e,0x32f54,0x32f5c,0x32f64,0x32f66,0x32f6c,0x32f74,0x32f7c,0x32f7e,0x32f84,0x32f8c,0x32f94,0x32f96,0x32f9c,0x32fa4,0x32fac,0x32fae,0x32fb4,0x32fb6,0x32fbc,0x32fc0,0x32fc6,0x32fc8,0x32fce,0x32fd4,0x32fda,0x32fe2,0x32fea,0x32ff0,0x32ff6,0x32ffa,0x32ffc,0x32ffe,0x4188e,0x41890,0x41892,0x41896,0x4189a,0x4189e,0x418a4,0x418a6,0x418a8,0x418aa,0x418ae,0x418b4,0x418b6,0x55af2,0x55af6,0x55af8,0x55afc,0x55b02,0x55b04,0x55b0a,0x55b0c,0x55b0e,0x55b14,0x55b18};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_game50_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b34e:return 2;case 0x1b354:return 2;case 0x1b3c4:return 2;case 0x1b3d4:return 3;case 0x1b3d6:return 2;case 0x1b3da:return 2;case 0x1b3e8:return 2;case 0x1b3f0:return 2;case 0x1b3fa:return 2;case 0x1b400:return 2;case 0x1b410:return 2;case 0x1b416:return 2;case 0x1b448:return 2;case 0x1b528:return 2;case 0x1b5e8:return 2;case 0x1b5f6:return 2;case 0x1b616:return 2;case 0x1b61e:return 2;case 0x1b682:return 3;case 0x1b780:return 2;case 0x1b78a:return 2;case 0x1b790:return 2;case 0x1b7be:return 2;case 0x1b7ca:return 2;case 0x1b7ce:return 2;case 0x1b7d4:return 2;case 0x1ba44:return 2;case 0x1ba56:return 2;case 0x1ba6c:return 2;case 0x1ba78:return 3;case 0x1ba7c:return 2;case 0x1babc:return 2;case 0x1d024:return 2;case 0x1d468:return 2;case 0x1d49c:return 2;case 0x1d676:return 2;case 0x1d6b2:return 2;case 0x1d6c6:return 2;case 0x1d72a:return 2;case 0x1d7ec:return 2;case 0x1d88a:return 2;case 0x1d8b6:return 2;case 0x1de44:return 2;case 0x1de78:return 2;case 0x1dea8:return 2;case 0x1e06a:return 2;case 0x1e0d6:return 2;case 0x1e0f4:return 2;case 0x1e112:return 2;case 0x1e14c:return 2;case 0x1e182:return 2;case 0x1e352:return 2;case 0x1e35a:return 2;case 0x1e380:return 2;case 0x1e39c:return 2;case 0x1e420:return 2;case 0x1e474:return 2;case 0x1e59c:return 2;case 0x1e5a6:return 3;case 0x1e5ac:return 3;case 0x1e5ae:return 2;case 0x1e5b4:return 3;case 0x1e5c4:return 3;case 0x1ef02:return 2;case 0x1ef18:return 2;case 0x1ef2c:return 2;case 0x1ef30:return 2;case 0x1ef4c:return 2;case 0x1ef68:return 3;case 0x1ef7a:return 3;case 0x1efa2:return 3;case 0x1eff2:return 3;case 0x200f0:return 2;case 0x2025e:return 2;case 0x20272:return 2;case 0x219d8:return 2;case 0x219fc:return 2;case 0x2864a:return 2;case 0x2866c:return 2;case 0x28674:return 2;case 0x2867a:return 2;case 0x28682:return 2;case 0x286a4:return 2;case 0x286fa:return 2;case 0x28714:return 2;case 0x28732:return 2;case 0x28740:return 2;case 0x2874c:return 2;case 0x287ca:return 2;case 0x287d6:return 2;case 0x287f6:return 2;case 0x28802:return 2;case 0x28822:return 2;case 0x28890:return 2;case 0x289a0:return 2;case 0x289ac:return 3;case 0x323f4:return 2;case 0x32406:return 2;case 0x3240e:return 2;case 0x32438:return 2;case 0x3244a:return 2;case 0x3245a:return 2;case 0x32468:return 2;case 0x3247a:return 2;case 0x3248c:return 2;case 0x32f4e:return 2;case 0x32f66:return 2;case 0x32f7e:return 2;case 0x32f96:return 2;case 0x32fae:return 2;case 0x32fb6:return 2;case 0x32fce:return 2;case 0x4189e:return 2;case 0x418a6:return 3;case 0x418b6:return 3;case 0x55af2:return 2;case 0x55afc:return 2;case 0x55b04:return 2;default:return 0;}}
int umk3_native_game50_step(unsigned pc){if(pc<0x13e46||pc>0x55b18)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x13e46: { next=0x13e48;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=0;break;}
case 0x13e48: { next=0x13e4e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x36",6))return 0;
uint32_t value=0xfff236u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=1;break;}
case 0x13e4e: { next=0x13e52;
if(memcmp(g_rom+pc,"\x60\x00\x00\xce",4))return 0;
next=(1)?0x13f1eu:next;
slot=2;break;}
case 0x13e52: { next=0x13e54;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=3;break;}
case 0x13e54: { next=0x13e5a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x36",6))return 0;
uint32_t value=0xfff236u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=4;break;}
case 0x13e5a: { next=0x13e5e;
if(memcmp(g_rom+pc,"\x60\x00\x00\xc2",4))return 0;
next=(1)?0x13f1eu:next;
slot=5;break;}
case 0x13e6a: { next=0x13e6c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x13e6c: { next=0x13e72;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x36",6))return 0;
uint32_t value=0xfff236u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=7;break;}
case 0x13e72: { next=0x13e76;
if(memcmp(g_rom+pc,"\x60\x00\x00\xaa",4))return 0;
next=(1)?0x13f1eu:next;
slot=8;break;}
case 0x13e82: { next=0x13e84;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=9;break;}
case 0x13e84: { next=0x13e8a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\x8a",6))return 0;
uint32_t value=0xfff28au & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=10;break;}
case 0x13e8a: { next=0x13e8e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x92",4))return 0;
next=(1)?0x13f1eu:next;
slot=11;break;}
case 0x13fa6: { next=0x13fa8;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=12;break;}
case 0x13fa8: { next=0x13fae;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\xde",6))return 0;
uint32_t value=0xfff2deu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=13;break;}
case 0x13fae: { next=0x13fb0;
if(memcmp(g_rom+pc,"\x60\x6e",2))return 0;
next=(1)?0x1401eu:next;
slot=14;break;}
case 0x13fb0: { next=0x13fb2;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=15;break;}
case 0x13fb2: { next=0x13fb8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\xde",6))return 0;
uint32_t value=0xfff2deu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=16;break;}
case 0x13fb8: { next=0x13fba;
if(memcmp(g_rom+pc,"\x60\x64",2))return 0;
next=(1)?0x1401eu:next;
slot=17;break;}
case 0x13fc4: { next=0x13fc6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=18;break;}
case 0x13fc6: { next=0x13fcc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\xff\xf2\xde",6))return 0;
uint32_t value=0xfff2deu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=19;break;}
case 0x13fcc: { next=0x13fce;
if(memcmp(g_rom+pc,"\x60\x50",2))return 0;
next=(1)?0x1401eu:next;
slot=20;break;}
case 0x1b34e: { next=0x1b354;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b354u);
next=target;
slot=21;break;}
case 0x1b354: { next=0x1b35a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b35au);
next=target;
slot=22;break;}
case 0x1b35a: { next=0x1b35c;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=23;break;}
case 0x1b35c: { next=0x1b360;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b36cu;
slot=24;break;}
case 0x1b360: { next=0x1b362;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=25;break;}
case 0x1b362: { next=0x1b366;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=26;break;}
case 0x1b366: { next=0x1b36c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=27;break;}
case 0x1b36c: { next=0x1b370;
if(memcmp(g_rom+pc,"\x60\x00\x03\x34",4))return 0;
next=(1)?0x1b6a2u:next;
slot=28;break;}
case 0x1b3c4: { next=0x1b3ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3cau);
next=target;
slot=29;break;}
case 0x1b3ca: { next=0x1b3cc;
if(memcmp(g_rom+pc,"\x64\x08",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b3d4u:next;
slot=30;break;}
case 0x1b3d4: { next=0x1b3d6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=31;break;}
case 0x1b3d6: { next=0x1b3da;
if(memcmp(g_rom+pc,"\x61\x00\xfb\xf8",4))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3dau);
next=target;
slot=32;break;}
case 0x1b3da: { next=0x1b3de;
if(memcmp(g_rom+pc,"\x61\x00\x04\xd4",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3deu);
next=target;
slot=33;break;}
case 0x1b3de: { next=0x1b3e8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x40\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x40u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=34;break;}
case 0x1b3e8: { next=0x1b3ec;
if(memcmp(g_rom+pc,"\x61\x00\x01\xfe",4))return 0;
uint32_t target=0x1b5e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3ecu);
next=target;
slot=35;break;}
case 0x1b3ec: { next=0x1b3f0;
if(memcmp(g_rom+pc,"\x65\x00\x02\x9c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1b68au:next;
slot=36;break;}
case 0x1b3f0: { next=0x1b3f4;
if(memcmp(g_rom+pc,"\x61\x00\x05\x1c",4))return 0;
uint32_t target=0x1b90eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3f4u);
next=target;
slot=37;break;}
case 0x1b3f4: { next=0x1b3fa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=38;break;}
case 0x1b3fa: { next=0x1b400;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b400u);
next=target;
slot=39;break;}
case 0x1b400: { next=0x1b404;
if(memcmp(g_rom+pc,"\x61\x00\x03\xbc",4))return 0;
uint32_t target=0x1b7beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b404u);
next=target;
slot=40;break;}
case 0x1b404: { next=0x1b408;
if(memcmp(g_rom+pc,"\x2b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (78)),(uint32_t)(value));
render_nz(value,4);
slot=41;break;}
case 0x1b408: { next=0x1b40a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x1b40a: { next=0x1b40e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=43;break;}
case 0x1b40e: { next=0x1b410;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=44;break;}
case 0x1b410: { next=0x1b416;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b416u);
next=target;
slot=45;break;}
case 0x1b416: { next=0x1b41c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b41cu);
next=target;
slot=46;break;}
case 0x1b41c: { next=0x1b41e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=47;break;}
case 0x1b41e: { next=0x1b424;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x02",6))return 0;
uint32_t value=0x102u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=48;break;}
case 0x1b424: { next=0x1b428;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b434u;
slot=49;break;}
case 0x1b428: { next=0x1b42a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=50;break;}
case 0x1b42a: { next=0x1b42e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=51;break;}
case 0x1b42e: { next=0x1b434;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xf8",6))return 0;
next=0x1bff8u;
slot=52;break;}
case 0x1b434: { next=0x1b43a;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x16",6))return 0;
uint32_t value=m68k_read16(0xfff516u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=53;break;}
case 0x1b43a: { next=0x1b43e;
if(memcmp(g_rom+pc,"\x66\x00\x00\xe6",4))return 0;
next=((g_cpu.SR&4)==0)?0x1b522u:next;
slot=54;break;}
case 0x1b43e: { next=0x1b442;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=55;break;}
case 0x1b442: { next=0x1b446;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=56;break;}
case 0x1b446: { next=0x1b448;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=57;break;}
case 0x1b448: { next=0x1b44e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b44eu);
next=target;
slot=58;break;}
case 0x1b44e: { next=0x1b450;
if(memcmp(g_rom+pc,"\x64\x08",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b458u:next;
slot=59;break;}
case 0x1b458: { next=0x1b45c;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=60;break;}
case 0x1b45c: { next=0x1b460;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b46cu;
slot=61;break;}
case 0x1b460: { next=0x1b462;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=62;break;}
case 0x1b462: { next=0x1b466;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=63;break;}
case 0x1b466: { next=0x1b46c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb7\x7e",6))return 0;
next=0x1b77eu;
slot=64;break;}
case 0x1b46c: { next=0x1b470;
if(memcmp(g_rom+pc,"\x64\x00\x00\xb4",4))return 0;
next=((g_cpu.SR&1)==0)?0x1b522u:next;
slot=65;break;}
case 0x1b522: { next=0x1b528;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=66;break;}
case 0x1b528: { next=0x1b52e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b52eu);
next=target;
slot=67;break;}
case 0x1b52e: { next=0x1b532;
if(memcmp(g_rom+pc,"\x60\x00\xfe\x1e",4))return 0;
next=(1)?0x1b34eu:next;
slot=68;break;}
case 0x1b5e8: { next=0x1b5ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b5eeu);
next=target;
slot=69;break;}
case 0x1b5ee: { next=0x1b5f2;
if(memcmp(g_rom+pc,"\x65\x00\x00\x8e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1b67eu:next;
slot=70;break;}
case 0x1b5f2: { next=0x1b5f6;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=71;break;}
case 0x1b5f6: { next=0x1b5fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b5fcu);
next=target;
slot=72;break;}
case 0x1b5fc: { next=0x1b600;
if(memcmp(g_rom+pc,"\x65\x00\x00\x80",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1b67eu:next;
slot=73;break;}
case 0x1b600: { next=0x1b606;
if(memcmp(g_rom+pc,"\x22\x39\x00\xff\x02\xa6",6))return 0;
uint32_t value=m68k_read32(0xff02a6u);
g_cpu.D[1]=value;
render_nz(value,4);
slot=74;break;}
case 0x1b606: { next=0x1b60a;
if(memcmp(g_rom+pc,"\x08\x01\x00\x0d",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<13))?0:4);
slot=75;break;}
case 0x1b60a: { next=0x1b60c;
if(memcmp(g_rom+pc,"\x66\x72",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b67eu:next;
slot=76;break;}
case 0x1b60c: { next=0x1b610;
if(memcmp(g_rom+pc,"\x30\x36\x08\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (38)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=77;break;}
case 0x1b610: { next=0x1b614;
if(memcmp(g_rom+pc,"\x08\x00\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=78;break;}
case 0x1b614: { next=0x1b616;
if(memcmp(g_rom+pc,"\x66\x68",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b67eu:next;
slot=79;break;}
case 0x1b616: { next=0x1b61c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b61cu);
next=target;
slot=80;break;}
case 0x1b61c: { next=0x1b61e;
if(memcmp(g_rom+pc,"\x65\x60",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1b67eu:next;
slot=81;break;}
case 0x1b61e: { next=0x1b622;
if(memcmp(g_rom+pc,"\x61\x00\x01\x34",4))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b622u);
next=target;
slot=82;break;}
case 0x1b622: { next=0x1b628;
if(memcmp(g_rom+pc,"\xb6\xb9\x00\xff\xc4\xa0",6))return 0;
uint32_t b=m68k_read32(0xffc4a0u);
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=83;break;}
case 0x1b628: { next=0x1b62a;
if(memcmp(g_rom+pc,"\x62\x54",2))return 0;
next=((g_cpu.SR&5)==0)?0x1b67eu:next;
slot=84;break;}
case 0x1b67e: { next=0x1b682;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=85;break;}
case 0x1b682: { next=0x1b684;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=86;break;}
case 0x1b77e: { next=0x1b780;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=87;break;}
case 0x1b780: { next=0x1b786;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b786u);
next=target;
slot=88;break;}
case 0x1b786: { next=0x1b788;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=89;break;}
case 0x1b788: { next=0x1b78a;
if(memcmp(g_rom+pc,"\x6b\x06",2))return 0;
next=((g_cpu.SR&8)!=0)?0x1b790u:next;
slot=90;break;}
case 0x1b78a: { next=0x1b790;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb3\xc4",6))return 0;
uint32_t target=0x1b3c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b790u);
next=target;
slot=91;break;}
case 0x1b790: { next=0x1b792;
if(memcmp(g_rom+pc,"\x61\x2c",2))return 0;
uint32_t target=0x1b7beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b792u);
next=target;
slot=92;break;}
case 0x1b792: { next=0x1b796;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x4e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (78)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=93;break;}
case 0x1b796: { next=0x1b798;
if(memcmp(g_rom+pc,"\xb2\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=94;break;}
case 0x1b798: { next=0x1b79a;
if(memcmp(g_rom+pc,"\x66\x0e",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b7a8u:next;
slot=95;break;}
case 0x1b79a: { next=0x1b79c;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=96;break;}
case 0x1b79c: { next=0x1b79e;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=97;break;}
case 0x1b79e: { next=0x1b7a2;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x1b77eu:next;
slot=98;break;}
case 0x1b7a2: { next=0x1b7a6;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=99;break;}
case 0x1b7a6: { next=0x1b7a8;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x1b7aeu:next;
slot=100;break;}
case 0x1b7ae: { next=0x1b7b0;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=101;break;}
case 0x1b7b0: { next=0x1b7b2;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=102;break;}
case 0x1b7b2: { next=0x1b7b8;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=103;break;}
case 0x1b7b8: { next=0x1b7ba;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=104;break;}
case 0x1b7ba: { next=0x1b7be;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=105;break;}
case 0x1b7be: { next=0x1b7c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xef\xa4",6))return 0;
uint32_t target=0x1efa4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b7c4u);
next=target;
slot=106;break;}
case 0x1b7c4: { next=0x1b7ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xef\x7c",6))return 0;
next=0x1ef7cu;
slot=107;break;}
case 0x1b7ca: { next=0x1b7ce;
if(memcmp(g_rom+pc,"\x61\x00\x00\xe4",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b7ceu);
next=target;
slot=108;break;}
case 0x1b7ce: { next=0x1b7d2;
if(memcmp(g_rom+pc,"\x61\x00\x01\xa6",4))return 0;
uint32_t target=0x1b976u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b7d2u);
next=target;
slot=109;break;}
case 0x1b7d2: { next=0x1b7d4;
if(memcmp(g_rom+pc,"\x65\x1a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1b7eeu:next;
slot=110;break;}
case 0x1b7d4: { next=0x1b7da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x26",6))return 0;
uint32_t target=0x1b726u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b7dau);
next=target;
slot=111;break;}
case 0x1b7da: { next=0x1b7de;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b7eau;
slot=112;break;}
case 0x1b7de: { next=0x1b7e0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=113;break;}
case 0x1b7e0: { next=0x1b7e4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=114;break;}
case 0x1b7e4: { next=0x1b7ea;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xfe",6))return 0;
next=0x1e5feu;
slot=115;break;}
case 0x1ba42: { next=0x1ba44;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=116;break;}
case 0x1ba44: { next=0x1ba4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ba4au);
next=target;
slot=117;break;}
case 0x1ba4a: { next=0x1ba4e;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=118;break;}
case 0x1ba4e: { next=0x1ba52;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0e",4))return 0;
uint32_t b=0xeu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=119;break;}
case 0x1ba52: { next=0x1ba56;
if(memcmp(g_rom+pc,"\x66\x00\x00\x24",4))return 0;
next=((g_cpu.SR&4)==0)?0x1ba78u:next;
slot=120;break;}
case 0x1ba56: { next=0x1ba5c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ba5cu);
next=target;
slot=121;break;}
case 0x1ba5c: { next=0x1ba60;
if(memcmp(g_rom+pc,"\x64\x00\x00\x1a",4))return 0;
next=((g_cpu.SR&1)==0)?0x1ba78u:next;
slot=122;break;}
case 0x1ba60: { next=0x1ba62;
if(memcmp(g_rom+pc,"\x72\x42",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x42;
render_nz(g_cpu.D[1],4);
slot=123;break;}
case 0x1ba62: { next=0x1ba6c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xba\x7a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1ba7au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=124;break;}
case 0x1ba6c: { next=0x1ba72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ba72u);
next=target;
slot=125;break;}
case 0x1ba72: { next=0x1ba78;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x20\x08\x20",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (32)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (32)),(uint32_t)(value));
render_nz(value,4);
slot=126;break;}
case 0x1ba78: { next=0x1ba7a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=127;break;}
case 0x1ba7a: { next=0x1ba7c;
if(memcmp(g_rom+pc,"\x70\x2d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2d;
render_nz(g_cpu.D[0],4);
slot=128;break;}
case 0x1ba7c: { next=0x1ba82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ba82u);
next=target;
slot=129;break;}
case 0x1ba82: { next=0x1ba88;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x70\x10",6))return 0;
uint32_t value=0x7010u & 0xffffffffu;
g_cpu.A[1]=value;
slot=130;break;}
case 0x1ba88: { next=0x1ba8e;
if(memcmp(g_rom+pc,"\xbb\xf9\x00\xff\xf2\x20",6))return 0;
uint32_t raw=m68k_read32(0xfff220u);
uint32_t b=raw;
uint32_t a=g_cpu.A[5];
render_arith(a,b,a-b,4,0,1);
slot=131;break;}
case 0x1ba8e: { next=0x1ba92;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1baa2u:next;
slot=132;break;}
case 0x1baa2: { next=0x1baaa;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=133;break;}
case 0x1baaa: { next=0x1baae;
if(memcmp(g_rom+pc,"\x66\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)==0)?0x1bab4u:next;
slot=134;break;}
case 0x1bab4: { next=0x1baba;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[3]=value;
slot=135;break;}
case 0x1baba: { next=0x1babc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=136;break;}
case 0x1babc: { next=0x1bac2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1bac2u);
next=target;
slot=137;break;}
case 0x1bac2: { next=0x1bac6;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (32)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=138;break;}
case 0x1bac6: { next=0x1baca;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=139;break;}
case 0x1baca: { next=0x1bacc;
if(memcmp(g_rom+pc,"\x2e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=140;break;}
case 0x1bacc: { next=0x1bace;
if(memcmp(g_rom+pc,"\xc0\x87",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=141;break;}
case 0x1bace: { next=0x1bad0;
if(memcmp(g_rom+pc,"\xb3\xc0",2))return 0;
uint32_t raw=g_cpu.D[0] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[1];
render_arith(a,b,a-b,4,0,1);
slot=142;break;}
case 0x1bad0: { next=0x1bad4;
if(memcmp(g_rom+pc,"\x67\x00\x00\x10",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1bae2u:next;
slot=143;break;}
case 0x1bad4: { next=0x1bad6;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=144;break;}
case 0x1bad6: { next=0x1bad8;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=145;break;}
case 0x1bad8: { next=0x1badc;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe0",4))return 0;
next=((g_cpu.SR&4)==0)?0x1babau:next;
slot=146;break;}
case 0x1badc: { next=0x1bae2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=147;break;}
case 0x1cee4: { next=0x1ceee;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xd9\x82\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1d982u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=148;break;}
case 0x1ceee: { next=0x1cef2;
if(memcmp(g_rom+pc,"\x60\x00\x4a\xb4",4))return 0;
next=(1)?0x219a4u:next;
slot=149;break;}
case 0x1cef2: { next=0x1cefc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xd9\xae\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1d9aeu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=150;break;}
case 0x1cefc: { next=0x1cf00;
if(memcmp(g_rom+pc,"\x60\x00\x4a\xa6",4))return 0;
next=(1)?0x219a4u:next;
slot=151;break;}
case 0x1cf36: { next=0x1cf40;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xda\x06\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1da06u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=152;break;}
case 0x1cf40: { next=0x1cf44;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x62",4))return 0;
next=(1)?0x219a4u:next;
slot=153;break;}
case 0x1cf52: { next=0x1cf5c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xda\xb2\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1dab2u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=154;break;}
case 0x1cf5c: { next=0x1cf60;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x46",4))return 0;
next=(1)?0x219a4u:next;
slot=155;break;}
case 0x1cf60: { next=0x1cf6a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xda\x86\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1da86u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=156;break;}
case 0x1cf6a: { next=0x1cf6e;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x38",4))return 0;
next=(1)?0x219a4u:next;
slot=157;break;}
case 0x1cf7c: { next=0x1cf86;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf6\x7c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f67cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=158;break;}
case 0x1cf86: { next=0x1cf8a;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x1c",4))return 0;
next=(1)?0x219a4u:next;
slot=159;break;}
case 0x1cf8a: { next=0x1cf94;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf6\xd0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f6d0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=160;break;}
case 0x1cf94: { next=0x1cf98;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x0e",4))return 0;
next=(1)?0x219a4u:next;
slot=161;break;}
case 0x1cfa6: { next=0x1cfb0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf7\x50\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f750u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=162;break;}
case 0x1cfb0: { next=0x1cfb4;
if(memcmp(g_rom+pc,"\x60\x00\x49\xf2",4))return 0;
next=(1)?0x219a4u:next;
slot=163;break;}
case 0x1cfd0: { next=0x1cfd6;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=164;break;}
case 0x1cfd6: { next=0x1cfda;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1cfeau:next;
slot=165;break;}
case 0x1cfda: { next=0x1cfe2;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=166;break;}
case 0x1cfe2: { next=0x1cfe6;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1cff6u:next;
slot=167;break;}
case 0x1cfe6: { next=0x1cfea;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2e",4))return 0;
next=(1)?0x1d016u:next;
slot=168;break;}
case 0x1d016: { next=0x1d020;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf7\xfc\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f7fcu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=169;break;}
case 0x1d020: { next=0x1d024;
if(memcmp(g_rom+pc,"\x60\x00\x49\x82",4))return 0;
next=(1)?0x219a4u:next;
slot=170;break;}
case 0x1d024: { next=0x1d028;
if(memcmp(g_rom+pc,"\x61\x00\x11\x36",4))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d028u);
next=target;
slot=171;break;}
case 0x1d028: { next=0x1d032;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf8\x50\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f850u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=172;break;}
case 0x1d032: { next=0x1d036;
if(memcmp(g_rom+pc,"\x60\x00\x49\x70",4))return 0;
next=(1)?0x219a4u:next;
slot=173;break;}
case 0x1d05a: { next=0x1d064;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf9\x74\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f974u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=174;break;}
case 0x1d064: { next=0x1d068;
if(memcmp(g_rom+pc,"\x60\x00\x49\x3e",4))return 0;
next=(1)?0x219a4u:next;
slot=175;break;}
case 0x1d228: { next=0x1d232;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfe\x04\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fe04u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=176;break;}
case 0x1d232: { next=0x1d236;
if(memcmp(g_rom+pc,"\x60\x00\x47\x70",4))return 0;
next=(1)?0x219a4u:next;
slot=177;break;}
case 0x1d236: { next=0x1d240;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfe\x58\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fe58u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=178;break;}
case 0x1d240: { next=0x1d244;
if(memcmp(g_rom+pc,"\x60\x00\x47\x62",4))return 0;
next=(1)?0x219a4u:next;
slot=179;break;}
case 0x1d244: { next=0x1d24e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfe\xd4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fed4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=180;break;}
case 0x1d24e: { next=0x1d252;
if(memcmp(g_rom+pc,"\x60\x00\x47\x54",4))return 0;
next=(1)?0x219a4u:next;
slot=181;break;}
case 0x1d26e: { next=0x1d278;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfb\x68\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fb68u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=182;break;}
case 0x1d278: { next=0x1d27c;
if(memcmp(g_rom+pc,"\x60\x00\x47\x2a",4))return 0;
next=(1)?0x219a4u:next;
slot=183;break;}
case 0x1d27c: { next=0x1d286;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfa\x6c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fa6cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=184;break;}
case 0x1d286: { next=0x1d28a;
if(memcmp(g_rom+pc,"\x60\x00\x47\x1c",4))return 0;
next=(1)?0x219a4u:next;
slot=185;break;}
case 0x1d28a: { next=0x1d294;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfa\xc0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fac0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=186;break;}
case 0x1d294: { next=0x1d298;
if(memcmp(g_rom+pc,"\x60\x00\x47\x0e",4))return 0;
next=(1)?0x219a4u:next;
slot=187;break;}
case 0x1d298: { next=0x1d2a2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfb\xbc\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fbbcu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=188;break;}
case 0x1d2a2: { next=0x1d2a6;
if(memcmp(g_rom+pc,"\x60\x00\x47\x00",4))return 0;
next=(1)?0x219a4u:next;
slot=189;break;}
case 0x1d2a6: { next=0x1d2b0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfb\xe8\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fbe8u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=190;break;}
case 0x1d2b0: { next=0x1d2b4;
if(memcmp(g_rom+pc,"\x60\x00\x46\xf2",4))return 0;
next=(1)?0x219a4u:next;
slot=191;break;}
case 0x1d2b4: { next=0x1d2be;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfc\x3c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fc3cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=192;break;}
case 0x1d2be: { next=0x1d2c2;
if(memcmp(g_rom+pc,"\x60\x00\x46\xe4",4))return 0;
next=(1)?0x219a4u:next;
slot=193;break;}
case 0x1d2de: { next=0x1d2e8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xfd\x88\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1fd88u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=194;break;}
case 0x1d2e8: { next=0x1d2ec;
if(memcmp(g_rom+pc,"\x60\x00\x46\xba",4))return 0;
next=(1)?0x219a4u:next;
slot=195;break;}
case 0x1d378: { next=0x1d382;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x15\xe4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x215e4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=196;break;}
case 0x1d382: { next=0x1d386;
if(memcmp(g_rom+pc,"\x60\x00\x46\x20",4))return 0;
next=(1)?0x219a4u:next;
slot=197;break;}
case 0x1d386: { next=0x1d390;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x16\x3c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2163cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=198;break;}
case 0x1d390: { next=0x1d394;
if(memcmp(g_rom+pc,"\x60\x00\x46\x12",4))return 0;
next=(1)?0x219a4u:next;
slot=199;break;}
case 0x1d394: { next=0x1d39e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x15\x90\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21590u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=200;break;}
case 0x1d39e: { next=0x1d3a2;
if(memcmp(g_rom+pc,"\x60\x00\x46\x04",4))return 0;
next=(1)?0x219a4u:next;
slot=201;break;}
case 0x1d3b0: { next=0x1d3ba;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc5\x58\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c558u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=202;break;}
case 0x1d3ba: { next=0x1d3be;
if(memcmp(g_rom+pc,"\x60\x00\x45\xe8",4))return 0;
next=(1)?0x219a4u:next;
slot=203;break;}
case 0x1d3be: { next=0x1d3c4;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=204;break;}
case 0x1d3c4: { next=0x1d3c8;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1d3d8u:next;
slot=205;break;}
case 0x1d3d8: { next=0x1d3e0;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=206;break;}
case 0x1d3e0: { next=0x1d3e4;
if(memcmp(g_rom+pc,"\x66\x00\x00\x10",4))return 0;
next=((g_cpu.SR&4)==0)?0x1d3f2u:next;
slot=207;break;}
case 0x1d3f2: { next=0x1d3fc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc5\x84\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c584u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=208;break;}
case 0x1d3fc: { next=0x1d400;
if(memcmp(g_rom+pc,"\x60\x00\x45\xa6",4))return 0;
next=(1)?0x219a4u:next;
slot=209;break;}
case 0x1d40e: { next=0x1d418;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc7\x24\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c724u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=210;break;}
case 0x1d418: { next=0x1d41c;
if(memcmp(g_rom+pc,"\x60\x00\x45\x8a",4))return 0;
next=(1)?0x219a4u:next;
slot=211;break;}
case 0x1d462: { next=0x1d468;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x40",6))return 0;
uint32_t value=0x2040u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=212;break;}
case 0x1d468: { next=0x1d46c;
if(memcmp(g_rom+pc,"\x61\x00\x11\x32",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d46cu);
next=target;
slot=213;break;}
case 0x1d46c: { next=0x1d470;
if(memcmp(g_rom+pc,"\x64\x00\x4a\x46",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=214;break;}
case 0x1d476: { next=0x1d47c;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=215;break;}
case 0x1d47c: { next=0x1d480;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1d490u:next;
slot=216;break;}
case 0x1d480: { next=0x1d488;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=217;break;}
case 0x1d488: { next=0x1d48c;
if(memcmp(g_rom+pc,"\x67\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1d49cu:next;
slot=218;break;}
case 0x1d49c: { next=0x1d4a0;
if(memcmp(g_rom+pc,"\x61\x00\xff\xc4",4))return 0;
uint32_t target=0x1d462u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d4a0u);
next=target;
slot=219;break;}
case 0x1d4a0: { next=0x1d4a2;
if(memcmp(g_rom+pc,"\x65\x30",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d4d2u:next;
slot=220;break;}
case 0x1d4a2: { next=0x1d4ac;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc8\xc0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c8c0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=221;break;}
case 0x1d4ac: { next=0x1d4b0;
if(memcmp(g_rom+pc,"\x60\x00\x44\xf6",4))return 0;
next=(1)?0x219a4u:next;
slot=222;break;}
case 0x1d4c4: { next=0x1d4ce;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc9\x64\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c964u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=223;break;}
case 0x1d4ce: { next=0x1d4d2;
if(memcmp(g_rom+pc,"\x60\x00\x44\xd4",4))return 0;
next=(1)?0x219a4u:next;
slot=224;break;}
case 0x1d4ee: { next=0x1d4f8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x17\x7e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2177eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=225;break;}
case 0x1d4f8: { next=0x1d4fc;
if(memcmp(g_rom+pc,"\x60\x00\x44\xaa",4))return 0;
next=(1)?0x219a4u:next;
slot=226;break;}
case 0x1d526: { next=0x1d52a;
if(memcmp(g_rom+pc,"\x60\x00\x19\xac",4))return 0;
next=(1)?0x1eed4u:next;
slot=227;break;}
case 0x1d52a: { next=0x1d534;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x18\xc6\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x218c6u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=228;break;}
case 0x1d534: { next=0x1d538;
if(memcmp(g_rom+pc,"\x60\x00\x44\x6e",4))return 0;
next=(1)?0x219a4u:next;
slot=229;break;}
case 0x1d538: { next=0x1d542;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x16\x68\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21668u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=230;break;}
case 0x1d542: { next=0x1d546;
if(memcmp(g_rom+pc,"\x60\x00\x44\x60",4))return 0;
next=(1)?0x219a4u:next;
slot=231;break;}
case 0x1d570: { next=0x1d57a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x01\x7a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2017au & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=232;break;}
case 0x1d57a: { next=0x1d57e;
if(memcmp(g_rom+pc,"\x60\x00\x44\x28",4))return 0;
next=(1)?0x219a4u:next;
slot=233;break;}
case 0x1d58c: { next=0x1d596;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x01\xfa\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x201fau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=234;break;}
case 0x1d596: { next=0x1d59a;
if(memcmp(g_rom+pc,"\x60\x00\x44\x0c",4))return 0;
next=(1)?0x219a4u:next;
slot=235;break;}
case 0x1d608: { next=0x1d612;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x19\x6e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2196eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=236;break;}
case 0x1d612: { next=0x1d616;
if(memcmp(g_rom+pc,"\x60\x00\x43\x90",4))return 0;
next=(1)?0x219a4u:next;
slot=237;break;}
case 0x1d616: { next=0x1d620;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x18\xf2\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x218f2u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=238;break;}
case 0x1d620: { next=0x1d624;
if(memcmp(g_rom+pc,"\x60\x00\x43\x82",4))return 0;
next=(1)?0x219a4u:next;
slot=239;break;}
case 0x1d624: { next=0x1d62e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x04\xa8\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x204a8u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=240;break;}
case 0x1d62e: { next=0x1d632;
if(memcmp(g_rom+pc,"\x60\x00\x43\x74",4))return 0;
next=(1)?0x219a4u:next;
slot=241;break;}
case 0x1d64e: { next=0x1d658;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0e\x96\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20e96u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=242;break;}
case 0x1d658: { next=0x1d65c;
if(memcmp(g_rom+pc,"\x60\x00\x43\x4a",4))return 0;
next=(1)?0x219a4u:next;
slot=243;break;}
case 0x1d66a: { next=0x1d670;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=244;break;}
case 0x1d670: { next=0x1d676;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x7a",6))return 0;
uint32_t value=0x1f47au & 0xffffffffu;
g_cpu.A[3]=value;
slot=245;break;}
case 0x1d676: { next=0x1d67a;
if(memcmp(g_rom+pc,"\x61\x00\x18\x86",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d67au);
next=target;
slot=246;break;}
case 0x1d67a: { next=0x1d67e;
if(memcmp(g_rom+pc,"\x64\x00\x18\x58",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=247;break;}
case 0x1d69c: { next=0x1d6a6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0d\xc2\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20dc2u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=248;break;}
case 0x1d6a6: { next=0x1d6aa;
if(memcmp(g_rom+pc,"\x60\x00\x42\xfc",4))return 0;
next=(1)?0x219a4u:next;
slot=249;break;}
case 0x1d6aa: { next=0x1d6ac;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=250;break;}
case 0x1d6ac: { next=0x1d6b2;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\xae",6))return 0;
uint32_t value=0x1f4aeu & 0xffffffffu;
g_cpu.A[3]=value;
slot=251;break;}
case 0x1d6b2: { next=0x1d6b6;
if(memcmp(g_rom+pc,"\x61\x00\x18\x4a",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d6b6u);
next=target;
slot=252;break;}
case 0x1d6b6: { next=0x1d6b8;
if(memcmp(g_rom+pc,"\x64\x0e",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d6c6u:next;
slot=253;break;}
case 0x1d6c6: { next=0x1d6c8;
if(memcmp(g_rom+pc,"\x61\x3a",2))return 0;
uint32_t target=0x1d702u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d6c8u);
next=target;
slot=254;break;}
case 0x1d6c8: { next=0x1d6cc;
if(memcmp(g_rom+pc,"\x64\x00\x18\x0a",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=255;break;}
case 0x1d702: { next=0x1d708;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=256;break;}
case 0x1d708: { next=0x1d70c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1d71cu:next;
slot=257;break;}
case 0x1d70c: { next=0x1d714;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=258;break;}
case 0x1d714: { next=0x1d718;
if(memcmp(g_rom+pc,"\x67\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1d728u:next;
slot=259;break;}
case 0x1d728: { next=0x1d72a;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=260;break;}
case 0x1d72a: { next=0x1d72e;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x70",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d72eu);
next=target;
slot=261;break;}
case 0x1d72e: { next=0x1d732;
if(memcmp(g_rom+pc,"\x64\x00\x47\x84",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=262;break;}
case 0x1d798: { next=0x1d7a2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x08\x96\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20896u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=263;break;}
case 0x1d7a2: { next=0x1d7a6;
if(memcmp(g_rom+pc,"\x60\x00\x42\x00",4))return 0;
next=(1)?0x219a4u:next;
slot=264;break;}
case 0x1d7e0: { next=0x1d7e6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=265;break;}
case 0x1d7e6: { next=0x1d7ec;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\xf8",6))return 0;
uint32_t value=0x1f3f8u & 0xffffffffu;
g_cpu.A[3]=value;
slot=266;break;}
case 0x1d7ec: { next=0x1d7f0;
if(memcmp(g_rom+pc,"\x61\x00\x17\x10",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d7f0u);
next=target;
slot=267;break;}
case 0x1d7f0: { next=0x1d7f4;
if(memcmp(g_rom+pc,"\x64\x00\x16\xe2",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=268;break;}
case 0x1d80c: { next=0x1d816;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x07\xd4\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x207d4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=269;break;}
case 0x1d816: { next=0x1d81a;
if(memcmp(g_rom+pc,"\x60\x00\x41\x8c",4))return 0;
next=(1)?0x219a4u:next;
slot=270;break;}
case 0x1d844: { next=0x1d84e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x14\x0c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2140cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=271;break;}
case 0x1d84e: { next=0x1d852;
if(memcmp(g_rom+pc,"\x60\x00\x41\x54",4))return 0;
next=(1)?0x219a4u:next;
slot=272;break;}
case 0x1d882: { next=0x1d884;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=273;break;}
case 0x1d884: { next=0x1d88a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf5\x64",6))return 0;
uint32_t value=0x1f564u & 0xffffffffu;
g_cpu.A[3]=value;
slot=274;break;}
case 0x1d88a: { next=0x1d88e;
if(memcmp(g_rom+pc,"\x61\x00\x16\x72",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d88eu);
next=target;
slot=275;break;}
case 0x1d88e: { next=0x1d892;
if(memcmp(g_rom+pc,"\x64\x00\x16\x44",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=276;break;}
case 0x1d8aa: { next=0x1d8b0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=277;break;}
case 0x1d8b0: { next=0x1d8b6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf5\x4a",6))return 0;
uint32_t value=0x1f54au & 0xffffffffu;
g_cpu.A[3]=value;
slot=278;break;}
case 0x1d8b6: { next=0x1d8ba;
if(memcmp(g_rom+pc,"\x61\x00\x16\x46",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d8bau);
next=target;
slot=279;break;}
case 0x1d8ba: { next=0x1d8be;
if(memcmp(g_rom+pc,"\x64\x00\x16\x18",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=280;break;}
case 0x1de2a: { next=0x1de34;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0f\xea\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20feau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=281;break;}
case 0x1de34: { next=0x1de38;
if(memcmp(g_rom+pc,"\x60\x00\x3b\x6e",4))return 0;
next=(1)?0x219a4u:next;
slot=282;break;}
case 0x1de38: { next=0x1de3e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x60",6))return 0;
uint32_t value=0x4060u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=283;break;}
case 0x1de3e: { next=0x1de44;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x46",6))return 0;
uint32_t value=0x1f446u & 0xffffffffu;
g_cpu.A[3]=value;
slot=284;break;}
case 0x1de44: { next=0x1de48;
if(memcmp(g_rom+pc,"\x61\x00\x10\xb8",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1de48u);
next=target;
slot=285;break;}
case 0x1de48: { next=0x1de4a;
if(memcmp(g_rom+pc,"\x64\x22",2))return 0;
next=((g_cpu.SR&1)==0)?0x1de6cu:next;
slot=286;break;}
case 0x1de6c: { next=0x1de72;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x20",6))return 0;
uint32_t value=0x4020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=287;break;}
case 0x1de72: { next=0x1de78;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x60",6))return 0;
uint32_t value=0x1f460u & 0xffffffffu;
g_cpu.A[3]=value;
slot=288;break;}
case 0x1de78: { next=0x1de7c;
if(memcmp(g_rom+pc,"\x61\x00\x10\x84",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1de7cu);
next=target;
slot=289;break;}
case 0x1de7c: { next=0x1de80;
if(memcmp(g_rom+pc,"\x64\x00\x10\x56",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=290;break;}
case 0x1de8e: { next=0x1de98;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0e\xee\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20eeeu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=291;break;}
case 0x1de98: { next=0x1de9c;
if(memcmp(g_rom+pc,"\x60\x00\x3b\x0a",4))return 0;
next=(1)?0x219a4u:next;
slot=292;break;}
case 0x1de9c: { next=0x1dea2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x20",6))return 0;
uint32_t value=0x1020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=293;break;}
case 0x1dea2: { next=0x1dea8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x2c",6))return 0;
uint32_t value=0x1f42cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=294;break;}
case 0x1dea8: { next=0x1deac;
if(memcmp(g_rom+pc,"\x61\x00\x10\x54",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1deacu);
next=target;
slot=295;break;}
case 0x1deac: { next=0x1deb0;
if(memcmp(g_rom+pc,"\x64\x00\x10\x26",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=296;break;}
case 0x1df48: { next=0x1df52;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x04\x54\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20454u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=297;break;}
case 0x1df52: { next=0x1df56;
if(memcmp(g_rom+pc,"\x60\x00\x3a\x50",4))return 0;
next=(1)?0x219a4u:next;
slot=298;break;}
case 0x1df7e: { next=0x1df84;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=299;break;}
case 0x1df84: { next=0x1df88;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1df98u:next;
slot=300;break;}
case 0x1df98: { next=0x1dfa0;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=301;break;}
case 0x1dfa0: { next=0x1dfa4;
if(memcmp(g_rom+pc,"\x66\x00\x00\x10",4))return 0;
next=((g_cpu.SR&4)==0)?0x1dfb2u:next;
slot=302;break;}
case 0x1dfb2: { next=0x1dfbc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x05\x28\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20528u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=303;break;}
case 0x1dfbc: { next=0x1dfc0;
if(memcmp(g_rom+pc,"\x60\x00\x39\xe6",4))return 0;
next=(1)?0x219a4u:next;
slot=304;break;}
case 0x1dfdc: { next=0x1dfe6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0d\x42\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20d42u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=305;break;}
case 0x1dfe6: { next=0x1dfea;
if(memcmp(g_rom+pc,"\x60\x00\x39\xbc",4))return 0;
next=(1)?0x219a4u:next;
slot=306;break;}
case 0x1dfea: { next=0x1dff4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0d\x16\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20d16u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=307;break;}
case 0x1dff4: { next=0x1dff8;
if(memcmp(g_rom+pc,"\x60\x00\x39\xae",4))return 0;
next=(1)?0x219a4u:next;
slot=308;break;}
case 0x1dff8: { next=0x1e002;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0c\x1a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20c1au & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=309;break;}
case 0x1e002: { next=0x1e006;
if(memcmp(g_rom+pc,"\x60\x00\x39\xa0",4))return 0;
next=(1)?0x219a4u:next;
slot=310;break;}
case 0x1e024: { next=0x1e02e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0d\x6e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20d6eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=311;break;}
case 0x1e02e: { next=0x1e032;
if(memcmp(g_rom+pc,"\x60\x00\x39\x74",4))return 0;
next=(1)?0x219a4u:next;
slot=312;break;}
case 0x1e04e: { next=0x1e058;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf8\xcc\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f8ccu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=313;break;}
case 0x1e058: { next=0x1e05c;
if(memcmp(g_rom+pc,"\x60\x00\x39\x4a",4))return 0;
next=(1)?0x219a4u:next;
slot=314;break;}
case 0x1e05c: { next=0x1e066;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x08\xea\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x208eau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=315;break;}
case 0x1e066: { next=0x1e06a;
if(memcmp(g_rom+pc,"\x60\x00\x39\x3c",4))return 0;
next=(1)?0x219a4u:next;
slot=316;break;}
case 0x1e06a: { next=0x1e06e;
if(memcmp(g_rom+pc,"\x61\x00\x00\xf0",4))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e06eu);
next=target;
slot=317;break;}
case 0x1e06e: { next=0x1e078;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x09\x3e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2093eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=318;break;}
case 0x1e078: { next=0x1e07c;
if(memcmp(g_rom+pc,"\x60\x00\x39\x2a",4))return 0;
next=(1)?0x219a4u:next;
slot=319;break;}
case 0x1e0bc: { next=0x1e0c6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0b\xc6\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20bc6u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=320;break;}
case 0x1e0c6: { next=0x1e0ca;
if(memcmp(g_rom+pc,"\x60\x00\x38\xdc",4))return 0;
next=(1)?0x219a4u:next;
slot=321;break;}
case 0x1e0ca: { next=0x1e0d0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=322;break;}
case 0x1e0d0: { next=0x1e0d6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\xc8",6))return 0;
uint32_t value=0x1f4c8u & 0xffffffffu;
g_cpu.A[3]=value;
slot=323;break;}
case 0x1e0d6: { next=0x1e0da;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x26",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e0dau);
next=target;
slot=324;break;}
case 0x1e0da: { next=0x1e0dc;
if(memcmp(g_rom+pc,"\x64\x0c",2))return 0;
next=((g_cpu.SR&1)==0)?0x1e0e8u:next;
slot=325;break;}
case 0x1e0e8: { next=0x1e0ee;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=326;break;}
case 0x1e0ee: { next=0x1e0f4;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\xe2",6))return 0;
uint32_t value=0x1f4e2u & 0xffffffffu;
g_cpu.A[3]=value;
slot=327;break;}
case 0x1e0f4: { next=0x1e0f8;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x08",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e0f8u);
next=target;
slot=328;break;}
case 0x1e0f8: { next=0x1e0fa;
if(memcmp(g_rom+pc,"\x64\x0c",2))return 0;
next=((g_cpu.SR&1)==0)?0x1e106u:next;
slot=329;break;}
case 0x1e106: { next=0x1e10c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=330;break;}
case 0x1e10c: { next=0x1e112;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\xfc",6))return 0;
uint32_t value=0x1f4fcu & 0xffffffffu;
g_cpu.A[3]=value;
slot=331;break;}
case 0x1e112: { next=0x1e116;
if(memcmp(g_rom+pc,"\x61\x00\x0d\xea",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e116u);
next=target;
slot=332;break;}
case 0x1e116: { next=0x1e11a;
if(memcmp(g_rom+pc,"\x64\x00\x0d\xbc",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=333;break;}
case 0x1e14c: { next=0x1e14e;
if(memcmp(g_rom+pc,"\x61\x0e",2))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e14eu);
next=target;
slot=334;break;}
case 0x1e14e: { next=0x1e158;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0a\xba\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20abau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=335;break;}
case 0x1e158: { next=0x1e15c;
if(memcmp(g_rom+pc,"\x60\x00\x38\x4a",4))return 0;
next=(1)?0x219a4u:next;
slot=336;break;}
case 0x1e15c: { next=0x1e162;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=337;break;}
case 0x1e162: { next=0x1e166;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1e176u:next;
slot=338;break;}
case 0x1e166: { next=0x1e16e;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=339;break;}
case 0x1e16e: { next=0x1e172;
if(memcmp(g_rom+pc,"\x67\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1e182u:next;
slot=340;break;}
case 0x1e182: { next=0x1e188;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x76",6))return 0;
uint32_t target=0x1b976u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e188u);
next=target;
slot=341;break;}
case 0x1e188: { next=0x1e18c;
if(memcmp(g_rom+pc,"\x64\x00\x3d\x2e",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb8u:next;
slot=342;break;}
case 0x1e1f4: { next=0x1e1fe;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x10\xc0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x210c0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=343;break;}
case 0x1e1fe: { next=0x1e202;
if(memcmp(g_rom+pc,"\x60\x00\x37\xa4",4))return 0;
next=(1)?0x219a4u:next;
slot=344;break;}
case 0x1e202: { next=0x1e20c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x11\x14\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21114u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=345;break;}
case 0x1e20c: { next=0x1e210;
if(memcmp(g_rom+pc,"\x60\x00\x37\x96",4))return 0;
next=(1)?0x219a4u:next;
slot=346;break;}
case 0x1e210: { next=0x1e21a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x11\x90\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21190u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=347;break;}
case 0x1e21a: { next=0x1e21e;
if(memcmp(g_rom+pc,"\x60\x00\x37\x88",4))return 0;
next=(1)?0x219a4u:next;
slot=348;break;}
case 0x1e23a: { next=0x1e244;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x06\x2c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2062cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=349;break;}
case 0x1e244: { next=0x1e248;
if(memcmp(g_rom+pc,"\x60\x00\x37\x5e",4))return 0;
next=(1)?0x219a4u:next;
slot=350;break;}
case 0x1e264: { next=0x1e26e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x06\xac\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x206acu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=351;break;}
case 0x1e26e: { next=0x1e272;
if(memcmp(g_rom+pc,"\x60\x00\x37\x34",4))return 0;
next=(1)?0x219a4u:next;
slot=352;break;}
case 0x1e272: { next=0x1e276;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=353;break;}
case 0x1e276: { next=0x1e27a;
if(memcmp(g_rom+pc,"\x20\x36\x08\x1c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (28)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=354;break;}
case 0x1e27a: { next=0x1e280;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x02\xf7\x0e",6))return 0;
uint32_t b=0x2f70eu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=355;break;}
case 0x1e280: { next=0x1e284;
if(memcmp(g_rom+pc,"\x66\x00\x0c\x52",4))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=356;break;}
case 0x1e326: { next=0x1e32c;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=357;break;}
case 0x1e32c: { next=0x1e330;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x1e340u:next;
slot=358;break;}
case 0x1e330: { next=0x1e338;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=359;break;}
case 0x1e338: { next=0x1e33c;
if(memcmp(g_rom+pc,"\x67\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1e34cu:next;
slot=360;break;}
case 0x1e34c: { next=0x1e352;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=361;break;}
case 0x1e352: { next=0x1e356;
if(memcmp(g_rom+pc,"\x61\x00\x02\x48",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e356u);
next=target;
slot=362;break;}
case 0x1e356: { next=0x1e35a;
if(memcmp(g_rom+pc,"\x64\x00\x0b\x7c",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=363;break;}
case 0x1e35a: { next=0x1e360;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e360u);
next=target;
slot=364;break;}
case 0x1e360: { next=0x1e366;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x07",6))return 0;
uint32_t b=0x607u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=365;break;}
case 0x1e366: { next=0x1e36a;
if(memcmp(g_rom+pc,"\x67\x00\x0b\x6c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=366;break;}
case 0x1e36a: { next=0x1e374;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x4a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1e74au & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=367;break;}
case 0x1e374: { next=0x1e37a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=368;break;}
case 0x1e37a: { next=0x1e380;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\xaa",6))return 0;
uint32_t value=0x1f3aau & 0xffffffffu;
g_cpu.A[3]=value;
slot=369;break;}
case 0x1e380: { next=0x1e384;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x7c",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e384u);
next=target;
slot=370;break;}
case 0x1e384: { next=0x1e386;
if(memcmp(g_rom+pc,"\x65\x78",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1e3feu:next;
slot=371;break;}
case 0x1e386: { next=0x1e390;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x50\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1e750u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=372;break;}
case 0x1e390: { next=0x1e396;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=373;break;}
case 0x1e396: { next=0x1e39c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x90",6))return 0;
uint32_t value=0x1f390u & 0xffffffffu;
g_cpu.A[3]=value;
slot=374;break;}
case 0x1e39c: { next=0x1e3a0;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x60",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e3a0u);
next=target;
slot=375;break;}
case 0x1e3a0: { next=0x1e3a4;
if(memcmp(g_rom+pc,"\x64\x00\x0b\x32",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=376;break;}
case 0x1e418: { next=0x1e41a;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=377;break;}
case 0x1e41a: { next=0x1e420;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x24",6))return 0;
uint32_t value=0x1f324u & 0xffffffffu;
g_cpu.A[3]=value;
slot=378;break;}
case 0x1e420: { next=0x1e424;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xdc",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e424u);
next=target;
slot=379;break;}
case 0x1e424: { next=0x1e426;
if(memcmp(g_rom+pc,"\x64\x28",2))return 0;
next=((g_cpu.SR&1)==0)?0x1e44eu:next;
slot=380;break;}
case 0x1e44e: { next=0x1e452;
if(memcmp(g_rom+pc,"\x60\x00\x0a\x84",4))return 0;
next=(1)?0x1eed4u:next;
slot=381;break;}
case 0x1e468: { next=0x1e46e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=382;break;}
case 0x1e46e: { next=0x1e474;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x5a",6))return 0;
uint32_t value=0x1f35au & 0xffffffffu;
g_cpu.A[3]=value;
slot=383;break;}
case 0x1e474: { next=0x1e478;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x88",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e478u);
next=target;
slot=384;break;}
case 0x1e478: { next=0x1e47c;
if(memcmp(g_rom+pc,"\x64\x00\x0a\x5a",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=385;break;}
case 0x1e59c: { next=0x1e59e;
if(memcmp(g_rom+pc,"\x61\x18",2))return 0;
uint32_t target=0x1e5b6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e59eu);
next=target;
slot=386;break;}
case 0x1e59e: { next=0x1e5a0;
if(memcmp(g_rom+pc,"\xb0\x82",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=387;break;}
case 0x1e5a0: { next=0x1e5a2;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x1e5a8u:next;
slot=388;break;}
case 0x1e5a2: { next=0x1e5a6;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=389;break;}
case 0x1e5a6: { next=0x1e5a8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=390;break;}
case 0x1e5a8: { next=0x1e5ac;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=391;break;}
case 0x1e5ac: { next=0x1e5ae;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=392;break;}
case 0x1e5ae: { next=0x1e5b0;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0x1e5b6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e5b0u);
next=target;
slot=393;break;}
case 0x1e5b0: { next=0x1e5b2;
if(memcmp(g_rom+pc,"\x46\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[0]=~value;
render_nz(~value,4);
slot=394;break;}
case 0x1e5b2: { next=0x1e5b4;
if(memcmp(g_rom+pc,"\xc4\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[2]=value;
render_nz(value,4);
slot=395;break;}
case 0x1e5b4: { next=0x1e5b6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=396;break;}
case 0x1e5b6: { next=0x1e5ba;
if(memcmp(g_rom+pc,"\x24\x2d\x00\x20",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (32)));
g_cpu.D[2]=value;
render_nz(value,4);
slot=397;break;}
case 0x1e5ba: { next=0x1e5be;
if(memcmp(g_rom+pc,"\x24\x36\x28\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[2] + (0)));
g_cpu.D[2]=value;
render_nz(value,4);
slot=398;break;}
case 0x1e5be: { next=0x1e5c4;
if(memcmp(g_rom+pc,"\x02\x82\x00\x00\xff\xf0",6))return 0;
uint32_t b=0xfff0u & 0xffffffffu;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[2]=value;
render_nz(value,4);
slot=399;break;}
case 0x1e5c4: { next=0x1e5c6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=400;break;}
case 0x1e5fe: { next=0x1e600;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=401;break;}
case 0x1e600: { next=0x1e602;
if(memcmp(g_rom+pc,"\x60\x36",2))return 0;
next=(1)?0x1e638u:next;
slot=402;break;}
case 0x1eed4: { next=0x1eeda;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=403;break;}
case 0x1eefe: { next=0x1ef02;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=404;break;}
case 0x1ef02: { next=0x1ef08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xe5\xae",6))return 0;
uint32_t target=0x1e5aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ef08u);
next=target;
slot=405;break;}
case 0x1ef08: { next=0x1ef0a;
if(memcmp(g_rom+pc,"\x66\x56",2))return 0;
next=((g_cpu.SR&4)==0)?0x1ef60u:next;
slot=406;break;}
case 0x1ef0a: { next=0x1ef0c;
if(memcmp(g_rom+pc,"\x3e\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=407;break;}
case 0x1ef0c: { next=0x1ef0e;
if(memcmp(g_rom+pc,"\x32\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=408;break;}
case 0x1ef0e: { next=0x1ef10;
if(memcmp(g_rom+pc,"\x67\x62",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1ef72u:next;
slot=409;break;}
case 0x1ef10: { next=0x1ef14;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x04",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
g_cpu.A[7]=base;
slot=410;break;}
case 0x1ef14: { next=0x1ef18;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.A[5]=value;
slot=411;break;}
case 0x1ef18: { next=0x1ef1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x70",6))return 0;
uint32_t target=0x29170u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ef1eu);
next=target;
slot=412;break;}
case 0x1ef1e: { next=0x1ef22;
if(memcmp(g_rom+pc,"\x4c\xdf\x20\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=413;break;}
case 0x1ef22: { next=0x1ef24;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=414;break;}
case 0x1ef24: { next=0x1ef26;
if(memcmp(g_rom+pc,"\x3e\x13",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=415;break;}
case 0x1ef26: { next=0x1ef2a;
if(memcmp(g_rom+pc,"\x0c\x47\x00\x06",4))return 0;
uint32_t b=0x6u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=416;break;}
case 0x1ef2a: { next=0x1ef2c;
if(memcmp(g_rom+pc,"\x6c\x04",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x1ef30u:next;
slot=417;break;}
case 0x1ef2c: { next=0x1ef2e;
if(memcmp(g_rom+pc,"\x61\x76",2))return 0;
uint32_t target=0x1efa4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ef2eu);
next=target;
slot=418;break;}
case 0x1ef2e: { next=0x1ef30;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x1ef36u:next;
slot=419;break;}
case 0x1ef30: { next=0x1ef36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xef\xc4",6))return 0;
uint32_t target=0x1efc4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ef36u);
next=target;
slot=420;break;}
case 0x1ef36: { next=0x1ef38;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=421;break;}
case 0x1ef38: { next=0x1ef3a;
if(memcmp(g_rom+pc,"\x65\x06",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1ef40u:next;
slot=422;break;}
case 0x1ef40: { next=0x1ef46;
if(memcmp(g_rom+pc,"\x34\x79\x00\xff\x9f\x70",6))return 0;
uint32_t value=m68k_read16(0xff9f70u);
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=423;break;}
case 0x1ef46: { next=0x1ef48;
if(memcmp(g_rom+pc,"\x3e\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=424;break;}
case 0x1ef48: { next=0x1ef4a;
if(memcmp(g_rom+pc,"\x30\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffu;
g_cpu.A[0]=(uint32_t)(int32_t)(int16_t)value;
slot=425;break;}
case 0x1ef4a: { next=0x1ef4c;
if(memcmp(g_rom+pc,"\x67\x1e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1ef6au:next;
slot=426;break;}
case 0x1ef4c: { next=0x1ef4e;
if(memcmp(g_rom+pc,"\x61\x2e",2))return 0;
uint32_t target=0x1ef7cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ef4eu);
next=target;
slot=427;break;}
case 0x1ef4e: { next=0x1ef50;
if(memcmp(g_rom+pc,"\x2e\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=428;break;}
case 0x1ef50: { next=0x1ef52;
if(memcmp(g_rom+pc,"\x48\x47",2))return 0;
uint32_t value=g_cpu.D[7];
g_cpu.D[7]=(value>>16)|(value<<16);
render_nz(g_cpu.D[7],4);
slot=429;break;}
case 0x1ef52: { next=0x1ef54;
if(memcmp(g_rom+pc,"\x42\x47",2))return 0;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=430;break;}
case 0x1ef54: { next=0x1ef56;
if(memcmp(g_rom+pc,"\x20\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[0]=value;
slot=431;break;}
case 0x1ef56: { next=0x1ef58;
if(memcmp(g_rom+pc,"\x2e\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=432;break;}
case 0x1ef58: { next=0x1ef5a;
if(memcmp(g_rom+pc,"\x42\x47",2))return 0;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=433;break;}
case 0x1ef5a: { next=0x1ef5c;
if(memcmp(g_rom+pc,"\xb1\xc7",2))return 0;
uint32_t raw=g_cpu.D[7] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=434;break;}
case 0x1ef5c: { next=0x1ef60;
if(memcmp(g_rom+pc,"\x67\x00\xff\xe8",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1ef46u:next;
slot=435;break;}
case 0x1ef60: { next=0x1ef64;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=436;break;}
case 0x1ef64: { next=0x1ef68;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=437;break;}
case 0x1ef68: { next=0x1ef6a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=438;break;}
case 0x1ef72: { next=0x1ef76;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=439;break;}
case 0x1ef76: { next=0x1ef7a;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=440;break;}
case 0x1ef7a: { next=0x1ef7c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=441;break;}
case 0x1ef7c: { next=0x1ef82;
if(memcmp(g_rom+pc,"\x59\xb9\x00\xff\xc4\xa0",6))return 0;
uint32_t b=0x4u & 0xffffffffu;
uint32_t a=m68k_read32(0xffc4a0u);
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
m68k_write32(0xffc4a0u,(uint32_t)(value));
slot=442;break;}
case 0x1ef82: { next=0x1ef88;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=443;break;}
case 0x1ef88: { next=0x1ef8a;
if(memcmp(g_rom+pc,"\xbe\x86",2))return 0;
uint32_t b=g_cpu.D[6] & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=444;break;}
case 0x1ef8a: { next=0x1ef8c;
if(memcmp(g_rom+pc,"\x62\x0a",2))return 0;
next=((g_cpu.SR&5)==0)?0x1ef96u:next;
slot=445;break;}
case 0x1ef8c: { next=0x1ef96;
if(memcmp(g_rom+pc,"\x06\xb9\x00\x00\x00\x50\x00\xff\xc4\xa0",10))return 0;
uint32_t b=0x50u & 0xffffffffu;
uint32_t a=m68k_read32(0xffc4a0u);
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32(0xffc4a0u,(uint32_t)(value));
slot=446;break;}
case 0x1ef96: { next=0x1ef9c;
if(memcmp(g_rom+pc,"\x2c\x79\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.A[6]=value;
slot=447;break;}
case 0x1ef9c: { next=0x1ef9e;
if(memcmp(g_rom+pc,"\x20\x16",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=448;break;}
case 0x1ef9e: { next=0x1efa2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=449;break;}
case 0x1efa2: { next=0x1efa4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=450;break;}
case 0x1efa4: { next=0x1efae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\xff\xf2\x36\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0xfff236u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=451;break;}
case 0x1efae: { next=0x1efb4;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=452;break;}
case 0x1efb4: { next=0x1efb6;
if(memcmp(g_rom+pc,"\xb1\xc0",2))return 0;
uint32_t raw=g_cpu.D[0] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=453;break;}
case 0x1efb6: { next=0x1efb8;
if(memcmp(g_rom+pc,"\x67\x2a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1efe2u:next;
slot=454;break;}
case 0x1efc4: { next=0x1efce;
if(memcmp(g_rom+pc,"\x23\xfc\x00\xff\xf2\x8a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0xfff28au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=455;break;}
case 0x1efce: { next=0x1efd4;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=456;break;}
case 0x1efd4: { next=0x1efd6;
if(memcmp(g_rom+pc,"\xb1\xc0",2))return 0;
uint32_t raw=g_cpu.D[0] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=457;break;}
case 0x1efd6: { next=0x1efd8;
if(memcmp(g_rom+pc,"\x67\x0a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1efe2u:next;
slot=458;break;}
case 0x1efe2: { next=0x1efe8;
if(memcmp(g_rom+pc,"\x2c\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.D[6]=value;
render_nz(value,4);
slot=459;break;}
case 0x1efe8: { next=0x1efec;
if(memcmp(g_rom+pc,"\x20\x36\x68\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[6] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=460;break;}
case 0x1efec: { next=0x1eff2;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=461;break;}
case 0x1eff2: { next=0x1eff4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=462;break;}
case 0x200f0: { next=0x200f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x76",6))return 0;
uint32_t target=0x1b976u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x200f6u);
next=target;
slot=463;break;}
case 0x200f6: { next=0x200fa;
if(memcmp(g_rom+pc,"\x64\x00\x1d\xbc",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=464;break;}
case 0x20258: { next=0x2025e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf0",6))return 0;
uint32_t value=0xfff5f0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=465;break;}
case 0x2025e: { next=0x20264;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20264u);
next=target;
slot=466;break;}
case 0x20264: { next=0x20268;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=467;break;}
case 0x20268: { next=0x2026c;
if(memcmp(g_rom+pc,"\x65\x00\x1c\x4a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=468;break;}
case 0x2026c: { next=0x20272;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x4c",6))return 0;
uint32_t value=0xfff54cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=469;break;}
case 0x20272: { next=0x20278;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20278u);
next=target;
slot=470;break;}
case 0x20278: { next=0x2027c;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x28",4))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=471;break;}
case 0x2027c: { next=0x20280;
if(memcmp(g_rom+pc,"\x65\x00\x1c\x36",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=472;break;}
case 0x2199a: { next=0x219a4;
if(memcmp(g_rom+pc,"\x06\xb9\x00\x00\x00\x28\x00\xff\xc4\xa4",10))return 0;
uint32_t b=0x28u & 0xffffffffu;
uint32_t a=m68k_read32(0xffc4a4u);
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32(0xffc4a4u,(uint32_t)(value));
slot=473;break;}
case 0x219a4: { next=0x219aa;
if(memcmp(g_rom+pc,"\x2c\x79\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.A[6]=value;
slot=474;break;}
case 0x219aa: { next=0x219ac;
if(memcmp(g_rom+pc,"\x20\x16",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=475;break;}
case 0x219ac: { next=0x219ae;
if(memcmp(g_rom+pc,"\x67\x7c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21a2au:next;
slot=476;break;}
case 0x219ae: { next=0x219b4;
if(memcmp(g_rom+pc,"\x26\x79\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.A[3]=value;
slot=477;break;}
case 0x219b4: { next=0x219ba;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[3]+=value;
slot=478;break;}
case 0x219ba: { next=0x219be;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x78",4))return 0;
g_cpu.A[6]=0x21a34u;
slot=479;break;}
case 0x219be: { next=0x219c0;
if(memcmp(g_rom+pc,"\x7e\x00",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[7],4);
slot=480;break;}
case 0x219c0: { next=0x219c6;
if(memcmp(g_rom+pc,"\x1e\x39\x00\xff\x00\x1d",6))return 0;
uint32_t value=m68k_read8(0xff001du);
g_cpu.D[7]=(g_cpu.D[7]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=481;break;}
case 0x219c6: { next=0x219c8;
if(memcmp(g_rom+pc,"\xe5\x4f",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=482;break;}
case 0x219c8: { next=0x219cc;
if(memcmp(g_rom+pc,"\x2e\x36\x78\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=483;break;}
case 0x219cc: { next=0x219ce;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x219d4u:next;
slot=484;break;}
case 0x219d4: { next=0x219d8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=485;break;}
case 0x219d8: { next=0x219de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xee\xfe",6))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x219deu);
next=target;
slot=486;break;}
case 0x219de: { next=0x219e2;
if(memcmp(g_rom+pc,"\x64\x00\xff\xba",4))return 0;
next=((g_cpu.SR&1)==0)?0x2199au:next;
slot=487;break;}
case 0x219e2: { next=0x219e8;
if(memcmp(g_rom+pc,"\x2c\x79\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.A[6]=value;
slot=488;break;}
case 0x219e8: { next=0x219f0;
if(memcmp(g_rom+pc,"\x23\xee\x00\x06\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (6)));
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=489;break;}
case 0x219f0: { next=0x219f2;
if(memcmp(g_rom+pc,"\x67\x16",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21a08u:next;
slot=490;break;}
case 0x219f2: { next=0x219f6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=491;break;}
case 0x219f6: { next=0x219fc;
if(memcmp(g_rom+pc,"\x2e\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.D[7]=value;
render_nz(value,4);
slot=492;break;}
case 0x219fc: { next=0x21a00;
if(memcmp(g_rom+pc,"\x4e\xb6\x78\x00",4))return 0;
uint32_t target=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21a00u);
next=target;
slot=493;break;}
case 0x21a00: { next=0x21a02;
if(memcmp(g_rom+pc,"\x64\x28",2))return 0;
next=((g_cpu.SR&1)==0)?0x21a2au:next;
slot=494;break;}
case 0x21a2a: { next=0x21a2e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=495;break;}
case 0x21a2e: { next=0x21a34;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=496;break;}
case 0x2864a: { next=0x28650;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x9a\xfc",6))return 0;
uint32_t target=0x29afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28650u);
next=target;
slot=497;break;}
case 0x28650: { next=0x28654;
if(memcmp(g_rom+pc,"\x60\x00\x01\xfa",4))return 0;
next=(1)?0x2884cu:next;
slot=498;break;}
case 0x28654: { next=0x2865a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x00\x0d",6))return 0;
uint32_t value=0x5000du & 0xffffffffu;
g_cpu.A[1]=value;
slot=499;break;}
case 0x2865a: { next=0x2865e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2866au;
slot=500;break;}
case 0x2865e: { next=0x28660;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=501;break;}
case 0x28660: { next=0x28664;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=502;break;}
case 0x28664: { next=0x2866a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=503;break;}
case 0x2866a: { next=0x2866c;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=504;break;}
case 0x2866c: { next=0x28672;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28672u);
next=target;
slot=505;break;}
case 0x28672: { next=0x28674;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=506;break;}
case 0x28674: { next=0x2867a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2867au);
next=target;
slot=507;break;}
case 0x2867a: { next=0x28680;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28680u);
next=target;
slot=508;break;}
case 0x28680: { next=0x28682;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=509;break;}
case 0x28682: { next=0x28688;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28688u);
next=target;
slot=510;break;}
case 0x28688: { next=0x2868a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=511;break;}
case 0x2868a: { next=0x2868e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2869au;
slot=512;break;}
case 0x2868e: { next=0x28690;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=513;break;}
case 0x28690: { next=0x28694;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=514;break;}
case 0x28694: { next=0x2869a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=515;break;}
case 0x2869e: { next=0x286a4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=516;break;}
case 0x286a4: { next=0x286aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x286aau);
next=target;
slot=517;break;}
case 0x286aa: { next=0x286ac;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=518;break;}
case 0x286ac: { next=0x286ae;
if(memcmp(g_rom+pc,"\x72\x0c",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[1],4);
slot=519;break;}
case 0x286ae: { next=0x286b2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x286beu;
slot=520;break;}
case 0x286b2: { next=0x286b4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=521;break;}
case 0x286b4: { next=0x286b8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=522;break;}
case 0x286b8: { next=0x286be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x88\x74",6))return 0;
next=0x28874u;
slot=523;break;}
case 0x286be: { next=0x286c2;
if(memcmp(g_rom+pc,"\x60\x00\x02\x40",4))return 0;
next=(1)?0x28900u:next;
slot=524;break;}
case 0x286c2: { next=0x286c8;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[2]=value;
slot=525;break;}
case 0x286c8: { next=0x286cc;
if(memcmp(g_rom+pc,"\x60\x00\x01\x88",4))return 0;
next=(1)?0x28852u:next;
slot=526;break;}
case 0x286f4: { next=0x286fa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=527;break;}
case 0x286fa: { next=0x28700;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28700u);
next=target;
slot=528;break;}
case 0x28700: { next=0x28702;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=529;break;}
case 0x28702: { next=0x28706;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x28712u;
slot=530;break;}
case 0x28706: { next=0x28708;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=531;break;}
case 0x28708: { next=0x2870c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=532;break;}
case 0x2870c: { next=0x28712;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=533;break;}
case 0x28712: { next=0x28714;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=534;break;}
case 0x28714: { next=0x2871a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2871au);
next=target;
slot=535;break;}
case 0x2871a: { next=0x2871c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=536;break;}
case 0x2871c: { next=0x28720;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2872cu;
slot=537;break;}
case 0x28720: { next=0x28722;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=538;break;}
case 0x28722: { next=0x28726;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=539;break;}
case 0x28726: { next=0x2872c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=540;break;}
case 0x2872c: { next=0x28730;
if(memcmp(g_rom+pc,"\x60\x00\x01\xd2",4))return 0;
next=(1)?0x28900u:next;
slot=541;break;}
case 0x28730: { next=0x28732;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=542;break;}
case 0x28732: { next=0x28738;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x1a",6))return 0;
uint32_t target=0x2961au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28738u);
next=target;
slot=543;break;}
case 0x28738: { next=0x2873a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=544;break;}
case 0x2873a: { next=0x28740;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\x01\x3e",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xff013eu,(uint32_t)(value));
render_nz(value,4);
slot=545;break;}
case 0x28740: { next=0x28746;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x17\x56",6))return 0;
uint32_t target=0x11756u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28746u);
next=target;
slot=546;break;}
case 0x28746: { next=0x2874c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=547;break;}
case 0x2874c: { next=0x28752;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28752u);
next=target;
slot=548;break;}
case 0x28752: { next=0x28754;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=549;break;}
case 0x28754: { next=0x28758;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x28764u;
slot=550;break;}
case 0x28758: { next=0x2875a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=551;break;}
case 0x2875a: { next=0x2875e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=552;break;}
case 0x2875e: { next=0x28764;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=553;break;}
case 0x28764: { next=0x2876a;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\xf7",6))return 0;
uint32_t value=m68k_read8(0xff02f7u);
render_nz(value,1);
slot=554;break;}
case 0x2876a: { next=0x2876e;
if(memcmp(g_rom+pc,"\x66\x00\x01\x94",4))return 0;
next=((g_cpu.SR&4)==0)?0x28900u:next;
slot=555;break;}
case 0x287ca: { next=0x287d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x287d0u);
next=target;
slot=556;break;}
case 0x287d0: { next=0x287d6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=557;break;}
case 0x287d6: { next=0x287dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x287dcu);
next=target;
slot=558;break;}
case 0x287dc: { next=0x287de;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=559;break;}
case 0x287de: { next=0x287e2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x287eeu;
slot=560;break;}
case 0x287e2: { next=0x287e4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=561;break;}
case 0x287e4: { next=0x287e8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=562;break;}
case 0x287e8: { next=0x287ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=563;break;}
case 0x287ee: { next=0x287f4;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x03",6))return 0;
uint32_t value=0x3u & 0xffffffffu;
g_cpu.A[3]=value;
slot=564;break;}
case 0x287f4: { next=0x287f6;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=565;break;}
case 0x287f6: { next=0x287fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x287fcu);
next=target;
slot=566;break;}
case 0x287fc: { next=0x28802;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=567;break;}
case 0x28802: { next=0x28808;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28808u);
next=target;
slot=568;break;}
case 0x28808: { next=0x2880a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=569;break;}
case 0x2880a: { next=0x2880e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2881au;
slot=570;break;}
case 0x2880e: { next=0x28810;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=571;break;}
case 0x28810: { next=0x28814;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=572;break;}
case 0x28814: { next=0x2881a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=573;break;}
case 0x2881a: { next=0x2881c;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=574;break;}
case 0x2881c: { next=0x2881e;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=575;break;}
case 0x2881e: { next=0x28822;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd4",4))return 0;
next=((g_cpu.SR&4)==0)?0x287f4u:next;
slot=576;break;}
case 0x28822: { next=0x28828;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28828u);
next=target;
slot=577;break;}
case 0x28828: { next=0x2882a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=578;break;}
case 0x2882a: { next=0x2882e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2883au;
slot=579;break;}
case 0x2882e: { next=0x28830;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=580;break;}
case 0x28830: { next=0x28834;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=581;break;}
case 0x28834: { next=0x2883a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=582;break;}
case 0x2883a: { next=0x2883e;
if(memcmp(g_rom+pc,"\x60\x00\x00\xc4",4))return 0;
next=(1)?0x28900u:next;
slot=583;break;}
case 0x28874: { next=0x28878;
if(memcmp(g_rom+pc,"\x48\xe4\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[4];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[4]=base;
slot=584;break;}
case 0x28878: { next=0x2887c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x28888u;
slot=585;break;}
case 0x2887c: { next=0x2887e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=586;break;}
case 0x2887e: { next=0x28882;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=587;break;}
case 0x28882: { next=0x28888;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=588;break;}
case 0x28888: { next=0x2888c;
if(memcmp(g_rom+pc,"\x4c\xdc\x00\x03",4))return 0;
uint32_t base=g_cpu.A[4];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[4]=base;
slot=589;break;}
case 0x2888c: { next=0x2888e;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=590;break;}
case 0x2888e: { next=0x28890;
if(memcmp(g_rom+pc,"\x20\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=591;break;}
case 0x28890: { next=0x28896;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28896u);
next=target;
slot=592;break;}
case 0x28896: { next=0x28898;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=593;break;}
case 0x28898: { next=0x2889e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=594;break;}
case 0x28998: { next=0x2899c;
if(memcmp(g_rom+pc,"\x48\xe7\x40\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=595;break;}
case 0x2899c: { next=0x2899e;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=596;break;}
case 0x2899e: { next=0x289a0;
if(memcmp(g_rom+pc,"\xe3\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=597;break;}
case 0x289a0: { next=0x289a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x289a6u);
next=target;
slot=598;break;}
case 0x289a6: { next=0x289a8;
if(memcmp(g_rom+pc,"\x90\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=599;break;}
case 0x289a8: { next=0x289ac;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x02",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=600;break;}
case 0x289ac: { next=0x289ae;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=601;break;}
case 0x29afc: { next=0x29afe;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=602;break;}
case 0x29afe: { next=0x29b02;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=603;break;}
case 0x29b02: { next=0x29b06;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=604;break;}
case 0x29b06: { next=0x29b08;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x29b0au:next;
slot=605;break;}
case 0x29b0a: { next=0x29b10;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x4a\xec",6))return 0;
next=0x14aecu;
slot=606;break;}
case 0x323ec: { next=0x323f2;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x25\x00\x04",6))return 0;
uint32_t value=0x25u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=607;break;}
case 0x323f2: { next=0x323f4;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=608;break;}
case 0x323f4: { next=0x323fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x323fau);
next=target;
slot=609;break;}
case 0x323fa: { next=0x323fc;
if(memcmp(g_rom+pc,"\x72\x26",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x26;
render_nz(g_cpu.D[1],4);
slot=610;break;}
case 0x323fc: { next=0x32406;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x24\x36\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x32436u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=611;break;}
case 0x32406: { next=0x3240c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3240cu);
next=target;
slot=612;break;}
case 0x3240c: { next=0x3240e;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=613;break;}
case 0x3240e: { next=0x32414;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32414u);
next=target;
slot=614;break;}
case 0x32414: { next=0x32418;
if(memcmp(g_rom+pc,"\x38\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=615;break;}
case 0x32418: { next=0x3241c;
if(memcmp(g_rom+pc,"\x0c\x44\x00\x16",4))return 0;
uint32_t b=0x16u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=616;break;}
case 0x3241c: { next=0x3241e;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x32426u:next;
slot=617;break;}
case 0x3241e: { next=0x32422;
if(memcmp(g_rom+pc,"\x0c\x44\x00\x0e",4))return 0;
uint32_t b=0xeu & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=618;break;}
case 0x32422: { next=0x32426;
if(memcmp(g_rom+pc,"\x66\x00\x15\x84",4))return 0;
next=((g_cpu.SR&4)==0)?0x339a8u:next;
slot=619;break;}
case 0x32426: { next=0x3242a;
if(memcmp(g_rom+pc,"\x38\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=620;break;}
case 0x3242a: { next=0x3242e;
if(memcmp(g_rom+pc,"\x08\x04\x00\x05",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<5))?0:4);
slot=621;break;}
case 0x3242e: { next=0x32432;
if(memcmp(g_rom+pc,"\x66\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&4)==0)?0x3240cu:next;
slot=622;break;}
case 0x32432: { next=0x32436;
if(memcmp(g_rom+pc,"\x60\x00\xff\xc6",4))return 0;
next=(1)?0x323fau:next;
slot=623;break;}
case 0x32436: { next=0x32438;
if(memcmp(g_rom+pc,"\x7c\x51",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x51;
render_nz(g_cpu.D[6],4);
slot=624;break;}
case 0x32438: { next=0x3243c;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x86",4))return 0;
uint32_t target=0x32fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3243cu);
next=target;
slot=625;break;}
case 0x3243c: { next=0x32442;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=626;break;}
case 0x32442: { next=0x32448;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x26\x00\x2c",6))return 0;
uint32_t value=0x26u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=627;break;}
case 0x32448: { next=0x3244a;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=628;break;}
case 0x3244a: { next=0x32450;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x98",6))return 0;
uint32_t target=0x28998u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32450u);
next=target;
slot=629;break;}
case 0x32450: { next=0x32456;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\xc4\xa4",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=630;break;}
case 0x32456: { next=0x32458;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=631;break;}
case 0x32458: { next=0x3245a;
if(memcmp(g_rom+pc,"\x72\xd8",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xd8;
render_nz(g_cpu.D[1],4);
slot=632;break;}
case 0x3245a: { next=0x32460;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32460u);
next=target;
slot=633;break;}
case 0x32460: { next=0x32462;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=634;break;}
case 0x32462: { next=0x32468;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=635;break;}
case 0x32468: { next=0x3246e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3246eu);
next=target;
slot=636;break;}
case 0x3246e: { next=0x32474;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=637;break;}
case 0x32474: { next=0x3247a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=638;break;}
case 0x3247a: { next=0x32480;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32480u);
next=target;
slot=639;break;}
case 0x32480: { next=0x32482;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=640;break;}
case 0x32482: { next=0x32486;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=641;break;}
case 0x32486: { next=0x3248c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x80\x00",6))return 0;
uint32_t value=0x18000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=642;break;}
case 0x3248c: { next=0x32492;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x98",6))return 0;
uint32_t target=0x28998u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32492u);
next=target;
slot=643;break;}
case 0x32492: { next=0x32496;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=644;break;}
case 0x32496: { next=0x3249a;
if(memcmp(g_rom+pc,"\x60\x00\x0a\xb6",4))return 0;
next=(1)?0x32f4eu:next;
slot=645;break;}
case 0x32f4e: { next=0x32f54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32f54u);
next=target;
slot=646;break;}
case 0x32f54: { next=0x32f5c;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x1b\x00\x00\x00\x36",8))return 0;
uint32_t value=0x801b0000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=647;break;}
case 0x32f5c: { next=0x32f64;
if(memcmp(g_rom+pc,"\x21\x7c\x00\xff\x84\xc8\x00\x32",8))return 0;
uint32_t value=0xff84c8u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=648;break;}
case 0x32f64: { next=0x32f66;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=649;break;}
case 0x32f66: { next=0x32f6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32f6cu);
next=target;
slot=650;break;}
case 0x32f6c: { next=0x32f74;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x1b\x00\x01\x00\x36",8))return 0;
uint32_t value=0x801b0001u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=651;break;}
case 0x32f74: { next=0x32f7c;
if(memcmp(g_rom+pc,"\x21\x7c\x00\xff\x85\x48\x00\x32",8))return 0;
uint32_t value=0xff8548u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=652;break;}
case 0x32f7c: { next=0x32f7e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=653;break;}
case 0x32f7e: { next=0x32f84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32f84u);
next=target;
slot=654;break;}
case 0x32f84: { next=0x32f8c;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x1b\x00\x02\x00\x36",8))return 0;
uint32_t value=0x801b0002u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=655;break;}
case 0x32f8c: { next=0x32f94;
if(memcmp(g_rom+pc,"\x21\x7c\x00\xff\x86\x08\x00\x32",8))return 0;
uint32_t value=0xff8608u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=656;break;}
case 0x32f94: { next=0x32f96;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=657;break;}
case 0x32f96: { next=0x32f9c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32f9cu);
next=target;
slot=658;break;}
case 0x32f9c: { next=0x32fa4;
if(memcmp(g_rom+pc,"\x21\x7c\x80\x1b\x00\x03\x00\x36",8))return 0;
uint32_t value=0x801b0003u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=659;break;}
case 0x32fa4: { next=0x32fac;
if(memcmp(g_rom+pc,"\x21\x7c\x00\xff\x87\x28\x00\x32",8))return 0;
uint32_t value=0xff8728u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=660;break;}
case 0x32fac: { next=0x32fae;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=661;break;}
case 0x32fae: { next=0x32fb4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32fb4u);
next=target;
slot=662;break;}
case 0x32fb4: { next=0x32fb6;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=663;break;}
case 0x32fb6: { next=0x32fbc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32fbcu);
next=target;
slot=664;break;}
case 0x32fbc: { next=0x32fc0;
if(memcmp(g_rom+pc,"\x60\x00\x09\xea",4))return 0;
next=(1)?0x339a8u:next;
slot=665;break;}
case 0x32fc0: { next=0x32fc6;
if(memcmp(g_rom+pc,"\x3b\x7c\x01\x00\x00\x04",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=666;break;}
case 0x32fc6: { next=0x32fc8;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=667;break;}
case 0x32fc8: { next=0x32fce;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x1b\x00\x00",6))return 0;
uint32_t value=0x801b0000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=668;break;}
case 0x32fce: { next=0x32fd4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32fd4u);
next=target;
slot=669;break;}
case 0x32fd4: { next=0x32fda;
if(memcmp(g_rom+pc,"\x31\x7c\x10\x40\x00\x1e",6))return 0;
uint32_t value=0x1040u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=670;break;}
case 0x32fda: { next=0x32fe2;
if(memcmp(g_rom+pc,"\x21\x7c\x00\xff\x84\xc8\x00\x32",8))return 0;
uint32_t value=0xff84c8u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=671;break;}
case 0x32fe2: { next=0x32fea;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=672;break;}
case 0x32fea: { next=0x32ff0;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x00\x00\x2c",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=673;break;}
case 0x32ff0: { next=0x32ff6;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x0c\x00\x48",6))return 0;
uint32_t value=0xcu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=674;break;}
case 0x32ff6: { next=0x32ffa;
if(memcmp(g_rom+pc,"\x21\x46\x00\x18",4))return 0;
uint32_t value=g_cpu.D[6] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=675;break;}
case 0x32ffa: { next=0x32ffc;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=676;break;}
case 0x32ffc: { next=0x32ffe;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=677;break;}
case 0x32ffe: { next=0x33004;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x92\x9a",6))return 0;
next=0x2929au;
slot=678;break;}
case 0x4188e: { next=0x41890;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=679;break;}
case 0x41890: { next=0x41892;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=680;break;}
case 0x41892: { next=0x41896;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=681;break;}
case 0x41896: { next=0x4189a;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=682;break;}
case 0x4189a: { next=0x4189c;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4189eu:next;
slot=683;break;}
case 0x4189e: { next=0x418a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4a\xec",6))return 0;
uint32_t target=0x14aecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x418a4u);
next=target;
slot=684;break;}
case 0x418a4: { next=0x418a6;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=685;break;}
case 0x418a6: { next=0x418a8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=686;break;}
case 0x418a8: { next=0x418aa;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=687;break;}
case 0x418aa: { next=0x418ae;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=688;break;}
case 0x418ae: { next=0x418b4;
if(memcmp(g_rom+pc,"\x02\x68\xf7\xff\x00\x1e",6))return 0;
uint32_t b=0xf7ffu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a&b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=689;break;}
case 0x418b4: { next=0x418b6;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=690;break;}
case 0x418b6: { next=0x418b8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=691;break;}
case 0x55af2: { next=0x55af6;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x48",4))return 0;
uint32_t target=0x5673cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55af6u);
next=target;
slot=692;break;}
case 0x55af6: { next=0x55af8;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=693;break;}
case 0x55af8: { next=0x55afc;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=694;break;}
case 0x55afc: { next=0x55b02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xfe",6))return 0;
uint32_t target=0x280feu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55b02u);
next=target;
slot=695;break;}
case 0x55b02: { next=0x55b04;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=696;break;}
case 0x55b04: { next=0x55b0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55b0au);
next=target;
slot=697;break;}
case 0x55b0a: { next=0x55b0c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=698;break;}
case 0x55b0c: { next=0x55b0e;
if(memcmp(g_rom+pc,"\x26\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[3]=value;
slot=699;break;}
case 0x55b0e: { next=0x55b14;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x03",6))return 0;
uint32_t value=0x103u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=700;break;}
case 0x55b14: { next=0x55b18;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x11",4))return 0;
uint32_t value=0x11u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=701;break;}
case 0x55b18: { next=0x55b1e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x5a\xc8",6))return 0;
next=0x55ac8u;
slot=702;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_game50_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_game50_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("game50_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
