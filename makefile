# Compiler
CXX = g++
CXXFLAGS = -Wall -std=c++17 -Iheaders

# Executable name
TARGET = shell

# Source files
SRCS = main.cpp commandHandler.cpp echoHandler.cpp lsHandler.cpp cdHandler.cpp history.cpp searchHandler.cpp pinfoHandler.cpp helper.cpp terminalHandler.cpp autocomplete.cpp

# Object directory
OBJDIR = output

# Object files (map src.cpp -> output/src.o)
OBJS = $(SRCS:%.cpp=$(OBJDIR)/%.o)

# Default rule
all: $(TARGET)

# Link step
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Compile step: put .o files into output/
$(OBJDIR)/%.o: %.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create output/ directory if it doesn't exist
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Clean up build files
clean:
	rm -rf $(OBJDIR) $(TARGET)
