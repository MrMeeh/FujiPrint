#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

/* Mock only: no hardware I/O, no Canon wire-format assumptions. */
#define CHUNK_MAX 65536u
struct transfer { const uint8_t *image; size_t size, next; };
static int chunk(struct transfer *t, size_t offset, size_t length,
                 uint8_t *out, size_t capacity) {
    if (!t || !t->image || !out || t->next > t->size ||
        offset != t->next || offset > t->size || !length ||
        length > CHUNK_MAX || length > capacity || length > t->size-offset)
        return -1;
    memcpy(out,t->image+offset,length);
    t->next += length;
    return 0;
}
int main(void) {
    uint8_t src[13] = {0xff,0xd8,1,2,3,4,5,6,7,8,9,0xff,0xd9};
    uint8_t out[13] = {0};
    struct transfer t = {src,sizeof src,0};
    assert(chunk(&t,0,5,out,sizeof out)==0);
    assert(chunk(&t,5,0,out+5,8)==-1);
    assert(chunk(&t,4,1,out+5,8)==-1);
    assert(chunk(&t,SIZE_MAX,1,out+5,8)==-1);
    assert(chunk(&t,5,SIZE_MAX,out+5,8)==-1);
    assert(chunk(&t,5,9,out+5,8)==-1);
    assert(chunk(&t,5,8,out+5,7)==-1);
    assert(t.next==5);
    assert(chunk(&t,5,8,out+5,8)==0);
    assert(t.next==sizeof src && memcmp(src,out,sizeof src)==0);
    assert(chunk(&t,13,1,out,sizeof out)==-1);
    puts("PASS: mock transfer, reassembly, invalid offset, length, capacity and completion checks");
    return 0;
}
