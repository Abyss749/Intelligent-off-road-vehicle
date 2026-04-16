################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/FATFS/src/option/syscall.c \
../libraries/FATFS/src/option/unicode.c 

COMPILED_SRCS += \
libraries/FATFS/src/option/syscall.src \
libraries/FATFS/src/option/unicode.src 

C_DEPS += \
libraries/FATFS/src/option/syscall.d \
libraries/FATFS/src/option/unicode.d 

OBJS += \
libraries/FATFS/src/option/syscall.o \
libraries/FATFS/src/option/unicode.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/FATFS/src/option/syscall.src: ../libraries/FATFS/src/option/syscall.c libraries/FATFS/src/option/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/FATFS/src/option/syscall.o: libraries/FATFS/src/option/syscall.src libraries/FATFS/src/option/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/FATFS/src/option/unicode.src: ../libraries/FATFS/src/option/unicode.c libraries/FATFS/src/option/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/FATFS/src/option/unicode.o: libraries/FATFS/src/option/unicode.src libraries/FATFS/src/option/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-FATFS-2f-src-2f-option

clean-libraries-2f-FATFS-2f-src-2f-option:
	-$(RM) libraries/FATFS/src/option/syscall.d libraries/FATFS/src/option/syscall.o libraries/FATFS/src/option/syscall.src libraries/FATFS/src/option/unicode.d libraries/FATFS/src/option/unicode.o libraries/FATFS/src/option/unicode.src

.PHONY: clean-libraries-2f-FATFS-2f-src-2f-option

