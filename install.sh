rm -rf build
rm konkr_cpp
mkdir build
cd build
cmake ..
make -j8
mv ./konkr_cpp ../konkr_cpp
cd ..