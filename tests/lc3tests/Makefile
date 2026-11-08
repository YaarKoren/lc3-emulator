CXX := g++
CC := $(CXX)

CFLAGS += -g
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
CXXFLAGS += -Werror
CXXFLAGS += $(CFLAGS)

CPPFLAGS = -I../../inc
CPPFLAGS += -I../../../inc

MODULES = ../../src

SOURCES = $(MODULES)/lc3/bit_utils.cpp\
		  $(MODULES)/lc3/registers.cpp\
		  $(MODULES)/lc3/condition_flags.cpp\
		  $(MODULES)/lc3/memory.cpp\
		  $(MODULES)/lc3/instruction_executor_registry.cpp\
		  $(MODULES)/lc3/lc3_emulator.cpp\
		  $(MODULES)/lc3/instr_utils.cpp\
		  $(MODULES)/lc3/exec/add_exec.cpp\
		  $(MODULES)/lc3/exec/lea_exec.cpp\
		  $(MODULES)/lc3/exec/ld_exec.cpp\
		  $(MODULES)/lc3/exec/st_exec.cpp\
		  $(MODULES)/lc3/exec/ldr_exec.cpp\
		  $(MODULES)/lc3/exec/str_exec.cpp\
		  $(MODULES)/lc3/exec/br_exec.cpp\
		  $(MODULES)/lc3/exec/trap_exec.cpp\
		  $(MODULES)/lc3/exec/ldi_exec.cpp\
		  $(MODULES)/lc3/exec/sti_exec.cpp\
		  $(MODULES)/lc3/exec/and_exec.cpp\
		  $(MODULES)/lc3/exec/not_exec.cpp\
		  $(MODULES)/lc3/exec/jmp_exec.cpp\
		  $(MODULES)/lc3/exec/jsr_exec.cpp\
		  $(MODULES)/lc3/program_loader.cpp\



OBJECTS = $(SOURCES:.cpp=.o)
TARGET = utest

all : $(TARGET)

$(TARGET) : $(OBJECTS)

check : $(TARGET)
	./$(TARGET)

DEMO = lc3_demo

$(DEMO) : $(OBJECTS)

demo : $(DEMO)
	./$(DEMO)


clean :
	@$(RM) $(TARGET) $(OBJECTS) $(DEMO)

.PHONY : all clean check demo
