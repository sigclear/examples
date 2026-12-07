from sigclear.experiment import Figure, Process
from sigclear.schedule import Job

job = Job.current()
raw_group = job.argument("raw_group", 10, type=int)

CHANNELS =[
    ('1', 32883, 8192, 2.5, 0.04, 0.08),
    ('2A', 8307, 2048, 0.3125, 0.25, 0.75),
    ('2B', 8307, 2048, 0.3125, 0.25, 0.75),
]

def lpr_load(channel, record_bytes, samples, sample_ns):
    records = job.glob(f'DATA/CE4_GRAS_LPR-{channel}*.2B', required=True)
    # Name every input explicitly: cat with file arguments does not read stdin.
    #paths = ' '.join('"${INPUTS[%d]}"' % i for i in range(len(records)))
    data = Process(f'data-ch{channel}', records, 
		f'''
        cat ${{INPUTS}}
        | sgloadbin in.colsz={record_bytes} in.endian=LSB
          out.fields=second,millisec,vel,xpos,ypos,zpos,xref,yref,zref,pitch,roll,yaw,mode,seq_ch1,seq_ch2,antenna,data
          second.format=u32 second.endian=MSB second.start=4
          millisec.format=s16 millisec.endian=MSB
          vel.format=fp32 vel.endian=MSB
          xpos.format=fp32 xpos.endian=MSB
          ypos.format=fp32 ypos.endian=MSB
          zpos.format=fp32 zpos.endian=MSB
          xref.format=fp32 xref.start=38 xref.endian=MSB
          yref.format=fp32 yref.endian=MSB zref.format=fp32 zref.endian=MSB
          pitch.format=fp32 pitch.start=50 pitch.endian=MSB
          roll.format=fp32 roll.endian=MSB yaw.format=fp32 yaw.endian=MSB
          mode.format=u8 mode.start=73
          seq_ch1.format=u16 seq_ch1.start=109
          seq_ch2.format=u16 antenna.format=u8
          data.format=fp32 data.len={samples} data.ds={sample_ns}
        | sgattribute group:k=second index:k=millisec
        | sgfieldmath time:d="second+0.001*millisec"
          seq:i="(antenna==17)*seq_ch1+(antenna>20)*seq_ch2"
        | sgsort key=xref,seq
    ''', stdin=False)
    Figure(f'./data-ch{channel}.png', data,
           f'sgwindow gmin={raw_group} gmax={raw_group} | sgplotps left.label="Time (ns)"')
    return data


def lpr_filter(channel, data, low, high):
    filtered = Process(f'filtbw-ch{channel}', data, f'''
        sgfilterbw phase=zero fc={low} type=highpass
        | sgfilterbw phase=zero fc={high}
    ''')
    original_qc = Process(f'qc-input-ch{channel}', data, 'sgwindow gmin=0 gmax=0')
    filtered_qc = Process(f'qc-filtered-ch{channel}', filtered, 'sgwindow gmin=0 gmax=0')
    comparison = Process(f'qc-filtbw-ch{channel}', [original_qc, filtered_qc], '''
        sgcat -mode=vector "${INPUTS[1]}"
        | sgfieldmath data1.rename=filtbw
    ''')
    Figure(f'./filt-ch{channel}.png', comparison, '''
        sgplotps left.label="Time (ns)"
    ''')
    Figure(f'./freq-filt-ch{channel}.png', comparison, '''
        sgfft1 out.mode=magnitude
        | sgstack
        | sggraphps y=data,filtbw filtbw.color=FF0000
          subtitle="Magnitude (dB)" legend=topright
          bottom.label="Frequency (GHz)"
    ''')


for channel, record_bytes, samples, sample_ns, low, high in CHANNELS:
    data = lpr_load(channel, record_bytes, samples, sample_ns)
    lpr_filter(channel, data, low, high)
