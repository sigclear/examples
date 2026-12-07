// Add the RMS amplitude of a selected vector in a group
/*
Read a native SOIG dataset from standard input, 
calculate RMS for a selected vector in each group,
and store the RMS value in a scalar field of the output dataset on standard output.
Select the vector with --default system parameter, by default process 'data' vector. 
*/
// Copyright (c) 2026 SIGCLEAR PTE. LTD.
#include <stdio.h>
#include <string.h>
#include <soig.h>
#include <demoqc.h>

int main(int argc, const char **argv)
{
    sgfile in = {0}, out = {0};
    sgfield *fd[SG_ARRAYSZ];
    char *name;
    unsigned char **c1, *c2;
    double *data, rms;
	long nx, ix;

    sg_init(argc, argv);
    sg_args_validate("in|out|out.field");
    if (!sg_getifile("in", &in.fp)) in.fp = stdin;
    /* input dataset */
    sg_file_readhead(&in);
	if(sg_field_vector(&in.col, fd, false) < 1) sg_err("please provide a valid vector through --default");
	// only one vector from --default will be processed 

    if (!sg_getofile("out", &out.fp)) out.fp = stdout;
    /* output dataset */
    sg_field_copy(&in.col, &out.col);
	if(!sg_getstr("out.field", &name)) name="rms";
	/** name of scalar field for RMS value, overwrite if exists **/
	if(strlen(name)>=SG_NAMESZ) sg_err("%s is too long for an RMS field name", name);
	if(sg_field_add(&out.col, name, 'd', 1)<0) 
		sg_err("failed to create field %s", name);
    sg_file_writehead(&out, in.txt);

	c2 = sg_alloc_c(out.szcol);
	while((c1=sg_file_readgroup(&in, &nx)) != NULL)
	{
		data = sg_alloc_d(nx* fd[0]->ns);
        sg_column_getd(&in.col, fd[0]->name, nx, c1, data);
        if (demoqc_rms(data, nx*fd[0]->ns, &rms) != DEMOQC_OK)
                sg_err("fail to calculate RMS for %s", fd[0]->name);
        for (ix = 0; ix < nx; ix++) 
		{
			sg_column_copy(&in.col, c1+ix, &out.col, &c2, 1);
			sg_column_putd(&out.col, name, 1, &c2, &rms);
			sg_file_writecolumn(&out, &c2, 1);
		}
		sg_free(data);
	}
	sg_free(c2);
    sg_file_close(&in);
    sg_file_close(&out);
    return SG_SUCCESS;
}

