:: Build script for INI File Parser
@ECHO OFF

:: with delayed expansion enabled, we can use !varName! syntax to expand
:: variables at execution time, rather than at parse time
:: this is useful when working with loops where the value of a variable can change
SetLocal EnableDelayedExpansion

:: initialize the cppFileNames variable as an empty string
SET cppFileNames=

:: Get a list of all .cpp files
:: Syntax description:
:: '/R' specifies that the loop should work recursively, starting from the current directory
:: '%%f' is the for loop variable that holds the file name of each '.cpp' file found during the iteration
:: 'IN (*.cpp)' tells the loop to look at all files with the '.cpp' extension
:: 'DO (...)' specifies the commands to be executed for each file found
:: SET cppFileNames=!cppFileNames! "%%f" appends the current '.cpp' file name to the cppFileNames variable, with
:: each file name enclosed in double quotes
:: e.g "src\file1.cpp" "src\subdir\file2.cpp" "src\subdir\file3.cpp"
FOR /R %%f IN (*.cpp) DO (
    SET cppFileNames=!cppFileNames! "%%f"
)

SET assembly=INI File Parser

SET compilerFlags=-g -Wall -Werror -std=c++20
:: flags description: -g         -> instructs clang++ to generate debugging information
::                    -Wall      -> enables a wide range of compiler warnings
::                    -Werror    -> treats all warnings as errors. If a warning is triggered, the compilation will fail
::                    -std=c++20 -> instruct compiler to use C++20 standard 

SET includeFlags=-Isrc
:: flags description: -Isrc -> adds the "src" directory to the include path for header files, allowing the compiler to find
::                             headers included in the C++ source files. Include path is relative to the current working directory
::                             which is the path where batch file is located. Include path will be resolved as "../Parser/src"

SET defines=-D_DEBUG -DTDEXPORT
:: flags description: -D_DEBUG  -> this option defines the preprocessor macro '_DEBUG' for conditional compilation.
::                                 It is equivalent to #define _DEBUG in the source files. Multiple macros can be defined
::                                 using multiple '-D' options

ECHO "Compiling %assembly%..."

clang++ -c %compilerFlags% %cppFileNames% %includeFlags% %defines%
:: command description: -c -> invoke compiler and compile the source files into object files. '-c' tells the clang++ to compile
::                            the source files into object files, but not to link them

:: initialize the objFiles variable as an empty string
SET objFiles=

:: Collect object files
FOR %%f IN (%cppFileNames%) DO (
    SET objFiles=!objFiles! "%%~nf.o"
)
:: for loop syntax description:         -> iterates over the filenames stored in the cppFileNames variable
::                             '%%~nf'  -> get file name without extension from '%%f'. For example if '%%f'
::                                         is "src\file1.cpp", '%%~nf' will be file1
::                             '.o'     -> is appended to the base file name to form the object file name. For instance "file.o"

ECHO "Linking %assembly%..."
:: link the object files into an executable
clang++ -g -shared %objFiles% -o "../bin/%assembly%.dll" -Wl,--out-implib,"../bin/%assembly%.lib"
:: command description: -g          -> this flag tells the compiler to keep or to include debugging information in the output file
::                      -shared     -> instructs the compiler to create a shared library, which in Windows is a DLL
::                                     The output file will be a '.dll' file instead of an executable
::                      %objFiles%  -> specifies the object files stored in variable %objFiles%
::                      -o          -> flag used to specify the output file name e.g "../bin/INI File Parser.dll"
::                      --Wl,--out-implib,"..bin/%assembly%.lib"    -> this part is an option passed to the linker
::                              -> --out-implib specifies that an import library should be created alongside the DLL
::                              -> "../bin/engine.lib" is the name of this import library, which will be placed in the ../bin/ directory.

:: Cleanup the object files
DEL /Q *.o
:: command description: DEL -> command used in Windows to delete one or more files
::                      /Q  -> stands for "Quiet mode" which tells the 'DEL' command to not prompt for confirmation before deleting the files
::                      *.o -> wildcard that matches all files with the '.o' extension
ECHO "%assembly% build sucessfully"