### Install commands

```shell
sudo apt update
sudo apt install gcc-arm-none-eabi gdb-multiarch
```

### Verify Installation
```shell
arm-none-eabi-gcc --version
```

### NOTES

Understand the role of Linker in the compilation process,

GCC - GNU Compiler Collection

GCC internally calls variety of tools to achieve the compilation process. 

Once we execute `make`, it will produce 4 artifacts as requested in the `Makefile`. 
    1. *.elf    -   Generated Binary file
    2. *.map    -   Various sections in memory with start and end address
    3. *.txt    -   Output of `arm-none-eabi-readelf` command in text 
    4. *.o      -   Relocatable object file

           compiler                         Produces `*.i` file
C/H files ----------> Pre-processing stage -------------------> Compilation Phase -------> Produces `*.s` file (assembly file) ----> Passed to ASSEMBLER  -----> produces the `*.o`(relocatable object file(s)) ----> All generated files goes to LINKER stage ----> produces the *.elf file (single file for project)

In Assembler stage, we can also supply separate/direct `*.s` file instead of `*.c`. these files will be taken into processing by Assembler tool and produces the object file. If we have given multiple `*.c` files, then it produces `*.o` file for each `*.c` file.

In LINKER stage, it reads the `linker script` or `*.ld` file. 
    - Does the Symbol Resolution (depends on `*.o`)
    - merge all sections/grouping from different files into a one file (depends on `*.ld` script)
    - Which section to populate in which memory section (placement of sections) (depends on `*.ld` script)

Memory Section:
    - Code
    - data
        - global
        - local
        - static
        - initialised
        - bss
        ...etc...

In general, `*.o` file organised in a way such that text/bss/data/const...etc. 

As a embedded engineer, this linker and placement of data in microcontroller. 
It has code memory (ROM) and data memory (SRAM/RAM). Code which is generated should go to CODE (ROM) and data/variable should go to data memory (RAM). 

### Compilation & Analysis (arm compiler):
1. compile the source file
```shell
arm-none-eabi-gcc -c main.c
```

2. perform the objdump on object file
```shell
arm-none-eabi-objdump -D main.o
```

to save the dump directly as text file
```shell
arm-none-eabi-objdump -D main.o > main.s
```

3. Generate the elf by combining main.o & bar.o file
```shell
arm-none-eabi-ld main.o bar.o -o main.elf
```
    -- Error
    `arm-none-eabi-ld: warning: cannot find entry symbol _start; defaulting to 00008000`

4. ELF is not human readable. Convert using objdump
```shell
arm-none-eabi-objdump -D main.elf > main.elf.s
```

5. If `*.ld` file not provided by the user, then arm uses its internal linker script
```shell
arm-none-eabi-ld --verbose
```
    Above command provides/prints the internal linker script in the console

Question: 
1. Is it possible to read `*.o` file in human-understandable manner?


Books to get/read:
1. CS APP
2. Operating Systems - Three missing pieces
3. Linux (Kaiwan N Billimoria - Linux Device Drivers in Action (2026)/Linux Kernel (2024))
4. C++
