"""Python access to the example C library's unprotected and licensed functions."""
import ctypes
from functools import lru_cache
import math
from pathlib import Path

__all__ = ["increasing", "interpolate"]


@lru_cache(maxsize=1)
def _library():
    # Source: myorg/mypkg/__init__.py. Delivered: the same relative .pyc path
    # below PREFIX/pythonX.Y/site-packages. Load only this package's library.
    root = Path(__file__).resolve().parents[2]
    if root.name == "site-packages":
        prefix = root.parent.parent
        candidates = [prefix / "lib/libexlib.so", prefix / "lib64/libexlib.so"]
    else:
        candidates = [root / "libexlib.so"]
    path = next((path for path in candidates if path.is_file()), None)
    if path is None:
        raise FileNotFoundError("Build with sgrun, or install the complete sigclear-example-pypkg package")
    library = ctypes.CDLL(str(path))
    doubles = ctypes.POINTER(ctypes.c_double)
    library.exlib_increasing.argtypes = [doubles, ctypes.c_long]
    library.exlib_increasing.restype = ctypes.c_int
    library.exlib_interp1.argtypes = [doubles, doubles, ctypes.c_long,
                                    ctypes.c_double, ctypes.c_int]
    library.exlib_interp1.restype = ctypes.c_double
    return library


def _values(values):
    values = [float(value) for value in values]
    if len(values) < 2 or not all(math.isfinite(value) for value in values):
        raise ValueError("Supply at least two finite numbers")
    return (ctypes.c_double * len(values))(*values)


def increasing(x):
    """Check strictly increasing finite coordinates without an example license."""
    values = _values(x)
    return bool(_library().exlib_increasing(values, len(values)))


def interpolate(x, y, query, outside="clamp"):
    """Interpolate finite table values; requires myorg.mypkg / interpolation.

    outside is 'clamp', 'nan' or 'extrap'. The Python check reports normal
    licensing failures as LicenseError; the C function also enforces its gate.
    """
    from sigclear.license import LicenseError, sg_license_check

    xs, ys = _values(x), _values(y)
    query = float(query)
    modes = {"clamp": 0, "nan": 1, "extrap": 2}
    if len(xs) != len(ys) or not math.isfinite(query) or outside not in modes:
        raise ValueError("Use matching table lengths, a finite query and a supported outside mode")
    library = _library()
    if not library.exlib_increasing(xs, len(xs)):
        raise ValueError("Table coordinates must be strictly increasing")
    if not sg_license_check("myorg.mypkg", "interpolation"):
        raise LicenseError("myorg.mypkg requires feature interpolation")
    return library.exlib_interp1(xs, ys, len(xs), query, modes[outside])
