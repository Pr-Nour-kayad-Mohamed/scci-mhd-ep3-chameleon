.NOTPARALLEL:
SHELL       := /bin/bash
.SHELLFLAGS := -euo pipefail -c

CC          = gcc
CFLAGS      = -std=c99 -Wall -Wextra -Werror -O2
FRAMAC      = frama-c
WP_FLAGS    = -wp -wp-rte -wp-model "Typed+float" \
              -wp-prover alt-ergo:2.6.2,z3:4.8.12 \
              -wp-timeout 60 -wp-cache none
KERNEL_SRC  = scci_mhd_chameleon_kernel.c
KERNEL_HDR  = scci_mhd_chameleon_kernel.h
HARNESS_SRC = test_harness.c
TARGET_BIN  = test_harness
LOG_WP      = framac_wp_audit.log
ENV_FILE    = ENV.txt

.PHONY: all env test wp figures pdf manifest clean

all: env test wp figures pdf manifest

env:
	{ \
	  $(CC) --version | head -n 1; \
	  $(FRAMAC) -version; \
	  why3 --version; \
	  alt-ergo --version; \
	  z3 --version; \
	  python3 --version; \
	} > $(ENV_FILE)

test: $(KERNEL_SRC) $(KERNEL_HDR) $(HARNESS_SRC)
	$(CC) $(CFLAGS) $(KERNEL_SRC) $(HARNESS_SRC) -o $(TARGET_BIN)
	./$(TARGET_BIN)

wp: $(KERNEL_SRC) $(KERNEL_HDR)
	{ \
	  echo "=== AUDIT FRAMA-C / WP : $$(date -u +"%Y-%m-%dT%H:%M:%SZ") ==="; \
	  $(FRAMAC) $(WP_FLAGS) \
	    -wp-fct scci_audit_mhd_chameleon_step,scci_audit_mhd_batch \
	    $(KERNEL_SRC); \
	} | tee $(LOG_WP)

phase_diagram_and_sensitivity.pdf: generate_figures.py
	python3 generate_figures.py

audit_ep3_ricci_chameleon.pdf: audit_ep3_ricci.py
	python3 audit_ep3_ricci.py

figures: phase_diagram_and_sensitivity.pdf audit_ep3_ricci_chameleon.pdf

pdf: main.tex phase_diagram_and_sensitivity.pdf audit_ep3_ricci_chameleon.pdf
	pdflatex -interaction=nonstopmode main.tex
	pdflatex -interaction=nonstopmode main.tex

manifest:
	sha256sum main.tex main.pdf generate_figures.py audit_ep3_ricci.py \
	  phase_diagram_and_sensitivity.pdf audit_ep3_ricci_chameleon.pdf \
	  $(KERNEL_SRC) $(KERNEL_HDR) $(HARNESS_SRC) Makefile $(LOG_WP) $(ENV_FILE) \
	  CITATION.cff LICENSE README.md > SHA256SUMS.txt

clean:
	rm -f $(TARGET_BIN) main.aux main.log main.out main.toc
