#!/usr/bin/env python3
import re
import subprocess
import os

# INPUT / OUTPUT PATHS
INPUT_FILE = "input/test.c"
OUTPUT_FILE = "output/instrumented.c"
EVENT_LOG = "output/event_log.txt"
PATH_PROFILE = "output/path_profile.txt"


# Regex for C function detection
FUNC_PATTERN = re.compile(
    r"([a-zA-Z_][a-zA-Z0-9_*\s]*)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\(([^)]*)\)\s*\{"
)


def instrument_code(code):
    lines = code.split("\n")
    output = []

    inside_function = False
    current_function = None
    brace_depth = 0
    end_emitted = False


    for line in lines:
        stripped = line.strip()

        # Detect function start
        func_match = FUNC_PATTERN.match(stripped)
        if func_match and not inside_function:
            inside_function = True
            current_function = func_match.group(2)
            brace_depth = 0
            end_emitted = False

            # Add original line
            output.append(line)

            # Insert instrumentation: push caller stack and emit CALL (don't emit CALL for main)
            if current_function != "main":
                output.append(f'    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->{current_function}\\n", __caller); __caller = "{current_function}";')
            else:
                output.append(f'    __caller = "{current_function}";')

            output.append(f'    printf("[INSTR]START:{current_function}\\n");')
            output.append(f'    double __start_{current_function} = __now_seconds();')
            output.append(f'    double __dur_{current_function} = 0.0;')

            # Count braces in the line
            brace_depth += line.count("{") - line.count("}")


            # If function definition uses "{ }" on the same line
            if brace_depth == 0:
                output.append(f'    printf("[INSTR]END:{current_function}\\n");')
                output.append(f'    __dur_{current_function} = __now_seconds() - __start_{current_function};')
                output.append(f'    printf("[INSTR]DURATION:{current_function}:%f\\n", __dur_{current_function});')
                output.append(f'    __caller = __caller_stack[--__caller_sp];')
                inside_function = False
                current_function = None

            continue

        # If we are inside a function
        if inside_function:
            # Track nested braces
            brace_depth += line.count("{")
            brace_depth -= line.count("}")

            # Before any return (match whole word to avoid false matches)
            if re.search(r'(^|\W)return(\W|$)', stripped):
                # Handle inline conditional returns like 'if (cond) return expr;'
                m = re.match(r'if\s*\((.*)\)\s*return\s*(.*);', stripped)
                if m:
                    cond = m.group(1)
                    ret_expr = m.group(2).strip()
                    # Emit conditional block that executes END/DURATION and restores caller only when condition holds
                    if ret_expr == '':
                        output.append(f'    if ({cond}) {{')
                        output.append(f'        printf("[INSTR]END:{current_function}\\n");')
                        output.append(f'        __dur_{current_function} = __now_seconds() - __start_{current_function};')
                        output.append(f'        printf("[INSTR]DURATION:{current_function}:%f\\n", __dur_{current_function});')
                        output.append(f'        __caller = __caller_stack[--__caller_sp];')
                        output.append(f'        return;')
                        output.append(f'    }}')
                    else:
                        output.append(f'    if ({cond}) {{')
                        output.append(f'        printf("[INSTR]END:{current_function}\\n");')
                        output.append(f'        __dur_{current_function} = __now_seconds() - __start_{current_function};')
                        output.append(f'        printf("[INSTR]DURATION:{current_function}:%f\\n", __dur_{current_function});')
                        output.append(f'        __caller = __caller_stack[--__caller_sp];')
                        output.append(f'        return {ret_expr};')
                        output.append(f'    }}')
                else:
                    # General return statement: emit END/DURATION, restore caller, then return
                    output.append(f'    printf("[INSTR]END:{current_function}\\n");')
                    output.append(f'    __dur_{current_function} = __now_seconds() - __start_{current_function};')
                    output.append(f'    printf("[INSTR]DURATION:{current_function}:%f\\n", __dur_{current_function});')
                    output.append(f'    __caller = __caller_stack[--__caller_sp];')
                    output.append(line)
                continue

            # If we reach the closing brace of the function

            if brace_depth == 0 and "}" in stripped:
                # Insert END & DURATION before the closing brace only if an END was not just added
                last = output[-1].strip() if output else ''
                should_emit = (
                    not last.startswith(f'printf("[INSTR]END:{current_function}')
                    and not last.startswith('return')
                )
                if should_emit:
                    output.append(f'    printf("[INSTR]END:{current_function}\\n");')
                    output.append(f'    __dur_{current_function} = __now_seconds() - __start_{current_function};')
                    output.append(f'    printf("[INSTR]DURATION:{current_function}:%f\\n", __dur_{current_function});')
                    output.append(f'    __caller = __caller_stack[--__caller_sp];')
                output.append(line)

                inside_function = False
                current_function = None
                continue

        output.append(line)

    return "\n".join(output)


def compile_and_run():
    # Compile
    subprocess.run(["gcc", OUTPUT_FILE, "-o", "output/a.out"])

    # Run
    result = subprocess.run(
        ["output/a.out"], capture_output=True, text=True
    )
    raw_output = result.stdout

    # Save only instrumentation logs to event log
    with open(EVENT_LOG, "w") as f:
        for line in raw_output.split("\n"):
            if line.startswith("[INSTR]"):
                f.write(line[7:] + "\n")  # Remove [INSTR] prefix for cleaner output

    # Extract path profile (CALL lines only)
    with open(PATH_PROFILE, "w") as f:
        for line in raw_output.split("\n"):
            if line.startswith("[INSTR]CALL:"):
                f.write(line[7:] + "\n")

    # Extract timing profile (DURATION lines only)
    with open("output/timing_profile.txt", "w") as f:
        for line in raw_output.split("\n"):
            if line.startswith("[INSTR]DURATION:"):
                f.write(line[7:] + "\n")


def main():
    # Read input C file
    with open(INPUT_FILE, "r") as f:
        original_code = f.read()

    # Add global caller tracker + include (extract includes from original and place them at top)
    # Collect existing includes from original code and remove them so they don't repeat later
    includes_found = re.findall(r'^(#include .*)$', original_code, flags=re.MULTILINE)
    original_code = re.sub(r'^(#include .*)$\n?', '', original_code, flags=re.MULTILINE)

    header_parts = ['#define _POSIX_C_SOURCE 199309L']
    # Required includes for instrumentation
    required_includes = ['#include <stdint.h>', '#include <time.h>']

    # Merge required includes and those found in original, preserving order and removing duplicates
    seen = set()
    for inc in required_includes + includes_found:
        if inc not in seen:
            header_parts.append(inc)
            seen.add(inc)

    # Add high-resolution timer helper (POSIX only)
    header_parts.append('''static inline double __now_seconds() {
        #if defined(CLOCK_MONOTONIC)
            struct timespec ts;
            clock_gettime(CLOCK_MONOTONIC, &ts);
            return ts.tv_sec + ts.tv_nsec / 1e9;
        #else
            return (double)clock() / (double)CLOCKS_PER_SEC;
        #endif
        }''')

    header_parts.append('char* __caller = "";')
    header_parts.append('static char* __caller_stack[1024]; static int __caller_sp = 0;')
    header = "\n".join(header_parts) + "\n"

    instrumented = header + instrument_code(original_code)

    # Write instrumented output
    with open(OUTPUT_FILE, "w") as f:
        f.write(instrumented)

    compile_and_run()
    print("Instrumentation complete. Check output folder.")


if __name__ == "__main__":
    main()
