################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/BSP/BMI088.c \
../libraries/BSP/Beep.c \
../libraries/BSP/GPS.c \
../libraries/BSP/HMC5883.c \
../libraries/BSP/SD_SPI.c \
../libraries/BSP/SI24R1.c \
../libraries/BSP/TOF.c \
../libraries/BSP/VOFA.c \
../libraries/BSP/boardinit.c \
../libraries/BSP/display.c \
../libraries/BSP/encoder.c \
../libraries/BSP/interation.c \
../libraries/BSP/key.c \
../libraries/BSP/pwm.c \
../libraries/BSP/uart.c 

COMPILED_SRCS += \
libraries/BSP/BMI088.src \
libraries/BSP/Beep.src \
libraries/BSP/GPS.src \
libraries/BSP/HMC5883.src \
libraries/BSP/SD_SPI.src \
libraries/BSP/SI24R1.src \
libraries/BSP/TOF.src \
libraries/BSP/VOFA.src \
libraries/BSP/boardinit.src \
libraries/BSP/display.src \
libraries/BSP/encoder.src \
libraries/BSP/interation.src \
libraries/BSP/key.src \
libraries/BSP/pwm.src \
libraries/BSP/uart.src 

C_DEPS += \
libraries/BSP/BMI088.d \
libraries/BSP/Beep.d \
libraries/BSP/GPS.d \
libraries/BSP/HMC5883.d \
libraries/BSP/SD_SPI.d \
libraries/BSP/SI24R1.d \
libraries/BSP/TOF.d \
libraries/BSP/VOFA.d \
libraries/BSP/boardinit.d \
libraries/BSP/display.d \
libraries/BSP/encoder.d \
libraries/BSP/interation.d \
libraries/BSP/key.d \
libraries/BSP/pwm.d \
libraries/BSP/uart.d 

OBJS += \
libraries/BSP/BMI088.o \
libraries/BSP/Beep.o \
libraries/BSP/GPS.o \
libraries/BSP/HMC5883.o \
libraries/BSP/SD_SPI.o \
libraries/BSP/SI24R1.o \
libraries/BSP/TOF.o \
libraries/BSP/VOFA.o \
libraries/BSP/boardinit.o \
libraries/BSP/display.o \
libraries/BSP/encoder.o \
libraries/BSP/interation.o \
libraries/BSP/key.o \
libraries/BSP/pwm.o \
libraries/BSP/uart.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/BSP/BMI088.src: ../libraries/BSP/BMI088.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/BMI088.o: libraries/BSP/BMI088.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/Beep.src: ../libraries/BSP/Beep.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/Beep.o: libraries/BSP/Beep.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/GPS.src: ../libraries/BSP/GPS.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/GPS.o: libraries/BSP/GPS.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/HMC5883.src: ../libraries/BSP/HMC5883.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/HMC5883.o: libraries/BSP/HMC5883.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/SD_SPI.src: ../libraries/BSP/SD_SPI.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/SD_SPI.o: libraries/BSP/SD_SPI.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/SI24R1.src: ../libraries/BSP/SI24R1.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/SI24R1.o: libraries/BSP/SI24R1.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/TOF.src: ../libraries/BSP/TOF.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/TOF.o: libraries/BSP/TOF.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/VOFA.src: ../libraries/BSP/VOFA.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/VOFA.o: libraries/BSP/VOFA.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/boardinit.src: ../libraries/BSP/boardinit.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/boardinit.o: libraries/BSP/boardinit.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/display.src: ../libraries/BSP/display.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/display.o: libraries/BSP/display.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/encoder.src: ../libraries/BSP/encoder.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/encoder.o: libraries/BSP/encoder.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/interation.src: ../libraries/BSP/interation.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/interation.o: libraries/BSP/interation.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/key.src: ../libraries/BSP/key.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/key.o: libraries/BSP/key.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/pwm.src: ../libraries/BSP/pwm.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/pwm.o: libraries/BSP/pwm.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/BSP/uart.src: ../libraries/BSP/uart.c libraries/BSP/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/BSP/uart.o: libraries/BSP/uart.src libraries/BSP/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-BSP

clean-libraries-2f-BSP:
	-$(RM) libraries/BSP/BMI088.d libraries/BSP/BMI088.o libraries/BSP/BMI088.src libraries/BSP/Beep.d libraries/BSP/Beep.o libraries/BSP/Beep.src libraries/BSP/GPS.d libraries/BSP/GPS.o libraries/BSP/GPS.src libraries/BSP/HMC5883.d libraries/BSP/HMC5883.o libraries/BSP/HMC5883.src libraries/BSP/SD_SPI.d libraries/BSP/SD_SPI.o libraries/BSP/SD_SPI.src libraries/BSP/SI24R1.d libraries/BSP/SI24R1.o libraries/BSP/SI24R1.src libraries/BSP/TOF.d libraries/BSP/TOF.o libraries/BSP/TOF.src libraries/BSP/VOFA.d libraries/BSP/VOFA.o libraries/BSP/VOFA.src libraries/BSP/boardinit.d libraries/BSP/boardinit.o libraries/BSP/boardinit.src libraries/BSP/display.d libraries/BSP/display.o libraries/BSP/display.src libraries/BSP/encoder.d libraries/BSP/encoder.o libraries/BSP/encoder.src libraries/BSP/interation.d libraries/BSP/interation.o libraries/BSP/interation.src libraries/BSP/key.d libraries/BSP/key.o libraries/BSP/key.src libraries/BSP/pwm.d libraries/BSP/pwm.o libraries/BSP/pwm.src libraries/BSP/uart.d libraries/BSP/uart.o libraries/BSP/uart.src

.PHONY: clean-libraries-2f-BSP

