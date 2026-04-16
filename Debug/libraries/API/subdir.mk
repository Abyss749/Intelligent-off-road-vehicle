################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/API/Auto_RecordPoint.c \
../libraries/API/Flash_Data_Function.c \
../libraries/API/Kalman.c \
../libraries/API/MahonyAHRS.c \
../libraries/API/Math_Function.c \
../libraries/API/My_Math.c \
../libraries/API/Type_Function.c \
../libraries/API/cam_preprocess.c \
../libraries/API/control.c \
../libraries/API/delay.c \
../libraries/API/filter.c \
../libraries/API/fuzzyPID.c \
../libraries/API/gyro.c \
../libraries/API/image.c \
../libraries/API/motionplanning.c \
../libraries/API/pid.c \
../libraries/API/quater.c \
../libraries/API/state.c 

COMPILED_SRCS += \
libraries/API/Auto_RecordPoint.src \
libraries/API/Flash_Data_Function.src \
libraries/API/Kalman.src \
libraries/API/MahonyAHRS.src \
libraries/API/Math_Function.src \
libraries/API/My_Math.src \
libraries/API/Type_Function.src \
libraries/API/cam_preprocess.src \
libraries/API/control.src \
libraries/API/delay.src \
libraries/API/filter.src \
libraries/API/fuzzyPID.src \
libraries/API/gyro.src \
libraries/API/image.src \
libraries/API/motionplanning.src \
libraries/API/pid.src \
libraries/API/quater.src \
libraries/API/state.src 

C_DEPS += \
libraries/API/Auto_RecordPoint.d \
libraries/API/Flash_Data_Function.d \
libraries/API/Kalman.d \
libraries/API/MahonyAHRS.d \
libraries/API/Math_Function.d \
libraries/API/My_Math.d \
libraries/API/Type_Function.d \
libraries/API/cam_preprocess.d \
libraries/API/control.d \
libraries/API/delay.d \
libraries/API/filter.d \
libraries/API/fuzzyPID.d \
libraries/API/gyro.d \
libraries/API/image.d \
libraries/API/motionplanning.d \
libraries/API/pid.d \
libraries/API/quater.d \
libraries/API/state.d 

OBJS += \
libraries/API/Auto_RecordPoint.o \
libraries/API/Flash_Data_Function.o \
libraries/API/Kalman.o \
libraries/API/MahonyAHRS.o \
libraries/API/Math_Function.o \
libraries/API/My_Math.o \
libraries/API/Type_Function.o \
libraries/API/cam_preprocess.o \
libraries/API/control.o \
libraries/API/delay.o \
libraries/API/filter.o \
libraries/API/fuzzyPID.o \
libraries/API/gyro.o \
libraries/API/image.o \
libraries/API/motionplanning.o \
libraries/API/pid.o \
libraries/API/quater.o \
libraries/API/state.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/API/Auto_RecordPoint.src: ../libraries/API/Auto_RecordPoint.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/Auto_RecordPoint.o: libraries/API/Auto_RecordPoint.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/Flash_Data_Function.src: ../libraries/API/Flash_Data_Function.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/Flash_Data_Function.o: libraries/API/Flash_Data_Function.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/Kalman.src: ../libraries/API/Kalman.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/Kalman.o: libraries/API/Kalman.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/MahonyAHRS.src: ../libraries/API/MahonyAHRS.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/MahonyAHRS.o: libraries/API/MahonyAHRS.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/Math_Function.src: ../libraries/API/Math_Function.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/Math_Function.o: libraries/API/Math_Function.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/My_Math.src: ../libraries/API/My_Math.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/My_Math.o: libraries/API/My_Math.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/Type_Function.src: ../libraries/API/Type_Function.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/Type_Function.o: libraries/API/Type_Function.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/cam_preprocess.src: ../libraries/API/cam_preprocess.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/cam_preprocess.o: libraries/API/cam_preprocess.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/control.src: ../libraries/API/control.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/control.o: libraries/API/control.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/delay.src: ../libraries/API/delay.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/delay.o: libraries/API/delay.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/filter.src: ../libraries/API/filter.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/filter.o: libraries/API/filter.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/fuzzyPID.src: ../libraries/API/fuzzyPID.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/fuzzyPID.o: libraries/API/fuzzyPID.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/gyro.src: ../libraries/API/gyro.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/gyro.o: libraries/API/gyro.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/image.src: ../libraries/API/image.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/image.o: libraries/API/image.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/motionplanning.src: ../libraries/API/motionplanning.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/motionplanning.o: libraries/API/motionplanning.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/pid.src: ../libraries/API/pid.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/pid.o: libraries/API/pid.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/quater.src: ../libraries/API/quater.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/quater.o: libraries/API/quater.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
libraries/API/state.src: ../libraries/API/state.c libraries/API/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/Access/last/OffRoadProject_AutoRecord(18)/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
libraries/API/state.o: libraries/API/state.src libraries/API/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-libraries-2f-API

clean-libraries-2f-API:
	-$(RM) libraries/API/Auto_RecordPoint.d libraries/API/Auto_RecordPoint.o libraries/API/Auto_RecordPoint.src libraries/API/Flash_Data_Function.d libraries/API/Flash_Data_Function.o libraries/API/Flash_Data_Function.src libraries/API/Kalman.d libraries/API/Kalman.o libraries/API/Kalman.src libraries/API/MahonyAHRS.d libraries/API/MahonyAHRS.o libraries/API/MahonyAHRS.src libraries/API/Math_Function.d libraries/API/Math_Function.o libraries/API/Math_Function.src libraries/API/My_Math.d libraries/API/My_Math.o libraries/API/My_Math.src libraries/API/Type_Function.d libraries/API/Type_Function.o libraries/API/Type_Function.src libraries/API/cam_preprocess.d libraries/API/cam_preprocess.o libraries/API/cam_preprocess.src libraries/API/control.d libraries/API/control.o libraries/API/control.src libraries/API/delay.d libraries/API/delay.o libraries/API/delay.src libraries/API/filter.d libraries/API/filter.o libraries/API/filter.src libraries/API/fuzzyPID.d libraries/API/fuzzyPID.o libraries/API/fuzzyPID.src libraries/API/gyro.d libraries/API/gyro.o libraries/API/gyro.src libraries/API/image.d libraries/API/image.o libraries/API/image.src libraries/API/motionplanning.d libraries/API/motionplanning.o libraries/API/motionplanning.src libraries/API/pid.d libraries/API/pid.o libraries/API/pid.src libraries/API/quater.d libraries/API/quater.o libraries/API/quater.src libraries/API/state.d libraries/API/state.o libraries/API/state.src

.PHONY: clean-libraries-2f-API

