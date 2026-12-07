// Apply a centered moving mean to vector field
/*
Read a sigclear dataset from standard input, 
smooth the vectors by calling funvtiosn from a library, 
and write smoothed data into the same vectors on standard output.
Preserve original fields, attributes, record order and vector.
*/
// Copyright (c) 2026 SIGCLEAR PTE. LTD.

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <soig.h>
#include <demoqc.h>

int main(int argc, const char **argv)
{
    sgfile in, out;
    sgfield *fd[SG_ARRAYSZ];
    unsigned char *c;
    double **d1, **d2;
    int nv, window, k;
    long ms;

    sg_init(argc, argv);
    sg_args_validate("in|out|window");
    // example for parameter validation

    if(!sg_getifile("in", &in.fp)) in.fp = stdin;
    /* input dataset */
    // example of program input dataset with next-line comment for mannual automation

    sg_file_readhead(&in);
    nv = sg_field_vector(&in.col, fd, true); 
    // nv, fd will return the vectors provided by --default, default to be all vectors;
	if(nv<1) sg_err("No valid vector provided");
    ms=1;
    for(k=0; k<nv; k++) if(ms<fd[k]->ns) ms = fd[k]->ns;

    if (!sg_getint("window", &window)) window = 3; /* positive odd window in samples */
    if (window < 1 || window % 2 == 0)
        sg_err("window must be positive and odd");
    // example of program aurgument with inline comment for mannual automation
    
    if(!sg_getofile("out", &out.fp)) out.fp = stdout;
    /*output dataset */
    // example of program output dataset with next-line comment for mannual automation

    sg_field_copy(&in.col, &out.col);
    sg_file_writehead(&out, in.txt);


    d1 = sg_alloc_d2(ms, nv);
    d2 = sg_alloc_d2(ms, nv);
    
    while ((c = sg_file_readcolumn(&in)) != NULL) 
    {
		for(k=0; k<nv; k++)
		{
			sg_column_getd(&in.col, fd[k]->name, 1, &c, d1[k]);
        	if(demoqc_smooth(d1[k], fd[k]->ns, window, d2[k]) != DEMOQC_OK) sg_err("Fail to smooth %s", fd[k]->name);
			sg_column_putd(&out.col, fd[k]->name, 1, &c, d2[k]);
		}
        sg_file_writecolumn(&out, &c, 1);
    }

    sg_free(*d1); sg_free(d1);
    sg_free(*d2); sg_free(d2);

    sg_file_close(&in);
    sg_file_close(&out);
    return SG_SUCCESS;
}
