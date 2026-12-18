CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Werror -MMD -MP
LDFLAGS  :=
PKG_CONFIG ?= pkg-config
RAYLIB_CFLAGS := $(shell $(PKG_CONFIG) --cflags raylib)
RAYLIB_LIBS   := $(shell $(PKG_CONFIG) --libs raylib)
LDLIBS   := $(RAYLIB_LIBS)

TARGET   := app
SRCS     := main.cpp initialisation.cpp loop.cpp
OBJS     := $(SRCS:.cpp=.o)
DEPS     := $(SRCS:.cpp=.d)

.PHONY: all clean fclean re

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(RAYLIB_CFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(TARGET)

re: fclean all