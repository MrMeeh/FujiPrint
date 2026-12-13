/* Offline CPNP write-ack state model. Protocol reference: loveletter-qx20
 * (MIT), see UPSTREAM-NOTICE.txt. No sockets or hardware commands. */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#define MAX_WRITE 33792u
struct writer { size_t total, offset, pending; unsigned failed; };
static size_t offer(struct writer *w) {
    if (!w || w->failed || w->pending || w->offset >= w->total) return 0;
    size_t left = w->total - w->offset;
    return w->pending = left > MAX_WRITE ? MAX_WRITE : left;
}
static int ack(struct writer *w, const uint8_t *body, size_t n) {
    if (!w || w->failed) return 0;
    if (!body || n < 4 || !w->pending) { w->failed=1; return 0; }
    uint32_t accepted = ((uint32_t)body[0]<<24)|((uint32_t)body[1]<<16)|((uint32_t)body[2]<<8)|body[3];
    if (!accepted || accepted > w->pending || w->offset > w->total || accepted > w->total-w->offset) { w->failed=1; return 0; }
    w->offset += accepted; w->pending=0; return 1;
}
static int done(const struct writer *w) { return w && !w->failed && !w->pending && w->offset==w->total; }
int main(void) {
    const uint8_t half[]={0,0,0x40,0}, full[]={0,0,0x84,0}, tail[]={0,0,0x05,0x70}, zero[]={0,0,0,0}, huge[]={255,255,255,255};
    struct writer w={51568,0,0,0};
    assert(offer(&w)==MAX_WRITE); assert(!offer(&w));
    assert(ack(&w,half,4) && w.offset==16384);
    assert(offer(&w)==MAX_WRITE); assert(ack(&w,full,4));
    assert(offer(&w)==1392); assert(ack(&w,tail,4)); assert(done(&w)); assert(!offer(&w));
    w=(struct writer){1,0,0,0}; assert(offer(&w)==1); assert(!ack(&w,zero,4)&&w.failed&&!done(&w));
    w=(struct writer){1,0,0,0}; offer(&w); assert(!ack(&w,huge,4)&&w.offset==0);
    w=(struct writer){1,0,0,0}; offer(&w); assert(!ack(&w,half,3)&&w.failed);
    w=(struct writer){1,0,0,0}; assert(!ack(&w,half,4)&&w.failed);
    w=(struct writer){1,0,0,0}; offer(&w); assert(!ack(&w,NULL,4)&&w.failed);
    puts("PASS: 15 offline write-state assertions"); return 0;
}
