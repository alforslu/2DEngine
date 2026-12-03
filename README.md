# Compile

CMake fetches all requirements automatically. (SDL3, SDL3_ttf)

```
cmake -S . -B build -DFETCHCONTENT_BASE_DIR="$PWD/vendored/_deps"
cmake --build build -j $(nproc)
```
