# Local build only: no downloads, no network. Needs Homebrew llvm + lld (web) and sdl3 (native).
CXX=clang++
WCXX=/opt/homebrew/opt/llvm/bin/clang++
WLD=/opt/homebrew/opt/lld/bin/wasm-ld
SDL=/opt/homebrew/opt/sdl3
SRC=$(wildcard src/*.hpp) src/app.cpp src/folk.bin
all: out/shoreline web/ao.bin web/shoreline.wasm
out/shoreline: $(SRC) src/native.cpp
	@mkdir -p out
	$(CXX) -std=c++20 -O2 -ffp-contract=off -Wall -Wno-unused -Wno-deprecated-declarations -I$(SDL)/include src/native.cpp -o $@ -L$(SDL)/lib -lSDL3 -Wl,-rpath,$(SDL)/lib -framework OpenGL
web/ao.bin: out/shoreline
	./out/shoreline bake $@
web/shoreline.wasm: $(SRC)
	$(WCXX) --target=wasm32 -std=c++20 -O2 -ffp-contract=off -mbulk-memory -nostdlib -ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics -Wno-unused -Wl,--no-entry -Wl,--export-memory -Wl,-z,stack-size=1048576 -fuse-ld=$(WLD) src/app.cpp -o $@
# the visitors, only when they change: make folk MH=path/to/makehuman/data (see README)
folk:
	@mkdir -p out
	$(CXX) -std=c++20 -O2 -w tools/folk/folk.cpp -o out/folk
	./out/folk "$(MH)" src/folk.bin
serve: web/shoreline.wasm web/ao.bin
	node tools/serve.mjs
test: all
	node tests/run.mjs & a=$$!; node tests/site.mjs; b=$$?; wait $$a && exit $$b
clean:
	rm -rf out/shoreline web/shoreline.wasm web/ao.bin
.PHONY: all folk serve test clean
