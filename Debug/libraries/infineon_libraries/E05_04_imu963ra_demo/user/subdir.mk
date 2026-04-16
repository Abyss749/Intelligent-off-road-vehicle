################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.c \
../libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.c 

COMPILED_SRCS += \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.src \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.src 

C_DEPS += \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.d \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.d 

OBJS += \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.o \
libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.c libraries/infineon_libraries/E05_04_imu963ra_demo/user/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.o: libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.src libraries/infineon_libraries/E05_04_imu963ra_demo/user/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.c libraries/infineon_libraries/E05_04_imu963ra_demo/user/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.o: libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.src libraries/infineon_libraries/E05_04_imu963ra_demo/user/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.src: ../libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.c libraries/infineon_libraries/E05_04_imu963ra_demo/user/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/AURIX/workplace1/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.o: libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.src libraries/infineon_libraries/E05_04_imu963ra_demo/user/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-infineon_libraries-2f-E05_04_imu963ra_demo-2f-user

clean-libraries-2f-infineon_libraries-2f-E05_04_imu963ra_demo-2f-user:
	-$(RM) libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.d libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.o libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu0_main.src libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.d libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.o libraries/infineon_libraries/E05_04_imu963ra_demo/user/cpu1_main.src libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.d libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.o libraries/infineon_libraries/E05_04_imu963ra_demo/user/isr.src

.PHONY: clean-libraries-2f-infineon_libraries-2f-E05_04_imu963ra_demo-2f-user

