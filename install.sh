rm -rf build
rm konkr_cpp
# install SDL2_gfx if not installed
if ! dpkg -l | grep -q "libsdl2-gfx-dev"; then
    sudo apt-get install -y libsdl2-gfx-dev
fi
mkdir build
cd build
cmake ..
make -j8
mv ./konkr_cpp ../konkr_cpp
cd ..