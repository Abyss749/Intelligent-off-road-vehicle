################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/FATFS/exfuns/exfuns.c \
../libraries/FATFS/exfuns/fattester.c 

COMPILED_SRCS += \
libraries/FATFS/exfuns/exfuns.src \
libraries/FATFS/exfuns/fattester.src 

C_DEPS += \
libraries/FATFS/exfuns/exfuns.d \
libraries/FATFS/exfuns/fattester.d 

OBJS += \
libraries/FATFS/exfuns/exfuns.o \
libraries/FATFS/exfuns/fattester.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/FATFS/exfuns/exfuns.src: ../libraries/FATFS/exfuns/exfuns.c libraries/FATFS/exfuns/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/FATFS/exfuns/exfuns.o: libraries/FATFS/exfuns/exfuns.src libraries/FATFS/exfuns/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/FATFS/exfuns/fattester.src: ../libraries/FATFS/exfuns/fattester.c libraries/FATFS/exfuns/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/FATFS/exfuns/fattester.o: libraries/FATFS/exfuns/fattester.src libraries/FATFS/exfuns/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-FATFS-2f-exfuns

clean-libraries-2f-FATFS-2f-exfuns:
	-$(RM) libraries/FATFS/exfuns/exfuns.d libraries/FATFS/exfuns/exfuns.o libraries/FATFS/exfuns/exfuns.src libraries/FATFS/exfuns/fattester.d libraries/FATFS/exfuns/fattester.o libraries/FATFS/exfuns/fattester.src

.PHONY: clean-libraries-2f-FATFS-2f-exfuns

