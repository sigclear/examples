from sigclear.develop import Package

Package("sigclear-example-pypkg",
        python_packages=["myorg/mypkg"], python_modules=["demo_workflow.py"],
        depends=["sigclear-license", "sigclear-experiment", "sigclear-soig", "sigclear-io", "sigclear-plot"],
        description="Python and C teaching package with selective licensing")
