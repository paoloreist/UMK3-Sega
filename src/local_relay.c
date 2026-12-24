/* Stock USA 2vs2: 13180 increments A028/A029; 1318E reads roster[slot].
 * Pure routing from restored guest RAM: no host latch to desynchronise states.
 * No ROM mutation, character-ID inference, timer, or remote input transport. */
#include <stdint.h>
int umk3_relay_owner(const uint8_t *ram,int enabled,int side)
{
    if(side<0 || side>1)return -1;
    if(!enabled || !ram)return side;
    if(ram[0x14c]!=0 || ram[0x14d]!=0x12 || ram[0x2e2]!=1 ||
       ram[0x2ec]!=0 || ram[0x2ed]!=1 || ram[0x2ee]!=0 || ram[0x2ef]!=1)return side;
    return ram[0xa028+side]==1?side+2:side;
}
void umk3_relay_route(const uint8_t *ram,int enabled,uint16_t *pads,uint8_t *types)
{
    const uint16_t raw[4]={pads[0],pads[1],pads[2],pads[3]};
    const uint8_t protocols[4]={types[0],types[1],types[2],types[3]};
    for(int side=0;side<2;side++) {
        int owner=umk3_relay_owner(ram,enabled,side);
        pads[side]=raw[owner];
        types[side]=protocols[owner];
    }
}
