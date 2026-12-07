from sigclear.develop import Package

Package("sigclear-example-pkg", depends=["sigclear-soig"],
        description="Signal quality control teaching example: moving mean and trace RMS")
