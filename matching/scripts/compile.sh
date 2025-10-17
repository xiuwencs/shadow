#!/bin/bash

cd ../shadow/
# finish the compilation
if [ -d "./build" ] 
then
    rm -rf build 
fi
mkdir build

# for checking the performance
# cd build && cmake .. 

# for checking the matched patterns 
cd build && cmake -DVERBOSE=1 ..
make

echo "Executables are generated!"
echo
echo
