# Generic
EXTBIN     = .exe
EXTLIB     = .lib
EXTDLL     = .dll
EXTPDB     = .pdb
OBJDIR     = obj/win-x64-$(MODE)
LIBDIR     = lib/win-x64
BINDIR     = bin/win-x64
DISTDIR    = ../../dist/win-10
TARGET     = x86_64-pc-windows-msvc
CPUFLAGS   = -march=x86-64-v2 -mtune=generic -mpclmul
DEFINES    = -DWIN32 -DWIN64 -D_MT
INCLUDES   = 
CXX        = clang++
CXXFLAGS   = -target $(TARGET) -static
CC         = clang
CFLAGS     = -target $(TARGET) -static
AR         = llvm-ar
ARFLAGS    = rcs
STRIP      = llvm-strip
STRIPFLAGS = --strip-all
LINK       = $(CXX)
LINKFLAGS  = -target $(TARGET) -fuse-ld=lld -Xlinker /MACHINE:X64
LINKPATH   = -L$(LIBDIR) -L$(PLATDIR)/../../../prebuilt/win/x64
LINKLIBS   = 

# MSVC Resource Compiler
RC         = llvm-rc
RCFLAGS    = -L0x0409 -NOLOGO

# Debug vs. Release
ifeq ($(MODE),release)
DEFINES   := $(DEFINES) -DNDEBUG
CXXFLAGS  := $(CXXFLAGS) -flto=thin -O3 -g -ffunction-sections -fdata-sections
CFLAGS    := $(CFLAGS) -flto=thin -O3 -g -ffunction-sections -fdata-sections
LINKFLAGS := $(LINKFLAGS) -flto=thin -O3 -g -o optimized.bc -RELEASE \
             -Xlinker /OPT:ref \
             -Xlinker /OPT:icf \
             -Xlinker /DEBUG:FULL \
             -Xlinker /MANIFEST:EMBED
LINKLIBS  := $(LINKLIBS) -llibcmt.lib
else
DEFINES   := $(DEFINES) -D_DEBUG
CXXFLAGS  := $(CXXFLAGS) -Og -g3
CFLAGS    := $(CFLAGS) -Og -g3
LINKFLAGS := $(LINKFLAGS) -g3
LINKLIBS  := $(LINKLIBS) -llibcmtd.lib -lDbgHelp.lib
endif

# AddressSanitizer build, opt in with ASAN=1. Diagnostics only, never for a shipped
# binary. Thin LTO is dropped so the sanitizer sees each translation unit as written,
# and frame pointers are kept so the reported stacks are usable.
ifeq ($(ASAN),1)
CXXFLAGS  := $(filter-out -flto=thin,$(CXXFLAGS)) -fsanitize=address -fno-omit-frame-pointer
CFLAGS    := $(filter-out -flto=thin,$(CFLAGS)) -fsanitize=address -fno-omit-frame-pointer
LINKFLAGS := $(filter-out -flto=thin,$(LINKFLAGS)) -fsanitize=address
endif
