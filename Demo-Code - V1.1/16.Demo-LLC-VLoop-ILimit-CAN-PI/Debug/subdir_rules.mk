################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
CANcom.obj: ../CANcom.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="CANcom.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

Function.obj: ../Function.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="Function.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

ISR1.obj: ../ISR1.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="ISR1.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

ISR2.obj: ../ISR2.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="ISR2.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

SCIcom.obj: ../SCIcom.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="SCIcom.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

main.obj: ../main.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/16.Demo-LLC-VLoop-ILimit-CAN-PI/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="main.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '


