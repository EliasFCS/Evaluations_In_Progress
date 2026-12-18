CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Werror -MMD -MP
LDFLAGS  :=
LDLIBS   :=

TARGET   := app
SRCS     := main.cpp initialisation.cpp loop.cpp
OBJS     := $(SRCS:.cpp=.o)
DEPS     := $(SRCS:.cpp=.d)

.PHONY: all clean fclean re

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(TARGET)

re: fclean all