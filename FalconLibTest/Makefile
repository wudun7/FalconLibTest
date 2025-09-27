
!if "$(PLATFORM)" == "x86"
ARCTARG = I386
!else if "$(PLATFORM)" == "x64"
ARCTARG = AMD64
!endif

LABS=..\..\..
BIND = $(SLND)Build\Bins\$(ARCTARG)
PROJD = $(SLND)$(PROJ)
PROJTARG = $(BIND)\$(PROJ)

#换成自己本机路径
KM_PATH = "D:\Windows Kits\10\Include\10.0.19041.0\km"

!if "$(PLATFORM)" == "x86"
LIBDIR = "D:\Windows Kits\10\Lib\10.0.19041.0\km\x86"
!else if "$(PLATFORM)" == "x64"
LIBDIR = "D:\Windows Kits\10\Lib\10.0.19041.0\km\x64"
!endif

BUILD: $(PROJTARG).sys

OBJD = $(SLND)Build\Objs\$(PROJ)

PROJENTRY = GsDriverEntry
PROJLOPTS = /SUBSYSTEM:NATIVE /ENTRY:$(PROJENTRY)


OBJS = \
    $(OBJD)\main.obj \


INCS = \
    /I$(PROJD) \
    /I$(SLND)\Include\
    /I$(KM_PATH)\


COPTS = /Z7 /Zl /Zp8 /Gy /W3 /WX /GR- /GF /GS /EHs-c- /Gs12288
DEFS = /DUNICODE /D_UNICODE /D_WIN64 /D_AMD64_ /DAMD64 /DCONDITION_HANDLING=1 /DNT_INST=0 /DWIN32=100 /D_NT1X_=100 /DWINNT=1 /D_NTSYSTEM_ /DNT_SMT /DNTOS_KERNEL_RUNTIME=1 /D_NTDRIVER_ /DNOMINILIB
CC = cl.exe /nologo
CFLAGS = $(COPTS) $(INCS) /Fo$(OBJD)\ $(DEFS)

              
LINKLIBPATH = \
    /LIBPATH:$(SLND)\Lib\$(ARCTARG) \
    /LIBPATH:$(LIBDIR) \

LINKIGNORE = /IGNORE:4087,4001,4010,4037,4039,4065,4070,4078,4087,4089,4221,4198

CAPSTONE = \
    capstone\AArch64BaseInfo.obj \
    capstone\AArch64Disassembler.obj \
    capstone\AArch64InstPrinter.obj \
    capstone\AArch64Mapping.obj \
    capstone\AArch64Module.obj \
    capstone\ARMDisassembler.obj \
    capstone\ARMInstPrinter.obj \
    capstone\ARMMapping.obj \
    capstone\ARMModule.obj \
    capstone\cs.obj \
    capstone\M68KDisassembler.obj \
    capstone\M68KInstPrinter.obj \
    capstone\M68KModule.obj \
    capstone\MCInst.obj \
    capstone\MCInstrDesc.obj \
    capstone\MCRegisterInfo.obj \
    capstone\MipsDisassembler.obj \
    capstone\MipsInstPrinter.obj \
    capstone\MipsMapping.obj \
    capstone\MipsModule.obj \
    capstone\PPCDisassembler.obj \
    capstone\PPCInstPrinter.obj \
    capstone\PPCMapping.obj \
    capstone\PPCModule.obj \
    capstone\SparcDisassembler.obj \
    capstone\SparcInstPrinter.obj \
    capstone\SparcMapping.obj \
    capstone\SparcModule.obj \
    capstone\SStream.obj \
    capstone\SystemZDisassembler.obj \
    capstone\SystemZInstPrinter.obj \
    capstone\SystemZMapping.obj \
    capstone\SystemZMCTargetDesc.obj \
    capstone\SystemZModule.obj \
    capstone\utils.obj \
    capstone\winkernel_mm.obj \
    capstone\X86ATTInstPrinter.obj \
    capstone\X86Disassembler.obj \
    capstone\X86DisassemblerDecoder.obj \
    capstone\X86IntelInstPrinter.obj \
    capstone\X86Mapping.obj \
    capstone\X86Module.obj \
    capstone\XCoreDisassembler.obj \
    capstone\XCoreInstPrinter.obj \
    capstone\XCoreMapping.obj \
    capstone\XCoreModule.obj

BUILDLIBS = ntoskrnl.lib bufferoverflowk.lib libcntpr.lib Falcon.lib $(CAPSTONE)

LINK = link.exe /nologo
LINKFLAGS = $(LINKIGNORE) /WX /NODEFAULTLIB /machine:$(PLATFORM) /debug /debugtype:cv,fixup

LINKPROJNAMES = /out:$(PROJTARG).sys /map:$(PROJTARG).map /pdb:$(PROJTARG).pdb

$(PROJTARG).sys: $(OBJS)
    @$(LINK) $(LINKFLAGS) $(PROJLOPTS) $(LINKPROJNAMES) $** $(LINKLIBPATH) $(BUILDLIBS)


# C files
.c{$(OBJD)\}.obj::
    @$(CC) $(CFLAGS) /c $<

CLEAN:
    @if exist $(OBJD)\*.res del /F /Q $(OBJD)\*.res
    @if exist $(OBJD)\*.obj del /F /Q $(OBJD)\*.obj
    @if exist $(PROJTARG).exe del /F /Q $(PROJTARG).exe
    @if exist $(PROJTARG).sys del /F /Q $(PROJTARG).sys
    @if exist $(PROJTARG).dll del /F /Q $(PROJTARG).dll
    @if exist $(PROJTARG).lib del /F /Q $(PROJTARG).lib
    @if exist $(PROJTARG).simg del /F /Q $(PROJTARG).simg
    @if exist $(PROJTARG).exp del /F /Q $(PROJTARG).exp
    @if exist $(PROJTARG).map del /F /Q $(PROJTARG).map
    @if exist $(PROJTARG).pdb del /F /Q $(PROJTARG).pdb

REBUILD: CLEAN BUILD