CPP			= g++
CPPFLAGS	= -I./include -I./external/CastEngine/include -Wextra -Wall -Wpedantic -g -O2

JOLT_DIR	= ./external/CastEngine/external/JoltPhysics
JOLT_DEFINES= -DJPH_OBJECT_LAYER_BITS=16 -DJPH_USE_AVX -DJPH_USE_AVX2 -DJPH_USE_CPU_COMPUTE -DJPH_USE_F16C -DJPH_USE_FMADD -DJPH_USE_LZCNT -DJPH_USE_SSE4_1 -DJPH_USE_SSE4_2 -DJPH_USE_TZCNT -mavx2 -mbmi -mpopcnt -mlzcnt -mf16c -mfma -mfpmath=sse
CPPFLAGS	+= -std=c++17 -I$(JOLT_DIR) $(JOLT_DEFINES)

LINKFLAGS 	= -L./external/CastEngine -l:libCastEngine.a -L$(JOLT_DIR)/Build/mingw -lJolt -pthread
ifeq ($(OS), Windows_NT) # windows link flags
	LINKFLAGS += -L./lib/windows -lSDL2main -lSDL2 -lSDL2_ttf -lSDL2_mixer -lSDL2_image -lopengl32 -lwinmm -lgdi32 -lrpcrt4 -lws2_32 -ldbghelp
else	# linux link flags
	LINKFLAGS += -L/usr/local/lib/ $(shell pkg-config --libs sdl2 SDL2_ttf SDL2_image SDL2_mixer) -lGL -lm
endif

# folder to store .o files
OUT			= build
SRC			= src

CPP_FILES := $(subst src/,$(empty),$(wildcard $(SRC)/*.cpp))
CPPOBJS := \
	$(foreach file,$(CPP_FILES),$(OUT)/$(file:.cpp=.o))

all: TheCaster

$(OUT)/%.o: $(SRC)/%.cpp
	$(CPP) -Wall -g $(CPPFLAGS) -c $< -o $@

TheCaster: $(CPPOBJS) engine
	$(CPP) -Wall -g $(CPPOBJS) $(LINKFLAGS) -o TheCaster

$(OUT):
	mkdir -p $(OUT)

$(CPPOBJS): | $(OUT)

engine:
	$(MAKE) -C external/CastEngine

clean:
	rm -f $(OUT)/*.o TheCaster

clean-all: clean
	$(MAKE) -C external/CastEngine clean
