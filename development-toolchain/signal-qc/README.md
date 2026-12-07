# Signal quality control

Build **`sigclear-example-pkg`** with two small Programs backed by a C library.
Development Toolchain generates the library header, Program manuals and package
from [Job.py](Job.py).
The example directory should contain:

```text
signal-qc/
├── README.md
├── CHANGELOG.md
├── Job.py
├── Mdemo-rms.c
├── Mdemo-smooth.c
└── libdemoqc/
    └── signal.c
```

- [Mdemo-smooth.c](Mdemo-smooth.c) and [Mdemo-rms.c](Mdemo-rms.c): direct SOIG I/O and calls to the numerical library.
- [libdemoqc/signal.c](libdemoqc/signal.c): `demoqc_smooth` and `demoqc_rms`; Toolchain generates `demoqc.h`.

## Requirements

Following [installation and activation](https://sigclear.com/support/installation.php),

1. install and activate Development Toolchain for building
2. and activate Workflow Automation for the SOIG runtime

## Build local program and library

From the example directory,

```sh
sgrun
```

build local programs and shared library with temperary headers and manuals.
Read a generated manual with `man -l ./sgdemo-smooth.1`.


## Use the two Programs

We prepare a test input file `input.sg` with

```sh
sgcreate data.ns=6 nx=5 | sgfieldmath group='ix/3' index='ix%3' data='ix+itime' >input.sg
```

| Program | What it does | Option |
| --- | --- | --- |
| `sgdemo-smooth` | Smooths selected vectors in place | `window=3`: positive odd sample count, no greater than each selected vector's length |
| `sgdemo-rms` | Appends a double-scalar `rms` field for selected vector | `--default=velocity`: select `velocity` vector; omit to process `data` vector |

Both read native SOIG from standard input and write it to standard output.
To process your own `input.sg`, use:

```sh
./sgdemo-smooth window=3 <input.sg >smoothed.sg
./sgdemo-rms --default=data <smoothed.sg >qc.sg
```

Both programs supports `in=input.sg` and `out=qc.sg` instead of standard streams as standard SIGCLEAR programs. 
Both Programs select vectors with system argument `--default`.
Omitting it, `sgdemo-smooth` selects all vectors, while `sgdemo-rms` selects `data`.
`sgdemo-smooth` overwrites the selected vectors, and preserves other vector, fields and attributes.
`sgdemo-rms` preserves all original fields and attribute, but appends an additional scalar field.

We can check the smoothed data with
```sh
sgdump <smoothed.sg
```
and the `rms` field in `qc.sg`
```sh
sgdump fields=rms <qc.sg
```


## Build a package for delivery

```sh
sgrun package
```
build a standard linux RPM or Deb package, depending on your development environment.
Package user can install the package with
```sh
sudo apt install ./sigclear-example-pkg*.deb
```
on Debian or
```sh
sudo yum install ./sigclear-example-pkg*.rpm
```
on REDHAT Linux.


## Cleanup the workspace

`sgrun -c` cleans all the generated outputs, including the package,
programs, library and temperary headers, manuals.
