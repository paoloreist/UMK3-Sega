/* AUTO-GENERATED static C. See generate_actions94.py and ACTION94_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions94_instructions;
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

static const unsigned pcs[]={0xf9c2,0xf9c8,0xf9cc,0xf9d0,0xf9d8,0xf9de,0xf9e2,0xf9e6,0xf9e8,0xf9ea,0xf9f0,0xf9f2,0xf9f4,0xf9f6,0xf9fc,0xfa02,0xfa08,0xfa0a,0xfa10,0xfa16,0xfa18,0xfa1e,0xfa22,0xfa28,0xfa2a,0xfa2c,0xfa30,0xfa36,0xfa38,0xfa3e,0x15456,0x1545a,0x15460,0x15464,0x15466,0x1546a,0x15732,0x15738,0x1573c,0x15742,0x15746,0x15748,0x1574e,0x15752,0x15756,0x1575a,0x1575e,0x15760,0x15764,0x15776,0x1577c,0x15780,0x15786,0x1578a,0x1578c,0x15792,0x15796,0x1579a,0x1579e,0x157a2,0x157a6,0x157aa,0x157ac,0x157b0,0x157b4,0x157b6,0x157b8,0x158dc,0x158de,0x158e4,0x158e8,0x158ea,0x158ee,0x158f2,0x158f4,0x158f6,0x15900,0x15906,0x1590a,0x1590e,0x15912,0x15916,0x1591a,0x1591e,0x15922,0x15924,0x15928,0x1592e,0x161de,0x161e2,0x161e6,0x16d42,0x16d48,0x16d4a,0x16d50,0x16d54,0x16d56,0x16d5c,0x16d62,0x16d66,0x16d6a,0x16d6e,0x16d72,0x16d78,0x16d7c,0x16d82,0x16d86,0x16d8a,0x16d90,0x16d94,0x16d9a,0x16d9c,0x16da2,0x16da4,0x16da8,0x16dae,0x16db0,0x16db4,0x16db8,0x16dba,0x16dbc,0x16dc0,0x16dc4,0x16dc6,0x16dc8,0x16dcc,0x16dd0,0x16dd2,0x16e1e,0x16e24,0x16e28,0x16e2e,0x16e32,0x16e36,0x16e38,0x16e3e,0x16e42,0x16e48,0x16e4c,0x16e52,0x16e58,0x16e5c,0x16eea,0x16ef0,0x16ef6,0x16efa,0x16f00,0x16f04,0x16f0a,0x16f2e,0x16f34,0x16f3a,0x170e4,0x170ea,0x170f0,0x170f4,0x170f6,0x170fa,0x17100,0x17104,0x17106,0x1710a,0x17110,0x17116,0x1711a,0x1711e,0x17122,0x1719e,0x171a4,0x171aa,0x171ae,0x171b0,0x171b4,0x171ba,0x171be,0x171c4,0x171de,0x171e4,0x171e8,0x1820a,0x18216,0x1821c,0x1821e,0x18224,0x1822a,0x1822e,0x18234,0x1823e,0x18244,0x18248,0x1824e,0x18252,0x18256,0x1825a,0x1825e,0x182c8,0x182ce,0x182d2,0x182d6,0x182da,0x182dc,0x182e0,0x182e6,0x182ec,0x182f2,0x182f6,0x182f8,0x182fc,0x18302,0x1830e,0x18314,0x18318,0x1831c,0x18322,0x18326,0x18b98,0x18b9e,0x18ba4,0x18ba8,0x19ba6,0x19bac,0x19bb2,0x19bb6,0x19bba,0x19bbc,0x19bc2,0x19bc8,0x19bcc,0x19d0e,0x19d14,0x19d18,0x19fb6,0x19fbc,0x19fc2,0x19fc6,0x19fca,0x19fd0,0x19fd4,0x19fda,0x19fe0,0x19fe4,0x19fe6,0x19fea,0x19ff0,0x1a020,0x1a026,0x1a02a,0x1a02e,0x1a032,0x1a036,0x1a03c,0x1a040,0x1a100,0x1a106,0x1a10a,0x1a110,0x1a112,0x1a116,0x1a11c,0x1a120,0x1a12e,0x1a132,0x1a138,0x1a13c,0x1a28c,0x1a292,0x1a296,0x1a29c,0x1a2a2,0x1a2a8,0x1a2ae,0x1a2b4,0x1a2ba,0x1a2c0,0x1a2c6,0x1a2ca,0x1a2cc,0x1a2d0,0x1a2d6,0x1a2d8,0x1a2da,0x1a2e0,0x1a2e2,0x1a2e8,0x1a2ec,0x1a2f0,0x1a2f2,0x1a2f6,0x1a2fc,0x1a368,0x1a36e,0x1a372,0x1a378,0x1a37e,0x1a384,0x1a388,0x1a38e,0x1a394,0x1a398,0x1a39a,0x1a39e,0x1a3a4,0x1a3a6,0x1a3ac,0x1a3ae,0x1a3b2,0x1a3b4,0x1a3b8,0x1a3be,0x1a3c2,0x1a3c6,0x1a424,0x1a426,0x1a42c,0x1a432,0x1a438,0x1a43e,0x1a444,0x1a44a,0x1a450,0x1a454,0x1a456,0x1a45a,0x1a460,0x1a466,0x1a46c,0x1a472,0x1a476,0x1a478,0x1a47c,0x1a482,0x1a488,0x1a48a,0x1a48c,0x1a492,0x1a494,0x1a49a,0x1a49e,0x1a4a2,0x1a4a4,0x1a4a8,0x1a4ae,0x1a4fe,0x1a500,0x1a506,0x1a50c,0x1a512,0x1a518,0x1a51a,0x1a520,0x1a526,0x1a52c,0x1a532,0x1a534,0x1a53a,0x1a53e,0x1a540,0x1a544,0x1a54a,0x1a620,0x1a626,0x1a628,0x1a62a,0x1a630,0x1a636,0x1a63c,0x1a642,0x1a648,0x1a64e,0x1a652,0x1a654,0x1a658,0x1a65e,0x1a660,0x1a666,0x1a668,0x1a66c,0x1a66e,0x1a672,0x1a678,0x1eb14,0x1eb1a,0x25210,0x25218,0x2521e,0x25224,0x2522a,0x25230,0x25232,0x25238,0x2523e,0x25240,0x25244,0x2524a,0x2524e,0x25250,0x25256,0x2525a,0x2525e,0x25260,0x25264,0x2526a,0x2526c,0x25270,0x25276,0x2527c,0x25280,0x25282,0x25286,0x2528c,0x25292,0x25294,0x2682a,0x26830,0x26832,0x26834,0x2683a,0x26840,0x26846,0x2684c,0x26852,0x26858,0x2685c,0x26860,0x26866,0x2686a,0x2686c,0x26870,0x26876,0x2687c,0x2690c,0x26912,0x26918,0x26922,0x26924,0x26926,0x2692c,0x26932,0x26938,0x2693e,0x26942,0x26946,0x269b6,0x269bc,0x269be,0x269c0,0x269ca,0x269d0,0x269d6,0x269dc,0x269e0,0x269e4,0x286cc,0x286d2,0x286d8,0x286dc,0x286de,0x286e0,0x286e2,0x286e8,0x286ea,0x286f0,0x2a204,0x2a20a,0x2a20c,0x2a210,0x2a216,0x2a21a,0x2a21c,0x2a222,0x2a228,0x2a22c,0x2a22e,0x2a234,0x2a23a,0x2a23c,0x2a240,0x2a242,0x2a244,0x2a24a,0x2a250,0x2a256,0x2a258,0x2a25e,0x2a262,0x2a266,0x2a26c,0x2a270,0x2a272,0x2a278,0x2a27e,0x2a280,0x2a286,0x2a288,0x2a28e,0x2a294,0x2a298,0x2a29c,0x2a29e,0x2a2a2,0x2a2a8,0x2a2aa,0x2a2b0,0x2a2b6,0x2a2ba,0x2a512,0x2aae8,0x2aaea,0x2aaee,0x2aaf2,0x2aaf8,0x2aafa,0x2aafe,0x2ab00,0x2ab04,0x2ab0a,0x2ab0c,0x2ab12,0x2ab16,0x2ab1c,0x2ab1e,0x2ab22,0x2ab2c,0x2ab30,0x2ab34,0x2ab36,0x2ab3a,0x2ab3c,0x2ab40,0x2ab46,0x2ab4c,0x2ab4e,0x2ab54,0x2ab58,0x2ab5c,0x2ab62,0x2ab66,0x2ab68,0x2ab6c,0x2ab72,0x2ab76,0x2ab7a,0x2ab7e,0x2ab82,0x2ab88,0x2ab8c,0x2ae10,0x2ae12,0x2ae16,0x2ae1c,0x2ae1e,0x2ae20,0x2ae24,0x2ae26,0x2ae2a,0x2ae30,0x2ae32,0x2ae36,0x2ae3c,0x2ae3e,0x2ae44,0x2afc8,0x3108a,0x3108e,0x31090,0x31094,0x31098,0x3109a,0x3109e,0x310a0,0x310a4,0x310aa,0x310ac,0x310b2,0x310b4,0x310b8,0x310ba,0x310be,0x310c4,0x310c6,0x310ca,0x310cc,0x310d0,0x310d6,0x310d8,0x310dc,0x310de,0x310e2,0x310e8,0x310ee,0x310f0,0x310f2,0x310f8,0x310fc,0x310fe,0x31104,0x31108,0x3110a,0x3110e,0x31110,0x31114,0x3111a,0x3116c,0x31170,0x31174,0x3117a,0x3117c,0x31180,0x31184,0x3118a,0x3118e,0x31190,0x31192,0x31194,0x31196,0x31198,0x3119a,0x311a0,0x464dc,0x464de,0x464e2,0x464e4,0x464e6,0x464ec,0x464f2,0x464f4,0x4fc26,0x4fc28,0x4fc32,0x4fc38,0x4fd6c,0x4fd70,0x4fd74,0x4fd7a,0x4fd7c,0x4fd80,0x4fd84,0x4fd88,0x4fd8a,0x4fd8c,0x4fd8e,0x4fd94,0x4fd98,0x4fd9e,0x4fda4,0x4fda6,0x4fda8,0x4fdaa,0x4fdac,0x4fdae,0x4fdb0,0x4fdb2,0x4fdb4,0x4fdb6,0x4fdb8,0x4fdba,0x4fdbc,0x4fdbe,0x4fdc0,0x4fdc2,0x4fdc4,0x4fdc6,0x4fdca,0x4fdd0,0x4fdd4,0x4fdd6,0x4fdd8,0x4fddc,0x4fde0,0x4fde4,0x4fdec,0x4fdf0,0x4fdf2,0x4fdf8,0x4fdfa,0x4fdfc,0x4fe00,0x4fe04,0x4fe08,0x4fe0c,0x4fe12,0x4fe14,0x4fe1a,0x4fe20,0x4fe26,0x4fe28,0x4fe2c,0x4fe2e,0x4fe30,0x4fe32,0x4fe34,0x4fe36,0x4fe3a,0x4fe40};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions94_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0xf9c2:return 2;case 0xf9ea:return 2;case 0xf9fc:return 2;case 0xfa02:return 2;case 0xfa0a:return 2;case 0xfa18:return 2;case 0xfa22:return 2;case 0xfa30:return 2;case 0xfa38:return 2;case 0x15456:return 2;case 0x15732:return 2;case 0x15738:return 2;case 0x1573c:return 2;case 0x15748:return 2;case 0x1574e:return 2;case 0x15752:return 2;case 0x15756:return 2;case 0x1575e:return 2;case 0x15776:return 2;case 0x1577c:return 2;case 0x15780:return 2;case 0x1578c:return 2;case 0x15792:return 2;case 0x15796:return 2;case 0x1579a:return 2;case 0x157aa:return 2;case 0x158de:return 2;case 0x158e8:return 2;case 0x15900:return 2;case 0x1591a:return 2;case 0x161e6:return 3;case 0x16d5c:return 2;case 0x16d72:return 2;case 0x16d7c:return 2;case 0x16d86:return 2;case 0x16e1e:return 2;case 0x16e28:return 2;case 0x16e52:return 2;case 0x16eea:return 2;case 0x16f34:return 2;case 0x17116:return 2;case 0x171ba:return 2;case 0x171de:return 2;case 0x1820a:return 2;case 0x18216:return 2;case 0x1821e:return 2;case 0x1822e:return 2;case 0x1823e:return 2;case 0x18248:return 2;case 0x182c8:return 2;case 0x18302:return 2;case 0x1830e:return 2;case 0x1831c:return 2;case 0x18b9e:return 2;case 0x18ba8:return 2;case 0x19bac:return 2;case 0x19bb6:return 2;case 0x19bbc:return 2;case 0x19d14:return 2;case 0x19fbc:return 2;case 0x19fc6:return 2;case 0x1a020:return 2;case 0x1a02a:return 2;case 0x1a032:return 2;case 0x1a100:return 2;case 0x1a10a:return 2;case 0x1a112:return 2;case 0x1a120:return 2;case 0x1a12e:return 2;case 0x1a28c:return 2;case 0x1a296:return 2;case 0x1a2a2:return 2;case 0x1a2ae:return 2;case 0x1a2ba:return 2;case 0x1a2da:return 2;case 0x1a2e2:return 2;case 0x1a368:return 2;case 0x1a372:return 2;case 0x1a37e:return 2;case 0x1a388:return 2;case 0x1a3a6:return 2;case 0x1a426:return 2;case 0x1a432:return 2;case 0x1a438:return 2;case 0x1a444:return 2;case 0x1a466:return 2;case 0x1a482:return 2;case 0x1a48c:return 2;case 0x1a494:return 2;case 0x1a500:return 2;case 0x1a50c:return 2;case 0x1a512:return 2;case 0x1a51a:return 2;case 0x1a620:return 2;case 0x1a626:return 2;case 0x1a62a:return 2;case 0x1a636:return 2;case 0x1a642:return 2;case 0x1a660:return 2;case 0x2521e:return 2;case 0x2522a:return 2;case 0x25232:return 2;case 0x25238:return 2;case 0x25250:return 2;case 0x25264:return 2;case 0x26834:return 2;case 0x2683a:return 2;case 0x26846:return 2;case 0x26852:return 2;case 0x26912:return 2;case 0x26926:return 2;case 0x2692c:return 2;case 0x26938:return 2;case 0x269b6:return 2;case 0x269ca:return 2;case 0x269d6:return 2;case 0x286e2:return 2;case 0x2a204:return 2;case 0x2a21c:return 2;case 0x2a222:return 2;case 0x2a22e:return 2;case 0x2a234:return 2;case 0x2a244:return 2;case 0x2a24a:return 2;case 0x2a250:return 2;case 0x2a258:return 2;case 0x2a278:return 2;case 0x2a280:return 2;case 0x2a288:return 2;case 0x2a2a2:return 2;case 0x2a2aa:return 2;case 0x2a2b0:return 2;case 0x2aaea:return 2;case 0x2aaf2:return 2;case 0x2ab0c:return 2;case 0x2ab16:return 2;case 0x2ab1e:return 2;case 0x2ab2c:return 2;case 0x2ab54:return 2;case 0x2ab76:return 2;case 0x2ab8c:return 3;case 0x2ae36:return 2;case 0x2ae3e:return 2;case 0x310e8:return 2;case 0x310f2:return 2;case 0x310fe:return 2;case 0x31174:return 2;case 0x31184:return 2;case 0x3119a:return 2;case 0x464e6:return 2;case 0x464f4:return 3;case 0x4fc32:return 2;case 0x4fc38:return 3;case 0x4fdf2:return 2;case 0x4fe40:return 3;default:return 0;}}
int umk3_native_actions94_step(unsigned pc){if(pc<0xf9c2||pc>0x4fe40)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0xf9c2: { next=0xf9c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xf9c8u);
next=target;
slot=0;break;}
case 0xf9c8: { next=0xf9cc;
if(memcmp(g_rom+pc,"\x38\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1;break;}
case 0xf9cc: { next=0xf9d0;
if(memcmp(g_rom+pc,"\x08\x04\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=2;break;}
case 0xf9d0: { next=0xf9d2;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0xf9d8u:next;
slot=3;break;}
case 0xf9d8: { next=0xf9de;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=4;break;}
case 0xf9de: { next=0xf9e2;
if(memcmp(g_rom+pc,"\x30\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=5;break;}
case 0xf9e2: { next=0xf9e6;
if(memcmp(g_rom+pc,"\x32\x3c\x00\xa0",4))return 0;
uint32_t value=0xa0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=6;break;}
case 0xf9e6: { next=0xf9e8;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=7;break;}
case 0xf9e8: { next=0xf9ea;
if(memcmp(g_rom+pc,"\x65\x0c",2))return 0;
next=((g_cpu.SR&1)!=0)?0xf9f6u:next;
slot=8;break;}
case 0xf9ea: { next=0xf9f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xf9f0u);
next=target;
slot=9;break;}
case 0xf9f0: { next=0xf9f2;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=10;break;}
case 0xf9f2: { next=0xf9f4;
if(memcmp(g_rom+pc,"\x44\x87",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[7]=value;
slot=11;break;}
case 0xf9f4: { next=0xf9f6;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=12;break;}
case 0xf9f6: { next=0xf9fc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x49",6))return 0;
uint32_t value=0x49u & 0xffffffffu;
g_cpu.A[1]=value;
slot=13;break;}
case 0xf9fc: { next=0xfa02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa02u);
next=target;
slot=14;break;}
case 0xfa02: { next=0xfa08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa08u);
next=target;
slot=15;break;}
case 0xfa08: { next=0xfa0a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=16;break;}
case 0xfa0a: { next=0xfa10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa10u);
next=target;
slot=17;break;}
case 0xfa10: { next=0xfa16;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[2]=value;
slot=18;break;}
case 0xfa16: { next=0xfa18;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=19;break;}
case 0xfa18: { next=0xfa1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa1eu);
next=target;
slot=20;break;}
case 0xfa1e: { next=0xfa22;
if(memcmp(g_rom+pc,"\x21\x4b\x00\x08",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=21;break;}
case 0xfa22: { next=0xfa28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa28u);
next=target;
slot=22;break;}
case 0xfa28: { next=0xfa2a;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=23;break;}
case 0xfa2a: { next=0xfa2c;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=24;break;}
case 0xfa2c: { next=0xfa30;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe8",4))return 0;
next=((g_cpu.SR&4)==0)?0xfa16u:next;
slot=25;break;}
case 0xfa30: { next=0xfa36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa36u);
next=target;
slot=26;break;}
case 0xfa36: { next=0xfa38;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=27;break;}
case 0xfa38: { next=0xfa3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\xac",6))return 0;
uint32_t target=0x345acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xfa3eu);
next=target;
slot=28;break;}
case 0xfa3e: { next=0xfa44;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=29;break;}
case 0x15456: { next=0x1545a;
if(memcmp(g_rom+pc,"\x61\x00\x02\x8e",4))return 0;
uint32_t target=0x156e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1545au);
next=target;
slot=30;break;}
case 0x1545a: { next=0x15460;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x01\x59\x00",6))return 0;
uint32_t value=0x15900u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=31;break;}
case 0x15460: { next=0x15464;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x15470u;
slot=32;break;}
case 0x15464: { next=0x15466;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=33;break;}
case 0x15466: { next=0x1546a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=34;break;}
case 0x1546a: { next=0x15470;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x56\x4e",6))return 0;
next=0x1564eu;
slot=35;break;}
case 0x15732: { next=0x15738;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15738u);
next=target;
slot=36;break;}
case 0x15738: { next=0x1573c;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x60",4))return 0;
uint32_t target=0x1619au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1573cu);
next=target;
slot=37;break;}
case 0x1573c: { next=0x15742;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x28",6))return 0;
uint32_t target=0x28e28u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15742u);
next=target;
slot=38;break;}
case 0x15742: { next=0x15746;
if(memcmp(g_rom+pc,"\x64\x00\x07\x7c",4))return 0;
next=((g_cpu.SR&1)==0)?0x15ec0u:next;
slot=39;break;}
case 0x15746: { next=0x15748;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=40;break;}
case 0x15748: { next=0x1574e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1574eu);
next=target;
slot=41;break;}
case 0x1574e: { next=0x15752;
if(memcmp(g_rom+pc,"\x61\x00\x31\xe6",4))return 0;
uint32_t target=0x18936u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15752u);
next=target;
slot=42;break;}
case 0x15752: { next=0x15756;
if(memcmp(g_rom+pc,"\x61\x00\x32\x0c",4))return 0;
uint32_t target=0x18960u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15756u);
next=target;
slot=43;break;}
case 0x15756: { next=0x1575a;
if(memcmp(g_rom+pc,"\x61\x00\x11\x6a",4))return 0;
uint32_t target=0x168c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1575au);
next=target;
slot=44;break;}
case 0x1575a: { next=0x1575e;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x20",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[2]);
g_cpu.A[7]=base;
slot=45;break;}
case 0x1575e: { next=0x15760;
if(memcmp(g_rom+pc,"\x4e\x93",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[3] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15760u);
next=target;
slot=46;break;}
case 0x15760: { next=0x15764;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=47;break;}
case 0x15764: { next=0x15768;
if(memcmp(g_rom+pc,"\x65\x00\x32\x18",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1897eu:next;
slot=48;break;}
case 0x15776: { next=0x1577c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1577cu);
next=target;
slot=49;break;}
case 0x1577c: { next=0x15780;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x14",4))return 0;
uint32_t target=0x16192u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15780u);
next=target;
slot=50;break;}
case 0x15780: { next=0x15786;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x28",6))return 0;
uint32_t target=0x28e28u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15786u);
next=target;
slot=51;break;}
case 0x15786: { next=0x1578a;
if(memcmp(g_rom+pc,"\x64\x00\x07\x38",4))return 0;
next=((g_cpu.SR&1)==0)?0x15ec0u:next;
slot=52;break;}
case 0x1578a: { next=0x1578c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=53;break;}
case 0x1578c: { next=0x15792;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15792u);
next=target;
slot=54;break;}
case 0x15792: { next=0x15796;
if(memcmp(g_rom+pc,"\x61\x00\x31\xcc",4))return 0;
uint32_t target=0x18960u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15796u);
next=target;
slot=55;break;}
case 0x15796: { next=0x1579a;
if(memcmp(g_rom+pc,"\x61\x00\x11\x2a",4))return 0;
uint32_t target=0x168c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1579au);
next=target;
slot=56;break;}
case 0x1579a: { next=0x1579e;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x1a",4))return 0;
uint32_t target=0x161b6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1579eu);
next=target;
slot=57;break;}
case 0x1579e: { next=0x157a2;
if(memcmp(g_rom+pc,"\x0c\x45\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=58;break;}
case 0x157a2: { next=0x157a6;
if(memcmp(g_rom+pc,"\x65\x00\xfa\x6a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1520eu:next;
slot=59;break;}
case 0x157a6: { next=0x157aa;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x20",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[2]);
g_cpu.A[7]=base;
slot=60;break;}
case 0x157aa: { next=0x157ac;
if(memcmp(g_rom+pc,"\x4e\x93",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[3] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x157acu);
next=target;
slot=61;break;}
case 0x157ac: { next=0x157b0;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=62;break;}
case 0x157b0: { next=0x157b4;
if(memcmp(g_rom+pc,"\x65\x00\x31\xcc",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1897eu:next;
slot=63;break;}
case 0x157b4: { next=0x157b6;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=64;break;}
case 0x157b6: { next=0x157b8;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=65;break;}
case 0x157b8: { next=0x157bc;
if(memcmp(g_rom+pc,"\x66\x00\xff\xc6",4))return 0;
next=((g_cpu.SR&4)==0)?0x15780u:next;
slot=66;break;}
case 0x158dc: { next=0x158de;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=67;break;}
case 0x158de: { next=0x158e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x158e4u);
next=target;
slot=68;break;}
case 0x158e4: { next=0x158e8;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x20",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[2]);
g_cpu.A[7]=base;
slot=69;break;}
case 0x158e8: { next=0x158ea;
if(memcmp(g_rom+pc,"\x4e\x93",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[3] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x158eau);
next=target;
slot=70;break;}
case 0x158ea: { next=0x158ee;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=71;break;}
case 0x158ee: { next=0x158f2;
if(memcmp(g_rom+pc,"\x65\x00\x30\x8e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1897eu:next;
slot=72;break;}
case 0x158f2: { next=0x158f4;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=73;break;}
case 0x158f4: { next=0x158f6;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=74;break;}
case 0x158f6: { next=0x158fa;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe4",4))return 0;
next=((g_cpu.SR&4)==0)?0x158dcu:next;
slot=75;break;}
case 0x15900: { next=0x15906;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15906u);
next=target;
slot=76;break;}
case 0x15906: { next=0x1590a;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=77;break;}
case 0x1590a: { next=0x1590e;
if(memcmp(g_rom+pc,"\x62\x00\x0a\x8c",4))return 0;
next=((g_cpu.SR&5)==0)?0x16398u:next;
slot=78;break;}
case 0x1590e: { next=0x15912;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=79;break;}
case 0x15912: { next=0x15916;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=80;break;}
case 0x15916: { next=0x1591a;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=81;break;}
case 0x1591a: { next=0x1591e;
if(memcmp(g_rom+pc,"\x61\x00\x30\x38",4))return 0;
uint32_t target=0x18954u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1591eu);
next=target;
slot=82;break;}
case 0x1591e: { next=0x15922;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1592eu;
slot=83;break;}
case 0x15922: { next=0x15924;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=84;break;}
case 0x15924: { next=0x15928;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=85;break;}
case 0x15928: { next=0x1592e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xea\x66",6))return 0;
next=0x1ea66u;
slot=86;break;}
case 0x1592e: { next=0x15934;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=87;break;}
case 0x161de: { next=0x161e2;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=88;break;}
case 0x161e2: { next=0x161e6;
if(memcmp(g_rom+pc,"\x20\x36\x08\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=89;break;}
case 0x161e6: { next=0x161e8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=90;break;}
case 0x16d42: { next=0x16d48;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x02\xa2",6))return 0;
uint32_t value=m68k_read16(0xff02a2u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=91;break;}
case 0x16d48: { next=0x16d4a;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x16d56u:next;
slot=92;break;}
case 0x16d4a: { next=0x16d50;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\xd4",6))return 0;
uint32_t value=m68k_read16(0xfff5d4u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=93;break;}
case 0x16d50: { next=0x16d54;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0a",4))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=94;break;}
case 0x16d54: { next=0x16d56;
if(memcmp(g_rom+pc,"\x62\x10",2))return 0;
next=((g_cpu.SR&5)==0)?0x16d66u:next;
slot=95;break;}
case 0x16d56: { next=0x16d5c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x6d\x2e",6))return 0;
uint32_t value=0x16d2eu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=96;break;}
case 0x16d5c: { next=0x16d62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x5c\xf8",6))return 0;
uint32_t target=0x15cf8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16d62u);
next=target;
slot=97;break;}
case 0x16d62: { next=0x16d66;
if(memcmp(g_rom+pc,"\x64\x00\x19\xd0",4))return 0;
next=((g_cpu.SR&1)==0)?0x18734u:next;
slot=98;break;}
case 0x16d66: { next=0x16d6a;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=99;break;}
case 0x16d6a: { next=0x16d6e;
if(memcmp(g_rom+pc,"\x20\x36\x08\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=100;break;}
case 0x16d6e: { next=0x16d72;
if(memcmp(g_rom+pc,"\x67\x00\x00\x32",4))return 0;
next=((g_cpu.SR&4)!=0)?0x16da2u:next;
slot=101;break;}
case 0x16d72: { next=0x16d78;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x00",6))return 0;
uint32_t target=0x16300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16d78u);
next=target;
slot=102;break;}
case 0x16d78: { next=0x16d7c;
if(memcmp(g_rom+pc,"\x65\x00\x00\xa4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x16e1eu:next;
slot=103;break;}
case 0x16d7c: { next=0x16d82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x5c",6))return 0;
uint32_t target=0x1635cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16d82u);
next=target;
slot=104;break;}
case 0x16d82: { next=0x16d86;
if(memcmp(g_rom+pc,"\x65\x00\x01\x66",4))return 0;
next=((g_cpu.SR&1)!=0)?0x16eeau:next;
slot=105;break;}
case 0x16d86: { next=0x16d8a;
if(memcmp(g_rom+pc,"\x61\x00\x1b\xe4",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16d8au);
next=target;
slot=106;break;}
case 0x16d8a: { next=0x16d90;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x60",6))return 0;
uint32_t b=0x60u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=107;break;}
case 0x16d90: { next=0x16d94;
if(memcmp(g_rom+pc,"\x65\x00\xe6\xc4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15456u:next;
slot=108;break;}
case 0x16d94: { next=0x16d9a;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xb0",6))return 0;
uint32_t b=0xb0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=109;break;}
case 0x16d9a: { next=0x16d9c;
if(memcmp(g_rom+pc,"\x65\x12",2))return 0;
next=((g_cpu.SR&1)!=0)?0x16daeu:next;
slot=110;break;}
case 0x16d9c: { next=0x16da2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x87\x34",6))return 0;
next=0x18734u;
slot=111;break;}
case 0x16da2: { next=0x16da4;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=112;break;}
case 0x16da4: { next=0x16da8;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x2c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=113;break;}
case 0x16da8: { next=0x16dae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x87\x34",6))return 0;
next=0x18734u;
slot=114;break;}
case 0x16dae: { next=0x16db0;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=115;break;}
case 0x16db0: { next=0x16db4;
if(memcmp(g_rom+pc,"\x32\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=116;break;}
case 0x16db4: { next=0x16db8;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x04",4))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=117;break;}
case 0x16db8: { next=0x16dba;
if(memcmp(g_rom+pc,"\x67\x4e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x16e08u:next;
slot=118;break;}
case 0x16dba: { next=0x16dbc;
if(memcmp(g_rom+pc,"\x70\x19",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x19;
render_nz(g_cpu.D[0],4);
slot=119;break;}
case 0x16dbc: { next=0x16dc0;
if(memcmp(g_rom+pc,"\x32\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=120;break;}
case 0x16dc0: { next=0x16dc4;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=121;break;}
case 0x16dc4: { next=0x16dc6;
if(memcmp(g_rom+pc,"\x67\x42",2))return 0;
next=((g_cpu.SR&4)!=0)?0x16e08u:next;
slot=122;break;}
case 0x16dc6: { next=0x16dc8;
if(memcmp(g_rom+pc,"\x70\x16",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[0],4);
slot=123;break;}
case 0x16dc8: { next=0x16dcc;
if(memcmp(g_rom+pc,"\x32\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=124;break;}
case 0x16dcc: { next=0x16dd0;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x0d",4))return 0;
uint32_t b=0xdu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=125;break;}
case 0x16dd0: { next=0x16dd2;
if(memcmp(g_rom+pc,"\x67\x1e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x16df0u:next;
slot=126;break;}
case 0x16dd2: { next=0x16dd8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x55\x54",6))return 0;
next=0x15554u;
slot=127;break;}
case 0x16e1e: { next=0x16e24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x61\xde",6))return 0;
uint32_t target=0x161deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16e24u);
next=target;
slot=128;break;}
case 0x16e24: { next=0x16e28;
if(memcmp(g_rom+pc,"\x6e\x00\x19\x0e",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x18734u:next;
slot=129;break;}
case 0x16e28: { next=0x16e2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16e2eu);
next=target;
slot=130;break;}
case 0x16e2e: { next=0x16e32;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=131;break;}
case 0x16e32: { next=0x16e36;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0d",4))return 0;
uint32_t b=0xdu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=132;break;}
case 0x16e36: { next=0x16e38;
if(memcmp(g_rom+pc,"\x67\x0a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x16e42u:next;
slot=133;break;}
case 0x16e38: { next=0x16e3e;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=134;break;}
case 0x16e3e: { next=0x16e42;
if(memcmp(g_rom+pc,"\x65\x00\xed\x98",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15bd8u:next;
slot=135;break;}
case 0x16e42: { next=0x16e48;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x90",6))return 0;
uint32_t b=0x90u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=136;break;}
case 0x16e48: { next=0x16e4c;
if(memcmp(g_rom+pc,"\x65\x00\xed\x16",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15b60u:next;
slot=137;break;}
case 0x16e4c: { next=0x16e52;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x6e\x60",6))return 0;
uint32_t value=0x16e60u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=138;break;}
case 0x16e52: { next=0x16e58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16e58u);
next=target;
slot=139;break;}
case 0x16e58: { next=0x16e5c;
if(memcmp(g_rom+pc,"\x67\x00\x18\xda",4))return 0;
next=((g_cpu.SR&4)!=0)?0x18734u:next;
slot=140;break;}
case 0x16e5c: { next=0x16e60;
if(memcmp(g_rom+pc,"\x4e\xf6\x08\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0));
slot=141;break;}
case 0x16eea: { next=0x16ef0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16ef0u);
next=target;
slot=142;break;}
case 0x16ef0: { next=0x16ef6;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x48",6))return 0;
uint32_t b=0x48u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=143;break;}
case 0x16ef6: { next=0x16efa;
if(memcmp(g_rom+pc,"\x65\x00\xec\xca",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15bc2u:next;
slot=144;break;}
case 0x16efa: { next=0x16f00;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x88",6))return 0;
uint32_t b=0x88u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=145;break;}
case 0x16f00: { next=0x16f04;
if(memcmp(g_rom+pc,"\x65\x00\xe5\x54",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15456u:next;
slot=146;break;}
case 0x16f04: { next=0x16f0a;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xc0",6))return 0;
uint32_t b=0xc0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=147;break;}
case 0x16f0a: { next=0x16f0c;
if(memcmp(g_rom+pc,"\x62\x22",2))return 0;
next=((g_cpu.SR&5)==0)?0x16f2eu:next;
slot=148;break;}
case 0x16f2e: { next=0x16f34;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\xf4",6))return 0;
uint32_t value=0x1f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=149;break;}
case 0x16f34: { next=0x16f3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x16f3au);
next=target;
slot=150;break;}
case 0x16f3a: { next=0x16f3e;
if(memcmp(g_rom+pc,"\x65\x00\xe6\x18",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15554u:next;
slot=151;break;}
case 0x170e4: { next=0x170ea;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[2]=value;
slot=152;break;}
case 0x170ea: { next=0x170f0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\x71\x16",6))return 0;
uint32_t value=0x17116u & 0xffffffffu;
g_cpu.A[3]=value;
slot=153;break;}
case 0x170f0: { next=0x170f4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x17100u;
slot=154;break;}
case 0x170f4: { next=0x170f6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=155;break;}
case 0x170f6: { next=0x170fa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=156;break;}
case 0x170fa: { next=0x17100;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x57\x32",6))return 0;
next=0x15732u;
slot=157;break;}
case 0x17100: { next=0x17104;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x17110u;
slot=158;break;}
case 0x17104: { next=0x17106;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=159;break;}
case 0x17106: { next=0x1710a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=160;break;}
case 0x1710a: { next=0x17110;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe6\x32",6))return 0;
next=0x1e632u;
slot=161;break;}
case 0x17110: { next=0x17116;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=162;break;}
case 0x17116: { next=0x1711a;
if(memcmp(g_rom+pc,"\x61\x00\x18\x54",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1711au);
next=target;
slot=163;break;}
case 0x1711a: { next=0x1711e;
if(memcmp(g_rom+pc,"\x0c\x43\x00\xb0",4))return 0;
uint32_t b=0xb0u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=164;break;}
case 0x1711e: { next=0x17122;
if(memcmp(g_rom+pc,"\x62\x00\xf2\x6e",4))return 0;
next=((g_cpu.SR&5)==0)?0x1638eu:next;
slot=165;break;}
case 0x17122: { next=0x17128;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x63\x94",6))return 0;
next=0x16394u;
slot=166;break;}
case 0x1719e: { next=0x171a4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[2]=value;
slot=167;break;}
case 0x171a4: { next=0x171aa;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\x71\xde",6))return 0;
uint32_t value=0x171deu & 0xffffffffu;
g_cpu.A[3]=value;
slot=168;break;}
case 0x171aa: { next=0x171ae;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x171bau;
slot=169;break;}
case 0x171ae: { next=0x171b0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=170;break;}
case 0x171b0: { next=0x171b4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=171;break;}
case 0x171b4: { next=0x171ba;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x57\x76",6))return 0;
next=0x15776u;
slot=172;break;}
case 0x171ba: { next=0x171be;
if(memcmp(g_rom+pc,"\x61\x00\x17\xb0",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x171beu);
next=target;
slot=173;break;}
case 0x171be: { next=0x171c4;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xb0",6))return 0;
uint32_t b=0xb0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=174;break;}
case 0x171c4: { next=0x171c8;
if(memcmp(g_rom+pc,"\x65\x00\x17\x88",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1894eu:next;
slot=175;break;}
case 0x171de: { next=0x171e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x61\xde",6))return 0;
uint32_t target=0x161deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x171e4u);
next=target;
slot=176;break;}
case 0x171e4: { next=0x171e8;
if(memcmp(g_rom+pc,"\x6b\x00\xf1\xa8",4))return 0;
next=((g_cpu.SR&8)!=0)?0x1638eu:next;
slot=177;break;}
case 0x171e8: { next=0x171ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x63\x94",6))return 0;
next=0x16394u;
slot=178;break;}
case 0x1820a: { next=0x1820e;
if(memcmp(g_rom+pc,"\x4e\xba\x06\x02",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1820eu);
next=target;
slot=179;break;}
case 0x18216: { next=0x1821c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x00",6))return 0;
uint32_t target=0x16300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1821cu);
next=target;
slot=180;break;}
case 0x1821c: { next=0x1821e;
if(memcmp(g_rom+pc,"\x65\x20",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1823eu:next;
slot=181;break;}
case 0x1821e: { next=0x18224;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18224u);
next=target;
slot=182;break;}
case 0x18224: { next=0x1822a;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=183;break;}
case 0x1822a: { next=0x1822e;
if(memcmp(g_rom+pc,"\x65\x00\xde\x44",4))return 0;
next=((g_cpu.SR&1)!=0)?0x16070u:next;
slot=184;break;}
case 0x1822e: { next=0x18234;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x2a",6))return 0;
uint32_t target=0x1632au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18234u);
next=target;
slot=185;break;}
case 0x18234: { next=0x18238;
if(memcmp(g_rom+pc,"\x64\x00\xd3\x2e",4))return 0;
next=((g_cpu.SR&1)==0)?0x15564u:next;
slot=186;break;}
case 0x1823e: { next=0x18244;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x2a",6))return 0;
uint32_t target=0x1632au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18244u);
next=target;
slot=187;break;}
case 0x18244: { next=0x18248;
if(memcmp(g_rom+pc,"\x65\x00\xde\x2a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x16070u:next;
slot=188;break;}
case 0x18248: { next=0x1824e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1824eu);
next=target;
slot=189;break;}
case 0x1824e: { next=0x18252;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=190;break;}
case 0x18252: { next=0x18256;
if(memcmp(g_rom+pc,"\x65\x00\xde\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x16070u:next;
slot=191;break;}
case 0x18256: { next=0x1825a;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=192;break;}
case 0x1825a: { next=0x1825e;
if(memcmp(g_rom+pc,"\x20\x36\x08\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=193;break;}
case 0x1825e: { next=0x18262;
if(memcmp(g_rom+pc,"\x6b\x00\x00\x68",4))return 0;
next=((g_cpu.SR&8)!=0)?0x182c8u:next;
slot=194;break;}
case 0x182c8: { next=0x182ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xbe",6))return 0;
uint32_t target=0x298beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x182ceu);
next=target;
slot=195;break;}
case 0x182ce: { next=0x182d2;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x38",4))return 0;
uint32_t b=0x38u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=196;break;}
case 0x182d2: { next=0x182d6;
if(memcmp(g_rom+pc,"\x62\x00\x00\x58",4))return 0;
next=((g_cpu.SR&5)==0)?0x1832cu:next;
slot=197;break;}
case 0x182d6: { next=0x182da;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x182e6u;
slot=198;break;}
case 0x182da: { next=0x182dc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=199;break;}
case 0x182dc: { next=0x182e0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=200;break;}
case 0x182e0: { next=0x182e6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xaa\x00",6))return 0;
next=0x1aa00u;
slot=201;break;}
case 0x182e6: { next=0x182ec;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\x83\x0e",6))return 0;
uint32_t value=0x1830eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=202;break;}
case 0x182ec: { next=0x182f2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[2]=value;
slot=203;break;}
case 0x182f2: { next=0x182f6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18302u;
slot=204;break;}
case 0x182f6: { next=0x182f8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=205;break;}
case 0x182f8: { next=0x182fc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=206;break;}
case 0x182fc: { next=0x18302;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x58\xdc",6))return 0;
next=0x158dcu;
slot=207;break;}
case 0x18302: { next=0x18308;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x60\x5a",6))return 0;
uint32_t target=0x1605au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18308u);
next=target;
slot=208;break;}
case 0x1830e: { next=0x18314;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x89\x5a",6))return 0;
uint32_t target=0x1895au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18314u);
next=target;
slot=209;break;}
case 0x18314: { next=0x18318;
if(memcmp(g_rom+pc,"\x0c\x41\x05\x0a",4))return 0;
uint32_t b=0x50au & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=210;break;}
case 0x18318: { next=0x1831c;
if(memcmp(g_rom+pc,"\x67\x00\xe0\x7a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x16394u:next;
slot=211;break;}
case 0x1831c: { next=0x18322;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18322u);
next=target;
slot=212;break;}
case 0x18322: { next=0x18326;
if(memcmp(g_rom+pc,"\x64\x00\xe0\x70",4))return 0;
next=((g_cpu.SR&1)==0)?0x16394u:next;
slot=213;break;}
case 0x18326: { next=0x1832c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x63\x8e",6))return 0;
next=0x1638eu;
slot=214;break;}
case 0x18b98: { next=0x18b9e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\xf4",6))return 0;
uint32_t value=0x1f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=215;break;}
case 0x18b9e: { next=0x18ba4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18ba4u);
next=target;
slot=216;break;}
case 0x18ba4: { next=0x18ba8;
if(memcmp(g_rom+pc,"\x65\x00\x01\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x18cc2u:next;
slot=217;break;}
case 0x18ba8: { next=0x18bac;
if(memcmp(g_rom+pc,"\x4e\xba\xd1\x84",4))return 0;
uint32_t target=0x15d2eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18bacu);
next=target;
slot=218;break;}
case 0x19ba6: { next=0x19bac;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x03\x20",6))return 0;
uint32_t value=0x320u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=219;break;}
case 0x19bac: { next=0x19bb2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19bb2u);
next=target;
slot=220;break;}
case 0x19bb2: { next=0x19bb6;
if(memcmp(g_rom+pc,"\x64\x00\x0b\x5a",4))return 0;
next=((g_cpu.SR&1)==0)?0x1a70eu:next;
slot=221;break;}
case 0x19bb6: { next=0x19bba;
if(memcmp(g_rom+pc,"\x61\x00\x01\x56",4))return 0;
uint32_t target=0x19d0eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19bbau);
next=target;
slot=222;break;}
case 0x19bba: { next=0x19bbc;
if(memcmp(g_rom+pc,"\x64\x16",2))return 0;
next=((g_cpu.SR&1)==0)?0x19bd2u:next;
slot=223;break;}
case 0x19bbc: { next=0x19bc2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19bc2u);
next=target;
slot=224;break;}
case 0x19bc2: { next=0x19bc8;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x70",6))return 0;
uint32_t b=0x70u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=225;break;}
case 0x19bc8: { next=0x19bcc;
if(memcmp(g_rom+pc,"\x65\x00\xf4\xaa",4))return 0;
next=((g_cpu.SR&1)!=0)?0x19074u:next;
slot=226;break;}
case 0x19bcc: { next=0x19bd2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x8f\x8e",6))return 0;
next=0x18f8eu;
slot=227;break;}
case 0x19d0e: { next=0x19d14;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x9d\x1e",6))return 0;
uint32_t value=0x19d1eu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=228;break;}
case 0x19d14: { next=0x19d18;
if(memcmp(g_rom+pc,"\x61\x00\x09\xc0",4))return 0;
uint32_t target=0x1a6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19d18u);
next=target;
slot=229;break;}
case 0x19d18: { next=0x19d1e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x9d\x00",6))return 0;
next=0x19d00u;
slot=230;break;}
case 0x19fb6: { next=0x19fbc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\xf4",6))return 0;
uint32_t value=0x1f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=231;break;}
case 0x19fbc: { next=0x19fc2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19fc2u);
next=target;
slot=232;break;}
case 0x19fc2: { next=0x19fc6;
if(memcmp(g_rom+pc,"\x64\x00\x07\x4a",4))return 0;
next=((g_cpu.SR&1)==0)?0x1a70eu:next;
slot=233;break;}
case 0x19fc6: { next=0x19fca;
if(memcmp(g_rom+pc,"\x61\x00\x07\x4c",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x19fcau);
next=target;
slot=234;break;}
case 0x19fca: { next=0x19fd0;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x90",6))return 0;
uint32_t b=0x90u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=235;break;}
case 0x19fd0: { next=0x19fd4;
if(memcmp(g_rom+pc,"\x62\x00\x07\x3c",4))return 0;
next=((g_cpu.SR&5)==0)?0x1a70eu:next;
slot=236;break;}
case 0x19fd4: { next=0x19fda;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[2]=value;
slot=237;break;}
case 0x19fda: { next=0x19fe0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\x62\x82",6))return 0;
uint32_t value=0x16282u & 0xffffffffu;
g_cpu.A[3]=value;
slot=238;break;}
case 0x19fe0: { next=0x19fe4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x19ff0u;
slot=239;break;}
case 0x19fe4: { next=0x19fe6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=240;break;}
case 0x19fe6: { next=0x19fea;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=241;break;}
case 0x19fea: { next=0x19ff0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x58\x82",6))return 0;
next=0x15882u;
slot=242;break;}
case 0x19ff0: { next=0x19ff6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x97\x28",6))return 0;
next=0x19728u;
slot=243;break;}
case 0x1a020: { next=0x1a026;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x00",6))return 0;
uint32_t target=0x16300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a026u);
next=target;
slot=244;break;}
case 0x1a026: { next=0x1a02a;
if(memcmp(g_rom+pc,"\x64\x00\x06\xe6",4))return 0;
next=((g_cpu.SR&1)==0)?0x1a70eu:next;
slot=245;break;}
case 0x1a02a: { next=0x1a02e;
if(memcmp(g_rom+pc,"\x61\x00\x01\x7c",4))return 0;
uint32_t target=0x1a1a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a02eu);
next=target;
slot=246;break;}
case 0x1a02e: { next=0x1a032;
if(memcmp(g_rom+pc,"\x64\x00\x06\xde",4))return 0;
next=((g_cpu.SR&1)==0)?0x1a70eu:next;
slot=247;break;}
case 0x1a032: { next=0x1a036;
if(memcmp(g_rom+pc,"\x61\x00\x06\xe0",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a036u);
next=target;
slot=248;break;}
case 0x1a036: { next=0x1a03c;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=249;break;}
case 0x1a03c: { next=0x1a040;
if(memcmp(g_rom+pc,"\x62\x00\x06\xd0",4))return 0;
next=((g_cpu.SR&5)==0)?0x1a70eu:next;
slot=250;break;}
case 0x1a040: { next=0x1a046;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x98\x9c",6))return 0;
next=0x1989cu;
slot=251;break;}
case 0x1a100: { next=0x1a106;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x9d\x26",6))return 0;
uint32_t target=0x19d26u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a106u);
next=target;
slot=252;break;}
case 0x1a106: { next=0x1a10a;
if(memcmp(g_rom+pc,"\x65\x00\xe6\x2c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x18734u:next;
slot=253;break;}
case 0x1a10a: { next=0x1a110;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x00",6))return 0;
uint32_t target=0x16300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a110u);
next=target;
slot=254;break;}
case 0x1a110: { next=0x1a112;
if(memcmp(g_rom+pc,"\x64\x1c",2))return 0;
next=((g_cpu.SR&1)==0)?0x1a12eu:next;
slot=255;break;}
case 0x1a112: { next=0x1a116;
if(memcmp(g_rom+pc,"\x61\x00\x06\x00",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a116u);
next=target;
slot=256;break;}
case 0x1a116: { next=0x1a11c;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x70",6))return 0;
uint32_t b=0x70u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=257;break;}
case 0x1a11c: { next=0x1a120;
if(memcmp(g_rom+pc,"\x62\x00\x05\xea",4))return 0;
next=((g_cpu.SR&5)==0)?0x1a708u:next;
slot=258;break;}
case 0x1a120: { next=0x1a124;
if(memcmp(g_rom+pc,"\x4e\xba\xbc\x0c",4))return 0;
uint32_t target=0x15d2eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a124u);
next=target;
slot=259;break;}
case 0x1a12e: { next=0x1a132;
if(memcmp(g_rom+pc,"\x61\x00\x05\xe4",4))return 0;
uint32_t target=0x1a714u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a132u);
next=target;
slot=260;break;}
case 0x1a132: { next=0x1a138;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=261;break;}
case 0x1a138: { next=0x1a13c;
if(memcmp(g_rom+pc,"\x62\x00\x05\xd4",4))return 0;
next=((g_cpu.SR&5)==0)?0x1a70eu:next;
slot=262;break;}
case 0x1a13c: { next=0x1a142;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x60\x70",6))return 0;
next=0x16070u;
slot=263;break;}
case 0x1a28c: { next=0x1a292;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a292u);
next=target;
slot=264;break;}
case 0x1a292: { next=0x1a296;
if(memcmp(g_rom+pc,"\x65\x00\xff\xc8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a25cu:next;
slot=265;break;}
case 0x1a296: { next=0x1a29c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a29cu);
next=target;
slot=266;break;}
case 0x1a29c: { next=0x1a2a2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x02",6))return 0;
uint32_t value=0x30002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=267;break;}
case 0x1a2a2: { next=0x1a2a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xe6",6))return 0;
uint32_t target=0x281e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a2a8u);
next=target;
slot=268;break;}
case 0x1a2a8: { next=0x1a2ae;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=269;break;}
case 0x1a2ae: { next=0x1a2b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a2b4u);
next=target;
slot=270;break;}
case 0x1a2b4: { next=0x1a2ba;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=271;break;}
case 0x1a2ba: { next=0x1a2c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a2c0u);
next=target;
slot=272;break;}
case 0x1a2c0: { next=0x1a2c6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=273;break;}
case 0x1a2c6: { next=0x1a2ca;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a2d6u;
slot=274;break;}
case 0x1a2ca: { next=0x1a2cc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=275;break;}
case 0x1a2cc: { next=0x1a2d0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=276;break;}
case 0x1a2d0: { next=0x1a2d6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=277;break;}
case 0x1a2d6: { next=0x1a2d8;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=278;break;}
case 0x1a2d8: { next=0x1a2da;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=279;break;}
case 0x1a2da: { next=0x1a2e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a2e0u);
next=target;
slot=280;break;}
case 0x1a2e0: { next=0x1a2e2;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=281;break;}
case 0x1a2e2: { next=0x1a2e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a2e8u);
next=target;
slot=282;break;}
case 0x1a2e8: { next=0x1a2ec;
if(memcmp(g_rom+pc,"\x65\x00\x04\x18",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a702u:next;
slot=283;break;}
case 0x1a2ec: { next=0x1a2f0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a2fcu;
slot=284;break;}
case 0x1a2f0: { next=0x1a2f2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=285;break;}
case 0x1a2f2: { next=0x1a2f6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=286;break;}
case 0x1a2f6: { next=0x1a2fc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x57\xee",6))return 0;
next=0x157eeu;
slot=287;break;}
case 0x1a2fc: { next=0x1a300;
if(memcmp(g_rom+pc,"\x60\x00\x04\x04",4))return 0;
next=(1)?0x1a702u:next;
slot=288;break;}
case 0x1a368: { next=0x1a36e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a36eu);
next=target;
slot=289;break;}
case 0x1a36e: { next=0x1a372;
if(memcmp(g_rom+pc,"\x65\x00\xfe\xec",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a25cu:next;
slot=290;break;}
case 0x1a372: { next=0x1a378;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a378u);
next=target;
slot=291;break;}
case 0x1a378: { next=0x1a37e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=292;break;}
case 0x1a37e: { next=0x1a384;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a384u);
next=target;
slot=293;break;}
case 0x1a384: { next=0x1a388;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1c",4))return 0;
uint32_t value=0x1cu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=294;break;}
case 0x1a388: { next=0x1a38e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a38eu);
next=target;
slot=295;break;}
case 0x1a38e: { next=0x1a394;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x02",6))return 0;
uint32_t value=0x30002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=296;break;}
case 0x1a394: { next=0x1a398;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a3a4u;
slot=297;break;}
case 0x1a398: { next=0x1a39a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=298;break;}
case 0x1a39a: { next=0x1a39e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=299;break;}
case 0x1a39e: { next=0x1a3a4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=300;break;}
case 0x1a3a4: { next=0x1a3a6;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=301;break;}
case 0x1a3a6: { next=0x1a3ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a3acu);
next=target;
slot=302;break;}
case 0x1a3ac: { next=0x1a3ae;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=303;break;}
case 0x1a3ae: { next=0x1a3b2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a3beu;
slot=304;break;}
case 0x1a3b2: { next=0x1a3b4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=305;break;}
case 0x1a3b4: { next=0x1a3b8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=306;break;}
case 0x1a3b8: { next=0x1a3be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=307;break;}
case 0x1a3be: { next=0x1a3c2;
if(memcmp(g_rom+pc,"\x10\x2d\x00\x72",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[5] + (114)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=308;break;}
case 0x1a3c2: { next=0x1a3c6;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=309;break;}
case 0x1a3c6: { next=0x1a3ca;
if(memcmp(g_rom+pc,"\x65\x00\x03\x3a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a702u:next;
slot=310;break;}
case 0x1a424: { next=0x1a426;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=311;break;}
case 0x1a426: { next=0x1a42c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5a\xe6",6))return 0;
uint32_t target=0x25ae6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a42cu);
next=target;
slot=312;break;}
case 0x1a42c: { next=0x1a432;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=313;break;}
case 0x1a432: { next=0x1a438;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a438u);
next=target;
slot=314;break;}
case 0x1a438: { next=0x1a43e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a43eu);
next=target;
slot=315;break;}
case 0x1a43e: { next=0x1a444;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=316;break;}
case 0x1a444: { next=0x1a44a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a44au);
next=target;
slot=317;break;}
case 0x1a44a: { next=0x1a450;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x20",6))return 0;
uint32_t value=0x30020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=318;break;}
case 0x1a450: { next=0x1a454;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a460u;
slot=319;break;}
case 0x1a454: { next=0x1a456;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=320;break;}
case 0x1a456: { next=0x1a45a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=321;break;}
case 0x1a45a: { next=0x1a460;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=322;break;}
case 0x1a460: { next=0x1a466;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=323;break;}
case 0x1a466: { next=0x1a46c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a46cu);
next=target;
slot=324;break;}
case 0x1a46c: { next=0x1a472;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[1]=value;
slot=325;break;}
case 0x1a472: { next=0x1a476;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a482u;
slot=326;break;}
case 0x1a476: { next=0x1a478;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=327;break;}
case 0x1a478: { next=0x1a47c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=328;break;}
case 0x1a47c: { next=0x1a482;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=329;break;}
case 0x1a482: { next=0x1a488;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xde",6))return 0;
uint32_t target=0x292deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a488u);
next=target;
slot=330;break;}
case 0x1a488: { next=0x1a48a;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=331;break;}
case 0x1a48a: { next=0x1a48c;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=332;break;}
case 0x1a48c: { next=0x1a492;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a492u);
next=target;
slot=333;break;}
case 0x1a492: { next=0x1a494;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=334;break;}
case 0x1a494: { next=0x1a49a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a49au);
next=target;
slot=335;break;}
case 0x1a49a: { next=0x1a49e;
if(memcmp(g_rom+pc,"\x65\x00\x02\x66",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a702u:next;
slot=336;break;}
case 0x1a49e: { next=0x1a4a2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a4aeu;
slot=337;break;}
case 0x1a4a2: { next=0x1a4a4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=338;break;}
case 0x1a4a4: { next=0x1a4a8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=339;break;}
case 0x1a4a8: { next=0x1a4ae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x57\xee",6))return 0;
next=0x157eeu;
slot=340;break;}
case 0x1a4ae: { next=0x1a4b2;
if(memcmp(g_rom+pc,"\x60\x00\x02\x52",4))return 0;
next=(1)?0x1a702u:next;
slot=341;break;}
case 0x1a4fe: { next=0x1a500;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=342;break;}
case 0x1a500: { next=0x1a506;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a506u);
next=target;
slot=343;break;}
case 0x1a506: { next=0x1a50c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=344;break;}
case 0x1a50c: { next=0x1a512;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a512u);
next=target;
slot=345;break;}
case 0x1a512: { next=0x1a518;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a518u);
next=target;
slot=346;break;}
case 0x1a518: { next=0x1a51a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=347;break;}
case 0x1a51a: { next=0x1a520;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a520u);
next=target;
slot=348;break;}
case 0x1a520: { next=0x1a526;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=349;break;}
case 0x1a526: { next=0x1a52c;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf4\x00\x00",6))return 0;
uint32_t value=0xfff40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=350;break;}
case 0x1a52c: { next=0x1a532;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=351;break;}
case 0x1a532: { next=0x1a534;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=352;break;}
case 0x1a534: { next=0x1a53a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=353;break;}
case 0x1a53a: { next=0x1a53e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a54au;
slot=354;break;}
case 0x1a53e: { next=0x1a540;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=355;break;}
case 0x1a540: { next=0x1a544;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=356;break;}
case 0x1a544: { next=0x1a54a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=357;break;}
case 0x1a54a: { next=0x1a550;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6b\xdc",6))return 0;
next=0x26bdcu;
slot=358;break;}
case 0x1a620: { next=0x1a626;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a626u);
next=target;
slot=359;break;}
case 0x1a626: { next=0x1a628;
if(memcmp(g_rom+pc,"\x61\x54",2))return 0;
uint32_t target=0x1a67cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a628u);
next=target;
slot=360;break;}
case 0x1a628: { next=0x1a62a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=361;break;}
case 0x1a62a: { next=0x1a630;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a630u);
next=target;
slot=362;break;}
case 0x1a630: { next=0x1a636;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=363;break;}
case 0x1a636: { next=0x1a63c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a63cu);
next=target;
slot=364;break;}
case 0x1a63c: { next=0x1a642;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1c",6))return 0;
uint32_t value=0x1cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=365;break;}
case 0x1a642: { next=0x1a648;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a648u);
next=target;
slot=366;break;}
case 0x1a648: { next=0x1a64e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x02",6))return 0;
uint32_t value=0x30002u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=367;break;}
case 0x1a64e: { next=0x1a652;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a65eu;
slot=368;break;}
case 0x1a652: { next=0x1a654;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=369;break;}
case 0x1a654: { next=0x1a658;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=370;break;}
case 0x1a658: { next=0x1a65e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=371;break;}
case 0x1a65e: { next=0x1a660;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=372;break;}
case 0x1a660: { next=0x1a666;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a666u);
next=target;
slot=373;break;}
case 0x1a666: { next=0x1a668;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=374;break;}
case 0x1a668: { next=0x1a66c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a678u;
slot=375;break;}
case 0x1a66c: { next=0x1a66e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=376;break;}
case 0x1a66e: { next=0x1a672;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=377;break;}
case 0x1a672: { next=0x1a678;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=378;break;}
case 0x1a678: { next=0x1a67c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x88",4))return 0;
next=(1)?0x1a702u:next;
slot=379;break;}
case 0x1eb14: { next=0x1eb1a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf0",6))return 0;
uint32_t value=0xfff5f0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=380;break;}
case 0x1eb1a: { next=0x1eb20;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x36",6))return 0;
next=0x29736u;
slot=381;break;}
case 0x25210: { next=0x25218;
if(memcmp(g_rom+pc,"\x33\xfc\x8c\x89\x00\xc0\x00\x04",8))return 0;
uint32_t value=0x8c89u & 0xffffu;
m68k_write16(0xc00004u,(uint16_t)(value));
render_nz(value,2);
slot=382;break;}
case 0x25218: { next=0x2521e;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xa0\x2b",6))return 0;
m68k_write8(0xffa02bu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=383;break;}
case 0x2521e: { next=0x25224;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x92",6))return 0;
uint32_t target=0x10b92u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25224u);
next=target;
slot=384;break;}
case 0x25224: { next=0x2522a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x16",6))return 0;
uint32_t value=0x16u & 0xffffffffu;
g_cpu.A[1]=value;
slot=385;break;}
case 0x2522a: { next=0x25230;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25230u);
next=target;
slot=386;break;}
case 0x25230: { next=0x25232;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=387;break;}
case 0x25232: { next=0x25238;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25238u);
next=target;
slot=388;break;}
case 0x25238: { next=0x2523e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2523eu);
next=target;
slot=389;break;}
case 0x2523e: { next=0x25240;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=390;break;}
case 0x25240: { next=0x25244;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=391;break;}
case 0x25244: { next=0x2524a;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf4\x00\x00",6))return 0;
uint32_t value=0xfff40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=392;break;}
case 0x2524a: { next=0x2524e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=393;break;}
case 0x2524e: { next=0x25250;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=394;break;}
case 0x25250: { next=0x25256;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25256u);
next=target;
slot=395;break;}
case 0x25256: { next=0x2525a;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=396;break;}
case 0x2525a: { next=0x2525e;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=397;break;}
case 0x2525e: { next=0x25260;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=398;break;}
case 0x25260: { next=0x25264;
if(memcmp(g_rom+pc,"\x62\x00\xff\xec",4))return 0;
next=((g_cpu.SR&5)==0)?0x2524eu:next;
slot=399;break;}
case 0x25264: { next=0x2526a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xec",6))return 0;
uint32_t target=0x28becu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2526au);
next=target;
slot=400;break;}
case 0x2526a: { next=0x2526c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=401;break;}
case 0x2526c: { next=0x25270;
if(memcmp(g_rom+pc,"\x22\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=402;break;}
case 0x25270: { next=0x25276;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=403;break;}
case 0x25276: { next=0x2527c;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=404;break;}
case 0x2527c: { next=0x25280;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2528cu;
slot=405;break;}
case 0x25280: { next=0x25282;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=406;break;}
case 0x25282: { next=0x25286;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=407;break;}
case 0x25286: { next=0x2528c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=408;break;}
case 0x2528c: { next=0x25292;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xca\x08",6))return 0;
uint32_t value=0x1ca08u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=409;break;}
case 0x25292: { next=0x25294;
if(memcmp(g_rom+pc,"\x29\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=410;break;}
case 0x25294: { next=0x2529a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=411;break;}
case 0x2682a: { next=0x26830;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=412;break;}
case 0x26830: { next=0x26832;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=413;break;}
case 0x26832: { next=0x26834;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=414;break;}
case 0x26834: { next=0x2683a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2683au);
next=target;
slot=415;break;}
case 0x2683a: { next=0x26840;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26840u);
next=target;
slot=416;break;}
case 0x26840: { next=0x26846;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=417;break;}
case 0x26846: { next=0x2684c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2684cu);
next=target;
slot=418;break;}
case 0x2684c: { next=0x26852;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=419;break;}
case 0x26852: { next=0x26858;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26858u);
next=target;
slot=420;break;}
case 0x26858: { next=0x2685c;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=421;break;}
case 0x2685c: { next=0x26860;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=422;break;}
case 0x26860: { next=0x26866;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]=value;
slot=423;break;}
case 0x26866: { next=0x2686a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x26876u;
slot=424;break;}
case 0x2686a: { next=0x2686c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=425;break;}
case 0x2686c: { next=0x26870;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=426;break;}
case 0x26870: { next=0x26876;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6b\x0e",6))return 0;
next=0x26b0eu;
slot=427;break;}
case 0x26876: { next=0x2687c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=428;break;}
case 0x2687c: { next=0x26882;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x65\x80",6))return 0;
next=0x26580u;
slot=429;break;}
case 0x2690c: { next=0x26912;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[3]=value;
slot=430;break;}
case 0x26912: { next=0x26918;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26918u);
next=target;
slot=431;break;}
case 0x26918: { next=0x26922;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\x9a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25e9au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=432;break;}
case 0x26922: { next=0x26924;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=433;break;}
case 0x26924: { next=0x26926;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=434;break;}
case 0x26926: { next=0x2692c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2692cu);
next=target;
slot=435;break;}
case 0x2692c: { next=0x26932;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26932u);
next=target;
slot=436;break;}
case 0x26932: { next=0x26938;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=437;break;}
case 0x26938: { next=0x2693e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2693eu);
next=target;
slot=438;break;}
case 0x2693e: { next=0x26942;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=439;break;}
case 0x26942: { next=0x26946;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=440;break;}
case 0x26946: { next=0x2694a;
if(memcmp(g_rom+pc,"\x60\x00\x01\x66",4))return 0;
next=(1)?0x26aaeu:next;
slot=441;break;}
case 0x269b6: { next=0x269bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x92",6))return 0;
uint32_t target=0x28092u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x269bcu);
next=target;
slot=442;break;}
case 0x269bc: { next=0x269be;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=443;break;}
case 0x269be: { next=0x269c0;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=444;break;}
case 0x269c0: { next=0x269ca;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x6a\x1e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x26a1eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=445;break;}
case 0x269ca: { next=0x269d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x269d0u);
next=target;
slot=446;break;}
case 0x269d0: { next=0x269d6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=447;break;}
case 0x269d6: { next=0x269dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x269dcu);
next=target;
slot=448;break;}
case 0x269dc: { next=0x269e0;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=449;break;}
case 0x269e0: { next=0x269e4;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=450;break;}
case 0x269e4: { next=0x269e8;
if(memcmp(g_rom+pc,"\x60\x00\x00\xc8",4))return 0;
next=(1)?0x26aaeu:next;
slot=451;break;}
case 0x286cc: { next=0x286d2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x00\x9d",6))return 0;
uint32_t value=0x9du & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=452;break;}
case 0x286d2: { next=0x286d8;
if(memcmp(g_rom+pc,"\x30\x39\x00\xc0\x00\x08",6))return 0;
uint32_t value=m68k_read16(0xc00008u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=453;break;}
case 0x286d8: { next=0x286dc;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x3c",4))return 0;
uint32_t b=0x3cu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=454;break;}
case 0x286dc: { next=0x286de;
if(memcmp(g_rom+pc,"\x65\x02",2))return 0;
next=((g_cpu.SR&1)!=0)?0x286e0u:next;
slot=455;break;}
case 0x286de: { next=0x286e0;
if(memcmp(g_rom+pc,"\x72\x05",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[1],4);
slot=456;break;}
case 0x286e0: { next=0x286e2;
if(memcmp(g_rom+pc,"\x3f\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=457;break;}
case 0x286e2: { next=0x286e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x286e8u);
next=target;
slot=458;break;}
case 0x286e8: { next=0x286ea;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=459;break;}
case 0x286ea: { next=0x286f0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x07",6))return 0;
uint32_t value=0x7u & 0xffffffffu;
g_cpu.A[2]=value;
slot=460;break;}
case 0x286f0: { next=0x286f4;
if(memcmp(g_rom+pc,"\x60\x00\x01\x60",4))return 0;
next=(1)?0x28852u:next;
slot=461;break;}
case 0x2a204: { next=0x2a20a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x3a",6))return 0;
uint32_t target=0x2d93au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a20au);
next=target;
slot=462;break;}
case 0x2a20a: { next=0x2a20c;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=463;break;}
case 0x2a20c: { next=0x2a210;
if(memcmp(g_rom+pc,"\x21\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=464;break;}
case 0x2a210: { next=0x2a216;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=465;break;}
case 0x2a216: { next=0x2a21a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x66",4))return 0;
next=((g_cpu.SR&4)==0)?0x2a27eu:next;
slot=466;break;}
case 0x2a21a: { next=0x2a21c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=467;break;}
case 0x2a21c: { next=0x2a222;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x88",6))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a222u);
next=target;
slot=468;break;}
case 0x2a222: { next=0x2a228;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a228u);
next=target;
slot=469;break;}
case 0x2a228: { next=0x2a22c;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=470;break;}
case 0x2a22c: { next=0x2a22e;
if(memcmp(g_rom+pc,"\x2f\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=471;break;}
case 0x2a22e: { next=0x2a234;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a234u);
next=target;
slot=472;break;}
case 0x2a234: { next=0x2a23a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a23au);
next=target;
slot=473;break;}
case 0x2a23a: { next=0x2a23c;
if(memcmp(g_rom+pc,"\x22\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[1]=value;
render_nz(value,4);
slot=474;break;}
case 0x2a23c: { next=0x2a240;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=475;break;}
case 0x2a240: { next=0x2a242;
if(memcmp(g_rom+pc,"\x70\xd0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd0;
render_nz(g_cpu.D[0],4);
slot=476;break;}
case 0x2a242: { next=0x2a244;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=477;break;}
case 0x2a244: { next=0x2a24a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a24au);
next=target;
slot=478;break;}
case 0x2a24a: { next=0x2a250;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a250u);
next=target;
slot=479;break;}
case 0x2a250: { next=0x2a256;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a256u);
next=target;
slot=480;break;}
case 0x2a256: { next=0x2a258;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=481;break;}
case 0x2a258: { next=0x2a25e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a25eu);
next=target;
slot=482;break;}
case 0x2a25e: { next=0x2a262;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=483;break;}
case 0x2a262: { next=0x2a266;
if(memcmp(g_rom+pc,"\x20\x36\x08\x1c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (28)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=484;break;}
case 0x2a266: { next=0x2a26c;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x02\x65\x4c",6))return 0;
uint32_t b=0x2654cu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=485;break;}
case 0x2a26c: { next=0x2a270;
if(memcmp(g_rom+pc,"\x67\x00\xff\xba",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a228u:next;
slot=486;break;}
case 0x2a270: { next=0x2a272;
if(memcmp(g_rom+pc,"\x72\x05",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[1],4);
slot=487;break;}
case 0x2a272: { next=0x2a278;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0b\x00\x00",6))return 0;
uint32_t value=0xb0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=488;break;}
case 0x2a278: { next=0x2a27e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a27eu);
next=target;
slot=489;break;}
case 0x2a27e: { next=0x2a280;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=490;break;}
case 0x2a280: { next=0x2a286;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x88",6))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a286u);
next=target;
slot=491;break;}
case 0x2a286: { next=0x2a288;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=492;break;}
case 0x2a288: { next=0x2a28e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a28eu);
next=target;
slot=493;break;}
case 0x2a28e: { next=0x2a294;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfb\x00\x00",6))return 0;
uint32_t value=0xfffb0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=494;break;}
case 0x2a294: { next=0x2a298;
if(memcmp(g_rom+pc,"\x21\x41\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=495;break;}
case 0x2a298: { next=0x2a29c;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=496;break;}
case 0x2a29c: { next=0x2a29e;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=497;break;}
case 0x2a29e: { next=0x2a2a2;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=498;break;}
case 0x2a2a2: { next=0x2a2a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a2a8u);
next=target;
slot=499;break;}
case 0x2a2a8: { next=0x2a2aa;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=500;break;}
case 0x2a2aa: { next=0x2a2b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a2b0u);
next=target;
slot=501;break;}
case 0x2a2b0: { next=0x2a2b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x6a",6))return 0;
uint32_t target=0x2d96au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a2b6u);
next=target;
slot=502;break;}
case 0x2a2b6: { next=0x2a2ba;
if(memcmp(g_rom+pc,"\x65\x00\xff\xea",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2a2a2u:next;
slot=503;break;}
case 0x2a2ba: { next=0x2a2be;
if(memcmp(g_rom+pc,"\x60\x00\x35\xb4",4))return 0;
next=(1)?0x2d870u:next;
slot=504;break;}
case 0x2a512: { next=0x2a516;
if(memcmp(g_rom+pc,"\x60\x00\x33\x5c",4))return 0;
next=(1)?0x2d870u:next;
slot=505;break;}
case 0x2aae8: { next=0x2aaea;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=506;break;}
case 0x2aaea: { next=0x2aaee;
if(memcmp(g_rom+pc,"\x61\x00\x10\x32",4))return 0;
uint32_t target=0x2bb1eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aaeeu);
next=target;
slot=507;break;}
case 0x2aaee: { next=0x2aaf2;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=508;break;}
case 0x2aaf2: { next=0x2aaf8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aaf8u);
next=target;
slot=509;break;}
case 0x2aaf8: { next=0x2aafa;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=510;break;}
case 0x2aafa: { next=0x2aafe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ab0au;
slot=511;break;}
case 0x2aafe: { next=0x2ab00;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=512;break;}
case 0x2ab00: { next=0x2ab04;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=513;break;}
case 0x2ab04: { next=0x2ab0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=514;break;}
case 0x2ab0a: { next=0x2ab0c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=515;break;}
case 0x2ab0c: { next=0x2ab12;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ab12u);
next=target;
slot=516;break;}
case 0x2ab12: { next=0x2ab16;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x40",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
g_cpu.A[7]=base;
slot=517;break;}
case 0x2ab16: { next=0x2ab1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ab1cu);
next=target;
slot=518;break;}
case 0x2ab1c: { next=0x2ab1e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=519;break;}
case 0x2ab1e: { next=0x2ab22;
if(memcmp(g_rom+pc,"\x61\x00\x2f\x68",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ab22u);
next=target;
slot=520;break;}
case 0x2ab22: { next=0x2ab2c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xab\x4c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2ab4cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=521;break;}
case 0x2ab2c: { next=0x2ab30;
if(memcmp(g_rom+pc,"\x61\x00\x2d\xd6",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ab30u);
next=target;
slot=522;break;}
case 0x2ab30: { next=0x2ab34;
if(memcmp(g_rom+pc,"\x4c\xdf\x02\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=523;break;}
case 0x2ab34: { next=0x2ab36;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=524;break;}
case 0x2ab36: { next=0x2ab3a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ab46u;
slot=525;break;}
case 0x2ab3a: { next=0x2ab3c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=526;break;}
case 0x2ab3c: { next=0x2ab40;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=527;break;}
case 0x2ab40: { next=0x2ab46;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=528;break;}
case 0x2ab46: { next=0x2ab4c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=529;break;}
case 0x2ab4c: { next=0x2ab4e;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=530;break;}
case 0x2ab4e: { next=0x2ab54;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=531;break;}
case 0x2ab54: { next=0x2ab58;
if(memcmp(g_rom+pc,"\x61\x00\x2d\x70",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ab58u);
next=target;
slot=532;break;}
case 0x2ab58: { next=0x2ab5c;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=533;break;}
case 0x2ab5c: { next=0x2ab62;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\xab\x7e",6))return 0;
uint32_t value=0x2ab7eu & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=534;break;}
case 0x2ab62: { next=0x2ab66;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ab72u;
slot=535;break;}
case 0x2ab66: { next=0x2ab68;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=536;break;}
case 0x2ab68: { next=0x2ab6c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=537;break;}
case 0x2ab6c: { next=0x2ab72;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x50",6))return 0;
next=0x2d750u;
slot=538;break;}
case 0x2ab72: { next=0x2ab76;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=539;break;}
case 0x2ab76: { next=0x2ab7a;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x38",4))return 0;
uint32_t target=0x2b9b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ab7au);
next=target;
slot=540;break;}
case 0x2ab7a: { next=0x2ab7e;
if(memcmp(g_rom+pc,"\x60\x00\x2c\xf4",4))return 0;
next=(1)?0x2d870u:next;
slot=541;break;}
case 0x2ab7e: { next=0x2ab82;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=542;break;}
case 0x2ab82: { next=0x2ab88;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x50\x00",6))return 0;
uint32_t b=0x5000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=543;break;}
case 0x2ab88: { next=0x2ab8c;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=544;break;}
case 0x2ab8c: { next=0x2ab8e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=545;break;}
case 0x2ae10: { next=0x2ae12;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=546;break;}
case 0x2ae12: { next=0x2ae16;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.A[0]=value;
slot=547;break;}
case 0x2ae16: { next=0x2ae1c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=548;break;}
case 0x2ae1c: { next=0x2ae1e;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=549;break;}
case 0x2ae1e: { next=0x2ae20;
if(memcmp(g_rom+pc,"\x74\x02",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[2],4);
slot=550;break;}
case 0x2ae20: { next=0x2ae24;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ae30u;
slot=551;break;}
case 0x2ae24: { next=0x2ae26;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=552;break;}
case 0x2ae26: { next=0x2ae2a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=553;break;}
case 0x2ae2a: { next=0x2ae30;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=554;break;}
case 0x2ae30: { next=0x2ae32;
if(memcmp(g_rom+pc,"\x20\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[0]=value;
slot=555;break;}
case 0x2ae32: { next=0x2ae36;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=556;break;}
case 0x2ae36: { next=0x2ae3c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\xac",6))return 0;
uint32_t target=0x345acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ae3cu);
next=target;
slot=557;break;}
case 0x2ae3c: { next=0x2ae3e;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=558;break;}
case 0x2ae3e: { next=0x2ae44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ae44u);
next=target;
slot=559;break;}
case 0x2ae44: { next=0x2ae48;
if(memcmp(g_rom+pc,"\x60\x00\x2a\x2a",4))return 0;
next=(1)?0x2d870u:next;
slot=560;break;}
case 0x2afc8: { next=0x2afca;
if(memcmp(g_rom+pc,"\x44\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=561;break;}
case 0x3108a: { next=0x3108e;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (78)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=562;break;}
case 0x3108e: { next=0x31090;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=563;break;}
case 0x31090: { next=0x31094;
if(memcmp(g_rom+pc,"\x67\x00\x00\x8e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x31120u:next;
slot=564;break;}
case 0x31094: { next=0x31098;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(value));
render_nz(value,2);
slot=565;break;}
case 0x31098: { next=0x3109a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=566;break;}
case 0x3109a: { next=0x3109e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x310aau;
slot=567;break;}
case 0x3109e: { next=0x310a0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=568;break;}
case 0x310a0: { next=0x310a4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=569;break;}
case 0x310a4: { next=0x310aa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x11\xa2",6))return 0;
next=0x311a2u;
slot=570;break;}
case 0x310aa: { next=0x310ac;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=571;break;}
case 0x310ac: { next=0x310b2;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xff\xf5\x00",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xfff500u,(uint16_t)(value));
render_nz(value,2);
slot=572;break;}
case 0x310b2: { next=0x310b4;
if(memcmp(g_rom+pc,"\x7a\x04",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[5],4);
slot=573;break;}
case 0x310b4: { next=0x310b8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x310c4u;
slot=574;break;}
case 0x310b8: { next=0x310ba;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=575;break;}
case 0x310ba: { next=0x310be;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=576;break;}
case 0x310be: { next=0x310c4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x11\x6c",6))return 0;
next=0x3116cu;
slot=577;break;}
case 0x310c4: { next=0x310c6;
if(memcmp(g_rom+pc,"\x7a\x03",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[5],4);
slot=578;break;}
case 0x310c6: { next=0x310ca;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x310d6u;
slot=579;break;}
case 0x310ca: { next=0x310cc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=580;break;}
case 0x310cc: { next=0x310d0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=581;break;}
case 0x310d0: { next=0x310d6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x11\x6c",6))return 0;
next=0x3116cu;
slot=582;break;}
case 0x310d6: { next=0x310d8;
if(memcmp(g_rom+pc,"\x7a\x02",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[5],4);
slot=583;break;}
case 0x310d8: { next=0x310dc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x310e8u;
slot=584;break;}
case 0x310dc: { next=0x310de;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=585;break;}
case 0x310de: { next=0x310e2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=586;break;}
case 0x310e2: { next=0x310e8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x11\x6c",6))return 0;
next=0x3116cu;
slot=587;break;}
case 0x310e8: { next=0x310ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x310eeu);
next=target;
slot=588;break;}
case 0x310ee: { next=0x310f0;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=589;break;}
case 0x310f0: { next=0x310f2;
if(memcmp(g_rom+pc,"\x70\xf1",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf1;
render_nz(g_cpu.D[0],4);
slot=590;break;}
case 0x310f2: { next=0x310f8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x310f8u);
next=target;
slot=591;break;}
case 0x310f8: { next=0x310fc;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=592;break;}
case 0x310fc: { next=0x310fe;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=593;break;}
case 0x310fe: { next=0x31104;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31104u);
next=target;
slot=594;break;}
case 0x31104: { next=0x31108;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=595;break;}
case 0x31108: { next=0x3110a;
if(memcmp(g_rom+pc,"\x7a\x02",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[5],4);
slot=596;break;}
case 0x3110a: { next=0x3110e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3111au;
slot=597;break;}
case 0x3110e: { next=0x31110;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=598;break;}
case 0x31110: { next=0x31114;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=599;break;}
case 0x31114: { next=0x3111a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x11\x6c",6))return 0;
next=0x3116cu;
slot=600;break;}
case 0x3111a: { next=0x31120;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x10\x26",6))return 0;
next=0x31026u;
slot=601;break;}
case 0x3116c: { next=0x31170;
if(memcmp(g_rom+pc,"\x48\xe7\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[5]);
g_cpu.A[7]=base;
slot=602;break;}
case 0x31170: { next=0x31174;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x28",4))return 0;
uint32_t value=0x28u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=603;break;}
case 0x31174: { next=0x3117a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x24",6))return 0;
uint32_t target=0x29924u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3117au);
next=target;
slot=604;break;}
case 0x3117a: { next=0x3117c;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=605;break;}
case 0x3117c: { next=0x31180;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=606;break;}
case 0x31180: { next=0x31184;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x23",4))return 0;
uint32_t value=0x23u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=607;break;}
case 0x31184: { next=0x3118a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3118au);
next=target;
slot=608;break;}
case 0x3118a: { next=0x3118e;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x20",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=609;break;}
case 0x3118e: { next=0x31190;
if(memcmp(g_rom+pc,"\x28\x05",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=610;break;}
case 0x31190: { next=0x31192;
if(memcmp(g_rom+pc,"\xe5\x84",2))return 0;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[4]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=611;break;}
case 0x31192: { next=0x31194;
if(memcmp(g_rom+pc,"\xd3\xc4",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffffffffu;
g_cpu.A[1]+=value;
slot=612;break;}
case 0x31194: { next=0x31196;
if(memcmp(g_rom+pc,"\xe7\x85",2))return 0;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<3;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[5]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=613;break;}
case 0x31196: { next=0x31198;
if(memcmp(g_rom+pc,"\xd7\xc4",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffffffffu;
g_cpu.A[3]+=value;
slot=614;break;}
case 0x31198: { next=0x3119a;
if(memcmp(g_rom+pc,"\xd7\xc5",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
g_cpu.A[3]+=value;
slot=615;break;}
case 0x3119a: { next=0x311a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x311a0u);
next=target;
slot=616;break;}
case 0x311a0: { next=0x311a2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=617;break;}
case 0x464dc: { next=0x464de;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=618;break;}
case 0x464de: { next=0x464e2;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=619;break;}
case 0x464e2: { next=0x464e4;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=620;break;}
case 0x464e4: { next=0x464e6;
if(memcmp(g_rom+pc,"\x72\x90",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x90;
render_nz(g_cpu.D[1],4);
slot=621;break;}
case 0x464e6: { next=0x464ec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x464ecu);
next=target;
slot=622;break;}
case 0x464ec: { next=0x464f2;
if(memcmp(g_rom+pc,"\x00\x68\x02\x00\x00\x1e",6))return 0;
uint32_t b=0x200u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=623;break;}
case 0x464f2: { next=0x464f4;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=624;break;}
case 0x464f4: { next=0x464f6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=625;break;}
case 0x4fc26: { next=0x4fc28;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=626;break;}
case 0x4fc28: { next=0x4fc32;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xfd\x6c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4fd6cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=627;break;}
case 0x4fc32: { next=0x4fc38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc38u);
next=target;
slot=628;break;}
case 0x4fc38: { next=0x4fc3a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=629;break;}
case 0x4fd6c: { next=0x4fd70;
if(memcmp(g_rom+pc,"\x30\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[0]=(uint32_t)(int32_t)(int16_t)value;
slot=630;break;}
case 0x4fd70: { next=0x4fd74;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x0c",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[4]);
g_cpu.A[7]=base;
slot=631;break;}
case 0x4fd74: { next=0x4fd7a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x03\x00",6))return 0;
g_cpu.A[1]=0xff0300u;
slot=632;break;}
case 0x4fd7a: { next=0x4fd7c;
if(memcmp(g_rom+pc,"\x24\x51",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[2]=value;
slot=633;break;}
case 0x4fd7c: { next=0x4fd80;
if(memcmp(g_rom+pc,"\x22\x2a\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (12)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=634;break;}
case 0x4fd80: { next=0x4fd84;
if(memcmp(g_rom+pc,"\x26\x69\x00\x10",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (16)));
g_cpu.A[3]=value;
slot=635;break;}
case 0x4fd84: { next=0x4fd88;
if(memcmp(g_rom+pc,"\xd6\xfc\x0e\x00",4))return 0;
uint32_t value=0xe00u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=636;break;}
case 0x4fd88: { next=0x4fd8a;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=637;break;}
case 0x4fd8a: { next=0x4fd8c;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=638;break;}
case 0x4fd8c: { next=0x4fd8e;
if(memcmp(g_rom+pc,"\xd6\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=639;break;}
case 0x4fd8e: { next=0x4fd94;
if(memcmp(g_rom+pc,"\x49\xf9\x00\xff\x83\xc8",6))return 0;
g_cpu.A[4]=0xff83c8u;
slot=640;break;}
case 0x4fd94: { next=0x4fd98;
if(memcmp(g_rom+pc,"\x36\x29\x00\x24",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (36)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=641;break;}
case 0x4fd98: { next=0x4fd9e;
if(memcmp(g_rom+pc,"\x28\x3c\x66\x5a\x00\x03",6))return 0;
uint32_t value=0x665a0003u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=642;break;}
case 0x4fd9e: { next=0x4fda4;
if(memcmp(g_rom+pc,"\x45\xf9\x00\xff\x1a\xee",6))return 0;
g_cpu.A[2]=0xff1aeeu;
slot=643;break;}
case 0x4fda4: { next=0x4fda6;
if(memcmp(g_rom+pc,"\x7a\x04",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[5],4);
slot=644;break;}
case 0x4fda6: { next=0x4fda8;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=645;break;}
case 0x4fda8: { next=0x4fdaa;
if(memcmp(g_rom+pc,"\x74\x00",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[2],4);
slot=646;break;}
case 0x4fdaa: { next=0x4fdac;
if(memcmp(g_rom+pc,"\x28\xc4",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
g_cpu.A[4]+=4;
render_nz(value,4);
slot=647;break;}
case 0x4fdac: { next=0x4fdae;
if(memcmp(g_rom+pc,"\x28\xca",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
g_cpu.A[4]+=4;
render_nz(value,4);
slot=648;break;}
case 0x4fdae: { next=0x4fdb0;
if(memcmp(g_rom+pc,"\x7e\x01",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[7],4);
slot=649;break;}
case 0x4fdb0: { next=0x4fdb2;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=650;break;}
case 0x4fdb2: { next=0x4fdb4;
if(memcmp(g_rom+pc,"\xe7\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>13)&1;
uint32_t value=(a<<3)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=651;break;}
case 0x4fdb4: { next=0x4fdb6;
if(memcmp(g_rom+pc,"\x2a\x41",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[5]=value;
slot=652;break;}
case 0x4fdb6: { next=0x4fdb8;
if(memcmp(g_rom+pc,"\xda\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[5]+=(uint32_t)(int32_t)(int16_t)value;
slot=653;break;}
case 0x4fdb8: { next=0x4fdba;
if(memcmp(g_rom+pc,"\xda\xc2",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
g_cpu.A[5]+=(uint32_t)(int32_t)(int16_t)value;
slot=654;break;}
case 0x4fdba: { next=0x4fdbc;
if(memcmp(g_rom+pc,"\x30\x1d",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (0)));
g_cpu.A[5]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=655;break;}
case 0x4fdbc: { next=0x4fdbe;
if(memcmp(g_rom+pc,"\xd0\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=656;break;}
case 0x4fdbe: { next=0x4fdc0;
if(memcmp(g_rom+pc,"\x34\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
g_cpu.A[2]+=2;
render_nz(value,2);
slot=657;break;}
case 0x4fdc0: { next=0x4fdc2;
if(memcmp(g_rom+pc,"\x30\x1d",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (0)));
g_cpu.A[5]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=658;break;}
case 0x4fdc2: { next=0x4fdc4;
if(memcmp(g_rom+pc,"\xd0\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=659;break;}
case 0x4fdc4: { next=0x4fdc6;
if(memcmp(g_rom+pc,"\x34\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
g_cpu.A[2]+=2;
render_nz(value,2);
slot=660;break;}
case 0x4fdc6: { next=0x4fdca;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xe8",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fdb0u;
slot=661;break;}
case 0x4fdca: { next=0x4fdd0;
if(memcmp(g_rom+pc,"\x06\x84\x00\x80\x00\x00",6))return 0;
uint32_t b=0x800000u & 0xffffffffu;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[4]=value;
slot=662;break;}
case 0x4fdd0: { next=0x4fdd4;
if(memcmp(g_rom+pc,"\xd4\xfc\x00\x78",4))return 0;
uint32_t value=0x78u & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=663;break;}
case 0x4fdd4: { next=0x4fdd6;
if(memcmp(g_rom+pc,"\x74\x04",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[2],4);
slot=664;break;}
case 0x4fdd6: { next=0x4fdd8;
if(memcmp(g_rom+pc,"\x59\x4b",2))return 0;
g_cpu.A[3]-=4;
slot=665;break;}
case 0x4fdd8: { next=0x4fddc;
if(memcmp(g_rom+pc,"\x51\xce\xff\xd0",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fdaau;
slot=666;break;}
case 0x4fddc: { next=0x4fde0;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=667;break;}
case 0x4fde0: { next=0x4fde4;
if(memcmp(g_rom+pc,"\x51\xcd\xff\xc4",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[5]-1);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fda6u;
slot=668;break;}
case 0x4fde4: { next=0x4fdec;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x32",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa032u,(uint8_t)(value));
render_nz(value,1);
slot=669;break;}
case 0x4fdec: { next=0x4fdf0;
if(memcmp(g_rom+pc,"\x4c\xdf\x30\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[4]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=670;break;}
case 0x4fdf0: { next=0x4fdf2;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=671;break;}
case 0x4fdf2: { next=0x4fdf8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fdf8u);
next=target;
slot=672;break;}
case 0x4fdf8: { next=0x4fdfa;
if(memcmp(g_rom+pc,"\x52\x48",2))return 0;
g_cpu.A[0]+=1;
slot=673;break;}
case 0x4fdfa: { next=0x4fdfc;
if(memcmp(g_rom+pc,"\x3e\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=674;break;}
case 0x4fdfc: { next=0x4fe00;
if(memcmp(g_rom+pc,"\x0c\x47\x00\x06",4))return 0;
uint32_t b=0x6u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=675;break;}
case 0x4fe00: { next=0x4fe04;
if(memcmp(g_rom+pc,"\x65\x00\xff\x6e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x4fd70u:next;
slot=676;break;}
case 0x4fe04: { next=0x4fe08;
if(memcmp(g_rom+pc,"\x30\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[0]=(uint32_t)(int32_t)(int16_t)value;
slot=677;break;}
case 0x4fe08: { next=0x4fe0c;
if(memcmp(g_rom+pc,"\x60\x00\xff\x66",4))return 0;
next=(1)?0x4fd70u:next;
slot=678;break;}
case 0x4fe0c: { next=0x4fe12;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xa0\x32",6))return 0;
uint32_t value=m68k_read8(0xffa032u);
render_nz(value,1);
slot=679;break;}
case 0x4fe12: { next=0x4fe14;
if(memcmp(g_rom+pc,"\x67\x2c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4fe40u:next;
slot=680;break;}
case 0x4fe14: { next=0x4fe1a;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x83\xc8",6))return 0;
g_cpu.A[0]=0xff83c8u;
slot=681;break;}
case 0x4fe1a: { next=0x4fe20;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xc0\x00\x00",6))return 0;
g_cpu.A[1]=0xc00000u;
slot=682;break;}
case 0x4fe20: { next=0x4fe26;
if(memcmp(g_rom+pc,"\x33\x7c\x8f\x02\x00\x04",6))return 0;
uint32_t value=0x8f02u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=683;break;}
case 0x4fe26: { next=0x4fe28;
if(memcmp(g_rom+pc,"\x7e\x08",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[7],4);
slot=684;break;}
case 0x4fe28: { next=0x4fe2c;
if(memcmp(g_rom+pc,"\x23\x58\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
m68k_write32((uint32_t)(g_cpu.A[1] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=685;break;}
case 0x4fe2c: { next=0x4fe2e;
if(memcmp(g_rom+pc,"\x24\x58",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
g_cpu.A[2]=value;
slot=686;break;}
case 0x4fe2e: { next=0x4fe30;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=687;break;}
case 0x4fe30: { next=0x4fe32;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=688;break;}
case 0x4fe32: { next=0x4fe34;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=689;break;}
case 0x4fe34: { next=0x4fe36;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=690;break;}
case 0x4fe36: { next=0x4fe3a;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xf0",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fe28u;
slot=691;break;}
case 0x4fe3a: { next=0x4fe40;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xa0\x32",6))return 0;
m68k_write8(0xffa032u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=692;break;}
case 0x4fe40: { next=0x4fe42;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=693;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions94_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions94_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions94_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
