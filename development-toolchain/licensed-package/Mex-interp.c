// Interpolate a value from an auxiliary table at each column's coordinate
/*
For every input column, reads the numeric field x= and writes the linearly interpolated table value into the field to=.
The table comes from the auxiliary dataset table=, one table row per column (fields tx= and ty=); tx must be strictly increasing.
The whole table is read into memory, so it can have any number of rows (array parameters stop at 100 values).
The interpolation is exlib_interp1() from libexlib; it requires product myorg.mypkg with feature interpolation.
The license is enforced inside the library function, including direct calls.
Teaching example for building and delivering a custom package.
*/
#include <stdlib.h>
#include <string.h>
#include <soig.h>
#include <exlib.h>

/*EX Look up a property at each column's depth
sgex-interp table=table.sg x=depth tx=depth ty=vel to=vel <in.sg >out.sg
Each column gains a double field vel, interpolated in the table's depth/vel pairs; depths outside the table get the end values.
*/

static void need_numeric_scalar(sgcolumn *col, char *name, char *where)
{
    sgfield *f = sg_field_find(col, name);

    if (f == NULL) sg_err("%s field %s not found", where, name);
    if (f->ns != 1) sg_err("%s field %s must be a scalar", where, name);
    switch (f->type) {
    case 's': case 'i': case 'l': case 'f': case 'd': break;
    default: sg_err("%s field %s must be numeric", where, name);
    }
}

int main(int argc, const char **argv)
{
    sgfile in, out, tab;
    unsigned char *p, *q;
    char *xname, *txname, *tyname, *to;
    double *tx, *ty, x, y;
    long n, cap;
    int outside;

    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    memset(&tab, 0, sizeof(tab));
    sg_init(argc, argv);
    sg_args_validate("in|out|table|x|tx|ty|to|outside");

    if (!sg_getifile("in", &in.fp)) in.fp=stdin; /* input dataset */
    if (!sg_getofile("out", &out.fp)) out.fp=stdout; /* output dataset */
    if (!sg_getifile("table", &tab.fp)) sg_err("need table="); /* auxiliary dataset, one table row per column */
    if (!sg_getstr("x", &xname)) sg_err("need x="); /* input coordinate field */
    if (!sg_getstr("tx", &txname)) txname="x"; /* table coordinate field, strictly increasing */
    if (!sg_getstr("ty", &tyname)) tyname="y"; /* table value field */
    if (!sg_getstr("to", &to)) to=tyname; /* output field, added as double if it does not exist */
    if (!sg_getenum("outside", &outside, "clamp|nan|extrap")) outside=0; /* outside the table: end value, NaN, or extend the end segment */

    if (strlen(to) >= SG_NAMESZ) sg_err("to=%s: field names are limited to %d characters", to, SG_NAMESZ-1);

    /* Read the whole table first. */
    sg_file_readhead(&tab);
    need_numeric_scalar(&tab.col, txname, "table");
    need_numeric_scalar(&tab.col, tyname, "table");
    cap = 256;
    n = 0;
    tx = malloc(cap*sizeof(double));
    ty = malloc(cap*sizeof(double));
    while (tx != NULL && ty != NULL && (p = sg_file_readcolumn(&tab)) != NULL) {
        if (n == cap) {
            cap *= 2;
            tx = realloc(tx, cap*sizeof(double));
            ty = realloc(ty, cap*sizeof(double));
            if (tx == NULL || ty == NULL) break;
        }
        sg_column_getd(&tab.col, txname, 1, &p, tx+n);
        sg_column_getd(&tab.col, tyname, 1, &p, ty+n);
        n++;
    }
    if (tx == NULL || ty == NULL) sg_err("out of memory reading the table");
    sg_file_close(&tab);
    if (n < 2) sg_err("table= needs at least 2 rows, got %ld", n);
    if (!exlib_increasing(tx, n)) sg_err("table field %s must be strictly increasing", txname);

    /* Then stream the input. */
    sg_file_readhead(&in);
    need_numeric_scalar(&in.col, xname, "input");
    sg_field_copy(&in.col, &out.col);
    if (sg_field_find(&out.col, to) == NULL) sg_field_add(&out.col, to, 'd', 1);
    sg_file_writehead(&out, in.txt);    /* sets out.szcol: allocate only after this */

    q = calloc(1, out.szcol);
    if (q == NULL) sg_err("out of memory");
    while ((p = sg_file_readcolumn(&in)) != NULL) {
        sg_column_copy(&in.col, &p, &out.col, &q, 1);
        sg_column_getd(&in.col, xname, 1, &p, &x);
        y = exlib_interp1(tx, ty, n, x, outside);
        sg_column_putd(&out.col, to, 1, &q, &y);
        sg_file_writecolumn(&out, &q, 1);
    }

    free(q);
    free(tx);
    free(ty);
    sg_file_close(&in);
    sg_file_close(&out);
    return 0;
}
