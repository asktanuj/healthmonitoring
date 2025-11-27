################################################################################
# Automatically-generated file. Do not edit!
################################################################################

RM := rm -rf

# All of the sources participating in the build are defined here
C_UPPER_SRCS := 
CXX_SRCS := 
C++_SRCS := 
OBJ_SRCS := 
CC_SRCS := 
ASM_SRCS := 
CPP_SRCS := 
C_SRCS := 
O_SRCS := 
S_UPPER_SRCS := 
CC_DEPS := 
C++_DEPS := 
EXECUTABLES := 
C_UPPER_DEPS := 
CXX_DEPS := 
OBJS := 
CPP_DEPS := 
C_DEPS := 

OPT_FLAGS = -fsigned-char		\
	-fno-omit-frame-pointer		\
	-fvar-tracking-assignments	\
	-fdiagnostics-show-option	\
	-frecord-gcc-switches		\
	-fdiagnostics-color=auto

OPTIMIZE := -O3
EXTRA_CFLAGS := 

WARNINGS = ${WERROR}		        \
	-Wstrict-prototypes		        \
	-Wextra				            \
	-Wno-sign-compare		        \
	-Wno-pointer-sign		        \
	-Wno-error=maybe-uninitialized	\
	-Wno-error=clobbered

#CFLAGS = $(WARNINGS) -rdynamic $(OPTIMIZE_FLAGS) $(OPT_FLAGS) $(EXTRA_CFLAGS)
CFLAGS :=

#LINKER_FLAGS = -rdynamic $(OPT_FLAGS)
LINKER_FLAGS :=

DEFINES :=

#CPP_SRCS += $(sort $(wildcard *.cpp))

C_SRCS += $(sort $(wildcard *.c))

OBJS = $(patsubst %.c,%.o,$(C_SRCS))
DEPS = $(patsubst %.o,%.d,$(OBJS))
INCLUDES := -I /usr/include/mysql -I .

%.o: %.c
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C Compiler'
	gcc $(OPTIMIZE) $(INCLUDES) -g3 $(CFLAGS) -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

USER_OBJS :=
LIBS := -lrt -lwiringPi `mysql_config --cflags --libs`

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all: pulseOximeter

# Tool invocations
pulseOximeter: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: GCC Linker'
	gcc  $(LINKER_FLAGS) -o "pulseOximeter" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(CC_DEPS)$(EXECUTABLES)$(C_UPPER_DEPS)$(OBJS)$(C_DEPS) pulseOximeter
	-@echo ' '

.PHONY: all clean dependents
.SECONDARY: