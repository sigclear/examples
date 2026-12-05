# Air-pressure fitting

Import atmospheric measurements, compare linear and polynomial pressure fits,
and declare the resulting figures in one Workflow Automation experiment.
The example directory should contain:

```text
air-pressure-fitting/
├── README.md
├── Job.py
└── ArN2_AirAge_Trace_Gases.csv
```

## Requirements

1. Install SIGCLEAR packages following the [installation guide](https://sigclear.com/support/installation.php).
2. An authorized Workflow Automation entitlement must cover the packages below.

| Package | Role in this example |
| --- | --- |
| `sigclear-experiment` | `Process` and `Figure` workflow builders |
| `sigclear-io` | `sgloadcsv` imports selected CSV columns |
| `sigclear-soig` | `sgsort`, `sgfieldout` and `sgcat` organize fields and combine results |
| `sigclear-dsp` | `sgfieldmath` centers the predictor and renames comparison fields |
| `sigclear-optim` | `sgfit` fits the selected model and objective |
| `sigclear-plot` | `sggraphps` generates the plots |




## Included source data

The included [ArN2_AirAge_Trace_Gases.csv](ArN2_AirAge_Trace_Gases.csv) contains 235 samples from
[ATom: Age of Air, ArN2 Ratio, and Trace Gases in Stratospheric Samples, 2009–2018](https://doi.org/10.3334/ORNLDAAC/1788),
ORNL DAAC, dataset version 1. 

The Job uses these columns:

| Column | Unit | Use |
| --- | --- | --- |
| `pressure` | Pa | Dependent variable for the pressure fits |
| `altitude` | m | Predictor for the pressure fits |
| `ArN2` | per meg | Horizontal coordinate in the additional scatter plot |
| `AoA` | year | Age-of-air coordinate in that scatter plot |

One CSV row represents one sample. The Job excludes negative pressure/altitude
and negative age-of-air values, and excludes the `-9999` missing marker from ArN2. 
It does not perform general outlier removal. 

## What the workflow declares

1. Import `ArN2` and `AoA` and declare a scatter plot.
2. Import `pressure` and `altitude`, exclude negative missing values, sort the observations, and retain those fields.
3. Center altitude for fitting and run both `linear` and `poly` models. 
4. Compare four objectives: `mae` minimizes absolute error, `mse` squared error,
   `mme` maximum error, and `m4e` fourth-power error. 
    Consult the installed `sgfit --help` manual for the optimizer's behavior and limitations.
5. Combine each model's predictions with the observations and generate a figure.


## Run the workflow

From that directory, preview the public outputs, then run them:

```sh
sgrun
```

`sgrun` validates dependencies and schedules ready tasks within configured resource budgets.


## Expected output files

The following outputs were generated in an isolated native execution check:

| Output | Contents |
| --- | --- |
| `data/raw.sg` | Imported argon/nitrogen ratio and age-of-air fields |
| `data/AoA.ps` | Scatter plot of age of air against the argon/nitrogen ratio |
| `data/pressure.sg` | Sorted pressure/altitude observations |
| `data/pressure-MODEL-OBJECTIVE.sg` | Predicted pressure for each model/objective combination |
| `data/model-MODEL-OBJECTIVE.sg` | Model-parameter output declared by `model.qc` |
| `fit-linear.pdf`, `fit-poly.pdf` | Observations and the four fits for each model |

Replace `MODEL` with `linear` or `poly`, and `OBJECTIVE` with `mae`, `mse`, `mme`
or `m4e`. Open `.pdf` files to review the QC results.

## Reuse and cleanup

Run `sgrun` again to reuse current outputs, or select one figure with `sgrun fit-linear.pdf`. 
Changes to the CSV or command settings rebuild affected results. 
Keep generated datasets immutable between runs; make changes to the inputs or Job.py instead. 

`sgrun -c` removes generated outputs. The source CSV and Job.py remain.


## Further reading

- [Workflow Automation documentation](https://sigclear.com/product/workflow-automation/docs/)
- [Website air-pressure walkthrough](https://sigclear.com/product/workflow-automation/docs/examples/air-pressure-fitting/)
- Birner, B., M. Chipperfield, E.J. Morgan, and R.F. Keeling (2020), *ATom: Age of Air, ArN2 Ratio, and Trace Gases in
Stratospheric Samples, 2009–2018*, version 1, ORNL DAAC,
[doi:10.3334/ORNLDAAC/1788](https://doi.org/10.3334/ORNLDAAC/1788).
- [collection metadata](https://cmr.earthdata.nasa.gov/search/collections.umm_json?concept_id=C2676992776-ORNL_CLOUD)

SIGCLEAR packages and the source dataset retain their respective licenses; 
this example does not grant additional rights to either.
