from sigclear.experiment import Figure, Process


raw = Process('raw', './ArN2_AirAge_Trace_Gases.csv',
              'sgloadcsv in.select=ArN2,AoA | sgwindow ArN2.min=-9998 AoA.min=0')
Figure('AoA', raw, '''
    sgsort key=group,index
    | sgfieldout fields=ArN2,AoA
    | sggraphps x=ArN2 y=AoA AoA.style='*' AoA.color=FF0000
''')

pressure = Process('pressure', './ArN2_AirAge_Trace_Gases.csv', '''
    sgloadcsv in.select=pressure,altitude
    | sgwindow pressure.min=0 altitude.min=0
    | sgsort key=group,altitude
    | sgfieldout fields=pressure,altitude
''')

for model in ['linear', 'poly']:
    predictions = []
    for objective in ['mae', 'mse', 'mme', 'm4e']:
        suffix = f'{model}-{objective}'
        fit = Process([f'pressure-{suffix}', f'model-{suffix}'], pressure, f'''
            sgfieldmath amean:f=altitude.mean altitude=altitude-amean
            | sgfit --default=pressure,altitude
              model={model} model.qc="${{OUTPUTS[1]}}" model.nf=3
              optim={objective} optim.niter=20
        ''')
        predictions.append(fit[0])
    Figure(f'./fit-{model}.pdf', [pressure, *predictions], '''
        sgcat -mode=vector
          "${INPUTS[1]}" "${INPUTS[2]}" "${INPUTS[3]}" "${INPUTS[4]}"
        | sgfieldmath pressure1.rename=mae pressure2.rename=mse
          pressure3.rename=mme pressure4.rename=m4e
        | sggraphps x=altitude y=pressure,mae,mse,mme,m4e
          pressure.style=. pressure.label=observation
          mae.color=FF0000 mse.color=00FF00 m4e.color=0000FF
          legend=topright left.label="Pressure (Pa)"
          bottom.label="Altitude (m)"
    ''')
