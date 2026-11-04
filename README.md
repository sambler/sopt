Stock Call and Put Tracker
==============================


Requirements
============

- wxwidgets - https://wxwidgets.org/downloads/
- PostgreSQL client libraries - https://www.postgresql.org/download/


Setup
=====

First run `scpt_cli -c` to create the database. This requests input of
admin login that can create the database, as well as the name of the
role to be the owner of the database.

Then run `scpt_cli -s` to setup the tables in the database.


Debug build
===========

```
cd .../build
cmake -S .. -B . -DCMAKE_BUILD_TYPE=Debug \
        -DMYLIBBITS_DIR=/path/to/lib/bits
cmake --build . -j`cpucount`
./scpt
./scpt_cli
```

Release build
=============

```
# set version in CMakeLists.txt
git add CMakeLists.txt
git ci -m "Bump version to v..."
git tag vX.Y.Z
cmake --build . -t scpt_release_notes
git add docs/release_notes/*
git ci -m "add release notes for v.."
cd .../build
cmake -S .. -B . -DCMAKE_BUILD_TYPE=Release \
        -DMYLIBBITS_DIR=/path/to/lib/bits
cmake --build . -j`cpucount`
./scpt
./scpt_cli
cmake --install . --prefix ~/
```

Check test coverage
===================

```
cd .../build
cmake -S .. -B . -DCMAKE_BUILD_TYPE=Debug \
        -DMYLIBBITS_DIR=/path/to/lib/bits
cmake --build . -j`cpucount` -t scpt_coverage
```


Tests run
=========

```
cd .../build
cmake -S .. -B . -DCMAKE_BUILD_TYPE=Debug \
        -DMYLIBBITS_DIR=/path/to/lib/bits
cmake --build . -j`cpucount`
ctest --test-dir . --output-on-failure
```
