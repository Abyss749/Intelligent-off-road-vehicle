################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/FATFS/src/diskio.c \
../libraries/FATFS/src/ff.c 

COMPILED_SRCS += \
libraries/FATFS/src/diskio.src \
libraries/FATFS/src/ff.src 

C_DEPS += \
libraries/FATFS/src/diskio.d \
libraries/FATFS/src/ff.d 

OBJS += \
libraries/FATFS/src/diskio.o \
libraries/FATFS/src/ff.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/FATFS/src/diskio.src: ../libraries/FATFS/src/diskio.c libraries/FATFS/src/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/FATFS/src/diskio.o: libraries/FATFS/src/diskio.src libraries/FATFS/src/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/FATFS/src/ff.src: ../libraries/FATFS/src/ff.c libraries/FATFS/src/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/FATFS/src/ff.o: libraries/FATFS/src/ff.src libraries/FATFS/src/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-FATFS-2f-src

clean-libraries-2f-FATFS-2f-src:
	-$(RM) libraries/FATFS/src/diskio.d libraries/FATFS/src/diskio.o libraries/FATFS/src/diskio.src libraries/FATFS/src/ff.d libraries/FATFS/src/ff.o libraries/FATFS/src/ff.src

.PHONY: clean-libraries-2f-FATFS-2f-src

