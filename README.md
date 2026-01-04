# Software Performance Instrumentation Project

## Overview
This project provides a Python tool to automatically instrument C source code for function call tracing and timing analysis. It generates logs showing the call paths and execution durations for each function in your C program.

## How It Works
- The Python script (`instrument.py`) reads your input C file, adds instrumentation code to each function, and writes the result to `output/instrumented.c`.
- The instrumented C code is compiled and executed automatically.
- Instrumentation logs are captured and split into:
  - `output/event_log.txt`: All instrumentation events (CALL, START, END, DURATION).
  - `output/path_profile.txt`: Only function call paths (CALL lines).
  - `output/timing_profile.txt`: Only function timing results (DURATION lines).

## Usage
1. The `input/` folder already contains a sample C file named `test.c`.
2. Run the instrumentation script:
  ```
  python instrument.py
  ```
3. Check the `output/` folder for:
  - `instrumented.c`: The instrumented C code.
  - `event_log.txt`: All instrumentation logs.
  - `path_profile.txt`: Function call paths.
  - `timing_profile.txt`: Function execution durations.

## Output Example

**Note:** Function durations (DURATION lines) will vary slightly between runs depending on system load and timing, so the numbers in event_log.txt are only representative examples.
- **path_profile.txt**
  ```
  CALL:main->add
  CALL:main->f2
  CALL:f2->f3
  CALL:f2->f1
  CALL:f2->f4
  CALL:f2->compute
  CALL:main->add
  CALL:main->f4
  ```
- **event_log.txt**
  ```
  START:main
  CALL:main->add
  START:add
  END:add
  DURATION:add:0.000000
  CALL:main->f2
  START:f2
  CALL:f2->f3
  START:f3
  END:f3
  DURATION:f3:0.001350
  CALL:f2->f1
  START:f1
  END:f1
  DURATION:f1:0.002860
  CALL:f2->f4
  START:f4
  END:f4
  DURATION:f4:0.000001
  CALL:f2->compute
  START:compute
  END:compute
  DURATION:compute:0.000004
  END:f2
  DURATION:f2:0.004031
  CALL:main->add
  START:add
  END:add
  DURATION:add:0.000000
  CALL:main->f4
  START:f4
  END:f4
  DURATION:f4:0.000001
  END:main
  DURATION:main:0.004049
  ```

## Requirements
- Python 3
- GCC (for compiling C code)


## Limitations
- The instrumentation is designed for simple C programs only.
- Object-oriented features (C++ classes, methods, inheritance) are not supported.
- Recursive function calls are not handled and may produce incorrect logs.
- Multi-line or complex function signatures may not be detected reliably.

You can modify `input/test.c` to test different function call patterns.

