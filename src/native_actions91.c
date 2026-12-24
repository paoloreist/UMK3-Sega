/* AUTO-GENERATED static C. See generate_actions91.py and ACTION91_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions91_instructions;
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

static const unsigned pcs[]={0x29f70,0x29f76,0x29f7a,0x29f80,0x29f86,0x29f8c,0x29f8e,0x29f94,0x29f9a,0x29f9e,0x31ff0,0x31ff2,0x31ff4,0x31ffa,0x32000,0x32002,0x32008,0x3200a,0x32010,0x32018,0x3201e,0x32024,0x32026,0x32028,0x3202e,0x32030,0x32032,0x32038,0x3203a,0x3203c,0x32042,0x32044,0x32048,0x3204e,0x32050,0x32054,0x32056,0x3205a,0x32060,0x32062,0x32068,0x3206e,0x32072,0x32074,0x3207a,0x32080,0x32084,0x3208a,0x3208e,0x32092,0x32098,0x3209c,0x3209e,0x320a2,0x320a8,0x320ae,0x320b0,0x320b4,0x320b6,0x320ba,0x320c0,0x33880,0x33882,0x33ac6,0x33ac8,0x33acc,0x33ad2,0x33ad6,0x33adc,0x33ae6,0x33aec,0x33aee,0x33af4,0x33af8,0x33afa,0x33afe,0x33b04,0x33b08,0x33b0a,0x33b10,0x33b12,0x33b18,0x33b1a,0x33b20,0x33b24,0x33b26,0x33b2a,0x33b30,0x33b32,0x33b38,0x3b5ac,0x3b5ae,0x3b5b2,0x3b5b4,0x3b5b6,0x3b5bc,0x3b5be,0x4460e,0x44614,0x44616,0x4461a,0x4a2ea,0x4a2f0,0x4a2f2,0x4a2f4,0x4a2f8,0x4a2fa,0x4a2fe,0x4a304,0x4a30a,0x4a310,0x4a314,0x4a316,0x4a31a,0x4a320,0x4a326,0x4a32c,0x4a332,0x4a336,0x4a338,0x4a33c,0x4a342,0x4a348,0x4a34a,0x4a34e,0x4a350,0x4a354,0x4a35a,0x4a360,0x4a364,0x4a36a,0x4a370,0x4a372,0x4a378,0x4a37a,0x4a380,0x4a940,0x4a944,0x4a946,0x4a94a,0x4a950,0x4a954,0x4a956,0x4a95a,0x4a95c,0x4a960,0x4a966,0x4a96a,0x4a96c,0x4a970,0x4a976,0x4a97c,0x4a97e,0x4a984,0x4a98a,0x4a992,0x4a998,0x4a99e,0x4a9a4,0x4a9a6,0x4a9a8,0x4a9aa,0x4a9b0,0x4a9b2,0x4a9b4,0x4a9b6,0x4a9bc,0x4a9be,0x4a9c2,0x4a9c8,0x4a9d2,0x4a9d8,0x4a9da,0x4a9de,0x4a9e0,0x4a9e4,0x4a9ea,0x4a9f4,0x4a9fa,0x4a9fc,0x4aa00,0x4aa02,0x4aa06,0x4aa0c,0x4aa10,0x4aa12,0x4aa18,0x4aa1e,0x4aa24,0x4aa28,0x4aa2a,0x4aa30,0x4aa32,0x4aa34,0x4aa3a,0x4aa40,0x4aa42,0x4aa46,0x4aa4c,0x4aa52,0x4aa54,0x4aa5a,0x4aa5c,0x4aa62,0x4aa64,0x4aa6a,0x4aa70,0x4aa76,0x4aa7c,0x4aa7e,0x4aa84,0x4aa8a,0x4b574,0x4b578,0x4b57a,0x4b57e,0x4b584,0x4b586,0x4b58a,0x4b58e,0x4b594,0x4b596,0x4b59a,0x4b59c,0x4b5a0,0x4b5a6,0x4b5b0,0x4b5b6,0x4b5b8,0x4b5bc,0x4b5be,0x4b5c4,0x4b5c6,0x4b5cc,0x4b5d2,0x4b5da,0x4b5e0,0x4b5e6,0x4b5e8,0x4b5ea,0x4b5f0,0x4b5f6,0x4b5f8,0x4b602,0x4b608,0x4b60e,0x4b614,0x4b616,0x4b618,0x4b61c,0x4b61e,0x4b622,0x4b624,0x4b628,0x4b62e,0x4b634,0x4b636,0x4b63c,0x4b640,0x4b644,0x4b64a,0x4b650,0x4b656,0x4b65c,0x4b65e,0x4b664,0x4b66a,0x4b66e,0x4b674,0x4b67a,0x4b680,0x4b686,0x4b688,0x4b68a,0x4b690,0x4b6ca,0x4b6d0,0x4b6d4,0x4b6d6,0x4b6dc,0x4b6e0,0x4b6e6,0x4b6ea,0x4b6f0,0x4b6f4,0x4b6f8,0x4b6fa,0x4b6fc,0x4b6fe,0x4b702,0x4b706,0x4b710,0x4b716,0x4b718,0x4b71e,0x4b724,0x4b72a,0x4b730,0x4b732,0x4b734,0x4b738,0x4b73a,0x4b73e,0x4b744,0x4b746,0x4b74c,0x4b752,0x4b758,0x4b75a,0x4b760,0x4b762,0x4b768,0x4b76a,0x4b770,0x4b774,0x4b776,0x4b77a,0x4b780,0x4ba38,0x4ba3c,0x4ba3e,0x4ba42,0x4ba48,0x4ba4a,0x4ba50,0x4ba54,0x4ba56,0x4ba5a,0x4ba5c,0x4ba60,0x4ba66,0x4ba6c,0x4ba70,0x4ba72,0x4ba78,0x4ba82,0x4ba88,0x4ba8e,0x4ba94,0x4ba96,0x4ba9c,0x4baa0,0x4baa6,0x4baaa,0x4bab0,0x4bab6,0x4baba,0x4bac0,0x4bac6,0x4bacc,0x4bad4,0x4bada,0x4bae0,0x4bae6,0x4baec,0x4baee,0x4baf2,0x4baf8,0x4bafe,0x4bb02,0x4bb06,0x4bb0c,0x4bb16,0x4bb1c,0x4bb24,0x4bb2a,0x4bb2c,0x4bb32,0x4bb36,0x4bb38,0x4bb3c,0x4bb40,0x4bb46,0x4bb4a,0x4bb4e,0x4bb50,0x4bb54,0x4bb5a,0x4bb60,0x4bb64,0x4bb68,0x4bb6a,0x4bb6e,0x4bb70,0x4bb76,0x4bb7c,0x4bb82,0x4bb88,0x4bb8e,0x4bb90,0x4bb96,0x4bb9a,0x4c80c,0x4c810,0x4c812,0x4c816,0x4c81c,0x4c820,0x4c822,0x4c826,0x4c82a,0x4c82c,0x4c830,0x4c836,0x4c83c,0x4c842,0x4c84c,0x4c852,0x4c858,0x4c85c,0x4c860,0x4c866,0x4c86a,0x4c86c,0x4c870,0x4c876,0x4c87c,0x4c882,0x4c886,0x4c888,0x4c88c,0x4c892,0x4c896,0x4c89a,0x4c8a0,0x4c8a6,0x4c8ac,0x4c8ae,0x4c8b4,0x4c8ba,0x4c8bc,0x4c8c2,0x4c8c8,0x4c8ce,0x4c8d2,0x4c8d8,0x4c8de,0x4c8e4,0x4c8e6,0x4c8ec,0x4c8f2,0x4c8f6,0x4c8fa,0x4c900,0x4d2ae,0x4d2b2,0x4d2b4,0x4d2b8,0x4d2be,0x4d2c4,0x4d2c8,0x4d2ca,0x4d2ce,0x4d2d4,0x4d2d6,0x4d2da,0x4d2dc,0x4d2e0,0x4d2ea,0x4d2f0,0x4d2f4,0x4d2fa,0x4d2fe,0x4d300,0x4d304,0x4d30a,0x4d30c,0x4d312,0x4d316,0x4d31a,0x4d31c,0x4d322,0x4d324,0x4d32a,0x4d32c,0x4d332,0x4d338,0x4d33e,0x4d348,0x4d34e,0x4d354,0x4d35a,0x4d360,0x4d366,0x4d36c,0x4d36e,0x4d370,0x4d37a,0x4d380,0x4d384,0x4d38a,0x4d390,0x4d396,0x4d39c,0x4d39e,0x4d3a4,0x4d3aa,0x4d3ac,0x4d3b2,0x4d3b8,0x4d3ba,0x4d3c0,0x4d3c6,0x4d3c8,0x4d3ce,0x4d3d4,0x4d3d6,0x4d3dc,0x4d3e2,0x4d3e6,0x4d3e8,0x4d3ea,0x4d3f0,0x4d3f6,0x4d3fe,0x4d404,0x4d40a,0x4d40c,0x4d40e,0x4d414,0x4d41a,0x4d420,0x4d422,0x4d426,0x4d42c,0x4d42e,0x4d432,0x4d434,0x4d438,0x4d43e,0x4d440,0x4d446,0x4d460,0x4d464,0x4d468,0x4d46e,0x4d472,0x4d474,0x4d47a,0x4d480,0x4d488,0x4d48c,0x4d490,0x4d492,0x4d494,0x4d49a,0x4d49e,0x4d4d4,0x4d4d6,0x4d4d8,0x4d4da,0x4d4e0,0x4d4e4,0x4d4ea,0x4d4ec,0x4d4f2,0x4d4f4,0x4d4f6,0x4d4fc,0x4d502,0x4d504,0x4d50a,0x4d50c,0x4d50e,0x4d514,0x4d51a,0x4d51c,0x4d51e,0x4d524,0x4d526,0x4d528,0x4d596,0x4d59a,0x4d59c,0x4d5a0,0x4d5a6,0x4d5aa,0x4d5b0,0x4d5b6,0x4d5bc,0x4d5c0,0x4d5c2,0x4d5c6,0x4d5cc,0x4d5d0,0x4d5d2,0x4d5d6,0x4d5dc,0x4d5e0,0x4d5e6,0x4d5f0,0x4d5f6,0x4d5fa,0x4d5fe,0x4d604,0x4d60a,0x4d610,0x4d612,0x4d616,0x4d61c,0x4d61e,0x4d622,0x4d628,0x4d62e,0x4d630,0x4d634,0x4d638,0x4d63a,0x4d63e,0x4d644,0x4d64a,0x4d64c,0x4d652,0x4d656,0x4d65c,0x4d662,0x4d664,0x4d66a,0x4d66e,0x4d674,0x4d676,0x4d67a,0x4d67c,0x4d680,0x4d686,0x4d688,0x4d68e,0x4d692,0x4d698,0x4d69a,0x4d69c,0x4d69e,0x4d6a4,0x4d6a6,0x4d6ac,0x4d6b0,0x4d6b6,0x4d6ba,0x4d6bc,0x4d6c2,0x4d6c4,0x4d6ca,0x4d6ce,0x4d6d0,0x4d6d4,0x4d6da,0x4d6dc,0x4d6e2,0x4d6e4,0x4d6e8,0x4d6ec,0x4d6f0,0x4d6f6,0x4d6fe,0x4d704,0x4d706,0x4d70c,0x4d70e,0x4d712,0x4d718,0x4d71e,0x4d724,0x4d726,0x4d72a,0x4d72c,0x4d730,0x4d732,0x4d736,0x4d73c,0x4d740,0x4d746,0x4d748,0x4d74c,0x4d74e,0x4d752,0x4d758,0x4d75a,0x4d760,0x4d762,0x4d766,0x4d768,0x4d76c,0x4d76e,0x4d772,0x4d778,0x4d782,0x4d788,0x4d78e,0x4d790,0x4d794,0x4d798,0x4d79e,0x4d7a4,0x4d7a6,0x4d7a8,0x4d7ac,0x4d7ae,0x4d7b2,0x4d7b8,0x4d7ba,0x4d7bc,0x4d7be,0x4d7c2,0x4d7c8,0x4d7cc,0x4d7d0,0x4d7d6,0x4d7dc,0x4d7de,0x4d7e2,0x4d7e8,0x4d7ee,0x4d7f0,0x4d7f6,0x4d7fa,0x4d7fe,0x4d802,0x4d804,0x4d808,0x4d80e,0x4dec8,0x4decc,0x4dece,0x4ded2,0x4ded8,0x4dedc,0x4dee2,0x4dee4,0x4dee8,0x4deea,0x4deee,0x4def4,0x4def8,0x4defc,0x4df02,0x4df04,0x4df0a,0x4df12,0x4df18,0x4df1a,0x4df20,0x4df24,0x4df28,0x4df2c,0x4df32,0x4df34,0x4df36,0x4df3a,0x4df40,0x4df42,0x4df44,0x4df46,0x4df4c,0x4df4e,0x4df52,0x4df54,0x4df5e,0x4df64,0x4df6a,0x4df70,0x4df72,0x4df78,0x4df7e,0x4df84,0x4df8a,0x4df90,0x4df94,0x4df98,0x4df9a,0x4dfa0,0x4dfa2,0x4dfa4,0x4dfa8,0x4dfaa,0x4dfae,0x4dfb4,0x4dfba,0x4dfc0,0x4dfc2,0x4dfc8,0x4dfca,0x4dfd0,0x4dfd6,0x4dfda,0x4dfde,0x4dfe2,0x4dfe4,0x4dfe6,0x4dfe8,0x4dfec,0x4dff0,0x4dff6,0x4dffa,0x4dffc,0x4e000,0x4e006,0x4e00a,0x4e00c,0x4e00e,0x4e014,0x4e01e,0x4e024,0x4e02a,0x4e02e,0x4e030,0x4e034,0x4e03a,0x4e044,0x4e04a,0x4e04c,0x4e052,0x4e058,0x4e05a,0x4e05e,0x4e060,0x4e064,0x4e06a,0x4e06c,0x4e072,0x4e078,0x4e07e,0x4e084,0x4e088,0x4e08e,0x4e090,0x4e094,0x4e096,0x4e09a,0x4e0a6,0x4e0a8,0x4e0ae,0x4e0b0,0x4e0b6,0x4e0b8,0x4e0be,0x4e0c4,0x4e0ca,0x4e0d4,0x4e0da,0x4e0e0,0x4e0e6,0x4e0e8,0x4e0ee,0x4e0f4,0x4e0f8,0x4e0fa,0x4e0fe,0x4e104,0x4e106,0x4e10a,0x4e110,0x4e116,0x4e11a,0x4e120,0x4e126,0x4e128,0x4e12e,0x4eb52,0x4eb54,0x4eb58,0x4eb5e,0x4eb62,0x4eb66,0x4eb6a,0x4eb70,0x4eb72,0x4eb74,0x4eb7a,0x4eb7c,0x4eb82,0x4eb84,0x4eb86,0x4eb88,0x4eb8c,0x4eb8e,0x4eb92,0x4eb98,0x4eb9a,0x4eb9c,0x4eba0,0x4eba2,0x4eba4,0x4ebaa,0x4ebac,0x4ebc4,0x4ebc8,0x4ebce,0x4ebd4,0x4ebd8};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions91_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x29f7a:return 2;case 0x29f86:return 2;case 0x29f8e:return 2;case 0x29f94:return 2;case 0x31ff4:return 2;case 0x31ffa:return 2;case 0x3200a:return 2;case 0x32028:return 2;case 0x3203c:return 2;case 0x32048:return 2;case 0x32062:return 2;case 0x32074:return 2;case 0x3207a:return 2;case 0x320a2:return 2;case 0x320a8:return 2;case 0x33882:return 2;case 0x33acc:return 2;case 0x33ae6:return 2;case 0x33b0a:return 2;case 0x33b12:return 2;case 0x33b32:return 2;case 0x3b5b6:return 2;case 0x3b5be:return 3;case 0x4460e:return 2;case 0x4a2ea:return 2;case 0x4a30a:return 2;case 0x4a326:return 2;case 0x4a35a:return 2;case 0x4a364:return 2;case 0x4a372:return 2;case 0x4a37a:return 2;case 0x4a380:return 3;case 0x4a97e:return 2;case 0x4a984:return 2;case 0x4a9aa:return 2;case 0x4a9b6:return 2;case 0x4a9c2:return 2;case 0x4a9d2:return 2;case 0x4a9f4:return 2;case 0x4aa12:return 2;case 0x4aa18:return 2;case 0x4aa2a:return 2;case 0x4aa34:return 2;case 0x4aa3a:return 2;case 0x4aa4c:return 2;case 0x4aa54:return 2;case 0x4aa5c:return 2;case 0x4aa64:return 2;case 0x4aa70:return 2;case 0x4aa7e:return 2;case 0x4aa84:return 2;case 0x4b586:return 2;case 0x4b58e:return 2;case 0x4b5b0:return 2;case 0x4b5b8:return 2;case 0x4b5be:return 2;case 0x4b5cc:return 2;case 0x4b5ea:return 2;case 0x4b5f0:return 2;case 0x4b602:return 2;case 0x4b618:return 2;case 0x4b62e:return 2;case 0x4b636:return 2;case 0x4b63c:return 2;case 0x4b644:return 2;case 0x4b64a:return 2;case 0x4b656:return 2;case 0x4b664:return 2;case 0x4b66a:return 2;case 0x4b66e:return 2;case 0x4b674:return 2;case 0x4b680:return 2;case 0x4b68a:return 2;case 0x4b6d6:return 2;case 0x4b710:return 2;case 0x4b718:return 2;case 0x4b724:return 2;case 0x4b746:return 2;case 0x4b74c:return 2;case 0x4b752:return 2;case 0x4b75a:return 2;case 0x4b762:return 2;case 0x4b76a:return 2;case 0x4ba4a:return 2;case 0x4ba66:return 2;case 0x4ba82:return 2;case 0x4ba96:return 2;case 0x4bac0:return 2;case 0x4bac6:return 2;case 0x4baf2:return 2;case 0x4bb06:return 2;case 0x4bb16:return 2;case 0x4bb2c:return 2;case 0x4bb54:return 2;case 0x4bb70:return 2;case 0x4bb7c:return 2;case 0x4bb88:return 2;case 0x4bb90:return 2;case 0x4bb96:return 2;case 0x4c81c:return 2;case 0x4c822:return 2;case 0x4c83c:return 2;case 0x4c84c:return 2;case 0x4c85c:return 2;case 0x4c87c:return 2;case 0x4c892:return 2;case 0x4c89a:return 2;case 0x4c8a0:return 2;case 0x4c8ae:return 2;case 0x4c8bc:return 2;case 0x4c8c2:return 2;case 0x4c8d2:return 2;case 0x4c8d8:return 2;case 0x4c8de:return 2;case 0x4c8e6:return 2;case 0x4c8f6:return 2;case 0x4d2d6:return 2;case 0x4d2dc:return 2;case 0x4d2ea:return 2;case 0x4d30c:return 2;case 0x4d312:return 2;case 0x4d31c:return 2;case 0x4d324:return 2;case 0x4d32c:return 2;case 0x4d348:return 2;case 0x4d354:return 2;case 0x4d35a:return 2;case 0x4d366:return 2;case 0x4d37a:return 2;case 0x4d380:return 2;case 0x4d390:return 2;case 0x4d396:return 2;case 0x4d39e:return 2;case 0x4d3a4:return 2;case 0x4d3ac:return 2;case 0x4d3b2:return 2;case 0x4d3ba:return 2;case 0x4d3c0:return 2;case 0x4d3c8:return 2;case 0x4d3ce:return 2;case 0x4d3d6:return 2;case 0x4d3dc:return 2;case 0x4d3f0:return 2;case 0x4d40e:return 2;case 0x4d414:return 2;case 0x4d41a:return 2;case 0x4d440:return 2;case 0x4d47a:return 2;case 0x4d494:return 2;case 0x4d49e:return 3;case 0x4d4d4:return 2;case 0x4d4d6:return 2;case 0x4d4d8:return 2;case 0x4d4ea:return 2;case 0x4d4f2:return 2;case 0x4d4f6:return 2;case 0x4d502:return 2;case 0x4d50a:return 2;case 0x4d50e:return 2;case 0x4d51a:return 2;case 0x4d51e:return 2;case 0x4d5a6:return 2;case 0x4d5b6:return 2;case 0x4d5bc:return 2;case 0x4d5e0:return 2;case 0x4d5f0:return 2;case 0x4d5f6:return 2;case 0x4d60a:return 2;case 0x4d616:return 2;case 0x4d644:return 2;case 0x4d64c:return 2;case 0x4d656:return 2;case 0x4d65c:return 2;case 0x4d664:return 2;case 0x4d66e:return 2;case 0x4d688:return 2;case 0x4d692:return 2;case 0x4d69e:return 2;case 0x4d6a6:return 2;case 0x4d6b0:return 2;case 0x4d6bc:return 2;case 0x4d6c4:return 2;case 0x4d6dc:return 2;case 0x4d6e4:return 2;case 0x4d6f0:return 2;case 0x4d712:return 2;case 0x4d718:return 2;case 0x4d71e:return 2;case 0x4d72a:return 3;case 0x4d740:return 2;case 0x4d75a:return 2;case 0x4d762:return 2;case 0x4d782:return 2;case 0x4d790:return 2;case 0x4d798:return 2;case 0x4d79e:return 2;case 0x4d7c2:return 2;case 0x4d7c8:return 2;case 0x4d7d6:return 2;case 0x4d7de:return 2;case 0x4d7e8:return 2;case 0x4d7f0:return 2;case 0x4d7f6:return 2;case 0x4dedc:return 2;case 0x4defc:return 2;case 0x4df04:return 2;case 0x4df2c:return 2;case 0x4df3a:return 2;case 0x4df46:return 2;case 0x4df4e:return 2;case 0x4df5e:return 2;case 0x4df72:return 2;case 0x4df7e:return 2;case 0x4df8a:return 2;case 0x4df90:return 2;case 0x4df9a:return 2;case 0x4dfba:return 2;case 0x4dfc2:return 2;case 0x4dfca:return 2;case 0x4dfd0:return 2;case 0x4dff0:return 2;case 0x4e000:return 2;case 0x4e00e:return 2;case 0x4e01e:return 2;case 0x4e044:return 2;case 0x4e04c:return 2;case 0x4e052:return 2;case 0x4e06c:return 2;case 0x4e078:return 2;case 0x4e07e:return 2;case 0x4e088:return 2;case 0x4e0a8:return 2;case 0x4e0b0:return 2;case 0x4e0b8:return 2;case 0x4e0d4:return 2;case 0x4e0e0:return 2;case 0x4e0e8:return 2;case 0x4e10a:return 2;case 0x4e11a:return 2;case 0x4e120:return 2;case 0x4e128:return 2;case 0x4eb58:return 2;case 0x4eb74:return 2;case 0x4eb7c:return 2;case 0x4eb82:return 2;case 0x4ebc8:return 2;case 0x4ebce:return 2;default:return 0;}}
int umk3_native_actions91_step(unsigned pc){if(pc<0x29f70||pc>0x4ebd8)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x29f70: { next=0x29f76;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=0;break;}
case 0x29f76: { next=0x29f7a;
if(memcmp(g_rom+pc,"\x66\x00\x00\x2a",4))return 0;
next=((g_cpu.SR&4)==0)?0x29fa2u:next;
slot=1;break;}
case 0x29f7a: { next=0x29f80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x3a",6))return 0;
uint32_t target=0x2d93au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f80u);
next=target;
slot=2;break;}
case 0x29f80: { next=0x29f86;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x50\x00\x18",6))return 0;
uint32_t value=0x50u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=3;break;}
case 0x29f86: { next=0x29f8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f8cu);
next=target;
slot=4;break;}
case 0x29f8c: { next=0x29f8e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=5;break;}
case 0x29f8e: { next=0x29f94;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f94u);
next=target;
slot=6;break;}
case 0x29f94: { next=0x29f9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x6a",6))return 0;
uint32_t target=0x2d96au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29f9au);
next=target;
slot=7;break;}
case 0x29f9a: { next=0x29f9e;
if(memcmp(g_rom+pc,"\x65\x00\xff\xea",4))return 0;
next=((g_cpu.SR&1)!=0)?0x29f86u:next;
slot=8;break;}
case 0x29f9e: { next=0x29fa2;
if(memcmp(g_rom+pc,"\x60\x00\x38\xd0",4))return 0;
next=(1)?0x2d870u:next;
slot=9;break;}
case 0x31ff0: { next=0x31ff2;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=10;break;}
case 0x31ff2: { next=0x31ff4;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=11;break;}
case 0x31ff4: { next=0x31ffa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31ffau);
next=target;
slot=12;break;}
case 0x31ffa: { next=0x32000;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32000u);
next=target;
slot=13;break;}
case 0x32000: { next=0x32002;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=14;break;}
case 0x32002: { next=0x32008;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\xc9\x84",6))return 0;
uint32_t value=0x3c984u & 0xffffffffu;
g_cpu.A[1]=value;
slot=15;break;}
case 0x32008: { next=0x3200a;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=16;break;}
case 0x3200a: { next=0x32010;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32010u);
next=target;
slot=17;break;}
case 0x32010: { next=0x32018;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=18;break;}
case 0x32018: { next=0x3201e;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x02\x00\x48",6))return 0;
uint32_t value=0x2u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=19;break;}
case 0x3201e: { next=0x32024;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=20;break;}
case 0x32024: { next=0x32026;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=21;break;}
case 0x32026: { next=0x32028;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=22;break;}
case 0x32028: { next=0x3202e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3202eu);
next=target;
slot=23;break;}
case 0x3202e: { next=0x32030;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=24;break;}
case 0x32030: { next=0x32032;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=25;break;}
case 0x32032: { next=0x32038;
if(memcmp(g_rom+pc,"\x02\x80\x00\x00\xff\xff",6))return 0;
uint32_t b=0xffffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=26;break;}
case 0x32038: { next=0x3203a;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=27;break;}
case 0x3203a: { next=0x3203c;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=28;break;}
case 0x3203c: { next=0x32042;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32042u);
next=target;
slot=29;break;}
case 0x32042: { next=0x32044;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=30;break;}
case 0x32044: { next=0x32048;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=31;break;}
case 0x32048: { next=0x3204e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3204eu);
next=target;
slot=32;break;}
case 0x3204e: { next=0x32050;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=33;break;}
case 0x32050: { next=0x32054;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32060u;
slot=34;break;}
case 0x32054: { next=0x32056;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=35;break;}
case 0x32056: { next=0x3205a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=36;break;}
case 0x3205a: { next=0x32060;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=37;break;}
case 0x32060: { next=0x32062;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=38;break;}
case 0x32062: { next=0x32068;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32068u);
next=target;
slot=39;break;}
case 0x32068: { next=0x3206e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=40;break;}
case 0x3206e: { next=0x32072;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=41;break;}
case 0x32072: { next=0x32074;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x32074: { next=0x3207a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3207au);
next=target;
slot=43;break;}
case 0x3207a: { next=0x32080;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32080u);
next=target;
slot=44;break;}
case 0x32080: { next=0x32084;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=45;break;}
case 0x32084: { next=0x3208a;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x60\x00",6))return 0;
uint32_t b=0x6000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=46;break;}
case 0x3208a: { next=0x3208e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=47;break;}
case 0x3208e: { next=0x32092;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=48;break;}
case 0x32092: { next=0x32098;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=49;break;}
case 0x32098: { next=0x3209c;
if(memcmp(g_rom+pc,"\x04\x41\x00\x86",4))return 0;
uint32_t b=0x86u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=50;break;}
case 0x3209c: { next=0x3209e;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=51;break;}
case 0x3209e: { next=0x320a2;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xd2",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x32072u:next;
slot=52;break;}
case 0x320a2: { next=0x320a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x320a8u);
next=target;
slot=53;break;}
case 0x320a8: { next=0x320ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x320aeu);
next=target;
slot=54;break;}
case 0x320ae: { next=0x320b0;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=55;break;}
case 0x320b0: { next=0x320b4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x320c0u;
slot=56;break;}
case 0x320b4: { next=0x320b6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=57;break;}
case 0x320b6: { next=0x320ba;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=58;break;}
case 0x320ba: { next=0x320c0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=59;break;}
case 0x320c0: { next=0x320c6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=60;break;}
case 0x33880: { next=0x33882;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=61;break;}
case 0x33882: { next=0x33888;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33888u);
next=target;
slot=62;break;}
case 0x33ac6: { next=0x33ac8;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=63;break;}
case 0x33ac8: { next=0x33acc;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=64;break;}
case 0x33acc: { next=0x33ad2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33ad2u);
next=target;
slot=65;break;}
case 0x33ad2: { next=0x33ad6;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=66;break;}
case 0x33ad6: { next=0x33adc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=67;break;}
case 0x33adc: { next=0x33ae6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xae\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339aeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=68;break;}
case 0x33ae6: { next=0x33aec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33aecu);
next=target;
slot=69;break;}
case 0x33aec: { next=0x33aee;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=70;break;}
case 0x33aee: { next=0x33af4;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x3b\x3c",6))return 0;
uint32_t value=0x33b3cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=71;break;}
case 0x33af4: { next=0x33af8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33b04u;
slot=72;break;}
case 0x33af8: { next=0x33afa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=73;break;}
case 0x33afa: { next=0x33afe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=74;break;}
case 0x33afe: { next=0x33b04;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=75;break;}
case 0x33b04: { next=0x33b08;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=76;break;}
case 0x33b08: { next=0x33b0a;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=77;break;}
case 0x33b0a: { next=0x33b10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33b10u);
next=target;
slot=78;break;}
case 0x33b10: { next=0x33b12;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=79;break;}
case 0x33b12: { next=0x33b18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33b18u);
next=target;
slot=80;break;}
case 0x33b18: { next=0x33b1a;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=81;break;}
case 0x33b1a: { next=0x33b20;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x3b\x7c",6))return 0;
uint32_t value=0x33b7cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=82;break;}
case 0x33b20: { next=0x33b24;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x33b30u;
slot=83;break;}
case 0x33b24: { next=0x33b26;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=84;break;}
case 0x33b26: { next=0x33b2a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=85;break;}
case 0x33b2a: { next=0x33b30;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=86;break;}
case 0x33b30: { next=0x33b32;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=87;break;}
case 0x33b32: { next=0x33b38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33b38u);
next=target;
slot=88;break;}
case 0x33b38: { next=0x33b3c;
if(memcmp(g_rom+pc,"\x60\x00\xfe\x6e",4))return 0;
next=(1)?0x339a8u:next;
slot=89;break;}
case 0x3b5ac: { next=0x3b5ae;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=90;break;}
case 0x3b5ae: { next=0x3b5b2;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x32",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (50)));
g_cpu.A[0]=value;
slot=91;break;}
case 0x3b5b2: { next=0x3b5b4;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=92;break;}
case 0x3b5b4: { next=0x3b5b6;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=93;break;}
case 0x3b5b6: { next=0x3b5bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3b5bcu);
next=target;
slot=94;break;}
case 0x3b5bc: { next=0x3b5be;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=95;break;}
case 0x3b5be: { next=0x3b5c0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=96;break;}
case 0x4460e: { next=0x44614;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x44614u);
next=target;
slot=97;break;}
case 0x44614: { next=0x44616;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=98;break;}
case 0x44616: { next=0x4461a;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x0e",4))return 0;
uint32_t value=0xeu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=99;break;}
case 0x4461a: { next=0x44620;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x00\xae\x2a",6))return 0;
next=0xae2au;
slot=100;break;}
case 0x4a2ea: { next=0x4a2f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xae\x38",6))return 0;
uint32_t target=0x4ae38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a2f0u);
next=target;
slot=101;break;}
case 0x4a2f0: { next=0x4a2f2;
if(memcmp(g_rom+pc,"\x70\x46",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x46;
render_nz(g_cpu.D[0],4);
slot=102;break;}
case 0x4a2f2: { next=0x4a2f4;
if(memcmp(g_rom+pc,"\x72\x01",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[1],4);
slot=103;break;}
case 0x4a2f4: { next=0x4a2f8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a304u;
slot=104;break;}
case 0x4a2f8: { next=0x4a2fa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=105;break;}
case 0x4a2fa: { next=0x4a2fe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=106;break;}
case 0x4a2fe: { next=0x4a304;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xa3\x82",6))return 0;
next=0x4a382u;
slot=107;break;}
case 0x4a304: { next=0x4a30a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xa3\x64",6))return 0;
uint32_t value=0x4a364u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=108;break;}
case 0x4a30a: { next=0x4a310;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a310u);
next=target;
slot=109;break;}
case 0x4a310: { next=0x4a314;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a320u;
slot=110;break;}
case 0x4a314: { next=0x4a316;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=111;break;}
case 0x4a316: { next=0x4a31a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=112;break;}
case 0x4a31a: { next=0x4a320;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x80",6))return 0;
next=0x33880u;
slot=113;break;}
case 0x4a320: { next=0x4a326;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[1]=value;
slot=114;break;}
case 0x4a326: { next=0x4a32c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a32cu);
next=target;
slot=115;break;}
case 0x4a32c: { next=0x4a332;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x20",6))return 0;
uint32_t value=0x30020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=116;break;}
case 0x4a332: { next=0x4a336;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a342u;
slot=117;break;}
case 0x4a336: { next=0x4a338;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=118;break;}
case 0x4a338: { next=0x4a33c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=119;break;}
case 0x4a33c: { next=0x4a342;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=120;break;}
case 0x4a342: { next=0x4a348;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[1]=value;
slot=121;break;}
case 0x4a348: { next=0x4a34a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=122;break;}
case 0x4a34a: { next=0x4a34e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a35au;
slot=123;break;}
case 0x4a34e: { next=0x4a350;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=124;break;}
case 0x4a350: { next=0x4a354;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=125;break;}
case 0x4a354: { next=0x4a35a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x28",6))return 0;
next=0x1c028u;
slot=126;break;}
case 0x4a35a: { next=0x4a360;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a360u);
next=target;
slot=127;break;}
case 0x4a360: { next=0x4a364;
if(memcmp(g_rom+pc,"\x60\x00\x49\x9c",4))return 0;
next=(1)?0x4ecfeu:next;
slot=128;break;}
case 0x4a364: { next=0x4a36a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a36au);
next=target;
slot=129;break;}
case 0x4a36a: { next=0x4a370;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=130;break;}
case 0x4a370: { next=0x4a372;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=131;break;}
case 0x4a372: { next=0x4a378;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a378u);
next=target;
slot=132;break;}
case 0x4a378: { next=0x4a37a;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=133;break;}
case 0x4a37a: { next=0x4a380;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a380u);
next=target;
slot=134;break;}
case 0x4a380: { next=0x4a382;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=135;break;}
case 0x4a940: { next=0x4a944;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a950u;
slot=136;break;}
case 0x4a944: { next=0x4a946;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=137;break;}
case 0x4a946: { next=0x4a94a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=138;break;}
case 0x4a94a: { next=0x4a950;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=139;break;}
case 0x4a950: { next=0x4a954;
if(memcmp(g_rom+pc,"\x48\xe4\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[4];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[4]=base;
slot=140;break;}
case 0x4a954: { next=0x4a956;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=141;break;}
case 0x4a956: { next=0x4a95a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a966u;
slot=142;break;}
case 0x4a95a: { next=0x4a95c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=143;break;}
case 0x4a95c: { next=0x4a960;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=144;break;}
case 0x4a960: { next=0x4a966;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xb0\x86",6))return 0;
next=0x4b086u;
slot=145;break;}
case 0x4a966: { next=0x4a96a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a976u;
slot=146;break;}
case 0x4a96a: { next=0x4a96c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=147;break;}
case 0x4a96c: { next=0x4a970;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=148;break;}
case 0x4a970: { next=0x4a976;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xac\x14",6))return 0;
next=0x4ac14u;
slot=149;break;}
case 0x4a976: { next=0x4a97c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x12",6))return 0;
uint32_t value=0x12u & 0xffffffffu;
g_cpu.A[1]=value;
slot=150;break;}
case 0x4a97c: { next=0x4a97e;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=151;break;}
case 0x4a97e: { next=0x4a984;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xad\xdc",6))return 0;
uint32_t target=0x4addcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a984u);
next=target;
slot=152;break;}
case 0x4a984: { next=0x4a98a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a98au);
next=target;
slot=153;break;}
case 0x4a98a: { next=0x4a992;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=154;break;}
case 0x4a992: { next=0x4a998;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x64\x00\x48",6))return 0;
uint32_t value=0x64u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=155;break;}
case 0x4a998: { next=0x4a99e;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=156;break;}
case 0x4a99e: { next=0x4a9a4;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x10\x00\x46",6))return 0;
uint32_t value=0x10u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=157;break;}
case 0x4a9a4: { next=0x4a9a6;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=158;break;}
case 0x4a9a6: { next=0x4a9a8;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=159;break;}
case 0x4a9a8: { next=0x4a9aa;
if(memcmp(g_rom+pc,"\x20\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[0]=value;
slot=160;break;}
case 0x4a9aa: { next=0x4a9b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a9b0u);
next=target;
slot=161;break;}
case 0x4a9b0: { next=0x4a9b2;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=162;break;}
case 0x4a9b2: { next=0x4a9b4;
if(memcmp(g_rom+pc,"\x70\xe8",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe8;
render_nz(g_cpu.D[0],4);
slot=163;break;}
case 0x4a9b4: { next=0x4a9b6;
if(memcmp(g_rom+pc,"\x72\xfb",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xfb;
render_nz(g_cpu.D[1],4);
slot=164;break;}
case 0x4a9b6: { next=0x4a9bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a9bcu);
next=target;
slot=165;break;}
case 0x4a9bc: { next=0x4a9be;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=166;break;}
case 0x4a9be: { next=0x4a9c2;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=167;break;}
case 0x4a9c2: { next=0x4a9c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a9c8u);
next=target;
slot=168;break;}
case 0x4a9c8: { next=0x4a9d2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xaa\x24\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4aa24u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=169;break;}
case 0x4a9d2: { next=0x4a9d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a9d8u);
next=target;
slot=170;break;}
case 0x4a9d8: { next=0x4a9da;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=171;break;}
case 0x4a9da: { next=0x4a9de;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a9eau;
slot=172;break;}
case 0x4a9de: { next=0x4a9e0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=173;break;}
case 0x4a9e0: { next=0x4a9e4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=174;break;}
case 0x4a9e4: { next=0x4a9ea;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=175;break;}
case 0x4a9ea: { next=0x4a9f4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xaa\x70\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4aa70u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=176;break;}
case 0x4a9f4: { next=0x4a9fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a9fau);
next=target;
slot=177;break;}
case 0x4a9fa: { next=0x4a9fc;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=178;break;}
case 0x4a9fc: { next=0x4aa00;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4aa0cu;
slot=179;break;}
case 0x4aa00: { next=0x4aa02;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=180;break;}
case 0x4aa02: { next=0x4aa06;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=181;break;}
case 0x4aa06: { next=0x4aa0c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=182;break;}
case 0x4aa0c: { next=0x4aa10;
if(memcmp(g_rom+pc,"\x4c\xdc\x03\x00",4))return 0;
uint32_t base=g_cpu.A[4];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[4]=base;
slot=183;break;}
case 0x4aa10: { next=0x4aa12;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=184;break;}
case 0x4aa12: { next=0x4aa18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa18u);
next=target;
slot=185;break;}
case 0x4aa18: { next=0x4aa1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa1eu);
next=target;
slot=186;break;}
case 0x4aa1e: { next=0x4aa24;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=187;break;}
case 0x4aa24: { next=0x4aa28;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=188;break;}
case 0x4aa28: { next=0x4aa2a;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=189;break;}
case 0x4aa2a: { next=0x4aa30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa30u);
next=target;
slot=190;break;}
case 0x4aa30: { next=0x4aa32;
if(memcmp(g_rom+pc,"\x70\x5c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5c;
render_nz(g_cpu.D[0],4);
slot=191;break;}
case 0x4aa32: { next=0x4aa34;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=192;break;}
case 0x4aa34: { next=0x4aa3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa3au);
next=target;
slot=193;break;}
case 0x4aa3a: { next=0x4aa40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa40u);
next=target;
slot=194;break;}
case 0x4aa40: { next=0x4aa42;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=195;break;}
case 0x4aa42: { next=0x4aa46;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=196;break;}
case 0x4aa46: { next=0x4aa4c;
if(memcmp(g_rom+pc,"\x00\x6d\x00\x20\x00\x42",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[5] + (66)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[5] + (66)),(uint16_t)(value));
render_nz(value,2);
slot=197;break;}
case 0x4aa4c: { next=0x4aa52;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa52u);
next=target;
slot=198;break;}
case 0x4aa52: { next=0x4aa54;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=199;break;}
case 0x4aa54: { next=0x4aa5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa5au);
next=target;
slot=200;break;}
case 0x4aa5a: { next=0x4aa5c;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=201;break;}
case 0x4aa5c: { next=0x4aa62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa62u);
next=target;
slot=202;break;}
case 0x4aa62: { next=0x4aa64;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=203;break;}
case 0x4aa64: { next=0x4aa6a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xc2",6))return 0;
uint32_t target=0x281c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa6au);
next=target;
slot=204;break;}
case 0x4aa6a: { next=0x4aa70;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=205;break;}
case 0x4aa70: { next=0x4aa76;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa76u);
next=target;
slot=206;break;}
case 0x4aa76: { next=0x4aa7c;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x05",6))return 0;
uint32_t value=0x5u & 0xffffffffu;
g_cpu.A[2]=value;
slot=207;break;}
case 0x4aa7c: { next=0x4aa7e;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=208;break;}
case 0x4aa7e: { next=0x4aa84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa84u);
next=target;
slot=209;break;}
case 0x4aa84: { next=0x4aa8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4aa8au);
next=target;
slot=210;break;}
case 0x4aa8a: { next=0x4aa90;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=211;break;}
case 0x4b574: { next=0x4b578;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b584u;
slot=212;break;}
case 0x4b578: { next=0x4b57a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=213;break;}
case 0x4b57a: { next=0x4b57e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=214;break;}
case 0x4b57e: { next=0x4b584;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=215;break;}
case 0x4b584: { next=0x4b586;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=216;break;}
case 0x4b586: { next=0x4b58a;
if(memcmp(g_rom+pc,"\x61\x00\x37\x82",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b58au);
next=target;
slot=217;break;}
case 0x4b58a: { next=0x4b58e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0f",4))return 0;
uint32_t value=0xfu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=218;break;}
case 0x4b58e: { next=0x4b594;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b594u);
next=target;
slot=219;break;}
case 0x4b594: { next=0x4b596;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=220;break;}
case 0x4b596: { next=0x4b59a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b5a6u;
slot=221;break;}
case 0x4b59a: { next=0x4b59c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=222;break;}
case 0x4b59c: { next=0x4b5a0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=223;break;}
case 0x4b5a0: { next=0x4b5a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=224;break;}
case 0x4b5a6: { next=0x4b5b0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xb6\x44\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4b644u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=225;break;}
case 0x4b5b0: { next=0x4b5b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b5b6u);
next=target;
slot=226;break;}
case 0x4b5b6: { next=0x4b5b8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=227;break;}
case 0x4b5b8: { next=0x4b5bc;
if(memcmp(g_rom+pc,"\x61\x00\x37\x50",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b5bcu);
next=target;
slot=228;break;}
case 0x4b5bc: { next=0x4b5be;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=229;break;}
case 0x4b5be: { next=0x4b5c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b5c4u);
next=target;
slot=230;break;}
case 0x4b5c4: { next=0x4b5c6;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=231;break;}
case 0x4b5c6: { next=0x4b5cc;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x07\x01\x11",6))return 0;
uint32_t value=0x80070111u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=232;break;}
case 0x4b5cc: { next=0x4b5d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b5d2u);
next=target;
slot=233;break;}
case 0x4b5d2: { next=0x4b5da;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=234;break;}
case 0x4b5da: { next=0x4b5e0;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x08\x00\x48",6))return 0;
uint32_t value=0x8u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=235;break;}
case 0x4b5e0: { next=0x4b5e6;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=236;break;}
case 0x4b5e6: { next=0x4b5e8;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=237;break;}
case 0x4b5e8: { next=0x4b5ea;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=238;break;}
case 0x4b5ea: { next=0x4b5f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b5f0u);
next=target;
slot=239;break;}
case 0x4b5f0: { next=0x4b5f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b5f6u);
next=target;
slot=240;break;}
case 0x4b5f6: { next=0x4b5f8;
if(memcmp(g_rom+pc,"\x72\x20",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[1],4);
slot=241;break;}
case 0x4b5f8: { next=0x4b602;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xb6\xca\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4b6cau & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=242;break;}
case 0x4b602: { next=0x4b608;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b608u);
next=target;
slot=243;break;}
case 0x4b608: { next=0x4b60e;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x28\x08\x28",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (40)),(uint32_t)(value));
render_nz(value,4);
slot=244;break;}
case 0x4b60e: { next=0x4b614;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x2e\x08\x2e",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (46)),(uint32_t)(value));
render_nz(value,4);
slot=245;break;}
case 0x4b614: { next=0x4b616;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=246;break;}
case 0x4b616: { next=0x4b618;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=247;break;}
case 0x4b618: { next=0x4b61c;
if(memcmp(g_rom+pc,"\x61\x00\x36\xf0",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b61cu);
next=target;
slot=248;break;}
case 0x4b61c: { next=0x4b61e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=249;break;}
case 0x4b61e: { next=0x4b622;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b62eu;
slot=250;break;}
case 0x4b622: { next=0x4b624;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=251;break;}
case 0x4b624: { next=0x4b628;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=252;break;}
case 0x4b628: { next=0x4b62e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=253;break;}
case 0x4b62e: { next=0x4b634;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b634u);
next=target;
slot=254;break;}
case 0x4b634: { next=0x4b636;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=255;break;}
case 0x4b636: { next=0x4b63c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b63cu);
next=target;
slot=256;break;}
case 0x4b63c: { next=0x4b640;
if(memcmp(g_rom+pc,"\x61\x00\x36\x6c",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b640u);
next=target;
slot=257;break;}
case 0x4b640: { next=0x4b644;
if(memcmp(g_rom+pc,"\x60\x00\x36\xbc",4))return 0;
next=(1)?0x4ecfeu:next;
slot=258;break;}
case 0x4b644: { next=0x4b64a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b64au);
next=target;
slot=259;break;}
case 0x4b64a: { next=0x4b650;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b650u);
next=target;
slot=260;break;}
case 0x4b650: { next=0x4b656;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xe5\xa0",6))return 0;
uint32_t value=0x4e5a0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=261;break;}
case 0x4b656: { next=0x4b65c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b65cu);
next=target;
slot=262;break;}
case 0x4b65c: { next=0x4b65e;
if(memcmp(g_rom+pc,"\x22\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=263;break;}
case 0x4b65e: { next=0x4b664;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]+=value;
slot=264;break;}
case 0x4b664: { next=0x4b66a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b66au);
next=target;
slot=265;break;}
case 0x4b66a: { next=0x4b66e;
if(memcmp(g_rom+pc,"\x61\x00\x28\x3c",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b66eu);
next=target;
slot=266;break;}
case 0x4b66e: { next=0x4b674;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b674u);
next=target;
slot=267;break;}
case 0x4b674: { next=0x4b67a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b67au);
next=target;
slot=268;break;}
case 0x4b67a: { next=0x4b680;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xb6\x96",6))return 0;
uint32_t value=0x4b696u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=269;break;}
case 0x4b680: { next=0x4b686;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x28",6))return 0;
uint32_t target=0x29128u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b686u);
next=target;
slot=270;break;}
case 0x4b686: { next=0x4b688;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=271;break;}
case 0x4b688: { next=0x4b68a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=272;break;}
case 0x4b68a: { next=0x4b690;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b690u);
next=target;
slot=273;break;}
case 0x4b690: { next=0x4b696;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=274;break;}
case 0x4b6ca: { next=0x4b6d0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=275;break;}
case 0x4b6d0: { next=0x4b6d4;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=276;break;}
case 0x4b6d4: { next=0x4b6d6;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=277;break;}
case 0x4b6d6: { next=0x4b6dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b6dcu);
next=target;
slot=278;break;}
case 0x4b6dc: { next=0x4b6e0;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=279;break;}
case 0x4b6e0: { next=0x4b6e6;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x20\x00",6))return 0;
uint32_t b=0x2000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=280;break;}
case 0x4b6e6: { next=0x4b6ea;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=281;break;}
case 0x4b6ea: { next=0x4b6f0;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=282;break;}
case 0x4b6f0: { next=0x4b6f4;
if(memcmp(g_rom+pc,"\x06\x40\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=283;break;}
case 0x4b6f4: { next=0x4b6f8;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=284;break;}
case 0x4b6f8: { next=0x4b6fa;
if(memcmp(g_rom+pc,"\x92\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=285;break;}
case 0x4b6fa: { next=0x4b6fc;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x4b6feu:next;
slot=286;break;}
case 0x4b6fc: { next=0x4b6fe;
if(memcmp(g_rom+pc,"\x44\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=287;break;}
case 0x4b6fe: { next=0x4b702;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=288;break;}
case 0x4b702: { next=0x4b706;
if(memcmp(g_rom+pc,"\x62\x00\xff\xd0",4))return 0;
next=((g_cpu.SR&5)==0)?0x4b6d4u:next;
slot=289;break;}
case 0x4b706: { next=0x4b710;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xb7\x24\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4b724u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=290;break;}
case 0x4b710: { next=0x4b716;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b716u);
next=target;
slot=291;break;}
case 0x4b716: { next=0x4b718;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=292;break;}
case 0x4b718: { next=0x4b71e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b71eu);
next=target;
slot=293;break;}
case 0x4b71e: { next=0x4b724;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=294;break;}
case 0x4b724: { next=0x4b72a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b72au);
next=target;
slot=295;break;}
case 0x4b72a: { next=0x4b730;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=296;break;}
case 0x4b730: { next=0x4b732;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=297;break;}
case 0x4b732: { next=0x4b734;
if(memcmp(g_rom+pc,"\x74\x04",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[2],4);
slot=298;break;}
case 0x4b734: { next=0x4b738;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b744u;
slot=299;break;}
case 0x4b738: { next=0x4b73a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=300;break;}
case 0x4b73a: { next=0x4b73e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=301;break;}
case 0x4b73e: { next=0x4b744;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\xa0",6))return 0;
next=0x297a0u;
slot=302;break;}
case 0x4b744: { next=0x4b746;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=303;break;}
case 0x4b746: { next=0x4b74c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b74cu);
next=target;
slot=304;break;}
case 0x4b74c: { next=0x4b752;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b752u);
next=target;
slot=305;break;}
case 0x4b752: { next=0x4b758;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b758u);
next=target;
slot=306;break;}
case 0x4b758: { next=0x4b75a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=307;break;}
case 0x4b75a: { next=0x4b760;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b760u);
next=target;
slot=308;break;}
case 0x4b760: { next=0x4b762;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=309;break;}
case 0x4b762: { next=0x4b768;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b768u);
next=target;
slot=310;break;}
case 0x4b768: { next=0x4b76a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=311;break;}
case 0x4b76a: { next=0x4b770;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b770u);
next=target;
slot=312;break;}
case 0x4b770: { next=0x4b774;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b780u;
slot=313;break;}
case 0x4b774: { next=0x4b776;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=314;break;}
case 0x4b776: { next=0x4b77a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=315;break;}
case 0x4b77a: { next=0x4b780;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x88",6))return 0;
next=0x33888u;
slot=316;break;}
case 0x4b780: { next=0x4b786;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=317;break;}
case 0x4ba38: { next=0x4ba3c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ba48u;
slot=318;break;}
case 0x4ba3c: { next=0x4ba3e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=319;break;}
case 0x4ba3e: { next=0x4ba42;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=320;break;}
case 0x4ba42: { next=0x4ba48;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=321;break;}
case 0x4ba48: { next=0x4ba4a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=322;break;}
case 0x4ba4a: { next=0x4ba50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ba50u);
next=target;
slot=323;break;}
case 0x4ba50: { next=0x4ba54;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=324;break;}
case 0x4ba54: { next=0x4ba56;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=325;break;}
case 0x4ba56: { next=0x4ba5a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ba66u;
slot=326;break;}
case 0x4ba5a: { next=0x4ba5c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=327;break;}
case 0x4ba5c: { next=0x4ba60;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=328;break;}
case 0x4ba60: { next=0x4ba66;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x28",6))return 0;
next=0x1c028u;
slot=329;break;}
case 0x4ba66: { next=0x4ba6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ba6cu);
next=target;
slot=330;break;}
case 0x4ba6c: { next=0x4ba70;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=331;break;}
case 0x4ba70: { next=0x4ba72;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=332;break;}
case 0x4ba72: { next=0x4ba78;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=333;break;}
case 0x4ba78: { next=0x4ba82;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xba\xba\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4babau & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=334;break;}
case 0x4ba82: { next=0x4ba88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ba88u);
next=target;
slot=335;break;}
case 0x4ba88: { next=0x4ba8e;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x28\x08\x28",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (40)),(uint32_t)(value));
render_nz(value,4);
slot=336;break;}
case 0x4ba8e: { next=0x4ba94;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x2e\x08\x2e",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (46)),(uint32_t)(value));
render_nz(value,4);
slot=337;break;}
case 0x4ba94: { next=0x4ba96;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=338;break;}
case 0x4ba96: { next=0x4ba9c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ba9cu);
next=target;
slot=339;break;}
case 0x4ba9c: { next=0x4baa0;
if(memcmp(g_rom+pc,"\x2c\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[6]=value;
slot=340;break;}
case 0x4baa0: { next=0x4baa6;
if(memcmp(g_rom+pc,"\x31\x6e\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=341;break;}
case 0x4baa6: { next=0x4baaa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=342;break;}
case 0x4baaa: { next=0x4bab0;
if(memcmp(g_rom+pc,"\x00\x6d\x00\x20\x00\x42",6))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[5] + (66)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[5] + (66)),(uint16_t)(value));
render_nz(value,2);
slot=343;break;}
case 0x4bab0: { next=0x4bab6;
if(memcmp(g_rom+pc,"\x11\x7c\x00\xff\x00\x47",6))return 0;
uint32_t value=0xffu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (71)),(uint8_t)(value));
render_nz(value,1);
slot=344;break;}
case 0x4bab6: { next=0x4baba;
if(memcmp(g_rom+pc,"\x60\x00\x01\x7c",4))return 0;
next=(1)?0x4bc34u:next;
slot=345;break;}
case 0x4baba: { next=0x4bac0;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x17\x00\xd5",6))return 0;
uint32_t value=0x801700d5u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=346;break;}
case 0x4bac0: { next=0x4bac6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bac6u);
next=target;
slot=347;break;}
case 0x4bac6: { next=0x4bacc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4baccu);
next=target;
slot=348;break;}
case 0x4bacc: { next=0x4bad4;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=349;break;}
case 0x4bad4: { next=0x4bada;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x88\x00\x48",6))return 0;
uint32_t value=0x88u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=350;break;}
case 0x4bada: { next=0x4bae0;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=351;break;}
case 0x4bae0: { next=0x4bae6;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=352;break;}
case 0x4bae6: { next=0x4baec;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x1e\x00\x1e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (30)));
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=353;break;}
case 0x4baec: { next=0x4baee;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=354;break;}
case 0x4baee: { next=0x4baf2;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=355;break;}
case 0x4baf2: { next=0x4baf8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4baf8u);
next=target;
slot=356;break;}
case 0x4baf8: { next=0x4bafe;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=357;break;}
case 0x4bafe: { next=0x4bb02;
if(memcmp(g_rom+pc,"\x04\x40\x01\x80",4))return 0;
uint32_t b=0x180u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=358;break;}
case 0x4bb02: { next=0x4bb06;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=359;break;}
case 0x4bb06: { next=0x4bb0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb0cu);
next=target;
slot=360;break;}
case 0x4bb0c: { next=0x4bb16;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xbb\x88\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4bb88u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=361;break;}
case 0x4bb16: { next=0x4bb1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb1cu);
next=target;
slot=362;break;}
case 0x4bb1c: { next=0x4bb24;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x02\x00\x00\x00\x0c",8))return 0;
uint32_t value=0x20000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=363;break;}
case 0x4bb24: { next=0x4bb2a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=364;break;}
case 0x4bb2a: { next=0x4bb2c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=365;break;}
case 0x4bb2c: { next=0x4bb32;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb32u);
next=target;
slot=366;break;}
case 0x4bb32: { next=0x4bb36;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=367;break;}
case 0x4bb36: { next=0x4bb38;
if(memcmp(g_rom+pc,"\xd0\x8a",2))return 0;
uint32_t b=g_cpu.A[2] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=368;break;}
case 0x4bb38: { next=0x4bb3c;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=369;break;}
case 0x4bb3c: { next=0x4bb40;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xec",4))return 0;
next=((g_cpu.SR&8)!=0)?0x4bb2au:next;
slot=370;break;}
case 0x4bb40: { next=0x4bb46;
if(memcmp(g_rom+pc,"\x34\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=371;break;}
case 0x4bb46: { next=0x4bb4a;
if(memcmp(g_rom+pc,"\x04\x42\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=372;break;}
case 0x4bb4a: { next=0x4bb4e;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=373;break;}
case 0x4bb4e: { next=0x4bb50;
if(memcmp(g_rom+pc,"\xb2\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=374;break;}
case 0x4bb50: { next=0x4bb54;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xd8",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x4bb2au:next;
slot=375;break;}
case 0x4bb54: { next=0x4bb5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb5au);
next=target;
slot=376;break;}
case 0x4bb5a: { next=0x4bb60;
if(memcmp(g_rom+pc,"\x34\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=377;break;}
case 0x4bb60: { next=0x4bb64;
if(memcmp(g_rom+pc,"\x04\x42\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=378;break;}
case 0x4bb64: { next=0x4bb68;
if(memcmp(g_rom+pc,"\x31\x42\x00\x14",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=379;break;}
case 0x4bb68: { next=0x4bb6a;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=380;break;}
case 0x4bb6a: { next=0x4bb6e;
if(memcmp(g_rom+pc,"\x31\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=381;break;}
case 0x4bb6e: { next=0x4bb70;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=382;break;}
case 0x4bb70: { next=0x4bb76;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb76u);
next=target;
slot=383;break;}
case 0x4bb76: { next=0x4bb7c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x0a",6))return 0;
uint32_t value=0xa000au & 0xffffffffu;
g_cpu.A[3]=value;
slot=384;break;}
case 0x4bb7c: { next=0x4bb82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb82u);
next=target;
slot=385;break;}
case 0x4bb82: { next=0x4bb88;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=386;break;}
case 0x4bb88: { next=0x4bb8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb8eu);
next=target;
slot=387;break;}
case 0x4bb8e: { next=0x4bb90;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=388;break;}
case 0x4bb90: { next=0x4bb96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb96u);
next=target;
slot=389;break;}
case 0x4bb96: { next=0x4bb9a;
if(memcmp(g_rom+pc,"\x61\x00\x23\x10",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4bb9au);
next=target;
slot=390;break;}
case 0x4bb9a: { next=0x4bb9e;
if(memcmp(g_rom+pc,"\x60\x00\x12\x36",4))return 0;
next=(1)?0x4cdd2u:next;
slot=391;break;}
case 0x4c80c: { next=0x4c810;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c81cu;
slot=392;break;}
case 0x4c810: { next=0x4c812;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=393;break;}
case 0x4c812: { next=0x4c816;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=394;break;}
case 0x4c816: { next=0x4c81c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=395;break;}
case 0x4c81c: { next=0x4c820;
if(memcmp(g_rom+pc,"\x61\x00\x23\xc0",4))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c820u);
next=target;
slot=396;break;}
case 0x4c820: { next=0x4c822;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=397;break;}
case 0x4c822: { next=0x4c826;
if(memcmp(g_rom+pc,"\x61\x00\x24\xe6",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c826u);
next=target;
slot=398;break;}
case 0x4c826: { next=0x4c82a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c836u;
slot=399;break;}
case 0x4c82a: { next=0x4c82c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=400;break;}
case 0x4c82c: { next=0x4c830;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=401;break;}
case 0x4c830: { next=0x4c836;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc8\xf2",6))return 0;
next=0x4c8f2u;
slot=402;break;}
case 0x4c836: { next=0x4c83c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x20",6))return 0;
uint32_t value=0x40020u & 0xffffffffu;
g_cpu.A[3]=value;
slot=403;break;}
case 0x4c83c: { next=0x4c842;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c842u);
next=target;
slot=404;break;}
case 0x4c842: { next=0x4c84c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xc8\x9a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4c89au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=405;break;}
case 0x4c84c: { next=0x4c852;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c852u);
next=target;
slot=406;break;}
case 0x4c852: { next=0x4c858;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x06\x00\x3e",6))return 0;
uint32_t value=0x6u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=407;break;}
case 0x4c858: { next=0x4c85c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=408;break;}
case 0x4c85c: { next=0x4c860;
if(memcmp(g_rom+pc,"\x61\x00\x24\xb2",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c860u);
next=target;
slot=409;break;}
case 0x4c860: { next=0x4c866;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x30",6))return 0;
uint32_t value=0x30030u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=410;break;}
case 0x4c866: { next=0x4c86a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c876u;
slot=411;break;}
case 0x4c86a: { next=0x4c86c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=412;break;}
case 0x4c86c: { next=0x4c870;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=413;break;}
case 0x4c870: { next=0x4c876;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=414;break;}
case 0x4c876: { next=0x4c87c;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x09\x00\x3e",6))return 0;
uint32_t value=0x9u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=415;break;}
case 0x4c87c: { next=0x4c882;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c882u);
next=target;
slot=416;break;}
case 0x4c882: { next=0x4c886;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c892u;
slot=417;break;}
case 0x4c886: { next=0x4c888;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=418;break;}
case 0x4c888: { next=0x4c88c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=419;break;}
case 0x4c88c: { next=0x4c892;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xc8\xf2",6))return 0;
next=0x4c8f2u;
slot=420;break;}
case 0x4c892: { next=0x4c896;
if(memcmp(g_rom+pc,"\x61\x00\x24\x16",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c896u);
next=target;
slot=421;break;}
case 0x4c896: { next=0x4c89a;
if(memcmp(g_rom+pc,"\x60\x00\x24\x66",4))return 0;
next=(1)?0x4ecfeu:next;
slot=422;break;}
case 0x4c89a: { next=0x4c8a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8a0u);
next=target;
slot=423;break;}
case 0x4c8a0: { next=0x4c8a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x20",6))return 0;
uint32_t target=0x1b920u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8a6u);
next=target;
slot=424;break;}
case 0x4c8a6: { next=0x4c8ac;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=425;break;}
case 0x4c8ac: { next=0x4c8ae;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=426;break;}
case 0x4c8ae: { next=0x4c8b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8b4u);
next=target;
slot=427;break;}
case 0x4c8b4: { next=0x4c8ba;
if(memcmp(g_rom+pc,"\xd5\xfc\x00\x00\x20\x00",6))return 0;
uint32_t value=0x2000u & 0xffffffffu;
g_cpu.A[2]+=value;
slot=428;break;}
case 0x4c8ba: { next=0x4c8bc;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=429;break;}
case 0x4c8bc: { next=0x4c8c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xf0",6))return 0;
uint32_t target=0x1edf0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8c2u);
next=target;
slot=430;break;}
case 0x4c8c2: { next=0x4c8c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8c8u);
next=target;
slot=431;break;}
case 0x4c8c8: { next=0x4c8ce;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x08",6))return 0;
uint32_t b=0x8u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=432;break;}
case 0x4c8ce: { next=0x4c8d2;
if(memcmp(g_rom+pc,"\x62\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&5)==0)?0x4c8acu:next;
slot=433;break;}
case 0x4c8d2: { next=0x4c8d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8d8u);
next=target;
slot=434;break;}
case 0x4c8d8: { next=0x4c8de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8deu);
next=target;
slot=435;break;}
case 0x4c8de: { next=0x4c8e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8e4u);
next=target;
slot=436;break;}
case 0x4c8e4: { next=0x4c8e6;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=437;break;}
case 0x4c8e6: { next=0x4c8ec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8ecu);
next=target;
slot=438;break;}
case 0x4c8ec: { next=0x4c8f2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=439;break;}
case 0x4c8f2: { next=0x4c8f6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=440;break;}
case 0x4c8f6: { next=0x4c8fa;
if(memcmp(g_rom+pc,"\x61\x00\x24\x18",4))return 0;
uint32_t target=0x4ed10u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c8fau);
next=target;
slot=441;break;}
case 0x4c8fa: { next=0x4c900;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x20",6))return 0;
uint32_t value=0x10020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=442;break;}
case 0x4c900: { next=0x4c906;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=443;break;}
case 0x4d2ae: { next=0x4d2b2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d2beu;
slot=444;break;}
case 0x4d2b2: { next=0x4d2b4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=445;break;}
case 0x4d2b4: { next=0x4d2b8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=446;break;}
case 0x4d2b8: { next=0x4d2be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=447;break;}
case 0x4d2be: { next=0x4d2c4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.A[1]=value;
slot=448;break;}
case 0x4d2c4: { next=0x4d2c8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d2d4u;
slot=449;break;}
case 0x4d2c8: { next=0x4d2ca;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=450;break;}
case 0x4d2ca: { next=0x4d2ce;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=451;break;}
case 0x4d2ce: { next=0x4d2d4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=452;break;}
case 0x4d2d4: { next=0x4d2d6;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=453;break;}
case 0x4d2d6: { next=0x4d2da;
if(memcmp(g_rom+pc,"\x61\x00\x1a\x32",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d2dau);
next=target;
slot=454;break;}
case 0x4d2da: { next=0x4d2dc;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=455;break;}
case 0x4d2dc: { next=0x4d2e0;
if(memcmp(g_rom+pc,"\x61\x00\x1a\x2c",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d2e0u);
next=target;
slot=456;break;}
case 0x4d2e0: { next=0x4d2ea;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd3\x38\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d338u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=457;break;}
case 0x4d2ea: { next=0x4d2f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d2f0u);
next=target;
slot=458;break;}
case 0x4d2f0: { next=0x4d2f4;
if(memcmp(g_rom+pc,"\x2d\x8b\x08\x14",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=459;break;}
case 0x4d2f4: { next=0x4d2fa;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x0c",6))return 0;
uint32_t value=0x5000cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=460;break;}
case 0x4d2fa: { next=0x4d2fe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d30au;
slot=461;break;}
case 0x4d2fe: { next=0x4d300;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=462;break;}
case 0x4d300: { next=0x4d304;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=463;break;}
case 0x4d304: { next=0x4d30a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=464;break;}
case 0x4d30a: { next=0x4d30c;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=465;break;}
case 0x4d30c: { next=0x4d312;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d312u);
next=target;
slot=466;break;}
case 0x4d312: { next=0x4d316;
if(memcmp(g_rom+pc,"\x61\x00\x19\x96",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d316u);
next=target;
slot=467;break;}
case 0x4d316: { next=0x4d31a;
if(memcmp(g_rom+pc,"\x60\x00\x19\xe6",4))return 0;
next=(1)?0x4ecfeu:next;
slot=468;break;}
case 0x4d31a: { next=0x4d31c;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=469;break;}
case 0x4d31c: { next=0x4d322;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d322u);
next=target;
slot=470;break;}
case 0x4d322: { next=0x4d324;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=471;break;}
case 0x4d324: { next=0x4d32a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d32au);
next=target;
slot=472;break;}
case 0x4d32a: { next=0x4d32c;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=473;break;}
case 0x4d32c: { next=0x4d332;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d332u);
next=target;
slot=474;break;}
case 0x4d332: { next=0x4d338;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=475;break;}
case 0x4d338: { next=0x4d33e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=476;break;}
case 0x4d33e: { next=0x4d348;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd3\x1a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d31au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=477;break;}
case 0x4d348: { next=0x4d34e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d34eu);
next=target;
slot=478;break;}
case 0x4d34e: { next=0x4d354;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x30",6))return 0;
uint32_t value=0x60030u & 0xffffffffu;
g_cpu.A[3]=value;
slot=479;break;}
case 0x4d354: { next=0x4d35a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d35au);
next=target;
slot=480;break;}
case 0x4d35a: { next=0x4d360;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d360u);
next=target;
slot=481;break;}
case 0x4d360: { next=0x4d366;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=482;break;}
case 0x4d366: { next=0x4d36c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d36cu);
next=target;
slot=483;break;}
case 0x4d36c: { next=0x4d36e;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=484;break;}
case 0x4d36e: { next=0x4d370;
if(memcmp(g_rom+pc,"\x72\x40",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[1],4);
slot=485;break;}
case 0x4d370: { next=0x4d37a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd3\xe6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d3e6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=486;break;}
case 0x4d37a: { next=0x4d380;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d380u);
next=target;
slot=487;break;}
case 0x4d380: { next=0x4d384;
if(memcmp(g_rom+pc,"\x61\x00\x00\xde",4))return 0;
uint32_t target=0x4d460u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d384u);
next=target;
slot=488;break;}
case 0x4d384: { next=0x4d38a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\xc9\x6c",6))return 0;
uint32_t value=0x3c96cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=489;break;}
case 0x4d38a: { next=0x4d390;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=490;break;}
case 0x4d390: { next=0x4d396;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d396u);
next=target;
slot=491;break;}
case 0x4d396: { next=0x4d39c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d39cu);
next=target;
slot=492;break;}
case 0x4d39c: { next=0x4d39e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=493;break;}
case 0x4d39e: { next=0x4d3a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3a4u);
next=target;
slot=494;break;}
case 0x4d3a4: { next=0x4d3aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3aau);
next=target;
slot=495;break;}
case 0x4d3aa: { next=0x4d3ac;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=496;break;}
case 0x4d3ac: { next=0x4d3b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3b2u);
next=target;
slot=497;break;}
case 0x4d3b2: { next=0x4d3b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3b8u);
next=target;
slot=498;break;}
case 0x4d3b8: { next=0x4d3ba;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=499;break;}
case 0x4d3ba: { next=0x4d3c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3c0u);
next=target;
slot=500;break;}
case 0x4d3c0: { next=0x4d3c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3c6u);
next=target;
slot=501;break;}
case 0x4d3c6: { next=0x4d3c8;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=502;break;}
case 0x4d3c8: { next=0x4d3ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3ceu);
next=target;
slot=503;break;}
case 0x4d3ce: { next=0x4d3d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3d4u);
next=target;
slot=504;break;}
case 0x4d3d4: { next=0x4d3d6;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=505;break;}
case 0x4d3d6: { next=0x4d3dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3dcu);
next=target;
slot=506;break;}
case 0x4d3dc: { next=0x4d3e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3e2u);
next=target;
slot=507;break;}
case 0x4d3e2: { next=0x4d3e6;
if(memcmp(g_rom+pc,"\x60\x00\x00\xf0",4))return 0;
next=(1)?0x4d4d4u:next;
slot=508;break;}
case 0x4d3e6: { next=0x4d3e8;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=509;break;}
case 0x4d3e8: { next=0x4d3ea;
if(memcmp(g_rom+pc,"\x2f\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=510;break;}
case 0x4d3ea: { next=0x4d3f0;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x06\x00\xee",6))return 0;
uint32_t value=0x800600eeu & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=511;break;}
case 0x4d3f0: { next=0x4d3f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d3f6u);
next=target;
slot=512;break;}
case 0x4d3f6: { next=0x4d3fe;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=513;break;}
case 0x4d3fe: { next=0x4d404;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x3d\x00\x48",6))return 0;
uint32_t value=0x3du & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=514;break;}
case 0x4d404: { next=0x4d40a;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=515;break;}
case 0x4d40a: { next=0x4d40c;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=516;break;}
case 0x4d40c: { next=0x4d40e;
if(memcmp(g_rom+pc,"\x22\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=517;break;}
case 0x4d40e: { next=0x4d414;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x78",6))return 0;
uint32_t target=0x1c378u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d414u);
next=target;
slot=518;break;}
case 0x4d414: { next=0x4d41a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d41au);
next=target;
slot=519;break;}
case 0x4d41a: { next=0x4d420;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d420u);
next=target;
slot=520;break;}
case 0x4d420: { next=0x4d422;
if(memcmp(g_rom+pc,"\x24\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[2]=value;
slot=521;break;}
case 0x4d422: { next=0x4d426;
if(memcmp(g_rom+pc,"\x21\x4a\x00\x08",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=522;break;}
case 0x4d426: { next=0x4d42c;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x04\xd4\x4c",6))return 0;
g_cpu.A[1]=0x4d44cu;
slot=523;break;}
case 0x4d42c: { next=0x4d42e;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=524;break;}
case 0x4d42e: { next=0x4d432;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d43eu;
slot=525;break;}
case 0x4d432: { next=0x4d434;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=526;break;}
case 0x4d434: { next=0x4d438;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=527;break;}
case 0x4d438: { next=0x4d43e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=528;break;}
case 0x4d43e: { next=0x4d440;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=529;break;}
case 0x4d440: { next=0x4d446;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\xac",6))return 0;
uint32_t target=0x345acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d446u);
next=target;
slot=530;break;}
case 0x4d446: { next=0x4d44c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=531;break;}
case 0x4d460: { next=0x4d464;
if(memcmp(g_rom+pc,"\x48\xe7\xf0\x10",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=532;break;}
case 0x4d464: { next=0x4d468;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=533;break;}
case 0x4d468: { next=0x4d46e;
if(memcmp(g_rom+pc,"\x47\xf9\x00\x04\xed\xb4",6))return 0;
g_cpu.A[3]=0x4edb4u;
slot=534;break;}
case 0x4d46e: { next=0x4d472;
if(memcmp(g_rom+pc,"\x16\x33\x00\x00",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[3] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[3]=(g_cpu.D[3]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=535;break;}
case 0x4d472: { next=0x4d474;
if(memcmp(g_rom+pc,"\x48\x83",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)((uint32_t)(int32_t)(int8_t)value);
render_nz(g_cpu.D[3],2);
slot=536;break;}
case 0x4d474: { next=0x4d47a;
if(memcmp(g_rom+pc,"\x47\xf9\x00\x04\xd4\xa0",6))return 0;
g_cpu.A[3]=0x4d4a0u;
slot=537;break;}
case 0x4d47a: { next=0x4d480;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x48",6))return 0;
uint32_t target=0x14b48u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d480u);
next=target;
slot=538;break;}
case 0x4d480: { next=0x4d482;
if(memcmp(g_rom+pc,"\x65\x06",2))return 0;
next=((g_cpu.SR&1)!=0)?0x4d488u:next;
slot=539;break;}
case 0x4d488: { next=0x4d48c;
if(memcmp(g_rom+pc,"\x30\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=540;break;}
case 0x4d48c: { next=0x4d490;
if(memcmp(g_rom+pc,"\x10\x33\x00\x00",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[3] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=541;break;}
case 0x4d490: { next=0x4d492;
if(memcmp(g_rom+pc,"\x48\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)((uint32_t)(int32_t)(int8_t)value);
render_nz(g_cpu.D[0],2);
slot=542;break;}
case 0x4d492: { next=0x4d494;
if(memcmp(g_rom+pc,"\x32\x03",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=543;break;}
case 0x4d494: { next=0x4d49a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d49au);
next=target;
slot=544;break;}
case 0x4d49a: { next=0x4d49e;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x0f",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=545;break;}
case 0x4d49e: { next=0x4d4a0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=546;break;}
case 0x4d4d4: { next=0x4d4d6;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0x4d4e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d4d6u);
next=target;
slot=547;break;}
case 0x4d4d6: { next=0x4d4d8;
if(memcmp(g_rom+pc,"\x61\x08",2))return 0;
uint32_t target=0x4d4e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d4d8u);
next=target;
slot=548;break;}
case 0x4d4d8: { next=0x4d4da;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0x4d4e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d4dau);
next=target;
slot=549;break;}
case 0x4d4da: { next=0x4d4e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=550;break;}
case 0x4d4e0: { next=0x4d4e4;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=551;break;}
case 0x4d4e4: { next=0x4d4ea;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xc0\xff\xf0",6))return 0;
uint32_t value=0xffc0fff0u & 0xffffffffu;
g_cpu.A[3]=value;
slot=552;break;}
case 0x4d4ea: { next=0x4d4ec;
if(memcmp(g_rom+pc,"\x61\x3a",2))return 0;
uint32_t target=0x4d526u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d4ecu);
next=target;
slot=553;break;}
case 0x4d4ec: { next=0x4d4f2;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xd0\xff\xfc",6))return 0;
uint32_t value=0xffd0fffcu & 0xffffffffu;
g_cpu.A[3]=value;
slot=554;break;}
case 0x4d4f2: { next=0x4d4f4;
if(memcmp(g_rom+pc,"\x61\x32",2))return 0;
uint32_t target=0x4d526u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d4f4u);
next=target;
slot=555;break;}
case 0x4d4f4: { next=0x4d4f6;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=556;break;}
case 0x4d4f6: { next=0x4d4fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d4fcu);
next=target;
slot=557;break;}
case 0x4d4fc: { next=0x4d502;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xc0\x00\x02",6))return 0;
uint32_t value=0xffc00002u & 0xffffffffu;
g_cpu.A[3]=value;
slot=558;break;}
case 0x4d502: { next=0x4d504;
if(memcmp(g_rom+pc,"\x61\x22",2))return 0;
uint32_t target=0x4d526u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d504u);
next=target;
slot=559;break;}
case 0x4d504: { next=0x4d50a;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xf0\xff\xf0",6))return 0;
uint32_t value=0xfff0fff0u & 0xffffffffu;
g_cpu.A[3]=value;
slot=560;break;}
case 0x4d50a: { next=0x4d50c;
if(memcmp(g_rom+pc,"\x61\x1a",2))return 0;
uint32_t target=0x4d526u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d50cu);
next=target;
slot=561;break;}
case 0x4d50c: { next=0x4d50e;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=562;break;}
case 0x4d50e: { next=0x4d514;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d514u);
next=target;
slot=563;break;}
case 0x4d514: { next=0x4d51a;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xe0\xff\xf8",6))return 0;
uint32_t value=0xffe0fff8u & 0xffffffffu;
g_cpu.A[3]=value;
slot=564;break;}
case 0x4d51a: { next=0x4d51c;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0x4d526u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d51cu);
next=target;
slot=565;break;}
case 0x4d51c: { next=0x4d51e;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=566;break;}
case 0x4d51e: { next=0x4d524;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d524u);
next=target;
slot=567;break;}
case 0x4d524: { next=0x4d526;
if(memcmp(g_rom+pc,"\x4e\xd2",2))return 0;
next=(uint32_t)(g_cpu.A[2] + (0));
slot=568;break;}
case 0x4d526: { next=0x4d528;
if(memcmp(g_rom+pc,"\x70\x19",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x19;
render_nz(g_cpu.D[0],4);
slot=569;break;}
case 0x4d528: { next=0x4d52e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1c\x3e",6))return 0;
next=0x31c3eu;
slot=570;break;}
case 0x4d596: { next=0x4d59a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d5a6u;
slot=571;break;}
case 0x4d59a: { next=0x4d59c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=572;break;}
case 0x4d59c: { next=0x4d5a0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=573;break;}
case 0x4d5a0: { next=0x4d5a6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=574;break;}
case 0x4d5a6: { next=0x4d5aa;
if(memcmp(g_rom+pc,"\x61\x00\x16\x36",4))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d5aau);
next=target;
slot=575;break;}
case 0x4d5aa: { next=0x4d5b0;
if(memcmp(g_rom+pc,"\x42\x79\x00\xff\x9f\xc0",6))return 0;
m68k_write16(0xff9fc0u,(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=576;break;}
case 0x4d5b0: { next=0x4d5b6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x4b\x00",6))return 0;
uint32_t value=0x14b00u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=577;break;}
case 0x4d5b6: { next=0x4d5bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d5bcu);
next=target;
slot=578;break;}
case 0x4d5bc: { next=0x4d5c0;
if(memcmp(g_rom+pc,"\x61\x00\x17\x30",4))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d5c0u);
next=target;
slot=579;break;}
case 0x4d5c0: { next=0x4d5c2;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=580;break;}
case 0x4d5c2: { next=0x4d5c6;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=581;break;}
case 0x4d5c6: { next=0x4d5cc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x06\x00\x04",6))return 0;
uint32_t value=0x60004u & 0xffffffffu;
g_cpu.A[1]=value;
slot=582;break;}
case 0x4d5cc: { next=0x4d5d0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d5dcu;
slot=583;break;}
case 0x4d5d0: { next=0x4d5d2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=584;break;}
case 0x4d5d2: { next=0x4d5d6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=585;break;}
case 0x4d5d6: { next=0x4d5dc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=586;break;}
case 0x4d5dc: { next=0x4d5e0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=587;break;}
case 0x4d5e0: { next=0x4d5e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d5e6u);
next=target;
slot=588;break;}
case 0x4d5e6: { next=0x4d5f0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=589;break;}
case 0x4d5f0: { next=0x4d5f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xe8",6))return 0;
uint32_t target=0x1bce8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d5f6u);
next=target;
slot=590;break;}
case 0x4d5f6: { next=0x4d5fa;
if(memcmp(g_rom+pc,"\x61\x00\x00\xf4",4))return 0;
uint32_t target=0x4d6ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d5fau);
next=target;
slot=591;break;}
case 0x4d5fa: { next=0x4d5fe;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=592;break;}
case 0x4d5fe: { next=0x4d604;
if(memcmp(g_rom+pc,"\x21\x76\x08\x10\x00\x10",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
m68k_write32((uint32_t)(g_cpu.A[0] + (16)),(uint32_t)(value));
render_nz(value,4);
slot=593;break;}
case 0x4d604: { next=0x4d60a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=594;break;}
case 0x4d60a: { next=0x4d610;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\xde",6))return 0;
uint32_t target=0x28cdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d610u);
next=target;
slot=595;break;}
case 0x4d610: { next=0x4d612;
if(memcmp(g_rom+pc,"\xbc\x45",2))return 0;
uint32_t b=g_cpu.D[5] & 0xffffu;
uint32_t a=g_cpu.D[6] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=596;break;}
case 0x4d612: { next=0x4d614;
if(memcmp(g_rom+pc,"\x62\x02",2))return 0;
next=((g_cpu.SR&5)==0)?0x4d616u:next;
slot=597;break;}
case 0x4d616: { next=0x4d61c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d61cu);
next=target;
slot=598;break;}
case 0x4d61c: { next=0x4d61e;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=599;break;}
case 0x4d61e: { next=0x4d622;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1a",4))return 0;
uint32_t value=0x1au & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=600;break;}
case 0x4d622: { next=0x4d628;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf6\x00\x00",6))return 0;
uint32_t value=0xfff60000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=601;break;}
case 0x4d628: { next=0x4d62e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=602;break;}
case 0x4d62e: { next=0x4d630;
if(memcmp(g_rom+pc,"\x76\x03",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[3],4);
slot=603;break;}
case 0x4d630: { next=0x4d634;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=604;break;}
case 0x4d634: { next=0x4d638;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d644u;
slot=605;break;}
case 0x4d638: { next=0x4d63a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=606;break;}
case 0x4d63a: { next=0x4d63e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=607;break;}
case 0x4d63e: { next=0x4d644;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=608;break;}
case 0x4d644: { next=0x4d64a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d64au);
next=target;
slot=609;break;}
case 0x4d64a: { next=0x4d64c;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=610;break;}
case 0x4d64c: { next=0x4d652;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d652u);
next=target;
slot=611;break;}
case 0x4d652: { next=0x4d656;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1a",4))return 0;
uint32_t value=0x1au & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=612;break;}
case 0x4d656: { next=0x4d65c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d65cu);
next=target;
slot=613;break;}
case 0x4d65c: { next=0x4d662;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d662u);
next=target;
slot=614;break;}
case 0x4d662: { next=0x4d664;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=615;break;}
case 0x4d664: { next=0x4d66a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d66au);
next=target;
slot=616;break;}
case 0x4d66a: { next=0x4d66e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=617;break;}
case 0x4d66e: { next=0x4d674;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d674u);
next=target;
slot=618;break;}
case 0x4d674: { next=0x4d676;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=619;break;}
case 0x4d676: { next=0x4d67a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d686u;
slot=620;break;}
case 0x4d67a: { next=0x4d67c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=621;break;}
case 0x4d67c: { next=0x4d680;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=622;break;}
case 0x4d680: { next=0x4d686;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=623;break;}
case 0x4d686: { next=0x4d688;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=624;break;}
case 0x4d688: { next=0x4d68e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d68eu);
next=target;
slot=625;break;}
case 0x4d68e: { next=0x4d692;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=626;break;}
case 0x4d692: { next=0x4d698;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d698u);
next=target;
slot=627;break;}
case 0x4d698: { next=0x4d69a;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=628;break;}
case 0x4d69a: { next=0x4d69c;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=629;break;}
case 0x4d69c: { next=0x4d69e;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=630;break;}
case 0x4d69e: { next=0x4d6a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6a4u);
next=target;
slot=631;break;}
case 0x4d6a4: { next=0x4d6a6;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=632;break;}
case 0x4d6a6: { next=0x4d6ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6acu);
next=target;
slot=633;break;}
case 0x4d6ac: { next=0x4d6b0;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=634;break;}
case 0x4d6b0: { next=0x4d6b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6b6u);
next=target;
slot=635;break;}
case 0x4d6b6: { next=0x4d6ba;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=636;break;}
case 0x4d6ba: { next=0x4d6bc;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=637;break;}
case 0x4d6bc: { next=0x4d6c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6c2u);
next=target;
slot=638;break;}
case 0x4d6c2: { next=0x4d6c4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=639;break;}
case 0x4d6c4: { next=0x4d6ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6cau);
next=target;
slot=640;break;}
case 0x4d6ca: { next=0x4d6ce;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d6dau;
slot=641;break;}
case 0x4d6ce: { next=0x4d6d0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=642;break;}
case 0x4d6d0: { next=0x4d6d4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=643;break;}
case 0x4d6d4: { next=0x4d6da;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x88",6))return 0;
next=0x33888u;
slot=644;break;}
case 0x4d6da: { next=0x4d6dc;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=645;break;}
case 0x4d6dc: { next=0x4d6e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6e2u);
next=target;
slot=646;break;}
case 0x4d6e2: { next=0x4d6e4;
if(memcmp(g_rom+pc,"\x20\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[0]=value;
slot=647;break;}
case 0x4d6e4: { next=0x4d6e8;
if(memcmp(g_rom+pc,"\x61\x00\x15\xc4",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6e8u);
next=target;
slot=648;break;}
case 0x4d6e8: { next=0x4d6ec;
if(memcmp(g_rom+pc,"\x60\x00\x16\x14",4))return 0;
next=(1)?0x4ecfeu:next;
slot=649;break;}
case 0x4d6ec: { next=0x4d6f0;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=650;break;}
case 0x4d6f0: { next=0x4d6f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d6f6u);
next=target;
slot=651;break;}
case 0x4d6f6: { next=0x4d6fe;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=652;break;}
case 0x4d6fe: { next=0x4d704;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x10\x00\x48",6))return 0;
uint32_t value=0x10u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=653;break;}
case 0x4d704: { next=0x4d706;
if(memcmp(g_rom+pc,"\x2e\x17",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=654;break;}
case 0x4d706: { next=0x4d70c;
if(memcmp(g_rom+pc,"\x31\x76\x78\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=655;break;}
case 0x4d70c: { next=0x4d70e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=656;break;}
case 0x4d70e: { next=0x4d712;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=657;break;}
case 0x4d712: { next=0x4d718;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x78",6))return 0;
uint32_t target=0x1c378u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d718u);
next=target;
slot=658;break;}
case 0x4d718: { next=0x4d71e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d71eu);
next=target;
slot=659;break;}
case 0x4d71e: { next=0x4d724;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d724u);
next=target;
slot=660;break;}
case 0x4d724: { next=0x4d726;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=661;break;}
case 0x4d726: { next=0x4d72a;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=662;break;}
case 0x4d72a: { next=0x4d72c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=663;break;}
case 0x4d72c: { next=0x4d730;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d73cu;
slot=664;break;}
case 0x4d730: { next=0x4d732;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=665;break;}
case 0x4d732: { next=0x4d736;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=666;break;}
case 0x4d736: { next=0x4d73c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=667;break;}
case 0x4d73c: { next=0x4d740;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=668;break;}
case 0x4d740: { next=0x4d746;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d746u);
next=target;
slot=669;break;}
case 0x4d746: { next=0x4d748;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=670;break;}
case 0x4d748: { next=0x4d74c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d758u;
slot=671;break;}
case 0x4d74c: { next=0x4d74e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=672;break;}
case 0x4d74e: { next=0x4d752;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=673;break;}
case 0x4d752: { next=0x4d758;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=674;break;}
case 0x4d758: { next=0x4d75a;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=675;break;}
case 0x4d75a: { next=0x4d760;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d760u);
next=target;
slot=676;break;}
case 0x4d760: { next=0x4d762;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=677;break;}
case 0x4d762: { next=0x4d766;
if(memcmp(g_rom+pc,"\x61\x00\x15\xa6",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d766u);
next=target;
slot=678;break;}
case 0x4d766: { next=0x4d768;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=679;break;}
case 0x4d768: { next=0x4d76c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d778u;
slot=680;break;}
case 0x4d76c: { next=0x4d76e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=681;break;}
case 0x4d76e: { next=0x4d772;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=682;break;}
case 0x4d772: { next=0x4d778;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=683;break;}
case 0x4d778: { next=0x4d782;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xd7\xd0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4d7d0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=684;break;}
case 0x4d782: { next=0x4d788;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d788u);
next=target;
slot=685;break;}
case 0x4d788: { next=0x4d78e;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x12",6))return 0;
uint32_t value=0x12u & 0xffffffffu;
g_cpu.A[2]=value;
slot=686;break;}
case 0x4d78e: { next=0x4d790;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=687;break;}
case 0x4d790: { next=0x4d794;
if(memcmp(g_rom+pc,"\x61\x00\x15\x78",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d794u);
next=target;
slot=688;break;}
case 0x4d794: { next=0x4d798;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=689;break;}
case 0x4d798: { next=0x4d79e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d79eu);
next=target;
slot=690;break;}
case 0x4d79e: { next=0x4d7a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7a4u);
next=target;
slot=691;break;}
case 0x4d7a4: { next=0x4d7a6;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=692;break;}
case 0x4d7a6: { next=0x4d7a8;
if(memcmp(g_rom+pc,"\x29\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=693;break;}
case 0x4d7a8: { next=0x4d7ac;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d7b8u;
slot=694;break;}
case 0x4d7ac: { next=0x4d7ae;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=695;break;}
case 0x4d7ae: { next=0x4d7b2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=696;break;}
case 0x4d7b2: { next=0x4d7b8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=697;break;}
case 0x4d7b8: { next=0x4d7ba;
if(memcmp(g_rom+pc,"\x24\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[2]=value;
slot=698;break;}
case 0x4d7ba: { next=0x4d7bc;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=699;break;}
case 0x4d7bc: { next=0x4d7be;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=700;break;}
case 0x4d7be: { next=0x4d7c2;
if(memcmp(g_rom+pc,"\x66\x00\xff\xce",4))return 0;
next=((g_cpu.SR&4)==0)?0x4d78eu:next;
slot=701;break;}
case 0x4d7c2: { next=0x4d7c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7c8u);
next=target;
slot=702;break;}
case 0x4d7c8: { next=0x4d7cc;
if(memcmp(g_rom+pc,"\x61\x00\x14\xe0",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7ccu);
next=target;
slot=703;break;}
case 0x4d7cc: { next=0x4d7d0;
if(memcmp(g_rom+pc,"\x60\x00\x15\x30",4))return 0;
next=(1)?0x4ecfeu:next;
slot=704;break;}
case 0x4d7d0: { next=0x4d7d6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xd8\x14",6))return 0;
uint32_t value=0x4d814u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=705;break;}
case 0x4d7d6: { next=0x4d7dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x28",6))return 0;
uint32_t target=0x29128u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7dcu);
next=target;
slot=706;break;}
case 0x4d7dc: { next=0x4d7de;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=707;break;}
case 0x4d7de: { next=0x4d7e2;
if(memcmp(g_rom+pc,"\x61\x00\x13\xe4",4))return 0;
uint32_t target=0x4ebc4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7e2u);
next=target;
slot=708;break;}
case 0x4d7e2: { next=0x4d7e8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0a\x00\x10",6))return 0;
uint32_t value=0xa0010u & 0xffffffffu;
g_cpu.A[3]=value;
slot=709;break;}
case 0x4d7e8: { next=0x4d7ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7eeu);
next=target;
slot=710;break;}
case 0x4d7ee: { next=0x4d7f0;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=711;break;}
case 0x4d7f0: { next=0x4d7f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7f6u);
next=target;
slot=712;break;}
case 0x4d7f6: { next=0x4d7fa;
if(memcmp(g_rom+pc,"\x61\x00\x06\xb0",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4d7fau);
next=target;
slot=713;break;}
case 0x4d7fa: { next=0x4d7fe;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x09",4))return 0;
uint32_t value=0x9u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=714;break;}
case 0x4d7fe: { next=0x4d802;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4d80eu;
slot=715;break;}
case 0x4d802: { next=0x4d804;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=716;break;}
case 0x4d804: { next=0x4d808;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=717;break;}
case 0x4d808: { next=0x4d80e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\x52",6))return 0;
next=0x4eb52u;
slot=718;break;}
case 0x4d80e: { next=0x4d814;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x88\x9e",6))return 0;
next=0x2889eu;
slot=719;break;}
case 0x4dec8: { next=0x4decc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ded8u;
slot=720;break;}
case 0x4decc: { next=0x4dece;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=721;break;}
case 0x4dece: { next=0x4ded2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=722;break;}
case 0x4ded2: { next=0x4ded8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=723;break;}
case 0x4ded8: { next=0x4dedc;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=724;break;}
case 0x4dedc: { next=0x4dee2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dee2u);
next=target;
slot=725;break;}
case 0x4dee2: { next=0x4dee4;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=726;break;}
case 0x4dee4: { next=0x4dee8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4def4u;
slot=727;break;}
case 0x4dee8: { next=0x4deea;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=728;break;}
case 0x4deea: { next=0x4deee;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=729;break;}
case 0x4deee: { next=0x4def4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=730;break;}
case 0x4def4: { next=0x4def8;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=731;break;}
case 0x4def8: { next=0x4defc;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x04",4))return 0;
uint32_t value=0x4u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=732;break;}
case 0x4defc: { next=0x4df02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df02u);
next=target;
slot=733;break;}
case 0x4df02: { next=0x4df04;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=734;break;}
case 0x4df04: { next=0x4df0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df0au);
next=target;
slot=735;break;}
case 0x4df0a: { next=0x4df12;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=736;break;}
case 0x4df12: { next=0x4df18;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x39\x00\x48",6))return 0;
uint32_t value=0x39u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=737;break;}
case 0x4df18: { next=0x4df1a;
if(memcmp(g_rom+pc,"\x2e\x17",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=738;break;}
case 0x4df1a: { next=0x4df20;
if(memcmp(g_rom+pc,"\x31\x76\x78\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=739;break;}
case 0x4df20: { next=0x4df24;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=740;break;}
case 0x4df24: { next=0x4df28;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x09",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<9))?0:4);
g_cpu.D[0]|=(1u<<9);
slot=741;break;}
case 0x4df28: { next=0x4df2c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=742;break;}
case 0x4df2c: { next=0x4df32;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df32u);
next=target;
slot=743;break;}
case 0x4df32: { next=0x4df34;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=744;break;}
case 0x4df34: { next=0x4df36;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=745;break;}
case 0x4df36: { next=0x4df3a;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=746;break;}
case 0x4df3a: { next=0x4df40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df40u);
next=target;
slot=747;break;}
case 0x4df40: { next=0x4df42;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=748;break;}
case 0x4df42: { next=0x4df44;
if(memcmp(g_rom+pc,"\x72\xe0",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe0;
render_nz(g_cpu.D[1],4);
slot=749;break;}
case 0x4df44: { next=0x4df46;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=750;break;}
case 0x4df46: { next=0x4df4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df4cu);
next=target;
slot=751;break;}
case 0x4df4c: { next=0x4df4e;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=752;break;}
case 0x4df4e: { next=0x4df52;
if(memcmp(g_rom+pc,"\x61\x00\x0d\xba",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df52u);
next=target;
slot=753;break;}
case 0x4df52: { next=0x4df54;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=754;break;}
case 0x4df54: { next=0x4df5e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xdf\x98\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4df98u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=755;break;}
case 0x4df5e: { next=0x4df64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df64u);
next=target;
slot=756;break;}
case 0x4df64: { next=0x4df6a;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x28\x08\x28",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (40)),(uint32_t)(value));
render_nz(value,4);
slot=757;break;}
case 0x4df6a: { next=0x4df70;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x2e\x08\x2e",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (46)),(uint32_t)(value));
render_nz(value,4);
slot=758;break;}
case 0x4df70: { next=0x4df72;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=759;break;}
case 0x4df72: { next=0x4df78;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df78u);
next=target;
slot=760;break;}
case 0x4df78: { next=0x4df7e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x89\xe6",6))return 0;
uint32_t value=0x289e6u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=761;break;}
case 0x4df7e: { next=0x4df84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df84u);
next=target;
slot=762;break;}
case 0x4df84: { next=0x4df8a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x90",6))return 0;
uint32_t value=0x90u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=763;break;}
case 0x4df8a: { next=0x4df90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df90u);
next=target;
slot=764;break;}
case 0x4df90: { next=0x4df94;
if(memcmp(g_rom+pc,"\x61\x00\x0d\x18",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4df94u);
next=target;
slot=765;break;}
case 0x4df94: { next=0x4df98;
if(memcmp(g_rom+pc,"\x60\x00\x0d\x68",4))return 0;
next=(1)?0x4ecfeu:next;
slot=766;break;}
case 0x4df98: { next=0x4df9a;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=767;break;}
case 0x4df9a: { next=0x4dfa0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dfa0u);
next=target;
slot=768;break;}
case 0x4dfa0: { next=0x4dfa2;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=769;break;}
case 0x4dfa2: { next=0x4dfa4;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=770;break;}
case 0x4dfa4: { next=0x4dfa8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4dfb4u;
slot=771;break;}
case 0x4dfa8: { next=0x4dfaa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=772;break;}
case 0x4dfaa: { next=0x4dfae;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=773;break;}
case 0x4dfae: { next=0x4dfb4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=774;break;}
case 0x4dfb4: { next=0x4dfba;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=775;break;}
case 0x4dfba: { next=0x4dfc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dfc0u);
next=target;
slot=776;break;}
case 0x4dfc0: { next=0x4dfc2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=777;break;}
case 0x4dfc2: { next=0x4dfc8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dfc8u);
next=target;
slot=778;break;}
case 0x4dfc8: { next=0x4dfca;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=779;break;}
case 0x4dfca: { next=0x4dfd0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dfd0u);
next=target;
slot=780;break;}
case 0x4dfd0: { next=0x4dfd6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dfd6u);
next=target;
slot=781;break;}
case 0x4dfd6: { next=0x4dfda;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=782;break;}
case 0x4dfda: { next=0x4dfde;
if(memcmp(g_rom+pc,"\x32\x36\x08\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=783;break;}
case 0x4dfde: { next=0x4dfe2;
if(memcmp(g_rom+pc,"\x34\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=784;break;}
case 0x4dfe2: { next=0x4dfe4;
if(memcmp(g_rom+pc,"\x94\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=785;break;}
case 0x4dfe4: { next=0x4dfe6;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x4dfe8u:next;
slot=786;break;}
case 0x4dfe6: { next=0x4dfe8;
if(memcmp(g_rom+pc,"\x44\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=787;break;}
case 0x4dfe8: { next=0x4dfec;
if(memcmp(g_rom+pc,"\x0c\x42\x00\x71",4))return 0;
uint32_t b=0x71u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=788;break;}
case 0x4dfec: { next=0x4dff0;
if(memcmp(g_rom+pc,"\x62\x00\xff\xda",4))return 0;
next=((g_cpu.SR&5)==0)?0x4dfc8u:next;
slot=789;break;}
case 0x4dff0: { next=0x4dff6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4dff6u);
next=target;
slot=790;break;}
case 0x4dff6: { next=0x4dffa;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=791;break;}
case 0x4dffa: { next=0x4dffc;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=792;break;}
case 0x4dffc: { next=0x4e000;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=793;break;}
case 0x4e000: { next=0x4e006;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e006u);
next=target;
slot=794;break;}
case 0x4e006: { next=0x4e00a;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=795;break;}
case 0x4e00a: { next=0x4e00c;
if(memcmp(g_rom+pc,"\x70\xb0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb0;
render_nz(g_cpu.D[0],4);
slot=796;break;}
case 0x4e00c: { next=0x4e00e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=797;break;}
case 0x4e00e: { next=0x4e014;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e014u);
next=target;
slot=798;break;}
case 0x4e014: { next=0x4e01e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe0\x78\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e078u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=799;break;}
case 0x4e01e: { next=0x4e024;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e024u);
next=target;
slot=800;break;}
case 0x4e024: { next=0x4e02a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x0d",6))return 0;
uint32_t value=0x3000du & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=801;break;}
case 0x4e02a: { next=0x4e02e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e03au;
slot=802;break;}
case 0x4e02e: { next=0x4e030;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=803;break;}
case 0x4e030: { next=0x4e034;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=804;break;}
case 0x4e034: { next=0x4e03a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=805;break;}
case 0x4e03a: { next=0x4e044;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe0\xc4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e0c4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=806;break;}
case 0x4e044: { next=0x4e04a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e04au);
next=target;
slot=807;break;}
case 0x4e04a: { next=0x4e04c;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=808;break;}
case 0x4e04c: { next=0x4e052;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e052u);
next=target;
slot=809;break;}
case 0x4e052: { next=0x4e058;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e058u);
next=target;
slot=810;break;}
case 0x4e058: { next=0x4e05a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=811;break;}
case 0x4e05a: { next=0x4e05e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e06au;
slot=812;break;}
case 0x4e05e: { next=0x4e060;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=813;break;}
case 0x4e060: { next=0x4e064;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=814;break;}
case 0x4e064: { next=0x4e06a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=815;break;}
case 0x4e06a: { next=0x4e06c;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=816;break;}
case 0x4e06c: { next=0x4e072;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e072u);
next=target;
slot=817;break;}
case 0x4e072: { next=0x4e078;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=818;break;}
case 0x4e078: { next=0x4e07e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e07eu);
next=target;
slot=819;break;}
case 0x4e07e: { next=0x4e084;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e084u);
next=target;
slot=820;break;}
case 0x4e084: { next=0x4e088;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=821;break;}
case 0x4e088: { next=0x4e08e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e08eu);
next=target;
slot=822;break;}
case 0x4e08e: { next=0x4e090;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=823;break;}
case 0x4e090: { next=0x4e094;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e0a0u;
slot=824;break;}
case 0x4e094: { next=0x4e096;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=825;break;}
case 0x4e096: { next=0x4e09a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=826;break;}
case 0x4e09a: { next=0x4e0a0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=827;break;}
case 0x4e0a6: { next=0x4e0a8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=828;break;}
case 0x4e0a8: { next=0x4e0ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e0aeu);
next=target;
slot=829;break;}
case 0x4e0ae: { next=0x4e0b0;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=830;break;}
case 0x4e0b0: { next=0x4e0b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e0b6u);
next=target;
slot=831;break;}
case 0x4e0b6: { next=0x4e0b8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=832;break;}
case 0x4e0b8: { next=0x4e0be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x73\x66",6))return 0;
uint32_t target=0x27366u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e0beu);
next=target;
slot=833;break;}
case 0x4e0be: { next=0x4e0c4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=834;break;}
case 0x4e0c4: { next=0x4e0ca;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=835;break;}
case 0x4e0ca: { next=0x4e0d4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe0\xa6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e0a6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=836;break;}
case 0x4e0d4: { next=0x4e0da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e0dau);
next=target;
slot=837;break;}
case 0x4e0da: { next=0x4e0e0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0c\x00\x0c",6))return 0;
uint32_t value=0xc000cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=838;break;}
case 0x4e0e0: { next=0x4e0e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e0e6u);
next=target;
slot=839;break;}
case 0x4e0e6: { next=0x4e0e8;
if(memcmp(g_rom+pc,"\x70\x23",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x23;
render_nz(g_cpu.D[0],4);
slot=840;break;}
case 0x4e0e8: { next=0x4e0ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e0eeu);
next=target;
slot=841;break;}
case 0x4e0ee: { next=0x4e0f4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\x00\x04",6))return 0;
uint32_t value=0x40004u & 0xffffffffu;
g_cpu.A[1]=value;
slot=842;break;}
case 0x4e0f4: { next=0x4e0f8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e104u;
slot=843;break;}
case 0x4e0f8: { next=0x4e0fa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=844;break;}
case 0x4e0fa: { next=0x4e0fe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=845;break;}
case 0x4e0fe: { next=0x4e104;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=846;break;}
case 0x4e104: { next=0x4e106;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=847;break;}
case 0x4e106: { next=0x4e10a;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=848;break;}
case 0x4e10a: { next=0x4e110;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e110u);
next=target;
slot=849;break;}
case 0x4e110: { next=0x4e116;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x51\x00\x18",6))return 0;
uint32_t value=0x51u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=850;break;}
case 0x4e116: { next=0x4e11a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=851;break;}
case 0x4e11a: { next=0x4e120;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\x38",6))return 0;
uint32_t target=0x29938u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e120u);
next=target;
slot=852;break;}
case 0x4e120: { next=0x4e126;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e126u);
next=target;
slot=853;break;}
case 0x4e126: { next=0x4e128;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=854;break;}
case 0x4e128: { next=0x4e12e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e12eu);
next=target;
slot=855;break;}
case 0x4e12e: { next=0x4e134;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=856;break;}
case 0x4eb52: { next=0x4eb54;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=857;break;}
case 0x4eb54: { next=0x4eb58;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=858;break;}
case 0x4eb58: { next=0x4eb5e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb5eu);
next=target;
slot=859;break;}
case 0x4eb5e: { next=0x4eb62;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x42",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (66)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=860;break;}
case 0x4eb62: { next=0x4eb66;
if(memcmp(g_rom+pc,"\x00\x40\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=861;break;}
case 0x4eb66: { next=0x4eb6a;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x42",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (66)),(uint16_t)(value));
render_nz(value,2);
slot=862;break;}
case 0x4eb6a: { next=0x4eb70;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\xeb\xb0",6))return 0;
uint32_t value=0x4ebb0u & 0xffffffffu;
g_cpu.A[1]=value;
slot=863;break;}
case 0x4eb70: { next=0x4eb72;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=864;break;}
case 0x4eb72: { next=0x4eb74;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=865;break;}
case 0x4eb74: { next=0x4eb7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb7au);
next=target;
slot=866;break;}
case 0x4eb7a: { next=0x4eb7c;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=867;break;}
case 0x4eb7c: { next=0x4eb82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb82u);
next=target;
slot=868;break;}
case 0x4eb82: { next=0x4eb84;
if(memcmp(g_rom+pc,"\x61\x5a",2))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4eb84u);
next=target;
slot=869;break;}
case 0x4eb84: { next=0x4eb86;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=870;break;}
case 0x4eb86: { next=0x4eb88;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=871;break;}
case 0x4eb88: { next=0x4eb8c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4eb98u;
slot=872;break;}
case 0x4eb8c: { next=0x4eb8e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=873;break;}
case 0x4eb8e: { next=0x4eb92;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=874;break;}
case 0x4eb92: { next=0x4eb98;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=875;break;}
case 0x4eb98: { next=0x4eb9a;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=876;break;}
case 0x4eb9a: { next=0x4eb9c;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=877;break;}
case 0x4eb9c: { next=0x4eba0;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&4)==0)?0x4eb84u:next;
slot=878;break;}
case 0x4eba0: { next=0x4eba2;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=879;break;}
case 0x4eba2: { next=0x4eba4;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=880;break;}
case 0x4eba4: { next=0x4ebaa;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=881;break;}
case 0x4ebaa: { next=0x4ebac;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=882;break;}
case 0x4ebac: { next=0x4ebb0;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=883;break;}
case 0x4ebc4: { next=0x4ebc8;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=884;break;}
case 0x4ebc8: { next=0x4ebce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ebceu);
next=target;
slot=885;break;}
case 0x4ebce: { next=0x4ebd4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ebd4u);
next=target;
slot=886;break;}
case 0x4ebd4: { next=0x4ebd8;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=887;break;}
case 0x4ebd8: { next=0x4ebde;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc3\x5e",6))return 0;
next=0x1c35eu;
slot=888;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions91_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions91_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions91_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
