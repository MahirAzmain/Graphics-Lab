#!/bin/bash
g++ -Wall -Wextra -g3 \
  -Iinclude \
  -I/opt/homebrew/include \
  -L/opt/homebrew/lib \
  -lglfw -lGLEW \
  -framework OpenGL \
  -framework Cocoa \
  -framework IOKit \
  -framework CoreVideo \
  src/glad.cpp src/main.cpp \
  -o gymnasium 2>&1
