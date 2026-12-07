from sigclear.experiment import Figure, Process

offset = 0.20

Process('synth', None, 
	f'''
    sgcreate vectors=reference reference.type=double
      reference.ns=5 reference.s0=10 reference.ds=5
    | sgfieldmath reference=reference.time
      reading:D=reference+{offset}
      error:D=reading-reference mean_error:d=error.mean
      corrected:D=reading-mean_error
      corrected_error:D=corrected-reference
	''')

Figure('./synth.pdf', 
	'''
    sggraphps x=reference y=error,corrected_error
      error.style=o error.color=FF0000 error.label="Before correction"
      corrected_error.style=o corrected_error.color=0000FF
      corrected_error.label="After correction"
      bottom.label="Reference pressure (bar)" left.label="Pressure error (bar)"
      xmin=7 xmax=33 ymin=-0.1 ymax=0.35 legend=topright
	''')

