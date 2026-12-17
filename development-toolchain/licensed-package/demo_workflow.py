"""Deliver a reusable temperature-to-pressure workflow to customers."""
from sigclear.experiment import *


def DemoWorkflow(output, inputs, qc=True):
    "Read CSV (id,temp), convert Celsius to Kelvin and interpolate pressure."
    temperature = Process("%s-temp" % output, inputs,
        '''
        sgloadcsv mode=fields id.fmt=int temp.fmt=double 
        | sgex-affine field=temp to=temperature a=1 b=273.15
        ''')
    table = Process("%s-table" % output, None,
        """
        printf 'temperature,pressure\\n273.15,100000\\n283.15,110000\\n293.15,120000\\n' 
        | sgloadcsv mode=fields temperature.fmt=double pressure.fmt=double
        """)
    pressure = Process(output, [temperature, table],
        "sgex-interp table=${INPUTS[1]} x=temperature tx=temperature ty=pressure to=pressure")
    if qc:
        Figure("./%s.pdf" % output, pressure,
            '''
            sggraphps x=temp y=pressure pressure.style=. 
              bottom.label="Temperature (C)" left.label="Pressure (Pa)"
            ''')
    return pressure
