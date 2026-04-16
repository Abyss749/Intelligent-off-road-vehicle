################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libraries/LiteCV/src/bmp.c \
../libraries/LiteCV/src/jpeg.c \
../libraries/LiteCV/src/li_canny.c \
../libraries/LiteCV/src/li_conv.c \
../libraries/LiteCV/src/li_convert.c \
../libraries/LiteCV/src/li_hist.c \
../libraries/LiteCV/src/li_hough.c \
../libraries/LiteCV/src/li_image.c \
../libraries/LiteCV/src/li_image_proc.c \
../libraries/LiteCV/src/li_painter.c \
../libraries/LiteCV/src/li_smooth.c \
../libraries/LiteCV/src/png.c 

COMPILED_SRCS += \
./libraries/LiteCV/src/bmp.src \
./libraries/LiteCV/src/jpeg.src \
./libraries/LiteCV/src/li_canny.src \
./libraries/LiteCV/src/li_conv.src \
./libraries/LiteCV/src/li_convert.src \
./libraries/LiteCV/src/li_hist.src \
./libraries/LiteCV/src/li_hough.src \
./libraries/LiteCV/src/li_image.src \
./libraries/LiteCV/src/li_image_proc.src \
./libraries/LiteCV/src/li_painter.src \
./libraries/LiteCV/src/li_smooth.src \
./libraries/LiteCV/src/png.src 

C_DEPS += \
./libraries/LiteCV/src/bmp.d \
./libraries/LiteCV/src/jpeg.d \
./libraries/LiteCV/src/li_canny.d \
./libraries/LiteCV/src/li_conv.d \
./libraries/LiteCV/src/li_convert.d \
./libraries/LiteCV/src/li_hist.d \
./libraries/LiteCV/src/li_hough.d \
./libraries/LiteCV/src/li_image.d \
./libraries/LiteCV/src/li_image_proc.d \
./libraries/LiteCV/src/li_painter.d \
./libraries/LiteCV/src/li_smooth.d \
./libraries/LiteCV/src/png.d 

OBJS += \
./libraries/LiteCV/src/bmp.o \
./libraries/LiteCV/src/jpeg.o \
./libraries/LiteCV/src/li_canny.o \
./libraries/LiteCV/src/li_conv.o \
./libraries/LiteCV/src/li_convert.o \
./libraries/LiteCV/src/li_hist.o \
./libraries/LiteCV/src/li_hough.o \
./libraries/LiteCV/src/li_image.o \
./libraries/LiteCV/src/li_image_proc.o \
./libraries/LiteCV/src/li_painter.o \
./libraries/LiteCV/src/li_smooth.o \
./libraries/LiteCV/src/png.o 


# Each subdirectory must supply rules for building sources it contributes
libraries/LiteCV/src/%.src: ../libraries/LiteCV/src/%.c libraries/LiteCV/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: TASKING C/C++ Compiler'
	cctc -cs --dep-file="$(basename $@).d" --misrac-version=2004 -D__CPU__=tc26xb "-fC:/Users/13687/AURIX-v1.9.4-workspace/OffRoadProject_AutoRecord/Debug/TASKING_C_C___Compiler-Include_paths.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=1 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<" && \
	if [ -f "$(basename $@).d" ]; then sed.exe -r  -e 's/\b(.+\.o)\b/libraries\/LiteCV\/src\/\1/g' -e 's/\\/\//g' -e 's/\/\//\//g' -e 's/"//g' -e 's/([a-zA-Z]:\/)/\L\1/g' -e 's/\d32:/@TARGET_DELIMITER@/g; s/\\\d32/@ESCAPED_SPACE@/g; s/\d32/\\\d32/g; s/@ESCAPED_SPACE@/\\\d32/g; s/@TARGET_DELIMITER@/\d32:/g' "$(basename $@).d" > "$(basename $@).d_sed" && cp "$(basename $@).d_sed" "$(basename $@).d" && rm -f "$(basename $@).d_sed" 2>/dev/null; else echo 'No dependency file to process';fi
	@echo 'Finished building: $<'
	@echo ' '

libraries/LiteCV/src/%.o: ./libraries/LiteCV/src/%.src libraries/LiteCV/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: TASKING Assembler'
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-libraries-2f-LiteCV-2f-src

clean-libraries-2f-LiteCV-2f-src:
	-$(RM) ./libraries/LiteCV/src/bmp.d ./libraries/LiteCV/src/bmp.o ./libraries/LiteCV/src/bmp.src ./libraries/LiteCV/src/jpeg.d ./libraries/LiteCV/src/jpeg.o ./libraries/LiteCV/src/jpeg.src ./libraries/LiteCV/src/li_canny.d ./libraries/LiteCV/src/li_canny.o ./libraries/LiteCV/src/li_canny.src ./libraries/LiteCV/src/li_conv.d ./libraries/LiteCV/src/li_conv.o ./libraries/LiteCV/src/li_conv.src ./libraries/LiteCV/src/li_convert.d ./libraries/LiteCV/src/li_convert.o ./libraries/LiteCV/src/li_convert.src ./libraries/LiteCV/src/li_hist.d ./libraries/LiteCV/src/li_hist.o ./libraries/LiteCV/src/li_hist.src ./libraries/LiteCV/src/li_hough.d ./libraries/LiteCV/src/li_hough.o ./libraries/LiteCV/src/li_hough.src ./libraries/LiteCV/src/li_image.d ./libraries/LiteCV/src/li_image.o ./libraries/LiteCV/src/li_image.src ./libraries/LiteCV/src/li_image_proc.d ./libraries/LiteCV/src/li_image_proc.o ./libraries/LiteCV/src/li_image_proc.src ./libraries/LiteCV/src/li_painter.d ./libraries/LiteCV/src/li_painter.o ./libraries/LiteCV/src/li_painter.src ./libraries/LiteCV/src/li_smooth.d ./libraries/LiteCV/src/li_smooth.o ./libraries/LiteCV/src/li_smooth.src ./libraries/LiteCV/src/png.d ./libraries/LiteCV/src/png.o ./libraries/LiteCV/src/png.src

.PHONY: clean-libraries-2f-LiteCV-2f-src

