# One source: internal report and SPE journal


Build two documents of different styles based on the same source. 
The example directory should contain:

```text
internal-report-and-journal/
├── README.md
├── Job.py
├── content.tex
└── synth/
    └── Job.py
```

The short [Job.py](Job.py) keeps title, subtitle, author, email and institute together in shared metadata 
and selects different styles for each output.


## Requirements

Following [installation and activation](https://sigclear.com/support/installation.php),
install and activate Document Automation and Workflow Automation.

## Run the job

From the example directory:

```sh
sgrun
```

As the `content.tex` needs the results of synthetic experiment in [synth/Job.py](synth/Job.py).
The experimental job will be scheduled and it generate the figure `synth/synth.pdf` first. 
Then, **Document Automation** generates the following outputs:

| Output | Presentation |
| --- | --- |
| `internal-report.pdf` | Plain A4 article with an Internal report heading |
| `spe-journal.pdf` | SPE journal-style layout |



### Rerun with modifications

- An unchanged `sgrun` reuses completed outputs. 

- Edit `content.tex` and run `sgrun` to update both documents, with `synth/synth.pdf` reused. 

- Edit `Job.py` to change specific metadata for one document and `sgrun` will only rebuild the related document affected.

- Update anything in experiment `synth/Job.py`, and `sgrun` will rebuild both the synthetic experiment and the affected documents.


### Cleanup

`sgrun -c` at the document example workspace 
cleans all documents but not any experimental data in `synth/` folder.

`sgrun -c` in `synth/` cleans all outputs of the synthetic experiment, but not any documental outputs instead.


[All examples](../../README.md)
