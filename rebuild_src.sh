set -e; export PYTHONUTF8=1
find src/game src/lib -path '*__8*/*.cpp' -o -name '*__8*.cpp' -o -name '*__8*.c' -o -name '*_part[0-9]*.c' | xargs -r rm -f
python tools/wb/make_src.py; python configure.py --dtk build/tools/dtk.exe --objdiff build/tools/objdiff-cli.exe --binutils build/binutils --compilers build/compilers --ninja build/py/bin/ninja.exe | tail -2
rm -f build/RYOEA4/main.dol
build/py/bin/ninja.exe -j 8 -k 0 | tail -7; python tools/wb/report.py | tail -3; python tools/wb/strict.py | head; sha1sum build/RYOEA4/main.dol
