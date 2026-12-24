/* Only the pump touches transport state. Main <-> pump use bounded SPSC rings.
   No game ticks, RNG, snapshots, lockstep messages or input sequence numbers. */
#include <stdatomic.h>
#define CHAT_N 8
typedef struct { unsigned id; char text[97]; } ChatMsg;
typedef struct { atomic_uint head,tail; ChatMsg items[CHAT_N]; } ChatQueue;
static ChatQueue to_peer,from_peer;
static atomic_uint delivered, failed[16];
static unsigned out_id,in_id,tries;
static rnet_u64 retry,ack_after,next_line;
static int chat_push(ChatQueue *q,unsigned id,const char *text,int len){
 unsigned h=atomic_load(&q->head),next=(h+1)%CHAT_N;
 if(next==atomic_load(&q->tail))return 0;
 ChatMsg *m=q->items+h;
 m->id=id;memcpy(m->text,text,len);m->text[len]=0;
 atomic_store(&q->head,next);return 1;
}
static ChatMsg *chat_peek(ChatQueue *q){
 unsigned t=atomic_load(&q->tail);
 return t==atomic_load(&q->head)?NULL:&q->items[t];
}
static void chat_pop(ChatQueue *q){atomic_store(&q->tail,(atomic_load(&q->tail)+1)%CHAT_N);}
int chat_submit(const char *text){
 int n=(int)strlen(text);
 if(n<1||n>96||!chat_push(&to_peer,out_id+1,text,n))return 0;
 return ++out_id;
}
int chat_read(char *text){
 ChatMsg *m=chat_peek(&from_peer);if(!m)return 0;
 memcpy(text,m->text,97);chat_pop(&from_peer);return 1;
}
int chat_status(unsigned id){
 if(atomic_load(&failed[id%16])==id)return -1;
 return atomic_load(&delivered)>=id?1:0;
}
static void chat_emit(RNetSession *s,unsigned id,const char *msg){
 rnet_u8 p[110]={'U','C','H',1,0,0};int len=msg?(int)strlen(msg):0;
 p[4]=(rnet_u8)s->wire_slot;p[5]=msg?1:2;
 memcpy(p+6,&s->cfg.session_id,4);memcpy(p+10,&id,4);
 if(len)memcpy(p+14,msg,len);
 (void)rnet_transport_send(&s->transport,p,14+len);
}
static void chat_pump(RNetSession *s){
 ChatMsg *m=chat_peek(&to_peer);if(!m||s->cfg.slot_count!=2)return;
 rnet_u64 now=session_now(s);if(now<retry)return;
 if(tries>=12){atomic_store(&failed[m->id%16],m->id);chat_pop(&to_peer);tries=0;return;}
 chat_emit(s,m->id,m->text);tries++;retry=now+(tries<=3?320:650);
}
static int chat_received(RNetSession *s,const rnet_u8 *p,int n){
 if(n<4||memcmp(p,"UCH\1",4))return 0;
 if(s->cfg.slot_count!=2||n<14||n>110||p[4]!=(s->wire_slot^1)||memcmp(p+6,&s->cfg.session_id,4))return 1;
 unsigned id;memcpy(&id,p+10,4);if(!id)return 1;
 rnet_u64 now=session_now(s);
 if(p[5]==2&&n==14){
   ChatMsg *m=chat_peek(&to_peer);
   if(m&&tries&&id==m->id){atomic_store(&delivered,id);chat_pop(&to_peer);tries=0;retry=now+100;}
 }else if(p[5]==1&&n>14&&now>=ack_after){
   if(id<in_id||id-in_id>32)return 1;
   if(id!=in_id){
     if(now<next_line)return 1;
     int count=0,visible=0;
     for(int i=14;i<n;i++){
       unsigned c=p[i];
       if(c==194||c==195){
         if(++i>=n||p[i]<128||p[i]>191||(c==194&&p[i]<161))return 1;
       }else if(c<32||c>126)return 1;
       if(++count>48)return 1;
       if(c!=32)visible=1;
     }
     if(!visible||!chat_push(&from_peer,id,(const char*)p+14,n-14))return 1;
     in_id=id;next_line=now+250;
   }
   ack_after=now+90;chat_emit(s,id,NULL);
 }
 return 1;
}