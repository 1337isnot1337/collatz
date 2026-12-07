PYTHON ?= python3
LAKE ?= lake

.PHONY: verify verify-python verify-lean

verify: verify-python verify-lean

verify-python:
	$(PYTHON) -m unittest discover -s tests -v

verify-lean:
	$(LAKE) build
	$(LAKE) env lean -DwarningAsError=true scripts/Audit.lean
	$(LAKE) env leanchecker Collatz
