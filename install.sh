rm -rf build
rm konkr_cpp
# install all packagesnecessary i not installed if not installed
if ! dpkg -l | grep -q "libsdl2-dev"; then
    sudo apt-get install -y libsdl2-dev
fi
if ! dpkg -l | grep -q "libsdl2-gfx-dev"; then
    sudo apt-get install -y libsdl2-gfx-dev
fi
if ! dpkg -l | grep -q "doxygen"; then
    sudo apt-get install -y doxygen
fi
mkdir build
cd build
cmake ..
make -j8
mv ./konkr_cpp ../konkr_cpp
cd ..