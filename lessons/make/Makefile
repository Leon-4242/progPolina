CXX = g++
CXXFLAGS = -std=c++17 -O3 -mfpmath=sse -fstack-protector-all -g \
	-Wall -Wextra -Werror -pedantic -pedantic-errors \
	-Wfloat-equal -Wpointer-arith -Wformat-security \
	-Wmissing-format-attribute -Wformat=1 -Wwrite-strings \
	-Wcast-align -Wno-long-long -Woverloaded-virtual \
	-Wnon-virtual-dtor -Wcast-qual -Wno-suggest-attribute=format
LDLIBS = -lm

SOURCES = main.cpp A.cpp B.cpp

OBJECTS := $(addprefix build/,$(SOURCES))
OBJECTS := $(OBJECTS:.cpp=.o)
OBJECTS := $(OBJECTS:.c=.o)
DEPS = $(OBJECTS:.o=.d)

TARGET = a.out

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $^ $(LDLIBS) -o $@

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	rm -rf build $(TARGET)

.PHONY: all clean