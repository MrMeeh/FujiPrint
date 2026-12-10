/* Host-only transfer validation prototype. No network or hardware I/O. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

/* Sequential-only policy for this mock, not a verified QX20 requirement. */
static int chunk(const uint8_t *image, size_t total, size_t *next,
                 size_t offset, size_t length, uint8_t *out, size_t capacity) {
    if (!image || !next || !out || !length || offset != *next ||
        offset > total || length > total - offset || length > capacity)
        return -1;
    memcpy(out, image + offset, length);
    *next = offset + length;
    return 0;
}
int main(void) {
    const uint8_t image[] = {1,2,3,4,5,6};
    uint8_t out[4] = {0}; size_t next = 0;
    assert(chunk(image,6,&next,0,4,out,4)==0 && next==4 && out[3]==4);
    assert(chunk(image,6,&next,0,1,out,4)==-1 && next==4);
    assert(chunk(image,6,&next,4,SIZE_MAX,out,4)==-1 && next==4);
    assert(chunk(image,6,&next,4,0,out,4)==-1 && next==4);
    assert(chunk(image,6,&next,5,1,out,4)==-1 && next==4);
    assert(chunk(image,6,&next,4,2,out,1)==-1 && next==4);
    assert(chunk(image,6,&next,4,2,out,4)==0 && next==6 && out[1]==6);
    assert(chunk(image,6,&next,6,1,out,4)==-1 && next==6);
    puts("PASS: 8 mock transfer checks; no hardware contacted.");
    return 0;
}
