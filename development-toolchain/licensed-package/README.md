# Package Python and C code with selective licensing

Build **`sigclear-example-pypkg`**: a Python module, a customer-owned Python package,
a shared C library and two C Programs. 
This example shows how to protect a package with a developer certificate.
The example directory should contain:

```text
licensed-package/
├── README.md
├── CHANGELOG.md
├── Job.py
├── demo_workflow.py
├── myorg/
|   └── mypkg/
|       └── __init__.py
├── Mex-affine.c
├── Mex-interp.c
└── libexlib/
    └── interp.c
```



- [demo_workflow.py](demo_workflow.py): A demo workflow estimating pressure based on observed temperature with optional QC.
- [myorg/mypkg/__init__.py](myorg/mypkg/__init__.py): A demo Python package exposing python API through the C library. 
- [libexlib/interp.c](libexlib/interp.c): A demo shared library with license protected function `exlib_interp1`. 
- [Mex-affine.c](Mex-affine.c): A demo unprotected program applies `a*field+b` to a numeric scalar. 
- [Mex-interp.c](Mex-interp.c): A demo protected program interpolating each scalar coordinate using an auxiliary dataset. 
- [Job.py](Job.py): Package builder discovers the C Programs/library and explicitly selects the Python package and module for delivery. 


## Requirements

Following [installation and activation](https://sigclear.com/support/installation.php),

1. install SIGCLEAR packages
2. activate Development Toolchain and Workflow Automation
3. apply a [developer certificate](https://www.sigclear.com/product/development-toolchain/cert-dev/) with your own product ID.
4. replace `myorg.mypkg` with your own product ID in [libexlib/interp.c](libexlib/interp.c) and `myorg/mypkg/__init__.py`.

## Build and test locally

Build local programs and manuals with

```
sgrun
```

Test program manuals with `./sgex-affine --help` or `./sgex-interp --help`.


Test the python package with

```sh
python3 -c 'from myorg.mypkg import increasing; print(increasing([0, 1, 2]))'
```

The Python call prints `True`. 
The library is loaded from this local build; after installation it is loaded from the package prefix's `lib` or `lib64`.


In Bash, create a small dataset and test the program on affine transform:

```sh
set -o pipefail
printf 'x,n\n0,3\n1.5,7\n2,-5\n' |
    sgloadcsv mode=fields x.fmt=double n.fmt=int >input.sg
./sgex-affine field=x a=2 b=0.5 to=y <input.sg |
    sgoutcsv mode=fields fields=x,n,y
```

Expected rows are `0,3,0.5`, `1.5,7,3.5` and `2,-5,4.5`.
Use finite scalar inputs and keep integer destinations within range.


### Build development package

On development branches other than `release/X.Y`, such as `master`, `main` or  `develop` branches 
```sh
sgrun package
```
creates a versioned development package without requiring finalized release notes.


Inspect the actual generated filename with `dpkg-deb --contents PACKAGE.deb` and 
`dpkg-deb --field PACKAGE.deb Depends`, 
or `rpm -qpl PACKAGE.rpm` and `rpm -qpR PACKAGE.rpm`. 
Expect the two Programs, C library/header, generated manuals/metadata, and Python bytecode below `pythonX.Y/site-packages`.
The Python distribution includes metadata and a package-owned `.pth` registration.
Author `.py` and `.c` files, `Job.py`, customer licenses and build state are excluded.


###  Cleanup

```sh
sgrun -c
```
cleans all the outputs.



## Release the package


Developer can create release branches `release/X.Y` with tags `vX.Y.Z` for released packages.
`release/*` builds require matching finalized release notes.
An example changelog for release of `v1.0.1` is as follows:
```text
## 1.0.1 - 2025-05-20

- Add something
- Fix some other
```

On the `release/X.Y` branch,

```sh
sgrun package
```
automatically creates a native DEB or RPM package named as **`sigclear-example-pypkg_X.Y.Z`**
using the selected platform and Git version metadata.



### Deliver the package

You can share the `.deb` or `.rpm` package to users on your website or package repository publicly.

### Issue license to authorized users


Use the [customer-license issuance guide](https://sigclear.com/product/development-toolchain/docs/packages/license/issuer/)
after obtaining signing authority for your own product. 
Keep private signing keys with the issuer; deliver the signed license separately from the software.


- Developer can design and protect multiple linux packages using one developer certificate.
- Multiple shared libraries, programs, python packages or modules can be included in one linux package.
- Developer can define multiple features for different functions,  libraris, programs or python modules. 


## Use the package on user machine

Your users can download, install and upgrade the package with `apt` and `rpm` on Debian or RHEL respectively.
For example, running the following command on Debian with the repository configured
```sh
sudo apt install sigclear-example-pypkg
```

After importing an authorized license into the recipient's license runtime:

```sh
python3 -c 'from myorg.mypkg import interpolate; print(interpolate([0, 1, 2], [0, 1, 4], 1.5))'
```

Expected result: `2.5`. This is piecewise-linear interpolation, not a quadratic
fit. Python validates finite inputs, matching table lengths and strictly
increasing coordinates. `outside` can be `clamp`, `nan` or `extrap`.

For the C Program:

```sh
printf 'x,y\n0,0\n1,1\n2,4\n' |
    sgloadcsv mode=fields x.fmt=double y.fmt=double >table.sg
sgex-interp table=table.sg x=x to=y <input.sg |
    sgoutcsv mode=fields fields=x,y
```

Expected rows are `0,0`, `1.5,2.5` and `2,4`.

The C library checks the license on every interpolation call, including direct calls that bypass Python and the Program. 
Missing valid license for the product or feature terminate native callers.


### Reuse the workflow module

`DemoWorkflow` uses a CSV with scalar columns `id,temp`, where `temp` is in Celsius. 
It retains those fields, adds `temperature` in Kelvin, then interpolates `pressure` in Pa from a synthetic three-row table. 
This is an illustrative table, not a physical model or real laboratory data. 
The complete workflow requires the example-product interpolation grant.

In any directory, create the CSV:

```sh
printf 'id,temp\n1,0\n2,5\n3,15\n4,20\n' >temperatures.csv
```

The module has no import-time tasks. Save this consumer as `Run.py`:

```python
from demo_workflow import DemoWorkflow

DemoWorkflow("pressure", "./temperatures.csv")
```

```sh
sgrun --file Run.py
sgoutcsv mode=fields fields=id,temp,temperature,pressure <data/pressure.sg
```

Expected rows are:

```text
id,temp,temperature,pressure
1,0,273.15,100000
2,5,278.15,105000
3,15,288.15,115000
4,20,293.15,120000
```

`pressure.pdf` plots pressure against the original Celsius temperature.
Pass `qc=False` to omit that PDF; interpolation and its license gate still run.
Use a distinct output name for each workflow instance.

