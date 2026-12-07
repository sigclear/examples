from sigclear.document import Article

metadata = dict(
    title="Pressure sensor calibration",
    subtitle="A Document Automation Example",
    author="Some One",
    email="someone@sigclear.com",
    institute="SIGCLEAR PTE. LTD.",
    date="",
)

Article("internal-report.pdf", "content.tex", 
	depends=['synth/'], proceedings="Internal report", **metadata)

Article("spe-journal.pdf", "content.tex", 
	depends=['synth/'], package="spe/journal", **metadata)
