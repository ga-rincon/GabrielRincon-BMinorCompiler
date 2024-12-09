# Bminor-Compiler

Gabriel Rincon (218624734)

## Building

To make the compiler run
```bash
make clean bminor
```

To compile and bminor program
```bash
make bcc <source.bminor>
```
Resultin file will be `source.bin`.

## Compile all the bminor files and execute the resulting code
```bash
find tests/codegen/ -name good\*.bminor | sort -V | while read s; do
make bcc $s || break
echo Running: ${s/.bminor/.bin}
./${s/.bminor/.bin}
echo -e "\n"Return code: $?
done
```

## DOT Diagrams

The repository includes SVG files for all the ASTs successfully generated in the same directory as the bminor source file. You should only need to rerun this if you make a change to parsing, make a change to a bminor source file or change the way the diagrams are generated. If you do decide to regenerate the diagrams, you will need to have graphviz installed on your machine.

These turned out to be very useful to investigate issues with the code.

To generate all the dot diagrams:
```bash
PALETTES=(
   "accent6" "brbg6"     "bupu6"   "gnbu6"
   "orrd6"   "paired6"   "piyg6"   "prgn6"
   "puor6"   "rdbu6"     "rdgy6"   "rdylbu6"
   "rdylgn6" "spectral6" "ylorrd6"
)
CUR_PALETTE=0
find . -name \*.bminor | sort -V | while read f; do
    COLOR_PALETTE=${PALETTES[$CUR_PALETTE]} ./bminor -ast2dot $f > ${f/.bminor/.dot}
    if [ $CUR_PALETTE -lt $[ ${#PALETTES[@]} -1 ] ]; then
        CUR_PALETTE=$[$CUR_PALETTE+1]
    else
        CUR_PALETTE=0
    fi
done
```

To generate an svg file per dot diagram:
```bash
find . -name \*.dot | sort -V | while read f; do
    test $(wc -l $f | awk '{print $1}') -gt 6 || continue; 
    dot -Tsvg -O ${f/.bminor/.dot}
done
```
To generate an svg file per dot diagram:
```bash
find . -name \*.dot | sort -V | while read f; do
    test $(wc -l $f | awk '{print $1}') -gt 6 || continue; 
    dot -Tpdf -O ${f/.bminor/.dot}
done
pdfunite $(find ./tests -name \*.pdf | sort -V) ASTs.pdf
```