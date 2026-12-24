#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
typedef uint8_t rnet_u8;
typedef uint64_t rnet_u64;
typedef struct { struct {unsigned session_id,slot_count;} cfg; unsigned wire_slot; int transport; } RNetSession;
static rnet_u64 now=100;
static rnet_u64 session_now(RNetSession *unused){return now;}
static unsigned count,size;static unsigned char last[120];
static int rnet_transport_send(int *unused,const unsigned char *data,int n){
 assert(n<=110);memcpy(last,data,n);size=n;count++;return 0;
}
#include "wire.inc"
int main(void){
 RNetSession a={{11294,2},0,0},b={{11294,2},1,0};
 unsigned char copy[120];char text[97];unsigned n;
 assert(!chat_submit("")&&chat_submit("hola")==1);
 chat_pump(&a);assert(count==1&&!chat_status(1));
 now+=319;chat_pump(&a);assert(count==1);
 now++;chat_pump(&a);assert(count==2);
 memcpy(copy,last,size);n=size;
 assert(chat_received(&a,last,size)&&!chat_read(text));
 copy[6]^=1;assert(chat_received(&b,copy,n)&&!chat_read(text));copy[6]^=1;
 copy[14]=10;assert(chat_received(&b,copy,n)&&!chat_read(text));copy[14]='h';
 chat_received(&b,copy,n);assert(chat_read(text)&&!strcmp(text,"hola")&&count==3);
 now+=325;chat_pump(&a);assert(count==4);chat_received(&b,copy,n);assert(count==5&&!chat_read(text));
 chat_received(&a,last,size);assert(chat_status(1)==1);
 for(int i=0;i<7;i++)assert(chat_submit("latencia")==2+i);
 assert(!chat_submit("lleno"));
 for(int i=0;i<13;i++){now+=800;chat_pump(&a);}
 assert(chat_status(2)==-1);
 now+=800;chat_pump(&a);
 memcpy(copy,last,size);n=size;
 chat_received(&b,copy,n);assert(chat_read(text)&&!strcmp(text,"latencia"));chat_received(&a,last,size);
 assert(chat_status(3)==1&&chat_status(2)==-1);
 printf("PASS retry, lost ACK, duplicates, wrong session, echo, control characters, backpressure, timeout and recovery\n");
}