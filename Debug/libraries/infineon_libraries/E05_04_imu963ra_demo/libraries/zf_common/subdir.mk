################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.c 

COMPILED_SRCS += \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.src 

C_DEPS += \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.d 

OBJS += \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.c libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.o: libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.c libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.o: libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.c libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.o: libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.c libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.o: libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.c libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.o: libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.c libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.o: libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-infineon_libraries-2f-E05_04_imu963ra_demo-2f-libraries-2f-zf_common

clean-libraries-2f-infineon_libraries-2f-E05_04_imu963ra_demo-2f-libraries-2f-zf_common:
	-$(RM) libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.d libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.o libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_clock.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.d libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.o libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_debug.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.d libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.o libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_fifo.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.d libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.o libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_font.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.d libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.o libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_function.src libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.d libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.o libraries/infineon_libraries/E05_04_imu963ra_demo/libraries/zf_common/zf_common_interrupt.src

.PHONY: clean-libraries-2f-infineon_libraries-2f-E05_04_imu963ra_demo-2f-libraries-2f-zf_common

