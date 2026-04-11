clear
g++ main.cpp -o HuntACat \
    -I/opt/homebrew/include \
    -L/opt/homebrew/lib \
    -lraylib \
    -framework IOKit -framework Cocoa -framework OpenGL -framework CoreVideo \
    -Wno-c++11-narrowing
./HuntACat