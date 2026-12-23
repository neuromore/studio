
include ../../deps/build/make/platforms/detect-host.mk

NAME       = EngineJNI

# Initialize BRANDING early (needed for OBJDIR)
BRANDING_EXPLICIT := $(BRANDING)
ifeq ($(BRANDING),)
BRANDING = neuromore
endif
OUTNAME    = $(NAME)-$(BRANDING)

INCDIR     = ../../deps/include/
SRCDIR     = ../../src/$(NAME)
OBJDIR    := $(OBJDIR)/$(NAME)-$(BRANDING)
LIBDIRDEP  = ../../deps/build/make/$(LIBDIR)
LIBDIRPRE  = ../../deps/prebuilt/$(TARGET_OS)/$(TARGET_ARCH)

################################################################################################

DEFINES   := $(DEFINES) \
             -DUNICODE \
             -DNEUROMORE_ENGINE_CPP_CALLBACK \
             -D_SILENCE_ALL_CXX17_DEPRECATION_WARNINGS
INCLUDES  := $(INCLUDES) \
             -I../../src/Engine \
             -I$(INCDIR) \
             -I$(SRCDIR)
CXXFLAGS  := $(CXXFLAGS) \
             -Wno-unknown-warning-option \
             -Wno-deprecated-declarations \
             -Wno-enum-compare-switch \
             -Wno-format-security \
             -Wno-ignored-attributes \
             -std=c++17
LINKFLAGS := $(LINKFLAGS) -shared
LINKPATH  := $(LINKPATH)
LINKLIBS  := $(LINKLIBS) \
             $(LIBDIRDEP)/stk$(SUFFIX)$(EXTLIB) \
             $(LIBDIRDEP)/brainflow$(SUFFIX)$(EXTLIB) \
             $(LIBDIRDEP)/brainflow-boardcontroller$(SUFFIX)$(EXTLIB) \
             $(LIBDIRDEP)/edflib$(SUFFIX)$(EXTLIB) \
             $(LIBDIRDEP)/oscpack$(SUFFIX)$(EXTLIB) \
             $(LIBDIRDEP)/kissfft$(SUFFIX)$(EXTLIB) \
             $(LIBDIRDEP)/zlib$(SUFFIX)$(EXTLIB) \
             $(LIBDIR)/Engine-$(BRANDING)$(SUFFIX)$(EXTLIB)
OBJS       = neuromoreEngineJni.o main.o
JOBJS      = Java/com/neuromore/engine/ICallback.class \
             Java/com/neuromore/engine/Wrapper.class \
             Java/com/neuromore/engine/enums/EAssetType.class \
             Java/com/neuromore/engine/enums/EDevice.class \
             Java/com/neuromore/engine/enums/EGenericDeviceInputs.class \
             Java/com/neuromore/engine/enums/EMuseInputs.class \
             Java/com/neuromore/engine/enums/EPowerLineFrequencyType.class \
             Java/com/neuromore/engine/enums/ESenseSkinResponseInputs.class \
             Java/com/neuromore/engine/enums/EStatus.class

ifeq ($(TARGET_ARCH),x86)
DEFINES   := $(DEFINES) -DNEUROMORE_ARCHITECTURE_X86
endif

ifeq ($(TARGET_ARCH),x64)
DEFINES   := $(DEFINES) -DNEUROMORE_ARCHITECTURE_X86
endif

ifeq ($(TARGET_ARCH),arm)
DEFINES   := $(DEFINES)
endif

ifeq ($(TARGET_ARCH),arm64)
DEFINES   := $(DEFINES)
endif

ifeq ($(TARGET_OS),win)
DEFINES   := $(DEFINES) \
             -D_CRT_SECURE_NO_WARNINGS \
             -DNEUROMORE_PLATFORM_WINDOWS
INCLUDES  := $(INCLUDES) \
             -I"$(JAVA_HOME)/include" \
             -I"$(JAVA_HOME)/include/win32"
CXXFLAGS  := $(CXXFLAGS)
LINKFLAGS := $(LINKFLAGS) -Xlinker /SUBSYSTEM:CONSOLE -DLL
LINKLIBS  := $(LINKLIBS)
ifeq ($(TARGET_ARCH),x86)
DEFINES   := $(DEFINES) 
endif
ifeq ($(TARGET_ARCH),x64)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm64)
DEFINES   := $(DEFINES)
endif
endif

ifeq ($(TARGET_OS),osx)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_OSX
INCLUDES  := $(INCLUDES) \
             -I"$(JAVA_HOME)/include" \
             -I"$(JAVA_HOME)/include/darwin"
CXXFLAGS  := $(CXXFLAGS)
LINKFLAGS := $(LINKFLAGS)
LINKLIBS  := $(LINKLIBS)
ifeq ($(TARGET_ARCH),x86)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),x64)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm64)
DEFINES   := $(DEFINES)
endif
endif

ifeq ($(TARGET_OS),linux)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_LINUX
INCLUDES  := $(INCLUDES) \
             -I"$(JAVA_HOME)/include" \
             -I"$(JAVA_HOME)/include/linux"
CXXFLAGS  := $(CXXFLAGS)
LINKFLAGS := $(LINKFLAGS)
LINKLIBS  := $(LINKLIBS)
ifeq ($(TARGET_ARCH),x86)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),x64)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm64)
DEFINES   := $(DEFINES)
endif
endif

ifeq ($(TARGET_OS),android)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_ANDROID
CXXFLAGS  := $(CXXFLAGS)
LINKFLAGS := $(LINKFLAGS)
LINKLIBS  := $(LINKLIBS)
ifeq ($(TARGET_ARCH),x86)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),x64)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm64)
DEFINES   := $(DEFINES)
endif
endif

ifeq ($(TARGET_OS),ios)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_IOS
CXXFLAGS  := $(CXXFLAGS)
LINKFLAGS := $(LINKFLAGS)
LINKLIBS  := $(LINKLIBS)
ifeq ($(TARGET_ARCH),x86)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),x64)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm)
DEFINES   := $(DEFINES)
endif
ifeq ($(TARGET_ARCH),arm64)
DEFINES   := $(DEFINES)
endif
endif

OBJS  := $(patsubst %,$(OBJDIR)/%,$(OBJS))
JOBJS := $(patsubst %,$(OBJDIR)/%,$(JOBJS))

$(OBJDIR)/neuromoreEngine.o:
	@echo [CXX] $(OBJDIR)/neuromoreEngine.o
	@$(call mkdir,$(OBJDIR))
	$(CXX) $(CPUFLAGS) $(DEFINES) $(INCLUDES) $(CXXFLAGS) \
	  -c $(SRCDIR)/../Engine/neuromoreEngine.cpp \
	  -o $(OBJDIR)/neuromoreEngine.o

$(OBJDIR)/%.o:
	@echo [CXX] $@
	@$(call mkdir,$(dir $@))
	$(CXX) $(CPUFLAGS) $(DEFINES) $(INCLUDES) $(CXXFLAGS) -c $(@:$(OBJDIR)%.o=$(SRCDIR)%.cpp) -o $@

$(OBJDIR)/%.class:
	@echo [JVC] $@
	@$(call mkdir,$(dir $@))
	$(JAVAC) -sourcepath $(SRCDIR)/Java -d $(OBJDIR)/Java $(@:$(OBJDIR)%.class=$(SRCDIR)%.java)

.DEFAULT_GOAL := build

build: $(OBJDIR)/neuromoreEngine.o $(OBJS) $(JOBJS)
	@echo [LNK] $(LIBDIR)/$(OUTNAME)$(SUFFIX)$(EXTDLL)
	@$(call mkdir,$(LIBDIR))
	$(LINK) $(LINKFLAGS) $(LINKPATH) $(OBJDIR)/neuromoreEngine.o $(OBJS) $(LINKLIBS) -o $(LIBDIR)/$(OUTNAME)$(SUFFIX)$(EXTDLL)
	@echo [JAR] $(LIBDIR)/$(OUTNAME)$(SUFFIX).jar
	$(JAR) cf $(LIBDIR)/$(OUTNAME)$(SUFFIX).jar -C $(OBJDIR)/Java .

clean:
	@echo [CLN] $(NAME)
	-$(call deletefiles,$(OBJDIR),*.o)
	-$(call deletefiles,$(OBJDIR),*.class)
ifeq ($(BRANDING_EXPLICIT),)
	@echo [CLN] All brandings
	-$(call deletefiles,$(LIBDIR),$(NAME)-neuromore$(SUFFIX)$(EXTDLL))
	-$(call deletefiles,$(LIBDIR),$(NAME)-neuromore$(SUFFIX)$(EXTPDB))
	-$(call deletefiles,$(LIBDIR),$(NAME)-neuromore$(SUFFIX).jar)
else
	@echo [CLN] $(BRANDING) branding only
	-$(call deletefiles,$(LIBDIR),$(OUTNAME)$(SUFFIX)$(EXTDLL))
	-$(call deletefiles,$(LIBDIR),$(OUTNAME)$(SUFFIX)$(EXTPDB))
	-$(call deletefiles,$(LIBDIR),$(OUTNAME)$(SUFFIX).jar)
endif
