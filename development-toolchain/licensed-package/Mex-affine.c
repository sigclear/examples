// Apply y = a*x + b to one numeric field, optionally rounded
/*
Copies every input column and writes a*field+b, optionally rounded, into the field named by to= (default: the input field itself).
A new to= field is added as double; an existing field keeps its type, so the result is converted to that type.
Teaching example for building and delivering a custom package.
*/
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <soig.h>

/*EX Scale a field into a new field
sgex-affine field=x a=2 b=0.5 to=y <in.sg >out.sg
Each column keeps its fields and gains a double field y = 2*x + 0.5.
*/

/*EX Round a field in place
sgex-affine field=n a=0.5 round=floor <in.sg >out.sg
n is replaced by floor(0.5*n), converted back to the type of n.
*/

static int numeric_scalar(sgfield *f)
{
    if (f->ns != 1) return 0;
    switch (f->type) {
    case 's': case 'i': case 'l': case 'f': case 'd': return 1;
    default: return 0;
    }
}

int main(int argc, const char **argv)
{
    sgfile in, out;
    sgfield *src;
    unsigned char *p, *q;
    char *field, *to;
    double a, b, x, y;
    int rmode;

    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    sg_init(argc, argv);
    sg_args_validate("in|out|field|to|a|b|round");

    if (!sg_getifile("in", &in.fp)) in.fp=stdin; /* input dataset */
    if (!sg_getofile("out", &out.fp)) out.fp=stdout; /* output dataset */
    if (!sg_getstr("field", &field)) sg_err("need field="); /* numeric scalar field to transform */
    if (!sg_getstr("to", &to)) to=field; /* output field, added as double if it does not exist */
    if (!sg_getdouble("a", &a)) a=1.0; /* scale */
    if (!sg_getdouble("b", &b)) b=0.0; /* offset */
    if (!sg_getenum("round", &rmode, "none|floor|nearest")) rmode=0; /* rounding after the transform; nearest rounds halves away from zero */

    if (strlen(to) >= SG_NAMESZ) sg_err("to=%s: field names are limited to %d characters", to, SG_NAMESZ-1);

    sg_file_readhead(&in);
    src = sg_field_find(&in.col, field);
    if (src == NULL) sg_err("field %s is not in the input", field);
    if (!numeric_scalar(src)) sg_err("field %s must be a numeric scalar", field);

    sg_field_copy(&in.col, &out.col);
    if (sg_field_find(&out.col, to) == NULL) sg_field_add(&out.col, to, 'd', 1);
    sg_file_writehead(&out, in.txt);    /* sets out.szcol: allocate only after this */

    q = calloc(1, out.szcol);
    if (q == NULL) sg_err("out of memory");
    while ((p = sg_file_readcolumn(&in)) != NULL) {
        sg_column_copy(&in.col, &p, &out.col, &q, 1);
        sg_column_getd(&in.col, field, 1, &p, &x);
        y = a*x + b;
        if (rmode == 1) y = floor(y);
        else if (rmode == 2) y = round(y);
        sg_column_putd(&out.col, to, 1, &q, &y);
        sg_file_writecolumn(&out, &q, 1);
    }

    free(q);
    sg_file_close(&in);
    sg_file_close(&out);
    return 0;
}
