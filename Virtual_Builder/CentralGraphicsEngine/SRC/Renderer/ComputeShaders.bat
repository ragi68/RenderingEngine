@echo off
REM ===== CONFIGURE PATHS =====
SET SCRIPT_DIR=%~dp0
echo %SCRIPT_DIR%

SET SHADER_DIR=%~dp0Shaders
SET OUT_DIR=%~dp0Compiled_Shaders

echo %SHADER_DIR%
echo %OUT_DIR%
echo ...

REM ===== CREATE OUTPUT FOLDER IF MISSING =====
if not exist "%OUT_DIR%" mkdir "%OUT_DIR%"

REM ===== LOOP THROUGH SHADERS BY TYPE =====
for %%f in (%SHADER_DIR%\*.vert) do (
    echo Compiling %%~nxf
    C:\VulkanSDK\1.3.296.0\Bin\glSlangValidator.exe -V "%%f" -o "%OUT_DIR%\%%~nf_vert.spv"
)

for %%f in (%SHADER_DIR%\*.frag) do (
	echo Compiling %%~nxf
	C:\VulkanSDK\1.3.296.0\Bin\glSlangValidator.exe -V "%%f" -o "%OUT_DIR%\%%~nf_frag.spv"
)

for %%f in (%SHADER_DIR%\*.comp) do (
	echo Compiling %%~nxf
	C:\VulkanSDK\1.3.296.0\Bin\glSlangValidator.exe -V "%%f" -o "%OUT_DIR%\%%~nf_comp.spv"
)

echo Shader compilation done.
pause