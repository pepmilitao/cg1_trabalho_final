.PHONY: clean release run

clean:
	rm -rf build

release:
	cmake -B build -DCMAKE_BUILD_TYPE=Release -G Ninja
	cmake --build build -j$(nproc)

run: release
	./build/Release/CG1
