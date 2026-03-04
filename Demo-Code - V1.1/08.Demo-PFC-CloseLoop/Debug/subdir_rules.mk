################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
Interrupt1kHz.obj: ../Interrupt1kHz.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_headers/include" -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="Interrupt1kHz.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

Interrupt200Hz.obj: ../Interrupt200Hz.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_headers/include" -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="Interrupt200Hz.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

InterruptADC.obj: ../InterruptADC.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_headers/include" -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="InterruptADC.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

SCIcom.obj: ../SCIcom.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_headers/include" -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="SCIcom.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '

main.obj: ../main.c $(GEN_OPTS) | $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccsv7/tools/compiler/ti-cgt-c2000_16.9.3.LTS/bin/cl2000" -v28 -ml -mt -Ooff --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_common/include" --include_path="E:/20211203X/LPD04810/02.BCode/Demo-Code/08.Demo-PFC-CloseLoop/DSP2803x_headers/include" -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="main.d" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '


