################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/ImageProcessing/ImageProcessing.c 

COMPILED_SRCS += \
./libraries/ImageProcessing/ImageProcessing.src 

C_DEPS += \
./libraries/ImageProcessing/ImageProcessing.d 

OBJS += \
./libraries/ImageProcessing/ImageProcessing.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/ImageProcessing/%.src: ../libraries/ImageProcessing/%.c libraries/ImageProcessing/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: TASKING C/C++ Compiler'
	cctc -cs --dep-file="$(basename $@).d" --misrac-version=2004 -D__CPU__=tc26xb "-fC:/Users/13687/AURIX-v1.9.4-workspace/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<" && \
	if [ -f "$(basename $@).d" ]; then sed.exe -r  -e 's/\b(.+\.o)\b/libraries\/ImageProcessing\/\1/g' -e 's/\\/\//g' -e 's/\/\//\//g' -e 's/"//g' -e 's/([a-zA-Z]:\/)/\L\1/g' -e 's/\d32:/@TARGET_DELIMITER@/g; s/\\\d32/@ESCAPED_SPACE@/g; s/\d32/\\\d32/g; s/@ESCAPED_SPACE@/\\\d32/g; s/@TARGET_DELIMITER@/\d32:/g' "$(basename $@).d" > "$(basename $@).d_sed" && cp "$(basename $@).d_sed" "$(basename $@).d" && rm -f "$(basename $@).d_sed" 2>/dev/null; else echo 'No dependency file to process';fi
	@echo 'Finished building: $<'
	@echo ' '

libraries/ImageProcessing/%.o: ./libraries/ImageProcessing/%.src libraries/ImageProcessing/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: TASKING Assembler'
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-libraries-2f-ImageProcessing

clean-libraries-2f-ImageProcessing:
	-$(RM) ./libraries/ImageProcessing/ImageProcessing.d ./libraries/ImageProcessing/ImageProcessing.o ./libraries/ImageProcessing/ImageProcessing.src

.PHONY: clean-libraries-2f-ImageProcessing

