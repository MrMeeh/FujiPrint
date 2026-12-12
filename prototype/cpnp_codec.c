/* Experimental CPNP header codec, based on loveletter-qx20 (MIT).
 * See UPSTREAM-NOTICE.txt. No networking or hardware I/O. */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
static void put16(uint8_t *p, uint16_t v) { p[0]=v>>8; p[1]=v; }
static uint16_t get16(const uint8_t *p) { return (uint16_t)((p[0]<<8)|p[1]); }
static uint32_t get32(const uint8_t *p) { return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3]; }
static size_t request(uint8_t *p, size_t cap, uint8_t cmd, uint16_t id) {
    size_t n=cmd==0x30?20:16;
    if (!p || cap<n || !id || (cmd!=0x30 && cmd!=0x20)) return 0;
    memset(p,0,n); memcpy(p,"CPNP",4); p[4]=1; p[5]=cmd;
    put16(p+8,id); p[15]=(uint8_t)(n-16); return n;
}
static int response(const uint8_t *p,size_t n,uint8_t cmd,uint16_t id) {
    if (!p || n<16 || memcmp(p,"CPNP",4) || p[4]!=0x81 || p[5]!=cmd || get16(p+6) || get16(p+8)!=id) return 0;
    return get32(p+12)==n-16;
}
int main(void) {
    uint8_t p[20];
    const uint8_t discovery[]={0x43,0x50,0x4e,0x50,1,0x30,0,0,0,1,0,0,0,0,0,4,0,0,0,0};
    assert(request(p,sizeof p,0x30,1)==20 && !memcmp(p,discovery,20));
    assert(request(p,sizeof p,0x20,2)==16 && p[15]==0 && p[9]==2);
    assert(!request(p,15,0x20,2)); assert(!request(p,20,0x10,2)); assert(!request(p,20,0x20,0));
    p[4]=0x81; assert(response(p,16,0x20,2));
    assert(!response(p,15,0x20,2)); assert(!response(p,17,0x20,2));
    assert(!response(p,16,0x20,3)); assert(!response(p,16,0x30,2));
    p[6]=1; assert(!response(p,16,0x20,2));
    puts("PASS: 11 offline CPNP codec checks"); return 0;
}
