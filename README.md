# Cool-Compiler

Gabriel Rincon (218624734)


## Compile the bminor files and execute the resulting code:
```bash
find tests/codegen/ -name good\*.bminor | sort -V | while read s; do
make bcc $s || break
echo Running: ${s/.bminor/.bin}
./${s/.bminor/.bin}
echo -e "\n"Return code: $?
done
```

## DOT Diagrams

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
