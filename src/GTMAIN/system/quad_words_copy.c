typedef struct S16 { int a, b, c, d; } S16;

static S16 *copy_quad_words(S16 *dst, S16 *src)
{
    int w0 = src->a;
    int w1 = src->b;
    dst->a = w0;
    w0 = src->c;
    dst->b = w1;
    w1 = src->d;
    dst->c = w0;
    dst->d = w1;
    return dst;
}
