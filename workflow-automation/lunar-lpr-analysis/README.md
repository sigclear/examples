# Lunar radar analysis

Load Chang'E-4 Lunar Penetrating Radar records, apply a band-pass filter and
compare time- and frequency-domain QC with **Workflow Automation**.

The complete workflow is in [Job.py](Job.py).
It defines 

- customized workflows for LPR processing: `lpr_load` and `lpr_filter`
- customized workflow argument `raw_group`

## Requirements

1. Install and activate Workflow Automation following the [installation guide](https://sigclear.com/support/installation.php).

2. Obtain the `.2B` scientific records and their `.2BL` PDS labels from the
[Lunar and Planetary Data Release System](https://moon.bao.ac.cn/). 
Follow the publisher's access and attribution terms. Raw data (~3GB) are not included here.
Place channel 1, 2A and 2B binary files in `DATA/`, preserving names such as `CE4_GRAS_LPR-1_SCI_...2B`. 
The Job loads each channel's matching files in sorted order. 
Labels document the record layout and should be checked before importing.


## Run the LPR analysis

There are three channels LPR configured on the Lunar rover:

| Channel | Bytes per record | Samples per trace | Sample spacing (ns) | Filter corners (GHz) |
| --- | --- | --- | --- | --- |
| 1 | 32883 | 8192 | 2.5 | 0.04–0.08 |
| 2A / 2B | 8307 | 2048 | 0.3125 | 0.25–0.75 |


Run the following command in the experiemnt folder
```sh
sgrun
```
will load the LPR data of all the three channels, and apply band-pass filtering.
For each channel, the workflow generates:

- `data/data-chCHANNEL.sg`: imported and sorted records.
- `data/filtbw-chCHANNEL.sg`: high-pass then low-pass filtered traces.
- `data/qc-filtbw-chCHANNEL.sg`: original and filtered vectors for group 0.
- `data-chCHANNEL.png`: imported traces from group 10 by default.
- `filt-chCHANNEL.png` and `freq-filt-chCHANNEL.png`: time-domain and spectral QC.


This experiment also show an example of customized job arguments as `raw_group`.
Engineers can run with `--set` or `-s` option for specific argument, as follows

```sh
sgrun -s raw_group=2
```
selects the third group for the imported-trace overview. 
All matching records are still processed, and filtered comparisons use group 0.


[All examples](../../README.md)


