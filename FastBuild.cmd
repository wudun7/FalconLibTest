@set SLND=%~dp0
@if not exist "%SLND%Build\Bins\AMD64" md "%SLND%Build\Bins\AMD64"
@if not exist "%SLND%Build\Objs\FalconLibTest\AMD64" md "%SLND%Build\Objs\FalconLibTest\AMD64"

@echo building x64

:x64
@cd /d "%SLND%FalconLibTest"
@NMAKE /NOLOGO PLATFORM=x64 PROJ=FalconLibTest
@cd /d "%SLND%"
