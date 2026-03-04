################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
ISR1.obj: ../ISR1.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="D:/20211110/LPD04810/02.BCode/Demo-Code/04.Demo-TIMER/DSP2803x_common/include" --include_path="D:/20211110/LPD04810/02.BCode/Demo-Code/04.Demo-TIMER/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="ISR1.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

ISR2.obj: ../ISR2.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="D:/20211110/LPD04810/02.BCode/Demo-Code/04.Demo-TIMER/DSP2803x_common/include" --include_path="D:/20211110/LPD04810/02.BCode/Demo-Code/04.Demo-TIMER/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="ISR2.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

main.obj: ../main.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --opt_for_speed=2 --include_path="D:/20211110/LPD04810/02.BCode/Demo-Code/04.Demo-TIMER/DSP2803x_common/include" --include_path="D:/20211110/LPD04810/02.BCode/Demo-Code/04.Demo-TIMER/DSP2803x_headers/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="main.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '


