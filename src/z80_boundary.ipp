/* Native Z80 instruction boundary. Reference decoder adapters are explicit fallbacks. */
static Umk3Z80BoundaryStats boundary_stats;
Umk3Z80BoundaryStats umk3_z80_boundary_stats(void){return boundary_stats;}
static void boundary_refresh(z80*z){z->r=(z->r&0x80)|((z->r+1)&0x7f);}
static void boundary_call(z80*z,uint16_t target){zpush(z,z->pc);z->pc=target;z->mem_ptr=target;}
void umk3_z80_native_interrupt_tail(z80*z){
 boundary_stats.tail_checks++;
 if(z->iff_delay){boundary_stats.ei_delays++;if(--z->iff_delay==0)z->iff1=z->iff2=1;return;}
 if(z->nmi_pending){boundary_stats.nmi++;z->nmi_pending=0;z->halted=0;z->iff1=0;boundary_refresh(z);z->cyc+=11;boundary_call(z,0x66);return;}
 if(!z->int_pending||!z->iff1)return;
 /* Do not mutate anything before delegating an unsupported injected opcode. */
 if(z->interrupt_mode==0&&z->int_data!=0&&(z->int_data&0xc7)!=0xc7){boundary_stats.tail_fallbacks++;z80_reference_interrupt_tail(z);return;}
 z->int_pending=0;z->halted=0;z->iff1=z->iff2=0;boundary_refresh(z);
 switch(z->interrupt_mode){
 case 0:
  z->cyc+=11;boundary_refresh(z);
  if(z->int_data==0){boundary_stats.im0_nop++;z->cyc+=4;}
  else{boundary_stats.im0_rst++;z->cyc+=11;boundary_call(z,z->int_data&0x38);}
  return;
 case 1:boundary_stats.im1++;z->cyc+=13;boundary_call(z,0x38);return;
 case 2:{boundary_stats.im2++;z->cyc+=19;uint16_t target=zrw(z,((uint16_t)z->i<<8)|z->int_data);boundary_call(z,target);return;}
 default:boundary_stats.invalid_modes++;fprintf(stderr,"unsupported interrupt mode %d\n",z->interrupt_mode);return;
 }
}
int umk3_z80_step_native(z80*z,const uint8_t*code){
 boundary_stats.steps++;int handled=0;
 if(z->halted){boundary_stats.halt_services++;z->cyc+=4;boundary_refresh(z);}
 else if(umk3_z80_native_body(z,(void*)code)){handled=1;boundary_stats.native_bodies++;}
 else{boundary_stats.body_fallbacks++;z80_reference_instruction_body(z);}
 umk3_z80_native_interrupt_tail(z);return handled;
}
