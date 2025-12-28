/* alloc.c */
#include "alloc.h"
extern heap *memspace;

public bool destroy(void *addr)
{
    header *p;
    int16_t n;
    void *mem;
    word w;

    printf("addr: 0x%lx\n", (int64_t)addr);
    mem = addr - 4;
    p = $h mem;
    w = (p->w == ZeroWords)? 0: p->w;
    printf("destroy addr: 0x%lx\n", (int64_t)p);

    if ((!w) || (!(p->alloced)))
    {
        reterr(Err2xFree);
    }

    n = p->w * 4;
    zero($1 addr, n);
    p->alloced = false;

    return true;
}
private header *findblock_(header *hdr, word allocation, word n)
{
    bool ok;
    void *mem;
    header *hdr_;
    word n_, w;
    if ((n + allocation) > (Maxwords - 2))
    {
        reterr(ErrNoMem);
    }
    w = (hdr->w == ZeroWords)? 0:hdr->w;
    ok = (!(hdr->w)) ? true : (!(hdr->alloced) && (w >= allocation)) ? true
                                                                          : false;
    if (ok)
        return hdr;
    else
    {
        mem = (void *)hdr + (w * 4) + 4;
        hdr_ = $h mem;
        n_ = n + w;

        return findblock_(hdr_, allocation, n_);
    }

    reterr(ErrUnknown);
}

private void *mkalloc(word words, header *hdr)
{
    void *ret, *bytesin, *mem;
    word wordsin, diff;
    header *hdr_;
    bytesin = ($v(($v hdr)-memspace));
    wordsin = ((word_ptr)bytesin) / 4 + 1;
    if (words > (Maxwords - wordsin))
    {
        reterr(ErrNoMem);
    }
    if (hdr->w > words)
    {
        diff = hdr->w - words;

        mem = $v hdr + (words * 4) + 4;
        hdr_ = (header *)mem;
        diff--;
        hdr_->w = (!diff)? ZeroWords: diff;
        hdr_->alloced = false;
    }

    hdr->w = words;
    hdr->alloced = true;
    ret = ($v hdr) + 4;

    return ret;
}

public void *alloc(int32 bytes)
{
    word words;
    header *hdr;
    void *mem;

    words = (!(bytes % 4)) ? (bytes / 4) : ((bytes / 4) + 1);
    hdr = findblock(words);
    if (!hdr)
    {
        return $v 0;
    }

    if (words > Maxwords)
    {
        reterr(ErrNoMem);
    }
    mem = mkalloc(words, hdr);
    if (!mem)
        return $v 0;
    return mem;

    return $v 0;
}

private void show_(header *hdr)
{
    header *p;
    void *mem;
    int32 n;
    word w;

    for (n = 1, p = hdr, w = (p->w == ZeroWords)? 0: p->w;
        (p->w) != 0; mem = $v p + ((w + 1) * 4), p = mem, w = (p->w == ZeroWords)? 0: p->w, n++)
    {
        printf("Alloc %d = %d %s words\n", n, w, (p->alloced) ? "alloced" : "free");
    }
    return;
}

int main(int argc, char *argv[])
{
    int8_t *p;
    int8_t *p2;
    int8_t *p3;
    int8_t *p4;
    bool ret;
    printf("memspace: 0x%lx\n", (int64_t)memspace);
    p = alloc(20);

    p2 = alloc(11);
    p3 = alloc(34);
    show(); // ← ADD THIS - check BEFORE destroy
    printf("--- Before destroy ---\n\n");

    ret = destroy(p2);
    ret = destroy(p);
    printf("ret = %s\n", (ret) ? "true" : "false");

    show(); // ← ADD THIS - check AFTER destroy
    printf("--- After destroy ---\n\n");
    
    p4 = alloc(16);
    show(); // ← This is where you see it allocated again

    int8_t *p5 = alloc(8);

    int8_t *p6 = alloc(2000);
    int8_t *p7 = alloc(8);
    destroy(p6);
    show(); // ← This is where you see it allocated again
    int *p9 = alloc(1996);
    show(); // ← This is where you see it allocated again

    printf("--- After alloc(8) ---\n\n");
    return 0;
}