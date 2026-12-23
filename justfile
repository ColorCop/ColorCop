build_dir := "build"

# Build the portable test suite
build:
    cmake -B {{build_dir}}
    cmake --build {{build_dir}} --parallel

# Run discovered tests via CTest
ctest: build
    ctest --test-dir {{build_dir}} --output-on-failure

# Format tracked C++ source files
format:
    git ls-files -z '*.cpp' '*.h' | xargs -0 clang-format -i

# Check formatting without modifying files
format-check:
    git ls-files -z '*.cpp' '*.h' | xargs -0 clang-format --dry-run --Werror

# Install Python linting dependencies
setup-lint:
    python3 -m pip install -r requirements.txt

# Execute Catch2 tests
test *args: build
    ./{{build_dir}}/ColorCopTests {{args}}

# Run static analysis (assumes linters are already installed)
lint:
    cpplint --recursive --exclude=.git --exclude={{build_dir}} --exclude=ColorCop/resource.h --exclude=ColorCop/version.h .
    cppcheck --project=ColorCop.slnx --library=mfc.cfg --enable=warning,style,performance,portability --inline-suppr --error-exitcode=1 --check-level=exhaustive

clean:
    rm -rf {{build_dir}}

rebuild: clean test
