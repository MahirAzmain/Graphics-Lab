# Makefile for Interactive Boat Project

CXX = g++
CC = gcc
CXXFLAGS = -std=c++11 -Wall -Wextra
CFLAGS = -Wall -Wextra
LDFLAGS = $(shell pkg-config --libs glfw3) -framework OpenGL

# Adjust these paths to match your system
GLAD_INCLUDE = -I./include
GLM_INCLUDE = -I$(shell brew --prefix glm)/include

INCLUDES = $(GLAD_INCLUDE) $(GLM_INCLUDE) $(shell pkg-config --cflags glfw3)

TARGET = boat
SOURCES = main.cpp glad.c
OBJECTS = $(SOURCES:.c=.o)
OBJECTS := $(OBJECTS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean

