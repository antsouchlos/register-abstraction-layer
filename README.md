# Register-Abstraction-Layer

## Usage

As this is a header-only library, it is enough to simply include the header
files in your project.

## Examples

The code in the `examples` folder doesn't describe any meaningful program.
It only serves as a collection of usage examples of this library.

Nevertheless, the examples are compilable, to ensure that they actually
constitute valid code.

1. Navigate to `examples` directory
    ```bash
    $ cd examples
    ```
2. Create build folder and compile examples
    ```bash
    $ cmake -B build -S . && cmake --build build
    ```

## Unit Tests

1. Navigate to `test` directory
    ```bash
    $ cd test
    ```
2. Create build folder and compile tests
    ```bash
    $ cmake -B build -S . && cmake --build build
    ```
3. Run tests
    ```bash
    $ ctest --test-dir build/
    ```
