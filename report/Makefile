LATEX ?= pdflatex
FLAGS = -interaction=nonstopmode -halt-on-error -file-line-error
SOURCES = report.tex preamble.tex titlepage.tex inc/program1.strace inc/program2.strace \
          ../src/contract.h ../src/cli.h ../src/cli.c ../src/impl1.c ../src/impl2.c \
          ../src/program1.c ../src/program2.c ../CMakeLists.txt ../CMakePresets.json \
          ../program2.txt Makefile Dockerfile

report.pdf: $(SOURCES)
	$(LATEX) $(FLAGS) report.tex
	$(LATEX) $(FLAGS) report.tex

xelatex:
	$(MAKE) -B LATEX=xelatex report.pdf

clean:
	rm -f report.aux report.log report.out report.lol

.PHONY: xelatex clean
